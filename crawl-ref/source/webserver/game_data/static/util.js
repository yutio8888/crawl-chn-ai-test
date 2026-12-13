define([],
function () {
    "use strict";

    var cols = {
        "black": 0,
        "blue": 1,
        "green": 2,
        "cyan": 3,
        "red": 4,
        "magenta": 5,
        "brown": 6,
        "lightgrey": 7,
        "lightgray": 7,
        "darkgrey": 8,
        "darkgray": 8,
        "lightblue": 9,
        "lightgreen": 10,
        "lightcyan": 11,
        "lightred": 12,
        "lightmagenta": 13,
        "yellow": 14,
        "h": 14,
        "white": 15,
        "w": 15
    };

    function escape_html(str) {
        return str.replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;');
    }

    // Apply terminal-cell widths to already escaped/colour-formatted HTML.
    // Leave tags/entities intact and keep nonspacing marks with their base.
    // These are the wide CJK/fullwidth ranges used by Crawl's wcwidth;
    // U+303F and the combining marks U+302A-302F/U+3099-309A are excluded.
    const wide_glyph = new RegExp(
        "<[^>]*>|&[^;]*;|[\\u1100-\\u115f\\u2329\\u232a"
        + "\\u2e80-\\u3029\\u3030-\\u303e\\u3040-\\u3098\\u309b-\\ua4cf"
        + "\\uac00-\\ud7a3\\uf900-\\ufaff\\ufe10-\\ufe19\\ufe30-\\ufe6f"
        + "\\uff01-\\uff60\\uffe0-\\uffe6\\u{20000}-\\u{2fffd}"
        + "\\u{30000}-\\u{3fffd}][\\p{Mn}\\p{Me}]*", "gu");

    function terminal_cell_html(html)
    {
        return html.replace(wide_glyph, function (glyph) {
            if (glyph[0] === "<" || glyph[0] === "&")
                return glyph;
            return '<span class="webtiles-wide">' + glyph + '</span>';
        });
    }

    function formatted_string_to_html(str, fixed_width)
    {
        // this is a bit weird because the crawl binary never closes color
        // tags in auto-generated format_string text (which is a valid color
        // string), but we don't want the crazy arbitrary nesting of spans
        // this can lead to. So it ensures that only one fg and one bg span
        // are involved at any time.
        var cur_fg = [];
        var bg_open = false; // XX nesting bg tags not handled
        var filtered = str.replace(/<?<(\/?(bg:)?[a-z]*)>?|>|&/ig, function (str, p1) {
            if (p1 === undefined)
                p1 = "";
            var closing = false;
            var bg = false;
            if (p1.match(/^\//))
            {
                p1 = p1.substr(1);
                closing = true;
            }
            if (p1.match(/^bg:/))
            {
                bg = true;
                p1 = p1.substr(3);
            }
            if (p1 in cols && !str.match(/^<</) && str.match(/>$/))
            {
                if (closing)
                {
                    if (bg && bg_open)
                    {
                        bg_open = false;
                        return "</span>";
                    }
                    else if (cur_fg.length > 0)
                    {
                        cur_fg.pop();
                        if (cur_fg.length > 0)
                        {
                            // restart the previous color
                            return "</span><span class='fg"
                                        + cur_fg[cur_fg.length - 1] + "'>";
                        }
                        else
                            return "</span>";
                    }
                    // mismatched close tag
                    return "";
                }
                else if (bg)
                {
                    var text = "<span class='bg" + cols[p1] + "'>";
                    if (bg_open)
                        text = "</span>" + text;
                    // if a fg span is currently open, close it before the
                    // new background span, and reopen it inside that span.
                    // This ensures that fg spans are always nested inside
                    // bg spans.
                    if (cur_fg.length > 0)
                    {
                        text = "</span>" + text
                                + "<span class='fg"
                                + cur_fg[cur_fg.length - 1] + "'>";
                    }
                    bg_open = true;
                    return text;
                }
                else
                {
                    var text = "<span class='fg" + cols[p1] + "'>"
                    // close out a currently open fg span, to keep only one
                    // at a time
                    if (cur_fg.length > 0)
                        text = "</span>" + text;
                    cur_fg.push(cols[p1]);
                    return text;
                }
            }
            else
            {
                if (str.match(/^<</))
                    return escape_html(str.substr(1));
                else
                    return escape_html(str);
            }
        });
        if (cur_fg.length > 0)
            filtered += "</span>";
        if (bg_open)
            filtered += "</span>";
        // TODO: eliminate empty spans?
        return fixed_width ? terminal_cell_html(filtered) : filtered;
    }

    function init_canvas(element, w, h) {
        // in an ideal world, we might be able to just apply a scale by ratio
        // here and be done with it. However, fractional pixel snapping is
        // very dicey and varied across browsers. So the scale by ratio will
        // mostly need to be manually applied when a canvas created by this
        // function is used. Things might be simpler if this value consistently
        // represented just the device vs logical pixel ratio, but aside from
        // safari, it also factors in browser zoom.
        const ratio = window.devicePixelRatio;
        element.width = Math.floor(w * ratio);
        element.height = Math.floor(h * ratio);
        // var ctx = element.getContext('2d');
        // ctx.resetTransform();
        // ctx.scale(ratio, ratio);
        element.style.width = w + 'px';
        element.style.height = h + 'px';
    }

    // One transform for both whole cells and fractional (sprite) positions.
    // Negative indices are intentional for overhangs and minimap world coords.
    function grid_axis(pixels, count)
    {
        return {
            edge: i => Math.floor(i * pixels / count),
            // Last i with floor(i * pixels / count) <= p.
            index: p => Math.ceil((Math.floor(p) + 1) * count / pixels) - 1,
            fractional: pixels % count !== 0
        };
    }

    function canvas_point(canvas, event)
    {
        const rect = canvas.getBoundingClientRect();
        const x = event.clientX - rect.left;
        const y = event.clientY - rect.top;
        if (!(x >= 0 && x < rect.width && y >= 0 && y < rect.height)
            || !canvas.width || !canvas.height)
            return null;

        // Undo roundoff from fractional CSS offsets at exact device edges.
        return {
            x: Math.min(canvas.width - 1, Math.floor(x * canvas.width / rect.width + 1e-9)),
            y: Math.min(canvas.height - 1, Math.floor(y * canvas.height / rect.height + 1e-9))
        };
    }

    function make_key(x, y) {
        // Zig-zag encode X and Y.
        x = (x << 1) ^ (x >> 31);
        y = (y << 1) ^ (y >> 31);

        // Interleave the bits of X and Y.
        x &= 0xFFFF;
        x = (x | (x << 8)) & 0x00FF00FF;
        x = (x | (x << 4)) & 0x0F0F0F0F;
        x = (x | (x << 2)) & 0x33333333;
        x = (x | (x << 1)) & 0x55555555;

        y &= 0xFFFF;
        y = (y | (y << 8)) & 0x00FF00FF;
        y = (y | (y << 4)) & 0x0F0F0F0F;
        y = (y | (y << 2)) & 0x33333333;
        y = (y | (y << 1)) & 0x55555555;

        var result = x | (y << 1);
        return result;
    }


    return {
        formatted_string_to_html: formatted_string_to_html,
        terminal_cell_html: terminal_cell_html,
        init_canvas: init_canvas,
        grid_axis: grid_axis,
        canvas_point: canvas_point,
        make_key: make_key
    };
});
