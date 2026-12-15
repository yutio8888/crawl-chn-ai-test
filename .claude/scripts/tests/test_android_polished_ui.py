#!/usr/bin/env python3
"""Regression & compiled C++ fixture tests for Android Polished UI (Stage 1 + 2).

Covers:
1. Stage 1 XML drawables, palette tokens, keyboard layout resource references,
   and DCSSKeyboard.java invariants (transparentMode guard, wait/rest split,
   fixed height formula, semantic styling).
2. Strict #ifdef __ANDROID__ isolation on all modified native C++ files.
3. TextDB coverage of all android command menu|* keys used by Stage 2 overlays.
4. Compiled production C++ fixtures verifying:
   - _android_interact_action_for_tile priority (altar > shop > gate/transporter
     > stairs up > stairs down > item underfoot > empty floor).
   - Portrait HUD overlay layout & interaction safety:
     - Cramped surface auto-hide (never crowds small surfaces or shrinks LOS).
     - Message history button overlap avoidance.
     - Minimap expand/collapse toggle, tap-to-open map, and event consumption.
     - Monster strip hidden at 0 monsters, tight occupied-only hitbox otherwise.
     - Tab-panel-open and non-command-mode suppression.
"""

from pathlib import Path
import re
import sys
import unittest
import xml.etree.ElementTree as ET

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_android_quickbar as quickbar


ROOT = Path(__file__).resolve().parents[3]
SRC = ROOT / "crawl-ref/source"
ANDROID_RES = SRC / "android-project/app/src/main/res"
DRAWABLES = ANDROID_RES / "drawable"
LAYOUTS = ANDROID_RES / "layout"
CONSTANTS_XML = ANDROID_RES / "values/constants.xml"
DCSS_KEYBOARD_JAVA = (
    SRC / "android-project/app/src/main/java/org/develz/crawl/DCSSKeyboard.java"
)
DESCRIPT_EN = SRC / "dat/descript/commands.txt"
DESCRIPT_ZH = SRC / "dat/descript/zh/commands.txt"

ANDROID_NS = "{http://schemas.android.com/apk/res/android}"


def body(filename: str, anchor: str) -> str:
    return quickbar.block_after((SRC / filename).read_text(encoding="utf-8"), anchor)


class AndroidPolishedThemeTests(unittest.TestCase):
    EXPECTED_KEY_DRAWABLES = (
        "kb_btn_neutral.xml",
        "kb_btn_dpad.xml",
        "kb_btn_explore.xml",
        "kb_btn_combat.xml",
        "kb_btn_magic.xml",
        "kb_btn_bronze.xml",
    )

    def color_names(self) -> set[str]:
        root = ET.parse(CONSTANTS_XML).getroot()
        return {node.attrib["name"] for node in root.findall("color")}

    def test_drawables_exist_valid_xml_and_define_pressed_gold_states(self) -> None:
        colors = self.color_names()
        for legacy in (
            "black", "black_focused", "white", "gray",
            "light_purple", "dark_purple",
            "light_green", "light_green_focused",
            "dark_green", "dark_green_focused", "error",
        ):
            self.assertIn(legacy, colors, f"Missing legacy color {legacy}")

        for filename in self.EXPECTED_KEY_DRAWABLES:
            path = DRAWABLES / filename
            self.assertTrue(path.exists(), f"Missing drawable {filename}")
            root = ET.parse(path).getroot()
            self.assertEqual("selector", root.tag, filename)
            text = path.read_text(encoding="utf-8")
            self.assertIn('android:state_enabled="false"', text, filename)
            self.assertIn('android:state_pressed="true"', text, filename)
            self.assertIn("@color/kb_pressed_top", text, filename)
            self.assertIn("@color/kb_pressed_bottom", text, filename)
            self.assertIn("@color/kb_pressed_border", text, filename)
            self.assertIn('android:radius="6dp"', text, filename)
            for ref in re.findall(r"@color/([a-zA-Z0-9_]+)", text):
                self.assertIn(ref, colors, f"{filename} references missing color {ref}")

        panel_path = DRAWABLES / "kb_panel_bg.xml"
        self.assertTrue(panel_path.exists())
        panel_root = ET.parse(panel_path).getroot()
        self.assertEqual("layer-list", panel_root.tag)
        panel_text = panel_path.read_text(encoding="utf-8")
        self.assertIn("@color/kb_gold_border", panel_text)
        self.assertIn("@color/kb_panel_bg", panel_text)

        trans_path = DRAWABLES / "transparent_button.xml"
        ET.parse(trans_path)
        trans_text = trans_path.read_text(encoding="utf-8")
        self.assertIn("@color/kb_transparent_border", trans_text)
        self.assertIn("@color/kb_transparent_border_pressed", trans_text)

    def test_keyboard_layouts_reference_valid_drawables_and_colors(self) -> None:
        colors = self.color_names()
        drawables = {p.stem for p in DRAWABLES.glob("*.xml")}

        kb_xml = (LAYOUTS / "keyboard.xml").read_text(encoding="utf-8")
        self.assertIn('android:background="@drawable/kb_panel_bg"', kb_xml)

        for name in (
            "keyboard.xml",
            "keyboard_mobile.xml",
            "keyboard_lower.xml",
            "keyboard_upper.xml",
            "keyboard_ctrl.xml",
            "keyboard_numeric.xml",
            "keyboard_extra_numeric.xml",
        ):
            path = LAYOUTS / name
            root = ET.parse(path).getroot()
            text = path.read_text(encoding="utf-8")
            for ref in re.findall(r"@drawable/([a-zA-Z0-9_]+)", text):
                self.assertIn(ref, drawables, f"{name} references missing drawable {ref}")
            for ref in re.findall(r"@color/([a-zA-Z0-9_]+)", text):
                self.assertIn(ref, colors, f"{name} references missing color {ref}")
            if name != "keyboard.xml":
                for btn in root.iter("Button"):
                    self.assertIn(ANDROID_NS + "background", btn.attrib,
                                  f"{name} button {btn.attrib.get(ANDROID_NS + 'id')} missing background")
                    self.assertIn(ANDROID_NS + "textColor", btn.attrib,
                                  f"{name} button {btn.attrib.get(ANDROID_NS + 'id')} missing textColor")

    def test_dcss_keyboard_preserves_invariants_and_semantic_guards(self) -> None:
        java = DCSS_KEYBOARD_JAVA.read_text(encoding="utf-8")
        self.assertIn("private boolean transparentMode;", java)
        self.assertIn("transparentMode = false;", java)
        self.assertIn("transparentMode = true;", java)
        apply_fn = quickbar.block_after(java, "private void applySemanticStyle(")
        self.assertIn("if (transparentMode || button == null)", apply_fn)
        # Padding must be saved/restored around setBackgroundResource.
        self.assertIn("button.setBackgroundResource(backgroundRes);", apply_fn)
        self.assertIn("button.setPadding(padLeft, padTop, padRight, padBottom);", apply_fn)
        self.assertIn("static int semanticGroupForContextKey(int screen, int slot, int key)", java)
        # Fixed height formula & wait/rest separation preserved.
        self.assertIn("Math.max(mobileHeight, fullHeight + toolbarHeight);", java)
        self.assertIn("static final int MINIMUM_TOUCH_TARGET_DP = 48;", java)
        self.assertRegex(
            java,
            r"retarget\(R\.id\.key_mobile_5,\s*gameplay \? "
            r"KeyEvent\.KEYCODE_PERIOD : KeyEvent\.KEYCODE_NUMPAD_5,",
        )


class AndroidNativeIsolationTests(unittest.TestCase):
    def assert_all_occurrences_under_android_guard(
        self, rel_path: str, markers: tuple[str, ...]
    ) -> None:
        lines = (SRC / rel_path).read_text(encoding="utf-8").splitlines()
        android_depth = 0
        stack: list[bool] = []
        guarded_lines: set[int] = set()
        for idx, raw in enumerate(lines, 1):
            stripped = raw.strip()
            if stripped.startswith("#"):
                if re.match(r"^#\s*ifdef\s+__ANDROID__\b", stripped) or re.match(
                    r"^#\s*if\b.*defined\s*\(\s*__ANDROID__\s*\)", stripped
                ):
                    stack.append(True)
                    android_depth += 1
                elif re.match(r"^#\s*ifndef\s+__ANDROID__\b", stripped):
                    stack.append(False)
                elif re.match(r"^#\s*if", stripped):
                    stack.append(False)
                elif re.match(r"^#\s*else\b", stripped):
                    if stack:
                        was_android = stack.pop()
                        if was_android:
                            android_depth -= 1
                        stack.append(False)
                elif re.match(r"^#\s*elif\b", stripped):
                    if stack:
                        was_android = stack.pop()
                        if was_android:
                            android_depth -= 1
                        is_android = bool(re.search(r"defined\s*\(\s*__ANDROID__\s*\)", stripped))
                        stack.append(is_android)
                        if is_android:
                            android_depth += 1
                elif re.match(r"^#\s*endif\b", stripped):
                    if stack:
                        if stack.pop():
                            android_depth -= 1
            if android_depth > 0:
                guarded_lines.add(idx)

        source = "\n".join(lines)
        for marker in markers:
            self.assertIn(marker, source, f"{rel_path} missing {marker}")
            for match in re.finditer(re.escape(marker), source):
                line_no = source.count("\n", 0, match.start()) + 1
                self.assertIn(
                    line_no, guarded_lines,
                    f"{rel_path}:{line_no} ({marker}) must be inside #ifdef __ANDROID__"
                )

    def test_all_native_stage1_and_stage2_changes_are_android_guarded(self) -> None:
        self.assert_all_occurrences_under_android_guard(
            "tilereg-msg.cc", ("VColour(24, 27, 36, 232)",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-stat.cc",
            ("VColour(14, 16, 22, 245)", "VColour(125, 98, 60, 220)"),
        )
        self.assert_all_occurrences_under_android_guard(
            "menu.cc",
            (
                "selected_colour(67, 59, 43, 255)",
                "header_div_colour(125, 98, 60, 190)",
                "VColour(89, 73, 41, 230)",
                "VColour(243, 217, 138, 220)",
            ),
        )
        self.assert_all_occurrences_under_android_guard(
            "ui.cc", ("VColour(14, 16, 22)",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-map.h", ("set_android_bounds",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-map.cc", ("MapRegion::set_android_bounds",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-mon.h", ("num_monsters()",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-tab.h", ("is_tab_panel_open()",)
        )
        self.assert_all_occurrences_under_android_guard(
            "tilesdl.h",
            (
                "struct AndroidInteractAction",
                "m_region_android_map",
                "m_region_android_mon",
                "render_android_hud_overlays()",
                "handle_android_hud_overlay_mouse(",
            ),
        )
        self.assert_all_occurrences_under_android_guard(
            "tilesdl.cc",
            (
                "m_region_android_map",
                "m_region_android_mon",
                "_android_interact_action_for_tile",
                "_compute_android_hud_overlay_layout",
                "render_android_hud_overlays()",
                "handle_android_hud_overlay_mouse(",
            ),
        )

    def test_overlays_never_enter_layers_or_shrink_do_layout(self) -> None:
        tiles_cc = (SRC / "tilesdl.cc").read_text(encoding="utf-8")
        self.assertNotRegex(tiles_cc, r"m_regions\.push_back\(m_region_android_(map|mon)\)")
        do_layout = body("tilesdl.cc", "void TilesFramework::do_layout()")
        self.assertNotIn("m_region_android_map", do_layout)
        self.assertNotIn("m_region_android_mon", do_layout)
        self.assertNotIn("android_hud_overlay", do_layout)
        redraw = body("tilesdl.cc", "void TilesFramework::redraw()")
        self.assertLess(redraw.index("render_quick_row();"),
                        redraw.index("render_android_hud_overlays();"))
        mouse = body("tilesdl.cc", "int TilesFramework::handle_mouse")
        self.assertLess(mouse.index("handle_android_hud_overlay_mouse(event)"),
                        mouse.index("m_layers[m_active_layer]"))

    def test_overlay_textdb_keys_exist_in_en_and_zh(self) -> None:
        needed = {
            "android command menu|" + key
            for key in (
                "Map", "Religion", "Enter Shop", "Enter",
                "Go Upstairs", "Go Downstairs", "Pick Up",
            )
        }
        for path in (DESCRIPT_EN, DESCRIPT_ZH):
            keys = quickbar.database_keys(path)
            self.assertEqual([], sorted(needed - keys), str(path))


class AndroidHudOverlayBehaviorTests(unittest.TestCase):
    def run_cpp(self, source: str) -> None:
        quickbar.TargetingSafetyTests.run_cpp(self, source)

    def test_contextual_interact_action_priority(self) -> None:
        tiles_h = (SRC / "tilesdl.h").read_text(encoding="utf-8")
        struct_def = quickbar.block_after(tiles_h, "struct AndroidInteractAction")
        detector = body("tilesdl.cc", "static AndroidInteractAction _android_interact_action_for_tile(")
        self.run_cpp(r'''
#include <cassert>
#include <cstring>
enum command_type {
    CMD_NO_CMD = 0,
    CMD_GO_UPSTAIRS,
    CMD_GO_DOWNSTAIRS,
    CMD_PICKUP,
};
enum dungeon_feature_type {
    DNGN_FLOOR = 0,
    DNGN_ALTAR_ZIN,
    DNGN_ENTER_SHOP,
    DNGN_ENTER_ZOT,
    DNGN_TRANSPORTER,
    DNGN_STONE_STAIRS_UP_I,
    DNGN_STONE_STAIRS_DOWN_I,
};
bool feat_is_altar(dungeon_feature_type f) { return f == DNGN_ALTAR_ZIN; }
bool feat_is_gate(dungeon_feature_type f) { return f == DNGN_ENTER_ZOT; }
command_type feat_stair_direction(dungeon_feature_type f) {
    switch (f) {
    case DNGN_STONE_STAIRS_UP_I: return CMD_GO_UPSTAIRS;
    case DNGN_ENTER_SHOP:
    case DNGN_ENTER_ZOT:
    case DNGN_TRANSPORTER:
    case DNGN_STONE_STAIRS_DOWN_I: return CMD_GO_DOWNSTAIRS;
    default: return CMD_NO_CMD;
    }
}
struct AndroidInteractAction
''' + struct_def + r''';
static AndroidInteractAction _android_interact_action_for_tile(
    dungeon_feature_type feat, bool has_visible_item)
''' + detector + r'''
static bool eq(const char *a, const char *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return std::strcmp(a, b) == 0;
}
int main() {
    // 1. Altar wins over items underfoot
    auto a = _android_interact_action_for_tile(DNGN_ALTAR_ZIN, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Religion"));
    a = _android_interact_action_for_tile(DNGN_ALTAR_ZIN, false);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Religion"));

    // 2. Shop wins over items
    a = _android_interact_action_for_tile(DNGN_ENTER_SHOP, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter Shop"));

    // 3. Gate and transporter -> Enter
    a = _android_interact_action_for_tile(DNGN_ENTER_ZOT, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter"));
    a = _android_interact_action_for_tile(DNGN_TRANSPORTER, false);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter"));

    // 4. Stairs up / down
    a = _android_interact_action_for_tile(DNGN_STONE_STAIRS_UP_I, true);
    assert(a.cmd == CMD_GO_UPSTAIRS && eq(a.label_key, "Go Upstairs"));
    a = _android_interact_action_for_tile(DNGN_STONE_STAIRS_DOWN_I, false);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Go Downstairs"));

    // 5. Floor with visible item -> Pick Up
    a = _android_interact_action_for_tile(DNGN_FLOOR, true);
    assert(a.cmd == CMD_PICKUP && eq(a.label_key, "Pick Up"));

    // 6. Empty floor -> hidden
    a = _android_interact_action_for_tile(DNGN_FLOOR, false);
    assert(a.cmd == CMD_NO_CMD && a.label_key == nullptr);
}
''')

    def test_overlay_layout_and_interaction_safety(self) -> None:
        tiles_h = (SRC / "tilesdl.h").read_text(encoding="utf-8")
        interact_struct = quickbar.block_after(tiles_h, "struct AndroidInteractAction")
        rect_struct = quickbar.block_after(tiles_h, "struct AndroidOverlayRect")
        layout_struct = quickbar.block_after(tiles_h, "struct AndroidHudOverlayLayout")
        compute_body = body("tilesdl.cc", "static AndroidHudOverlayLayout _compute_android_hud_overlay_layout(")
        active_body = body("tilesdl.cc", "bool TilesFramework::android_hud_overlays_active() const")
        place_body = body("tilesdl.cc", "void TilesFramework::place_android_hud_overlays()")
        pill_bounds_body = body("tilesdl.cc", "bool TilesFramework::android_interact_pill_bounds(")
        render_body = body("tilesdl.cc", "void TilesFramework::render_android_hud_overlays()")
        mouse_body = body("tilesdl.cc", "int TilesFramework::handle_android_hud_overlay_mouse(")
        detector_body = body("tilesdl.cc", "static AndroidInteractAction _android_interact_action_for_tile(")

        self.run_cpp(r'''
#include <algorithm>
#include <cassert>
#include <cmath>
#include <map>
#include <string>
#include <vector>
using namespace std;

static const int GXM = 80;
static const int GYM = 70;
static const int NON_ITEM = -1;
enum { WHITE = 15, YELLOW = 14 };
enum { LAYER_NORMAL = 0, LAYER_CRT = 1 };
enum { MOUSE_MODE_COMMAND = 1, MOUSE_MODE_TARGET = 2 };
enum { CK_NO_KEY = -1, CK_MOUSE_CMD = -2 };
enum command_type {
    CMD_NO_CMD = 0,
    CMD_DISPLAY_MAP,
    CMD_GO_UPSTAIRS,
    CMD_GO_DOWNSTAIRS,
    CMD_PICKUP,
};
enum dungeon_feature_type {
    DNGN_FLOOR = 0,
    DNGN_ALTAR_ZIN,
    DNGN_ENTER_SHOP,
    DNGN_ENTER_ZOT,
    DNGN_TRANSPORTER,
    DNGN_STONE_STAIRS_UP_I,
    DNGN_STONE_STAIRS_DOWN_I,
};
struct coord_def {
    int x, y;
    coord_def(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
};
const coord_def NO_CURSOR(-1, -1);
struct wm_mouse_event {
    enum { PRESS, RELEASE, MOVE };
    enum { LEFT, RIGHT, MIDDLE };
    int event, button;
    unsigned int px, py;
};
struct VColour {
    int r, g, b, a;
    VColour(int r_ = 0, int g_ = 0, int b_ = 0, int a_ = 255)
        : r(r_), g(g_), b(b_), a(a_) {}
};
struct formatted_string : string {
    formatted_string() = default;
    formatted_string(const string &s, int = WHITE) : string(s) {}
};
struct FontWrapper {
    int ch = 16, cw = 8;
    int render_calls = 0;
    unsigned char_height() const { return ch; }
    unsigned string_width(const formatted_string &s) const { return s.size() * cw; }
    unsigned string_height(const formatted_string &) const { return ch; }
    formatted_string split(const formatted_string &s, unsigned w, unsigned h) const {
        if (w < unsigned(cw) || h < unsigned(ch)) return {};
        return s;
    }
    void render_string(int, int, const formatted_string &) { ++render_calls; }
};
struct GL { void reset_transform() {} } gl_inst, *glmanager = &gl_inst;
int drawn_cards = 0;
static void _draw_android_card(int x1, int y1, int x2, int y2, const VColour &, const VColour &) {
    assert(x2 > x1 && y2 > y1);
    ++drawn_cards;
}

float dpi_val = 2.0f;
float jni_get_display_density() { return dpi_val; }
struct { int game_scale = 2; } Options;
struct {
    int game_scale = 2;
    int apply_game_scale(int n) const { return game_scale == 1 ? n : n / game_scale; }
} display_density;

static int _android_dp(int dp) {
    const int pixels = static_cast<int>(ceil(dp * jni_get_display_density()));
    return max(1, display_density.apply_game_scale(pixels + Options.game_scale - 1));
}
static string _android_menu_label(const char *key) { return key ? string(key) : ""; }
int encode_command_as_key(command_type cmd) { return 1000 + int(cmd); }

int current_mouse_mode = MOUSE_MODE_COMMAND;
namespace mouse_control { int current_mode() { return current_mouse_mode; } }
bool headless = false;
bool in_headless_mode() { return headless; }
struct { bool arena = false; bool game_is_arena() const { return arena; } } crawl_state;
namespace species { bool is_valid(int s) { return s > 0; } }
bool in_bounds(const coord_def &p) { return p.x >= 0 && p.y >= 0; }

struct {
    int species = 1;
    coord_def p{5, 5};
    int underfoot_item = NON_ITEM;
    coord_def pos() const { return p; }
    int visible_igrd(const coord_def &) const { return underfoot_item; }
} you;
struct {
    dungeon_feature_type feat = DNGN_FLOOR;
    dungeon_feature_type grid(const coord_def &) const { return feat; }
} env;

bool feat_is_altar(dungeon_feature_type f) { return f == DNGN_ALTAR_ZIN; }
bool feat_is_gate(dungeon_feature_type f) { return f == DNGN_ENTER_ZOT; }
command_type feat_stair_direction(dungeon_feature_type f) {
    switch (f) {
    case DNGN_STONE_STAIRS_UP_I: return CMD_GO_UPSTAIRS;
    case DNGN_ENTER_SHOP:
    case DNGN_ENTER_ZOT:
    case DNGN_TRANSPORTER:
    case DNGN_STONE_STAIRS_DOWN_I: return CMD_GO_DOWNSTAIRS;
    default: return CMD_NO_CMD;
    }
}

struct AndroidInteractAction
''' + interact_struct + r''';
struct AndroidOverlayRect
''' + rect_struct + r''';
struct AndroidHudOverlayLayout
''' + layout_struct + r''';

static AndroidInteractAction _android_interact_action_for_tile(
    dungeon_feature_type feat, bool has_visible_item)
''' + detector_body + r'''

static AndroidHudOverlayLayout _compute_android_hud_overlay_layout(
    int win_w, int tab_ox, int stat_ey, int msg_sy,
    int touch, int pad, int tile_dx,
    bool minimap_collapsed, int collapsed_chip_w)
''' + compute_body + r'''

struct LayoutPolicy {
    bool top_hud = true, overlay_sidebar = true;
    bool uses_top_hud() const { return top_hud; }
    bool uses_overlay_sidebar() const { return overlay_sidebar; }
};
struct TabbedRegion {
    int ox = 0;
    bool open = false;
    bool is_tab_panel_open() const { return open; }
};
struct StatRegion { int ey = 100; };
struct DungeonRegion { int dx = 32; };
struct MessageRegion {
    int sy = 600;
    bool has_hist = true;
    coord_def hist_s{400, 550}, hist_e{540, 600};
    bool history_button_bounds(coord_def &s, coord_def &e, formatted_string &l) const {
        if (!has_hist) return false;
        s = hist_s; e = hist_e; l = formatted_string("History");
        return true;
    }
};
struct MapRegion {
    int sx = 0, sy = 0, wx = 0, wy = 0, pixsz = 0, renders = 0;
    void set_android_bounds(int x, int y, int w, int h, int p) {
        sx = x; sy = y; wx = w; wy = h; pixsz = p;
    }
    void render() { ++renders; }
};
struct MonsterRegion {
    int sx = 0, sy = 0, dx = 32, dy = 32, mx = 0, my = 0;
    size_t mons = 0;
    int renders = 0, updates = 0, mouse_calls = 0, mouse_ret = CK_MOUSE_CMD;
    coord_def cursor{0, 0};
    void place(int x, int y, int) { sx = x; sy = y; }
    void resize(int x, int y) { mx = x; my = y; }
    void update() { ++updates; }
    size_t num_monsters() const { return mons; }
    void render() { ++renders; }
    void place_cursor(const coord_def &c) { cursor = c; }
    int handle_mouse(wm_mouse_event &ev) {
        ++mouse_calls;
        return ev.event == wm_mouse_event::PRESS ? mouse_ret : 0;
    }
};

struct TilesFramework {
    int m_active_layer = LAYER_NORMAL;
    bool m_map_mode_enabled = false;
    coord_def m_windowsz{540, 840};
    LayoutPolicy *m_layout_policy = nullptr;
    TabbedRegion *m_region_tab = nullptr;
    StatRegion *m_region_stat = nullptr;
    MessageRegion *m_region_msg = nullptr;
    DungeonRegion *m_region_tile = nullptr;
    FontWrapper *m_msg_font = nullptr;
    MapRegion *m_region_android_map = nullptr;
    MonsterRegion *m_region_android_mon = nullptr;
    bool m_android_minimap_collapsed = false;
    AndroidHudOverlayLayout m_android_hud_layout;
    int redraws = 0;
    void set_need_redraw() { ++redraws; }

    bool android_hud_overlays_active() const
''' + active_body + r'''
    void place_android_hud_overlays()
''' + place_body + r'''
    bool android_interact_pill_bounds(coord_def &start, coord_def &end,
                                      formatted_string &label,
                                      AndroidInteractAction &action) const
''' + pill_bounds_body + r'''
    void render_android_hud_overlays()
''' + render_body + r'''
    int handle_android_hud_overlay_mouse(wm_mouse_event &event)
''' + mouse_body + r'''
};

int main() {
    LayoutPolicy policy;
    TabbedRegion tab;
    StatRegion stat;
    MessageRegion msg;
    DungeonRegion dgn;
    FontWrapper font;
    MapRegion map_reg;
    MonsterRegion mon_reg;
    TilesFramework tf;
    tf.m_layout_policy = &policy;
    tf.m_region_tab = &tab;
    tf.m_region_stat = &stat;
    tf.m_region_msg = &msg;
    tf.m_region_tile = &dgn;
    tf.m_msg_font = &font;
    tf.m_region_android_map = &map_reg;
    tf.m_region_android_mon = &mon_reg;

    // 1. Portrait normal layout: overlays active, minimap expanded, 0 monsters -> strip hidden.
    tf.place_android_hud_overlays();
    assert(tf.m_android_hud_layout.active);
    assert(tf.m_android_hud_layout.minimap_box.width() >= 48);
    assert(tf.m_android_hud_layout.minimap_box.height() >= 48);
    drawn_cards = 0; map_reg.renders = 0; mon_reg.renders = 0;
    tf.render_android_hud_overlays();
    assert(map_reg.renders == 1);
    assert(mon_reg.renders == 0); // 0 monsters -> completely invisible!
    assert(drawn_cards == 1);     // only minimap card drawn (empty floor -> no pill)

    // 2. Minimap tap opens map; right-press collapses; tap on chip expands.
    const auto &mbox = tf.m_android_hud_layout.minimap_box;
    wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT,
                      unsigned(mbox.sx + 5), unsigned(mbox.sy + 5)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_DISPLAY_MAP));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY); // consumed, no leak

    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT,
          unsigned(mbox.sx + 5), unsigned(mbox.sy + 5)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    assert(tf.m_android_minimap_collapsed);
    assert(tf.redraws == 1);

    // Collapsed chip is >= 48dp; right press opens map; left press restores expanded.
    tf.place_android_hud_overlays();
    const auto cbox = tf.m_android_hud_layout.minimap_box;
    assert(cbox.width() >= 48 && cbox.height() >= 48);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT,
          unsigned(cbox.sx + 2), unsigned(cbox.sy + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_DISPLAY_MAP));
    ev.button = wm_mouse_event::LEFT;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    assert(!tf.m_android_minimap_collapsed);

    // 3. Monster strip: renders & hit-tests ONLY occupied cells, resets cursor.
    mon_reg.mons = 2;
    tf.place_android_hud_overlays();
    assert(mon_reg.mx >= 2);
    drawn_cards = 0; mon_reg.renders = 0;
    tf.render_android_hud_overlays();
    assert(mon_reg.renders == 1);
    assert(drawn_cards == 2); // minimap + monster strip
    // Click inside cell 1 (occupied)
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(mon_reg.sx + mon_reg.dx + 4), unsigned(mon_reg.sy + 4)};
    mon_reg.mouse_calls = 0;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_MOUSE_CMD);
    assert(mon_reg.mouse_calls == 1);
    assert(mon_reg.cursor.x == NO_CURSOR.x && mon_reg.cursor.y == NO_CURSOR.y);
    // Move inside occupied cell consumes without leaking
    ev.event = wm_mouse_event::MOVE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    // Click beyond the 2 occupied cells falls through (returns 0)
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(mon_reg.sx + 2 * mon_reg.dx + 4), unsigned(mon_reg.sy + 4)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == 0);

    // 4. Contextual ground interact pill: avoids history button overlap and dispatches cmd.
    env.feat = DNGN_STONE_STAIRS_DOWN_I;
    coord_def ps, pe;
    formatted_string pl;
    AndroidInteractAction act;
    assert(tf.android_interact_pill_bounds(ps, pe, pl, act));
    assert(act.cmd == CMD_GO_DOWNSTAIRS);
    assert(pe.x - ps.x >= 48 && pe.y - ps.y >= 48);
    assert(pe.y == msg.sy);
    assert(pe.x + _android_dp(4) <= msg.hist_s.x);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(ps.x + 2), unsigned(ps.y + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_GO_DOWNSTAIRS));
    ev.button = wm_mouse_event::RIGHT;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

    // If history button crowds the left edge leaving < touch width, pill hides cleanly.
    msg.hist_s.x = 40;
    assert(!tf.android_interact_pill_bounds(ps, pe, pl, act));
    msg.hist_s.x = 400;

    // 5. Tab panel open or non-command mode hides all overlays.
    tab.open = true;
    assert(!tf.android_hud_overlays_active());
    assert(tf.handle_android_hud_overlay_mouse(ev) == 0);
    tab.open = false;
    current_mouse_mode = MOUSE_MODE_TARGET;
    assert(!tf.android_hud_overlays_active());
    current_mouse_mode = MOUSE_MODE_COMMAND;

    // 6. Cramped surface (< 3*touch) auto-hides overlays without crashing.
    tf.m_windowsz = coord_def(120, 200);
    stat.ey = 60; msg.sy = 140;
    tf.place_android_hud_overlays();
    assert(!tf.m_android_hud_layout.active);
    assert(!tf.android_interact_pill_bounds(ps, pe, pl, act));
    assert(mon_reg.mx == 0 && mon_reg.my == 0);
}
''')


if __name__ == "__main__":
    unittest.main()
