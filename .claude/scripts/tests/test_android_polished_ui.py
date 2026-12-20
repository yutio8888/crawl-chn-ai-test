#!/usr/bin/env python3
"""Regression & compiled C++ fixture tests for Android Polished UI (Stage 1 + 2).

Covers:
1. Stage 1 XML drawables, palette tokens, keyboard layout resource references,
   WCAG AA (>= 4.5:1) contrast checks, and DCSSKeyboard.java invariants.
2. Strict #ifdef __ANDROID__ isolation on all modified native C++ files.
3. TextDB coverage of all android command menu|* keys used by Stage 2 overlays.
4. Compiled production C++ fixtures verifying:
   - Real feat_stair_direction() + _android_interact_action_for_tile() priority
     including excluding DNGN_PURIFIED_MUTATION_CATALYST (B3).
   - Real MonsterRegion::update() and clear() visible-only filtering (B2).
   - Real MapRegion::pack_buffers(), recenter(), set(), update_bounds(), clear()
     for translucent overlay rendering and 4-corner focus clamping (B4/N3).
   - Real TilesFramework overlay lifecycle: MOUSE_MODE_NORMAL live monster
     updates & clear_minimap() reset (B1/N2), press-through-release capture
     (N1), large-font collapsed chip sizing & graceful hide (N4), history
     button overlap avoidance, and cramped-surface auto-hide.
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
JAVA_DIR = SRC / "android-project/app/src/main/java/org/develz/crawl"
DCSS_KEYBOARD_JAVA = JAVA_DIR / "DCSSKeyboard.java"
DESCRIPT_EN = SRC / "dat/descript/commands.txt"
DESCRIPT_ZH = SRC / "dat/descript/zh/commands.txt"

ANDROID_NS = "{http://schemas.android.com/apk/res/android}"


def body(filename: str, anchor: str) -> str:
    return quickbar.block_after((SRC / filename).read_text(encoding="utf-8"), anchor)


def wcag_contrast(hex1: str, hex2: str) -> float:
    def rel_lum(h: str) -> float:
        s = h.lstrip("#")
        if len(s) == 8:
            s = s[2:]
        rgb = [int(s[i:i + 2], 16) / 255.0 for i in (0, 2, 4)]
        lin = [c / 12.92 if c <= 0.03928 else ((c + 0.055) / 1.055) ** 2.4 for c in rgb]
        return 0.2126 * lin[0] + 0.7152 * lin[1] + 0.0722 * lin[2]

    l1, l2 = rel_lum(hex1), rel_lum(hex2)
    if l1 < l2:
        l1, l2 = l2, l1
    return (l1 + 0.05) / (l2 + 0.05)


class AndroidPolishedThemeTests(unittest.TestCase):
    EXPECTED_KEY_DRAWABLES = (
        "kb_btn_neutral.xml",
        "kb_btn_dpad.xml",
        "kb_btn_explore.xml",
        "kb_btn_combat.xml",
        "kb_btn_magic.xml",
        "kb_btn_bronze.xml",
    )

    def color_map(self) -> dict[str, str]:
        root = ET.parse(CONSTANTS_XML).getroot()
        return {node.attrib["name"]: (node.text or "").strip()
                for node in root.findall("color")}

    def test_drawables_exist_valid_xml_and_define_pressed_gold_states(self) -> None:
        colors = self.color_map()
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

    def test_wcag_aa_contrast_ratios_for_buttons_and_status_text(self) -> None:
        colors = self.color_map()
        pairs = (
            ("CrawlTheme ink on black", "kb_ink", "black", 4.5),
            ("CrawlTheme default button", "kb_ink", "gray", 4.5),
            ("ButtonColor1 (light_purple)", "kb_ink", "light_purple", 4.5),
            ("ButtonColor2 (light_green)", "kb_ink", "light_green", 4.5),
            ("ButtonColor3 (dark_green)", "kb_ink", "dark_green", 4.5),
            ("ButtonColor4 (dark_purple)", "kb_ink", "dark_purple", 4.5),
            ("ButtonColor5 (button_danger)", "kb_ink", "button_danger", 4.5),
            ("status_ok text on black", "status_ok", "black", 6.0),
            ("error text on black", "error", "black", 6.0),
            ("kb neutral top", "kb_neutral_text", "kb_neutral_top", 4.5),
            ("kb neutral bottom", "kb_neutral_text", "kb_neutral_bottom", 4.5),
            ("kb dpad top", "kb_dpad_text", "kb_dpad_top", 4.5),
            ("kb dpad bottom", "kb_dpad_text", "kb_dpad_bottom", 4.5),
            ("kb explore top", "kb_explore_text", "kb_explore_top", 4.5),
            ("kb explore bottom", "kb_explore_text", "kb_explore_bottom", 4.5),
            ("kb combat top", "kb_combat_text", "kb_combat_top", 4.5),
            ("kb combat bottom", "kb_combat_text", "kb_combat_bottom", 4.5),
            ("kb magic top", "kb_magic_text", "kb_magic_top", 4.5),
            ("kb magic bottom", "kb_magic_text", "kb_magic_bottom", 4.5),
            ("kb bronze top", "kb_bronze_text", "kb_bronze_top", 4.5),
            ("kb bronze bottom", "kb_bronze_text", "kb_bronze_bottom", 4.5),
            ("kb pressed top", "kb_ink", "kb_pressed_top", 4.5),
        )
        for label, fg_key, bg_key, minimum in pairs:
            ratio = wcag_contrast(colors[fg_key], colors[bg_key])
            self.assertGreaterEqual(
                ratio, minimum,
                f"{label}: {colors[fg_key]} on {colors[bg_key]} has contrast {ratio:.2f}:1 (< {minimum}:1)",
            )
        # Status success text uses the high-contrast foreground token, not dark button fill.
        for java_name in ("DCSSMods.java", "DCSSTextViewer.java"):
            src = (JAVA_DIR / java_name).read_text(encoding="utf-8")
            self.assertIn("R.color.status_ok", src, java_name)
            self.assertNotIn("R.color.light_green", src, java_name)

    def test_keyboard_layouts_reference_valid_drawables_and_colors(self) -> None:
        colors = self.color_map()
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

    def test_landscape_right_rows_match_portrait_xml_indices(self) -> None:
        mobile = ET.parse(LAYOUTS / "keyboard_mobile.xml").getroot()
        keys = [button.get(ANDROID_NS + "id").split("/")[-1]
                for row in mobile[:3] for button in row.findall("Button")]
        java = DCSS_KEYBOARD_JAVA.read_text(encoding="utf-8")
        rows = quickbar.block_after(java, "int[][] RIGHT_ROWS =")
        actual = [[keys[int(i)] for i in re.findall(r"\d+", row)]
                  for row in re.findall(r"\{([^{}]+)\}", rows)]
        self.assertEqual([
            ["key_mobile_inventory", "key_mobile_pickup"],
            ["key_mobile_explore", "key_mobile_autofight", "key_mobile_autofire"],
        ], actual)

    def test_dcss_keyboard_preserves_invariants_and_semantic_guards(self) -> None:
        java = DCSS_KEYBOARD_JAVA.read_text(encoding="utf-8")
        self.assertIn("private boolean transparentMode;", java)
        self.assertIn("transparentMode = false;", java)
        self.assertIn("transparentMode = true;", java)
        apply_fn = quickbar.block_after(java, "private void applySemanticStyle(")
        self.assertIn("if (transparentMode || button == null)", apply_fn)
        self.assertIn("button.setBackgroundResource(backgroundRes);", apply_fn)
        self.assertIn("button.setPadding(padLeft, padTop, padRight, padBottom);", apply_fn)
        self.assertIn("static int semanticGroupForContextKey(int screen, int slot, int key)", java)
        self.assertIn("Math.max(mobileHeight, fullHeight + toolbarHeight);", java)
        self.assertIn("systemKeyboard.getVisibility() == View.GONE ? 0", java)
        self.assertIn("wingRowHeight(requestedKeyHeight, height, availableHeight)", java)
        toolbar = quickbar.block_after(java, "private void updateTextToolbar()")
        self.assertIn("configuredWidth = -1;", toolbar[toolbar.index("int visibility"):])
        self.assertIn("static final int MINIMUM_TOUCH_TARGET_DP = 48;", java)
        self.assertRegex(
            java,
            r"retarget\(R\.id\.key_mobile_5,\s*gameplay \? "
            r"KeyEvent\.KEYCODE_PERIOD : KeyEvent\.KEYCODE_NUMPAD_5,",
        )
        # Compact autofire button: keycode P (44), combat styling, hold repeat,
        # and hidden outside gameplay just like autofight.
        self.assertIn("initKey(R.id.key_mobile_autofire);", java)
        self.assertIn("initRepeatButton(R.id.key_mobile_autofight);", java)
        self.assertIn("initRepeatButton(R.id.key_mobile_autofire);", java)
        self.assertIn("R.id.key_mobile_autofire", quickbar.block_after(java, "public void setInputContext("))
        # Contextual key dispatch cancels any held repeat even when staying in
        # GAME context, and release events only cancel if the view owns repeat.
        ctx_key_block = quickbar.block_after(java, "protected void sendContextKey(int key)")
        self.assertIn("stopAutofightRepeat();", ctx_key_block)
        self.assertLess(
            ctx_key_block.index("stopAutofightRepeat();"),
            ctx_key_block.index("super.sendContextKey(key);"),
        )
        repeat_btn_block = quickbar.block_after(java, "private void initRepeatButton(int id)")
        self.assertIn("autofightRepeat.onRelease(v);", repeat_btn_block)
        self.assertNotIn("stopAutofightRepeat();", repeat_btn_block)
        mobile_root = ET.parse(LAYOUTS / "keyboard_mobile.xml").getroot()
        autofire_btns = [b for b in mobile_root.iter("Button")
                         if b.attrib.get(ANDROID_NS + "id") == "@+id/key_mobile_autofire"]
        self.assertEqual(1, len(autofire_btns))
        af = autofire_btns[0]
        self.assertEqual("44", af.attrib.get(ANDROID_NS + "tag"))
        self.assertEqual("48dp", af.attrib.get(ANDROID_NS + "minWidth"))
        self.assertEqual("@drawable/kb_btn_combat", af.attrib.get(ANDROID_NS + "background"))
        self.assertEqual("@color/kb_combat_text", af.attrib.get(ANDROID_NS + "textColor"))
        for qualifier in ("values", "values-zh", "values-zh-rCN"):
            sroot = ET.parse(ANDROID_RES / qualifier / "strings.xml").getroot()
            smap = {n.attrib["name"]: (n.text or "") for n in sroot.findall("string")}
            self.assertTrue(smap.get("keyboard_autofire"), qualifier)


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
            "tilereg-map.h", ("set_android_overlay", "set_android_bounds", "set_android_focus")
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-map.cc",
            ("m_android_overlay", "MapRegion::set_android_bounds", "MapRegion::set_android_focus"),
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-mon.h", ("num_monsters()", "set_visible_only(", "m_visible_only")
        )
        self.assert_all_occurrences_under_android_guard(
            "tilereg-mon.cc", ("m_visible_only", "MonsterRegion::clear()")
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
                "m_android_overlay_captured",
                "android_hud_overlays_data_eligible()",
                "render_android_hud_overlays(",
                "handle_android_hud_overlay_mouse(",
            ),
        )
        self.assert_all_occurrences_under_android_guard(
            "tilesdl.cc",
            (
                "m_region_android_map",
                "m_region_android_mon",
                "m_android_overlay_captured",
                "_android_interact_action_for_tile",
                "_compute_android_hud_overlay_layout",
                "android_hud_overlays_data_eligible()",
                "render_android_hud_overlays(",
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
        # R2-B1: hit-test order strictly reverses render order (pill -> monsters -> minimap).
        render_ov = body("tilesdl.cc", "void TilesFramework::render_android_hud_overlays(")
        mouse_ov = body("tilesdl.cc", "int TilesFramework::handle_android_hud_overlay_mouse(")
        self.assertLess(render_ov.index("m_android_hud_layout.minimap_box"),
                        render_ov.index("m_region_android_mon->render()"))
        self.assertLess(render_ov.index("m_region_android_mon->render()"),
                        render_ov.index("android_interact_pill_bounds("))
        self.assertLess(mouse_ov.index("android_interact_pill_bounds("),
                        mouse_ov.index("m_region_android_mon->handle_mouse(event)"))
        self.assertLess(mouse_ov.index("m_region_android_mon->handle_mouse(event)"),
                        mouse_ov.index("m_android_hud_layout.minimap_box.contains("))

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

    def test_contextual_interact_action_with_real_feat_stair_direction(self) -> None:
        # Compiles BOTH production feat_stair_direction() from terrain.cc and
        # _android_interact_action_for_tile() from tilesdl.cc (B3 regression).
        tiles_h = (SRC / "tilesdl.h").read_text(encoding="utf-8")
        struct_def = quickbar.block_after(tiles_h, "struct AndroidInteractAction")
        stair_dir = body("terrain.cc", "command_type feat_stair_direction(dungeon_feature_type feat)")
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
    DNGN_PURIFIED_MUTATION_CATALYST,
    DNGN_ENTER_SHOP,
    DNGN_ENTER_ZOT,
    DNGN_ENTER_BAZAAR,
    DNGN_EXIT_BAZAAR,
    DNGN_EXIT_ZOT,
    DNGN_TRANSPORTER,
    DNGN_STONE_STAIRS_UP_I,
    DNGN_STONE_STAIRS_UP_II,
    DNGN_STONE_STAIRS_UP_III,
    DNGN_ESCAPE_HATCH_UP,
    DNGN_EXIT_HELL,
    DNGN_STONE_STAIRS_DOWN_I,
    DNGN_STONE_STAIRS_DOWN_II,
    DNGN_STONE_STAIRS_DOWN_III,
    DNGN_ESCAPE_HATCH_DOWN,
    DNGN_ENTER_ABYSS,
    DNGN_EXIT_THROUGH_ABYSS,
    DNGN_EXIT_ABYSS,
    DNGN_ABYSSAL_STAIR,
    DNGN_ENTER_PANDEMONIUM,
    DNGN_EXIT_PANDEMONIUM,
    DNGN_TRANSIT_PANDEMONIUM,
};
bool feat_is_altar(dungeon_feature_type f) { return f == DNGN_ALTAR_ZIN; }
bool feat_is_portal_entrance(dungeon_feature_type f) { return f == DNGN_ENTER_BAZAAR; }
bool feat_is_portal_exit(dungeon_feature_type f) { return f == DNGN_EXIT_BAZAAR; }
bool feat_is_branch_entrance(dungeon_feature_type f) { return f == DNGN_ENTER_ZOT; }
bool feat_is_branch_exit(dungeon_feature_type f) { return f == DNGN_EXIT_ZOT; }
bool feat_is_gate(dungeon_feature_type f) {
    return f == DNGN_ENTER_ZOT || f == DNGN_ENTER_BAZAAR || f == DNGN_ENTER_ABYSS;
}
command_type feat_stair_direction(dungeon_feature_type feat)
''' + stair_dir + r'''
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
    // Production feat_stair_direction returns CMD_GO_DOWNSTAIRS for catalyst,
    // so the pill must explicitly exclude it to avoid silently mutating.
    assert(feat_stair_direction(DNGN_PURIFIED_MUTATION_CATALYST) == CMD_GO_DOWNSTAIRS);
    auto a = _android_interact_action_for_tile(DNGN_PURIFIED_MUTATION_CATALYST, false);
    assert(a.cmd == CMD_NO_CMD && a.label_key == nullptr);
    a = _android_interact_action_for_tile(DNGN_PURIFIED_MUTATION_CATALYST, true);
    assert(a.cmd == CMD_PICKUP && eq(a.label_key, "Pick Up"));

    // Altar wins over items underfoot
    a = _android_interact_action_for_tile(DNGN_ALTAR_ZIN, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Religion"));

    // Shop wins over items
    a = _android_interact_action_for_tile(DNGN_ENTER_SHOP, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter Shop"));

    // Gate and transporter -> Enter
    a = _android_interact_action_for_tile(DNGN_ENTER_ZOT, true);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter"));
    a = _android_interact_action_for_tile(DNGN_TRANSPORTER, false);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Enter"));

    // Stairs up / down
    a = _android_interact_action_for_tile(DNGN_STONE_STAIRS_UP_I, true);
    assert(a.cmd == CMD_GO_UPSTAIRS && eq(a.label_key, "Go Upstairs"));
    a = _android_interact_action_for_tile(DNGN_STONE_STAIRS_DOWN_I, false);
    assert(a.cmd == CMD_GO_DOWNSTAIRS && eq(a.label_key, "Go Downstairs"));

    // Floor with visible item -> Pick Up; empty floor -> hidden
    a = _android_interact_action_for_tile(DNGN_FLOOR, true);
    assert(a.cmd == CMD_PICKUP && eq(a.label_key, "Pick Up"));
    a = _android_interact_action_for_tile(DNGN_FLOOR, false);
    assert(a.cmd == CMD_NO_CMD && a.label_key == nullptr);
}
''')

    def test_monster_region_visible_only_filters_invisible_and_remembered(self) -> None:
        # Compiles REAL MonsterRegion::update() and MonsterRegion::clear() (B2).
        mon_update = body("tilereg-mon.cc", "void MonsterRegion::update()")
        mon_clear = body("tilereg-mon.cc", "void MonsterRegion::clear()")
        self.run_cpp(r'''
#define __ANDROID__
#include <algorithm>
#include <cassert>
#include <vector>
using namespace std;

struct coord_def { int x, y; coord_def(int a, int b) : x(a), y(b) {} };
const coord_def NO_CURSOR(-1, -1);
enum { CURSOR_MOUSE, MOUSE_MODE_COMMAND, CK_MOUSE_CMD };
namespace mouse_control { int current_mode() { return MOUSE_MODE_COMMAND; } }
struct wm_mouse_event { enum { PRESS, LEFT, RIGHT }; int event, button, px, py, mod; };
bool in_bounds(coord_def) { return true; }
struct { void place_cursor(int, coord_def) {} } tiles;
int descriptions = 0;
void full_describe_square(coord_def) { ++descriptions; }
void redraw_screen() {}
void update_screen() {}
int tile_click_cell(coord_def, int) { return 42; }
struct monster_info {
    int id;
    coord_def pos;
    bool visible;
    static bool less_than_wrapper(const monster_info &a, const monster_info &b) {
        return a.id < b.id;
    }
};
struct InventoryTile { int idx = -1; };

struct {
    bool see_cell(const coord_def &p) const { return p.x < 10; }
} you;

vector<monster_info> all_nearby;
void get_nearby_monster_info(vector<monster_info> &mons,
                             vector<monster_info> *invis_mons = nullptr) {
    for (const auto &m : all_nearby) {
        if (invis_mons && !m.visible)
            invis_mons->push_back(m);
        else
            mons.push_back(m);
    }
}

struct GridRegion {
    int mx = 6, my = 1;
    bool m_dirty = false;
    vector<InventoryTile> m_items;
    void clear() { m_items.clear(); }
};
struct MonsterRegion : GridRegion {
    vector<monster_info> m_mon_info;
    bool m_visible_only = false;
    size_t num_monsters() const { return m_mon_info.size(); }
    void set_visible_only(bool v) { m_visible_only = v; }
    int m_last_clicked_item = -1;
    bool mouse_pos(int, int, int &x, int &y) { x = y = 0; return true; }
    void place_cursor(coord_def) {}
    int cursor_index() { return 0; }
    const monster_info *get_monster(unsigned i) { return &m_mon_info.at(i); }
    int handle_mouse(wm_mouse_event &event)
''' + body("tilereg-mon.cc", "int MonsterRegion::handle_mouse(") + r'''
    void clear()
''' + mon_clear + r'''
    void update()
''' + mon_update + r'''
};

int main() {
    all_nearby = {
        {1, {3, 3}, true},   // visible & in LOS
        {2, {4, 4}, false},  // invisible/remembered in LOS
        {3, {15, 5}, true},  // outside see_cell
        {4, {5, 5}, true},   // visible & in LOS
    };

    MonsterRegion strip;
    strip.set_visible_only(true);
    strip.update();
    assert(strip.num_monsters() == 2);
    assert(strip.m_mon_info[0].id == 1 && strip.m_mon_info[1].id == 4);
    assert(strip.m_items.size() == 2);
    wm_mouse_event tap{wm_mouse_event::PRESS, wm_mouse_event::LEFT, 1, 1, 0};
    assert(strip.handle_mouse(tap) == CK_MOUSE_CMD && descriptions == 1);

    // clear() must clear both m_mon_info and m_items
    strip.clear();
    assert(strip.num_monsters() == 0);
    assert(strip.m_items.empty());

    // Legacy sidebar (m_visible_only == false) retains invisible/remembered monsters
    MonsterRegion sidebar;
    sidebar.update();
    assert(sidebar.num_monsters() == 4);
    assert(sidebar.m_items.size() == 4);
    assert(sidebar.handle_mouse(tap) == 42 && descriptions == 1);
    tap.button = wm_mouse_event::RIGHT;
    assert(sidebar.handle_mouse(tap) == CK_MOUSE_CMD && descriptions == 2);
}
''')

    def test_map_region_translucent_overlay_and_four_corner_focus(self) -> None:
        # Compiles REAL MapRegion pack_buffers, recenter, set, update_bounds,
        # clear, set_window, set_android_overlay, set_android_focus,
        # set_android_bounds, plus TilesFramework::load_dungeon() (B4/N3/R2-B2).
        pack_body = body("tilereg-map.cc", "void MapRegion::pack_buffers()")
        recenter_body = body("tilereg-map.cc", "void MapRegion::recenter()")
        set_body = body("tilereg-map.cc", "void MapRegion::set(const coord_def &gc, map_feature f)")
        bounds_body = body("tilereg-map.cc", "void MapRegion::update_bounds()")
        window_body = body("tilereg-map.cc", "void MapRegion::set_window(")
        clear_body = body("tilereg-map.cc", "void MapRegion::clear()")
        overlay_body = body("tilereg-map.cc", "void MapRegion::set_android_overlay(bool overlay)")
        focus_body = body("tilereg-map.cc", "void MapRegion::set_android_focus(const coord_def &focus)")
        abounds_body = body("tilereg-map.cc", "void MapRegion::set_android_bounds(")
        load_dungeon_body = body("tilesdl.cc", "void TilesFramework::load_dungeon(const crawl_view_buffer &vbuf,")

        self.run_cpp(r'''
#define __ANDROID__
#include <algorithm>
#include <array>
#include <cassert>
#include <vector>
using namespace std;
#define ASSERT(x) assert(x)
static const int GXM = 80;
static const int GYM = 70;
enum { LAYER_NORMAL = 0 };
enum map_feature {
    MF_UNSEEN = 0, MF_FLOOR, MF_WALL, MF_PLAYER,
    MF_MONS_HOSTILE, MF_MONS_FRIENDLY, MF_MONS_PEACEFUL, MF_MONS_NEUTRAL,
    MF_STAIR_UP, MF_STAIR_DOWN, MF_STAIR_BRANCH, MF_PORTAL, MF_TRANSPORTER,
    MF_MAX
};
struct coord_def {
    int x, y;
    coord_def(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    bool operator==(const coord_def &o) const { return x == o.x && y == o.y; }
    bool operator!=(const coord_def &o) const { return !(*this == o); }
};
bool in_bounds(const coord_def &p) { return p.x >= 0 && p.x < GXM && p.y >= 0 && p.y < GYM; }
struct {
    bool on_current_level = true;
    coord_def p{40, 58};
    coord_def pos() const { return p; }
} you;
struct crawl_view_buffer {};
struct DungeonRegion {
    int mx = 17, my = 17;
    void load_dungeon(const crawl_view_buffer &, const coord_def &) {}
};
struct VColour {
    unsigned char r, g, b, a;
    VColour(unsigned char r_ = 0, unsigned char g_ = 0,
            unsigned char b_ = 0, unsigned char a_ = 255)
        : r(r_), g(g_), b(b_), a(a_) {}
};
struct { VColour tile_window_col{255, 255, 0, 255}; } Options;
struct Quad { float x1, y1, x2, y2; VColour col; };
struct ShapeBuffer {
    vector<Quad> quads;
    void clear() { quads.clear(); }
    void add(float x1, float y1, float x2, float y2, const VColour &c) {
        quads.push_back({x1, y1, x2, y2, c});
    }
};
struct LineBuffer {
    int squares = 0;
    void clear() { squares = 0; }
    void add_square(float, float, float, float, const VColour &) { ++squares; }
};
struct MapRegion {
    int sx = 0, sy = 0, ex = 0, ey = 0, wx = 0, wy = 0, ox = 0, oy = 0;
    int dx = 1, dy = 1, mx = 0, my = 0;
    VColour m_colours[MF_MAX];
    int m_min_gx = GXM, m_max_gx = 0, m_min_gy = GYM, m_max_gy = 0;
    coord_def m_win_start{-1, -1}, m_win_end{-1, -1};
    array<unsigned char, GXM * GYM> m_buf{};
    ShapeBuffer m_buf_map;
    LineBuffer m_buf_lines;
    bool m_dirty = false;
    bool m_android_overlay = false;
    coord_def m_android_focus{-1, -1};
    void set_transform(bool = false) {}

    MapRegion() {
        m_colours[MF_UNSEEN] = VColour(0, 0, 0, 255);
        m_colours[MF_FLOOR]  = VColour(100, 100, 100, 255);
        m_colours[MF_WALL]   = VColour(160, 160, 160, 255);
        m_colours[MF_PLAYER] = VColour(255, 255, 255, 255);
    }
    void pack_buffers()
''' + pack_body + r'''
    void recenter()
''' + recenter_body + r'''
    void set(const coord_def &gc, map_feature f)
''' + set_body + r'''
    void update_bounds()
''' + bounds_body + r'''
    void set_window(const coord_def &start, const coord_def &end)
''' + window_body + r'''
    void clear()
''' + clear_body + r'''
    void set_android_overlay(bool overlay)
''' + overlay_body + r'''
    void set_android_focus(const coord_def &focus)
''' + focus_body + r'''
    void set_android_bounds(int _sx, int _sy, int _wx, int _wy, int pixsz)
''' + abounds_body + r'''
};
struct TilesFramework {
    int m_active_layer = LAYER_NORMAL;
    DungeonRegion *m_region_tile = nullptr;
    MapRegion *m_region_map = nullptr;
    MapRegion *m_region_android_map = nullptr;
    void load_dungeon(const crawl_view_buffer &vbuf, const coord_def &gc)
''' + load_dungeon_body + r'''
};

int main() {
    // 1. Android overlay skips MF_UNSEEN and renders translucent terrain + crisp player.
    MapRegion overlay;
    overlay.set_android_overlay(true);
    overlay.set_android_bounds(10, 20, 46, 46, 1);
    overlay.m_dirty = false;
    overlay.set({0, 0}, MF_FLOOR);
    assert(overlay.m_dirty); // N3: set() marks dirty on Android overlay
    overlay.set({79, 69}, MF_WALL);
    overlay.set({40, 35}, MF_PLAYER);
    overlay.pack_buffers();
    assert(overlay.m_buf_map.quads.size() == 3);
    int player_quads = 0, terrain_quads = 0;
    for (const auto &q : overlay.m_buf_map.quads) {
        if (q.col.r == 255) { assert(q.col.a == 250); ++player_quads; }
        else { assert(q.col.a == 210); ++terrain_quads; }
    }
    assert(player_quads == 1 && terrain_quads == 2);

    // 2. On an 80x70 explored map in a 46x46 interior card, player is NEVER clipped
    // near any of the 4 corners or center.
    const coord_def spots[] = {{0, 0}, {79, 0}, {0, 69}, {79, 69}, {40, 35}};
    for (const coord_def &p : spots) {
        overlay.set_android_focus(p);
        const int px0 = overlay.ox + (p.x - overlay.m_min_gx) * overlay.dx;
        const int py0 = overlay.oy + (p.y - overlay.m_min_gy) * overlay.dy;
        assert(px0 >= 0 && px0 + overlay.dx <= overlay.wx);
        assert(py0 >= 0 && py0 + overlay.dy <= overlay.wy);
    }

    // 3. R2-B2: Unlocked camera (view_lock_y = false): camera at Y=34 while
    // player is at Y=58 inside 46px interior must keep player inside [0, 46).
    DungeonRegion dgn;
    TilesFramework tf;
    tf.m_region_tile = &dgn;
    tf.m_region_android_map = &overlay;
    you.on_current_level = true;
    you.p = coord_def(40, 58);
    crawl_view_buffer vbuf;
    tf.load_dungeon(vbuf, coord_def(40, 34));
    assert(overlay.m_android_focus == coord_def(40, 58));
    const int player_y = overlay.oy + (you.p.y - overlay.m_min_gy) * overlay.dy;
    assert(player_y >= 0 && player_y + overlay.dy <= overlay.wy);

    // 4. update_bounds() and clear() mark m_dirty on Android overlay.
    overlay.m_dirty = false;
    overlay.update_bounds();
    assert(overlay.m_dirty);
    overlay.m_dirty = false;
    overlay.clear();
    assert(overlay.m_dirty);

    // 5. Desktop MapRegion (m_android_overlay == false) still emits MF_UNSEEN quads.
    MapRegion desktop;
    desktop.set({0, 0}, MF_FLOOR);
    desktop.set({2, 2}, MF_WALL);
    desktop.pack_buffers();
    assert(desktop.m_buf_map.quads.size() == 9);
}
''')

    def test_overlay_lifecycle_capture_and_large_font_chip(self) -> None:
        # Compiles REAL TilesFramework Stage 2 methods including B1, N1, N2, N4.
        tiles_h = (SRC / "tilesdl.h").read_text(encoding="utf-8")
        interact_struct = quickbar.block_after(tiles_h, "struct AndroidInteractAction")
        rect_struct = quickbar.block_after(tiles_h, "struct AndroidOverlayRect")
        layout_struct = quickbar.block_after(tiles_h, "struct AndroidHudOverlayLayout")
        compute_body = body("tilesdl.cc", "static AndroidHudOverlayLayout _compute_android_hud_overlay_layout(")
        eligible_body = body("tilesdl.cc", "bool TilesFramework::android_hud_overlays_data_eligible() const")
        visible_body = body("tilesdl.cc", "bool TilesFramework::android_hud_overlays_visible() const")
        active_body = body("tilesdl.cc", "bool TilesFramework::android_hud_overlays_active() const")
        place_body = body("tilesdl.cc", "void TilesFramework::place_android_hud_overlays(bool refresh_monsters)")
        update_body = body("tilesdl.cc", "void TilesFramework::update_android_hud_overlays()")
        clear_minimap_body = body("tilesdl.cc", "void TilesFramework::clear_minimap()")
        pill_bounds_body = body("tilesdl.cc", "bool TilesFramework::android_interact_pill_bounds(")
        render_body = body("tilesdl.cc", "void TilesFramework::render_android_hud_overlays(")
        mouse_body = body("tilesdl.cc", "int TilesFramework::handle_android_hud_overlay_mouse(")
        detector_body = body("tilesdl.cc", "static AndroidInteractAction _android_interact_action_for_tile(")

        self.run_cpp(r'''
#define __ANDROID__
#include <algorithm>
#include <cassert>
#include <cmath>
#include <string>
#include <vector>
using namespace std;

static const int GXM = 80;
static const int GYM = 70;
static const int NON_ITEM = -1;
enum { WHITE = 15, YELLOW = 14 };
enum { LAYER_NORMAL = 0, LAYER_CRT = 1 };
enum { MOUSE_MODE_COMMAND = 1, MOUSE_MODE_NORMAL = 2, MOUSE_MODE_TARGET = 3 };
enum { CK_NO_KEY = -1, CK_MOUSE_CMD = -2 };
enum cursor_type { CURSOR_MOUSE = 0 };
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
    DNGN_PURIFIED_MUTATION_CATALYST,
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
    string tostring() const { return *this; }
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
int last_card_x1 = 0, last_card_y1 = 0, last_card_x2 = 0, last_card_y2 = 0, last_card_bw = 0;
static void _draw_android_card(int x1, int y1, int x2, int y2, const VColour &, const VColour &,
                               int border_w = 1) {
    assert(x2 > x1 && y2 > y1 && border_w >= 1);
    last_card_x1 = x1; last_card_y1 = y1; last_card_x2 = x2; last_card_y2 = y2;
    last_card_bw = border_w;
    ++drawn_cards;
}

struct { bool window_landscape = false; } geometry;
const auto android_layout_env() -> decltype(geometry) { return geometry; }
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
    bool on_current_level = true;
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
    case DNGN_PURIFIED_MUTATION_CATALYST:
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
    int win_w, int tab_ox, int dgn_top, int msg_sy,
    int touch, int pad, int tile_dx,
    bool minimap_collapsed, int collapsed_chip_w,
    int collapsed_chip_h, bool collapsed_chip_fits,
    const AndroidOverlayRect &pill_box)
''' + compute_body + r'''

struct LayoutPolicy {
    bool top_hud = true, overlay_sidebar = true, wide = false;
    bool uses_wide_landscape_hud() const { return wide; }
    bool uses_top_hud() const { return top_hud; }
    bool uses_overlay_sidebar() const { return overlay_sidebar; }
};
struct TabbedRegion {
    int ox = 0;
    bool open = false;
    bool is_tab_panel_open() const { return open; }
};
struct StatRegion { int ey = 840; };
struct DungeonRegion {
    int dx = 32;
    coord_def mouse_cursor = NO_CURSOR;
    void place_cursor(cursor_type type, const coord_def &gc) {
        if (type == CURSOR_MOUSE)
            mouse_cursor = gc;
    }
};
struct MessageRegion {
    int sy = 600, ey = 648, ox = 0;
    bool has_hist = true;
    coord_def hist_s{400, 550}, hist_e{540, 600};
    bool history_button_bounds(coord_def &s, coord_def &e, formatted_string &l) const {
        if (!has_hist) return false;
        s = hist_s; e = hist_e; l = formatted_string("History");
        return true;
    }
};
struct MapRegion {
    int sx = 0, sy = 0, wx = 0, wy = 0, pixsz = 0, renders = 0, clears = 0;
    void set_android_bounds(int x, int y, int w, int h, int p) {
        sx = x; sy = y; wx = w; wy = h; pixsz = p;
    }
    void clear() { ++clears; }
    void render() { ++renders; }
};
size_t live_visible_monsters = 0;
struct MonsterRegion {
    int sx = 0, sy = 0, dx = 32, dy = 32, mx = 0, my = 0;
    size_t snapshot_mons = 0;
    int renders = 0, updates = 0, clears = 0, mouse_calls = 0, mouse_ret = CK_MOUSE_CMD;
    coord_def cursor{0, 0};
    DungeonRegion *dgn = nullptr;
    void place(int x, int y, int) { sx = x; sy = y; }
    void resize(int x, int y) { mx = x; my = y; }
    void clear() { snapshot_mons = 0; ++clears; }
    void update() { snapshot_mons = (mx > 0 && my > 0) ? live_visible_monsters : 0; ++updates; }
    size_t num_monsters() const { return snapshot_mons; }
    void render() { ++renders; }
    void place_cursor(const coord_def &c) { cursor = c; }
    int handle_mouse(wm_mouse_event &ev) {
        ++mouse_calls;
        const int occ = min(mx, static_cast<int>(snapshot_mons));
        if (occ <= 0 || my <= 0
            || int(ev.px) < sx || int(ev.px) >= sx + occ * dx
            || int(ev.py) < sy || int(ev.py) >= sy + my * dy)
        {
            place_cursor(NO_CURSOR);
            return 0;
        }
        place_cursor(coord_def((int(ev.px) - sx) / dx, (int(ev.py) - sy) / dy));
        if (dgn)
            dgn->place_cursor(CURSOR_MOUSE, coord_def(7, 8));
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
    MapRegion *m_region_map = nullptr;
    MapRegion *m_region_android_map = nullptr;
    MonsterRegion *m_region_android_mon = nullptr;
    AndroidOverlayRect m_left_hud, m_content;
    bool m_android_minimap_collapsed = false;
    bool m_android_minimap_user_toggled = false;
    bool m_android_overlay_captured = false;
    AndroidHudOverlayLayout m_android_hud_layout;
    int redraws = 0;
    void set_need_redraw() { ++redraws; }
    void place_cursor(cursor_type type, const coord_def &gc) {
        if (!in_headless_mode() && m_region_tile)
            m_region_tile->place_cursor(type, gc);
    }

    bool android_hud_overlays_data_eligible() const
''' + eligible_body + r'''
    bool android_hud_overlays_visible() const
''' + visible_body + r'''
    bool android_hud_overlays_active() const
''' + active_body + r'''
    void place_android_hud_overlays(bool refresh_monsters = true)
''' + place_body + r'''
    void update_android_hud_overlays()
''' + update_body + r'''
    void clear_minimap()
''' + clear_minimap_body + r'''
    bool android_interact_pill_bounds(coord_def &start, coord_def &end,
                                      formatted_string &label,
                                      AndroidInteractAction &action) const
''' + pill_bounds_body + r'''
    void render_android_hud_overlays(bool modal_background = false)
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
    mon_reg.dgn = &dgn;
    tf.m_region_android_mon = &mon_reg;

    // B1: Monster updates happen during MOUSE_MODE_NORMAL (turn processing),
    // and update_android_hud_overlays() only calls update() once (no double update).
    current_mouse_mode = MOUSE_MODE_NORMAL;
    live_visible_monsters = 0;
    mon_reg.updates = 0;
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 0);
    assert(mon_reg.updates == 1);

    // Monster enters sight during MOUSE_MODE_NORMAL -> strip refreshes immediately!
    live_visible_monsters = 2;
    mon_reg.updates = 0;
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 2);
    assert(mon_reg.updates == 1);

    // Returning to MOUSE_MODE_COMMAND renders & hit-tests ONLY the 2 occupied cells,
    // frames them with a non-zero padded card so opaque tiles cannot overwrite the border,
    // resets cursor to NO_CURSOR, captures frame-gutter taps, and lets taps beyond pass through.
    current_mouse_mode = MOUSE_MODE_COMMAND;
    drawn_cards = 0; mon_reg.renders = 0;
    tf.render_android_hud_overlays();
    assert(mon_reg.renders == 1 && drawn_cards == 2);
    assert(tf.m_android_hud_layout.minimap_box.sy == _android_dp(4));
    const int mon_pad = tf.m_android_hud_layout.mon_pad;
    assert(mon_pad == 3);
    assert(last_card_bw == 1);
    assert(last_card_x1 == mon_reg.sx - mon_pad);
    assert(last_card_y1 == mon_reg.sy - mon_pad);
    assert(last_card_x2 == mon_reg.sx + 2 * mon_reg.dx + mon_pad);
    assert(last_card_y2 == mon_reg.sy + mon_reg.dy + mon_pad);
    assert(last_card_x1 >= tf.m_android_hud_layout.minimap_box.ex);
    wm_mouse_event ev{wm_mouse_event::PRESS, wm_mouse_event::LEFT,
                      unsigned(mon_reg.sx + mon_reg.dx + 4), unsigned(mon_reg.sy + 4)};
    mon_reg.mouse_calls = 0;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_MOUSE_CMD);
    assert(mon_reg.mouse_calls == 1);
    assert(mon_reg.cursor.x == NO_CURSOR.x && mon_reg.cursor.y == NO_CURSOR.y);
    assert(dgn.mouse_cursor.x == 7 && dgn.mouse_cursor.y == 8);
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

    // Moving or pressing onto any of the 4 padded card gutters (left/right/top/bottom)
    // must NOT invoke MonsterRegion::handle_mouse and must clear BOTH the strip cursor
    // and any stale dungeon CURSOR_MOUSE placed while hovering an occupied monster cell.
    const pair<int, int> gutters[4] = {
        {mon_reg.sx - 1, mon_reg.sy + 4},
        {mon_reg.sx + 2 * mon_reg.dx + 1, mon_reg.sy + 4},
        {mon_reg.sx + 4, mon_reg.sy - 1},
        {mon_reg.sx + 4, mon_reg.sy + mon_reg.dy + 1},
    };
    for (const auto &g : gutters) {
        // Hover occupied cell first so CURSOR_MOUSE is placed on the monster's dungeon tile.
        ev = {wm_mouse_event::MOVE, wm_mouse_event::LEFT,
              unsigned(mon_reg.sx + 4), unsigned(mon_reg.sy + 4)};
        const int before_hover = mon_reg.mouse_calls;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(mon_reg.mouse_calls == before_hover + 1);
        assert(dgn.mouse_cursor.x == 7 && dgn.mouse_cursor.y == 8);

        // Move onto gutter -> clears CURSOR_MOUSE & strip cursor without calling handle_mouse.
        ev = {wm_mouse_event::MOVE, wm_mouse_event::LEFT, unsigned(g.first), unsigned(g.second)};
        const int before_gutter = mon_reg.mouse_calls;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(mon_reg.mouse_calls == before_gutter);
        assert(mon_reg.cursor.x == NO_CURSOR.x && mon_reg.cursor.y == NO_CURSOR.y);
        assert(dgn.mouse_cursor.x == NO_CURSOR.x && dgn.mouse_cursor.y == NO_CURSOR.y);

        // Press + release on gutter -> captured cleanly without leaking movement or CURSOR_MOUSE.
        dgn.mouse_cursor = coord_def(7, 8);
        ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT, unsigned(g.first), unsigned(g.second)};
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(mon_reg.mouse_calls == before_gutter);
        assert(dgn.mouse_cursor.x == NO_CURSOR.x && dgn.mouse_cursor.y == NO_CURSOR.y);
        ev.event = wm_mouse_event::RELEASE;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

        // Captured drag: PRESS occupied cell -> captured MOVE onto gutter -> RELEASE on gutter
        // must clear BOTH strip cursor and dungeon CURSOR_MOUSE while preserving capture semantics.
        ev = {wm_mouse_event::PRESS, wm_mouse_event::MIDDLE,
              unsigned(mon_reg.sx + 4), unsigned(mon_reg.sy + 4)};
        const int before_cap = mon_reg.mouse_calls;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_MOUSE_CMD);
        assert(mon_reg.mouse_calls == before_cap + 1);
        assert(tf.m_android_overlay_captured);
        assert(dgn.mouse_cursor.x == 7 && dgn.mouse_cursor.y == 8);

        ev = {wm_mouse_event::MOVE, wm_mouse_event::MIDDLE, unsigned(g.first), unsigned(g.second)};
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(mon_reg.mouse_calls == before_cap + 1);
        assert(tf.m_android_overlay_captured);
        assert(mon_reg.cursor.x == NO_CURSOR.x && mon_reg.cursor.y == NO_CURSOR.y);
        assert(dgn.mouse_cursor.x == NO_CURSOR.x && dgn.mouse_cursor.y == NO_CURSOR.y);

        ev.event = wm_mouse_event::RELEASE;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(!tf.m_android_overlay_captured);
        assert(dgn.mouse_cursor.x == NO_CURSOR.x && dgn.mouse_cursor.y == NO_CURSOR.y);

        // Direct occupied-cell PRESS -> immediate RELEASE on gutter (no MOVE) also clears CURSOR_MOUSE.
        ev = {wm_mouse_event::PRESS, wm_mouse_event::MIDDLE,
              unsigned(mon_reg.sx + 4), unsigned(mon_reg.sy + 4)};
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_MOUSE_CMD);
        assert(tf.m_android_overlay_captured);
        assert(dgn.mouse_cursor.x == 7 && dgn.mouse_cursor.y == 8);
        ev = {wm_mouse_event::RELEASE, wm_mouse_event::MIDDLE, unsigned(g.first), unsigned(g.second)};
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
        assert(!tf.m_android_overlay_captured);
        assert(mon_reg.cursor.x == NO_CURSOR.x && mon_reg.cursor.y == NO_CURSOR.y);
        assert(dgn.mouse_cursor.x == NO_CURSOR.x && dgn.mouse_cursor.y == NO_CURSOR.y);
    }

    // High-density regime (touch >= 96 -> mon_pad >= 4) selects 2px crimson-bronze border.
    Options.game_scale = 1;
    display_density.game_scale = 1;
    tf.m_windowsz = coord_def(1080, 1680);
    stat.ey = 1680; msg.sy = 1260;
    msg.hist_s = coord_def(820, 1160); msg.hist_e = coord_def(1080, 1260);
    tf.place_android_hud_overlays();
    tf.render_android_hud_overlays();
    assert(tf.m_android_hud_layout.mon_pad >= 4);
    assert(last_card_bw == 2);
    // Restore default scale/geometry.
    Options.game_scale = 2;
    display_density.game_scale = 2;
    tf.m_windowsz = coord_def(540, 840);
    stat.ey = 840; msg.sy = 500;
    msg.hist_s = coord_def(400, 450); msg.hist_e = coord_def(540, 500);
    tf.place_android_hud_overlays();

    // Tap beyond the padded 2-cell monster card falls through as 0.
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(mon_reg.sx + 2 * mon_reg.dx + mon_pad + 4), unsigned(mon_reg.sy + 4)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == 0);

    // Monster dies during MOUSE_MODE_NORMAL -> strip immediately drops to 0.
    current_mouse_mode = MOUSE_MODE_NORMAL;
    live_visible_monsters = 0;
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 0);
    current_mouse_mode = MOUSE_MODE_COMMAND;
    drawn_cards = 0; mon_reg.renders = 0;
    tf.render_android_hud_overlays();
    assert(mon_reg.renders == 0 && drawn_cards == 1);

    // Level transition (clear_minimap) and !you.on_current_level clear stale monsters.
    current_mouse_mode = MOUSE_MODE_NORMAL;
    live_visible_monsters = 3;
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 3);
    tf.clear_minimap();
    assert(mon_reg.num_monsters() == 0);
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 3);
    you.on_current_level = false;
    tf.update_android_hud_overlays();
    assert(mon_reg.num_monsters() == 0);
    you.on_current_level = true;
    live_visible_monsters = 0;

    // Expanded minimap left-tap opens CMD_DISPLAY_MAP; right-press collapses & captures RELEASE (N1).
    current_mouse_mode = MOUSE_MODE_COMMAND;
    tf.place_android_hud_overlays();
    const auto expanded_box = tf.m_android_hud_layout.minimap_box;
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(expanded_box.sx + 4), unsigned(expanded_box.sy + 4)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_DISPLAY_MAP));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

    const unsigned far_x = unsigned(expanded_box.ex - 3);
    const unsigned far_y = unsigned(expanded_box.ey - 3);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT, far_x, far_y};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    assert(tf.m_android_minimap_collapsed);
    assert(tf.m_android_overlay_captured);
    tf.place_android_hud_overlays();
    const auto collapsed_box = tf.m_android_hud_layout.minimap_box;
    assert(!collapsed_box.contains(int(far_x), int(far_y)));
    // Release at the old expanded coordinate MUST be swallowed (CK_NO_KEY), not leak!
    ev = {wm_mouse_event::RELEASE, wm_mouse_event::RIGHT, far_x, far_y};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    assert(!tf.m_android_overlay_captured);
    // Subsequent fresh press at that now-exposed dungeon tile passes through (0).
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT, far_x, far_y};
    assert(tf.handle_android_hud_overlay_mouse(ev) == 0);

    // Collapsed chip: right-press opens CMD_DISPLAY_MAP; left-press expands back.
    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT,
          unsigned(collapsed_box.sx + 2), unsigned(collapsed_box.sy + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_DISPLAY_MAP));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(collapsed_box.sx + 2), unsigned(collapsed_box.sy + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    assert(!tf.m_android_minimap_collapsed);
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

    // N4: Large reading font expands collapsed chip height instead of truncating.
    tf.m_android_minimap_collapsed = true;
    font.ch = 64; font.cw = 20;
    tf.place_android_hud_overlays();
    const auto tall_chip = tf.m_android_hud_layout.minimap_box;
    assert(tall_chip.valid());
    assert(tall_chip.height() >= 64 + 2 * (64 / 4));
    font.render_calls = 0;
    tf.render_android_hud_overlays();
    assert(font.render_calls == 1);

    // R2-B1: Large font (64px) on short surface (540x308, dgn_h=144) with collapsed
    // minimap and underfoot item -> zero overlap with pill & tapping pill dispatches CMD_PICKUP.
    tf.m_windowsz = coord_def(540, 308);
    stat.ey = 308; msg.sy = 144; // dgn_top = 0, dgn_h = 144 == 3 * touch
    msg.hist_s = coord_def(400, 96); msg.hist_e = coord_def(540, 144);
    env.feat = DNGN_FLOOR;
    you.underfoot_item = 1;
    tf.place_android_hud_overlays();
    coord_def ps, pe;
    formatted_string pl;
    AndroidInteractAction act;
    assert(tf.android_interact_pill_bounds(ps, pe, pl, act));
    assert(act.cmd == CMD_PICKUP);
    assert(pe.y - ps.y >= 48 && pe.x - ps.x >= 48);
    if (tf.m_android_hud_layout.minimap_box.valid()) {
        assert(tf.m_android_hud_layout.minimap_box.ey + _android_dp(4) <= ps.y);
    }
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(ps.x + 2), unsigned(ps.y + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_PICKUP));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);

    // Restore tall portrait geometry.
    tf.m_windowsz = coord_def(540, 840);
    stat.ey = 840; msg.sy = 500;
    msg.hist_s = coord_def(400, 450); msg.hist_e = coord_def(540, 500);
    you.underfoot_item = NON_ITEM;

    // Huge font that cannot fit hides the collapsed chip cleanly (never blank box).
    font.ch = 500; font.cw = 200;
    tf.place_android_hud_overlays();
    assert(!tf.m_android_hud_layout.minimap_box.valid());
    drawn_cards = 0; font.render_calls = 0;
    tf.render_android_hud_overlays();
    assert(drawn_cards == 0 && font.render_calls == 0);
    font.ch = 16; font.cw = 8;
    tf.m_android_minimap_collapsed = false;

    // Tab panel open, targeting mode, and out-of-bounds player (N2) suppress overlays.
    tab.open = true;
    assert(!tf.android_hud_overlays_active());
    tab.open = false;
    current_mouse_mode = MOUSE_MODE_TARGET;
    assert(!tf.android_hud_overlays_active());
    current_mouse_mode = MOUSE_MODE_COMMAND;
    you.p = coord_def(-1, -1);
    assert(!tf.android_hud_overlays_data_eligible());
    assert(!tf.android_hud_overlays_active());
    you.p = coord_def(5, 5);

    // Interact pill dispatch, history button overlap avoidance & cramped surface auto-hide.
    env.feat = DNGN_STONE_STAIRS_DOWN_I;
    assert(tf.android_interact_pill_bounds(ps, pe, pl, act));
    assert(act.cmd == CMD_GO_DOWNSTAIRS);
    assert(pe.x + _android_dp(4) <= msg.hist_s.x);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(ps.x + 2), unsigned(ps.y + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_GO_DOWNSTAIRS));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    msg.hist_s.x = 40;
    assert(!tf.android_interact_pill_bounds(ps, pe, pl, act));
    msg.hist_s.x = 400;
    tf.m_windowsz = coord_def(120, 200);
    stat.ey = 200; msg.sy = 80;
    tf.place_android_hud_overlays();
    assert(!tf.m_android_hud_layout.active);
    assert(!tf.android_interact_pill_bounds(ps, pe, pl, act));

    geometry.window_landscape = true;
    tf.m_windowsz = coord_def(_android_dp(800), _android_dp(360));
    tf.m_left_hud = {0, 0, _android_dp(152), _android_dp(100)};
    tf.m_content = {tf.m_left_hud.ex, 0, _android_dp(610), tf.m_windowsz.y};
    tf.place_android_hud_overlays();
    const auto &layout = tf.m_android_hud_layout;
    assert(layout.minimap_collapsed && layout.minimap_box.height() == _android_dp(48));
    assert(layout.mon_max_cells == 0);
    font.ch = 48; font.cw = 24;
    tf.place_android_hud_overlays();
    assert(layout.minimap_box.width() == 96 && layout.minimap_box.height() == 72);
    font.ch = 96;
    tf.place_android_hud_overlays();
    assert(!layout.minimap_box.valid());
    font.ch = 16; font.cw = 8;
    tf.m_left_hud.ey = _android_dp(160);
    tf.place_android_hud_overlays();
    assert(!layout.minimap_collapsed && layout.mon_max_cells == 0);
    tf.m_left_hud.ey = _android_dp(180);
    tf.place_android_hud_overlays();
    assert(layout.mon_max_cells >= 2); // 800dp with sufficient height
    tf.m_left_hud.ey = _android_dp(100);
    tf.place_android_hud_overlays();
    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT,
          unsigned(layout.minimap_box.sx + 2), unsigned(layout.minimap_box.sy + 2)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    tf.place_android_hud_overlays();
    assert(tf.m_android_minimap_user_toggled && !layout.minimap_collapsed);
    tf.m_windowsz.x = _android_dp(1024);
    tf.m_left_hud.ey = _android_dp(300);
    tf.place_android_hud_overlays();
    assert(!layout.minimap_collapsed && layout.mon_max_cells >= 2);
    assert(layout.mon_cell >= _android_dp(48));
    assert(layout.mon_sy + layout.mon_cell <= tf.m_left_hud.ey);
    assert(layout.mon_sx + layout.mon_cell * layout.mon_max_cells <= tf.m_content.sx);
    assert(mon_reg.my == 1);
    // A full-height left column uses all whole rows even on a phone.
    tf.m_left_hud.ey = tf.m_windowsz.y;
    tf.place_android_hud_overlays();
    assert(mon_reg.my > 1);
    assert(mon_reg.sy + mon_reg.my * mon_reg.dy <= tf.m_windowsz.y);
    assert(mon_reg.sy + (mon_reg.my + 1) * mon_reg.dy > tf.m_windowsz.y - layout.mon_pad);
    policy.wide = true;
    tf.m_windowsz = {1280, 800};
    tf.m_left_hud = {0, 0, 248, 480};
    tf.m_content = {248, 0, 1032, 800};
    msg.sy = 632; msg.ey = 752; msg.ox = 120;
    msg.hist_s = {920, 704};
    msg.hist_e = {1032, 752};
    assert(tf.android_interact_pill_bounds(ps, pe, pl, act));
    assert(ps.x >= 248 && pe.x <= 248 + msg.ox && ps.y >= msg.sy && pe.y == msg.ey);
    assert(pe.x < msg.hist_s.x && pe.y - ps.y >= 48);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT, unsigned(ps.x), unsigned(ps.y)};
    assert(tf.handle_android_hud_overlay_mouse(ev) == encode_command_as_key(CMD_GO_DOWNSTAIRS));
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    env.feat = DNGN_FLOOR;
    live_visible_monsters = 7;
    tf.update_android_hud_overlays();
    assert(!layout.minimap_collapsed && layout.minimap_box.width() == 240);
    assert(map_reg.pixsz == 3);
    assert(mon_reg.mx == 5 && mon_reg.my == 4 && mon_reg.dx == 48 && mon_reg.dy == 48);
    assert(mon_reg.sy >= layout.minimap_box.ey && mon_reg.sy + mon_reg.my * 48 <= 480);
    tf.render_android_hud_overlays();
    assert(last_card_y2 == mon_reg.sy + 2 * 48 + layout.mon_pad);
    // A modal paints the occupied left HUD but cannot dispatch touches.
    current_mouse_mode = MOUSE_MODE_NORMAL;
    map_reg.renders = mon_reg.renders = mon_reg.mouse_calls = 0;
    tf.render_android_hud_overlays(true);
    assert(map_reg.renders == 1 && mon_reg.renders == 1);
    ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
          unsigned(mon_reg.sx + 1), unsigned(mon_reg.sy + 1)};
    assert(!tf.handle_android_hud_overlay_mouse(ev) && !mon_reg.mouse_calls);
    tf.m_map_mode_enabled = true;
    tf.render_android_hud_overlays(true);
    assert(map_reg.renders == 1 && mon_reg.renders == 1);
    tf.m_map_mode_enabled = false;
    current_mouse_mode = MOUSE_MODE_COMMAND;
    for (int col : {1, 2}) {
        ev = {wm_mouse_event::PRESS, wm_mouse_event::LEFT,
              unsigned(mon_reg.sx + col * 48), unsigned(mon_reg.sy + 48)};
        assert(tf.handle_android_hud_overlay_mouse(ev) == (col == 1 ? CK_MOUSE_CMD : CK_NO_KEY));
        ev.event = wm_mouse_event::RELEASE;
        assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    }
    assert(mon_reg.mouse_calls == 1); // empty final-row cells cannot select a monster
    live_visible_monsters = 0;
    tf.update_android_hud_overlays();
    mon_reg.renders = 0;
    tf.render_android_hud_overlays();
    assert(!mon_reg.renders && !tf.handle_android_hud_overlay_mouse(ev));
    ev = {wm_mouse_event::PRESS, wm_mouse_event::RIGHT, 12, 12};
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    ev.event = wm_mouse_event::RELEASE;
    assert(tf.handle_android_hud_overlay_mouse(ev) == CK_NO_KEY);
    tf.place_android_hud_overlays();
    assert(layout.minimap_collapsed && layout.minimap_box.height() == 48 && mon_reg.my > 4);
    tf.m_left_hud = {};
    tf.place_android_hud_overlays();
    assert(!layout.active && !layout.minimap_box.valid() && !layout.mon_max_cells);
}
''')


    def test_draw_android_card_quad_geometry(self) -> None:
        # Compiles REAL _draw_android_card() from tilesdl.cc and verifies exact pixel
        # coverage with zero overlapping quads across degenerate, tiny, and normal rects.
        draw_card_body = body("tilesdl.cc", "static void _draw_android_card(")
        self.run_cpp(r'''
#include <algorithm>
#include <cassert>
#include <vector>
using namespace std;

struct VColour {
    int r, g, b, a;
    bool operator==(const VColour &o) const {
        return r == o.r && g == o.g && b == o.b && a == o.a;
    }
};
struct Quad { int x1, y1, x2, y2; VColour c; };
vector<Quad> last_quads;
struct GL { int resets = 0; void reset_transform() { ++resets; } } gl_inst, *glmanager = &gl_inst;
struct ShapeBuffer {
    vector<Quad> qs;
    void add(int x1, int y1, int x2, int y2, const VColour &c) {
        qs.push_back({x1, y1, x2, y2, c});
    }
    void draw() { last_quads = qs; }
};

static void _draw_android_card(int x1, int y1, int x2, int y2,
                               const VColour &fill, const VColour &border,
                               int border_w = 1)
''' + draw_card_body + r'''

int main() {
    const VColour fill{14, 16, 24, 228};
    const VColour border{196, 108, 86, 235};

    // Degenerate rects emit nothing.
    for (int bw = 0; bw <= 3; ++bw) {
        last_quads.clear();
        _draw_android_card(10, 10, 10, 20, fill, border, bw);
        assert(last_quads.empty());
        _draw_android_card(10, 10, 20, 10, fill, border, bw);
        assert(last_quads.empty());
        _draw_android_card(15, 15, 10, 10, fill, border, bw);
        assert(last_quads.empty());
    }

    // Exhaustively verify widths/heights 1..10 and 20x20 across border_w 0..4.
    const int sizes[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 20};
    for (int w : sizes) {
        for (int h : sizes) {
            for (int req_bw = 0; req_bw <= 4; ++req_bw) {
                last_quads.clear();
                const int x1 = 5, y1 = 7, x2 = x1 + w, y2 = y1 + h;
                _draw_android_card(x1, y1, x2, y2, fill, border, req_bw);
                assert(!last_quads.empty());
                const int eff_bw = max(1, min(req_bw, min(w, h) / 2));

                vector<int> cover(w * h, 0);
                vector<int> is_fill(w * h, 0);
                for (const auto &q : last_quads) {
                    assert(q.x2 > q.x1 && q.y2 > q.y1);
                    assert(q.x1 >= x1 && q.x2 <= x2 && q.y1 >= y1 && q.y2 <= y2);
                    for (int y = q.y1; y < q.y2; ++y) {
                        for (int x = q.x1; x < q.x2; ++x) {
                            const int idx = (y - y1) * w + (x - x1);
                            ++cover[idx];
                            is_fill[idx] = (q.c == fill) ? 1 : 0;
                        }
                    }
                }
                for (int y = 0; y < h; ++y) {
                    for (int x = 0; x < w; ++x) {
                        const int idx = y * w + x;
                        assert(cover[idx] == 1);
                        const bool expect_fill = (w > 2 * eff_bw && h > 2 * eff_bw
                                                  && x >= eff_bw && x < w - eff_bw
                                                  && y >= eff_bw && y < h - eff_bw);
                        assert((is_fill[idx] == 1) == expect_fill);
                    }
                }
            }
        }
    }
}
''')


if __name__ == "__main__":
    unittest.main()
