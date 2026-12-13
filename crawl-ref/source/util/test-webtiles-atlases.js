// Run with node. Exercise the production AMD loader with fake DOM image events.
"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");
let load;
const file = path.join(__dirname, "../webserver/game_data/static/atlas_loader.js");
vm.runInNewContext(fs.readFileSync(file, "utf8"), {
    define(factory) { load = factory(); }
});

function image(outcomes)
{
    return {
        requests: [],
        dataset: {webp: "/abc/main.webp", png: "/abc/main.png", width: "20", height: "10"},
        set src(url) {
            this.requests.push(url);
            const outcome = outcomes.shift();
            this.naturalWidth = outcome === "size" ? 1 : 20;
            this.naturalHeight = 10;
            this.decode = () => outcome === "decode" ? Promise.reject() : Promise.resolve();
            queueMicrotask(() => outcome === "error" ? this.onerror() : this.onload());
        }
    };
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
    console.log("WebTiles atlas fallback tests passed");
})().catch(error => { console.error(error); process.exitCode = 1; });
