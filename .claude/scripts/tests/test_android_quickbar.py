#!/usr/bin/env python3
"""Source invariants and focused callbacks for the Android command UI.

The SDL Tiles UI has no headless harness, so most checks are static. Small
targeting callbacks are compiled from production source with input/output
doubles; they do not simulate SDL layout, hit-testing, or game turns.
The checks cover what could silently regress: the acceptance shape of the grid
and of the persistent bottom row, the guards that keep the normal command paths
from being bypassed, and the description keys the labels resolve against.
"""

from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parents[3]
SOURCE = ROOT / "crawl-ref/source/topbar-drawer.cc"
DESCRIPT_EN = ROOT / "crawl-ref/source/dat/descript/commands.txt"
DESCRIPT_ZH = ROOT / "crawl-ref/source/dat/descript/zh/commands.txt"
TILESDL_CC = ROOT / "crawl-ref/source/tilesdl.cc"
TILESDL_H = ROOT / "crawl-ref/source/tilesdl.h"
SPELL_REGION_H = ROOT / "crawl-ref/source/tilereg-spl.h"
SPELL_REGION_CC = ROOT / "crawl-ref/source/tilereg-spl.cc"
ABILITY_REGION_CC = ROOT / "crawl-ref/source/tilereg-abl.cc"
ANDROID_RES = ROOT / "crawl-ref/source/android-project/app/src/main/res"
ANDROID_MOBILE_LAYOUT = ANDROID_RES / "layout/keyboard_mobile.xml"
UI_CC = ROOT / "crawl-ref/source/ui.cc"

MENU_TEXT_CALL = re.compile(
    r'_command_menu_text\(\s*"(android command menu(?: summary)?)"\s*,\s*'
    r'"([^"]+)"\s*\)',
    re.DOTALL,
)


def block_after(source: str, anchor: str) -> str:
    """The brace-delimited block that follows `anchor`."""
    start = source.index("{", source.index(anchor))
    depth = 0
    for offset in range(start, len(source)):
        if source[offset] == "{":
            depth += 1
        elif source[offset] == "}":
            depth -= 1
            if depth == 0:
                return source[start:offset + 1]
    raise AssertionError("unterminated block after %r" % anchor)


def statement(source: str, lhs: str) -> str:
    """The single statement assigning `lhs`, without its trailing semicolon."""
    match = re.search(re.escape(lhs) + r"\s*=(.*?);", source, re.DOTALL)
    if match is None:
        raise AssertionError("no assignment to %r" % lhs)
    return match.group(1)


def database_keys(path: Path) -> set:
    keys = set()
    for entry in path.read_text(encoding="utf-8").split("%%%%"):
        stripped = entry.strip()
        if stripped:
            keys.add(stripped.splitlines()[0].strip())
    return keys


class TargetingSafetyTests(unittest.TestCase):
    def run_cpp(self, source: str) -> None:
        compiler = shutil.which("c++")
        if not compiler:
            self.skipTest("C++ compiler required for production callback tests")
        with tempfile.TemporaryDirectory(prefix="android-targeting-") as tmp:
            path = Path(tmp)
            (path / "test.cc").write_text(source, encoding="utf-8")
            build = subprocess.run(
                [compiler, "-std=c++11", "-Wall", "-Wextra", "-Werror",
                 str(path / "test.cc"), "-o", str(path / "test")],
                capture_output=True, text=True, timeout=30)
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            run = subprocess.run([str(path / "test")], capture_output=True,
                                 text=True, timeout=10)
            self.assertEqual(run.returncode, 0, run.stdout + run.stderr)

    def test_target_mouse_dispatch_respects_button_and_region_result(self) -> None:
        source = (ROOT / "crawl-ref/source/directn.cc").read_text(encoding="utf-8")
        chooser = block_after(source, "class UIDirectionChooserView")
        handler = block_after(chooser, "bool on_event(const ui::Event& ev)")
        mouse = block_after(handler, "if (ev.type() == ui::Event::Type::MouseMove")
        # Execute the real callback, varying the result supplied by the region
        # hit-test. HUD/message/margin presses return no mouse-click key;
        # right click and Android long press may never select even if a region
        # unexpectedly reports a click. Full geometry still needs SDL testing.
        self.run_cpp(r'''
#include <cassert>
#include <initializer_list>
enum { CK_NO_KEY = -1, CK_MOUSE_MOVE = 1, CK_MOUSE_CLICK, CK_MOUSE_CMD,
       CMD_TARGET_MOUSE_MOVE, CMD_TARGET_MOUSE_SELECT };
struct wm_mouse_event {
    enum { LEFT, RIGHT, MIDDLE };
    int button;
};
namespace ui {
struct Event {
    enum class Type { MouseMove, MouseDown };
    Type kind;
    explicit Event(Type t) : kind(t) {}
    Type type() const { return kind; }
};
struct MouseEvent : Event {
    int button;
    MouseEvent(Type t, int b) : Event(t), button(b) {}
};
}
wm_mouse_event to_wm_event(const ui::MouseEvent &ev) { return {ev.button}; }
struct Tiles {
    int result = 0;
    int handle_mouse(wm_mouse_event &) { return result; }
} tiles;
int dispatched = 0;
void process_command(int cmd) { assert(!dispatched); dispatched = cmd; }
bool on_event(const ui::Event &ev)
''' + mouse + r'''
int main() {
    const int results[] = {0, CK_NO_KEY, CK_MOUSE_MOVE, CK_MOUSE_CLICK,
                           CK_MOUSE_CMD, 99};
    for (auto type : {ui::Event::Type::MouseMove, ui::Event::Type::MouseDown})
        for (int button : {wm_mouse_event::LEFT, wm_mouse_event::RIGHT,
                           wm_mouse_event::MIDDLE})
            for (int result : results) {
                tiles.result = result;
                dispatched = 0;
                assert(on_event(ui::MouseEvent(type, button)));
                const int expected = type == ui::Event::Type::MouseMove
                    ? (result == CK_MOUSE_MOVE ? CMD_TARGET_MOUSE_MOVE : 0)
                    : (button == wm_mouse_event::LEFT && result == CK_MOUSE_CLICK
                       ? CMD_TARGET_MOUSE_SELECT : 0);
                assert(dispatched == expected);
            }
}
''')

    def test_target_mouse_selection_keeps_map_and_normal_safety_checks(self) -> None:
        source = (ROOT / "crawl-ref/source/directn.cc").read_text(encoding="utf-8")
        update = block_after(source, "bool direction_chooser::tiles_update_target()")
        self.assertIn("gc != NO_CURSOR && map_bounds(gc)", update)
        commands = block_after(source, "bool direction_chooser::process_command")
        selection = commands[commands.index("case CMD_TARGET_MOUSE_SELECT:"):
                             commands.index("case CMD_TARGET_MOUSE_MOVE:")]
        self.assertIn("if (tiles_update_target())", selection)
        self.assertIn("select(false, false)", selection)
        # Region hit-testing supplies the callback's click result. A map
        # margin cannot become a click, even if the old cursor is still valid.
        region = (ROOT / "crawl-ref/source/tilereg-dgn.cc").read_text(encoding="utf-8")
        target = block_after(region, "if (mouse_control::current_mode() == MOUSE_MODE_TARGET")
        self.assertIn("event.button == wm_mouse_event::LEFT && on_screen(gc)", target)
        handler = block_after(region, "int DungeonRegion::handle_mouse")
        self.assertLess(handler.index("if (!on_map)"), handler.index(target))

    def test_empty_quiver_explains_reason_before_entering_action(self) -> None:
        source = (ROOT / "crawl-ref/source/quiver.cc").read_text(encoding="utf-8")
        header = (ROOT / "crawl-ref/source/quiver.h").read_text(encoding="utf-8")
        target = block_after(source, "void action_cycler::target()")
        entry = target[1:target.index("// This is a somewhat indirect interface")]
        constructors = source[source.index("action_cycler::action_cycler(shared_ptr"):
                              source.index("void action_cycler::save(")]
        item = block_after(source, "struct item_action : public action")
        # Use production state construction and type/validity semantics, not
        # an 'empty' boolean double: trunk treats invalid ammo_action(-1)
        # as empty as well as the manually cleared base action.
        # Inventory, untested action types, and message output remain doubles;
        # real command dispatch, UI rendering, and turns require device tests.
        self.run_cpp(r'''
#include <cassert>
#include <initializer_list>
#include <map>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>
using std::string;
using std::shared_ptr;
using std::make_shared;
enum { CMD_QUIVER_ITEM = 1 };
bool candidates = false;
bool anything_to_quiver() { return candidates; }
const char *T_(const char *s) { return s; }
std::vector<string> messages;
int binding_used = 0;
void mpr(const string &s) { messages.push_back(s); }
void insert_commands(string &s, std::initializer_list<int> commands) {
    assert(commands.size() == 1);
    binding_used = *commands.begin();
    s.replace(s.find('%'), 1, "test-remapped-key");
}
struct action {
    virtual ~action() = default;
    virtual bool equals(const action &) const { return true; }
    virtual bool operator==(const action &other) const
''' + block_after(header, "virtual bool operator==(") + r'''
    virtual bool is_valid() const
''' + block_after(header, "virtual bool is_valid() const") + r'''
    virtual bool is_enabled() const { return false; }
};
enum { ENDOFPACK = 1 };
struct Item { bool defined() const { return true; } };
struct { Item inv[ENDOFPACK]; } you;
struct ammo_action : action {
    int item_slot;
    explicit ammo_action(int slot) : item_slot(slot) {}
    // The production item validity check rejects -1 before inventory access.
    bool is_valid() const override
''' + block_after(item, "bool is_valid() const override") + r'''
};
struct configured_action : action {
    bool enabled;
    explicit configured_action(bool value) : enabled(value) {}
    bool is_enabled() const override { return enabled; }
};
// These loader branches are parsed but not exercised in this test.
struct other_action : action { explicit other_action(int = 0) {} };
using spell_type = int;
using ability_type = int;
using spell_action = other_action;
using ability_action = other_action;
using consumable_action = other_action;
using wand_action = other_action;
using misc_action = other_action;
using melee_action = other_action;
using ranged_action = other_action;
struct StoreValue {
    string text;
    int number = 0;
    const string &get_string() const { return text; }
    int get_int() const { return number; }
};
struct CrawlHashTable : std::map<string, StoreValue> {
    bool exists(const string &key) const { return count(key); }
};
#define TAG_MAJOR_VERSION 34
static shared_ptr<action> _load_action(CrawlHashTable &source)
''' + block_after(source, "static shared_ptr<action> _load_action(") + r'''
struct action_cycler {
    shared_ptr<action> current;
    bool entered_action = false;
    action_cycler();
    explicit action_cycler(shared_ptr<action> init);
    shared_ptr<action> get() const { return current; }
    bool set(shared_ptr<action> value) { current = value; return true; }
    bool clear()
''' + block_after(source, "bool action_cycler::clear()") + r'''
    bool is_empty() const
''' + block_after(header, "virtual bool is_empty() const") + r'''
    void target() {
''' + entry + r'''
        entered_action = true;
    }
};
''' + constructors + r'''
int main() {
    action_cycler initial;
    assert(initial.is_empty() && !initial.get()->is_valid());
    action_cycler cleared;
    cleared.clear();
    assert(cleared.is_empty() && cleared.get()->is_valid());
    CrawlHashTable saved;
    saved["type"].text = "ammo_action";
    saved["param"].number = -1;
    action_cycler loaded(_load_action(saved));
    assert(loaded.is_empty() && !loaded.get()->is_valid());
    // A saved base action loads as a valid but explicitly empty action.
    saved["type"].text = "action";
    saved.erase("param");
    action_cycler loaded_empty(_load_action(saved));
    assert(loaded_empty.is_empty() && loaded_empty.get()->is_valid());
    // Missing type preserves the compatibility fallback to invalid ammo.
    saved.erase("type");
    action_cycler missing_type(_load_action(saved));
    assert(missing_type.is_empty() && !missing_type.get()->is_valid());
    action_cycler enabled(make_shared<configured_action>(true));
    action_cycler disabled(make_shared<configured_action>(false));
    assert(disabled.get()->is_valid() && !disabled.get()->is_enabled());
    action_cycler *states[] = {&initial, &cleared, &loaded, &loaded_empty,
                               &missing_type, &enabled, &disabled};
    for (int i = 0; i < 7; ++i)
        for (bool have_candidates : {false, true}) {
            const bool needs_action = i < 5;
            candidates = have_candidates;
            messages.clear();
            binding_used = 0;
            action_cycler &cycler = *states[i];
            cycler.entered_action = false;
            cycler.target();
            assert(cycler.entered_action == !needs_action);
            assert(messages.size() == (needs_action ? 1u : 0u));
            assert(binding_used == (needs_action && candidates ? CMD_QUIVER_ITEM : 0));
            if (needs_action && candidates)
                assert(messages[0].find("test-remapped-key") != string::npos);
            else if (needs_action)
                assert(messages[0] == "You have nothing to quiver.");
        }
}
''')

    def test_candidate_lookup_includes_equipped_launcher(self) -> None:
        # Keep the actual candidate path connected to the equipped launcher,
        # instead of treating an empty quiver as having no inventory options.
        quiver = (ROOT / "crawl-ref/source/quiver.cc").read_text(encoding="utf-8")
        invent = (ROOT / "crawl-ref/source/invent.cc").read_text(encoding="utf-8")
        self.assertIn("_any_items_to_quiver()",
                      block_after(quiver, "bool anything_to_quiver()"))
        self.assertIn("any_items_of_type(OSEL_QUIVER_ACTION)",
                      block_after(quiver, "static bool _any_items_to_quiver()"))
        selector = invent[invent.index("case OSEL_QUIVER_ACTION:",
                                       invent.index("case OSEL_QUIVER_ACTION:") + 1):]
        selector = selector[:selector.index("case OSEL_WORN_JEWELLERY_OR_TALISMAN:")]
        self.assertIn("quiver::slot_to_action(i.link)", selector)
        action = block_after(quiver, "shared_ptr<action> slot_to_action(int slot)")
        launcher = block_after(action, "else if (you.weapon()")
        self.assertIn("is_range_weapon(*you.weapon())", action)
        self.assertIn("return get_primary_action();", launcher)


class AndroidFirstRunTests(unittest.TestCase):
    def test_auxiliary_pages_share_launcher_orientation_and_safe_width(self) -> None:
        android = "{http://schemas.android.com/apk/res/android}"
        main = ANDROID_RES.parent
        manifest = ET.parse(main / "AndroidManifest.xml")
        orientations = {a.get(android + "name"): a.get(android + "screenOrientation")
                        for a in manifest.iter("activity")}
        java = main / "java/org/develz/crawl"
        for page in ("DCSSLauncher", "DCSSTextViewer", "DCSSTextEditor", "DCSSMorgue", "DCSSMods"):
            self.assertEqual("user", orientations["." + page])
            source = (java / (page + ".java")).read_text()
            self.assertIn("AuxiliaryPage.install(this,", block_after(source, "void onCreate("))
        policy = (java / "AuxiliaryPage.java").read_text()
        self.assertIn("DungeonCrawlStoneSoup.orientationFor(choice)", policy)
        self.assertIn('preferences(activity).getInt("screen_orientation", 0)', policy)
        self.assertIn("Type.systemBars()", policy)
        self.assertIn("Type.displayCutout()", policy)
        launcher = (java / "DCSSLauncher.java").read_text()
        selected = block_after(launcher, "void onItemSelected(")
        self.assertLess(selected.index('putInt("screen_orientation"'),
                        selected.index("AuxiliaryPage.applyOrientation(this)"))
        self.assertIn('intent.putExtra("screen_orientation"', launcher)

    def test_first_dungeon_frame_consumes_keyboard_geometry(self) -> None:
        startup = block_after((SOURCE.parent / "startup.cc").read_text(), "static void _post_init(")
        publish = startup.index("jni_input_context(")
        consume = startup.index("android_take_layout_change()", publish)
        layout = startup.index("tiles.resize();", consume)
        self.assertLess(layout, startup.index("viewwindow();"))
        bridge = (ANDROID_RES.parent / "java/org/libsdl/app/SDLActivity.java").read_text()
        update = block_after(bridge, "void jniInputContext(")
        self.assertLess(update.index("prepareDungeonKeyboard()"), update.index("setInputContext("))
        self.assertLess(update.index("setInputContext("), update.index("updateSurfaceSize()"))
        self.assertLess(update.index("updateSurfaceSize()"), update.index("ready.countDown()"))
        self.assertIn("nativeSetAndroidLayoutEnv(", block_after(bridge, "void updateSurfaceSize()"))

    def test_control_letter_labels_match_dispatched_android_keycodes(self) -> None:
        # DCSSKeyboardBase.onClick parses tag codes verbatim into KeyEvents.
        # Android KEYCODE_A..Z are consecutive (29..54); CTRL_LEFT is 113.
        android = "{http://schemas.android.com/apk/res/android}"
        root = ET.parse(ANDROID_RES / "layout/keyboard_ctrl.xml").getroot()
        checked = set()
        for node in root.iter("Button"):
            label = node.attrib.get(android + "text", "")
            match = re.match(r"\^([a-z])", label)
            if not match:
                continue
            letter = match.group(1)
            codes = [int(code) for code in node.attrib[android + "tag"].split(",")]
            self.assertEqual([113, 29 + ord(letter) - ord("a")], codes, label)
            checked.add(letter)
        self.assertIn("l", checked)  # ^l must send Ctrl+L (40), not Ctrl+N (42).

    def string_names(self, qualifier: str) -> set[str]:
        root = ET.parse(ANDROID_RES / qualifier / "strings.xml").getroot()
        return {node.attrib["name"] for node in root if "name" in node.attrib}

    def test_generic_chinese_resources_cover_the_android_shell(self) -> None:
        # A Chinese language with a non-CN region resolves values-zh rather
        # than values-zh-rCN. It must not silently inherit visible English UI.
        default_names = self.string_names("values")
        zh_names = self.string_names("values-zh")
        self.assertEqual(default_names, zh_names)
        for qualifier, label in (("values", "Restore on-screen controls"),
                                 ("values-zh", "恢复屏幕键盘"),
                                 ("values-zh-rCN", "恢复屏幕键盘")):
            root = ET.parse(ANDROID_RES / qualifier / "strings.xml").getroot()
            self.assertEqual(label, root.findtext("string[@name='keyboard_restore']"))

    def test_android_shell_retains_english_fallback_resources(self) -> None:
        # Check the fallback artifact, not a simulated Android locale resolver.
        # Activity resource selection still needs a device smoke test in both
        # Chinese and an unsupported locale.
        root = ET.parse(ANDROID_RES / "values/strings.xml").getroot()
        strings = {node.attrib["name"]: node.text
                   for node in root.findall("string")}
        expected = {
            "start_game": "Start Game",
            "edit_rc": "Edit Init File",
            "virtual_keyboard": "Virtual keyboard",
            "extra_keyboard": "Extra directional pad",
            "keyboard_size": "Keyboard size",
            "keyboard_explore": "Explore",
            "keyboard_autofight": "Auto-fight",
            "keyboard_autofire": "Auto-fire",
            "keyboard_rest": "Rest",
            "keyboard_wait": "Wait",
            "keyboard_inventory": "Inventory",
            "keyboard_pickup": "Pick up",
        }
        for name, text in expected.items():
            self.assertEqual(text, strings[name], name)

    def test_compact_action_buttons_have_localized_accessibility_names(self) -> None:
        root = ET.parse(ANDROID_MOBILE_LAYOUT).getroot()
        android = "{http://schemas.android.com/apk/res/android}"
        expected = {
            "key_mobile_explore": "@string/keyboard_explore",
            "key_mobile_autofight": "@string/keyboard_autofight",
            "key_mobile_autofire": "@string/keyboard_autofire",
            "key_mobile_5": "@string/keyboard_wait",
            "key_mobile_inventory": "@string/keyboard_inventory",
            "key_mobile_pickup": "@string/keyboard_pickup",
        }
        actual = {}
        for node in root.iter("Button"):
            resource_id = node.attrib.get(android + "id", "").removeprefix("@+id/")
            if resource_id in expected:
                actual[resource_id] = node.attrib.get(android + "contentDescription")
        self.assertEqual(expected, actual)

    def test_pointer_buttons_are_hit_tested_without_prior_motion(self) -> None:
        source = UI_CC.read_text(encoding="utf-8")
        event_loop = block_after(source, "void pump_events(int wait_event_timeout)")
        pointer_cases = event_loop[event_loop.index("case WME_MOUSEBUTTONDOWN:"):
                                   event_loop.index("default:")]
        for event_type in ("WME_MOUSEBUTTONDOWN", "WME_MOUSEBUTTONUP",
                           "WME_MOUSEMOTION"):
            self.assertIn("case %s:" % event_type, pointer_cases)
        self.assertIn("ui_root.update_hover_path();", pointer_cases)


class QuickAccessPanelTests(unittest.TestCase):
    def setUp(self) -> None:
        self.source = SOURCE.read_text(encoding="utf-8")

    def block_after(self, anchor: str) -> str:
        return block_after(self.source, anchor)

    def command_entries(self) -> list[tuple[str, str, str, str]]:
        table = self.block_after("const command_entry commands[] =")
        pattern = r'\{"([^"]+)",\s*"([^"]+)",\s*(TILEG?_\w+),\s*(CMD_\w+)\},'
        entries = re.findall(pattern, table)
        # Reject an unparsed initializer, not merely accept a subset.
        self.assertEqual("{}", re.sub(r"\s+", "", re.sub(pattern, "", table)))
        return entries

    def test_cards_wrap_text_without_truncating_the_live_list(self) -> None:
        # Static regression checks only; actual fitting and scrolling need SDL.
        self.assertIn("entry.name = spell_title(spell)", self.source)
        self.assertIn("entry.name = ability_name(tal.which)", self.source)
        self.assertIn("entry.cost = make_cost_description(tal.which)", self.source)
        self.assertIn("set_wrap_text(true)", self.block_after("_drawer_text("))
        section = self.block_after("const auto add_quick_section =")
        self.assertIn("for (const quick_entry &entry : entries)", section)
        self.assertNotRegex(section, r"\b(?:break|continue)\b")
        for value in ("entry.name", "_quick_entry_caption(entry)", "entry.reason"):
            self.assertRegex(section, r"_drawer_text\(formatted_string\(\s*" + re.escape(value))
        self.assertIn('T_("MP")', self.source)

    def test_inline_sections_require_a_non_empty_list(self) -> None:
        section = self.block_after("const auto add_quick_section =")
        self.assertRegex(section, r"if \(entries.empty\(\)\)\s*return;")
        self.assertLess(section.index("entries.empty()"), section.index("content->add_child(title)"))
        for entries, label, spell in (
            ("_quick_spell_entries()", "All spells", "true"),
            ("_quick_ability_entries()", "All abilities", "false"),
        ):
            self.assertIn(f'add_quick_section({entries}, T_("{label}"), {spell});', self.source)
        self.assertRegex(self.source, r"if \(section != CommandMenuSection::ABILITIES\)\s*"
                         r"add_quick_section\(_quick_spell_entries\(\)")
        self.assertRegex(self.source, r"if \(section != CommandMenuSection::SPELLS\)\s*"
                         r"add_quick_section\(_quick_ability_entries\(\)")

    def test_ordinary_spell_and_ability_commands_are_preserved(self) -> None:
        for command in ("CMD_DISPLAY_SPELLS", "CMD_USE_ABILITY"):
            self.assertIn(command, self.source)

    def test_single_scroller_has_no_page_or_submenu_navigation(self) -> None:
        menu = self.block_after("command_type show_topbar_command_menu")
        description = self.block_after("const auto describe =")
        # The independent modal hint has its own scrolling body. Only the
        # main panel must have a single shared scroller for all its sections.
        panel = menu.replace(description, "", 1)
        self.assertEqual(1, panel.count("make_shared<DrawerScroller>()"))
        self.assertIn("scroller->set_child(content);", panel)
        self.assertIn("content->add_child(command_grid);", menu)
        self.assertIn("content->add_child(grid);", menu)
        for absent in ('"Previous"', '"Next"', '"Back"',
                       "QUICK_ICON_PAGE_SIZE", "turn_page", "show_page"):
            self.assertNotIn(absent, menu)
        self.assertIn("cancel_drag()", self.block_after("const auto describe ="))

    def test_description_escape_is_consumed_before_focus_reset(self) -> None:
        description = self.block_after("const auto describe =")
        self.assertIn("auto popup = make_shared<ui::Popup>(details);", description)
        self.assertIn("details->add_child(detail_scroll);", description)
        handler = block_after(description, "const auto detail_key =")
        exit_guard = block_after(handler, "if (ui::key_exits_popup(event.key(), true))")
        self.assertIn("dismissed = true;", exit_guard)
        self.assertIn("return true;", exit_guard)
        self.assertIn("detail_scroll->on_event(event)", handler)
        for receiver in ("dismiss", "popup"):
            binding = f"{receiver}->on_keydown_event(detail_key);"
            self.assertIn(binding, description)
            self.assertLess(description.index(binding), description.index("ui::run_layout("))
        # Escape must reach the handler on the initially focused close button,
        # before UIRoot can clear focus, and returning must reset the old drag.
        self.assertIn("ui::run_layout(popup, dismissed, dismiss);", description)
        self.assertLess(description.index("ui::run_layout("),
                        description.index("owner->cancel_drag();"))

    def test_child_description_callbacks_do_not_own_their_scroller(self) -> None:
        # The scroller owns content -> buttons -> callbacks. Retaining a
        # shared scroller in either stored description callback leaks that
        # complete tree whenever the menu is dismissed.
        self.assertIn("const weak_ptr<DrawerScroller> weak_scroller = scroller;",
                      self.source)
        self.assertIn("const auto describe = [weak_scroller]", self.source)
        self.assertIn("button->on_describe = [weak_scroller, idx, is_spell]",
                      self.source)
        for anchor in ("const auto describe =",
                       "button->on_describe = [weak_scroller, idx, is_spell]"):
            callback = self.block_after(anchor)
            self.assertRegex(callback, r"if \(const auto owner = weak_scroller.lock\(\)\)\s*owner->cancel_drag\(\);")
            self.assertNotIn("scroller->", callback)

    def test_selection_uses_the_normal_cast_and_activate_calls(self) -> None:
        # z reaches cast_a_spell(true, ...); Z would pass false. Nothing may
        # cast or activate behind those calls.
        self.assertIn("cast_a_spell(true, quick_spell)", self.source)
        self.assertNotIn("cast_a_spell(false", self.source)
        self.assertNotIn("your_spells(", self.source)
        self.assertIn("get_talent(quick_ability)", self.source)
        self.assertIn("activate_talent(tal)", self.source)

    def test_all_commands_keep_their_fixed_order_and_identity(self) -> None:
        combat, explore, info, system = ("Combat and items", "Explore and map",
                                         "Character and info", "System")
        expected = [
            (combat, "Auto-fight in place", "TILEG_CMD_AUTOFIGHT", "AUTOFIGHT_NOMOVE"),
            (combat, "Attack", "TILE_WPN_LONG_SWORD", "PRIMARY_ATTACK"),
            (combat, "Fire Item", "TILE_MI_STONE", "FIRE_ITEM_NO_QUIVER"),
            (combat, "Quiver", "TILE_MI_ARROW", "QUIVER_ITEM"),
            (combat, "Evoke", "TILE_WAND_OFFSET", "EVOKE"),
            (combat, "Swap Weapon", "TILE_WPN_DAGGER", "WEAPON_SWAP"),
            (combat, "Inventory", "TILEG_MENU_INVENTORY", "DISPLAY_INVENTORY"),
            (combat, "Pick Up", "TILEG_MENU_PICKUP", "PICKUP"),
            (combat, "Drop", "TILEG_CMD_DROP", "DROP"),
            (combat, "Orders", "TILEG_ABILITY_BEOGH_RECALL", "SHOUT"),
            (combat, "Spells", "TILEG_MENU_SPELLS", "DISPLAY_SPELLS"),
            (combat, "Abilities", "TILEG_MENU_ABILITIES", "USE_ABILITY"),
            (explore, "Auto-explore", "TILEG_MENU_EXPLORE", "EXPLORE"),
            (explore, "Map", "TILEG_MENU_MAP", "DISPLAY_MAP"),
            (explore, "Travel", "TILEG_CMD_INTERLEVEL_TRAVEL", "INTERLEVEL_TRAVEL"),
            (explore, "Overview", "TILEG_CMD_DISPLAY_OVERMAP", "DISPLAY_OVERMAP"),
            (explore, "Search", "TILEG_CMD_SEARCH_STASHES", "SEARCH_STASHES"),
            (explore, "Full View", "TILEG_MENU_LOOK", "FULL_VIEW"),
            (explore, "Exit", "TILEG_MENU_EXIT", "NO_CMD"),
            (info, "Character", "TILEG_MENU_CHARACTER", "RESISTS_SCREEN"),
            (info, "Skills", "TILEG_MENU_SKILLS", "DISPLAY_SKILLS"),
            (info, "Religion", "TILEG_MENU_RELIGION", "DISPLAY_RELIGION"),
            (info, "Mutations", "TILEG_MENU_MUTATIONS", "DISPLAY_MUTATIONS"),
            (info, "Memorise", "TILEG_MENU_MEMORISE", "MEMORISE_SPELL"),
            (info, "Known Objects", "TILEG_MENU_KNOWN_ITEMS", "DISPLAY_KNOWN_OBJECTS"),
            (info, "Messages", "TILEG_CMD_REPLAY_MESSAGES", "REPLAY_MESSAGES"),
            (info, "Gold", "TILEG_ABILITY_ZIN_DONATE_GOLD", "LIST_GOLD"),
            (system, "Commands", "TILEG_MENU_HELP", "DISPLAY_COMMANDS"),
            (system, "System Menu", "TILEG_CMD_GAME_MENU", "GAME_MENU"),
        ]
        self.assertEqual([(section, label, tile, "CMD_" + cmd)
                          for section, label, tile, cmd in expected],
                         self.command_entries())
        # Sections are contiguous runs; each run gets one heading and grid.
        sections = [section for section, _, _, _ in self.command_entries()]
        runs = [section for i, section in enumerate(sections)
                if i == 0 or sections[i - 1] != section]
        self.assertEqual([combat, explore, info, system], runs)
        loop = self.block_after("for (const auto &entry : commands)")
        self.assertIn('_command_menu_text("android command menu", entry.section)', loop)
        self.assertIn("command_grid = make_shared<CommandGrid>(3, min_command_width);", loop)
        # Focused full-list views omit the entire command grid. The ordinary
        # menu must still include every table entry in the same order.
        section_guard = r"if \(section != CommandMenuSection::ALL\)\s*break;"
        self.assertRegex(loop, section_guard)
        self.assertNotRegex(re.sub(section_guard, "", loop), r"\b(?:continue|break)\b")
        self.assertIn("command_grid->append(button);", loop)
        self.assertIn("you.visible_igrd(you.pos()) == NON_ITEM", loop)
        self.assertIn("command = feat_stair_direction(feature);", loop)
        self.assertIn("feat_is_altar(feature)", loop)
        for reason in ("No items here", "No exit here"):
            self.assertIn(f'summary_key = "{reason}";', loop)
        self.assertRegex(loop, r"if \(!available\)\s*describe\(label, summary\);\s*else\s*\{")
        self.assertRegex(loop, r"if \(command == CMD_DISPLAY_SPELLS\)\s*"
                         r"selected_section = CommandMenuSection::SPELLS;\s*"
                         r"else if \(command == CMD_USE_ABILITY\)\s*"
                         r"selected_section = CommandMenuSection::ABILITIES;\s*"
                         r"else\s*selected_command = command;\s*done = true;")

    def test_menu_does_not_resize_surface_or_toggle_keyboard(self) -> None:
        for absent in ("show_keyboard(", "hide_keyboard(", "toggle_keyboard(",
                       "set_keyboard_height(", "resize_window(", "do_layout(",
                       "SDL_SetWindowSize(", "SDL_StartTextInput(", "SDL_StopTextInput("):
            self.assertNotIn(absent, self.source)

    def test_unavailable_entries_describe_without_selecting(self) -> None:
        spells = self.block_after("static vector<quick_entry> _quick_spell_entries")
        abilities = self.block_after("static vector<quick_entry> _quick_ability_entries")
        self.assertIn("spell_uselessness_reason(spell, true, true)", spells)
        self.assertIn("entry.usable = entry.reason.empty();", spells)
        self.assertIn("check_ability_possible(tal.which, true, &entry.reason)", abilities)
        self.assertIn('"Unavailable"', abilities)
        section = self.block_after("const auto add_quick_section =")
        self.assertRegex(section, r"if \(!usable\)\s*describe\(name, reason\);\s*else\s*\{")
        self.assertRegex(section, r"\[&, idx, is_spell, usable, name, reason, describe\]")
        self.assertIn("const int idx = entry.idx;", section)
        selection = block_after(section, "else")
        self.assertIn("quick_spell = (spell_type)idx;", selection)
        self.assertIn("quick_ability = (ability_type)idx;", selection)
        self.assertIn("done = true;", selection)

    def test_selection_runs_only_after_the_drawer_layout_is_popped(self) -> None:
        popped = self.source.rindex("ui::pop_layout();")
        self.assertLess(popped, self.source.index("cast_a_spell(true,"))
        self.assertLess(popped, self.source.index("activate_talent(tal)"))
        self.assertLess(popped, self.source.index("get_talent(quick_ability)"))

    def test_description_is_reached_by_the_right_button(self) -> None:
        # SDLActivity.onTouch() replays a held touch as the right button at
        # release, so the drawer must not try to time the press itself.
        handler = self.block_after("class QuickButton final : public MenuButton")
        self.assertIn("ui::MouseEvent::Button::Right", handler)
        self.assertIn("on_describe()", handler)
        for absent in ("QUICK_LONG_PRESS", "m_pressing", "m_press_ticks",
                       "get_ticks", "windowmanager.h"):
            self.assertNotIn(absent, self.source, absent)
        right = block_after(handler, "if (mouse.button() == ui::MouseEvent::Button::Right)")
        self.assertIn("return true;", right)
        self.assertNotIn("MenuButton::on_event", right)
        self.assertIn("ui::Event::Type::MouseUp", handler)
        describe = self.block_after("button->on_describe = [weak_scroller, idx, is_spell]")
        self.assertIn("describe_spell((spell_type)idx);", describe)
        self.assertIn("describe_ability((ability_type)idx);", describe)
        self.assertIn("cancel_drag()", describe)

    def test_every_menu_label_resolves_in_both_description_databases(self) -> None:
        used = {"%s|%s" % match for match in MENU_TEXT_CALL.findall(self.source)}
        # Labels now also reach TextDB through the command inventory and the
        # inline-section helper; direct literal calls alone miss those sinks.
        labels = {label for _, label, _, _ in self.command_entries()}
        labels.update(("Enter Shop", "Enter", "Go Upstairs", "Go Downstairs"))
        for section, _, _, _ in self.command_entries():
            used.add("android command menu|" + section)
        for label in labels:
            used.add("android command menu|" + label)
            # Exit's summary always becomes an actual stair label or the
            # unavailable reason before reaching the display sink.
            if label != "Exit":
                used.add("android command menu summary|" + label)
        for label in ("Quick Cast", "Quick Abilities"):
            used.add("android command menu|" + label)
        for reason in ("No items here", "No exit here"):
            used.add("android command menu summary|" + reason)
        self.assertIn("android command menu|Quick Cast", used)
        self.assertIn("android command menu|Quick Abilities", used)
        for path in (DESCRIPT_EN, DESCRIPT_ZH):
            self.assertEqual([], sorted(used - database_keys(path)), str(path))

    def test_menu_invariants_reject_minimal_regressions(self) -> None:
        # Run the same checks over in-memory negative mutations; never edit
        # the production source during tests. These remain static guards,
        # not a replacement for the parent task's SDL/device event testing.
        original = self.source
        mutations = (
            ("CMD_EXPLORE}", "CMD_PICKUP}",
             self.test_all_commands_keep_their_fixed_order_and_identity),
            ("command_grid->append(button);", "continue;",
             self.test_all_commands_keep_their_fixed_order_and_identity),
            ("if (!usable)", "if (usable)",
             self.test_unavailable_entries_describe_without_selecting),
            ("get_talent(quick_ability)", "get_talent(ABIL_NON_ABILITY)",
             self.test_selection_uses_the_normal_cast_and_activate_calls),
            ("tiles.set_need_redraw();", "tiles.do_layout();",
             self.test_menu_does_not_resize_surface_or_toggle_keyboard),
            ("owner->cancel_drag();", "/* missing drag reset */",
             self.test_single_scroller_has_no_page_or_submenu_navigation),
            ("dismiss->on_keydown_event(detail_key);", "/* no focus-target handler */",
             self.test_description_escape_is_consumed_before_focus_reset),
            ("const auto describe = [weak_scroller]", "const auto describe = [scroller]",
             self.test_child_description_callbacks_do_not_own_their_scroller),
            ("button->on_describe = [weak_scroller, idx, is_spell]",
             "button->on_describe = [scroller, idx, is_spell]",
             self.test_child_description_callbacks_do_not_own_their_scroller),
        )
        try:
            for before, after, check in mutations:
                with self.subTest(mutation=before):
                    self.assertIn(before, original)
                    self.source = original.replace(before, after)
                    with self.assertRaises(AssertionError):
                        check()
        finally:
            self.source = original


class ContextActionRefreshTests(unittest.TestCase):
    """Guard the two real input loops against stale in-place mode labels.

    These source checks establish publication lifetime and ordering, not JNI
    delivery; equip/unequip and rune/gem label changes still need device tests.
    """

    CASES = (
        ("menu.cc", "void Menu::do_menu()",
         "while (alive && !done && !crawl_state.seen_hups)", "ui::pump_events();"),
        ("prompt.cc", "vector<MenuEntry *> PromptMenu::show_in_msgpane()",
         "while (true)", "int key = get_ch();"),
    )

    def assert_refreshes_each_wait(self, function: str, loop_anchor: str,
                                  wait: str) -> None:
        loop = block_after(function, loop_anchor)
        # No nested scope may destroy InputActionScope before the input wait.
        # Match the direct loop prefix, including its Android-only guard.
        clean = re.sub(r"//[^\n]*", "", loop)
        self.assertRegex(
            clean,
            r"^\{\s*#ifdef __ANDROID__\s*"
            r"ui::InputScreen keyboard_screen;\s*"
            r"std::array<ui::InputAction, 6> keyboard_actions;\s*"
            r"vector<ui::InputAction> keyboard_more;\s*"
            r"keyboard_descriptor\(keyboard_screen, keyboard_actions, keyboard_more\);\s*"
            r"ui::InputActionScope keyboard_scope\(keyboard_screen,\s*"
            r"std::move\(keyboard_actions\),\s*ui::top_layout\(\),\s*"
            r"std::move\(keyboard_more\)\);\s*#endif")
        for marker in ("keyboard_descriptor(", "ui::InputActionScope keyboard_scope("):
            self.assertEqual(1, function.count(marker))
            self.assertLess(loop.index(marker), loop.index(wait))

    def test_menu_and_prompt_publish_current_actions_each_input_wait(self) -> None:
        for filename, signature, loop, wait in self.CASES:
            with self.subTest(source=filename):
                source = (ROOT / "crawl-ref/source" / filename).read_text(encoding="utf-8")
                self.assert_refreshes_each_wait(block_after(source, signature), loop, wait)

    def test_publication_outside_loop_is_rejected(self) -> None:
        for filename, signature, anchor, wait in self.CASES:
            source = (ROOT / "crawl-ref/source" / filename).read_text(encoding="utf-8")
            function = block_after(source, signature)
            loop = block_after(function, anchor)
            android_start = loop.index("#ifdef __ANDROID__")
            android_end = loop.index("#endif", android_start) + len("#endif")
            publication = loop[android_start:android_end]
            descriptor = ("keyboard_descriptor(keyboard_screen, keyboard_actions, "
                          "keyboard_more);")
            scope_match = re.search(
                r"ui::InputActionScope keyboard_scope\(keyboard_screen,\s*"
                r"std::move\(keyboard_actions\),\s*ui::top_layout\(\),\s*"
                r"std::move\(keyboard_more\)\);", publication)
            self.assertIsNotNone(scope_match)
            for moved in (publication, descriptor, scope_match.group()):
                with self.subTest(source=filename, moved=moved):
                    # Keep each production statement present, but hoist it
                    # once before the loop: the original stale-label bug.
                    mutated = function.replace(moved, "", 1)
                    insertion = mutated.index(anchor)
                    mutated = mutated[:insertion] + moved + "\n" + mutated[insertion:]
                    with self.assertRaises(AssertionError):
                        self.assert_refreshes_each_wait(mutated, anchor, wait)


class GameActionRowTests(unittest.TestCase):
    """The dungeon's own action row and the wait/rest split of the centre key.

    Static checks only: the descriptor branch, the Java tag switch and the
    resources it names. Turn accounting and delivery need device tests.
    """

    GAME_ROW = ("CMD_REST", "CMD_QUAFF", "CMD_READ", "CMD_FIRE", "CMD_CAST_SPELL",
                "CMD_USE_ABILITY")
    GAME_LABELS = ("keyboard_rest", "keyboard_quaff", "keyboard_read", "keyboard_fire",
                   "keyboard_cast", "keyboard_ability")

    def setUp(self) -> None:
        self.ui_h = (ROOT / "crawl-ref/source/ui.h").read_text(encoding="utf-8")
        self.ui_cc = UI_CC.read_text(encoding="utf-8")
        self.java = (ROOT / "crawl-ref/source/android-project/app/src/main/java/"
                     "org/develz/crawl/DCSSKeyboard.java").read_text(encoding="utf-8")

    def screens(self) -> list:
        body = block_after(self.ui_h, "enum class InputScreen")
        body = re.sub(r"//[^\n]*", "", body)
        return re.findall(r"\b[A-Z][A-Z_]*\b", body)

    def game_branch(self) -> str:
        function = block_after(self.ui_cc, "InputDescriptor input_descriptor()")
        anchor = "else if (result.context == InputContext::GAME)"
        self.assertIn(anchor, function)
        # A registered scope on top of the dungeon must win over these actions.
        self.assertLess(function.index("input_action_scope->owner == top_layout()"),
                        function.index(anchor))
        return block_after(function, anchor)

    def test_game_screen_ordinal_is_shared_with_java(self) -> None:
        screens = self.screens()
        # Append-only: the value is shared with DCSSKeyboard.java.
        self.assertEqual(screens.index("QUIVER") + 1, screens.index("GAME"))
        self.assertIn("case %d: // Ordinary dungeon commands" % screens.index("GAME"),
                      self.java)

    def test_game_actions_follow_the_live_bindings(self) -> None:
        branch = self.game_branch()
        row = block_after(branch, "static const command_type row[6] =")
        self.assertEqual(list(self.GAME_ROW), re.findall(r"CMD_\w+", row))
        self.assertIn("_printable_command_key(row[slot])", branch)
        # Only printable characters reach the game through the
        # InputConnection; CK_* keys need the native bridge allowlist.
        helper = block_after(self.ui_cc, "static int _printable_command_key(command_type cmd)")
        self.assertIn("command_to_keys(cmd)", helper)
        self.assertIn("key >= 32 && key <= 126", helper)
        self.assertNotIn("CK_", branch)
        self.assertIn("InputScreen::GAME", branch)

    def test_java_labels_resolve_by_slot(self) -> None:
        case = self.java[self.java.index("// Ordinary dungeon commands"):]
        case = case[:case.index("break;")]
        self.assertIn("switch (slot)", case)
        labelled = dict(re.findall(r"case (\d): return R\.string\.(keyboard_\w+);", case))
        self.assertEqual({str(i): name for i, name in enumerate(self.GAME_LABELS)},
                         labelled)
        for qualifier in ("values", "values-zh"):
            strings = AndroidFirstRunTests().string_names(qualifier)
            for name in self.GAME_LABELS + ("keyboard_wait",):
                self.assertIn(name, strings, qualifier)

    def test_centre_key_waits_only_in_the_dungeon(self) -> None:
        function = block_after(self.java, "public void setInputContext(")
        self.assertRegex(function, r"retarget\(R\.id\.key_mobile_5,\s*gameplay \? "
                         r"KeyEvent\.KEYCODE_PERIOD : KeyEvent\.KEYCODE_NUMPAD_5,\s*"
                         r"gameplay \? getResources\(\)\.getString\(R\.string\.keyboard_wait\)"
                         r" : \"5\"\);")
        self.assertNotIn("R.string.keyboard_rest", function)
        # The static layout pairs the wait label with the wait key
        # (KEYCODE_PERIOD = 56) so no publish window shows Wait but rests.
        root = ET.parse(ANDROID_MOBILE_LAYOUT).getroot()
        android = "{http://schemas.android.com/apk/res/android}"
        tags = {node.attrib.get(android + "id"): node.attrib.get(android + "tag")
                for node in root.iter("Button")}
        self.assertEqual("56", tags["@+id/key_mobile_5"])

    def test_orders_prompt_publishes_its_keys_with_java_labels(self) -> None:
        screens = self.screens()
        self.assertIn("case %d: // Shout and ally orders prompt" % screens.index("SHOUT"),
                      self.java)
        shout = (ROOT / "crawl-ref/source/shout.cc").read_text(encoding="utf-8")
        prompt = block_after(shout, "static int _issue_orders_prompt()")
        scope = prompt[prompt.index("ui::InputActionScope keyboard_scope(ui::InputScreen::SHOUT"):]
        scope = scope[:scope.index("#endif")]
        keys = re.findall(r"ui::InputAction\(\"\", ('.')\)", scope)
        self.assertEqual(["'t'", "'a'", "'r'", "'s'", "'g'", "'f'"], keys)
        # Published before the prompt's own input wait, inside the same block.
        self.assertLess(prompt.index("keyboard_scope"), prompt.index("get_ch()"))
        case = self.java[self.java.index("// Shout and ally orders prompt"):]
        case = case[:case.index("break;")]
        labelled = re.findall(r"case ('.'): return R\.string\.(keyboard_\w+);", case)
        self.assertEqual(keys, [key for key, _ in labelled])
        for qualifier in ("values", "values-zh"):
            strings = AndroidFirstRunTests().string_names(qualifier)
            for _, name in labelled:
                self.assertIn(name, strings, qualifier)

    def test_wait_and_rest_labels_differ_in_every_locale(self) -> None:
        for qualifier in ("values", "values-zh", "values-zh-rCN"):
            root = ET.parse(ANDROID_RES / qualifier / "strings.xml").getroot()
            text = {node.attrib.get("name"): node.text for node in root}
            self.assertNotEqual(text["keyboard_rest"], text["keyboard_wait"], qualifier)


class MoreActionsTests(unittest.TestCase):
    """The More slot: one sentinel key, a native popup, keys queued as typed."""

    SOURCE_DIR = ROOT / "crawl-ref/source"

    def read(self, name: str) -> str:
        return (self.SOURCE_DIR / name).read_text(encoding="utf-8")

    def test_sentinel_key_is_shared_by_native_bridge_and_java(self) -> None:
        ui_h = self.read("ui.h")
        self.assertIn("constexpr int INPUT_MORE_KEY = CK_F10;", ui_h)
        cio = self.read("cio.h")
        # Android takes the non-Windows branch: keys count down from
        # CK_F15 = -279, so CK_F10 is -274.
        self.assertIn("#if defined(TARGET_OS_WINDOWS)", cio)
        posix = cio[cio.index("CK_F15 = -279"):]
        posix = posix[posix.index("#endif"):]
        names = re.findall(r"\bCK_F(\d+)\b", posix[:posix.index("CK_F0")])
        self.assertEqual(["14", "13", "12", "11", "10", "9", "8", "7", "6",
                          "5", "4", "3", "2", "1"], names)
        self.assertEqual(-279 + (15 - 10), -274)
        java = self.read("android-project/app/src/main/java/org/develz/crawl/DCSSKeyboard.java")
        self.assertIn("private static final int KEY_MORE = -274;", java)
        self.assertIn("case KEY_MORE: return R.string.keyboard_more;", java)
        syscalls = self.read("syscalls.cc")
        bridge = block_after(syscalls, "Java_org_libsdl_app_SDLActivity_nativeKeyboardKey")
        self.assertIn("case CK_F10:   sym = SDLK_F10; break;", bridge)
        for qualifier in ("values", "values-zh"):
            self.assertIn("keyboard_more", AndroidFirstRunTests().string_names(qualifier))

    def test_more_key_is_intercepted_before_widget_dispatch(self) -> None:
        ui_cc = self.read("ui.cc")
        deliver = block_after(ui_cc, "bool UIRoot::deliver_event(Event& event)")
        intercept = deliver.index("key == INPUT_MORE_KEY")
        self.assertLess(intercept, deliver.index("event.set_target(get_focused_widget()"))
        branch = deliver[intercept:deliver.index("#endif", intercept)]
        self.assertIn("show_more_actions_popup(*more)", branch)
        self.assertIn("macro_buf_add(chosen)", branch)
        self.assertIn("return true;", branch)
        # Only a scope owning the top layout may publish an overflow list.
        more = block_after(ui_cc, "const vector<InputAction>* input_more_actions()")
        self.assertIn("input_action_scope->owner == top_layout()", more)

    def test_projected_more_keeps_game_target_and_map_actions(self) -> None:
        projection = block_after(self.read("ui.cc"), "InputDescriptor project_input_actions(")
        action = block_after(self.read("ui.h"), "struct InputAction\n")
        TargetingSafetyTests.run_cpp(self, r'''
#include <array>
#include <cassert>
#include <string>
#include <vector>
using namespace std;
constexpr int INPUT_MORE_KEY = -274;
struct InputAction
''' + action + r''';
enum class InputContext { NAVIGATION };
struct InputDescriptor {
    int screen = 18;
    InputContext context = InputContext::NAVIGATION;
    array<InputAction, 6> actions;
};
int top_layout() { return 1; }
struct Scope { int owner = 1; vector<InputAction> more_actions; } scope;
Scope *input_action_scope = &scope;
struct { int context_direct_slots = 4; } layout;
const auto android_layout_env() -> decltype(layout) { return layout; }
string jni_action_label(int, int slot, int) { return to_string(slot); }
string keycode_to_name(int key) { return to_string(key); }
InputDescriptor project_input_actions(InputDescriptor page, vector<InputAction>* overflow)
''' + projection + r'''
int main() {
    InputDescriptor four;
    for (int i = 0; i < 4; ++i)
        four.actions[i] = InputAction("", 65 + i);
    vector<InputAction> overflow;
    assert(project_input_actions(four, &overflow).actions == four.actions);
    assert(overflow.empty());
    scope.more_actions.push_back(InputAction("Extra", 90));
    assert(project_input_actions(four, &overflow).actions[3].key == INPUT_MORE_KEY);
    assert(overflow.size() == 1 && overflow[0].label == "3");
    scope.more_actions.clear();
    for (int marker : {-1, 0, 5}) {
        InputDescriptor page;
        for (int i = 0; i < 6; ++i)
            page.actions[i] = InputAction(i == 3 ? "Fire" : "",
                                          i == marker ? INPUT_MORE_KEY : 65 + i);
        layout.context_direct_slots = 4;
        vector<InputAction> extra;
        auto shown = project_input_actions(page, &extra);
        assert(shown.actions[0].key == (marker == 0 ? INPUT_MORE_KEY : 65));
        assert(shown.actions[3].key == (marker == 0 ? 68 : INPUT_MORE_KEY));
        assert(!shown.actions[4].key && !shown.actions[5].key);
        assert(extra.size() == (marker == -1 ? 3u : 2u));
        assert(extra[0].label == (marker == 0 ? "4" : "Fire"));
        assert(extra[1].label == (marker == 0 ? "5" : "4"));
        for (size_t i = 0; i < extra.size(); ++i)
            assert(extra[i].key == (marker == 0 ? 69 : 68) + int(i));
        extra.clear();
        project_input_actions(shown, &extra);
        assert(extra.empty());
        layout.context_direct_slots = 6;
        assert(project_input_actions(page, &extra).actions == page.actions);
        assert(extra.empty());
    }
}
''')
        self.assertIn("ui::project_input_actions(ui::input_descriptor())",
                      self.read("windowmanager-sdl.cc"))
        self.assertIn("android_take_layout_change()", self.read("windowmanager-sdl.cc"))
        self.assertIn("actions.insert(actions.end(), extra.begin(), extra.end())",
                      self.read("ui.cc"))

    def test_spill_keeps_every_candidate_reachable(self) -> None:
        spill = block_after(self.read("ui.cc"), "void spill_input_actions(")
        self.assertIn("more.push_back(std::move(actions[actions.size() - 1]));", spill)
        self.assertIn("actions[actions.size() - 1] = InputAction(\"\", INPUT_MORE_KEY);", spill)
        for name, anchor in (("describe.cc", "ui::spill_input_actions(keyboard_actions, 2,"),
                             ("item-use.cc", "ui::spill_input_actions(actions, 2,"),
                             ("skill-menu.cc", "ui::spill_input_actions(actions, 2,")):
            self.assertIn(anchor, self.read(name), name)
        # Every spilling page hands its list to the scope it registers.
        self.assertIn("std::move(keyboard_more));", self.read("describe.cc"))
        skills = self.read("skill-menu.cc")
        skill_menu = block_after(skills, "class AndroidSkillMenu : public Menu")
        descriptor = block_after(skill_menu, "void keyboard_descriptor(")
        self.assertIn("screen = ui::InputScreen::SKILLS;", descriptor)
        self.assertIn("actions = skm.keyboard_actions();", descriptor)
        self.assertIn("more = skm.keyboard_more();", descriptor)
        # Menus reach the same scope through Menu::do_menu's keyboard_more().
        self.assertIn("more = keyboard_more();", self.read("menu.cc"))

    def test_map_and_targeter_publish_command_lists(self) -> None:
        for name, screen in (("viewmap.cc", "MAP"), ("directn.cc", "TARGET")):
            source = self.read(name)
            scope = source[source.index("ui::InputActionScope keyboard_scope(ui::InputScreen::%s" % screen):]
            scope = scope[:scope.index("#endif")]
            self.assertIn('{"", ui::INPUT_MORE_KEY}', scope)
            self.assertGreaterEqual(scope.count("ui::command_input_action(CMD_"), 10)
            # Control keys never cross the Java bridge: the list is native.
            self.assertNotIn("CONTROL(", scope)

    def test_native_more_labels_have_translations(self) -> None:
        source = self.read("dat/i18n/zh/source.txt")
        for label in ("Set target", "Cycle view", "All skills", "Switch action",
                      "Fight unarmed", "Switch list", "Describe item", "Clear target", "mode",
                      "help"):
            self.assertIn("\n%s\n" % label, source, label)
        for path in (DESCRIPT_EN, DESCRIPT_ZH):
            self.assertIn("android command menu|More actions", database_keys(path))


class QuickRowTests(unittest.TestCase):
    """The persistent single icon row along the bottom of the Android surface."""

    def setUp(self) -> None:
        self.tiles = TILESDL_CC.read_text(encoding="utf-8")
        self.header = TILESDL_H.read_text(encoding="utf-8")

    def fn(self, signature: str) -> str:
        return block_after(self.tiles, signature)

    def test_row_reuses_the_existing_region_classes(self) -> None:
        # No new UI class and no JNI/Java state: two more instances of the
        # regions the sidebar already uses, owned by TilesFramework.
        self.assertRegex(self.header, r"SpellRegion\s+\*m_region_quick_spl;")
        self.assertRegex(self.header, r"AbilityRegion\s+\*m_region_quick_abl;")
        init = self.fn("bool TilesFramework::initialise()")
        self.assertIn("m_region_quick_spl = new SpellRegion(m_init, true, true);", init)
        self.assertIn("m_region_quick_abl = new AbilityRegion(m_init, true);", init)
        # separate instances, not aliases of the sidebar regions
        self.assertIn("m_region_spl  = new SpellRegion(m_init);", init)
        self.assertIn("m_region_abl  = new AbilityRegion(m_init);", init)
        shutdown = self.fn("void TilesFramework::shutdown()")
        for member in ("m_region_quick_spl", "m_region_quick_abl"):
            self.assertIn("delete %s;" % member, shutdown)
            self.assertIn("%s = nullptr;" % member, shutdown)

    def test_quick_spell_row_keeps_z_semantics_without_moving_the_sidebar(self) -> None:
        # Phase B settled on cast_a_spell(true, ...), what z reaches after its
        # own selection step. The sidebar SpellRegion must keep its own call, so
        # Range checks and the overflow affordance are separately defaulted.
        header = SPELL_REGION_H.read_text(encoding="utf-8")
        self.assertRegex(
            header,
            r"SpellRegion\(const TileRegionInit &init,\s*bool check_range = false,\s*"
            r"bool quick_access = false\)")
        source = SPELL_REGION_CC.read_text(encoding="utf-8")
        self.assertIn("cast_a_spell(m_check_range, spell)", source)
        for absent in ("cast_a_spell(false", "cast_a_spell(true"):
            self.assertNotIn(absent, source, absent)

    def test_abilities_use_the_unchanged_normal_activate_path(self) -> None:
        source = ABILITY_REGION_CC.read_text(encoding="utf-8")
        self.assertIn("talent tal = get_talent(ability);", source)
        self.assertIn("activate_talent(tal)", source)
        self.assertIn("describe_ability(ability);", source)
        # The overflow sentinel is dispatched before the ordinary talent path.
        handler = block_after(source, "int AbilityRegion::handle_mouse")
        self.assertLess(handler.index("m_items[item_idx].idx == -1"),
                        handler.index("get_talent(ability)"))

    def test_row_requires_a_live_list_and_available_space(self) -> None:
        live = self.fn("void TilesFramework::quick_row_live_lists")
        self.assertIn("you.spell_no > 0", live)
        self.assertIn("your_talents(true).empty()", live)
        supported = self.fn("bool TilesFramework::quick_row_supported")
        for required in ("in_headless_mode()", "uses_top_hud()",
                         "uses_overlay_sidebar()", "!m_map_mode_enabled"):
            self.assertIn(required, supported, required)
        layout = self.fn("void TilesFramework::do_layout()")
        self.assertRegex(
            layout,
            r"int quick_row_h = m_quick_row_spells \|\| m_quick_row_abilities"
            r"\s*\? m_region_quick_spl->dy : 0;")
        self.assertRegex(
            layout,
            r"m_quick_row_shown\s*=\s*use_top_bar\s*&&\s*"
            r"quick_row_h > 0")
        # A live list yields on cramped surfaces where full LOS would fall
        # below the readable tile floor, then restores the message budget.
        self.assertRegex(
            layout,
            r"const int min_quick_tile_dy = min\(m_region_tile->dy, 14\);")
        self.assertRegex(
            layout,
            r"if \(quick_row_h > 0"
            r"\s*&& m_windowsz\.y - min_top_bar_h - msg_min_h - quick_row_h"
            r"\s*< ENV_SHOW_DIAMETER \* min_quick_tile_dy\)"
            r"\s*\{\s*quick_row_h = 0;\s*msg_min_h = top_bar_message_height\(0\);")
        # Empty lists or insufficient space leave no drawable/hittable cells.
        self.assertRegex(layout, r"m_region_quick_spl->resize\(0, 0\)")
        self.assertRegex(layout, r"m_region_quick_abl->resize\(0, 0\)")

    def test_row_height_leaves_the_budget_before_tile_arithmetic(self) -> None:
        layout = self.fn("void TilesFramework::do_layout()")
        # the short-surface top-HUD fallback is decided before the branch that
        # derives tile sizes, and it pays for the row
        self.assertLess(layout.index("const int min_tile_h"),
                        layout.index("int tile_avail_h"))
        for lhs in ("const int min_tile_h", "const int expanded_tile_h",
                    "int tile_avail_h"):
            self.assertIn("quick_row_h", statement(layout, lhs), lhs)
        # the dungeon still gets a full LOS out of what is left
        self.assertIn("tile_avail_h / m_region_tile->dy < ENV_SHOW_DIAMETER",
                      layout)
        # layout stacks dungeon -> messages -> stat bar -> quick row at bottom
        self.assertRegex(layout, r"const int quick_row_y = m_windowsz\.y - quick_row_h;")
        self.assertRegex(layout, r"const int stat_sy = quick_row_y - top_bar_h;")
        self.assertRegex(layout, r"const int msg_sy = stat_sy - msg_min_h;")
        self.assertRegex(layout, r"m_region_msg->place\(0, msg_sy, 0\)")
        self.assertRegex(layout, r"m_region_stat->place\(0, stat_sy, 0\)")
        self.assertRegex(layout, r"place_quick_row\(quick_row_y,")

    def test_row_is_one_visual_row_split_by_which_lists_are_live(self) -> None:
        place = self.fn("void TilesFramework::place_quick_row")
        places = re.findall(r"->place\(([^;]*)\);", place)
        self.assertEqual(2, len(places))
        for args in places:
            # both halves share the single bottom row's y
            self.assertIn("row_y", args)
        resizes = re.findall(r"->resize\(([^;]*)\);", place)
        self.assertEqual(2, len(resizes))
        for args in resizes:
            # one cell tall, or no cells at all -- never a second stacked row
            self.assertRegex(args, r"\?\s*1\s*:\s*0\s*$")
        # Count-aware allocation donates spare space to the other list. The
        # production matrix in test_android_quick_row.py checks all balances.
        self.assertIn("min(23, (int)you.spell_no)", place)
        self.assertIn("your_talents(true).size()", place)
        self.assertIn("min(ability_count, cells - spell_cells)", place)
        self.assertIn("spell_cells = min(spell_count, cells - ability_cells);", place)
        # The regions reserve an overflow button; no paging state is needed.
        for absent in ("m_grid_page", "swipe", "turn_page"):
            self.assertNotIn(absent, place, absent)

    def test_row_is_hidden_and_inert_outside_ordinary_command_input(self) -> None:
        for signature in ("void TilesFramework::render_quick_row",
                          "int TilesFramework::handle_quick_row_mouse"):
            block = self.fn(signature)
            for guard in ("!m_quick_row_shown",
                          "m_active_layer != LAYER_NORMAL",
                          "mouse_control::current_mode() != MOUSE_MODE_COMMAND"):
                self.assertIn(guard, block, "%s / %s" % (signature, guard))

    def test_taps_are_handled_by_the_regions_own_command_behaviour(self) -> None:
        quick = self.fn("int TilesFramework::handle_quick_row_mouse")
        self.assertIn("m_region_quick_spl->handle_mouse(event)", quick)
        self.assertIn("m_region_quick_abl->handle_mouse(event)", quick)
        # no bespoke button routing, activation or press timing lives here:
        # the >=500ms Android hold arrives as a right button and the regions
        # already describe on it, and releases already match nothing.
        for absent in ("wm_mouse_event::LEFT", "wm_mouse_event::RIGHT",
                       "get_ticks", "cast_a_spell", "activate_talent",
                       "describe_spell", "describe_ability"):
            self.assertNotIn(absent, quick, absent)
        # the row is a button strip, so no grid cursor or description tag is
        # left drawn over the HUD after a gesture
        self.assertIn("m_region_quick_spl->place_cursor(NO_CURSOR);", quick)
        self.assertIn("m_region_quick_abl->place_cursor(NO_CURSOR);", quick)

    def test_visibility_transition_is_polled_then_deferred(self) -> None:
        # polled on the normal redraw cadence, from inside viewwindow()
        tabs = self.fn("void TilesFramework::update_tabs()")
        self.assertIn("update_quick_row();", tabs)
        self.assertLess(tabs.index("update_quick_row();"),
                        tabs.index("uses_legacy_tabbed_sidebar"))
        poll = self.fn("void TilesFramework::update_quick_row")
        self.assertNotIn("do_layout", poll)
        self.assertNotIn("redraw_screen", poll)
        self.assertIn("m_quick_row_relayout = true;", poll)
        # applied from the input pump instead, never re-entrantly
        getch = self.fn("int TilesFramework::getch_ck()")
        self.assertIn("apply_quick_row_relayout();", getch)
        applied = self.fn("void TilesFramework::apply_quick_row_relayout")
        self.assertIn("m_in_quick_row_relayout", applied)
        self.assertIn("unwind_bool", applied)
        self.assertIn("do_layout();", applied)
        # rebuild the dungeon buffer for the new viewport before anything
        # renders it, as set_map_display() does
        self.assertLess(applied.index("do_layout();"),
                        applied.index("redraw_screen(false);"))

    def test_row_is_drawn_and_dispatched_outside_the_region_layers(self) -> None:
        redraw = self.fn("void TilesFramework::redraw()")
        self.assertIn("render_quick_row();", redraw)
        mouse = self.fn("int TilesFramework::handle_mouse")
        self.assertIn("handle_quick_row_mouse(event)", mouse)
        self.assertLess(mouse.index("handle_quick_row_mouse(event)"),
                        mouse.index("m_layers[m_active_layer]"))
        # never pushed into a layer: layout_statcol() pops the tail of that
        # vector by count when it rebuilds the tabs
        self.assertNotRegex(
            self.tiles,
            r"m_regions\.push_back\(m_region_quick_(spl|abl)\)")


if __name__ == "__main__":
    unittest.main()
