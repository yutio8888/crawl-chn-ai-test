define(["jquery", "comm", "./cell_renderer", "./map_knowledge", "./options",
    "./tileinfo-dngn", "./util", "./view_data", "./enums", "./mouse_control"],
function ($, comm, cr, map_knowledge, options, dngn, util, view_data, enums,
    mouse_control) {
    "use strict";
    var global_anim_counter = 0;

    function is_torch(basetile)
    {
        return (basetile == dngn.WALL_BRICK_DARK_2_TORCH
                || basetile == dngn.WALL_BRICK_DARK_4_TORCH
                || basetile == dngn.WALL_BRICK_DARK_6_TORCH);
    }

    function cell_is_animated(cell)
    {
        if (cell == null || cell.bg == null) return false;
        var base_bg = dngn.basetile(cell.bg.value);
        if (base_bg >= dngn.DNGN_LAVA && base_bg < dngn.FLOOR_MAX)
            return options.get("tile_water_anim");
        else if ((base_bg >= dngn.DNGN_ENTER_ZOT_CLOSED && base_bg < dngn.DNGN_CACHE_OF_FRUIT)
                 || (base_bg >= dngn.DNGN_SILVER_STATUE && base_bg < dngn.ARCANE_CONDUIT)
                 || (base_bg >= dngn.ARCANE_CONDUIT && base_bg < dngn.STORM_CONDUIT)
                 || (base_bg >= dngn.WALL_STONE_CRACKLE_1 && base_bg <= dngn.WALL_STONE_CRACKLE_4)
                 || is_torch(base_bg) || base_bg == dngn.DNGN_TRAP_HARLEQUIN)
        {
            return options.get("tile_misc_anim");
        }
        else
            return false;
    }

    function animate_cell(cell)
    {
        var base_bg = dngn.basetile(cell.bg.value);
        if (base_bg == dngn.DNGN_PORTAL_WIZARD_LAB
            || base_bg == dngn.DNGN_EXIT_NECROPOLIS
            || base_bg == dngn.DNGN_ALTAR_JIYVA
            || base_bg == dngn.DNGN_TRAP_HARLEQUIN
            || base_bg >= dngn.ARCANE_CONDUIT && base_bg < dngn.STORM_CONDUIT
            || is_torch(base_bg))
        {
            cell.bg.value = base_bg + (cell.bg.value - base_bg + 1) % dngn.tile_count(base_bg);
        }
        else if ((base_bg > dngn.DNGN_LAVA && base_bg < dngn.BLOOD) ||
                 (base_bg >= dngn.WALL_STONE_CRACKLE_1 && base_bg <= dngn.WALL_STONE_CRACKLE_4) ||
                 (base_bg >= dngn.DNGN_SILVER_STATUE && base_bg < dngn.ARCANE_CONDUIT))
        {
            cell.bg.value = base_bg + Math.floor(Math.random() * dngn.tile_count(base_bg))
        }
        else if (base_bg == dngn.DNGN_LAVA)
        {
            var tile = (cell.bg.value - base_bg) % 4;
            cell.bg.value = base_bg + (tile + 4 * global_anim_counter) % dngn.tile_count(base_bg);
        }
    }

    function DungeonViewRenderer()
    {
        cr.DungeonCellRenderer.call(this);

        this.overhangs = new Map();
        this.cols = 0;
        this.rows = 0;

        this.view = { x: 0, y: 0 };
        this.view_center = { x: 0, y: 0 };
        this.ui_state = -1;
        this.last_sent_cursor = { x: 0, y: 0 };
    }

    DungeonViewRenderer.prototype = new cr.DungeonCellRenderer();

    $.extend(DungeonViewRenderer.prototype, {
        init: function (element)
        {
            var renderer = this;
            $(element)
                .off("update_cells mousemove mouseleave mousedown")
                .on("update_cells", function (ev, cells) {
                    renderer.render_batch(cells);
                })
                .on("mousemove mouseleave mousedown", function (ev) {
                    renderer.handle_mouse(ev);
                })

            cr.DungeonCellRenderer.prototype.init.call(this, element);
        },

        handle_mouse: function (ev)
        {
            if (!options.get("tile_web_mouse_control"))
                return;
            if (ev.type === "mouseleave")
            {
                if (this.tooltip_timeout)
                {
                    clearTimeout(this.tooltip_timeout);
                    this.tooltip_timeout = null;
                }

                view_data.remove_cursor(enums.CURSOR_MOUSE);
            }
            else
            {
                const point = util.canvas_point(this.element, ev);
                if (!point || !this.cols || !this.rows)
                    return;
                const loc = {
                    x: this.grid_x.index(point.x) + this.view.x,
                    y: this.grid_y.index(point.y) + this.view.y
                };

                view_data.place_cursor(enums.CURSOR_MOUSE, loc);

                if (game.can_target())
                {
                    // XX refactor into mouse_control.js?
                    if (loc.x != this.last_sent_cursor.x
                        || loc.y != this.last_sent_cursor.y)
                    {
                        this.last_sent_cursor = {x: loc.x, y: loc.y};
                        comm.send_message("target_cursor",
                                                    this.last_sent_cursor);
                    }
                }

                if (ev.type === "mousemove")
                {

                    if (this.tooltip_timeout)
                        clearTimeout(this.tooltip_timeout);

                    var element = this.element;
                    this.tooltip_timeout = setTimeout(function () {
                        var new_ev = $.extend({}, ev, {
                            type: "cell_tooltip",
                            cell: loc
                        });
                        $(element).trigger(new_ev);
                    }, 500);
                }
                else if (ev.type === "mousedown")
                {
                    var new_ev = $.extend({}, ev, {
                        type: "cell_click",
                        cell: loc
                    });
                    $(this.element).trigger(new_ev);
                }
            }
        },

        set_size: function (c, r)
        {
            const width = c * this.cell_width;
            const height = r * this.cell_height;
            const ratio = window.devicePixelRatio;
            const mode = options.get("tile_display_mode");
            if (this.cols === c && this.rows === r && this.ratio === ratio
                && this.mode === mode
                && this.element.width === Math.floor(width * ratio)
                && this.element.height === Math.floor(height * ratio)
                && this.element.style.width === width + "px"
                && this.element.style.height === height + "px")
                return;

            this.ratio = ratio;
            this.mode = mode;
            this.overhangs.clear();
            this.cols = c;
            this.rows = r;
            this.view.x = this.view_center.x - Math.floor(c / 2);
            this.view.y = this.view_center.y - Math.floor(r / 2);
            util.init_canvas(this.element, width, height);
            this.grid_x = util.grid_axis(this.element.width, c);
            this.grid_y = util.grid_axis(this.element.height, r);
            this.init(this.element);
            this.clear(); // clear the canvas and override default alpha fill
        },

        set_view_center: function(x, y)
        {
            this.view_center.x = x;
            this.view_center.y = y;
            var old_view = this.view;
            this.view = {
                x: x - Math.floor(this.cols / 2),
                y: y - Math.floor(this.rows / 2)
            };
            this.shift(this.view.x - old_view.x, this.view.y - old_view.y);
        },

        // convert grid coordinates/dimensions to scaled canvas coordinates
        // by default, use map grid coordinates; set screen_grid to instead
        // use the visible grid (with 0,0 in the upper left of the screen)
        canvas_coords: function(cx, cy, cw, ch, screen_grid)
        {
            if (cw === undefined) cw = 1;
            if (ch === undefined) ch = 1;
            cx = cx || 0;
            cy = cy || 0;
            if (!screen_grid)
            {
                cx -= this.view.x;
                cy -= this.view.y;
            }
            const x = this.grid_x.edge(cx);
            const y = this.grid_y.edge(cy);
            return {
                col: cx, row: cy, x: x, y: y,
                width: this.grid_x.edge(cx + cw) - x,
                height: this.grid_y.edge(cy + ch) - y
            };
        },

        // Shifts the dungeon view by cx/cy cells.
        shift: function(x, y)
        {
            if ((x == 0) && (y == 0))
                return;

            if (!this.cols || !this.rows)
                return;

            // A translated bitmap may have the same total width but a
            // different sequence of cell widths. Repaint in overlap order.
            // The old bitmap also lacks clipped heads and weapons and may
            // contain fragments of sprites leaving the bottom/right edge.
            // Use what was painted, even if a map update removed the sprite.
            if ((y && this.overhangs.size) || (x && this.grid_x.fractional)
                || (y && this.grid_y.fractional))
            {
                this.overhangs.clear();
                for (let row = 0; row < this.rows; ++row)
                    for (let col = 0; col < this.cols; ++col)
                        this.render_grid_cell(col + this.view.x, row + this.view.y);
                return;
            }

            if (x > this.cols) x = this.cols;
            if (x < -this.cols) x = -this.cols;
            if (y > this.rows) y = this.rows;
            if (y < -this.rows) y = -this.rows;

            var sx, sy, dx, dy;

            if (x > 0)
            {
                sx = x;
                dx = 0;
            }
            else
            {
                sx = 0;
                dx = -x;
            }
            if (y > 0)
            {
                sy = y;
                dy = 0;
            }
            else
            {
                sy = 0;
                dy = -y;
            }

            const cw = this.cols - Math.abs(x);
            const ch = this.rows - Math.abs(y);

            let source = this.canvas_coords(sx, sy, cw, ch, true);

            if (source.width > 0 && source.height > 0)
            {
                // copy from source to dest
                // written a bit over-generally: don't really need to
                // recalculate destination size, unless this function is
                // ever used for rescaling
                let dest = this.canvas_coords(dx, dy, cw, ch, true);
                this.ctx.drawImage(this.element,
                    source.x, source.y, source.width, source.height,
                    dest.x, dest.y, dest.width, dest.height);
            }

            if (!y)
            {
                // Integer horizontal copies preserve even clipped heads.
                // Translate old footprints before linking the exposed strip
                // to any weapons which used to be clipped at its inner edge.
                const exposed = [];
                const start = x > 0 ? cw : 0;
                const end = x > 0 ? this.cols : dx;
                let overlaps = this.overhangs.size > 0;
                for (let row = 0; row < this.rows; ++row)
                    for (let col = start; col < end; ++col)
                    {
                        const cx = this.view.x + col, cy = this.view.y + row;
                        const cell = map_knowledge.get(cx, cy);
                        exposed.push({x: cx, y: cy, cell});
                        if (cell.t && (cell.t.doll || cell.t.mcache))
                            overlaps = true;
                    }
                // Plain strips are already in paint order, with no neighbours
                // to restore. Avoid building a graph or looking cells up twice.
                if (!overlaps)
                {
                    for (const loc of exposed)
                        this.render_grid_cell(loc.x, loc.y, loc.cell);
                    return;
                }
                for (const [key, box] of this.overhangs)
                {
                    box.left -= x;
                    box.right -= x;
                    box.col -= x;
                    if (box.col < 0 || box.col >= this.cols)
                    {
                        // A departing owner may leave a fragment in the copy.
                        this.overhangs.delete(key);
                        for (let j = box.top; j <= box.bottom; ++j)
                            for (let i = box.left; i <= box.right; ++i)
                                exposed.push({x: this.view.x + i, y: this.view.y + j});
                    }
                }
                this.render_batch(exposed);
                return;
            }

            // Render cells that came into view
            for (var cy = 0; cy < dy; cy++)
                for (var cx = 0; cx < this.cols; cx++)
                    this.render_grid_cell(cx + this.view.x, cy + this.view.y);

            for (var cy = dy; cy < this.rows - sy; cy++)
            {
                for (var cx = 0; cx < dx; cx++)
                    this.render_grid_cell(cx + this.view.x, cy + this.view.y);
                for (var cx = this.cols - sx; cx < this.cols; cx++)
                    this.render_grid_cell(cx + this.view.x, cy + this.view.y);
            }

            for (var cy = this.rows - sy; cy < this.rows; cy++)
                for (var cx = 0; cx < this.cols; cx++)
                    this.render_grid_cell(cx + this.view.x, cy + this.view.y);
        },

        fit_to: function(width, height, min_diameter)
        {
            var scale;
            if (this.ui_state == enums.ui.VIEW_MAP)
                scale = options.get("tile_map_scale");
            else
                scale = options.get("tile_viewport_scale");
            var tile_size = Math.floor(options.get("tile_cell_pixels")
                                * scale / 100);
            var cell_size = {
                w: Math.floor(tile_size),
                h: Math.floor(tile_size)
            };

            if (options.get("tile_display_mode") == "glyphs")
            {
                // TODO: this should rescale to ensure los, similar to tiles
                this.glyph_mode_update_font_metrics();
                this.set_cell_size(this.glyph_mode_font_width,
                                    this.glyph_mode_line_height);
            }
            else if ((min_diameter * cell_size.w > width)
                || (min_diameter * cell_size.h > height))
            {
                // TODO: this produces bad results in hybrid mode, because the
                // font size isn't appropriately updated
                // scale down if necessary, so that los is in view
                var rescale = Math.min(width / (min_diameter * cell_size.w),
                                     height / (min_diameter * cell_size.h));
                this.set_cell_size(Math.floor(cell_size.w * rescale),
                                   Math.floor(cell_size.h * rescale));
            }
            else
                this.set_cell_size(cell_size.w, cell_size.h);

            var view_width = Math.max(1, Math.floor(width / this.cell_width));
            var view_height = Math.max(1, Math.floor(height / this.cell_height));
            this.set_size(view_width, view_height);
        },

        in_view: function(cx, cy)
        {
            return (cx >= this.view.x) && (this.view.x + this.cols > cx) &&
                (cy >= this.view.y) && (this.view.y + this.rows > cy);
        },

        // render a single cell on the map grid
        render_grid_cell: function(cx, cy, map_cell, cell)
        {
            if (!this.in_view(cx, cy))
                return;
            map_cell = map_cell || map_knowledge.get(cx, cy);
            cell = cell || map_cell.t;
            let scaled = this.canvas_coords(cx, cy);
            this.grid_cell = scaled;
            try
            {
                this.render_cell(cx, cy, scaled.x, scaled.y, map_cell, cell);
                if (scaled.overhang)
                {
                    scaled.overhang.col = scaled.col;
                    this.overhangs.set(util.make_key(cx, cy), scaled.overhang);
                }
                else if (this.overhangs.size)
                    this.overhangs.delete(util.make_key(cx, cy));
            }
            finally
            {
                this.grid_cell = null;
            }
        },

        render_loc: function(x, y)
        {
            this.render_batch([{x, y}]);
        },

        // Redrawing either end of an overlap requires rebuilding both the
        // underlying pixels and the sprite. Follow chains in both directions,
        // then paint each cell once in the same order as a complete frame.
        render_batch: function(locations)
        {
            const dirty = new Set();
            const add = (x, y) => {
                if (this.in_view(x, y))
                    dirty.add((y - this.view.y) * this.cols + x - this.view.x);
            };
            for (const {x, y} of locations)
            {
                if (!this.in_view(x, y))
                    continue;
                add(x, y);
                // A newly arrived doll/weapon has no previous footprint.
                const t = map_knowledge.get(x, y).t;
                if (t && (t.doll || t.mcache))
                    for (let j = y - 1; j <= y + 1; ++j)
                        for (let i = x - 1; i <= x + 1; ++i)
                            add(i, j);
            }
            if (!dirty.size)
                return;

            const links = new Map();
            for (const box of this.overhangs.values())
            {
                const group = [];
                for (let y = Math.max(0, box.top); y <= Math.min(this.rows - 1, box.bottom); ++y)
                    for (let x = Math.max(0, box.left); x <= Math.min(this.cols - 1, box.right); ++x)
                    {
                        const index = y * this.cols + x;
                        group.push(index);
                        if (!links.has(index))
                            links.set(index, []);
                        links.get(index).push(group);
                    }
            }
            // Set iteration visits newly added neighbours as well.
            for (const index of dirty)
                if (links.has(index))
                    for (const group of links.get(index))
                        for (const neighbour of group)
                            dirty.add(neighbour);

            for (const index of Array.from(dirty).sort((a, b) => a - b))
                this.render_grid_cell(this.view.x + index % this.cols,
                                      this.view.y + Math.floor(index / this.cols));
        },

        animate: function (locations = [])
        {
            const frame = locations.slice();
            global_anim_counter++;
            if (global_anim_counter >= 65536) global_anim_counter = 0;

            for (var cy = this.view.y; cy < this.view.y + this.rows; ++cy)
                for (var cx = this.view.x; cx < this.view.x + this.cols; ++cx)
            {
                var map_cell = map_knowledge.get(cx, cy);
                var cell = map_cell.t;
                if (map_knowledge.visible(map_cell) && cell_is_animated(cell))
                {
                    animate_cell(cell);
                    frame.push({x: cx, y: cy});
                }
            }
            this.render_batch(frame);
        },

        // This is mostly here so that it can inherit cell size
        new_renderer: function(tiles)
        {
            tiles = tiles || [];
            var renderer = new cr.DungeonCellRenderer();
            var canvas = $("<canvas>");
            renderer.set_cell_size(this.cell_width,
                                   this.cell_height);
            util.init_canvas(canvas[0], this.cell_width, this.cell_height);
            renderer.init(canvas[0]);
            renderer.draw_tiles(tiles);

            return renderer;
        },

        set_ui_state: function(s)
        {
            this.ui_state = s;
        },

        update_mouse_mode: function (m)
        {
            if (!game.can_target())
                this.last_sent_cursor = { x: 0, y: 0 };
        },
    });

    var renderer = new DungeonViewRenderer();
    var anim_interval = null;

    function update_animation_interval()
    {
        if (anim_interval)
        {
            clearTimeout(anim_interval);
            anim_interval = null;
        }
        if (options.get("tile_realtime_anim"))
        {
            anim_interval = setInterval(function () {
                renderer.animate();
            }, 1000 / 4);
        }
    }

    options.add_listener(update_animation_interval);

    $(document).off("game_init.dungeon_renderer");
    $(document).on("game_init.dungeon_renderer", function () {
        renderer.cols = 0;
        renderer.rows = 0;
        renderer.view = { x: 0, y: 0 };
        renderer.view_center = { x: 0, y: 0 };

        renderer.init($("#dungeon")[0]);
    });

    $(document).off("game_cleanup.dungeon_renderer")
        .on("game_cleanup.dungeon_renderer", function () {
            if (anim_interval)
            {
                clearTimeout(anim_interval);
                anim_interval = null;
            }
        });

    /* Hack to show animations (if real-time ones are not enabled)
       even in turns where nothing else happens */
    $(document).off("text_update.dungeon_renderer")
        .on("text_update.dungeon_renderer", function () {
            renderer.animate();
        });

    return renderer;
});
