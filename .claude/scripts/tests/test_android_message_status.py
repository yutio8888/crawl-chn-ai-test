#!/usr/bin/env python3
"""Focused production-body checks for Android status and message controls.

Compile the real status producer, registry consumer, message bounds, renderer,
mouse handler and layer dispatch. Status cells use production UTF-8/chopping,
the repository fallback width table and nowrap formatter; font/JNI/GL dependencies remain
doubles. A deterministic wrapping font exercises message geometry and routing,
not FreeType/CJK glyph rasterization, GL output or actual game turns. Device
layout/font checks remain necessary for those boundaries.
"""

from pathlib import Path
import re
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_android_quickbar as quickbar


SOURCE = Path(__file__).resolve().parents[3] / "crawl-ref/source"


def body(filename: str, anchor: str) -> str:
    return quickbar.block_after((SOURCE / filename).read_text(encoding="utf-8"), anchor)


COMMON = r'''
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
using namespace std;
#define USE_TILE_LOCAL
#define __ANDROID__
const char *T_(const char *text) { return text; }
struct coord_def {
    int x, y;
    coord_def(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
};
enum {
    CK_NO_KEY = -1, CMD_REPLAY_MESSAGES = 100, CMD_RESISTS_SCREEN,
    CMD_NO_CMD, CK_MOUSE_CMD, CK_MOUSE_CLICK,
    MOUSE_MODE_COMMAND, MOUSE_MODE_TARGET, MOUSE_MODE_MORE,
    MOUSE_MODE_PROMPT, MOUSE_MODE_YESNO, MOUSE_MODE_NORMAL
};
int current_mouse_mode = MOUSE_MODE_COMMAND;
namespace mouse_control { int current_mode() { return current_mouse_mode; } }
struct wm_mouse_event {
    enum { PRESS, RELEASE, MOVE, WHEEL, LEFT, RIGHT, MIDDLE };
    int event, button, px, py;
};
int encode_command_as_key(int command) { return command + 1000; }
'''


def status_text_contract() -> str:
    # Preserve defaults from the public declarations: chop_string pads unless
    # the caller explicitly opts out. Reusing only a truncating substr double
    # would miss a full-width label overwriting the preceding status lights.
    header = (SOURCE / "unicode.h").read_text(encoding="utf-8")
    declarations = "\n".join(line for line in header.splitlines()
                             if line.startswith("string chop_string("))
    # The repository fallback wcwidth table makes cell widths deterministic;
    # this does not claim to exercise Android libc/FreeType glyph metrics.
    functions = [
        ("wcwidth.cc", "struct interval", ";"),
        ("wcwidth.cc", "static int bisearch(char32_t ucs, const struct interval *table, char32_t max)", ""),
        ("wcwidth.cc", "int wcwidth(char32_t ucs)", ""),
        ("unicode.cc", "int utf8towc(char32_t *d, const char *s)", ""),
        ("unicode.cc", "int strwidth(const char *s)", ""),
        ("unicode.cc", "int strwidth(const string &s)", ""),
        ("unicode.cc", "string chop_string(const char *s, int width, bool spaces)", ""),
        ("unicode.cc", "string chop_string(const string &s, int width, bool spaces)", ""),
    ]
    return declarations + "\n" + "\n".join(
        signature + "\n" + body(filename, signature) + suffix
        for filename, signature, suffix in functions)


def status_fixture(player: str = "") -> str:
    output = (SOURCE / "output.cc").read_text(encoding="utf-8")
    getter = quickbar.block_after(output, "static vector<status_light> _get_status_lights()")
    priority = body("status.cc", "static const vector<unsigned int> important_statuses =")
    statuses = re.findall(r"\b(?:STATUS|DUR)_[A-Z_]+\b", priority)
    return COMMON + r'''
#include <bitset>
#include <iterator>
#define PURE
#define ARRAYSZ(array) (sizeof(array) / sizeof((array)[0]))
using colour_t = int;
enum { LIGHTCYAN, GOTO_STAT };
''' + "enum { " + ", ".join(statuses) + ", STATUS_LAST_STATUS = 256 };\n" + status_text_contract() + r'''
void cprintf(const char *, ...);
struct formatted_string : string {
    formatted_string() = default;
    formatted_string(const string &text, int) : string(text) {}
    static formatted_string parse_string(const string &s) { return formatted_string(s, 0); }
    int width() const { return strwidth(*this); }
    string tostring() const { return *this; }
    void display(int = -1, int end = -1) const { if (end != 0) cprintf("%s", c_str()); }
};
static const vector<unsigned int> important_statuses =
''' + priority + ''';
class status_iterator : public iterator<forward_iterator_tag, int>
''' + body("status.h", "class status_iterator :") + ''';
status_iterator::status_iterator() : current(0), in_priority_phase(true)
''' + body("status.cc", "status_iterator::status_iterator()") + '''
status_iterator::operator bool() const
''' + body("status.cc", "status_iterator::operator bool() const") + '''
int status_iterator::operator *() const
''' + body("status.cc", "int status_iterator::operator *() const") + '''
void status_iterator::operator ++()
''' + body("status.cc", "void status_iterator::operator ++()") + '''
struct status_light
''' + quickbar.block_after(output, "struct status_light") + r''';
struct { bool redraw_status_lights = true;
''' + player + r'''
} you;
struct { coord_def hudsz = coord_def(40, 6), hudp = coord_def(1, 1); } crawl_view;
bool top_bar = true;
bool _uses_top_bar() { return top_bar; }
bool _uses_compact_hud() { return false; }
enum cursor_type { CURSOR_MOUSE = 0 };
const coord_def NO_CURSOR(-1, -1);
struct {
    bool wide = false;
    bool uses_wide_landscape_hud() const { return wide; }
    auto layout_policy() -> decltype(*this) { return *this; }
    int clear_cursor_calls = 0;
    bool is_using_small_layout() { return top_bar; }
    void place_cursor(cursor_type type, const coord_def &gc) {
        if (type == CURSOR_MOUSE && gc.x == NO_CURSOR.x && gc.y == NO_CURSOR.y)
            ++clear_cursor_calls;
    }
} tiles;
map<int, string> available_statuses;
void _add_status_light_to_out(int status, vector<status_light> &out) {
    auto it = available_statuses.find(status);
    if (it != available_statuses.end()) out.emplace_back(formatted_string(it->second, 0), status);
}
struct status_hitbox { int status, x1, x2, y; };
vector<status_hitbox> _status_hitboxes;
void clear_status_hitboxes()
''' + body("tilereg-stat.cc", "void clear_status_hitboxes()") + r'''
void record_status_hitbox(int status, int x1, int x2, int y)
''' + body("tilereg-stat.cc", "void record_status_hitbox") + r'''
struct Paint { int x, y; string text; int colour; };
int paint_colour = 0;
vector<Paint> paints;
map<pair<int, int>, char32_t> cells;
int cursor_x = 1, cursor_y = 1;
// LAYER_NORMAL get_number_of_cols() returns the message-region width even
// while CGOTOXY selects the status region. Keep these two widths independent.
int message_columns = 20;
int get_number_of_cols() { return message_columns; }
int wherex() { return cursor_x; }
int wherey() { return cursor_y; }
void move_cursor(int x, int y, int) { cursor_x = x; cursor_y = y; }
#define CGOTOXY move_cursor
string vmake_stringf(const char *format, va_list args) {
    char buffer[2048];
    vsnprintf(buffer, sizeof(buffer), format, args);
    return buffer;
}
string make_stringf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    string result = vmake_stringf(format, args);
    va_end(args);
    return result;
}
void cprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    string text = vmake_stringf(format, args);
    va_end(args);
    paints.push_back({cursor_x, cursor_y, text, paint_colour});
    // Model the actual cell writes, including later writes overwriting prior
    // text. Draw-call presence by itself cannot prove the status survived.
    const char *next = text.c_str();
    char32_t glyph;
    while (int bytes = utf8towc(&glyph, next)) {
        int width = wcwidth(glyph);
        assert(width >= 0);
        for (int i = 0; i < width; ++i) {
            assert(cursor_x >= 1 && cursor_x <= crawl_view.hudsz.x);
            cells[{cursor_x++, cursor_y}] = i == 0 ? glyph : 0;
        }
        next += bytes;
    }
}
void nowrap_eol_cprintf(const char *s, ...)
''' + body("cio.cc", "void nowrap_eol_cprintf(const char *s, ...)") + r'''
// Top-bar TouchUI dispatches CPRINTF to cprintf and NOWRAP to this production
// formatter. Unlike CPRINTF it truncates against message_columns above.
#define NOWRAP_EOL_CPRINTF nowrap_eol_cprintf
#define CPRINTF cprintf
void textcolour(int c) { paint_colour = c; }
void clear_to_end_of_line() {
    for (int x = cursor_x; x <= crawl_view.hudsz.x; ++x) cells[{x, cursor_y}] = ' ';
}
void assert_text_at(int x, int y, const string &text) {
    const char *next = text.c_str();
    char32_t glyph;
    while (int bytes = utf8towc(&glyph, next)) {
        int width = wcwidth(glyph);
        for (int i = 0; i < width; ++i) {
            pair<int, int> cell = {x++, y};
            assert(cells.at(cell) == (i == 0 ? glyph : 0));
        }
        next += bytes;
    }
}
struct status_light_area
''' + quickbar.block_after(output, "struct status_light_area") + ''';
vector<status_light_area> _status_light_areas;
static void _record_status_light(const status_light& light, int width)
''' + quickbar.block_after(output, "static void _record_status_light") + '''
static vector<status_light> _get_status_lights()
''' + getter + r'''
static void _print_status_lights(int y)
''' + quickbar.block_after(output, "static void _print_status_lights(int y)") + r'''
int opened_status = -999;
void show_topbar_status_drawer(int status) { opened_status = status; }
using command_type = int;
command_type menu_return_cmd = CMD_NO_CMD;
bool menu_return_acted = false;
int menu_open_calls = 0;
command_type show_topbar_command_menu(bool *acted) {
    ++menu_open_calls;
    if (acted) *acted = menu_return_acted;
    return menu_return_cmd;
}
struct StatRegion {
    int m_last_mouse_x = 0, m_last_mouse_y = 0;
    coord_def m_mouse_cell;
    bool allow_text_pos = true;
    bool inside(int x, int y) {
        return x >= 0 && x < crawl_view.hudsz.x && y >= 0 && y < crawl_view.hudsz.y;
    }
    bool mouse_pos(int x, int y, int &cx, int &cy) {
        cx = x; cy = y; return inside(x, y);
    }
    bool _text_mouse_pos(int x, int y, int &cx, int &cy) {
        return allow_text_pos && mouse_pos(x, y, cx, cy);
    }
    int handle_mouse(wm_mouse_event &event);
};
int StatRegion::handle_mouse(wm_mouse_event &event)
''' + body("tilereg-stat.cc", "int StatRegion::handle_mouse")


def message_fixture() -> str:
    return COMMON + r'''
#include <climits>
#include <cstdint>
#include <cstring>
struct formatted_string : string {
    using string::string;
    formatted_string() = default;
    formatted_string(const string &text) : string(text) {}
    static formatted_string parse_string(const string &text) { return text; }
    string tostring() const { return *this; }
    formatted_string substr_bytes(size_t start, size_t count) const { return substr(start, count); }
};
bool ends_with(const formatted_string &text, const string &suffix) {
    return text.size() >= suffix.size()
        && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}
struct { int game_scale = 1; } Options;
struct Density {
    int game_scale = 1;
    int apply_game_scale(int n) const
''' + body("tilesdl.h", "constexpr int apply_game_scale(int n) const") + r'''
} display_density;
float density = 1;
float jni_get_display_density() { return density; }
struct {
    bool small = true, wide = false;
    bool is_using_small_layout() { return small; }
    bool uses_wide_landscape_hud() const { return wide; }
    auto layout_policy() -> decltype(*this) { return *this; }
} tiles;
struct Font {
    int height = 14, cell = 7;
    bool oversize = false;
    vector<coord_def> text_positions;
    vector<formatted_string> rendered_labels;
    unsigned char_height() const { return height; }
    unsigned string_height(const formatted_string &text) const {
        return height * (1 + count(text.begin(), text.end(), '\n'));
    }
    unsigned string_width(const formatted_string &text) const {
        size_t maximum = 0, line = 0;
        for (char c : text) {
            if (c == '\n') { maximum = max(maximum, line); line = 0; }
            else ++line;
        }
        return cell * max(maximum, line);
    }
    // Match the relevant FT split contract: unsigned limits, and empty output
    // when there is not even one line. Precise glyph/word wrapping is not
    // simulated; fixed ASCII cells cover the caller's size/hitbox invariants.
    formatted_string split(const formatted_string &text, unsigned width, unsigned max_height) {
        assert(width < 100000 && max_height < 100000); // reject signed underflow
        if (max_height < unsigned(height) || width < unsigned(cell)) return {};
        if (oversize) return text; // a font cannot always fit an ellipsis/glyph
        size_t columns = width / cell;
        size_t max_lines = max_height / height;
        string result;
        size_t lines = 1, col = 0;
        for (char c : text) {
            if (col == columns) {
                if (++lines > max_lines) break;
                result += '\n'; col = 0;
            }
            result += c; ++col;
        }
        return result;
    }
    void render_textblock(int, int, const vector<char32_t> &, const vector<uint8_t> &,
                          int, int, bool) {}
    void render_string(int x, int y, const formatted_string &text) {
        text_positions.emplace_back(x, y); rendered_labels.push_back(text);
    }
};
struct VColour { VColour(int = 0, int = 0, int = 0, int = 0) {} };
struct Rect { int x1, y1, x2, y2; };
vector<Rect> shapes;
struct ShapeBuffer {
    void add(int x1, int y1, int x2, int y2, VColour) { shapes.push_back({x1, y1, x2, y2}); }
    void draw() {}
};
struct GL { void reset_transform() {} } gl, *glmanager = &gl;
enum { WHITE = 15 };
struct Region {
    virtual int handle_mouse(wm_mouse_event &) = 0;
    virtual ~Region() = default;
};
struct TextRegion : Region { static TextRegion *cursor_region; };
TextRegion *TextRegion::cursor_region = nullptr;
struct MessageRegion : TextRegion {
    Font *m_font;
    bool m_overlay = true;
    int mx = 20, my = 2, sx = 10, sy = 450, ex = 710, ey = 480;
    int ox = 0, oy = 0, cursor_x = 0, cursor_y = 0;
    string m_alt_text;
    VColour m_overlay_col;
    vector<char32_t> cbuf = vector<char32_t>(1000, ' ');
    vector<uint8_t> abuf = vector<uint8_t>(1000, 0);
    explicit MessageRegion(Font *font) : m_font(font) {}
    bool inside(int x, int y) { return x >= sx && x < ex && y >= sy && y < ey; }
    bool history_button_bounds(coord_def &start, coord_def &end, formatted_string &label) const;
    int handle_mouse(wm_mouse_event &event) override;
    void render();
};
bool MessageRegion::history_button_bounds(coord_def &start, coord_def &end,
                                           formatted_string &label) const
''' + body("tilereg-msg.cc", "bool MessageRegion::history_button_bounds") + r'''
int MessageRegion::handle_mouse(wm_mouse_event &event)
''' + body("tilereg-msg.cc", "int MessageRegion::handle_mouse") + r'''
void MessageRegion::render()
''' + body("tilereg-msg.cc", "void MessageRegion::render()") + r'''
struct { bool window_landscape = false; } layout_env;
const auto android_layout_env() -> decltype(layout_env) { return layout_env; }
struct Layer { vector<Region *> m_regions; };
struct TilesFramework {
    int m_active_layer = 0;
    struct { int sx = 0; bool contains(int, int) const { return true; } } m_content;
    vector<Layer> m_layers = vector<Layer>(1);
    int handle_quick_row_mouse(wm_mouse_event &) { return 0; }
    int handle_android_hud_overlay_mouse(wm_mouse_event &) { return 0; }
    int handle_mouse(wm_mouse_event &event);
};
int TilesFramework::handle_mouse(wm_mouse_event &event)
''' + body("tilesdl.cc", "int TilesFramework::handle_mouse") + r'''
struct Dungeon : Region {
    int calls = 0;
    int handle_mouse(wm_mouse_event &) override { ++calls; return 9000; }
};
'''


def top_bar_layout_fixture() -> str:
    return COMMON + r'''
#include <climits>
#include <cstdint>
#define ASSERT(x) assert(x)
static const int ENV_SHOW_DIAMETER = 17;
static const int GXM = 80, GYM = 70;
static const int map_stat_margin = 4;
static const int min_stat_height = 13;
static const int min_cjk_sidebar_cols = 14;
static const int min_top_bar_text_rows = 6;
static const int max_top_bar_text_rows = 7;

template <typename T = int>
using fixedp = double;

struct VColour { int a = 0; };
struct {
    int species = 1;
} you;
namespace species { bool is_valid(int s) { return s > 0; } }
bool in_headless_mode() { return false; }

float display_dpi = 2.625f;
float jni_get_display_density() { return display_dpi; }
struct HiDPIState {
    int game_scale = 2;
    constexpr int apply_game_scale(int n) const
''' + body("tilesdl.h", "constexpr int apply_game_scale(int n) const") + r'''
} display_density;

struct {
    double tile_map_scale = 0.5;
    double tile_viewport_scale = 1.0;
    int tile_cell_pixels = 32;
    int tile_use_small_layout = 0;
    int tile_sidebar_pixels = 32;
    int game_scale = 2;
    int msg_min_height = 7;
    int msg_max_height = 10;
    int view_max_width = 33;
    int view_max_height = 21;
    VColour tile_overlay_col;
    int tile_overlay_alpha_percent = 50;
    bool tile_force_overlay = false;
    int tile_min_stat_width_characters = 42;
} Options;

struct {
    coord_def viewsz, msgsz, hudsz, termsz;
    int init_calls = 0;
    void init_view() { ++init_calls; }
} crawl_view;

int end_calls = 0;
void end(int, bool, const char *) { ++end_calls; }

struct LayoutFont {
    int cw = 12, ch = 26;
    int char_width() const { return cw; }
    int max_width(int n) const { return cw * n; }
};

struct AndroidOverlayRect
''' + body("tilesdl.h", "struct AndroidOverlayRect") + r''';
struct AndroidLayoutEnv
''' + body("syscalls.h", "struct AndroidLayoutEnv") + r''';
AndroidLayoutEnv layout_env = {};
const AndroidLayoutEnv& android_layout_env() { return layout_env; }
static int _android_dp(int dp)
''' + body("tilesdl.cc", "static int _android_dp(int dp)\n") + r'''

struct LayoutPolicy {
    enum class Hud { AndroidStacked, AndroidSide };
    Hud hud() const {
        return layout_env.window_landscape ? Hud::AndroidSide : Hud::AndroidStacked;
    }
    bool m_wide_landscape = false;
    void update_landscape_hud(int width, int height, bool fits)
''' + body("layout-policy.cc", "void LayoutPolicy::update_landscape_hud(") + r'''
    bool uses_wide_landscape_hud() const
''' + body("layout-policy.h", "bool uses_wide_landscape_hud() const") + r'''
    bool uses_overlay_messages() const
''' + body("layout-policy.cc", "bool AndroidPortraitLayoutPolicy::uses_overlay_messages() const") + r'''
    bool top_hud = true;
    bool legacy_tabs = false;
    void update(int, int, int, int, int) {}
    bool uses_legacy_tabbed_sidebar() const { return legacy_tabs; }
    bool uses_top_hud() const { return top_hud; }
};

struct LayoutRegion {
    int sx = 0, sy = 0, ex = 0, ey = 0, ox = 0, oy = 0;
    int dx = 1, dy = 1, mx = 0, my = 0, wx = 0, wy = 0;
    int tile_iw = 0, tile_ih = 0;
    bool enabled = true, overlay = false, small_layout = false;
    LayoutFont region_font;

    const LayoutFont &font() const { return region_font; }
    int grid_width_to_pixels(int x) const { return x * dx; }
    int grid_height_to_pixels(int y) const { return y * dy; }
    void set_enabled(bool e) { enabled = e; }
    void set_overlay(bool o, const VColour &) { overlay = o; }
    void set_small_layout(bool s, const coord_def &) { small_layout = s; }
    void place(int x, int y, int margin = 0) {
        sx = x; sy = y; ox = oy = margin;
        ex = sx + wx; ey = sy + wy;
    }
    void resize(int x, int y) { mx = x; my = y; wx = x * dx; wy = y * dy; }
    void resize_to_fit(int w, int h) {
        if (w < 0 || h < 0) {
            mx = wx = my = wy = 0;
            ex = sx;
            ey = sy;
            return;
        }
        int inner_x = w - 2 * ox;
        int inner_y = h - 2 * oy;
        mx = dx > 0 ? inner_x / dx : 0;
        my = dy > 0 ? inner_y / dy : 0;
        wx = ox * 2 + mx * dx;
        wy = oy * 2 + my * dy;
        ex = sx + w;
        ey = sy + h;
    }
};

static int round_up_to_multiple(int a, int b)
''' + body("tilesdl.cc", "static int round_up_to_multiple(int a, int b)") + r'''

static int top_bar_message_height_limit(int win_w, int win_h,
                                        int min_top_bar_h,
                                        int preferred_h, int one_row_h)
''' + body("tilesdl.cc", "static int top_bar_message_height_limit(int win_w, int win_h,") + r'''

struct TilesFramework {
    coord_def m_windowsz{540, 840};
    bool m_map_mode_enabled = false;
    bool m_small_layout = true;
    bool m_has_spells = true;
    bool m_has_abilities = true;
    bool m_quick_row_spells = false;
    bool m_quick_row_abilities = false;
    bool m_quick_row_shown = false;
    int m_stat_x_divider = 0;
    int m_stat_col = 0;
    int quick_row_y = -1;
    int statcol_fallback_calls = 0;
    LayoutPolicy *m_layout_policy = nullptr;
    LayoutFont *m_stat_font = nullptr;
    LayoutFont *m_msg_font = nullptr;
    LayoutRegion *m_region_tile = nullptr;
    LayoutRegion *m_region_msg = nullptr;
    LayoutRegion *m_region_stat = nullptr;
    LayoutRegion *m_region_tab = nullptr;
    LayoutRegion *m_region_crt = nullptr;
    LayoutRegion *m_region_quick_spl = nullptr;
    LayoutRegion *m_region_quick_abl = nullptr;
    map<int, LayoutRegion *> m_tabs;
    typedef map<int, LayoutRegion *>::iterator tab_iterator;

    bool is_using_small_layout() const { return m_small_layout; }
    bool is_cjk_primary_font() const { return true; }
    int layout_tab_margin() const { return 0; }
    void layout_statcol() { ++statcol_fallback_calls; }
    void quick_row_live_lists(bool &spells, bool &abilities) {
        spells = m_has_spells;
        abilities = m_has_abilities;
    }
    void place_quick_row(int row_y, bool spells, bool abilities) {
        quick_row_y = row_y;
        m_region_quick_spl->place(0, row_y, 0);
        m_region_quick_abl->place(0, row_y, 0);
        m_region_quick_spl->resize(spells ? 1 : 0, spells ? 1 : 0);
        m_region_quick_abl->resize(abilities ? 1 : 0, abilities ? 1 : 0);
    }

    AndroidOverlayRect m_left_hud, m_content, m_right_hud;
    bool m_android_overlay_captured = false;
    void update_android_geometry()
''' + body("tilesdl.cc", "void TilesFramework::update_android_geometry()") + r'''
    void layout_android_side(int quick_height)
''' + body("tilesdl.cc", "void TilesFramework::layout_android_side(") + r'''
    void do_layout()
''' + body("tilesdl.cc", "void TilesFramework::do_layout()") + r'''
};
'''


class AndroidMessageStatusTests(unittest.TestCase):
    def run_cpp(self, source: str) -> None:
        quickbar.TargetingSafetyTests.run_cpp(self, source)

    def test_message_resize_reserves_cursor_without_redrawing(self) -> None:
        window = body("message.cc", "class message_window")
        methods = ("void end_display_repeat()", "void advance_lines(int n)",
                   "void resize()", "void scroll(int n)", "void place_cursor()", "void show()")
        self.run_cpp(COMMON + r'''
enum { GOTO_MSG, LIGHTGREY };
int w = 40, h = 7, paints, x, y;
void textcolour(int) {}
void cgotoxy(int col, int row, int) {
    assert(col > 0 && col <= w && row > 0 && row <= h);
    x = col; y = row;
}
struct formatted_string {
    int length;
    int width() const { return length; }
    void clear() { length = 0; }
};
struct Window {
    vector<formatted_string> lines;
    int next_line, temp_line, input_line, repeated_row;
    int repeated_width = 40, repeated_height = 7;
    int height() const { return h; }
    int width() const { return w; }
    int out_width() const { return w; }
    void out_line(const formatted_string &, int row) {
        assert(++paints <= h && row < h);
    }
''' + "\n".join(sig + quickbar.block_after(window, sig) for sig in methods) + r'''
};
int main() {
    Window win;
    for (int cycle = 0; cycle < 10; ++cycle) {
        // small_more permits the last row to be occupied.
        win.lines = {{1}, {2}, {3}, {4}, {5}, {6}, {30}};
        win.next_line = 7; win.temp_line = 6; win.input_line = 4;
        win.repeated_row = 6;
        w = 12; h = 3; paints = 0;
        win.show();
        assert(paints == h && x == 1 && y == h);
        assert(win.lines.size() == 3 && win.lines[0].length == 6);
        assert(win.lines[1].length == 30 && !win.lines[2].length);
        assert(win.next_line == 2 && win.temp_line == 1 && !win.input_line);
        assert(win.repeated_row == -1);
        w = 40; h = 7; paints = 0;
        win.show();
        assert(x == 31 && y == 2 && win.next_line == 2);
        h = 2;
        win.scroll(1);
        assert(win.next_line == 1 && win.lines[0].length == 30);
        w = 10; h = 1; paints = 0;
        win.show();
        assert(x == w && y == 1 && win.lines[0].length == 30);
    }
}
''')

    def test_empty_hud_does_not_clamp_crt_cursor(self) -> None:
        goto = body("output.cc", "static void _cgotoxy_touchui(")
        self.run_cpp(COMMON + r'''
enum { TOUCH_S_TOPBAR, GOTO_STAT, GOTO_CRT };
int TOUCH_UI_STATE, row;
struct { coord_def hudsz; } crawl_view;
void cgotoxy(int, int y, int) { assert(y > 0); row = y; }
void move_cursor(int x, int y, int region)
''' + quickbar.block_after(goto, "if (_uses_top_bar())") + r'''
int main() {
    move_cursor(1, 7, GOTO_CRT);
    assert(row == 7);
    move_cursor(1, 7, GOTO_STAT);
    assert(row == 1);
    crawl_view.hudsz.y = 3;
    move_cursor(1, 7, GOTO_STAT);
    assert(row == 3);
}
''')

    def test_wheel_deltas_bypass_pointer_hit_test(self) -> None:
        handler = body("ui.cc", "bool UIRoot::on_event(")
        guard = handler[1:handler.index("    if (event_filter")]
        self.run_cpp(COMMON + r'''
enum { WME_MOUSEBUTTONDOWN, WME_MOUSEBUTTONUP, WME_MOUSEMOTION, WME_MOUSEWHEEL };
struct Event { int type; struct { int px, py; } mouse_event; };
struct {
    int left;
    bool contains_point(int x, int y) { return x >= left && y >= 0 && y < 250; }
} m_region;
bool blocked(Event event) {
''' + guard + r'''
    return false;
}
int main() {
    for (int left : {0, 148}) {
        m_region.left = left;
        for (int dy : {-1, 1})
            assert(!blocked({WME_MOUSEWHEEL, {0, dy}}));
        assert(blocked({WME_MOUSEBUTTONDOWN, {left - 1, 10}}));
        assert(!blocked({WME_MOUSEBUTTONUP, {left, 10}}));
        assert(blocked({WME_MOUSEMOTION, {left, 250}}));
    }
}
''')

    def test_compact_weapon_width_matches_printed_name(self) -> None:
        output = (SOURCE / "output.cc").read_text(encoding="utf-8")
        row = output[output.index("    // Row 4: Weapon + Quiver"):
                     output.index("    // On seven-row layouts")]
        self.run_cpp(COMMON + r'''
#define PURE
#define ARRAYSZ(array) (sizeof(array) / sizeof((array)[0]))
enum { DESC_PLAIN, HUD_CAPTION_COLOUR, LIGHTGREY, GOTO_STAT };
''' + status_text_contract() + r'''
struct item_def {
    string display_name;
    char slot = 'a';
    mutable int name_calls = 0;
    string name(int description, bool terse) const {
        assert(description == DESC_PLAIN && terse);
        ++name_calls;
        return display_name;
    }
};
struct {
    const item_def *main_hand = nullptr, *off_hand = nullptr;
    const item_def *weapon() const { return main_hand; }
    const item_def *offhand_weapon() const { return off_hand; }
    string unarmed_attack_name() const { return "unarmed"; }
} you;
struct { coord_def hudsz = coord_def(60, 7); } crawl_view;
struct { int uc_colour = 0; } form;
auto get_form() -> decltype(&form) { return &form; }
int wielded_weapon_colour(const item_def &) { return 0; }
void textcolour(int) {}
int cursor_x = 1, cursor_y = 1;
int quiver_column = -1;
string printed_weapon;
void move_cursor(int x, int y, int) { cursor_x = x; cursor_y = y; }
#define CGOTOXY move_cursor
string make_stringf(const char *format, ...) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    return buffer;
}
void cprintf(const char *format, const char *text) {
    assert(string(format) == "%s" && cursor_y == 4);
    printed_weapon += text;
    cursor_x += strwidth(text);
    assert(cursor_x <= crawl_view.hudsz.x + 1);
}
#define CPRINTF cprintf
static void _print_weapon_name(const item_def &weapon, int width)
''' + body("output.cc", "static void _print_weapon_name(") + r'''
static void _print_unarmed_name()
''' + body("output.cc", "static void _print_unarmed_name()") + r'''
// Replace the UI dispatch only; the name printer and measured row are real.
static void _print_stats_wp(int y, int width = -1) {
    assert(y == 4);
    const item_def *held = you.weapon() ? you.weapon() : you.offhand_weapon();
    if (held) _print_weapon_name(*held, width);
    else _print_unarmed_name();
}
static void _print_stats_qv(int y, int x) {
    assert(y == 4);
    quiver_column = x;
}
static void render_weapon_row() {
    const int hud_width = crawl_view.hudsz.x;
    const int field_gap = 2;
''' + row + r'''
}
int main() {
    struct sample { string name; int hud_width, quiver_x; string printed; };
    const vector<sample> samples = {
        {"axe", 60, 12, "a) axe    "},
        {"ordinary battleaxe", 60, 23, "a) ordinary battleaxe"},
        {"中文中文中文", 60, 17, "a) 中文中文中文"},
        {"ordinary battleaxe", 20, 12, "a) ordinar"},
    };
    for (const auto &sample : samples) {
        for (bool offhand : {false, true}) {
            item_def held;
            held.display_name = sample.name;
            you.main_hand = offhand ? nullptr : &held;
            you.off_hand = offhand ? &held : nullptr;
            crawl_view.hudsz.x = sample.hud_width;
            printed_weapon.clear();
            quiver_column = -1;
            render_weapon_row();
            // Independently specified columns and output verify cell widths,
            // the display-name arguments, truncation and the two-cell gap.
            assert(quiver_column == sample.quiver_x);
            assert(printed_weapon == sample.printed);
            assert(cursor_x <= quiver_column - 1);
            assert(held.name_calls == 2); // measurement and the real printer
        }
    }
    you.main_hand = you.off_hand = nullptr;
    crawl_view.hudsz.x = 20;
    printed_weapon.clear();
    render_weapon_row();
    assert(quiver_column == 12);
    assert(printed_weapon == "-) unarmed          ");
}
''')

    def test_status_count_digit_transitions_and_full_row_hitbox(self) -> None:
        self.run_cpp(status_fixture() + r'''
int main() {
    StatRegion region;
    for (int count : {0, 1, 9, 10, 11, 99, 100, 101}) {
        available_statuses.clear();
        for (int i = 0; i < count; ++i) available_statuses[100 + i] = "s" + to_string(i);
        vector<status_light> ordered = _get_status_lights();
        for (int width = 1; width <= 100; ++width) {
            crawl_view.hudsz.x = width;
            message_columns = max(1, width / 2);
            paints.clear();
            _print_status_lights(3);
            assert(!you.redraw_status_lights);
            // Independent exhaustive candidate search verifies the greatest
            // prefix that fits, including hidden counts growing 9 -> 10.
            size_t visible = 0;
            for (size_t candidate = 0; candidate <= ordered.size(); ++candidate) {
                int occupied = 0;
                for (size_t i = 0; i < candidate; ++i) occupied += ordered[i].text.size() + 1;
                int hidden = ordered.size() - candidate;
                string label = hidden ? "[All statuses +" + to_string(hidden) + "]"
                                      : "[All statuses]";
                if (occupied + int(label.size()) <= width) visible = candidate;
            }
            int hidden = ordered.size() - visible;
            string label = hidden ? "[All statuses +" + to_string(hidden) + "]"
                                  : "[All statuses]";
            label = label.substr(0, width);
            assert(paints.size() == visible + 1);
            assert(paints.back().text == label);
            assert_text_at(paints.back().x, paints.back().y, label);
            assert(paints.back().x + int(label.size()) - 1 == width);
            assert(_status_hitboxes.size() == visible + 1);
            for (size_t i = 0; i < visible; ++i) {
                assert(paints[i].text == ordered[i].text);
                assert_text_at(paints[i].x, paints[i].y, ordered[i].text);
                assert(_status_hitboxes[i].status == ordered[i].status);
                assert(_status_hitboxes[i].x2 < paints.back().x - 1);
            }
            const auto &fallback = _status_hitboxes.back();
            assert(fallback.status == -1 && fallback.x1 == 0 && fallback.x2 == width - 1);
            assert(fallback.y == 2);
            // Execute the real consumer at every column: the first matching
            // individual box wins; whitespace and the button open the full list.
            for (int x = 0; x < width; ++x) {
                int expected = -1;
                for (size_t i = 0; i < visible; ++i)
                    if (x >= _status_hitboxes[i].x1 && x <= _status_hitboxes[i].x2)
                        expected = _status_hitboxes[i].status;
                wm_mouse_event event{wm_mouse_event::PRESS, wm_mouse_event::LEFT, x, 2};
                opened_status = -999;
                assert(region.handle_mouse(event) == CK_NO_KEY);
                assert(opened_status == expected);
            }
        }
    }
}
''')

    def test_status_and_button_survive_padding_and_narrower_message_width(self) -> None:
        self.run_cpp(status_fixture() + r'''
int main() {
    // These are production Unicode functions, including the public default.
    assert(chop_string("x", 4) == "x   ");
    assert(chop_string("x", 4, false) == "x");
    assert(chop_string("中文", 3) == "中 ");
    assert(chop_string("中文", 3, false) == "中");
    assert(strwidth("中文") == 4);
    available_statuses[DUR_CONF] = "confused";
    available_statuses[DUR_HASTE] = "haste";
    available_statuses[200] = "中文";
    crawl_view.hudsz.x = 60;
    for (int msg_width : {1, 8, 20, 40, 60, 100}) {
        message_columns = msg_width;
        paints.clear(); cells.clear();
        _print_status_lights(3);
        assert(paints.size() == 4);
        assert(paints[0].text == "confused");
        assert(paints[1].text == "haste");
        assert(paints[2].text == "中文");
        assert(paints[3].text == "[All statuses]");
        const int button_x = 60 - strwidth("[All statuses]") + 1;
        assert(paints[3].x == button_x);
        assert(paints[2].x + strwidth(paints[2].text) < button_x);
        assert_text_at(1, 3, "confused");
        assert_text_at(10, 3, "haste");
        assert_text_at(16, 3, "中文");
        assert_text_at(button_x, 3, "[All statuses]");
        // Verify that NOWRAP is genuinely different from CPRINTF in this
        // fixture, so changing the production sink back cannot falsely pass.
        paints.clear();
        CGOTOXY(button_x, 4, GOTO_STAT);
        NOWRAP_EOL_CPRINTF("%s", "[All statuses]");
        if (msg_width <= 40) assert(paints.back().text.empty());
        if (msg_width == 100) assert(paints.back().text == "[All statuses]");
    }
}
''')

    def test_status_priority_order_and_registry_clearing_across_empty_layouts(self) -> None:
        self.run_cpp(status_fixture() + r'''
int main() {
    available_statuses[DUR_HASTE] = "haste";
    available_statuses[200] = "ordinary";
    available_statuses[DUR_CONF] = "confused";
    crawl_view.hudsz.x = 26;
    _print_status_lights(3);
    assert(_status_hitboxes.front().status == DUR_CONF);
    assert(paints.front().text == "confused");
    assert(paints.back().text == "[All statuses +2]");
    paints.clear();
    crawl_view.hudsz.x = 60;
    _print_status_lights(3);
    assert(_status_hitboxes[0].status == DUR_CONF);
    assert(_status_hitboxes[1].status == DUR_HASTE);
    assert(_status_hitboxes[2].status == 200);
    available_statuses.clear();
    paints.clear();
    _print_status_lights(4);
    assert(_status_hitboxes.size() == 1 && _status_hitboxes[0].status == -1);
    assert(_status_hitboxes[0].y == 3);
    assert(paints.size() == 1 && paints[0].text == "[All statuses]");
    // The early return for an already-empty non-top-bar HUD must also clear
    // a previous layout's full-row box, not just its individual statuses.
    top_bar = false;
    paints.clear();
    _print_status_lights(4);
    assert(_status_hitboxes.empty());
    assert(paints.empty());
    record_status_hitbox(200, 1, 8, 3);
    _print_status_lights(4);
    assert(_status_hitboxes.empty());
}
''')

    def test_history_geometry_render_and_hidden_modes(self) -> None:
        self.run_cpp(message_fixture() + r'''
int main() {
    Font font;
    MessageRegion region(&font);
    coord_def start, end;
    formatted_string label;
    for (float dpi : {0.75f, 1.0f, 2.625f, 3.375f}) {
        for (int scale : {1, 2, 3}) {
            for (int font_height : {8, 14, 28, 70, 140}) {
                density = dpi;
                Options.game_scale = display_density.game_scale = scale;
                font.height = font_height;
                font.cell = max(1, font_height / 2);
                region.ex = region.sx + 1080 / scale;
                region.sy = 1000 / scale;
                assert(region.history_button_bounds(start, end, label));
                int touch_pixels = int(ceil(48 * dpi));
                assert((end.x - start.x) * scale >= touch_pixels);
                assert((end.y - start.y) * scale >= touch_pixels);
                assert(start.x >= region.sx && start.y >= 0);
                assert(end.x == region.ex && end.y == region.sy);
                assert(!label.empty());
                assert(font.string_width(label) <= unsigned(end.x - start.x));
                assert(font.string_height(label) <= unsigned(end.y - start.y));
                shapes.clear();
                font.text_positions.clear();
                font.rendered_labels.clear();
                region.render();
                assert(shapes.size() == 1); // blank message buffer has no overlay background
                assert(shapes[0].x1 == start.x && shapes[0].y1 == start.y);
                assert(shapes[0].x2 == end.x && shapes[0].y2 == end.y);
                assert(font.rendered_labels.size() == 1 && font.rendered_labels[0] == label);
                assert(font.text_positions[0].x >= start.x && font.text_positions[0].y >= start.y);
                assert(font.text_positions[0].x + int(font.string_width(label)) <= end.x);
                assert(font.text_positions[0].y + int(font.string_height(label)) <= end.y);
            }
        }
    }
    density = 1;
    Options.game_scale = display_density.game_scale = 1;
    font.height = 14; font.cell = 7;
    region.sx = 10; region.ex = 710; region.sy = 450;
    for (int mode : {MOUSE_MODE_TARGET, MOUSE_MODE_MORE, MOUSE_MODE_PROMPT,
                     MOUSE_MODE_YESNO, MOUSE_MODE_NORMAL}) {
        current_mouse_mode = mode;
        assert(!region.history_button_bounds(start, end, label));
        shapes.clear(); region.render(); assert(shapes.empty());
    }
    current_mouse_mode = MOUSE_MODE_COMMAND;
    region.m_overlay = false;
    assert(!region.history_button_bounds(start, end, label));
    region.m_overlay = true; tiles.small = false;
    assert(!region.history_button_bounds(start, end, label));
    tiles.small = true; region.mx = 0;
    assert(!region.history_button_bounds(start, end, label));
    region.mx = 20; region.my = 0;
    assert(!region.history_button_bounds(start, end, label));
    region.my = 2; region.ex = region.sx + 47;
    assert(!region.history_button_bounds(start, end, label));
    region.ex = 710; region.sy = 47;
    assert(!region.history_button_bounds(start, end, label));
    // Positive touch dimensions do not guarantee a line of large text fits.
    font.height = 80; font.cell = 40; region.sy = 60;
    assert(!region.history_button_bounds(start, end, label));
    region.sy = 450; region.ex = region.sx + 48; font.height = 160;
    assert(!region.history_button_bounds(start, end, label));
    font.height = 14; font.cell = 7; font.oversize = true;
    region.ex = region.sx + 48;
    assert(!region.history_button_bounds(start, end, label));
}
''')

    def test_history_click_edges_consume_other_events_and_preserve_plain_messages(self) -> None:
        # The fixture uses the actual normal-layer order. Reverse dispatch must
        # reach the message control before any dungeon action is considered.
        initialise = body("tilesdl.cc", "bool TilesFramework::initialise()")
        self.assertLess(
            initialise.index("m_layers[LAYER_NORMAL].m_regions.push_back(m_region_tile)"),
            initialise.index("m_layers[LAYER_NORMAL].m_regions.push_back(m_region_msg)"))
        self.run_cpp(message_fixture() + r'''
int main() {
    Font font;
    MessageRegion region(&font);
    Dungeon dungeon;
    TilesFramework framework;
    framework.m_layers[0].m_regions = {&dungeon, &region};
    coord_def start, end;
    formatted_string label;
    assert(region.history_button_bounds(start, end, label));
    for (int type : {wm_mouse_event::PRESS, wm_mouse_event::RELEASE,
                     wm_mouse_event::MOVE, wm_mouse_event::WHEEL}) {
        for (int button : {wm_mouse_event::LEFT, wm_mouse_event::RIGHT, wm_mouse_event::MIDDLE}) {
            for (coord_def point : {start, coord_def(end.x - 1, end.y - 1)}) {
                wm_mouse_event event{type, button, point.x, point.y};
                int expected = type == wm_mouse_event::PRESS && button == wm_mouse_event::LEFT
                    ? encode_command_as_key(CMD_REPLAY_MESSAGES) : CK_NO_KEY;
                assert(region.handle_mouse(event) == expected);
                dungeon.calls = 0;
                assert(framework.handle_mouse(event) == (expected == CK_NO_KEY ? 0 : expected));
                assert(dungeon.calls == 0);
            }
        }
    }
    // Right/bottom are exclusive; the overlay itself retains its old behavior
    // away from the explicit history control.
    for (coord_def point : {coord_def(start.x - 1, start.y),
                           coord_def(start.x, start.y - 1),
                           coord_def(end.x, start.y), coord_def(start.x, end.y)}) {
        wm_mouse_event event{wm_mouse_event::PRESS, wm_mouse_event::LEFT, point.x, point.y};
        assert(region.handle_mouse(event) == 0);
        dungeon.calls = 0;
        assert(framework.handle_mouse(event) == 9000 && dungeon.calls == 1);
    }
    region.m_overlay = false;
    tiles.wide = true;
    region.sx = 248; region.ex = 1032; region.ox = 120;
    region.sy = 632; region.ey = 752; region.my = 6;
    assert(region.history_button_bounds(start, end, label));
    assert(start.x >= region.ex - region.ox && end.x == region.ex);
    assert(start.y >= region.sy && end.y == region.ey && end.y - start.y >= 48);
    shapes.clear();
    region.render();
    assert(shapes.size() == 3 && shapes[0].y1 == region.sy && shapes[0].y2 == region.ey);
    assert(shapes[1].y2 == region.sy + 1 && shapes[2].x1 == start.x);
    wm_mouse_event history{wm_mouse_event::PRESS, wm_mouse_event::LEFT, start.x, start.y};
    dungeon.calls = 0;
    assert(framework.handle_mouse(history) == encode_command_as_key(CMD_REPLAY_MESSAGES));
    history.event = wm_mouse_event::RELEASE;
    assert(framework.handle_mouse(history) == 0 && dungeon.calls == 0);
    tiles.wide = false;
    for (int mode : {MOUSE_MODE_COMMAND, MOUSE_MODE_TARGET, MOUSE_MODE_MORE}) {
        current_mouse_mode = mode;
        for (int type : {wm_mouse_event::PRESS, wm_mouse_event::RELEASE, wm_mouse_event::MOVE}) {
            for (int button : {wm_mouse_event::LEFT, wm_mouse_event::RIGHT, wm_mouse_event::MIDDLE}) {
                wm_mouse_event event{type, button, region.sx, region.sy};
                bool accepts = mode == MOUSE_MODE_COMMAND && type == wm_mouse_event::PRESS
                    && button == wm_mouse_event::LEFT;
                assert(region.handle_mouse(event) == (accepts
                    ? encode_command_as_key(CMD_REPLAY_MESSAGES) : 0));
                event.px = region.ex;
                assert(region.handle_mouse(event) == 0);
            }
        }
    }
}
''')

    def test_top_bar_message_height_matrix_and_invariants(self) -> None:
        self.run_cpp(top_bar_layout_fixture() + r'''
struct Case {
    const char *name;
    int win_w, win_h;
    int stat_dy, msg_dy;
    double viewport_scale;
    float dpi;
    int game_scale;
    int msg_min_height;
    bool expect_top_bar;
    int min_msg_rows, max_msg_rows;
    int min_tile_dy;
    bool expect_quick_row;
};

int main() {
    LayoutPolicy policy;
    LayoutFont stat_font, msg_font;
    LayoutRegion tile, msg, stat, tab, crt, qspl, qabl;
    TilesFramework tiles;
    tiles.m_layout_policy = &policy;
    tiles.m_stat_font = &stat_font;
    tiles.m_msg_font = &msg_font;
    tiles.m_region_tile = &tile;
    tiles.m_region_msg = &msg;
    tiles.m_region_stat = &stat;
    tiles.m_region_tab = &tab;
    tiles.m_region_crt = &crt;
    tiles.m_region_quick_spl = &qspl;
    tiles.m_region_quick_abl = &qabl;

    const Case matrix[] = {
        // 20:9 1080x2400 portrait (game_scale=2)
        {"20:9 portrait + compact kb (100% font)",   540,  840, 16, 26, 1.00, 2.625f, 2,  7, true,  7,  7, 28, true},
        {"20:9 portrait + compact kb (tall CJK)",    540,  820, 18, 30, 1.00, 2.625f, 2,  7, true,  7,  7, 25, true},
        {"20:9 portrait + full kb (100% font)",      540,  680, 16, 26, 1.00, 2.625f, 2,  7, true,  7,  7, 19, true},
        {"20:9 portrait + full kb (tall CJK)",       540,  650, 18, 30, 1.00, 2.625f, 2,  7, true,  7,  7, 15, true},
        {"20:9 portrait + no kb",                    540, 1140, 16, 28, 1.00, 2.625f, 2,  7, true,  7,  7, 32, true},
        // 16:9 1080x1920 portrait (game_scale=2)
        {"16:9 portrait + compact kb",               540,  610, 16, 28, 1.00, 3.000f, 2,  7, true,  7,  7, 14, true},
        {"16:9 portrait + full kb (win_h < win_w)",  540,  480, 16, 28, 1.00, 3.000f, 2,  7, true,  5,  5, 12, false},
        {"16:9 portrait + full kb (tall CJK)",       540,  475, 18, 30, 1.00, 3.000f, 2,  7, true,  5,  5, 11, false},
        // 720p 720x1280 portrait (game_scale=1)
        {"720p portrait + compact kb",               720,  760, 20, 35, 1.32, 2.000f, 1,  7, true,  7,  7, 17, true},
        {"720p portrait + full kb",                  720,  640, 20, 35, 1.32, 2.000f, 1,  7, true,  6,  6, 17, false},
        // 912x1728 portrait (Waydroid 2x scale, game_scale=1)
        {"912x1728 portrait + compact kb",           912, 1200, 22, 36, 1.60, 2.250f, 1,  7, true,  7,  7, 41, true},
        // Landscape phones keep compact 1/8 cap so dungeon stays visible
        {"20:9 landscape + no kb",                  1200,  540, 16, 28, 1.00, 2.625f, 2,  7, true,  2,  2, 18, true},
        {"20:9 landscape + soft kb",                1200,  270, 16, 28, 1.00, 2.625f, 2,  7, true,  1,  1,  7, false},
        {"16:9 landscape + soft kb",                 960,  250, 16, 28, 1.00, 3.000f, 2,  7, true,  1,  1,  6, false},
        {"16:9 landscape + tall kb",                 960,  200, 16, 28, 1.00, 3.000f, 2,  7, true,  1,  1,  4, false},
        // Split-screen and extreme short surfaces
        {"20:9 split-screen + kb",                   540,  275, 16, 28, 1.00, 2.625f, 2,  7, true,  1,  1,  8, false},
        {"tiny square split-screen",                 170,  170, 16, 28, 1.00, 2.625f, 2,  7, true,  1,  1,  1, false},
        {"impossible short landscape fallback",      960,  140, 16, 28, 1.00, 3.000f, 2,  7, false, 0, 99,  1, false},
        // Custom user msg_min_height values
        {"custom smaller msg_min_height=4",          540,  820, 16, 28, 1.00, 2.625f, 2,  4, true,  4,  4, 31, true},
        {"custom larger msg_min_height=12 (tall)",   540, 1140, 16, 28, 1.00, 2.625f, 2, 12, true, 12, 12, 32, true},
        {"custom huge msg_min_height=30 (capped)",   540,  820, 16, 28, 1.00, 2.625f, 2, 30, true,  9,  9, 22, true},
    };

    for (const Case &c : matrix) {
        tiles.m_windowsz = coord_def(c.win_w, c.win_h);
        tiles.statcol_fallback_calls = 0;
        tiles.quick_row_y = -1;
        end_calls = 0;
        stat.dx = 10; stat.dy = c.stat_dy;
        msg.dx = 12; msg.dy = c.msg_dy;
        tab.dx = 32; tab.dy = 32;
        crt.dx = 10; crt.dy = 16;
        Options.tile_viewport_scale = c.viewport_scale;
        Options.game_scale = display_density.game_scale = c.game_scale;
        Options.msg_min_height = c.msg_min_height;
        display_dpi = c.dpi;

        tiles.do_layout();

        assert(end_calls == 0);
        const bool used_top_bar = (tiles.statcol_fallback_calls == 0);
        assert(used_top_bar == c.expect_top_bar);
        assert(tiles.m_quick_row_shown == c.expect_quick_row);
        if (!used_top_bar) {
            assert(!tiles.m_quick_row_shown);
            assert(qspl.mx == 0 && qspl.my == 0);
            assert(qabl.mx == 0 && qabl.my == 0);
            assert(stat.ox == 0 && stat.oy == 0);
            assert(msg.ox == 0 && msg.oy == 0);
            continue;
        }
        assert(msg.my >= c.min_msg_rows && msg.my <= c.max_msg_rows);
        assert(crawl_view.msgsz.y == msg.my);
        assert(tile.dy >= c.min_tile_dy);
        assert(tile.tile_ih >= ENV_SHOW_DIAMETER * tile.dy);
        // Verify strict non-overlapping top-to-bottom partition:
        // dungeon [0..tile_ih] -> msg [msg.sy..msg.ey] -> stat [stat.sy..stat.ey] -> quick_row [quick_row_y..win_h]
        const int quick_h = tiles.m_quick_row_shown ? qspl.dy : 0;
        assert(tile.sy + (tile.wy - tile.tile_ih) / 2 == 0);
        assert(tile.tile_ih == msg.sy);
        assert(msg.ey == stat.sy);
        assert(stat.ey == c.win_h - quick_h);
        assert(stat.sx == 0 && stat.ex == c.win_w);
        assert(msg.sx == 0 && msg.ex == c.win_w);
        assert(stat.oy >= 2);
        assert(stat.ox >= 4 && stat.ox <= (c.win_w - stat.dx) / 2);
        assert(msg.ox == stat.ox && msg.oy == 0);
        assert(stat.my >= min_top_bar_text_rows && stat.my <= max_top_bar_text_rows);
        if (tiles.m_quick_row_shown)
            assert(tiles.quick_row_y == c.win_h - quick_h);
        // On portrait/tall surfaces, the 48dp message history button above msg.sy still fits.
        const int touch = display_density.apply_game_scale(
            static_cast<int>(ceil(48 * c.dpi)) + c.game_scale - 1);
        if (c.min_msg_rows >= 5)
            assert(msg.sy >= touch);
    }

    // Surface-local physical pixels to game coordinates, including
    // asymmetric safe areas and same-Surface switches to a floating IME.
    you.species = 1;
    for (int scale : {1, 2, 3}) {
        display_dpi = 3;
        Options.game_scale = display_density.game_scale = scale;
        Options.tile_viewport_scale = 2;
        layout_env = {true, AndroidLayoutEnv::SIDE_WINGS, 456, 576, 540, 588, 0, 6};
        for (int dp : {360, 320}) {
            tiles.m_windowsz = {2400 / scale, dp * 3 / scale};
            tiles.do_layout();
            const auto &content = tiles.m_content;
            assert(content.sx == 456 / scale && content.ex == 1860 / scale);
            assert(tiles.m_left_hud.ey == (dp * 3 - 576) / scale);
            assert(stat.sx == content.ex && stat.ex == tiles.m_windowsz.x);
            assert(stat.ey == (dp * 3 - 588) / scale);
            assert(msg.sx == content.sx && msg.ex == content.ex);
            assert(crt.sx == content.sx && crt.ex == content.ex);
            assert(crawl_view.termsz.x == crt.mx && crawl_view.termsz.y == crt.my);
            assert(tile.tile_iw >= 17 * tile.dx && tile.tile_ih >= 17 * tile.dy);
            assert(tile.tile_ih <= msg.sy);
            assert(tiles.m_quick_row_shown == (dp == 360));
            if (tiles.m_quick_row_shown) {
                assert(tile.dx * scale >= 42);
                assert(qspl.dy * scale == 144 && msg.ey == tiles.quick_row_y);
                assert(tiles.quick_row_y + qspl.dy == content.ey);
            }
        }
        tiles.m_windowsz = {1500 / scale, 1080 / scale};
        tiles.do_layout();
        assert(!tiles.m_quick_row_shown && tile.dx * 17 <= tiles.m_content.width());
        layout_env = {true, AndroidLayoutEnv::OVERLAY_FULL_KB, 0, 0, 0, 0, 720, 6};
        you.species = 0;
        tiles.do_layout();
        assert(crt.ey == 360 / scale && crt.ey == tiles.m_content.ey);
        assert(crt.sx == 0 && crt.ex == tiles.m_windowsz.x);
        assert(!tiles.m_left_hud.valid() && !tiles.m_right_hud.valid());
        you.species = 1;
        layout_env.overlay_bottom_px = 721;
        tiles.do_layout();
        assert(crt.ey == tiles.m_windowsz.y - (721 + scale - 1) / scale);
        assert(msg.sx == 0 && msg.ex == tiles.m_windowsz.x && msg.ey == crt.ey);
        assert(stat.mx == 0);
        layout_env.control_mode = AndroidLayoutEnv::NONE;
        tiles.do_layout();
        assert(tiles.m_left_hud.valid() && tiles.m_right_hud.valid());
        assert(crt.sx > 0 && crt.ey == tiles.m_windowsz.y);
    }

    // 1280x800dp, 240dp wings plus 8dp edge guards. The tier also
    // adapts to taller fonts and loss of usable space during rotation.
    display_dpi = 2;
    Options.game_scale = display_density.game_scale = 2;
    layout_env = {true, AndroidLayoutEnv::SIDE_WINGS, 496, 640, 496, 640, 0, 6};
    tiles.m_windowsz = {1280, 800};
    Options.tile_viewport_scale = 1.0;
    stat.dx = 10; stat.dy = 20;
    for (int lines : {6, 5, 4, 3}) {
        msg.dy = (800 - 48 - 17 * 24) / lines;
        tiles.do_layout();
        assert(policy.uses_wide_landscape_hud() == (lines >= 4));
        assert(msg.overlay == (lines < 4));
        assert(msg.sx == 248 && msg.ex == 1032 && stat.mx == 24 && stat.my == 24);
        assert(tile.tile_ih == msg.sy && msg.ey == tiles.quick_row_y);
        assert(tiles.quick_row_y == 752 && qspl.dy == 48);
        if (lines >= 4) {
            assert(msg.my == lines && tile.dx >= 24);
            assert(msg.ox >= 48 && msg.ey - msg.sy == lines * msg.dy);
            assert(crawl_view.msgsz.y == lines);
        }
    }
    msg.dy = 20;
    tiles.do_layout();
    assert(!msg.overlay && msg.my == 6);
    // Volume-key steps below 24dp must change the rendered grid in both directions.
    for (double zoom : {0.7, 0.6, 0.5, 0.6, 0.7, 1.0}) {
        Options.tile_viewport_scale = zoom;
        tiles.do_layout();
        assert(policy.uses_wide_landscape_hud() && msg.my == 6);
        assert(tile.dx == int(Options.tile_cell_pixels * zoom) && tile.dy == tile.dx);
    }
    layout_env.control_mode = AndroidLayoutEnv::NONE;
    tiles.do_layout();
    assert(policy.uses_wide_landscape_hud() && tiles.m_left_hud.width() == 240);
    assert(tiles.m_content.width() == 800 && tiles.m_right_hud.width() == 240);
    // Fold open with four direct actions. Neither the wing corners nor
    // the reserved log/quick row can clip a full 17x17 viewport.
    tiles.m_windowsz = {960, 720};
    layout_env = {true, AndroidLayoutEnv::SIDE_WINGS, 376, 480, 376, 480, 0, 4};
    tiles.do_layout();
    assert(policy.uses_wide_landscape_hud() && tiles.m_content.width() == 584);
    assert(tiles.m_left_hud.ey == 480 && stat.ey == 480);
    assert(tile.dx >= 24 && tile.tile_iw >= 17 * tile.dx && tile.tile_ih >= 17 * tile.dy);
    assert(msg.my == 6 && msg.ey == tiles.quick_row_y && tiles.quick_row_y == 672);

    // A restore button (96 physical pixels) reserves only the left corner.
    layout_env = {true, AndroidLayoutEnv::NONE, 0, 96, 0, 0, 0, 6};
    tiles.do_layout();
    assert(tiles.m_left_hud.ey == 672 && stat.ey == 720 && tiles.m_content.ey == 720);
    layout_env.left_h = 0;
    tiles.do_layout();
    assert(tiles.m_left_hud.ey == 720);

    // Disable the keyboard, then resize through a handheld and
    // a narrow split. Stale occupation and overlay values must be ignored.
    layout_env = {true, AndroidLayoutEnv::NONE, 376, 480, 376, 480, 320, 6};
    for (auto size : {coord_def(960, 720), coord_def(914, 411),
                      coord_def(640, 320), coord_def(420, 360)}) {
        tiles.m_windowsz = size;
        tiles.do_layout();
        const auto &left = tiles.m_left_hud, &right = tiles.m_right_hud;
        assert(left.valid() && left.sy == 0 && left.ey == size.y);
        assert(right.valid() && right.sy == 0 && right.ey == size.y);
        assert(stat.sx == right.sx && stat.ey == size.y && stat.my == size.y / stat.dy);
        assert(left.ex == tiles.m_content.sx && right.sx == tiles.m_content.ex);
        assert(tiles.m_content.ey == size.y && tiles.m_content.width() >= 17 * 14);
        assert(policy.uses_wide_landscape_hud() && !msg.overlay && msg.my >= 2);
        assert(msg.ey == tiles.quick_row_y && tiles.quick_row_y == size.y - 48);
        assert(tiles.m_quick_row_shown && qspl.dy == 48);
        assert(tile.tile_iw >= 17 * tile.dx && tile.tile_ih >= 17 * tile.dy);
    }
    // Out-of-order Surface and layout callbacks during a split resize.
    layout_env = {true, AndroidLayoutEnv::SIDE_WINGS, 376, 800, 376, 800, 0, 4};
    tiles.do_layout();
    assert(tiles.m_left_hud.valid() && tiles.m_right_hud.valid());
    assert(stat.mx > 0 && stat.my > 0);
    assert(tile.tile_iw >= 17 * tile.dx && tile.tile_ih >= 17 * tile.dy);
    tiles.m_windowsz = {914, 411};
    layout_env = {true, AndroidLayoutEnv::SIDE_WINGS, 376, 480, 376, 480, 0, 6};
    tiles.do_layout();
    assert(!policy.uses_wide_landscape_hud() && msg.overlay && msg.my == 2 && !msg.ox);
    tiles.m_windowsz = {800, 1280};
    layout_env = {};
    tiles.do_layout();
    assert(!policy.uses_wide_landscape_hud() && msg.ey == stat.sy);

    // Tall narrow split after the keyboard has reverted to the dock.
    tiles.m_windowsz = {320, 840};
    layout_env.control_mode = AndroidLayoutEnv::BOTTOM_DOCK;
    Options.tile_viewport_scale = 2;
    tiles.do_layout();
    assert(msg.ey == stat.sy && stat.mx > 0 && stat.my > 0);
    assert(tile.tile_iw >= 17 * tile.dx && tile.tile_ih >= 17 * tile.dy);

    // Direct boundary, single-row floor, 3:2 transition, and overflow checks.
    assert(top_bar_message_height_limit(540, 360, 100, 196, 28) == 120); // exact 3:2 -> relaxed (360/3)
    assert(top_bar_message_height_limit(540, 359, 100, 196, 28) == 44);  // >3:2 -> compact (359/8)
    assert(top_bar_message_height_limit(960, 200, 100, 196, 40) == 40);  // single-row floor when one_row > win_h/8
    assert(top_bar_message_height_limit(540, 200, 100, 196, 80) == 80);  // single-row floor when one_row > relaxed cap
    assert(top_bar_message_height_limit(540, 800, 100, 0, 28) == 0);     // zero preferred
    assert(top_bar_message_height_limit(540, 800, 100, -10, 28) == 0);   // negative preferred clamped
    assert(top_bar_message_height_limit(540, 800, 100, 100, 0) == 100);  // zero one_row, no div-by-zero
    assert(top_bar_message_height_limit(0, 0, 100, 196, 28) == 28);      // zero window
    assert(top_bar_message_height_limit(-100, -100, 100, 196, 28) == 28);// negative window
    // Large values must not overflow 32-bit int cross-multiplication.
    assert(top_bar_message_height_limit(INT_MAX, INT_MAX, 100, 500, 28) == 500);
    assert(top_bar_message_height_limit(INT_MAX, 1000, 100, 500, 28) == 125);
    assert(top_bar_message_height_limit(1000, INT_MAX, 100, 500, 28) == 500);
}
''')


    def test_android_topbar_consumes_events_and_clears_dungeon_cursor(self) -> None:
        self.run_cpp(status_fixture() + r'''
int main() {
    StatRegion region;
    crawl_view.hudsz = coord_def(40, 6);
    _print_status_lights(6);

    // MOVE, RELEASE, and right-click inside top HUD must clear CURSOR_MOUSE
    // and return CK_NO_KEY so events never leak into DungeonRegion below.
    for (wm_mouse_event ev : vector<wm_mouse_event>{
             {wm_mouse_event::MOVE, wm_mouse_event::LEFT, 35, 5},
             {wm_mouse_event::RELEASE, wm_mouse_event::LEFT, 35, 5},
             {wm_mouse_event::PRESS, wm_mouse_event::RIGHT, 35, 5},
         }) {
        tiles.clear_cursor_calls = 0;
        menu_open_calls = 0;
        opened_status = -999;
        assert(region.handle_mouse(ev) == CK_NO_KEY);
        assert(tiles.clear_cursor_calls == 1);
        assert(menu_open_calls == 0);
        assert(opened_status == -999);
    }

    // Padding inside StatRegion (outside _text_mouse_pos) still consumes event.
    region.allow_text_pos = false;
    tiles.clear_cursor_calls = 0;
    {
        wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 39, 5};
        assert(region.handle_mouse(ev) == CK_NO_KEY);
        assert(tiles.clear_cursor_calls == 1);
    }
    region.allow_text_pos = true;

    // Closing the command menu without acting must return CK_NO_KEY (not 0),
    // preventing the tap from falling through to DungeonRegion.
    tiles.clear_cursor_calls = 0;
    menu_open_calls = 0;
    menu_return_cmd = CMD_NO_CMD;
    menu_return_acted = false;
    {
        wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 10, 1};
        assert(region.handle_mouse(ev) == CK_NO_KEY);
        assert(menu_open_calls == 1);
        assert(tiles.clear_cursor_calls == 1);
    }

    // Acting inside the drawer returns CK_MOUSE_CMD; selecting a command encodes it.
    menu_return_acted = true;
    {
        wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 10, 1};
        assert(region.handle_mouse(ev) == CK_MOUSE_CMD);
    }
    menu_return_cmd = CMD_RESISTS_SCREEN;
    menu_return_acted = false;
    {
        wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 10, 1};
        assert(region.handle_mouse(ev) == encode_command_as_key(CMD_RESISTS_SCREEN));
    }

    // Non-command modes (e.g. MORE/YESNO) still return 0 so global dismissal works.
    current_mouse_mode = MOUSE_MODE_YESNO;
    tiles.clear_cursor_calls = 0;
    {
        wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 10, 1};
        assert(region.handle_mouse(ev) == 0);
        assert(tiles.clear_cursor_calls == 0);
    }
    current_mouse_mode = MOUSE_MODE_COMMAND;
}
''')

    def test_dungeon_region_inside_matches_viewport_clip_bounds(self) -> None:
        self.run_cpp(COMMON + r'''
struct DungeonRegion {
    int sx = 0, sy = 0, wx = 0, wy = 0;
    int tile_iw = 0, tile_ih = 0;
    bool inside(int x, int y);
};
bool DungeonRegion::inside(int x, int y)
''' + body("tilereg-dgn.cc", "bool DungeonRegion::inside(int x, int y)") + r'''

int main() {
    // Uninitialized zero-sized viewport rejects all coordinates.
    DungeonRegion zero;
    assert(!zero.inside(0, 0));

    // Desktop layout: clip_x = 0, clip_y = 0, visible [0, 800) x [0, 600).
    DungeonRegion desktop;
    desktop.tile_iw = 800;
    desktop.tile_ih = 600;
    desktop.wx = 864;
    desktop.wy = 672;
    desktop.sx = -(desktop.wx - desktop.tile_iw) / 2;
    desktop.sy = -(desktop.wy - desktop.tile_ih) / 2;
    assert(desktop.inside(0, 0));
    assert(desktop.inside(799, 599));
    assert(!desktop.inside(-1, 0));
    assert(!desktop.inside(0, -1));
    assert(!desktop.inside(800, 300));
    assert(!desktop.inside(400, 600));

    // Android portrait top-HUD layout: top_bar_h = 240, tile_ih = 760,
    // visible dungeon [0, 1080) x [240, 1000).
    DungeonRegion portrait;
    portrait.tile_iw = 1080;
    portrait.tile_ih = 760;
    portrait.wx = 1152;
    portrait.wy = 832;
    portrait.sx = -(portrait.wx - portrait.tile_iw) / 2;
    portrait.sy = 240 - (portrait.wy - portrait.tile_ih) / 2;
    // Top HUD pixels (including top padding and status bar) must NOT be inside.
    assert(!portrait.inside(500, 0));
    assert(!portrait.inside(1050, 239));
    // First pixel below top HUD and bottom visible strip [760..999] ARE inside.
    assert(portrait.inside(0, 240));
    assert(portrait.inside(1079, 240));
    assert(portrait.inside(540, 850));
    assert(portrait.inside(1079, 999));
    // Message region below dungeon must NOT be inside.
    assert(!portrait.inside(540, 1000));

    // Short landscape centred viewport with horizontal margins:
    // win_w = 1200, tile_iw = 900 -> clip_x = 150, clip_y = 120, tile_ih = 300.
    DungeonRegion landscape;
    landscape.tile_iw = 900;
    landscape.tile_ih = 300;
    landscape.wx = 960;
    landscape.wy = 360;
    landscape.sx = (1200 - landscape.tile_iw) / 2 - (landscape.wx - landscape.tile_iw) / 2;
    landscape.sy = 120 - (landscape.wy - landscape.tile_ih) / 2;
    assert(!landscape.inside(149, 200));
    assert(landscape.inside(150, 120));
    assert(landscape.inside(1049, 419));
    assert(!landscape.inside(1050, 200));
    assert(!landscape.inside(600, 119));
    assert(!landscape.inside(600, 420));
}
''')

    def test_android_stat_row_pixel_hitbox_alignment(self) -> None:
        self.run_cpp(COMMON + r'''
#include <climits>
#include <cstdint>
#define ASSERT(x) assert(x)
enum { CURSOR_MOUSE = 0, NO_CURSOR = -1 };
struct {
    bool small = true;
    int clear_cursor_calls = 0;
    bool is_using_small_layout() const { return small; }
    void place_cursor(int, int type) {
        if (type == NO_CURSOR) ++clear_cursor_calls;
    }
} tiles;
struct GLManager {
    int device = 1;
    int logical = 1;
    static constexpr int clamp_pixels(int64_t n)
''' + body("tilesdl.h", "static constexpr int clamp_pixels(int64_t n)") + r'''
    constexpr int logical_to_device(int n) const
''' + body("tilesdl.h", "constexpr int logical_to_device(int n) const") + r'''
};
GLManager gl_instance;
GLManager *glmanager = &gl_instance;
struct Font {
    unsigned int w = 8, h = 16;
    unsigned int char_width(bool = true) const { return w; }
    unsigned int char_height(bool = true) const { return h; }
};
struct status_hitbox { int status, x1, x2, y; };
vector<status_hitbox> _status_hitboxes;
int opened_status = -999;
int menu_open_calls = 0;
using command_type = int;
void show_topbar_status_drawer(int status) { opened_status = status; }
command_type show_topbar_command_menu(bool *) {
    ++menu_open_calls;
    return CMD_NO_CMD;
}
struct StatRegion {
    int sx = 0, sy = 0, ex = 0, ey = 0;
    int ox = 0, oy = 0, dx = 8, dy = 16, mx = 0, my = 0;
    int m_last_mouse_x = 0, m_last_mouse_y = 0;
    coord_def m_mouse_cell;
    Font m_font;
    Font &font() { return m_font; }
    bool inside(int x, int y);
    bool mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy);
    bool _text_mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy);
    int handle_mouse(wm_mouse_event &event);
};
bool StatRegion::inside(int x, int y)
''' + body("tilereg.cc", "bool Region::inside(int x, int y)") + r'''
bool StatRegion::mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy)
''' + body("tilereg.cc", "bool Region::mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy)") + r'''
bool StatRegion::_text_mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy)
''' + body("tilereg-stat.cc", "bool StatRegion::_text_mouse_pos(int mouse_x, int mouse_y, int &cx, int &cy)") + r'''
int StatRegion::handle_mouse(wm_mouse_event &event)
''' + body("tilereg-stat.cc", "int StatRegion::handle_mouse(wm_mouse_event &event)") + r'''

static int tap_kind(StatRegion &r, int px, int py) {
    opened_status = -999;
    menu_open_calls = 0;
    wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, px, py};
    int res = r.handle_mouse(ev);
    assert(res == CK_NO_KEY);
    if (opened_status != -999) {
        assert(menu_open_calls == 0);
        return 2; // status drawer
    }
    if (menu_open_calls == 1)
        return 1; // command menu
    assert(menu_open_calls == 0);
    return 0; // padding / ignored (consumed)
}

static void check_scale(int device, int logical, unsigned int cw, unsigned int ch) {
    gl_instance.device = device;
    gl_instance.logical = logical;

    StatRegion r;
    r.m_font.w = cw;
    r.m_font.h = ch;
    r.dx = (cw * logical + device - 1) / device;
    r.dy = (ch * logical + device - 1) / device;
    r.sx = 0;
    r.sy = 673;
    r.ox = 8;
    r.oy = 4;
    r.mx = (gl_instance.logical_to_device(540 - 2 * r.ox)) / (int)cw;
    r.my = (gl_instance.logical_to_device(r.dy * 6)) / (int)ch;
    r.ex = 540;
    r.ey = r.sy + 2 * r.oy + r.dy * 6;
    assert(r.my == 6);
    assert(r.mx >= 20);

    const int status_row = 5;
    const int hb_x1 = r.mx - 10;
    const int hb_x2 = r.mx - 1;
    _status_hitboxes = {{42, hb_x1, hb_x2, status_row}};

    // Pick a logical X guaranteed inside the hitbox and one outside it.
    int in_x = -1, out_x = -1;
    for (int lx = r.sx; lx < r.ex; ++lx) {
        int rel_x = lx - r.ox - r.sx;
        if (rel_x < 0) continue;
        int col = gl_instance.logical_to_device(rel_x) / (int)cw;
        if (col == hb_x1 + 1 && in_x < 0) in_x = lx;
        if (col == 0 && out_x < 0) out_x = lx;
    }
    assert(in_x >= 0 && out_x >= 0);

    // Every vertical pixel from top padding through bottom padding must map to
    // its exact containing rendered text row without half-cell rounding shift.
    for (int ly = r.sy; ly < r.ey; ++ly) {
        int rel_y = ly - r.oy - r.sy;
        int cx = -1, cy = -1;
        bool ok = r._text_mouse_pos(in_x, ly, cx, cy);
        if (rel_y < 0) {
            assert(!ok);
            assert(tap_kind(r, in_x, ly) == 0);
            continue;
        }
        int expected_row = gl_instance.logical_to_device(rel_y) / (int)ch;
        if (expected_row >= r.my) {
            assert(!ok);
            assert(tap_kind(r, in_x, ly) == 0);
            continue;
        }
        assert(ok && cy == expected_row);
        int expected_kind = (expected_row == status_row) ? 2 : 1;
        assert(tap_kind(r, in_x, ly) == expected_kind);
        if (expected_kind == 2)
            assert(opened_status == 42);
        assert(tap_kind(r, out_x, ly) == 1);
    }

    // Left and right padding consume taps without opening either drawer/menu.
    int mid_status_y = r.sy + r.oy + r.dy * status_row + r.dy / 2;
    assert(tap_kind(r, r.sx, mid_status_y) == 0);
    assert(tap_kind(r, r.sx + r.ox - 1, mid_status_y) == 0);
    assert(tap_kind(r, r.ex - 1, mid_status_y) == 0);

    // Check first/last horizontal pixel of the status hitbox and 1px outside.
    int first_hb_x = -1, last_hb_x = -1;
    for (int lx = r.sx + r.ox; lx < r.ex; ++lx) {
        int col = gl_instance.logical_to_device(lx - r.ox - r.sx) / (int)cw;
        if (col >= hb_x1 && col <= hb_x2) {
            if (first_hb_x < 0) first_hb_x = lx;
            last_hb_x = lx;
        }
    }
    assert(first_hb_x > r.sx + r.ox);
    assert(tap_kind(r, first_hb_x - 1, mid_status_y) == 1);
    assert(tap_kind(r, first_hb_x, mid_status_y) == 2);
    assert(tap_kind(r, last_hb_x, mid_status_y) == 2);
    if (last_hb_x + 1 < r.ex)
        assert(tap_kind(r, last_hb_x + 1, mid_status_y) == 0);
}

int main() {
    // 1x portrait 540x840 (cell 8x16), including exact boundary pixels.
    check_scale(1, 1, 8, 16);
    {
        gl_instance.device = 1;
        gl_instance.logical = 1;
        StatRegion r;
        r.m_font.w = 8; r.m_font.h = 16;
        r.dx = 8; r.dy = 16; r.sx = 0; r.sy = 673; r.ox = 8; r.oy = 4;
        r.mx = 65; r.my = 6; r.ex = 540; r.ey = 777;
        _status_hitboxes = {{7, 55, 64, 5}};
        const int x = r.sx + r.ox + 56 * r.dx;
        // Row 4: [741, 756] -> command menu (never status drawer).
        assert(tap_kind(r, x, 741) == 1);
        assert(tap_kind(r, x, 749) == 1);
        assert(tap_kind(r, x, 756) == 1);
        // Row 5 (status): [757, 772] -> status drawer (including bottom half).
        assert(tap_kind(r, x, 757) == 2 && opened_status == 7);
        assert(tap_kind(r, x, 765) == 2 && opened_status == 7);
        assert(tap_kind(r, x, 772) == 2 && opened_status == 7);
        // Bottom padding: [773, 776] -> ignored/consumed.
        assert(tap_kind(r, x, 773) == 0);
        assert(tap_kind(r, x, 776) == 0);
        // Right-hand HUD: same status row, different origin and width.
        r.sx = 640; r.sy = 0; r.ex = 800; r.ey = 104; r.mx = 18;
        _status_hitboxes = {{7, 0, 5, 5}};
        assert(tap_kind(r, 648, 84) == 2 && opened_status == 7);
        assert(tap_kind(r, 696, 84) == 1);
        assert(tap_kind(r, 648, 83) == 1);
        // Adjacent wide sidebar rows use the measured cell, including the
        // final pixel of each double-width light and the menu row above.
        r.sx = 1032; r.ex = 1280; r.ey = 480; r.ox = 4; r.oy = 0;
        r.m_font.w = r.dx = 10; r.m_font.h = r.dy = 20;
        r.mx = 24; r.my = 24;
        _status_hitboxes = {{7, 0, 5, 14}, {9, 0, 3, 15}, {-1, 0, 23, 23}};
        assert(tap_kind(r, 1036, 279) == 1);
        assert(tap_kind(r, 1095, 299) == 2 && opened_status == 7);
        assert(tap_kind(r, 1096, 299) == 1);
        assert(tap_kind(r, 1036, 300) == 2 && opened_status == 9);
        assert(tap_kind(r, 1275, 479) == 2 && opened_status == -1);
    }
    // 2x HiDPI exact multiple, 1.5x fractional scale, and 2x odd cell size.
    check_scale(2, 1, 16, 32);
    check_scale(3, 2, 12, 24);
    check_scale(2, 1, 15, 31);
}
''')

    def test_wheel_notches_and_popup_width_in_game_pixels(self) -> None:
        wheel = body("windowmanager-sdl.cc", "static void _translate_wheel_event(")
        for axis in "xy":
            self.assertIn(f"_scale_wheel_delta(sdl_event.{axis})", wheel)
        render = body("ui.cc", "void UIRoot::render()")
        modal = quickbar.block_after(render, "if (should_render_current_regions && has_layout()")
        self.assertLess(modal.index("tiles.render_android_hud_overlays(true)"), modal.index("sides.draw()"))
        self.assertIn("sides.add(0, 0, m_region.x, m_h, shade)", render)
        self.assertIn("sides.add(m_region.x + m_region.width, 0, m_w, m_h, shade)", render)
        self.assertLess(render.index("sides.draw()"), render.index("scissor_stack.push(m_region)"))
        for method in ("_get_preferred_size", "_allocate_region", "get_max_child_size"):
            self.assertIn("tiles.android_popup_width(", body("ui.cc", "Popup::" + method + "("))
        self.assertNotIn("android_popup_width", body("viewmap.cc", "class UIMapView"))
        self.run_cpp(COMMON + r'''
struct { int game_scale = 1; } Options;
struct {
    int game_scale = 1;
    constexpr int apply_game_scale(int n) const
''' + body("tilesdl.h", "constexpr int apply_game_scale(int n) const") + r'''
} display_density;
float jni_get_display_density() { return 2.625f; }
int _android_dp(int dp)
''' + body("tilesdl.cc", "static int _android_dp(int dp)\n{") + r'''
int delta_scaled(int delta)
''' + body("windowmanager-sdl.cc", "static int _scale_wheel_delta(") + r'''
struct { bool window_landscape; } env;
auto android_layout_env() -> decltype(env) { return env; }
struct {
    coord_def m_windowsz;
    int width(int width) const
''' + body("tilesdl.cc", "int TilesFramework::android_popup_width(") + r'''
} tiles;
int main() {
    for (int scale : {1, 2, 3, 4}) {
        Options.game_scale = display_density.game_scale = scale;
        for (int n = -16; n <= 16; ++n)
            assert(delta_scaled(n) == (n == 0 ? 0 : (n < 0 ? -1 : 1) * max(1, abs(n) / scale)));
        env.window_landscape = true;
        tiles.m_windowsz.y = _android_dp(600);
        assert(tiles.width(_android_dp(950)) == _android_dp(640));
        assert(tiles.width(_android_dp(560)) == _android_dp(560));
        tiles.m_windowsz.y = _android_dp(411);
        assert(tiles.width(_android_dp(800)) == _android_dp(800));
        env.window_landscape = false;
        tiles.m_windowsz.y = _android_dp(1280);
        assert(tiles.width(_android_dp(800)) == _android_dp(800));
    }
}
''')

    def test_font_scale_reflows_only_automatic_reading_sizes(self) -> None:
        activity = body("android-project/app/src/main/java/org/develz/crawl/DungeonCrawlStoneSoup.java",
                        "void onConfigurationChanged(")
        self.assertIn("nativeRequestRedraw(fontChanged)", activity)
        request = body("syscalls.cc", "DungeonCrawlStoneSoup_nativeRequestRedraw(")
        self.assertIn("layout_changed = true", request)
        self.assertNotIn("Options.", request)
        startup = body("startup.cc", "static void _post_init(")
        self.assertLess(startup.index("read_init_file(true)"), startup.index("record_android_font_options()"))
        self.assertIn("invalidate_font_metrics", body("ui.cc", "void Widget::invalidate_font_metrics()"))
        init = body("tilesdl.cc", "bool TilesFramework::initialise()")
        self.assertIn("new CRTRegion(m_crt_font)", init)
        self.assertIn("new StatRegion(m_stat_font)", init)
        self.assertIn("m_tag_font = init.tag_font", body("tilereg.cc", "TileRegion::TileRegion("))
        self.assertIn("m_tag_font->render_hover_string", (SOURCE / "tilereg-dgn.cc").read_text())
        start = init.index(";", init.index("m_init = TileRegionInit(")) + 1
        binding = init[start:init.index("m_region_tab  = new", start)]
        self.assertTrue(binding.lstrip().startswith("#ifdef __ANDROID__"))
        self.assertEqual(binding.split("#else", 1)[1].strip(),
                         "m_region_tile = new DungeonRegion(m_init);\n#endif")
        self.run_cpp(COMMON + r'''
struct {
    int game_scale = 2;
    int tile_font_msg_size = 0, tile_font_tip_size = 18, tile_font_lbl_size = 0;
} Options;
int pixels = 36;
int jni_get_reading_font_pixels() { return pixels; }
struct { int apply_game_scale(int n) const { return n / 2; } } display_density;
int _screen_sizes[][8] = {{0, 0, 0, 0, 0, 14, 12, 12}};
namespace ui { int changes; void invalidate_font_metrics() { ++changes; } }
struct FontWrapper {
    int size = 18;
    void resize(int n) { size = n; }
    int char_width() { return size / 2; }
    int char_height() { return size; }
} msg, tip, lbl, crt;
struct TileRegionInit { FontWrapper *tag_font; };
struct DungeonRegion {
    FontWrapper *tag;
    DungeonRegion(TileRegionInit init) : tag(init.tag_font) {}
};
struct Region { int dx, dy; } region;
struct Info { FontWrapper* font; int size; };
struct Tiles {
    bool m_auto_reading_font[3];
    FontWrapper *m_msg_font = &msg, *m_tip_font = &tip, *m_lbl_font = &lbl;
    Region* m_region_msg = &region;
    TileRegionInit m_init{&crt};
    DungeonRegion *m_region_tile;
    void bind() {
''' + binding + r'''
    }
    Info m_fonts[3] = {{&msg, 18}, {&tip, 18}, {&lbl, 18}};
    void record()
''' + body("tilesdl.cc", "void TilesFramework::record_android_font_options()") + r'''
    void update(int auto_size)
''' + body("tilesdl.cc", "void TilesFramework::update_android_fonts(") + r'''
} tiles;
int main() {
    tiles.bind();
    tiles.record();
    tiles.update(0);
    assert(!ui::changes);
    pixels = 51;
    tiles.update(0);
    assert(msg.size == 26 && lbl.size == 26 && tip.size == 18);
    assert(tiles.m_region_tile->tag == &lbl && tiles.m_region_tile->tag->size == 26);
    assert(crt.size == 18);
    assert(region.dy == 26 && Options.tile_font_tip_size == 18);
    pixels = 17;
    tiles.update(0);
    assert(msg.size == 14 && lbl.size == 12 && tip.size == 18);
    tiles.update(0);
    assert(ui::changes == 2);
    Options.tile_font_msg_size = 14;
    Options.tile_font_tip_size = 0;
    tiles.record();
    pixels = 60;
    tiles.update(0);
    assert(msg.size == 14 && tip.size == 30 && lbl.size == 12);
    assert(tiles.m_region_tile->tag->size == 12 && crt.size == 18);
    delete tiles.m_region_tile;
}
''')

    def test_wide_sidebar_fields_and_multiline_status_targets(self) -> None:
        player = r'''
    string your_name = "青石";
    int char_class = 1, religion = 2, hp = 8, hp_max = 42;
    int magic_points = 6, max_magic_points = 18, experience_level = 12;
    int gold = 987, num_turns = 12345, elapsed_time = 67895;
    int attribute[1] = {0}, magic_contamination = 0;
    bool wield_change, redraw_hit_points, redraw_magic_points, redraw_armour_class;
    bool redraw_evasion, redraw_experience;
    struct { void init(bool) {} } redraw_stats;
    bool has_mutation(int) { return false; }
    int armour_class_scaled(int n) { assert(n == 1); return 15; }
    int evasion_scaled(int n) { assert(n == 1); return 13; }
    int temp_ac_mod() { return 1; }
    int temp_ev_mod() { return -1; }
    int temp_sh_mod() { return 0; }
    int stat(int s, bool) { return 10 + s; }
    int get_max_xl() { return 27; }
    const int *weapon() { return &gold; }
    const int *offhand_weapon() { return nullptr; }
'''
        self.run_cpp(status_fixture(player) + r'''
enum { WHITE = 2, YELLOW, LIGHTRED, HUD_VALUE_COLOUR, GOD_NO_GOD = 0,
       GOD_JIYVA, MUT_HP_CASTING, ATTR_DOOM = 0, STAT_STR, STAT_INT, STAT_DEX };
using stat_type = int;
using item_def = int;
struct cursor_control { explicit cursor_control(bool) {} };
struct { bool show_game_time = true; } Options;
string filtered_lang(string title) { return title; }
string player_title(bool) { return "测试称号"; }
string player_species_name() { return "人类"; }
string get_job_name(int) { return "战士"; }
bool you_worship(int g) { return you.religion == g; }
string god_name_jiyva(bool) { return ""; }
string god_name(int) { return "神明"; }
string _god_asterisks(bool) { return " ****.."; }
int _god_status_colour(int c) { return c; }
int get_real_hp(bool, bool) { return 49; }
int poison_survival() { return 0; }
int _top_bar_hp_colour() { return WHITE; }
int _top_bar_mp_colour() { return YELLOW; }
int player_displayed_shield_class() { return 8; }
int _colour_from_stat_mod(int n) { return 20 + n; }
int _get_stat_colour(int) { return HUD_VALUE_COLOUR; }
int innate_stat(int) { return 12; }
int get_exp_progress() { return 83; }
string _level_description_string_hud() { return "地牢:4"; }
void _print_weapon_name(int, int) { assert(false); }
void _print_stats_wp(int y, int width) {
    assert(width == crawl_view.hudsz.x);
    CGOTOXY(1, y, GOTO_STAT);
    CPRINTF("%s", chop_string("长剑长剑长剑长剑长剑长剑长剑长剑", width, false).c_str());
}
void _print_stats_qv(int y, int x) { CGOTOXY(x, y, GOTO_STAT); CPRINTF("箭袋"); }
void _print_stats_noise(int x, int y) { CGOTOXY(x, y, GOTO_STAT); CPRINTF("噪音"); }
static void _render_landscape_side_hud()
''' + body("output.cc", "static void _render_landscape_side_hud()") + r'''
int main() {
    tiles.wide = true;
    crawl_view.hudsz = {24, 24};
    for (int i = 1; i <= 12; ++i) available_statuses[i] = "状态灯";
    _render_landscape_side_hud();
    int menu_y = 0;
    string text;
    for (const auto &p : paints) {
        assert(p.y >= 1 && p.y <= 24);
        if (p.text == "[Menu]") menu_y = p.y;
        if (p.text == "HP:8/42(49)") assert(p.colour == LIGHTRED);
        if (p.text == "MP:6/18") assert(p.colour == YELLOW);
        if (p.text == "AC:15" || p.text == "Dex:13") assert(p.colour == 21);
        if (p.text == "EV:13" || p.text == "Str:11") assert(p.colour == 19);
        if (p.text == "SH:8") assert(p.colour == 20);
        text += p.text;
    }
    for (const char *field : {"青石 测试称号", "人类 战士", "神明 ****..", "HP:8/42(49)",
             "MP:6/18", "AC:15", "EV:13", "SH:8", "Str:11", "Int:12", "Dex:13",
             "XL: 12 83%", "地牢:4", "Gold: 987", "Time:6789.5", "长剑", "箭袋",
             "噪音", "[All statuses]"})
        assert(text.find(field) != string::npos);
    assert(text.find("Turns:") == string::npos && text.find("12345") == string::npos);
    assert(menu_y > 0 && _status_hitboxes.size() == 13);
    assert(_status_hitboxes[0].y < _status_hitboxes[11].y);
    StatRegion region;
    for (const auto &hit : _status_hitboxes) {
        for (int x : {hit.x1, hit.x2}) {
            opened_status = -999;
            wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, x, hit.y};
            assert(region.handle_mouse(ev) == CK_NO_KEY && opened_status == hit.status);
        }
    }
    wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 0, menu_y - 1};
    assert(region.handle_mouse(ev) == CK_NO_KEY && menu_open_calls == 1);
    Options.show_game_time = false;
    paints.clear();
    _render_landscape_side_hud();
    string turns_text;
    for (const auto &p : paints) {
        assert(p.y >= 1 && p.y <= 24);
        turns_text += p.text;
    }
    assert(turns_text.find("Turns:12345") != string::npos);
    assert(turns_text.find("Time:") == string::npos && turns_text.find("6789.5") == string::npos);
    for (int height : {16, 13, 10, 6, 4}) {
        tiles.wide = height >= 10;
        crawl_view.hudsz = {17, height};
        paints.clear();
        _render_landscape_side_hud();
        for (const auto &p : paints) {
            assert(p.y >= 1 && p.y <= height);
            if (!tiles.wide) assert(p.text.find("战士") == string::npos);
        }
        assert(_status_hitboxes.back().y == height - 1);
        if (!tiles.wide) {
            for (const auto &box : _status_hitboxes) assert(box.y == height - 1);
        }
    }
}
''')

    def test_side_hud_and_modal_bounds(self) -> None:
        side = body("output.cc", "static void _render_landscape_side_hud()")
        for field in ("you.hp_max", "you.max_magic_points", "ATTR_DOOM",
                      "you.evasion_scaled(1)", "_level_description_string_hud()",
                      "_print_status_lights(rows)", "columns - strwidth(shield) - 1"):
            self.assertIn(field, side)
        self.assertIn("LayoutPolicy::Hud::AndroidSide", body("output.cc", "void print_stats()"))
        self.assertIn("_text_mouse_pos(event.px, event.py",
                      body("tilereg-stat.cc", "int StatRegion::handle_mouse("))
        self.assertIn("m_shape_buf.add(sx, sy, ex, ey,",
                      body("tilereg-stat.cc", "void StatRegion::render()"))
        root = body("ui.cc", "void UIRoot::layout()")
        self.assertIn("tiles.android_content()", root)
        self.assertIn("m_root.allocate_region(m_region)", root)
        self.assertIn("scissor_stack.push(m_region)", body("ui.cc", "void UIRoot::render()"))
        self.assertIn("m_region.contains_point", body("ui.cc", "bool UIRoot::on_event("))
        self.assertIn("tiles.android_content().contains", body("viewmap.cc", "class UIMapView"))
        self.assertIn("min(m_content.width(), m_region_msg->sy)",
                      body("tilesdl.cc", "void TilesFramework::zoom_dungeon("))

    def test_android_top_bar_uses_deterministic_ev_and_defences(self) -> None:
        # player::evasion() calls div_rand_round(), which causes fractional EV
        # (e.g. DECJ starting EV) to flicker on redraw and consumes gameplay RNG.
        # _render_top_bar() must match _print_stats_ev() / WebTiles and read the
        # deterministic scaled defence helpers instead.
        top_bar = body("output.cc", "static void _render_top_bar()")
        self.assertGreaterEqual(top_bar.count("you.evasion_scaled(1)"), 2)
        self.assertIn("you.armour_class_scaled(1)", top_bar)
        self.assertIn("player_displayed_shield_class()", top_bar)
        for forbidden in ("you.evasion(", "you.armour_class(", "you.shield_class("):
            self.assertNotIn(forbidden, top_bar)

if __name__ == "__main__":
    unittest.main()
