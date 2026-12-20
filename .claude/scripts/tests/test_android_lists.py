#!/usr/bin/env python3
"""Execute Android list layout and skill dispatch with focused UI doubles.

The layout test uses production UIMenu layout with a deterministic fixed-width
font double; real font shaping, SDL clipping and touch gestures require the
Android screenshots/instrumentation. The dispatcher test executes the shared
skill state-routing code, while the skill calculation backend remains a double.
"""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_android_quickbar as regression

ROOT = Path(__file__).resolve().parents[3]


class AndroidListTests(unittest.TestCase):
    def test_compact_inventory_titles_and_cross_category_selection_count(self):
        source = (ROOT / "crawl-ref/source/invent.cc").read_text()
        title = regression.block_after(source, "void InvMenu::set_title(const string &s)")
        count = regression.block_after(source, "string InvMenu::get_select_count_string")
        footer = regression.block_after(source, "string InvMenu::get_keyhelp")
        selections = regression.block_after(source, "vector<SelItem> InvMenu::get_selitems")
        drop = regression.block_after(source, "static string _drop_menu_titlefn")
        menu_source = (ROOT / "crawl-ref/source/menu.cc").read_text()
        get_selected = regression.block_after(menu_source, "void Menu::get_selected")
        selected_entries = regression.block_after(menu_source, "vector<MenuEntry*> Menu::selected_entries")
        # Execute the real title/footer and selection collector; page membership
        # is supplied directly, independently of the game's inventory loader.
        regression.TargetingSafetyTests.run_cpp(self, r'''
#define __ANDROID__
#define T_(s) (s)
#define ARRAYSZ(a) (sizeof(a) / sizeof((a)[0]))
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;
enum { MF_PAGED_INVENTORY=1, MF_MULTISELECT=2, MF_NOSELECT=4, MF_NO_WRAP_ROWS=8 };
struct { bool small=true; bool is_using_small_layout() { return small; } } tiles;
template<typename... Args> string make_stringf(const char* format, Args... args) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), format, args...);
    return buffer;
}
string slot_description() { return "2/52 gear slots"; }
struct item_def { int link; };
struct SelItem {
    int slot, quantity;
    const item_def* item;
    SelItem(int s, int q, const item_def* it) : slot(s), quantity(q), item(it) {}
};
struct MenuEntry {
    string text;
    int selected_qty=1;
    virtual ~MenuEntry() = default;
    bool selected() { return selected_qty > 0; }
};
struct InvEntry : MenuEntry { const item_def* item=nullptr; };
struct Menu {
    vector<MenuEntry*> sel, items;
    void get_selected(vector<MenuEntry*> *selected) const
''' + get_selected + r'''
    vector<MenuEntry*> selected_entries() const
''' + selected_entries + r'''
    string get_select_count_string(int) const { return "legacy annotation"; }
    string get_keyhelp(bool) const { return "legacy footer"; }
};
struct InvTitle : MenuEntry {
    InvTitle(const Menu*, const string& value, int) { text = value; }
};
struct InvMenu : Menu {
    int flags=MF_PAGED_INVENTORY|MF_MULTISELECT, cur_osel=0, title_annotate=0;
    vector<SelItem> offscreen_sel[4];
    string shown_title;
    void set_title(MenuEntry* title) { shown_title = title->text; delete title; }
    void set_title(const string& s)
''' + title + r'''
    vector<SelItem> get_selitems(bool include_offscreen=false) const
''' + selections + r'''
    string get_select_count_string(int) const
''' + count + r'''
    string get_keyhelp(bool scrollable) const
''' + footer + r'''
};
string _drop_menu_titlefn(const Menu*, const string&)
''' + drop + r'''
int main() {
    InvMenu menu;
    const string expected[] = {"Gear: 2/52 gear slots", "Potions: ", "Scrolls: ", "Evocable Items: "};
    for (int page=0; page<4; ++page) {
        menu.cur_osel = page;
        menu.set_title("");
        assert(menu.shown_title == expected[page]);
    }
    assert(_drop_menu_titlefn(&menu, "") == "Drop what? 2/52 gear slots");
    menu.cur_osel = 0;
    assert(menu.get_keyhelp(true) == "Selected: 0");
    item_def first{1}, second{2}, third{3};
    InvEntry a, b, c;
    a.item=&first; b.item=&second; c.item=&third;
    menu.sel = {&a};
    menu.items = {&a};
    assert(menu.get_keyhelp(true) == "Selected: 1");
    assert(menu.get_select_count_string(1).empty());
    menu.sel = {&a, &b};
    menu.items = {&a, &b};
    menu.offscreen_sel[0] = menu.get_selitems(); // current page snapshot must not double count
    assert(menu.get_keyhelp(true) == "Selected: 2");
    menu.cur_osel = 1;
    menu.sel = {&c};
    menu.items = {&c};
    assert(menu.get_keyhelp(true) == "Selected: 3");
    // Clear-selection changes quantities before the cached selection vector.
    c.selected_qty = 0;
    assert(menu.sel.size() == 1);
    assert(menu.get_keyhelp(true) == "Selected: 2");
    c.selected_qty = 1;
    assert(menu.get_keyhelp(true) == "Selected: 3");
    menu.offscreen_sel[1] = menu.get_selitems();
    menu.cur_osel = 2;
    menu.sel.clear();
    menu.items.clear();
    assert(menu.get_keyhelp(true) == "Selected: 3");
    menu.offscreen_sel[0].clear();
    assert(menu.get_keyhelp(true) == "Selected: 1");
    menu.offscreen_sel[1].clear();
    assert(menu.get_keyhelp(true) == "Selected: 0");
    tiles.small = false;
    menu.set_title("");
    assert(menu.shown_title.find("Left/Right/Tab to switch category") != string::npos);
    assert(_drop_menu_titlefn(&menu, "").find("(_ for help)") != string::npos);
    assert(menu.get_keyhelp(true) == "legacy footer");
    menu.sel = {&a};
    assert(menu.get_select_count_string(1) == " 1 item");
    menu.flags = 0;
    menu.set_title("");
    assert(menu.shown_title == "Inventory: 2/52 gear slots");
    assert(menu.get_select_count_string(1) == "legacy annotation");
    tiles.small = true;
    assert(menu.get_select_count_string(1) == "legacy annotation");
}
''')

    def test_compact_quiver_footer_preserves_focus_state_and_messages(self):
        source = (ROOT / "crawl-ref/source/quiver.cc").read_text()
        action_menu = regression.block_after(source, "class ActionSelectMenu : public Menu")
        footer = regression.block_after(action_menu, "string get_keyhelp(bool) const override")
        regression.TargetingSafetyTests.run_cpp(self, r'''
#define __ANDROID__
#define T_(s) (s)
#include <cassert>
#include <cstdio>
#include <string>
using namespace std;
const char* C_(const char* context, const char* key) {
    assert(string(context) == "quiver focus state");
    return T_(key);
}
struct { bool small=true; bool is_using_small_layout() { return small; } } tiles;
// Desktop formatting is covered with the real TextDB in Catch2. Check
// that leaving the compact layout forwards the current menu state to it.
constexpr int MIN_COLS = 79;
string action_menu_keyhelp(const string &message, bool items, bool spells,
                           bool abilities, bool focused, int width) {
    assert(message == "No actions available.");
    assert(items && spells && abilities && focused && width == MIN_COLS);
    return "desktop footer";
}
struct ActionSelectMenu {
    enum class Focus { NONE, ITEM, SPELL, ABIL };
    Focus focus_mode=Focus::NONE;
    bool any_items=true, any_spells=true, any_abilities=true;
    string more_message;
    string get_keyhelp(bool) const
''' + footer + r'''
};
int main() {
    ActionSelectMenu menu;
    assert(menu.get_keyhelp(true) == "Focus mode: off");
    for (auto mode : {ActionSelectMenu::Focus::ITEM, ActionSelectMenu::Focus::SPELL,
                      ActionSelectMenu::Focus::ABIL}) {
        menu.focus_mode = mode;
        assert(menu.get_keyhelp(false) == "Focus mode: on");
    }
    menu.more_message = "No actions available.";
    assert(menu.get_keyhelp(true) == "No actions available.\nFocus mode: on");
    tiles.small = false;
    assert(menu.get_keyhelp(true) == "desktop footer");
}
''')

    def test_item_quiver_footer_preserves_setting_action_and_overloaded_keys(self):
        source = (ROOT / "crawl-ref/source/describe.cc").read_text()
        footer = regression.block_after(source, "string item_actions_desc")
        # Include the opening brace in the anchor: describe.cc also has a
        # forward declaration, which must not select a later unrelated body.
        dispatch = regression.block_after(
            source,
            "static command_type _get_action(int key, vector<command_type> actions)\n{")
        command_header = (ROOT / "crawl-ref/source/command-type.h").read_text()
        commands = regression.block_after(command_header, "enum command_type")
        # Execute the production footer and key parser. Translation and the
        # generic comma join are doubles; TextDB wording and actual setting of
        # the action remain covered by the game/runtime validation.
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wparentheses"
#include <cassert>
#include <cctype>
#include <map>
#include <string>
#include <vector>
using namespace std;
bool chinese = false;
enum class lang_t { EN, ZH };
struct { lang_t language = lang_t::EN; } Options;
#define T_(s) (s)
const char* C_(const char* context, const char* key) {
    assert(string(context) == "item action");
    assert(string(key) == "(q)uiver" || string(key) == "qui(v)er");
    if (!chinese) return key;
    return string(key) == "(q)uiver" ? "<set:q>" : "<set:v>";
}
int tolower_safe(int key) { return tolower(static_cast<unsigned char>(key)); }
template<class Iterator, class F>
string comma_separated_fn(Iterator first, Iterator last, F fn,
                         const string& final_separator,
                         const string& separator = ", ") {
    string result;
    for (auto it = first; it != last; ++it) {
        if (it != first) result += it + 1 == last ? final_separator : separator;
        result += fn(*it);
    }
    return result;
}
enum command_type ''' + commands + r''';
string item_actions_desc(const vector<command_type>& actions)
''' + footer + r'''
static command_type _get_action(int key, vector<command_type> actions)
''' + dispatch + r'''
int main() {
    for (bool language : {false, true}) {
        chinese = language;
        Options.language = chinese ? lang_t::ZH : lang_t::EN;
        const vector<command_type> potion = {CMD_QUAFF, CMD_QUIVER_ITEM, CMD_DROP};
        const vector<command_type> scroll = {CMD_READ, CMD_QUIVER_ITEM};
        const vector<command_type> wand = {CMD_EVOKE, CMD_QUIVER_ITEM};
        const string q = chinese ? "<set:q>" : "(q)uiver";
        const string v = chinese ? "<set:v>" : "qui(v)er";
        // Chinese joins use the enumeration comma (identity T_ double here).
        const string sep = chinese ? "," : ", ";
        const string last = chinese ? "," : ", or ";
        assert(item_actions_desc(potion) == "(q)uaff" + sep + v + last + "(d)rop.");
        assert(item_actions_desc(scroll) == "(r)ead" + last + q + ".");
        assert(item_actions_desc(wand) == "e(v)oke" + last + q + ".");
        assert(item_actions_desc({CMD_QUIVER_ITEM}) == q + ".");
        assert(_get_action('q', potion) == CMD_QUAFF);
        assert(_get_action('v', potion) == CMD_QUIVER_ITEM);
        assert(_get_action('Q', potion) == CMD_QUAFF);
        assert(_get_action('V', potion) == CMD_QUIVER_ITEM);
        assert(_get_action('r', scroll) == CMD_READ);
        assert(_get_action('q', scroll) == CMD_QUIVER_ITEM);
        assert(_get_action('v', scroll) == CMD_NO_CMD);
        assert(_get_action('v', wand) == CMD_EVOKE);
        assert(_get_action('q', wand) == CMD_QUIVER_ITEM);
        assert(_get_action('x', potion) == CMD_NO_CMD);
    }
}
''')

    def test_skill_categories_partition_refresh_and_reject_hidden_hotkeys(self):
        skills = (ROOT / "crawl-ref/source/skill-menu.cc").read_text()
        page = regression.block_after(skills, "class AndroidSkillMenu : public Menu")
        button = regression.block_after(skills, "class AndroidSkillPageButton : public MenuButton")
        populate = regression.block_after(skills, "void SkillMenu::populate_android_menu")
        magic = regression.block_after((ROOT / "crawl-ref/source/skills.cc").read_text(),
                                       "bool is_magic_skill")
        outer = (ROOT / "crawl-ref/source/outer-menu.cc").read_text()
        button_events = regression.block_after(outer, "bool MenuButton::on_event")
        # Use the real category adapter/population and MenuButton event handler.
        # Skill calculations and the pre-existing filter backend remain doubles.
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wparentheses"
#define USE_TILE_LOCAL
#define __ANDROID__
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
using namespace std;
#define ASSERT assert
#define T_(s) (s)
enum skill_type { SK_FIGHTING, SK_ARMOUR, SK_UNARMED_COMBAT,
    SK_LAST_MUNDANE = SK_UNARMED_COMBAT, SK_SPELLCASTING, SK_CONJURATIONS,
    SK_ALCHEMY, SK_LAST_MAGIC = SK_ALCHEMY, SK_INVOCATIONS, SK_EVOCATIONS,
    SK_SHAPESHIFTING, NUM_SKILLS, SK_TITLE, SK_NONE };
bool is_invalid_skill(skill_type skill) { return skill < 0 || skill >= NUM_SKILLS; }
bool is_magic_skill(skill_type sk)
''' + magic + r'''
enum { CK_UP=1001, CK_DOWN, CK_LEFT, CK_RIGHT, CK_PGUP, CK_PGDN, CK_HOME,
       CK_END, CK_ENTER, CK_MOUSE_B1, CK_MOUSE_B2, CK_ESCAPE,
       MF_SINGLESELECT=1, MF_ARROWS_SELECT=2, MF_ALLOW_FORMATTING=4,
       SKMF_EXPERIENCE=1, SKMF_SPECIAL=SKMF_EXPERIENCE, MEL_ITEM=1,
       LIGHTCYAN=11, MOUSE_CURSOR_POINTER=1, MOUSE_CURSOR_ARROW=2 };
int numpad_to_regular(int key, bool) { return key; }
int described = -1;
void describe_skill(skill_type skill) { described = skill; }
int term_colours[16] = {};
struct { void set_mouse_cursor(int) {} } manager;
auto* wm = &manager;
struct { int game_scale = 1; } Options;
struct { int apply_game_scale(int value) { return value / Options.game_scale; } } display_density;
float density = 1;
float jni_get_display_density() { return density; }
struct Font {} font;
struct {
    bool small = true;
    bool is_using_small_layout() { return small; }
    Font* get_msg_font() { return &font; }
} tiles;
struct formatted_string {
    string text;
    formatted_string(string value, int) : text(value) {}
};
namespace ui {
enum class InputScreen { SKILLS };
struct InputAction {};
struct Event {
    enum class Type { MouseEnter, MouseLeave, FocusIn, FocusOut, MouseDown,
                      MouseUp, KeyDown };
    Type kind;
    explicit Event(Type type) : kind(type) {}
    Type type() const { return kind; }
};
struct MouseEvent : Event {
    enum class Button { Left, Right };
    Button value;
    MouseEvent(Type type, Button button) : Event(type), value(button) {}
    Button button() const { return value; }
};
struct KeyEvent : Event {
    int value;
    explicit KeyEvent(int key) : Event(Type::KeyDown), value(key) {}
    int key() const { return value; }
};
struct ActivateEvent {};
struct Widget {
    struct Region { int x=0, y=0; int ex() { return 100; } int ey() { return 48; } } m_region;
    struct Size { int height=0; } minimum;
    virtual ~Widget() = default;
    virtual void _allocate_region() {}
    virtual bool on_event(const Event&) { return false; }
    virtual bool can_take_focus() { return false; }
    void _queue_allocation() {}
    Size& min_size() { return minimum; }
};
struct Text : Widget {
    string text;
    bool wrap = false;
    void set_font(Font*) {}
    void set_wrap_text(bool value) { wrap = value; }
    void set_margin_for_sdl(int, int, int, int) {}
    void set_text(formatted_string value) { text = value.text; }
};
struct Box : Widget {
    vector<shared_ptr<Widget>> children;
    void add_child(shared_ptr<Widget> child) { children.push_back(child); }
};
struct Bin : Widget {};
}
using namespace ui;
struct MenuButton : Bin {
    bool focused=false, active=false, hovered=false;
    struct Buffer { template<typename... T> void add_square(T...) {} } m_line_buf;
    shared_ptr<Text> label;
    function<bool(const ActivateEvent&)> activated;
    void set_child(shared_ptr<Text> value) { label = value; }
    void on_activate_event(function<bool(const ActivateEvent&)> value) { activated = value; }
    bool activate() { return activated(ActivateEvent()); }
    bool on_event(const Event& event) override
''' + button_events + r'''
};
struct MenuEntry {
    string text;
    vector<int> hotkeys;
    MenuEntry(string value, int, int=0) : text(value) {}
    virtual ~MenuEntry() = default;
};
struct AndroidSkillEntry : MenuEntry {
    using MenuEntry::MenuEntry;
    skill_type skill = SK_NONE;
};
struct Menu {
    vector<MenuEntry*> items;
    int last_hovered=-1, resets=0;
    string title;
    struct { shared_ptr<Box> header = make_shared<Box>(); } m_ui;
    Menu(int, const string&) {}
    virtual ~Menu() { clear(); }
    void clear() { for (auto* item : items) delete item; items.clear(); }
    void set_title(string value) { title = value; }
    void add_entry(MenuEntry* entry) { items.push_back(entry); }
    void update_menu() {}
    void set_hovered(int value) { last_hovered = value; }
    void reset() { ++resets; }
    virtual bool process_key(int key) {
        if (key == CK_DOWN) last_hovered = min(last_hovered + 1, (int)items.size() - 1);
        if (key == CK_UP) last_hovered = max(0, last_hovered - 1);
        return true;
    }
    virtual void keyboard_descriptor(InputScreen&, array<InputAction, 6>&, vector<InputAction>&) {}
};
struct TextItem {
    string text;
    int key=0;
    TextItem(string value, int hotkey) : text(value), key(hotkey) {}
    string get_text() { return text; }
    bool can_be_highlighted() { return key != 0; }
    vector<int> get_hotkeys() { return key ? vector<int>{key} : vector<int>{}; }
};
string trimmed_string(string value) { return value; }
struct SkillMenuEntry {
    skill_type skill = SK_NONE;
    int key=0;
    bool visible=true, selectable=true;
    skill_type get_skill() { return skill; }
    void add_android_entry(Menu& menu, const SkillMenuEntry&) {
        if (!visible || is_invalid_skill(skill)) return;
        auto* item = new AndroidSkillEntry(to_string(skill), MEL_ITEM, 1);
        item->skill = skill;
        if (selectable) item->hotkeys = {key, key - 'a' + 'A'};
        menu.add_entry(item);
    }
};
const int SK_ARR_LN=NUM_SKILLS+1, SK_ARR_COL=1;
struct SkillMenu {
    bool experience=false;
    SkillMenuEntry m_skills[SK_ARR_LN][SK_ARR_COL];
    TextItem title{"XP allocation", 0}, control{"filter", '*'}, help{"help", 0};
    TextItem *m_title=&title, *m_help=&help, *m_help_button=nullptr,
             *m_middle_button=nullptr, *m_clear_targets_button=nullptr;
    map<int, TextItem*> m_switches{{0, &control}};
    bool is_set(int flag) { return experience && flag == SKMF_EXPERIENCE; }
    array<InputAction, 6> keyboard_actions() { return {}; }
    vector<InputAction> keyboard_more() { return {}; }
    void populate_android_menu(Menu& menu, bool split_pages, bool magic_page)
''' + populate + r'''
    SkillMenu() {
        for (int i=0; i<NUM_SKILLS; ++i) {
            m_skills[i][0].skill = skill_type(i);
            m_skills[i][0].key = 'a' + i;
        }
        m_skills[NUM_SKILLS][0].skill = SK_TITLE;
    }
} skm;
vector<int> dispatched;
bool _process_skill_menu_key(int key) {
    dispatched.push_back(key);
    return key == CK_ESCAPE || (key == CK_ENTER && skm.experience);
}
class AndroidSkillPageButton : public MenuButton
''' + button + r''';
class AndroidSkillMenu : public Menu
''' + page + r''';
set<skill_type> visible_skills(const Menu& menu) {
    set<skill_type> result;
    for (auto* item : menu.items) {
        auto skill = static_cast<AndroidSkillEntry*>(item)->skill;
        if (!is_invalid_skill(skill)) assert(result.insert(skill).second);
    }
    return result;
}
int main() {
    AndroidSkillMenu menu;
    const set<skill_type> general{SK_FIGHTING, SK_ARMOUR, SK_UNARMED_COMBAT,
                                 SK_INVOCATIONS, SK_EVOCATIONS, SK_SHAPESHIFTING};
    const set<skill_type> spells{SK_SPELLCASTING, SK_CONJURATIONS, SK_ALCHEMY};
    assert(visible_skills(menu) == general);
    assert(menu.title == "General skills");
    auto button = dynamic_pointer_cast<MenuButton>(menu.m_ui.header->children.at(0));
    assert(button && button->label->wrap && !button->can_take_focus());
    assert(button->label->text == "Show spell skills");
    const MouseEvent press(Event::Type::MouseDown, MouseEvent::Button::Left);
    const MouseEvent release(Event::Type::MouseUp, MouseEvent::Button::Left);
    assert(button->on_event(press));
    assert(visible_skills(menu) == general && dispatched.empty());
    assert(button->on_event(release));
    assert(visible_skills(menu) == spells && dispatched.empty());
    assert(menu.title == "Spell skills" && menu.resets == 1);
    assert(!button->on_event(release)); // no second activation on stray release
    assert(visible_skills(menu) == spells);
    assert(menu.process_key('a') && menu.process_key('A'));
    assert(dispatched.empty()); // hidden general skills cannot train
    skm.m_skills[SK_FIGHTING][0].key = '1';
    assert(menu.process_key('1') && dispatched.empty());
    skm.m_skills[SK_FIGHTING][0].key = 'a';
    assert(menu.process_key(CK_DOWN));
    assert(static_cast<AndroidSkillEntry*>(menu.items[menu.last_hovered])->skill == SK_CONJURATIONS);
    assert(menu.process_key(CK_ENTER));
    assert(dispatched.back() == 'a' + SK_CONJURATIONS);
    // Internal backend refresh can change shortcuts; restore cursor by identity.
    skm.m_skills[SK_CONJURATIONS][0].key = 'q';
    assert(menu.process_key('!'));
    assert(visible_skills(menu) == spells);
    assert(static_cast<AndroidSkillEntry*>(menu.items[menu.last_hovered])->skill == SK_CONJURATIONS);
    assert(menu.process_key(CK_ENTER) && dispatched.back() == 'q');
    assert(menu.process_key('Q') && dispatched.back() == 'Q');
    assert(menu.process_key(CK_MOUSE_B2) && described == SK_CONJURATIONS);
    // Existing useful/all and nonselectable-row state is respected on either page.
    skm.m_skills[SK_CONJURATIONS][0].visible = false;
    assert(menu.process_key('*'));
    assert(visible_skills(menu) == (set<skill_type>{SK_SPELLCASTING, SK_ALCHEMY}));
    const auto calls = dispatched.size();
    assert(menu.process_key('q') && dispatched.size() == calls);
    assert(menu.process_key('\t') && visible_skills(menu) == general);
    assert(dispatched.size() == calls); // switching is entirely presentation
    skm.m_skills[SK_FIGHTING][0].selectable = false;
    assert(menu.process_key('?'));
    const auto before_disabled = dispatched.size();
    assert(menu.process_key('a') && dispatched.size() == before_disabled);
    skm.experience = true;
    assert(menu.process_key('\t'));
    assert(menu.title == "XP allocation\nSpell skills");
    assert(!menu.process_key(CK_ENTER) && dispatched.back() == CK_ENTER);
    assert(!menu.process_key(CK_ESCAPE) && dispatched.back() == CK_ESCAPE);
    // Large-layout Android preserves the original unpartitioned adapter.
    tiles.small = false;
    AndroidSkillMenu legacy;
    assert(legacy.m_ui.header->children.empty());
    assert(visible_skills(legacy).count(SK_FIGHTING));
    assert(visible_skills(legacy).count(SK_SPELLCASTING));
    assert(legacy.title == "XP allocation");
    assert(legacy.process_key('q') && dispatched.back() == 'q');
    tiles.small = true;
    for (float d : {1.f, 1.5f, 2.625f, 3.f})
        for (int scale : {1, 2, 3}) {
            density = d;
            Options.game_scale = scale;
            AndroidSkillMenu scaled;
            auto header = scaled.m_ui.header->children.at(0);
            assert(header->minimum.height * scale >= ceil(48 * d));
        }
}
''')

    def test_touch_menu_chrome_does_not_force_popup_beyond_viewport(self):
        menu = (ROOT / "crawl-ref/source/menu.cc").read_text()
        ui = (ROOT / "crawl-ref/source/ui.cc").read_text()
        constructor = regression.block_after(menu, "Menu::Menu(int _flags")
        text_size = regression.block_after(ui, "SizeReq Text::_get_preferred_size")
        text_wrap = regression.block_after(ui, "void Text::wrap_text_to_size")
        immediate = regression.block_after(menu, "void set_text_immediately")
        keyhelp = regression.block_after(menu, "string Menu::get_keyhelp(bool scrollable) const")
        inventory = (ROOT / "crawl-ref/source/invent.cc").read_text()
        drop_title = regression.block_after(inventory, "static string _drop_menu_titlefn")
        row_layout = regression.block_after(menu, "void UIMenu::do_layout")
        touch_rows = regression.block_after(menu, "bool uses_touch_rows() const")
        hotkey_prefix = regression.block_after(menu, "static bool _has_hotkey_prefix")
        text_prefix = regression.block_after(menu, "static bool _has_text_prefix")
        scroller_size = regression.block_after(ui, "SizeReq Scroller::_get_preferred_size")
        scroller_allocation = regression.block_after(ui, "void Scroller::_allocate_region")
        scroller_allocation = scroller_allocation[:scroller_allocation.index("#ifdef USE_TILE_LOCAL")] + "}"
        box_size = regression.block_after(ui, "SizeReq Box::_get_preferred_size")
        main_axis = regression.block_after(ui, "vector<int> Box::layout_main_axis")
        cross_axis = regression.block_after(ui, "vector<int> Box::layout_cross_axis")
        box_allocation = regression.block_after(ui, "void Box::_allocate_region")
        popup_allocation = regression.block_after(ui, "void Popup::_allocate_region")
        # Execute real menu setup and Text/Box/Popup size negotiation. Font
        # shaping, widget caching and GL are doubles; actual row wrapping is
        # exercised separately below, and final rendering requires a device.
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wparentheses"
#define USE_TILE_LOCAL
#define __ANDROID__
#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdio>
#include <memory>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
#define ASSERT assert
#define T_(s) (s)
struct SizeReq { int min, nat; };
struct Region { int x, y, width, height; };
struct Size {
    int width, height;
    explicit Size(int n) : width(n), height(n) {}
    Size(int w, int h) : width(w), height(h) {}
    bool is_valid() { return width >= 0 && height >= 0; }
};
enum { FSOP_TEXT };
struct formatted_string {
    struct fs_op { int type; string text; };
    vector<fs_op> ops;
    formatted_string(string text = "") { ops.push_back({FSOP_TEXT, text}); }
    void clear() { ops.clear(); }
    void operator+=(const formatted_string& text) {
        ops.insert(ops.end(), text.ops.begin(), text.ops.end());
    }
    string tostring() const {
        string result;
        for (const auto& op : ops) result += op.text;
        return result;
    }
    formatted_string chop(int n) const { return tostring().substr(0, n); }
    void del_char() { ops.front().text.erase(0, 1); }
};
struct Font {
    int pixels = 28;
    int advance = 0;
    int char_height() { return pixels; }
    int string_width(const formatted_string& text) {
        int width = 0, longest = 0;
        for (char ch : text.tostring()) {
            width = ch == '\n' ? 0 : width + (advance ? advance : pixels);
            longest = max(longest, width);
        }
        return longest;
    }
    int string_height(const formatted_string& text) {
        const string plain = text.tostring();
        return (1 + count(plain.begin(), plain.end(), '\n')) * pixels;
    }
    formatted_string split(const formatted_string& text, int width, int) {
        string wrapped = text.tostring();
        // Production splitting at width zero advances one glyph per line.
        const int chars = max(1, width / (advance ? advance : pixels));
        string output;
        int columns = 0;
        for (char ch : wrapped) {
            if (ch == '\n') columns = 0;
            else {
                if (columns == chars) { output += '\n'; columns = 0; }
                ++columns;
            }
            output += ch;
        }
        return output;
    }
} font;
struct {
    bool small = true;
    Font* get_msg_font() { return &font; }
    bool popups_anchor_bottom() { return true; }
    int width_limit = INT_MAX;
    int android_popup_width(int width) { return min(width, width_limit); }
    bool is_using_small_layout() { return small; }
} tiles;
struct { int game_scale=1; } Options;
struct { int apply_game_scale(int value) { return value / Options.game_scale; } } display_density;
float jni_get_display_density() { return 1; }
bool _has_hotkey_prefix(const string& s)
''' + hotkey_prefix + r'''
bool _has_text_prefix(const string& s, bool touch_rows)
''' + text_prefix + r'''
template<typename... Args> string make_stringf(const char* format, Args... args) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), format, args...);
    return buffer;
}
enum { CMD_MENU_TOGGLE_SELECTED, CMD_MENU_ACCEPT_SELECTION, CMD_MENU_EXIT,
       CMD_MENU_PAGE_DOWN, CMD_MENU_PAGE_UP };
string menu_keyhelp_cmd(int) { return "[keyboard binding]"; }
string menu_keyhelp_select_keys() { return "[Up|Down]"; }
string pad_more_with_esc(const string& value) { return value + "[Esc] Exit"; }
string pad_more_with(const string& value, const string& suffix) { return value + suffix; }
struct Widget {
    enum Direction { HORZ, VERT };
    enum Align { START, CENTER, END, STRETCH };
    bool visible = true;
    int flex_grow = 1;
    Region m_region{0, 0, 0, 0};
    virtual ~Widget() = default;
    virtual SizeReq _get_preferred_size(Direction dim, int) {
        return {0, dim == HORZ ? 800 : 1200};
    }
    SizeReq get_preferred_size(Direction dim, int width) {
        return visible ? _get_preferred_size(dim, width) : SizeReq{0, 0};
    }
    virtual void _allocate_region() {}
    void allocate_region(Region value) {
        if (!visible) return;
        m_region = value;
        _allocate_region();
    }
    void _expose() {}
    void set_visible(bool value) { visible = value; }
};
struct Text : Widget {
    Font* m_font = &font;
    bool wrap_text = false, ellipsize = false;
    formatted_string m_text, m_text_wrapped;
    Size m_wrapped_size{-1}, m_wrapped_sizereq{-1};
    struct brkpt { unsigned op, line; };
    vector<brkpt> m_brkpts;
    void set_font(Font* value) { m_font = value; }
    void set_wrap_text(bool value) { wrap_text = value; }
    void wrap_text_to_size(int width, int height)
''' + text_wrap + r'''
    void _allocate_region() override {
        wrap_text_to_size(m_region.width, m_region.height);
    }
    SizeReq _get_preferred_size(Direction dim, int prosp_width) override
''' + text_size + r'''
};
struct Menu;
struct UIMenu : Widget {
    struct Item { int x=0, y=0, row=0, column=0; formatted_string text;
                  vector<int> tiles; bool heading=false; };
    Menu* m_menu;
    Font* m_font_entry = &font;
    int m_min_col_width=-1, m_scroll_context=0, m_height=0, m_nat_column_width=0;
    bool m_draw_tiles=false;
    static constexpr int item_pad=2, pad_right=10;
    vector<Item> item_info;
    vector<int> row_heights;
    explicit UIMenu(Menu* menu) : m_menu(menu), item_info(20) {
        for (auto& item : item_info)
            item.text = formatted_string(" a - A very long skill\nLevel 5  Training 50% Aptitude +1");
    }
    bool uses_touch_rows() const;
    void do_layout(int mw, int num_columns, bool just_checking=false);
    SizeReq _get_preferred_size(Direction dim, int width) override {
        if (dim == HORZ) return {0, 1080};
        do_layout(width, 1);
        return {0, m_height};
    }
};
struct UIMenuMore : Text {
    explicit UIMenuMore(Menu*) {}
    void set_text_immediately(const formatted_string& fs)
''' + immediate + r'''
};
struct UIMenuScroller : Widget {
    shared_ptr<Widget> m_child;
    int m_scroll=0;
    void set_child(shared_ptr<Widget> child) { m_child = child; }
    SizeReq _get_preferred_size(Direction dim, int prosp_width) override
''' + scroller_size + r'''
    void _allocate_region() override
''' + scroller_allocation + r'''
};
struct Box : Widget {
    bool horz;
    Align align_cross = STRETCH;
    Align align_main = START;
    vector<shared_ptr<Widget>> m_children;
    explicit Box(Direction dim) : horz(dim == HORZ) {}
    void set_cross_alignment(Align value) { align_cross = value; }
    void add_child(shared_ptr<Widget> child) { m_children.push_back(child); }
    vector<int> layout_main_axis(vector<SizeReq>& ch_psz, int main_sz)
''' + main_axis + r'''
    vector<int> layout_cross_axis(vector<SizeReq>& ch_psz, int cross_sz)
''' + cross_axis + r'''
    SizeReq _get_preferred_size(Direction dim, int prosp_width) override
''' + box_size + r'''
    void _allocate_region() override
''' + box_allocation + r'''
};
enum { MF_NOSELECT = 1, MF_NO_WRAP_ROWS = 2, MF_MULTISELECT = 4, MF_ARROWS_SELECT = 8 };
struct Menu {
    int flags;
    int chosen=0;
    vector<int> items = vector<int>(20);
    bool more_needs_init = false;
    struct {
        shared_ptr<UIMenu> menu;
        shared_ptr<UIMenuScroller> scroller;
        shared_ptr<Text> title;
        shared_ptr<Box> header;
        shared_ptr<UIMenuMore> more;
        shared_ptr<Box> vbox;
    } m_ui;
    bool is_set(int value) const { return flags & value; }
    vector<int> selected_entries() const { return vector<int>(chosen); }
    string get_keyhelp(bool scrollable) const
''' + keyhelp + r'''
    void set_flags(int value) { flags = value; }
    void set_more(const string&) {}
    explicit Menu(int value) : flags(value)
''' + constructor + r'''
};
bool UIMenu::uses_touch_rows() const
''' + touch_rows + r'''
void UIMenu::do_layout(int mw, int num_columns, bool just_checking)
''' + row_layout + r'''
string slot_description() { return "2/52 gear slots"; }
string _drop_menu_titlefn(const Menu*, const string&)
''' + drop_title + r'''
struct VColour { template<typename... T> VColour(T...) {} };
struct Buffer {
    void clear() {}
    template<typename... T> void add(T...) {}
};
struct Popup : Widget {
    Buffer m_buf;
    shared_ptr<Widget> m_child;
    int m_padding = 8, m_depth = 0, m_depth_indent = 0;
    bool m_centred = false;
    int base_margin() { return 0; }
    void _allocate_region()
''' + popup_allocation + r'''
};
int main() {
    for (int pixels : {21, 28, 42})
        for (int width : {320, 360, 540, 1080})
            for (bool fixed_header : {false, true})
            for (bool long_title : {false, true}) {
                font.pixels = pixels;
                Menu menu(0);
                menu.m_ui.title->m_text = string(long_title ? 90 : 5, 'T');
                // Menu templates are initialized before their first allocation.
                menu.m_ui.more->set_text_immediately(
                    formatted_string(string(long_title ? 5 : 90, 'F')));
                menu.m_ui.more->set_visible(true);
                if (fixed_header) {
                    auto label = make_shared<Text>();
                    label->m_text = formatted_string(string(26, 'H'));
                    label->set_wrap_text(true);
                    menu.m_ui.header->add_child(label);
                }
                Popup popup;
                popup.m_region = {0, 0, width, 1000};
                popup.m_child = menu.m_ui.vbox;
                popup._allocate_region();
                const Region region = menu.m_ui.vbox->m_region;
                assert(region.x >= popup.m_padding);
                assert(region.x + region.width <= width - popup.m_padding);
                assert(region.y >= popup.m_padding);
                assert(region.y + region.height <= 1000 - popup.m_padding);
                for (const auto& child : menu.m_ui.vbox->m_children) {
                    assert(child->m_region.y >= region.y);
                    if (child == menu.m_ui.header && !fixed_header)
                        assert(child->m_region.height == 0);
                    else
                        assert(child->m_region.height > 0);
                    assert(child->m_region.y + child->m_region.height
                           <= region.y + region.height);
                }
                assert(menu.m_ui.header->m_region.y + menu.m_ui.header->m_region.height
                       <= menu.m_ui.scroller->m_region.y);
                auto chrome = long_title ? menu.m_ui.title : menu.m_ui.more;
                assert(chrome->get_preferred_size(Widget::VERT, region.width).nat
                       > font.char_height());
            }
    // On tablets the card is centred inside the content region, not the SDL window.
    tiles.width_limit = 640;
    Popup wide;
    wide.m_region = {175, 0, 1100, 800};
    wide.m_child = make_shared<Widget>();
    wide._allocate_region();
    assert(wide.m_child->m_region.width == 640 - 2 * wide.m_padding);
    assert(wide.m_child->m_region.x == 175 + (1100 - 640) / 2 + wide.m_padding);
    tiles.width_limit = INT_MAX;
    for (int flags : {MF_NOSELECT, MF_NO_WRAP_ROWS}) {
        Menu menu(flags);
        assert(!menu.m_ui.title->wrap_text && !menu.m_ui.more->wrap_text);
    }
    // Device-equivalent 320dp/200%: 1080px wide, 890px remain above the native
    // keyboard, and MSG_FONT has a 95px line height. Run actual row wrapping,
    // title/header/footer size negotiation, scroller and popup allocation.
    font.pixels = 95;
    font.advance = 47;
    for (int flags : {MF_ARROWS_SELECT, MF_MULTISELECT})
        for (int chosen : {0, 4}) {
            Menu menu(flags);
            menu.chosen = chosen;
            menu.m_ui.title->m_text = formatted_string("General skills");
            auto label = make_shared<Text>();
            label->m_text = formatted_string("Show spell skills");
            label->set_wrap_text(true);
            menu.m_ui.header->add_child(label);
            const string footer = menu.get_keyhelp(true);
            menu.m_ui.more->set_text_immediately(formatted_string(footer));
            menu.m_ui.more->set_visible(!footer.empty());
            Popup popup;
            popup.m_region = {0, 0, 1080, 890};
            popup.m_child = menu.m_ui.vbox;
            popup._allocate_region();
            const auto& region = menu.m_ui.vbox->m_region;
            assert(region.x >= 0 && region.x + region.width <= 1080);
            assert(region.y >= 0 && region.y + region.height <= 890);
            const int first_row = menu.m_ui.menu->row_heights.at(1);
            assert(first_row >= 2 * font.char_height());
            assert(menu.m_ui.scroller->m_region.height >= first_row);
            if (flags == MF_MULTISELECT)
                assert(footer == make_stringf("Selected: %zu", size_t(chosen)));
            else
                assert(footer.empty());
            const auto header_y = menu.m_ui.header->m_region.y;
            menu.m_ui.scroller->m_scroll = first_row;
            menu.m_ui.scroller->_allocate_region();
            assert(menu.m_ui.header->m_region.y == header_y);
        }
    // The drop title, compact selected count, category heading and first item
    // must also fit together at the same large-text device dimensions.
    Menu drop(MF_MULTISELECT);
    drop.chosen = 1;
    drop.m_ui.title->m_text = formatted_string(_drop_menu_titlefn(&drop, ""));
    drop.m_ui.more->set_text_immediately(formatted_string(drop.get_keyhelp(true)));
    drop.m_ui.more->set_visible(true);
    drop.m_ui.menu->item_info[0].heading = true;
    drop.m_ui.menu->item_info[0].text = formatted_string("Weapons (select all of this category)");
    Popup drop_popup;
    drop_popup.m_region = {0, 0, 1080, 890};
    drop_popup.m_child = drop.m_ui.vbox;
    drop_popup._allocate_region();
    assert(drop.m_ui.vbox->m_region.y >= 0);
    assert(drop.m_ui.scroller->m_region.height >= drop.m_ui.menu->row_heights.at(2));
    // Desktop and fixed-column/read-only help retains the original keyhelp.
    tiles.small = false;
    Menu desktop(MF_ARROWS_SELECT);
    assert(!desktop.get_keyhelp(true).empty());
    tiles.small = true;
    for (int flags : {MF_NOSELECT, MF_NO_WRAP_ROWS}) {
        Menu fixed(flags);
        assert(!fixed.get_keyhelp(true).empty());
    }
}
''')

    def test_production_layout_wraps_all_lines_and_preserves_fixed_menus(self):
        source = (ROOT / "crawl-ref/source/menu.cc").read_text()
        layout = regression.block_after(source, "void UIMenu::do_layout")
        touch = regression.block_after(source, "bool uses_touch_rows() const")
        prefix = regression.block_after(source, "static bool _has_hotkey_prefix")
        text_prefix = regression.block_after(source, "static bool _has_text_prefix")
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wparentheses"
#define USE_TILE_LOCAL
#define __ANDROID__
#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <string>
#include <vector>
using namespace std;
struct formatted_string {
    string s;
    formatted_string() = default;
    formatted_string(string value) : s(value) {}
    string tostring() const { return s; }
    formatted_string chop(int n) const { return s.substr(0, n); }
    void del_char() { s.erase(0, 1); }
    void operator+=(const formatted_string& value) { s += value.s; }
};
// Deterministic font widths let us assert row geometry without needing GL.
struct Font {
    int char_height() const { return 21; }
    int string_width(const formatted_string& text) const {
        int longest = 0, current = 0;
        for (char ch : text.s) {
            if (ch == '\n') current = 0;
            else current += 10;
            longest = max(longest, current);
        }
        return longest;
    }
    int string_height(const formatted_string& text) const {
        return (1 + count(text.s.begin(), text.s.end(), '\n')) * char_height();
    }
    formatted_string split(const formatted_string& text, int width, unsigned) {
        assert(width > 0);
        string output;
        int columns = max(1, width / 10), current = 0;
        for (char ch : text.s) {
            if (ch == '\n') current = 0;
            else {
                if (current == columns) { output += '\n'; current = 0; }
                ++current;
            }
            output += ch;
        }
        return output;
    }
};
enum { MF_NOSELECT = 1, MF_NO_WRAP_ROWS = 2 };
struct Menu {
    vector<int> items;
    int flags = 0;
    bool is_set(int value) { return flags & value; }
};
struct { int game_scale = 1; } Options;
struct { int apply_game_scale(int value) { return value / Options.game_scale; } }
    display_density;
float density = 1;
float jni_get_display_density() { return density; }
bool _has_hotkey_prefix(const string& s)
''' + prefix + r'''
bool _has_text_prefix(const string& s, bool touch_rows)
''' + text_prefix + r'''
struct UIMenu {
    struct Item { int x=0, y=0, row=0, column=0; formatted_string text;
                  vector<int> tiles; bool heading=false; };
    Menu* m_menu;
    Font* m_font_entry;
    int m_min_col_width = -1, m_scroll_context = 0, m_height = 0;
    int m_nat_column_width = 0;
    bool m_draw_tiles = false;
    static constexpr int item_pad = 2, pad_right = 10;
    vector<Item> item_info;
    vector<int> row_heights;
    bool uses_touch_rows() const
''' + touch + r'''
    void do_layout(int mw, int num_columns, bool just_checking=false)
''' + layout + r'''
};
int main() {
    Font font;
    Menu menu;
    menu.items.resize(2);
    UIMenu ui;
    ui.m_menu = &menu;
    ui.m_font_entry = &font;
    ui.item_info.resize(2);
    ui.item_info[0].text = formatted_string(" a - short");
    ui.item_info[1].text = formatted_string(" b - " + string(100, 'L'));
    for (float d : {1.f, 1.5f, 2.f, 3.f})
        for (int scale : {1, 2, 3}) {
            density = d;
            Options.game_scale = scale;
            ui.do_layout(200, 1);
            assert(ui.row_heights.size() == 3);
            assert(ui.row_heights[1] * scale >= ceil(48 * d));
            // Full text occupies >2 lines, and the second row must fit all.
            int width = 200 - 50 - UIMenu::item_pad - UIMenu::pad_right;
            auto wrapped = font.split(formatted_string(string(100, 'L')), width, UINT_MAX);
            assert(font.string_height(wrapped) > 2 * font.char_height());
            assert(ui.row_heights[2] - ui.row_heights[1]
                   >= font.string_height(wrapped) + 2 * UIMenu::item_pad);
            assert(ui.item_info[1].y == ui.row_heights[1]);
        }
    // Skill rows contain explicit detail lines, even when the first line fits.
    ui.item_info[1].text = formatted_string(" c - A\nLevel 5\nTarget 10\nApt 1");
    ui.do_layout(1000, 1);
    assert(ui.row_heights[2] - ui.row_heights[1] >= 4 * font.char_height());
    // Table rows (touch_table_row) are exactly a name and a detail line when
    // both fit, not one line per padded column.
    density = 1; Options.game_scale = 1;
    ui.item_info[1].text = formatted_string(" d - Spark\nType Fire  Failure 9%  Level 1");
    ui.do_layout(1000, 1);
    assert(ui.row_heights[2] - ui.row_heights[1]
           == max(48, 2 * font.char_height()) + 2 * UIMenu::item_pad);
    // An entry without a hotkey but with the blank preface wraps beside the
    // hotkey column exactly like a lettered row.
    ui.item_info[1].text = formatted_string(" e - " + string(100, 'L'));
    ui.do_layout(200, 1);
    const int lettered = ui.row_heights[2] - ui.row_heights[1];
    ui.item_info[1].text = formatted_string("     " + string(100, 'L'));
    ui.do_layout(200, 1);
    assert(ui.row_heights[2] - ui.row_heights[1] == lettered);
    // Fixed-column screens retain their one-line height instead of growing.
    menu.flags = MF_NO_WRAP_ROWS;
    ui.do_layout(200, 1);
    assert(ui.row_heights[1] == font.char_height() + 2 * UIMenu::item_pad);
    assert(ui.row_heights[2] == 2 * ui.row_heights[1]);
}
''')

    def test_skill_state_dispatch_preserves_help_targets_training_and_exit(self):
        source = (ROOT / "crawl-ref/source/skill-menu.cc").read_text()
        dispatch = regression.block_after(source, "static bool _process_skill_menu_key")
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#include <cassert>
#include <vector>
using std::vector;
#define ASSERT assert
void dprf(const char*, int) {}
enum { CK_UP=1001, CK_DOWN, CK_LEFT, CK_RIGHT, CK_ENTER, CK_ESCAPE };
enum { SKMF_EXPERIENCE=1, SKMF_HELP=2, SKMF_SET_TARGET=4 };
enum { SKM_HELP=-2, SKM_CLEAR_TARGETS=-3, SKM_SET_TARGET=-4, SKM_SWITCH_FIRST=-5 };
enum skill_menu_switch { MODE=-5 };
enum skill_type { FIGHTING, SPELLCASTING };
bool is_invalid_skill(skill_type sk) { return sk < FIGHTING || sk > SPELLCASTING; }
namespace ui { bool key_exits_popup(int key, bool) { return key == CK_ESCAPE || key == CK_ENTER; } }
struct MenuItem { int id=0; int get_id() { return id; } };
struct Skills {
    bool handled=false, can_exit=true;
    int flags=0, exits=0, helps=0, clears=0, targets=0, toggles=0, selections=0;
    int selected_key=0, selected_skill=-1;
    vector<MenuItem*> selection;
    bool process_key(int) { return handled; }
    bool is_set(int value) { return flags & value; }
    bool exit() { ++exits; return can_exit; }
    void cancel_help() { flags &= ~SKMF_HELP; }
    void cancel_set_target() { flags &= ~SKMF_SET_TARGET; }
    vector<MenuItem*> get_selected_items() { return selection; }
    void clear_selections() { selection.clear(); }
    void help() { ++helps; }
    void clear_targets() { ++clears; }
    void set_target_mode() { ++targets; }
    void toggle(skill_menu_switch) { ++toggles; }
    void select(skill_type sk, int key) { ++selections; selected_skill=sk; selected_key=key; }
} skm;
bool dispatch(int keyn)
''' + dispatch + r'''
int main() {
    assert(!dispatch(CK_ENTER) && !skm.exits);
    skm.flags = SKMF_HELP;
    assert(!dispatch(CK_ESCAPE) && !skm.flags && !skm.exits);
    skm.flags = SKMF_SET_TARGET;
    assert(!dispatch(CK_ESCAPE) && !skm.flags && !skm.exits);
    skm.can_exit = false;
    assert(!dispatch(CK_ESCAPE)); // no-training gate can refuse exit
    skm.can_exit = true;
    assert(dispatch(CK_ESCAPE));
    skm.flags = SKMF_EXPERIENCE;
    assert(dispatch(CK_ENTER));
    skm.handled = true;
    MenuItem item;
    const int ids[] = {SKM_HELP, SKM_CLEAR_TARGETS, SKM_SET_TARGET, SKM_SWITCH_FIRST, 1};
    for (int id : ids) {
        item.id = id;
        skm.selection = {&item};
        assert(!dispatch('B'));
        assert(skm.selection.empty());
    }
    assert(skm.helps == 1 && skm.clears == 1 && skm.targets == 1 && skm.toggles == 1);
    assert(skm.selections == 1 && skm.selected_skill == SPELLCASTING && skm.selected_key == 'B');
    assert(!dispatch('B') && skm.selections == 1); // no selection: no action
}
''')


    def test_skill_enter_uses_visible_selection_and_preserves_experience_confirm(self):
        source = (ROOT / "crawl-ref/source/skill-menu.cc").read_text()
        adapter = regression.block_after(source, "class AndroidSkillMenu : public Menu")
        process = regression.block_after(adapter, "bool process_key(int key)")
        regression.TargetingSafetyTests.run_cpp(self, r'''
#pragma GCC diagnostic ignored "-Wparentheses"
#include <algorithm>
#include <cassert>
#include <vector>
using std::vector;
using std::any_of;
using std::find;
enum { CK_UP=1001, CK_DOWN, CK_LEFT, CK_RIGHT, CK_PGUP, CK_PGDN, CK_HOME,
       CK_END, CK_ENTER, CK_MOUSE_B1, CK_MOUSE_B2, CK_ESCAPE, SKMF_EXPERIENCE };
enum skill_type { SK_NONE=-1, FIGHTING, SPELLCASTING };
bool is_invalid_skill(skill_type skill) { return skill == SK_NONE; }
int described = -1;
void describe_skill(skill_type skill) { described = skill; }
struct Entry { vector<int> hotkeys; };
using MenuEntry = Entry;
struct AndroidSkillEntry : Entry { skill_type skill = SK_NONE; };
struct Menu {
    int last_hovered = -1;
    vector<Entry*> items;
    bool process_key(int key) {
        if (key == CK_DOWN) ++last_hovered;
        if (key == CK_UP) --last_hovered;
        return true;
    }
};
struct {
    bool experience = false;
    int refreshes = 0;
    bool is_set(int flag) { return flag == SKMF_EXPERIENCE && experience; }
    void populate_android_menu(Menu&) { ++refreshes; }
} skm;
vector<int> dispatched;
bool _process_skill_menu_key(int key) {
    dispatched.push_back(key);
    return key == CK_ESCAPE;
}
struct AndroidSkillMenu : Menu {
    bool m_split_pages = true;
    void switch_page() {}
    void refresh_page() { skm.populate_android_menu(*this); }
    bool process_key(int key)
''' + process + r'''
};
int main() {
    AndroidSkillEntry first, second, information;
    first.hotkeys = {'a', 'A'};
    first.skill = FIGHTING;
    second.hotkeys = {'b', 'B'};
    second.skill = SPELLCASTING;
    AndroidSkillMenu menu;
    menu.items = {&first, &second, &information};
    menu.last_hovered = 0;
    assert(menu.process_key(CK_DOWN));
    assert(menu.last_hovered == 1 && dispatched.empty());
    assert(menu.process_key(CK_ENTER));
    assert(dispatched.back() == 'b'); // never the backend's previous cursor
    assert(menu.process_key(CK_MOUSE_B1));
    assert(dispatched.back() == 'b');
    const auto count = dispatched.size();
    assert(menu.process_key(CK_MOUSE_B2));
    assert(described == SPELLCASTING && dispatched.size() == count);
    assert(menu.process_key('B') && dispatched.back() == 'B');
    for (int no_selection : {-1, 2, 3}) {
        menu.last_hovered = no_selection;
        const auto before = dispatched.size();
        assert(menu.process_key(CK_ENTER));
        assert(menu.process_key(CK_MOUSE_B1));
        assert(dispatched.size() == before);
    }
    skm.experience = true;
    menu.last_hovered = 1;
    assert(menu.process_key(CK_ENTER) && dispatched.back() == CK_ENTER);
    assert(!menu.process_key(CK_ESCAPE) && dispatched.back() == CK_ESCAPE);
}
''')


    def test_table_menus_use_labelled_touch_rows_on_android(self):
        menu_h = (ROOT / "crawl-ref/source/menu.h").read_text()
        menu = (ROOT / "crawl-ref/source/menu.cc").read_text()
        book = (ROOT / "crawl-ref/source/spl-book.cc").read_text()
        cast = (ROOT / "crawl-ref/source/spl-cast.cc").read_text()
        ability = (ROOT / "crawl-ref/source/ability.cc").read_text()
        decks = (ROOT / "crawl-ref/source/decks.cc").read_text()
        # Fixed-column tables drop MF_NO_WRAP_ROWS (tiny CRT text, 80 columns)
        # only on Android; desktop keeps the exact flag.
        self.assertRegex(menu_h, r"#ifdef __ANDROID__\s*static constexpr int "
                         r"MF_TABLE_ROWS = 0;\s*#else\s*static constexpr int "
                         r"MF_TABLE_ROWS = MF_NO_WRAP_ROWS;\s*#endif")
        self.assertIn("| MF_TABLE_ROWS | MF_ALLOW_FORMATTING", cast)
        self.assertIn("| MF_TABLE_ROWS | MF_TOGGLE_ACTION | MF_ARROWS_SELECT", ability)
        # The spell library is a touch list that previously wrapped its padded
        # columns; on Android its rows and title come from labelled fields.
        update = regression.block_after(book, "void update_entries()")
        self.assertIn("desc << _touch_row(spell, colour, show_enkindle);", update)
        title = regression.block_after(book, "virtual formatted_string calc_title()")
        self.assertRegex(title, r"(?s)#ifdef __ANDROID__.*return formatted_string\("
                         r"trimmed_string\(prefix\)\);\s*#else")
        # Its CRT-width minimum must not force the popup past a phone's edges.
        self.assertIn("#if defined(USE_TILE_LOCAL) && !defined(__ANDROID__)\n"
                      "        // Android rows are wrapped", book)
        for name in ("_spell_base_description", "_spell_extra_description"):
            body = regression.block_after(cast, "static string %s(" % name)
            self.assertIn("return _spell_touch_row(spell, transient, {", body)
        # Deck lists are short (24-cell name + count) and keep their table.
        self.assertEqual(2, decks.count("| MF_NO_WRAP_ROWS | MF_TOGGLE_ACTION"))

        # Multi-line touch rows keep the hotkey on the name line and the icon
        # level with the text block; desktop rows keep their centring.
        pack = regression.block_after(menu, "void UIMenu::pack_buffers()")
        self.assertIn("touch_rows ? text_sy : line_sy", pack)
        self.assertIn("const int ty = touch_rows && string_height > 32\n"
                      "                           ? text_sy : entry.y + max(entry_h-32, 0)/2;",
                      pack)
        row = regression.block_after(menu, "string touch_table_row(")
        regression.TargetingSafetyTests.run_cpp(self, r"""
#include <cassert>
#include <string>
#include <utility>
#include <vector>
using namespace std;
string touch_table_row(const string &name,
                       const vector<pair<string, string>> &fields)
""" + row + r"""
int main() {
    const string nbsp = "\xc2\xa0";
    // Name line, then fields; label and value are tied by a no-break space
    // so font splitting (ASCII spaces only) wraps between whole fields.
    assert(touch_table_row("Spark", {{"", "Fire/Air"}, {"Failure", "9%"},
                                     {"Level", "1"}})
           == "Spark\nFire/Air  Failure" + nbsp + "9%  Level" + nbsp + "1");
    // Empty values (e.g. no failure under Divine Exegesis) are omitted.
    assert(touch_table_row("Spark", {{"Failure", ""}, {"Level", "1"}})
           == "Spark\nLevel" + nbsp + "1");
    assert(touch_table_row("Spark", {}) == "Spark");
}
""")

    def test_android_custom_skill_target_parses_validates_and_reprompts(self):
        source = (ROOT / "crawl-ref/source/skill-menu.cc").read_text()
        fmt = regression.block_after(source, "static string _format_skill_target(int target)\n{")
        parse = regression.block_after(source, "static int _parse_android_skill_target(")
        read = regression.block_after(source, "static int _android_read_custom_skill_target(")
        regression.TargetingSafetyTests.run_cpp(self, r"""
#include <cassert>
#include <clocale>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <deque>
#include <string>
#include <vector>
using namespace std;
#define T_(s) (s)
enum { CK_ESCAPE = -1001 };
enum skill_type { SK_DODGING };
struct { bool seen_hups = false; } crawl_state;
const char *skill_name(skill_type) { return "Dodging"; }
string make_stringf(const char *format, ...)
{
    char buf[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    return buf;
}
string trimmed_string(string s)
{
    s.erase(0, s.find_first_not_of(' '));
    s.erase(s.find_last_not_of(' ') + 1);
    return s;
}
// Scripted popup line editor: records the prompt and prefill it was given.
struct Reply { int ret; string text; };
deque<Reply> replies;
vector<string> prompts, fills;
vector<bool> numeric;
int msgwin_get_line(string prompt, char *buf, int len, void *, const string &fill,
                    bool numeric_input)
{
    prompts.push_back(prompt);
    fills.push_back(fill);
    numeric.push_back(numeric_input);
    assert(!replies.empty());
    Reply r = replies.front();
    replies.pop_front();
    snprintf(buf, len, "%s", r.text.c_str());
    return r.ret;
}
static string _format_skill_target(int target)
""" + fmt + r"""
static int _parse_android_skill_target(const string &input)
""" + parse + r"""
static int _android_read_custom_skill_target(skill_type sk, bool base,
                                             int current, int old_target)
""" + read + r"""
int main() {
    // Integers and one decimal place; '.' or ',' separators; padding.
    assert(_parse_android_skill_target("6") == 60);
    assert(_parse_android_skill_target("8.5") == 85);
    assert(_parse_android_skill_target(" 20,5 ") == 205);
    assert(_parse_android_skill_target("12.") == 120);
    assert(_parse_android_skill_target(".5") == 5);
    assert(_parse_android_skill_target("0") == 0);
    assert(_parse_android_skill_target("27.0") == 270);
    assert(_parse_android_skill_target("30") == 300); // range is the caller's
    for (const char *bad : {"", " ", ".", "8.25", "1.2.3", "-1", "+3", "abc",
                            "8a", "1 2", "1000"})
    {
        assert(_parse_android_skill_target(bad) == -1);
    }

    // Each rejection explains itself and keeps the typed text; the first
    // valid entry wins. Number input is always requested.
    replies = {{0, "abc"}, {0, "30"}, {0, "1.7"}, {0, "8.25"}, {0, "8.5"}};
    assert(_android_read_custom_skill_target(SK_DODGING, false, 17, 0) == 85);
    assert(prompts.size() == 5);
    assert(fills[0] == "" && fills[1] == "abc" && fills[4] == "8.25");
    assert(prompts[0].find("Enter a skill target for Dodging") == 0);
    assert(prompts[0].find("Current level: 1.7") != string::npos);
    assert(prompts[1].find("Enter a number such as 8 or 8.5") == 0);
    assert(prompts[2].find("must be 27 or below") != string::npos);
    assert(prompts[3].find("higher than the current level") != string::npos);
    assert(prompts[4].find("Enter a number such as 8 or 8.5") == 0);
    for (bool n : numeric)
        assert(n);

    // A base target uses the base wording; the old target is prefilled;
    // 0 clears; Escape or an empty line backs out.
    prompts.clear(); fills.clear();
    replies = {{0, "0"}};
    assert(_android_read_custom_skill_target(SK_DODGING, true, 50, 85) == 0);
    assert(prompts[0].find("Enter a base skill target for Dodging") == 0);
    assert(fills[0] == "8.5");
    replies = {{CK_ESCAPE, "9"}};
    assert(_android_read_custom_skill_target(SK_DODGING, false, 50, 0) == -1);
    replies = {{0, "  "}};
    assert(_android_read_custom_skill_target(SK_DODGING, false, 50, 0) == -1);
    // Exactly 27.0 is accepted; a target equal to the level is not.
    replies = {{0, "27"}};
    assert(_android_read_custom_skill_target(SK_DODGING, false, 269, 0) == 270);
    replies = {{0, "5"}, {CK_ESCAPE, ""}};
    assert(_android_read_custom_skill_target(SK_DODGING, false, 50, 0) == -1);
}
""")

    def test_android_skill_target_follows_shown_base_or_modified_kind(self):
        source = (ROOT / "crawl-ref/source/skill-menu.cc").read_text()
        read = regression.block_after(source, "int SkillMenu::read_skill_target(skill_type sk)")
        android = read[:read.index("#else")]
        # Same target kind as desktop and the displayed target column.
        self.assertIn("const bool base = _shown_target_is_base(sk);", android)
        self.assertIn("_android_pick_skill_target(sk, base)", android)
        self.assertIn("you.set_training_target(sk, chosen, false, base);", android)
        pick = regression.block_after(source, "static int _android_pick_skill_target(")
        self.assertIn("you.get_training_target(sk, base)", pick)
        # Presets compare with the level target_met() uses for that kind.
        self.assertIn("const int current = you.skill(sk, 10, base, false);", pick)
        self.assertIn('new MenuEntry(T_("Custom target..."),', pick)
        self.assertIn('new MenuEntry(T_("Clear target"), MEL_ITEM, 1, \'-\');', pick)
        # Backing out of the editor returns to the preset list.
        self.assertRegex(pick, r"while \(true\)\s*\{\s*SkillTargetMenu menu;")
        zh = (ROOT / "crawl-ref/source/dat/i18n/zh/source.txt").read_text()
        for key in ("Custom target...", "Current level: %s",
                    "Enter a target up to 27.0, or 0 to clear it.",
                    "Enter a number such as 8 or 8.5, with at most one decimal place.",
                    "The target must be higher than the current level."):
            self.assertIn("\n" + key + "\n", zh)


class AndroidTouchPromptsTests(unittest.TestCase):
    @staticmethod
    def _android_branch(block: str) -> str:
        start = block.index("#ifdef __ANDROID__")
        end = block.find("#else", start)
        if end == -1:
            end = block.index("#endif", start)
        return block[start:end]

    def test_spell_menu_defaults_true_on_android_and_fallbacks_publish_actions(self):
        initfile = (ROOT / "crawl-ref/source/initfile.cc").read_text()
        self.assertRegex(
            initfile,
            r"SIMPLE_NAME\(spell_menu\),\s*#ifdef __ANDROID__\s*true\s*#else\s*false\s*#endif")

        spl_cast = (ROOT / "crawl-ref/source/spl-cast.cc").read_text()
        cast_fn = regression.block_after(spl_cast, "spret cast_a_spell(")
        fallback = regression.block_after(cast_fn, "if (keyin == 0 && !Options.spell_menu)")
        android_fallback = self._android_branch(fallback)
        self.assertIn("mouse_control mc(MOUSE_MODE_PROMPT);", android_fallback)
        self.assertIn("ui::InputActionScope keyboard_scope(ui::InputScreen::DEFAULT", android_fallback)
        self.assertIn('ui::InputAction("", CK_ENTER)', android_fallback)
        self.assertIn('{"", CK_ESCAPE}', android_fallback)
        self.assertIn('{T_("All spells"), \'?\'}', android_fallback)
        self.assertLess(fallback.index("ui::InputActionScope keyboard_scope"),
                        fallback.index("keyin = numpad_to_regular(get_ch());"))

        # Preserving Lua c_choose_spell selection when Options.spell_menu defaults true.
        self.assertRegex(
            cast_fn,
            r"#ifdef __ANDROID__\s*if \(keyin == '\?' \|\| keyin == '\*' \|\| \(keyin == 0 && Options\.spell_menu\)\)\s*"
            r"#else\s*if \(keyin == '\?' \|\| keyin == '\*' \|\| Options\.spell_menu\)\s*#endif")

        ability = (ROOT / "crawl-ref/source/ability.cc").read_text()
        abil_fn = regression.block_after(ability, "bool activate_ability()")
        abil_loop = regression.block_after(abil_fn, "while (selected < 0)")
        android_abil = self._android_branch(abil_loop)
        self.assertIn("mouse_control mc(MOUSE_MODE_PROMPT);", android_abil)
        self.assertIn("ui::InputActionScope keyboard_scope(ui::InputScreen::DEFAULT", android_abil)
        self.assertIn('{"", CK_ESCAPE}', android_abil)
        self.assertIn('{T_("All abilities"), \'?\'}', android_abil)
        self.assertLess(android_abil.index("ui::InputActionScope keyboard_scope"),
                        android_abil.index("keyin = get_ch();"))

        zh = (ROOT / "crawl-ref/source/dat/i18n/zh/source.txt").read_text()
        self.assertIn("\nAll spells\n", zh)
        self.assertIn("\nAll abilities\n", zh)

    def test_android_list_spells_hover_handles_non_contiguous_letters_and_lua_choice(self):
        spl_cast = (ROOT / "crawl-ref/source/spl-cast.cc").read_text()
        list_fn = regression.block_after(spl_cast, "int list_spells(")
        loop = regression.block_after(list_fn, "for (int i = 0; i < 52; ++i)")
        # Execute the real spell-list loop under __ANDROID__ with a forgotten slot ('b').
        regression.TargetingSafetyTests.run_cpp(self, r'''
#define __ANDROID__
#include <cassert>
#include <string>
#include <vector>
using namespace std;
enum spell_type { SPELL_NO_SPELL = 0, SPELL_A = 1, SPELL_C = 3, SPELL_D = 4 };
enum { MEL_ITEM = 1, COL_UNKNOWN = 0 };
char index_to_letter(int i) { return i < 26 ? char('a' + i) : char('A' + i - 26); }
bool is_valid_spell(spell_type s) { return s != SPELL_NO_SPELL; }
spell_type get_spell_by_letter(char l) {
    if (l == 'a') return SPELL_A;
    if (l == 'c') return SPELL_C;
    if (l == 'd') return SPELL_D;
    return SPELL_NO_SPELL;
}
struct { spell_type last_cast_spell = SPELL_C; } you;
string _spell_base_description(spell_type, bool) { return ""; }
string _spell_extra_description(spell_type, bool) { return ""; }
int spell_highlight_by_utility(spell_type, int, bool) { return 0; }
int tileidx_spell(spell_type) { return 0; }
struct tile_def { explicit tile_def(int) {} };
struct SpellMenuEntry {
    int colour = 0;
    bool preselected = false;
    char hotkey;
    SpellMenuEntry(string, string, int, int, char h) : hotkey(h) {}
    void add_tile(tile_def) {}
};
struct SpellMenu {
    vector<SpellMenuEntry*> entries;
    ~SpellMenu() { for (auto *e : entries) delete e; }
    size_t item_count() const { return entries.size(); }
    void add_entry(SpellMenuEntry *e) { entries.push_back(e); }
} spell_menu;
int main() {
    const bool allow_preselect = true;
    const bool transient = false;
    int initial_hover = 0;
    for (int i = 0; i < 52; ++i)
''' + loop + r'''
    // Spells are [a (row 0), c (row 1), d (row 2)]. Recasting 'c' must hover row 1, not letter index 2!
    assert(spell_menu.item_count() == 3);
    assert(initial_hover == 1);
    assert(spell_menu.entries[initial_hover]->hotkey == 'c');
    assert(spell_menu.entries[initial_hover]->preselected);
}
''')

    def test_android_attribute_increase_preserves_lua_hook_and_hup_safety(self):
        source = (ROOT / "crawl-ref/source/player-stats.cc").read_text()
        fn = regression.block_after(source, "bool attribute_increase()")
        # Lua hook stays ahead of the Android touch menu fallback.
        self.assertLess(fn.index('clua.callfn("choose_stat_gain", 0, 1)'),
                        fn.index("#ifdef __ANDROID__"))
        android_block = self._android_branch(fn)
        self.assertIn("MF_SINGLESELECT | MF_ARROWS_SELECT", android_block)
        self.assertIn("MF_INIT_HOVER | MF_UNCANCEL", android_block)
        # Concise title avoids duplicating stat_gain_message or base-attribute lines already in the log.
        self.assertNotIn("stat_gain_message", android_block)
        self.assertNotIn("Your base attributes are", android_block)
        self.assertIn("stat_desc(choice.stat, SD_NAME)", android_block)
        self.assertIn("innate_stat(choice.stat)", android_block)
        self.assertIn("if (!need_caps)\n                    me->add_hotkey(toalower(choice.key));", android_block)
        self.assertIn("stat_menu.show();", android_block)
        # HUP exit returns CK_ESCAPE into the existing CASE_ESCAPE seen_hups path.
        self.assertIn("if (selected.empty() || selected[0]->hotkeys.empty())\n                keyin = CK_ESCAPE;", android_block)
        self.assertIn("if (crawl_state.seen_hups)\n                return false;", fn)

    def test_android_item_swap_prompt_always_uses_menu(self):
        source = (ROOT / "crawl-ref/source/item-use.cc").read_text()
        self.assertRegex(source, r"#ifndef __ANDROID__\s*static char _item_swap_keys\[\]")
        fn = regression.block_after(source, "static item_def* _item_swap_prompt(")
        # Identical-item auto-selection still runs before the Android menu branch.
        self.assertLess(fn.index("if (!found_non_match && !candidates.empty())"),
                        fn.index("#ifdef __ANDROID__"))
        android_block = self._android_branch(fn)
        self.assertIn("return _item_swap_menu(candidates);", android_block)

    def test_android_gozag_and_hepliaklqana_touch_menus(self):
        source = (ROOT / "crawl-ref/source/god-abil.cc").read_text()
        # Gozag Purchase Blessing (Potion Petition)
        pet_fn = regression.block_after(source, "bool gozag_purchase_blessing()")
        android_pet = self._android_branch(pet_fn)
        self.assertIn('T_("Purchase which blessing?")', android_pet)
        self.assertIn("MF_INIT_HOVER | MF_UNCANCEL", android_pet)
        self.assertIn('make_stringf("%d %s - %s",\n                                             prices[i], T_("gold"),', android_pet)
        self.assertIn("me->add_hotkey('A' + i);", android_pet)
        self.assertIn("if (you.gold < prices[i])\n                me->colour = DARKGREY;", android_pet)
        self.assertIn("petition_menu.show();", android_pet)
        self.assertIn("if (crawl_state.seen_hups)\n            return false;", android_pet)
        self.assertIn('mpr(T_("You don\'t have enough gold for that!"));', pet_fn)

        # Gozag Call Merchant
        desc_fn = regression.block_after(source, "static string _describe_gozag_shop(int index)")
        android_desc = self._android_branch(desc_fn)
        self.assertNotIn("[%c]", android_desc)
        self.assertIn('T_("gold")', android_desc)

        shop_fn = regression.block_after(source, "static int _gozag_choose_shop()")
        android_shop = self._android_branch(shop_fn)
        self.assertIn("while (true)", android_shop)
        self.assertIn('T_("Fund which merchant?")', android_shop)
        self.assertIn("MF_INIT_HOVER | MF_UNCANCEL", android_shop)
        self.assertIn("if (you.gold < _gozag_shop_price(i))\n                me->colour = DARKGREY;", android_shop)
        self.assertIn("shop_menu.show();", android_shop)
        self.assertIn("if (crawl_state.seen_hups)\n            return -1;", android_shop)
        self.assertIn("if (you.gold < _gozag_shop_price(shop_index))", android_shop)
        self.assertIn('mpr(T_("You don\'t have enough gold to fund that merchant!"));', android_shop)
        self.assertIn("more();", android_shop)

        # Hepliaklqana Ancestor Gender
        hep_fn = regression.block_after(source, "static void _hepliaklqana_choose_gender()")
        android_hep = self._android_branch(hep_fn)
        self.assertIn("Menu gender_menu(MF_SINGLESELECT | MF_ARROWS_SELECT | MF_INIT_HOVER);", android_hep)
        self.assertNotIn("MF_UNCANCEL", android_hep)
        self.assertIn('C_("ancestor gender", opt_desc->c_str())', android_hep)
        self.assertIn("gender_menu.show();", android_hep)

        zh = (ROOT / "crawl-ref/source/dat/i18n/zh/source.txt").read_text()
        self.assertIn("\ngold\n", zh)

    def test_android_nemelex_triple_draw_menu_behavior(self):
        source = (ROOT / "crawl-ref/source/decks.cc").read_text()
        cls = regression.block_after(source, "class TripleDrawMenu : public Menu")
        draw_fn = regression.block_after(source, "bool draw_three()")
        android_draw = self._android_branch(draw_fn)
        self.assertIn("TripleDrawMenu menu(draws);", android_draw)
        self.assertIn("menu.show();", android_draw)
        self.assertIn("if (crawl_state.seen_hups)\n            return false;", android_draw)
        zh = (ROOT / "crawl-ref/source/dat/i18n/zh/source.txt").read_text()
        self.assertIn("\ndescribe\n", zh)

        regression.TargetingSafetyTests.run_cpp(self, r'''
#include <array>
#include <cassert>
#include <string>
#include <vector>
using namespace std;
#define T_(s) (s)
enum command_type { CMD_NO_CMD, CMD_MENU_HELP, CMD_MENU_EXAMINE, CMD_MENU_SELECT };
enum { MF_SINGLESELECT=1, MF_ARROWS_SELECT=2, MF_INIT_HOVER=4, MF_UNCANCEL=8, MEL_TITLE=0, MEL_ITEM=1 };
enum card_type { CARD_A = 1, CARD_B = 2, CARD_C = 3 };
string card_name(card_type c) { return string("card_") + to_string((int)c); }
struct CrawlStoreValue { int v; int get_int() const { return v; } };
struct CrawlVector {
    vector<CrawlStoreValue> data;
    int size() const { return (int)data.size(); }
    const CrawlStoreValue& operator[](int i) const { return data[i]; }
};
int described_count = 0;
void _describe_cards(CrawlVector&) { ++described_count; }
namespace ui {
struct InputAction {
    string label;
    int key = 0;
    InputAction(string l = "", int k = 0) : label(l), key(k) {}
};
}
struct MenuEntry {
    string text;
    int level, qty;
    vector<int> hotkeys;
    MenuEntry(string t, int l, int q = 0, int h = 0) : text(t), level(l), qty(q) {
        if (h) hotkeys.push_back(h);
    }
    void add_hotkey(int h) { hotkeys.push_back(h); }
};
struct Menu {
    int flags;
    MenuEntry *title = nullptr;
    vector<MenuEntry*> items;
    explicit Menu(int f) : flags(f) {}
    virtual ~Menu() { delete title; for (auto *p : items) delete p; }
    void set_title(MenuEntry *t) { title = t; }
    void add_entry(MenuEntry *e) { items.push_back(e); }
    virtual command_type get_command(int) { return CMD_NO_CMD; }
    virtual bool process_command(command_type) { return false; }
    virtual array<ui::InputAction, 6> keyboard_actions() { return {}; }
};
class TripleDrawMenu : public Menu
''' + cls + r''';
struct TestTripleDrawMenu : TripleDrawMenu {
    using TripleDrawMenu::TripleDrawMenu;
    using TripleDrawMenu::get_command;
    using TripleDrawMenu::process_command;
    using TripleDrawMenu::keyboard_actions;
};
int main() {
    CrawlVector draws{{{CARD_A}, {CARD_B}, {CARD_C}}};
    TestTripleDrawMenu menu(draws);
    assert(menu.flags == (MF_SINGLESELECT | MF_ARROWS_SELECT | MF_INIT_HOVER | MF_UNCANCEL));
    assert(menu.items.size() == 3);
    assert(menu.items[0]->hotkeys == (vector<int>{'a', 'A'}));
    assert(menu.items[2]->hotkeys == (vector<int>{'c', 'C'}));
    auto actions = menu.keyboard_actions();
    assert(actions[2].key == '?' && actions[2].label == "describe");
    assert(menu.get_command('?') == CMD_MENU_HELP);
    assert(menu.process_command(CMD_MENU_HELP) == true);
    assert(described_count == 1);
    assert(menu.process_command(CMD_MENU_EXAMINE) == true);
    assert(described_count == 2);
}
''')

    def test_android_ecumenical_altar_menu_behavior(self):
        source = (ROOT / "crawl-ref/source/god-prayer.cc").read_text()
        cls = regression.block_after(source, "class EcuWorshipMenu : public Menu")
        prompt_fn = regression.block_after(source, "static bool _prompt_ecu_worship(")
        android_prompt = self._android_branch(prompt_fn)
        # Uses only the first line of prompt (omits desktop-only key instructions).
        self.assertIn("prompt.find('\\n')", android_prompt)
        self.assertIn("prompt.substr(0, nl)", android_prompt)

        regression.TargetingSafetyTests.run_cpp(self, r'''
#include <algorithm>
#include <array>
#include <cassert>
#include <functional>
#include <string>
#include <vector>
using namespace std;
#define T_(s) (s)
enum { MF_SINGLESELECT=1, MF_ARROWS_SELECT=2, MF_INIT_HOVER=4, MEL_TITLE=0, MEL_ITEM=1 };
enum { CK_ENTER=13, CK_ESCAPE=27, CK_MOUSE_B1=-100, CK_MOUSE_B2=-101 };
enum god_type { GOD_OKAWARU = 1, GOD_MAKHLEB = 2, GOD_TROG = 3 };
string god_name(god_type g) { return "god_" + to_string((int)g); }
vector<god_type> described_gods;
void describe_god(god_type g) { described_gods.push_back(g); }
namespace ui {
enum class InputScreen { DEFAULT, CONFIRM, GOD };
struct InputAction {
    string label;
    int key = 0;
    InputAction(string l = "", int k = 0) : label(l), key(k) {}
};
}
struct MenuEntry {
    string text;
    int level, qty;
    int selected_qty = 0;
    vector<int> hotkeys;
    function<bool(const MenuEntry&)> on_select;
    MenuEntry(string t, int l, int q = 0, int h = 0) : text(t), level(l), qty(q) {
        if (h) hotkeys.push_back(h);
    }
    void add_hotkey(int h) { hotkeys.push_back(h); }
    bool selected() const { return selected_qty > 0; }
    void select(int q) { selected_qty = q; }
};
struct Menu {
    int flags;
    int last_hovered = -1;
    MenuEntry *title = nullptr;
    vector<MenuEntry*> items;
    explicit Menu(int f) : flags(f) {}
    virtual ~Menu() { delete title; for (auto *p : items) delete p; }
    void set_title(MenuEntry *t) { title = t; }
    void add_entry(MenuEntry *e) { items.push_back(e); }
    void set_hovered(int i) { last_hovered = i; }
    void deselect_all() { for (auto *it : items) it->select(0); }
    // Model Menu::process_selection(): toggle selection, run on_select, and
    // clear selection if on_select returns true so repeated taps work.
    bool select_and_process(MenuEntry *item) {
        item->select(item->selected() ? 0 : item->qty);
        if (!item->selected())
            return true;
        bool ret = item->on_select ? item->on_select(*item) : false;
        if (ret)
            deselect_all();
        return ret;
    }
    virtual void keyboard_descriptor(ui::InputScreen&, array<ui::InputAction, 6>&, vector<ui::InputAction>&) {}
    virtual bool examine_index(int) { return true; }
    virtual bool process_key(int keyin) {
        if ((keyin == CK_MOUSE_B1 || keyin == CK_ENTER)
            && last_hovered >= 0 && last_hovered < (int)items.size())
        {
            return select_and_process(items[last_hovered]);
        }
        if (keyin == CK_MOUSE_B2 && last_hovered >= 0)
            return examine_index(last_hovered);
        for (auto *item : items)
            if (find(item->hotkeys.begin(), item->hotkeys.end(), keyin) != item->hotkeys.end())
                return select_and_process(item);
        return true;
    }
};
class EcuWorshipMenu : public Menu
''' + cls + r''';
struct TestEcuMenu : EcuWorshipMenu {
    using EcuWorshipMenu::EcuWorshipMenu;
    using EcuWorshipMenu::keyboard_descriptor;
    using EcuWorshipMenu::process_key;
};
int main() {
    const vector<god_type> gods = {GOD_OKAWARU, GOD_MAKHLEB, GOD_TROG};
    TestEcuMenu menu(gods, "This altar belongs to ...");
    // Initial hover is on the Yes row (index == gods.size()).
    assert(menu.items.size() == 5);
    assert(menu.last_hovered == 3);

    ui::InputScreen screen = ui::InputScreen::DEFAULT;
    array<ui::InputAction, 6> actions;
    vector<ui::InputAction> more = {{"stale", 'x'}};
    menu.keyboard_descriptor(screen, actions, more);
    assert(screen == ui::InputScreen::CONFIRM);
    assert(actions[0].key == 'Y' && actions[0].label == "Yes");
    assert(actions[1].key == 'N' && actions[1].label == "No");
    assert(more.empty());

    // Tapping and repeated tapping on the same god row describe and stay open.
    menu.set_hovered(0);
    assert(menu.process_key(CK_MOUSE_B1) == true && !menu.confirmed);
    assert(described_gods.size() == 1 && described_gods.back() == GOD_OKAWARU);
    assert(!menu.items[0]->selected());
    assert(menu.process_key(CK_MOUSE_B1) == true && !menu.confirmed);
    assert(described_gods.size() == 2 && described_gods.back() == GOD_OKAWARU);
    assert(menu.process_key('b') == true && !menu.confirmed);
    assert(described_gods.back() == GOD_MAKHLEB);
    assert(menu.process_key('C') == true && !menu.confirmed);
    assert(described_gods.back() == GOD_TROG);
    menu.set_hovered(1);
    assert(menu.process_key(CK_MOUSE_B2) == true && !menu.confirmed);
    assert(described_gods.back() == GOD_MAKHLEB);

    // CK_ENTER follows whichever row is hovered.
    menu.set_hovered(0);
    const size_t before_enter = described_gods.size();
    assert(menu.process_key(CK_ENTER) == true && !menu.confirmed);
    assert(described_gods.size() == before_enter + 1 && described_gods.back() == GOD_OKAWARU);
    menu.set_hovered(3); // Yes row
    assert(menu.process_key(CK_ENTER) == false && menu.confirmed);
    menu.deselect_all();
    menu.set_hovered(4); // No row
    assert(menu.process_key(CK_ENTER) == false && !menu.confirmed);
    menu.deselect_all();

    // Slot 0 ('Y') always confirms regardless of hovered row; slot 1 ('N') and
    // CK_ESCAPE always cancel regardless of hovered row.
    for (int hover : {0, 1, 2, 3, 4}) {
        menu.confirmed = false;
        menu.set_hovered(hover);
        assert(menu.process_key(actions[0].key) == false && menu.confirmed);
        menu.set_hovered(hover);
        assert(menu.process_key(actions[1].key) == false && !menu.confirmed);
        menu.confirmed = true;
        menu.set_hovered(hover);
        assert(menu.process_key(CK_ESCAPE) == false && !menu.confirmed);
    }

    // Direct touch on Yes/No rows and lowercase y/n.
    menu.confirmed = false;
    menu.set_hovered(3);
    assert(menu.process_key(CK_MOUSE_B1) == false && menu.confirmed);
    menu.deselect_all();
    menu.set_hovered(4);
    assert(menu.process_key(CK_MOUSE_B1) == false && !menu.confirmed);
    menu.deselect_all();
    assert(menu.process_key('y') == false && menu.confirmed);
    assert(menu.process_key('n') == false && !menu.confirmed);
}
''')

    def test_android_map_exclude_radius_uses_numeric_input_scope(self):
        source = (ROOT / "crawl-ref/source/viewmap.cc").read_text()
        case_start = source.index("case CMD_MAP_EXCLUDE_RADIUS:")
        case_end = source.index("case CMD_MAP_MOVE_DOWN_LEFT:", case_start)
        android_block = self._android_branch(source[case_start:case_end])
        self.assertIn("const ui::TextInputScope text_input(true);", android_block)
        self.assertIn("NUMBER", android_block)
        # Scope must be constructed before getchm() in the same block so it stays live during input.
        self.assertLess(android_block.index("const ui::TextInputScope text_input(true);"),
                        android_block.index("getchm()"))


if __name__ == "__main__":
    unittest.main()
