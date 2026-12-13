// Run with node. Load the AMD renderers with recording canvases and a mock DOM.
"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const document = {}, window = {debug_mode: true};
const imageCalls = [], fills = [], clips = [], messages = [];
function canvas()
{
    const ctx = {
        drawImage(...args) { imageCalls.push(args); },
        fillRect(...args) { fills.push(args); },
        rect(...args) { clips.push(args); },
        clearRect() {}, strokeRect() {}, beginPath() {}, clip() {}
    };
    return {
        style: {}, getContext: () => ctx,
        getBoundingClientRect() {
            return {left: 12.5, top: 24.25, width: parseFloat(this.style.width),
                    height: parseFloat(this.style.height)};
        }
    };
}
const main = canvas(), mini = canvas(), overlay = canvas();
const nodes = {"#minimap": mini, "#minimap_overlay": overlay};
let initMap, farview, click;
function $(selector)
{
    return {
        0: nodes[selector],
        bind(name, fn) { initMap = fn; },
        mousedown(fn) { farview = fn; return this; },
        trigger(event) { click = event.cell; },
        off() { return this; }, on() { return this; },
        mousemove() { return this; }, mouseup() { return this; }, mouseleave() {},
        css() {}, show() {}, width() {}, height() {}
    };
}
$.extend = Object.assign;
$.each = () => {};
const opts = {tile_web_mouse_control: true, tile_sampling: "pixel",
              tile_filter_scaling: true, tile_display_mode: "tiles",
              tile_realtime_anim: false};
const listeners = [];
const deps = {
    jquery: $, comm: {send_message: (...args) => messages.push(args)},
    "./options": {get: key => opts[key] ?? {}, add_listener(fn) { listeners.push(fn); }},
    "./tileinfo-dngn": {basetile: n => n, DNGN_LAVA: 1, FLOOR_MAX: 3,
                         tile_count: () => 8},
    "./view_data": {place_cursor() {}},
    "./enums": {gxm: 80, gym: 70, MF_UNSEEN: 0},
    "./map_knowledge": {get: () => ({}),
        bounds: () => ({left: -30, top: -15, right: 20, bottom: 16})},
    "./player": {pos: {x: 0, y: 0}}
};
function load(name)
{
    const file = path.join(__dirname, "../webserver/game_data/static", name + ".js");
    vm.runInNewContext(fs.readFileSync(file, "utf8"), {
        window, document, game: {can_target: () => true},
        define(names, factory) {
            deps["./" + name] = factory(...names.map(dep => deps[dep]));
        }
    }, {filename: file});
    return deps["./" + name];
}

load("util");
load("cell_renderer");
const view = load("dungeon_renderer");
const minimap = load("minimap");
listeners.forEach(fn => fn());
view.init(main);
initMap();
minimap.init_options();

function mouse(element, x, y)
{
    const rect = element.getBoundingClientRect();
    return {type: "mousedown", which: 3,
            clientX: rect.left + x * rect.width / element.width,
            clientY: rect.top + y * rect.height / element.height};
}

const tile = {get_img: () => "floor", get_tile_info: () =>
    ({w: 32, h: 32, sx: 0, sy: 0, ex: 32, ey: 32, ox: 0, oy: 0})};
const original = view.render_cell;
const renderOverhang = function(cx, cy, x, y, map)
{
    original.call(this, cx, cy, x, y, map);
    this.draw_tile(0, x, y, tile);
    this.set_submerged_clip(x, y, 16);
    this.draw_tile(0, x, y, tile, -1, -16);
};

view.render_cell = renderOverhang;
for (const size of [16, 24, 32, 33, 40, 48, 64])
for (const ratio of [1, 1.25, 1.5, 2, 0.9, 1.1])
{
    window.devicePixelRatio = ratio;
    view.set_cell_size(size, size);
    view.set_size(40, 23);
    assert.equal(main.width, Math.floor(40 * size * ratio));
    assert.equal(main.height, Math.floor(23 * size * ratio));
    const X = i => Math.floor(i * main.width / 40);
    const Y = j => Math.floor(j * main.height / 23);
    for (let j = 0; j < 23; ++j)
    for (let i = 0; i < 40; ++i)
    {
        const cx = view.view.x + i, cy = view.view.y + j;
        view.render_grid_cell(cx, cy);
        const box = [X(i), Y(j), X(i+1) - X(i), Y(j+1) - Y(j)];
        assert.deepEqual(fills.pop(), box);
        assert.equal(clips.pop()[1], Y(j + 0.5));
        const overhang = imageCalls.pop();
        assert.deepEqual(overhang.slice(5, 7), [X(i - 1/32), Y(j - 0.5)]);
        assert.deepEqual(imageCalls.pop().slice(5), box);
        assert.equal(view.ctx.imageSmoothingEnabled, false);
        for (const delta of [0, 0.5, 1])
        {
            const x = X(i) + Math.floor((box[2] - 1) * delta);
            const y = Y(j) + Math.floor((box[3] - 1) * delta);
            view.handle_mouse(mouse(main, x, y));
            assert.deepEqual([click.x, click.y], [cx, cy]);
            const [type, loc] = messages.at(-1);
            assert.deepEqual([type, loc.x, loc.y], ["target_cursor", cx, cy]);
        }
    }
    click = null;
    view.handle_mouse(mouse(main, main.width, 0));
    view.handle_mouse(mouse(main, 0, -1));
    assert.equal(click, null);

    // This frame included negative offsets, so even an integer translation
    // cannot recover all of it by copying the old viewport.
    view.render_cell = original;
    view.shift(-1, -1);
    assert.equal(imageCalls.some(args => args[0] === main), false);
    const count = imageCalls.length;
    view.shift(1, 1);
    assert.equal(imageCalls.slice(count).some(args => args[0] === main),
                 main.width % 40 === 0 && main.height % 23 === 0);
    view.render_cell = renderOverhang;
    imageCalls.length = fills.length = clips.length = 0;
}

opts.tile_sampling = "legacy";
listeners.forEach(fn => fn());
view.render_grid_cell(0, 0);
assert.equal(view.ctx.imageSmoothingEnabled, true);
opts.tile_filter_scaling = false;
listeners.forEach(fn => fn());
view.render_grid_cell(0, 0);
assert.equal(view.ctx.imageSmoothingEnabled, false);
view.render_cell = original;
for (const ratio of [1.25, 1.5])
{
    window.devicePixelRatio = ratio;
    minimap.fit_to(253);
    assert.equal(mini.width, Math.floor(253 * ratio));
    assert.equal(overlay.width, mini.width);
    assert.equal(overlay.height, mini.height);
    minimap.update(-13, 5, {mf: 0});
    const [x, y, w, h] = fills.pop();
    for (const delta of [0, 1])
    {
        farview(mouse(overlay, x + delta * (w - 1), y + delta * (h - 1)));
        assert.deepEqual([view.view_center.x, view.view_center.y], [-13, 5]);
    }
    minimap.stop_minimap_farview();
    assert.deepEqual([view.view_center.x, view.view_center.y], [0, 0]);
}
console.log("WebTiles grid, pointer, shift and minimap checks passed.");

// Rasterize opaque sentinel sprites into a byte per device pixel. Exercise the
// production projection and redraw paths without depending on a canvas library.
const surface = canvas();
view.init(surface);
let pixels;
function paint(x, y, w, h, colour)
{
    const left = Math.max(x, 0), right = Math.min(surface.width, x + w);
    for (let j = Math.max(0, y); j < Math.min(surface.height, y + h); ++j)
        pixels.fill(colour, j * surface.width + left, j * surface.width + right);
}
function setup(size, ratio)
{
    window.devicePixelRatio = ratio;
    view.set_cell_size(size, size);
    view.set_size(7, 5);
    view.view.x = view.view.y = 0;
    pixels = new Uint8Array(surface.width * surface.height);
}
function full()
{
    for (let j = 0; j < view.rows; ++j)
        for (let i = 0; i < view.cols; ++i)
            view.render_grid_cell(i + view.view.x, j + view.view.y);
}
function sprite(file, page, colour)
{
    const png = fs.readFileSync(path.join(__dirname, "../rltiles", file + ".png"));
    const w = png.readUInt32BE(16), h = png.readUInt32BE(20);
    return {get_img: () => page, get_tile_info: () =>
        ({w, h, sx: colour, sy: 0, ex: colour + w, ey: h, ox: 0, oy: 0})};
}
const rocks = [0, 1, 2, 3].map(i => sprite("dngn/floor/seismorock" + i, "floor", 250));
for (const size of [32, 33])
for (const ratio of [1, 1.25, 1.5, 2])
for (const rock of rocks)
{
    setup(size, ratio);
    view.ctx.drawImage = (img, sx, sy, sw, sh, x, y, w, h) => {
        const source = rock.get_tile_info().w;
        assert.ok(sw <= source && sw >= source - 1 / 256);
        // Every sample must select its original texel, taking the lower
        // texel at exact ties. Both 32- and 33-column sources are covered.
        for (let i = 0; i < w; ++i)
            assert.equal(Math.floor((i + 0.5) * sw / w),
                         Math.ceil((i + 0.5) * source / w) - 1);
        assert.equal(w, view.grid_cell.width);
        paint(x, y, w, h, sx);
    };
    view.render_cell = function(cx, cy, x, y) {
        paint(x, y, this.grid_cell.width, this.grid_cell.height, cx + 1);
        if (cx === 3 && cy === 2)
            this.draw_tile(0, x, y, rock);
    };
    full();
    const reference = pixels.slice();
    view.render_loc(3, 2);
    assert.ok(pixels.every((value, i) => value === reference[i]));
}
console.log("Seismorock 0-3: 32 single-cell redraws match full frames.");

// A clipped first-row head must reappear when it moves down. Conversely a
// departing last row must leave no head behind. Test left extensions too.
const giant = sprite("mon/unique/asmodeus", "player", 241);
assert.equal(giant.get_tile_info().h, 48);
const weapon = sprite("item/weapon/flail3", "main", 242);
const knowledge = deps["./map_knowledge"];
let cells;
knowledge.get = (x, y) => cells.get(x + "," + y) || {};
knowledge.visible = cell => !!cell.t;
view.ctx.drawImage = (img, sx, sy, sw, sh, x, y, w, h) => {
    if (img !== surface)
        return paint(x, y, w, h, sx);
    const old = pixels.slice();
    assert.equal(sw, w);
    assert.equal(sh, h);
    for (let row = 0; row < h; ++row)
    {
        const offset = (sy + row) * surface.width + sx;
        pixels.set(old.subarray(offset, offset + w), (y + row) * surface.width + x);
    }
};
view.render_cell = function(cx, cy, x, y, map) {
    paint(x, y, this.grid_cell.width, this.grid_cell.height,
          100 + (cx + cy * 11) % 90);
    if (!map.t) return;
    if (map.t.sprite)
        this.draw_tile(0, x, y, map.t.sprite, map.t.offset, map.t.offsetY);
};
function compareFull(label)
{
    const actual = pixels;
    const ref = Object.assign(Object.create(view), {overhangs: new Map()});
    pixels = new Uint8Array(actual.length);
    for (let y = 0; y < view.rows; ++y)
        for (let x = 0; x < view.cols; ++x)
            ref.render_grid_cell(x + view.view.x, y + view.view.y);
    if (!Buffer.from(actual.buffer).equals(Buffer.from(pixels.buffer)))
    {
        const delta = actual.reduce((n, value, i) => n + (value !== pixels[i]), 0);
        assert.fail(label + ": differing pixels " + delta);
    }
    pixels = actual;
}
let moves = 0;
for (const ratio of [1, 1.25, 1.5, 2])
for (const size of [32, 33])
{
    setup(size, ratio);
    cells = new Map();
    for (const pos of ["3,0", "2,4"])
        cells.set(pos, {t: {sprite: giant}});
    for (const pos of ["0,3", "6,1"])
        cells.set(pos, {t: {sprite: weapon, offset: -6}});
    full();
    if (size === 32 && ratio === 1.25)
    {
        // Exercise repeated integer shifts across all four clipping edges.
        for (const [dx, dy] of [[1,0], [0,1], [1,1]])
        {
            for (let n = 0; n < 100; ++n)
            {
                const sign = n % 4 < 2 ? 1 : -1;
                view.view.x += sign * dx;
                view.view.y += sign * dy;
                view.shift(sign * dx, sign * dy);
                compareFull("repeated shift " + [dx, dy, n]);
                moves++;
            }
        }
    }
    for (const [dx, dy] of [[0,-1], [0,1], [-1,0], [1,0],
                             [-1,-1], [1,-1], [-1,1], [1,1]])
    {
        for (const sign of [1, -1])
        {
            view.view.x += sign * dx;
            view.view.y += sign * dy;
            view.shift(sign * dx, sign * dy);
            compareFull("shift " + [size, ratio, dx, dy, sign]);
            moves++;
        }
    }
    cells.set("2,3", {t: {bg: {value: 1}}});
    cells.set("5,1", {t: {bg: {value: 1}}});
    opts.tile_water_anim = true;
    view.animate();
    compareFull("animated neighbours must retain the head and weapon");
    cells.clear();
    view.view.y++;
    view.shift(0, 1);
    compareFull("removed sprites must not survive a shift");
}
console.log(moves + " axial/diagonal shifts and animation redraws match full frames.");

// Start with a plain frame every time. A previously visible overhang would
// force a full repaint on vertical movement and hide first-entry errors.
// Test each strip independently as well as their intersection on diagonals.
const shield = sprite("player/hand2/tower_shield_long_red", "player", 243);
const entrants = [
    {sprite: shield, offset: 2, offsetY: 7, mcache: [[1, 2, 7]]},
    {sprite: weapon, offset: -14, mcache: [[2, -14, 0]]},
    {sprite: giant, doll: [[3, 0]]}
];
let entries = 0;
for (const size of [32, 33])
for (const ratio of [1, 1.25, 1.5, 2])
for (const dx of [-1, 0, 1])
for (const dy of [-1, 0, 1])
{
    const col = dx < 0 ? -1 : 7, row = dy < 0 ? -1 : 5;
    const positions = [];
    if (dx) positions.push([col, 2]);
    if (dy) positions.push([3, row]);
    if (dx && dy) positions.push([col, row]);
    for (const [x, y] of positions)
    for (const t of entrants)
    {
        setup(size, ratio);
        view.overhangs.clear();
        cells = new Map([[x + "," + y, {t}]]);
        full();
        assert.equal(view.overhangs.size, 0);
        view.set_view_center(3 + dx, 2 + dy);
        assert.equal(view.overhangs.size, 1);
        compareFull("first entry " + [size, ratio, dx, dy, x, y, t.sprite.get_img()]);
        entries++;
    }
}
console.log(entries + " first entries across eight directions match full frames.");

// Count calls, not elapsed time. A vertical overhang in the retained area
// travels intact with a horizontal copy, even at fractional DPR.
window.devicePixelRatio = 1.25;
view.set_cell_size(32, 32);
view.set_size(40, 23);
view.view.x = view.view.y = 0;
pixels = new Uint8Array(surface.width * surface.height);
cells = new Map([["20,10", {t: {sprite: giant}}]]);
full();
let calls = 0;
const draw = view.render_cell;
view.render_cell = function(...args) { ++calls; draw.apply(this, args); };
for (const dx of [1, -1])
{
    calls = 0;
    view.view.x += dx;
    view.shift(dx, 0);
    console.log("40x23, 1 tall sprite, horizontal shift " + dx + ": " + calls + " cells");
    assert.equal(calls, 23);
    compareFull("retained vertical overhang");
}
view.render_cell = draw;
cells.clear();
view.render_loc(20, 10);
const batch = view.render_batch;
let batches = 0;
view.render_batch = function(locations) { ++batches; batch.call(this, locations); };
view.view.x++;
view.shift(1, 0);
assert.equal(batches, 0, "plain strip needs no overlap traversal");
compareFull("plain strip after removal");
cells.set("0,5", {t: {sprite: weapon, offset: 6, mcache: [[1, 6, 0]]}});
view.view.x--;
view.shift(-1, 0);
assert.equal(batches, 1, "incoming equipment can extend into the retained area");
compareFull("incoming right extension");
view.render_batch = batch;

// Read the real source alpha, not just the dimensions. One channel suffices
// to expose repeated source-over on the opaque floor. Firefox checks all RGBA.
const asmodeus = require("node:child_process").execFileSync("python3", [
    "-c", "import sys; from PIL import Image; sys.stdout.buffer.write(" +
          "Image.open(sys.argv[1]).convert('RGBA').tobytes())",
    path.join(__dirname, "../rltiles/mon/unique/asmodeus.png")
]);
const sentinel = (2 * 32 + 19) * 4;
assert.deepEqual([...asmodeus.subarray(sentinel, sentinel + 4)], [0, 80, 80, 108]);
let draws = [];
Object.assign(deps["./tileinfo-dngn"], {
    basetile: n => n >= 998 ? 998 : n, DNGN_LAVA: 998, FLOOR_MAX: 1147,
    tile_count: () => 12
});
view.ctx.drawImage = (img, sx, sy, sw, sh, x, y, w, h) => {
    draws.push([x, y]);
    for (let j = 0; j < h; ++j)
    for (let i = 0; i < w; ++i)
    {
        if (x+i < 0 || y+j < 0 || x+i >= surface.width || y+j >= surface.height)
            continue;
        const src = 4 * (Math.floor((j + 0.5) * sh / h) * Math.ceil(sw)
                         + Math.floor((i + 0.5) * sw / w));
        const dest = (y+j) * surface.width + x+i;
        const alpha = sx === 241 ? asmodeus[src+3] : 128;
        const red = sx === 241 ? asmodeus[src] : 223;
        pixels[dest] = Math.round((pixels[dest] * (255-alpha) + red * alpha) / 255);
    }
};
view.render_cell = function(cx, cy, x, y, map) {
    const t = map.t || {};
    paint(x, y, this.grid_cell.width, this.grid_cell.height, 112 + (t.bg?.value || 0) % 16);
    if (t.sprite)
        this.draw_tile(0, x, y, t.sprite, t.offset);
};
let frames = 0;
for (const ratio of [1, 1.25, 1.5, 2])
for (const animated of [[1,2], [1], [2], [1,2,3,4]])
{
    setup(32, ratio);
    cells = new Map();
    for (let y = 1; y <= 4; ++y)
    {
        const t = {};
        if (animated.includes(y)) t.bg = {value: 998};
        if (y === 2 || (animated.length === 4 && y > 2)) t.sprite = giant;
        cells.set("2," + y, {t});
    }
    if (animated.length === 4)
        cells.set("3,2", {t: {sprite: weapon, offset: -8, bg: {value: 998}}});
    full();
    for (let i = 0; i < 6; ++i)
    {
        draws = [];
        // Map updates and animation can invalidate the same cells.
        view.animate(i % 2 ? [{x: 2, y: 2}, {x: 2, y: 2}] : []);
        const count = draws.length;
        compareFull("animation " + [ratio, animated, i]);
        assert.equal(count, animated.length === 4 ? 4 : 1);
        frames++;
    }
    cells.delete("2,2");
    view.render_loc(2, 2);
    compareFull("removed monster " + [ratio, animated]);
}
console.log(frames + " translucent animation frames and 16 removals match full frames.");
