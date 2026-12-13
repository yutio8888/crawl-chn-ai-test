// Run with node. Exercise the production AMD loader and template bootstrap.
"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const timers = new Set();
const clock = {
    setTimeout(fn, delay) {
        assert.ok(delay > 0 && delay <= 60000);
        timers.add(fn);
        return fn;
    },
    clearTimeout(fn) { timers.delete(fn); }
};
const flush = () => new Promise(resolve => setImmediate(resolve));
async function timeout()
{
    await flush();
    assert.ok(timers.size, "missing deadline");
    for (const fn of Array.from(timers))
        fn();
    await flush();
}

let load;
const root = path.join(__dirname, "../webserver/game_data");
const file = path.join(root, "static/atlas_loader.js");
vm.runInNewContext(fs.readFileSync(file, "utf8"), {
    ...clock, AbortController, define(factory) { load = factory(); }
});

function image(outcomes)
{
    const placeholder = {
        requests: [],
        attempts: [],
        dataset: {webp: "/abc/main.webp", png: "/abc/main.png", width: "20", height: "10"},
        replaceWith(node) {
            assert.ok(!this.replacement);
            this.replacement = node;
        },
        cloneNode() {
            const outcome = outcomes.shift();
            const attempt = {
                dataset: this.dataset,
                removeAttribute(name) { assert.equal(name, "src"); this.aborted = true; },
                set src(url) {
                    placeholder.requests.push(url);
                    this.naturalWidth = outcome === "size" ? 1 : 20;
                    this.naturalHeight = 10;
                    this.decode = () => {
                        if (outcome === "decode")
                            return Promise.reject(new Error("decode"));
                        if (outcome === "pending")
                            return new Promise(resolve => { this.resume = resolve; });
                        return Promise.resolve();
                    };
                    if (outcome === "stall")
                        this.resume = this.onload;
                    else
                        queueMicrotask(() => outcome === "error" ? this.onerror() : this.onload());
                }
            };
            this.attempts.push(attempt);
            return attempt;
        }
    };
    return placeholder;
}

const script = fs.readFileSync(path.join(root, "templates/game.html"), "utf8")
    .split("<script>")[1].split("</script>")[0].replaceAll("{{ version }}", "abc");

function bootstrap(hold, page)
{
    const events = [];
    const loader = {style: {display: "none"}, appendChild(button) { this.button = button; }};
    const client = {atlas_loader: true, uninhibit_messages() { events.push("ready"); }};
    const modules = {
        jquery: () => ({trigger: event => events.push(event)}), client,
        "game-abc/game": {}, "game-abc/atlas_loader": load
    };
    function require(names, done) {
        const resolve = () => done(...names.map(name => modules[name]));
        if (names.includes(hold))
            loader.resume = resolve;
        else
            resolve();
    }
    require.config = () => {};
    vm.runInNewContext(script, {
        ...clock, AbortController, require, console: {error(error) { loader.error = error; }},
        document: {
            querySelectorAll: () => [page], getElementById: () => loader,
            createElement: () => ({})
        },
        window: {location: {reload() { events.push("reload"); }}}
    });
    return {events, loader};
}

function checkRetry({events, loader})
{
    assert.deepEqual(events, []);
    assert.match(loader.error.message, /timeout/);
    assert.equal(loader.style.display, "inline");
    assert.ok(loader.button.textContent);
    loader.button.onclick();
    assert.deepEqual(events, ["reload"]);
    assert.equal(timers.size, 0);
}

(async function () {
    const preferred = image(["ok"]), png = image(["ok"]);
    delete png.dataset.webp;
    await load([preferred, png]);
    assert.deepEqual(preferred.requests, ["/abc/main.webp"]);
    assert.deepEqual(png.requests, ["/abc/main.png"]);
    for (const failure of ["error", "decode", "size"])
    {
        const fallback = image([failure, "ok"]);
        await load([fallback]);
        assert.deepEqual(fallback.requests, ["/abc/main.webp", "/abc/main.png"]);
        const broken = image([failure, failure]);
        await assert.rejects(load([image(["ok"]), broken]));
        assert.deepEqual(broken.requests, fallback.requests);
    }
    assert.equal(timers.size, 0);

    for (const failure of ["stall", "pending"])
    {
        // A terminal failure must cancel siblings, even during decode.
        const sibling = image([failure]);
        const fatal = image(["error", "error"]);
        await assert.rejects(load([sibling, fatal]), /Cannot load/);
        assert.equal(timers.size, 0);
        assert.ok(sibling.attempts[0].aborted);
        sibling.attempts[0].resume();
        await flush();
        assert.deepEqual(sibling.requests, ["/abc/main.webp"]);
        assert.ok(!sibling.replacement);

        const page = image([failure, "pending"]);
        const state = bootstrap(null, page);
        await timeout();
        assert.deepEqual(page.requests, ["/abc/main.webp", "/abc/main.png"]);
        const [webp, fallback] = page.attempts;
        assert.ok(webp.aborted);
        webp.resume();
        await flush();
        assert.ok(!page.replacement);
        assert.deepEqual(state.events, []);
        fallback.resume();
        await flush();
        assert.equal(page.replacement, fallback);
        assert.deepEqual(state.events, ["game_preinit", "game_init", "ready"]);
        assert.equal(timers.size, 0);

        const broken = image([failure, failure]);
        const failed = bootstrap(null, broken);
        await timeout();
        await timeout();
        broken.attempts.forEach(attempt => attempt.resume());
        await flush();
        assert.deepEqual(broken.requests, page.requests);
        assert.ok(!broken.replacement);
        checkRetry(failed);
    }

    for (const hold of ["client", "game-abc/game", "game-abc/atlas_loader"])
    {
        const failed = bootstrap(hold, image(["ok"]));
        await timeout();
        failed.loader.resume();
        await flush();
        checkRetry(failed);
    }
    const stalled = image(["stall"]);
    const state = bootstrap("game-abc/game", stalled);
    await flush();
    // Expire just the module group. No PNG retry or late DOM replacement.
    timers.values().next().value();
    await flush();
    stalled.attempts[0].resume();
    state.loader.resume();
    await flush();
    assert.deepEqual(stalled.requests, ["/abc/main.webp"]);
    assert.ok(stalled.attempts[0].aborted && !stalled.replacement);
    checkRetry(state);
    console.log("WebTiles atlas fallback, deadlines, batch cancellation and retry tests passed");
})().catch (error => { console.error(error); process.exitCode = 1; });
