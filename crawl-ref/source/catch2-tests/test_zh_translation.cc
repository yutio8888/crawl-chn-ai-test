#include "catch_amalgamated.hpp"

#include "AppHdr.h"

#include <algorithm>
#include <locale.h>
#include "syscalls.h"

#include "i18n.h"                // T_()
#include "ability.h"
#include "ability-type.h"
#include "acquire.h"
#include "act-iter.h"
#include "art-enum.h"
#include "areas.h"
#include "artefact.h"
#include "beam.h"
#include "branch.h"
#include "clua.h"
#include "cloud.h"
#include "chardump.h"
#include "kills.h"
#include "colour.h"
#include "dlua.h"
#include "database.h"
#include "death-curse.h"
#include "decks.h"
#include "describe.h"
#include "describe-spells.h"
#include "describe-god.h"
#include "directn.h"
#include "dungeon.h"
#include "curse-type.h"
#include "duration-type.h"
#include "env.h"
#include "english.h"
#include "feature.h"
#include "format.h"
#include "fineff.h"
#include "fprop.h"
#include "files.h"
#include "god-conduct.h"
#include "god-wrath.h"
#include "god-companions.h"
#include "ghost.h"
#include "god-abil.h"
#include "hiscores.h"
#include "hints.h"
#include "item-status-flag-type.h"
#include "item-use.h"
#include "item-name.h"
#include "items.h"
#include "item-prop.h"
#include "item-prop-enum.h"
#include "jobs.h"
#include "lang-en-guard.h"
#include "libutil.h"
#include "losglobal.h"
#include "lookup-help.h"
#include "macro.h"
#include "mapdef.h"
#include "map-knowledge.h"
#include "message.h"
#include "mgen-data.h"
#include "mon-place.h"
#include "mon-poly.h"
#include "mon-death.h"
#include "mon-behv.h"
#include "mon-explode.h"
#include "mon-poly.h"
#include "mon-info.h"
#include "mon-info-flag-name.h"
#include "target.h"
#include "melee-attack.h"
#include "mon-speak.h"
#include "mon-util.h"
#include "movement-i18n.h"
#include "mutation.h"
#include "nearby-danger.h"
#include "newgame.h"
#include "notes.h"
#include "options.h"
#include "output.h"
#include "player.h"
#include "potion.h"
#include "shopping.h"
#include "player-equip.h"
#include "spl-summoning.h"
#include "spl-damage.h"
#include "player-reacts.h"
#include "player-save-info.h"
#include "positional_format.h"
#include "random.h"
#include "randbook.h"
#include "quiver.h"
#include "religion.h"
#include "skill-menu.h"
#include "skills.h"
#include "shout.h"
#include "species.h"
#include "species-type.h"
#include "spl-util.h"
#include "spl-book.h"
#include "spl-cast.h"
#include "spl-goditem.h"
#include "spell-type.h"
#include "state.h"
#include "stash.h"
#include "stringutil.h"
#include "status.h"
#include "tags.h"
#include "terrain.h"
#include "transform.h"
#include "unicode.h"
#include "test_zh_fixture.h"
#include "test_zh_helpers.h"
#include "unwind.h"
#include "xom.h"
#include "viewgeom.h"
#include "zot.h"

#include <cstring>
#include <cstdlib>
#include <fstream>
#include <array>
#include <string>
#include <tuple>
#ifdef UNIX
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#endif

string bind_random_body_part_message(string msg, bool plural);

extern SkillMenu skm;

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: trunk display boundaries preserve English identities",
                 "[zh-translation][trunk-display]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    unwind_var<species_type> species(you.species, SP_GALE_CENTAUR);
    unwind_var<god_type> god(you.religion, GOD_BEOGH);
    CHECK(species::child_name(you.species) == "Foal");
    CHECK(species::orc_name(you.species) == "Orcataur");
    CHECK(player_species_name() == T_("Orcataur"));
    CHECK(player_species_name() != "Orcataur");
    unwind_var<uint8_t> penance(you.penance[GOD_HEPLIAKLQANA], 0);
    const string child_title = god_title(GOD_HEPLIAKLQANA, you.species, piety_breakpoint(0));
    CHECK(child_title.find(T_("Foal")) != string::npos);
    CHECK(child_title.find("Foal") == string::npos);
    CHECK(string(potion_type_name(POT_MIST)) == C_("potion full name", "mist"));
    CHECK(walk_verb_to_present(lowercase_first(species::walking_verb(you.species))) == "trot");

    const Form *jade = get_form(transformation::jademantle);
    CHECK(jade->short_name == "Jade");
    CHECK(jade->wiz_name == "jademantle");
    CHECK(jade->get_short_name() == "玉晶");
    CHECK(jade->get_short_name() != T_("Jade"));
    CHECK(get_form(transformation::spider)->get_uc_attack_name("DEFAULT") == T_("Fangs"));
    CHECK(contamination_hud_clear_width(false) > 12);
    CHECK(contamination_hud_clear_width(true) == 12);
    CHECK(contamination_hud_clear_width(false, 1000)
          == contamination_hud_clear_width(false) + 1);

    {
        EnTranslationFixture english;
        CHECK(player_species_name() == "Orcataur");
        CHECK(god_title(GOD_HEPLIAKLQANA, you.species, piety_breakpoint(0)) == "Equine Foal");
        CHECK(string(potion_type_name(POT_MIST)) == "mist");
        CHECK(jade->get_short_name() == "Jade");
        CHECK(get_form(transformation::spider)->get_uc_attack_name("DEFAULT") == "Fangs");
        CHECK(contamination_hud_clear_width(false) == 12);
        CHECK(contamination_hud_clear_width(true) == 12);
        CHECK(get_form(transformation::spider)->get_description(false) == "You are an agile web-spinner.");
        CHECK(get_form(transformation::spider)->get_description(true) == "You were an agile web-spinner.");
        CHECK(get_form(transformation::flux)->get_description(false) == "You are overflowing with transmutational energy.");
        CHECK(get_form(transformation::flux)->get_description(true) == "You were overflowing with transmutational energy.");
        CHECK(get_form(transformation::blade)->get_description(false) == "You have blades growing out of your body.");
        CHECK(get_form(transformation::blade)->get_description(true) == "You had blades growing out of your body.");
        CHECK(get_form(transformation::aqua)->get_description(false) == "Your body is made of elemental water.");
        CHECK(get_form(transformation::aqua)->get_description(true) == "Your body was made of elemental water.");
        CHECK(get_form(transformation::medusa)->get_description(false) == "You have a mane of long, stinging tendrils on your head.");
        CHECK(get_form(transformation::medusa)->get_description(true) == "You had a mane of long, stinging tendrils on your head.");
    }
    CHECK(jade->get_short_name() == "玉晶");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: tree hands and jelly material keep their display contexts",
                 "[zh-translation][trunk-display][a3c3]")
{
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.set_position(coord_def(20, 20));
        you.species = SP_HUMAN;
        you.form = transformation::tree;
        CHECK(get_form()->hand_name == "branch");
        CHECK(you.hand_name(false) == (language == lang_t::ZH ? "枝条" : "branch"));
        CHECK(you.hand_name(true) == (language == lang_t::ZH ? "枝条" : "branches"));
        if (language == lang_t::ZH)
            CHECK(you.hand_name(false) != T_("branch"));

        you.form = transformation::jelly;
        CHECK(get_form()->flesh_equivalent == "jelly");
        CHECK(get_form()->short_name == "Jelly");
        CHECK(get_form()->get_short_name() == (language == lang_t::ZH ? "果冻" : "Jelly"));
        if (language == lang_t::ZH)
            CHECK(get_form()->get_short_name() != T_("Jelly"));

        // Exercise the real petrification expiry consumer, including its
        // default flesh path, rather than just comparing two catalog lookups.
        for (transformation form : {transformation::jelly, transformation::none})
        {
            you.form = form;
            you.duration[DUR_PETRIFIED] = 1;
            you.time_taken = BASELINE_DELAY;
            const string material = form == transformation::jelly ? "jelly" : "flesh";
            const string expected = make_stringf(T_("You turn to %s%s."),
                C_("body part", material.c_str()), T_(" and can act again"));
            msgwin_temporary_mode temporary;
            unwinder clear_messages([]() { msgwin_clear_temporary(); });
            msg::tee observed;
            player_reacts_to_monsters();
            CHECK(you.duration[DUR_PETRIFIED] == 0);
            CHECK(observed.get_store().find(expected) != string::npos);
            if (language == lang_t::ZH)
                CHECK(expected.find(form == transformation::jelly ? "胶质" : "血肉") != string::npos);
            else
                CHECK(expected == "You turn to " + material + " and can act again.");
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: four-winds warning uses the catalog display sink",
                 "[zh-translation][trunk-display][a3c3]")
{
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_GALE_CENTAUR;
        you.mutation[MUT_STAMPEDE] = 2;
        you.innate_mutation[MUT_STAMPEDE] = 2;
        you.prevailing_wind = 0;
        you.wind_category_weight.init(0);
        you.wind_category_weight[0] = 100;
        you.wind_category_weight[1] = 95;
        you.wind_category_inc[1] = true;
        const string expected = T_("You feel the winds around you beginning to shift...");
        msgwin_temporary_mode temporary;
        unwinder clear_messages([]() { msgwin_clear_temporary(); });
        msg::tee observed;
        update_four_winds();
        CHECK(you.gave_wind_change_warning);
        CHECK(you.prevailing_wind == 0);
        CHECK(observed.get_store().find(expected) != string::npos);
        const string first_warning = observed.get_store();
        update_four_winds();
        CHECK(observed.get_store() == first_warning);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Exegesis expires through the localized duration callback",
                 "[zh-translation][trunk-display]")
{
    init_spell_descs();
    init_duration_index();
    const auto saved_props = you.props;
    unwinder restore_props([&saved_props]() { you.props = saved_props; });
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you.props[EXEGESIS_SPELL] = SPELL_MAGIC_DART;
        const string expected = make_stringf(
            T_("Your divinely inspired understanding of %s fades."),
            spell_title(SPELL_MAGIC_DART));
        msgwin_temporary_mode temporary;
        unwinder clear_messages([]() { msgwin_clear_temporary(); });
        msg::tee observed;
        duration_end_effect(DUR_EXEGESIS);
        CHECK_FALSE(you.props.exists(EXEGESIS_SPELL));
        CHECK(observed.get_store().find(expected) != string::npos);
        if (language == lang_t::ZH)
            CHECK(expected.find("Your divinely inspired") == string::npos);
        else
            CHECK(expected == "Your divinely inspired understanding of Magic Dart fades.");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: automatic curse inscriptions remain English save content",
                 "[zh-translation][trunk-display]")
{
    const string abbreviation = curse_abbr(CURSE_MELEE);
    CHECK(abbreviation == "Melee");
    { EnTranslationFixture english; CHECK(curse_abbr(CURSE_MELEE) == abbreviation); }
    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.rnd = 1;
    item.pos = coord_def(-1, -1);
    add_inscription(item, abbreviation);
    vector<unsigned char> buffer;
    writer output(&buffer);
    marshallItem(output, item, true);
    reader input(buffer);
    input.setMinorVersion(TAG_MINOR_VERSION);
    item_def loaded;
    unmarshallItem(input, loaded);
    CHECK(loaded.inscription == abbreviation);
}

TEST_CASE_METHOD(EnTranslationFixture,
                 "en: Ashenzari knowledge offers preserve complete sentences",
                 "[zh-translation][ashenzari-offer]")
{
    CHECK(format_ashenzari_curse_offer("")
          == "Ashenzari invites you to chain yourself with knowledge.");
    CHECK(format_ashenzari_curse_offer("cunning")
          == "Ashenzari invites you to chain yourself with knowledge of cunning.");
    CHECK(format_ashenzari_curse_offer("cunning and fortitude")
          == "Ashenzari invites you to chain yourself with knowledge of cunning and fortitude.");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Ashenzari knowledge offers use their own complete catalog keys",
                 "[zh-translation][ashenzari-offer]")
{
    // Exact catalog translations are owned by the catalog translator. These
    // checks cover lookup and safe EN fallback before those keys are added.
    CHECK(format_ashenzari_curse_offer("")
          == T_("Ashenzari invites you to chain yourself with knowledge."));
    const string knowledge = "SKILL_A";
    CHECK(format_ashenzari_curse_offer(knowledge)
          == make_stringf(
              T_("Ashenzari invites you to chain yourself with knowledge of %s."),
              knowledge.c_str()));
    CHECK(format_ashenzari_curse_offer(knowledge).find(T_(" of "))
          == string::npos);
}

namespace
{
#ifdef UNIX
int count_open_file_descriptors()
{
    const long system_limit = sysconf(_SC_OPEN_MAX);
    const int scan_limit = system_limit > 0 && system_limit < 4096
                         ? static_cast<int>(system_limit) : 4096;
    int count = 0;
    for (int fd = 0; fd < scan_limit; ++fd)
    {
        if (fcntl(fd, F_GETFD) != -1)
            ++count;
    }
    return count;
}
#endif

mons_spec parse_des_monster(const char* definition, lang_t language)
{
    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    i18n_cache_clear();

    mons_list monsters;
    const string error = monsters.add_mons(definition);
    INFO("definition=\"" << definition << "\", language="
         << (language == lang_t::ZH ? "zh" : "en")
         << ", error=\"" << error << "\"");
    REQUIRE(error.empty());
    REQUIRE(monsters.size() == 1);
    REQUIRE(monsters.slot_size(0) == 1);
    return monsters.get_monster(0, 0);
}
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: repeated TextDB initialization keeps descriptor ownership stable",
                 "[zh-translation][textdb][fd-lifecycle]")
{
#ifdef UNIX
    const int before = count_open_file_descriptors();
    for (int i = 0; i < 4; ++i)
        databaseSystemInit();
    const int after = count_open_file_descriptors();

    CHECK(after == before);
#else
    SUCCEED("File-descriptor counting is only available on Unix builds.");
#endif
    CHECK(std::string(T_("You hit %s.")) != "You hit %s.");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: a language without TextDB inputs falls back safely",
                 "[zh-translation][textdb][language-lifecycle]")
{
    Options.language = lang_t::ZH;
    Options.lang_name = "zz-no-textdb";
    databaseSystemInit();
    CHECK(std::string(T_("You hit %s.")) == "You hit %s.");

    Options.lang_name = "zh";
    databaseSystemInit();
    CHECK(std::string(T_("You hit %s.")) != "You hit %s.");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 159 wizard skill feedback preserves its numeric argument",
                 "[zh-translation][issue159][wizard][formats]")
{
    struct skill_feedback
    {
        const char* action;
        double level;
        const char* expected_number;
    };
    const skill_feedback examples[] = {
        {"Increased", 12.0, "12.0"},
        {"Lowered",    8.5,  "8.5"},
        {"Reset",      8.5,  "8.5"},
        {"Increased", 27.0, "27.0"},
        {"Reset",     27.0, "27.0"},
        {"Lowered",    0.0,  "0.0"},
    };
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (const auto& example : examples)
        {
            INFO("action=" << example.action << "; level=" << example.level);
            // Retain this legacy catalog format's numeric ABI regression.
            // The current setter uses complete action-specific frames; this
            // case does not claim to exercise its interactive producer.
            const string displayed = make_stringf_p(
                T_("%s %s to skill level %.1f."), example.action,
                skill_name(SK_STAVES), example.level);
            const string expected = string(example.action)
                + (language == lang_t::ZH ? "杖类技能等级至 "
                                          : " Staves to skill level ")
                + example.expected_number
                + (language == lang_t::ZH ? "。" : ".");
            CHECK(displayed == expected);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: playtest combat and morgue formats are complete",
                 "[zh-translation][combat][morgue][android-playtest]")
{
    CHECK(make_stringf(T_("%s blocks %s attack."), "你", "兽人的")
          == "你格挡了兽人的攻击。");
    CHECK(make_stringf(T_("%s attack"), "兽人的") == "兽人的攻击");
    CHECK(block_event_string(&you, make_stringf(T_("%s attack"), "兽人的"))
          == "你挡住了兽人的攻击。");
    CHECK(make_stringf(T_("%s divine shield blocks %s."), "你的", "兽人的攻击")
          == "你的神圣护盾格挡了兽人的攻击。");
    CHECK(make_stringf(T_("%s divine shield blocks %s... and reflects it back!"),
                       "你的", "箭矢")
          == "你的神圣护盾格挡了箭矢……并将其反弹了回去！");
    CHECK(string(T_("its own attack")) == "自己的攻击");
    CHECK(string(T_("!")) == "！");
    CHECK(make_stringf_p(T_("%1$s attacks as %2$s pursue you!"), "它", "s")
          == "在追击你时发动攻击！");

    CHECK(std::string(T_("Vanquished Creatures")) == "已消灭的生物");
    CHECK(make_stringf(T_("%d creature vanquished.\n"), 1)
          == "已消灭1只生物。\n");
    CHECK(make_stringf(T_("%d creatures vanquished.\n"), 2)
          == "已消灭2只生物。\n");
    CHECK(std::string(C_("morgue item inscription", "unknown")) == "未鉴定");
    CHECK(std::string(T_("Mortality")) == "索命");
    CHECK(make_stringf(T_("Bane of %s"), T_("Mortality")) == "索命之灾");

    CHECK(std::string(T_("\nLevel: %d")) == "\n等级：%d");
    CHECK(std::string(T_("        Fail: %s")) == "        失败率：%s");
    CHECK(make_stringf(T_("You miscast %s."), "魔法飞弹")
          == "你施放魔法飞弹时出现施法失误。");
    CHECK(std::string(T_(" slightly slows your attacks with this weapon"))
          == "略微减慢了此武器的攻击速度");
    CHECK(make_stringf(T_("the %s"), "箭") == "箭");
    CHECK(strip_cjk_spaces("兽人 颤动 着。 你 好") == "兽人颤动着。你好");
    CHECK(strip_cjk_spaces("A B") == "A B");
    CHECK(std::string(T_("describe")) == "描述");
    CHECK(make_stringf(T_("Your spells (%s)"), T_("describe"))
          == "你的法术 (描述)");
    CHECK(make_stringf(T_("Select a spell to %s"), T_("describe"))
          == "选择一个要描述的法术");
    CHECK(std::string(C_("monster equipment", ",")) == "，");
    CHECK(make_stringf(T_("Casting: <w>%s</w> <lightgrey>(%s)</lightgrey>"),
                       "魔法飞弹", "安全；失败率 1%")
          == "正在施放：<w>魔法飞弹</w><lightgrey>（安全；失败率 1%）</lightgrey>");
    CHECK(make_stringf(T_("You pick up the %s and begin to read..."),
                       "冬眠羊皮纸")
          == "你捡起了冬眠羊皮纸并开始阅读……");
    CHECK(std::string(C_("gold quantity", "pieces")) == "枚");
    CHECK(std::string(T_(" (once)")) == "（1次）");
    CHECK(std::string(T_(" (twice)")) == "（2次）");
    CHECK(std::string(T_(" (thrice)")) == "（3次）");
    CHECK(make_stringf(T_(" (%d times)"), 4) == "（4次）");
    CHECK(std::string(T_("Do you really want to enter explore mode?"))
          == "你真的要进入探索模式吗？");
    CHECK(make_stringf(T_("The liquid fire burns you%s%s"), "", T_("!"))
          == "液体火焰灼烧着你，令你痛苦！");
    CHECK(make_stringf(T_("The liquid fire burns you%s%s"),
                       T_(" terribly"), T_("!"))
          == "液体火焰灼烧着你，令你极其痛苦！");

    item_def gold;
    gold.base_type = OBJ_GOLD;
    gold.sub_type = 0;
    gold.quantity = 16;
    CHECK(gold.name(DESC_PLAIN) == "16枚金币");
    gold.quantity = 1;
    CHECK(gold.name(DESC_PLAIN) == "金币");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Android shell help and touch menu are complete",
                 "[zh-translation][android-playtest][touch-menu]")
{
    const auto command_menu_text = [](const char *key) {
        string text = getLongDescription(key);
        trim_string_right(text);
        return text;
    };

    CHECK(std::string(T_("Menu")) == "菜单");
    CHECK(std::string(T_("--more-- Tap to continue."))
          == "--更多-- 点按继续");
    CHECK(std::string(T_("Tap here or press Back to view the score summary."))
          == "点按此处或按返回键查看战绩。");
    CHECK(std::string(T_("Continue")) == "继续");
    CHECK(make_stringf(T_("Are you sure you want to leave %s?%s"),
                       T_("the Dungeon"),
                       T_(" This will make you lose the game!"))
          == "确定要离开地牢吗？这会使你输掉游戏！");
    CHECK(std::string(T_("Tap <w>Menu</w> in the top bar to open inventory "
                         "and character pages. Use <w>123</w> on the full "
                         "keyboard for symbols."))
          == "点按顶部栏中的<w>菜单</w>可打开背包和角色页面。"
             "完整键盘中的符号位于<w>123</w>层。");
    CHECK(std::string(T_("\n<h>Android Controls\n"
                         "\n"
                         "<w>Back key</w>: Alias for escape\n"
                         "<w>Volume keys</w>: Zoom dungeon & map\n"
                         "Long press for right click.\n"
                         "Touch with two fingers for scrolling.\n"
                         "Toggle keyboard icon controls the\n"
                         "virtual keyboard visibility.\n"))
          == "\n<h>Android 操作\n"
             "\n"
             "<w>返回键</w>：等同于 Esc\n"
             "<w>音量键</w>：缩放地牢与地图\n"
             "长按等同于右键单击。\n"
             "双指触摸可以滚动。\n"
             "键盘图标用于切换\n"
             "虚拟键盘的显示状态。\n");

    CHECK(command_menu_text("android command menu|Auto-explore")
          == "自动探索");
    CHECK(command_menu_text("android command menu|Enter Shop") == "进入商店");
    CHECK(command_menu_text("android command menu|Go Downstairs") == "下楼");
    CHECK(command_menu_text("android command menu|Go Upstairs") == "上楼");
    CHECK(command_menu_text("android command menu|Pick Up") == "拾取");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: save summaries localize character display fields",
                 "[zh-translation][android-playtest][save-menu][interface-rereview]")
{
    player_save_info info;
    info.name = "i";
    info.species = SP_MINOTAUR;
    info.job = JOB_BERSERKER;
    info.experience_level = 1;
    info.religion = GOD_TROG;

    // Save headers intentionally retain canonical English snapshots. Display
    // must derive localized names from their stable enum identities instead.
    info.species_name = "Minotaur";
    info.class_name = "Berserker";
    info.god_name = "Trog";

    for (game_type mode : {GAME_TYPE_CUSTOM_SEED, GAME_TYPE_TUTORIAL,
                           GAME_TYPE_ARENA, GAME_TYPE_SPRINT, GAME_TYPE_DESCENT,
                           NUM_GAME_TYPE})
    {
        info.saved_game_type = mode;
        const string canonical = game_state::game_type_name_for(mode);
        const string without_qualifier = info.short_desc(false);
        const string translated = T_(canonical.c_str());
        REQUIRE(translated != canonical);
        CHECK(info.short_desc() == "[" + translated + "] " + without_qualifier);
        {
            EnTranslationFixture english;
            CHECK(info.short_desc() == "[" + canonical + "] " + info.short_desc(false));
            CHECK(game_state::game_type_name_for(mode) == canonical);
        }
        CHECK(info.saved_game_type == mode);
    }

    CHECK(info.really_short_desc() == "i（牛头人 狂战士）");
    CHECK(info.short_desc(false) == "i，第1级牛头人 狂战士，信仰特洛格");

    Options.language = lang_t::EN;
    i18n_cache_clear();
    CHECK(info.really_short_desc() == "i the Minotaur Berserker");
    CHECK(info.short_desc(false) == "i, a level 1 Minotaur Berserker of Trog");
    CHECK(info.species_name == "Minotaur");
    CHECK(info.class_name == "Berserker");
    CHECK(info.god_name == "Trog");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: save browser preserves future character header names",
                 "[zh-translation][android-playtest][save-menu]")
{
    const auto ids = GENERATE(table<int, int, int>({
        { NUM_SPECIES, NUM_JOBS, NUM_GODS },
        { SP_UNKNOWN, JOB_UNKNOWN, GOD_NAMELESS },
        { 255, 255, 255 },
    }));
    const auto language = GENERATE(lang_t::ZH, lang_t::EN);
    Options.language = language;
    i18n_cache_clear();

    // Synthetic future TAG_CHR payload: the current writer cannot emit unknown
    // species/jobs. Match _tag_construct_char's field order and exercise the
    // production browser reader, which deliberately accepts future enums.
    // marshallString is the implementation of tags.cc's private String2 helper.
    vector<unsigned char> bytes;
    writer output(&bytes);
    marshallString(output, "i");
    marshallString(output, "future-version");
    marshallByte(output, std::get<0>(ids));
    marshallByte(output, std::get<1>(ids));
    marshallByte(output, 1);
    marshallString(output, "Future Background");
    marshallByte(output, std::get<2>(ids));
    marshallString(output, "");
    marshallBoolean(output, false);
    marshallByte(output, GAME_TYPE_NORMAL);
    marshallString(output, "Future Species");
    marshallString(output, "Future God");
    marshallString(output, "");
    marshallBoolean(output, false);

    reader input(bytes);
    input.setMinorVersion(TAG_MINOR_VERSION);
    auto info = tag_read_char_info(input, TAG_CHR_FORMAT,
                                  TAG_MAJOR_VERSION, TAG_MINOR_VERSION);
    info.save_loadable = false;
    REQUIRE(info.species == std::get<0>(ids));
    REQUIRE(info.job == std::get<1>(ids));
    REQUIRE(info.religion == std::get<2>(ids));
    CHECK(info.really_short_desc()
          == (language == lang_t::ZH
              ? "i（Future Species Future Background）"
              : "i the Future Species Future Background"));
    CHECK(info.short_desc(false)
          == (language == lang_t::ZH
              ? "i，第1级Future Species Future Background，信仰Future God"
              : "i, a level 1 Future Species Future Background of Future God"));
    CHECK(info.species_name == "Future Species");
    CHECK(info.class_name == "Future Background");
    CHECK(info.god_name == "Future God");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: localized note snapshots survive save roundtrip",
                 "[zh-translation][notes][persistence]")
{
    const string snapshot = "进入了云中法师的密室";
    const Note original(NOTE_MESSAGE, 0, 0, snapshot);

    vector<unsigned char> bytes;
    writer output(&bytes);
    original.save(output);

    reader input(bytes);
    input.setMinorVersion(TAG_MINOR_VERSION);
    Note loaded;
    loaded.load(input);

    CHECK(loaded.name == snapshot);
    CHECK(loaded.describe(false, false, true) == snapshot);

    Options.language = lang_t::EN;
    i18n_cache_clear();
    CHECK(loaded.describe(false, false, true) == snapshot);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: character mechanics use their display contexts",
                 "[zh-translation][character-mechanics][issue-27]")
{
    CHECK(std::string(mutation_name(MUT_CLEVER))
          == std::string(C_("mutation", "clever")));
    CHECK(std::string(mutation_name(MUT_CLEVER))
          != std::string(T_("clever")));

    unwind_var<player> restore_player(you);
    you = player();
    you.duration[DUR_NO_SCROLLS] = 10;

    status_info info;
    REQUIRE(fill_status_info(STATUS_NO_SCROLL, info));
    CHECK(info.short_text == C_("status", "unable to read"));
    CHECK(info.long_text == C_("status", "You cannot read scrolls."));
    CHECK(info.long_text != "You cannot read scrolls.");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: .des hydra head words are locale independent",
                 "[zh-translation][des-protocol][issue-14]")
{
    init_monsters();

    using Row = std::tuple<const char*, monster_type, int>;
    const auto row = GENERATE(table<const char*, monster_type, int>({
        Row{"one-headed hydra", MONS_HYDRA, 1},
        Row{"eight-headed hydra", MONS_HYDRA, 8},
        Row{"twenty-headed hydra", MONS_HYDRA, 20},
        Row{"six-headed slymdra", MONS_SLYMDRA, 6},
        Row{"8-headed hydra", MONS_HYDRA, 8},
    }));

    const mons_spec english = parse_des_monster(std::get<0>(row), lang_t::EN);
    const mons_spec chinese = parse_des_monster(std::get<0>(row), lang_t::ZH);

    REQUIRE(english.type == std::get<1>(row));
    REQUIRE(chinese.type == english.type);
    REQUIRE(english.props[MGEN_NUM_HEADS].get_int() == std::get<2>(row));
    REQUIRE(chinese.props[MGEN_NUM_HEADS].get_int()
            == english.props[MGEN_NUM_HEADS].get_int());
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: invalid .des hydra head specifications fail closed",
                 "[zh-translation][des-protocol][issue-14]")
{
    init_monsters();

    const auto definition = GENERATE(values({
        "0-headed hydra",
        "21-headed hydra",
        "21-headed slymdra",
        "eightjunk-headed hydra",
        "8-junk-headed hydra",
        "one-junk-headed slymdra",
        "twenty-one-headed hydra",
        "unknown-headed hydra",
    }));
    const auto language = GENERATE(lang_t::EN, lang_t::ZH);

    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    i18n_cache_clear();

    mons_list monsters;
    const string error = monsters.add_mons(definition);
    INFO("definition=\"" << definition << "\", language="
         << (language == lang_t::ZH ? "zh" : "en")
         << ", error=\"" << error << "\"");
    REQUIRE_FALSE(error.empty());
    REQUIRE(monsters.size() == 0);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Lernaean hydra remains a distinct .des identity",
                 "[zh-translation][des-protocol][issue-14]")
{
    init_monsters();
    init_mon_name_cache();

    const mons_spec english = parse_des_monster("Lernaean hydra", lang_t::EN);
    const mons_spec chinese = parse_des_monster("Lernaean hydra", lang_t::ZH);

    REQUIRE(english.type == MONS_LERNAEAN_HYDRA);
    REQUIRE(chinese.type == MONS_LERNAEAN_HYDRA);
    REQUIRE_FALSE(english.props.exists(MGEN_NUM_HEADS));
    REQUIRE_FALSE(chinese.props.exists(MGEN_NUM_HEADS));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: every canonical English spell name survives a fresh cache",
                 "[zh-translation][des-protocol][issue-15]")
{
    init_monsters();
    init_spell_descs();
    init_spell_name_cache();

    for (int i = SPELL_FIRST_SPELL; i < NUM_SPELLS; ++i)
    {
        const spell_type spell = static_cast<spell_type>(i);
        if (!is_valid_spell(spell))
            continue;

        INFO("spell=" << i << ", English name=\""
             << spell_english_name(spell) << "\"");
        // Upstream reuses Phase Shift's name for a new monster spell;
        // the removed spell remains valid only for save compatibility.
        if (spell == SPELL_PHASE_SHIFT_OLD)
        {
            REQUIRE(spell_removed(spell));
            REQUIRE(string(spell_english_name(spell))
                    == spell_english_name(SPELL_PHASE_SHIFT));
            REQUIRE(spell_by_name(spell_english_name(spell)) == SPELL_PHASE_SHIFT);
        }
        else
            REQUIRE(spell_by_name(spell_english_name(spell)) == spell);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 16 identity accessors stay canonical at display boundaries",
                 "[zh-translation][issue-16][protocol]")
{
    init_spell_descs();
    init_spell_name_cache();

    REQUIRE(std::string(_god_name_en(GOD_ZIN)) == "Zin");
    REQUIRE(std::string(get_job_name_en(JOB_FIGHTER)) == "Fighter");
    REQUIRE(std::string(skill_name_en(SK_FIGHTING)) == "Fighting");
    REQUIRE(std::string(spelltype_long_name_en(spschool::fire)) == "Fire");
    REQUIRE(std::string(spell_english_name(SPELL_BLINK)) == "Blink");
#if TAG_MAJOR_VERSION == 34
    REQUIRE(std::string(_god_name_en(GOD_PAKELLAS)) == "Pakellas");
#endif

    CHECK(god_name(GOD_ZIN) != _god_name_en(GOD_ZIN));
    CHECK(std::string(get_job_name(JOB_FIGHTER))
          != get_job_name_en(JOB_FIGHTER));
    CHECK(std::string(skill_name(SK_FIGHTING)) != skill_name_en(SK_FIGHTING));
    CHECK(std::string(spelltype_long_name(spschool::fire))
          != spelltype_long_name_en(spschool::fire));
    CHECK(std::string(spell_title(SPELL_BLINK))
          != spell_english_name(SPELL_BLINK));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: god titles use their display context with fallback",
                 "[zh-translation][god-title][i18n-context]")
{
    unwind_var<uint8_t> no_vehumet_penance(
        you.penance[GOD_VEHUMET], 0);
    unwind_var<uint8_t> no_trog_penance(you.penance[GOD_TROG], 0);
    unwind_var<uint8_t> no_jiyva_penance(you.penance[GOD_JIYVA], 0);
    unwind_var<uint8_t> no_ashenzari_penance(
        you.penance[GOD_ASHENZARI], 0);
    unwind_var<uint8_t> no_zin_penance(you.penance[GOD_ZIN], 0);

    REQUIRE(god_title(GOD_VEHUMET, SP_HUMAN, 0) == "温顺者");
    REQUIRE(god_title(GOD_TROG, SP_HUMAN, piety_breakpoint(1))
            == "狂乱者");
    REQUIRE(god_title(GOD_JIYVA, SP_HUMAN, piety_breakpoint(0))
            == "软泥");
    REQUIRE(god_title(GOD_ASHENZARI, SP_HUMAN, 1) == "受诅咒者");

    // Context-free legacy title keys remain valid through C_() fallback.
    REQUIRE(god_title(GOD_ZIN, SP_HUMAN, 0) == "亵渎者");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 16 TextDB lookup consumes identical gameplay RNG in EN and ZH",
                 "[zh-translation][issue-16][textdb][rng]")
{
    struct observation
    {
        string message;
        uint64_t state;
        uint64_t count;
        int next;
    };

    const auto observe = [](lang_t language, const string &key)
    {
        Options.language = language;
        Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
        i18n_cache_clear();
        rng::subgenerator scoped_rng(0x1600160016001600ULL,
                                     0xabcddcba12344321ULL);
        observation result;
        result.message = getSpeakString(key);
        result.state = rng::current_generator().get_state();
        result.count = rng::current_generator().get_count();
        result.next = random2(1000000);
        return result;
    };

    const observation english = observe(lang_t::EN, "Zin welcome");
    const observation chinese = observe(lang_t::ZH, "Zin welcome");
    REQUIRE_FALSE(english.message.empty());
    REQUIRE_FALSE(chinese.message.empty());
    CHECK(english.state == chinese.state);
    CHECK(english.count == chinese.count);
    CHECK(english.next == chinese.next);

    const observation en_missing = observe(lang_t::EN, "issue16 missing key");
    const observation zh_missing = observe(lang_t::ZH, "issue16 missing key");
    CHECK(en_missing.message.empty());
    CHECK(zh_missing.message.empty());
    CHECK(en_missing.state == zh_missing.state);
    CHECK(en_missing.count == zh_missing.count);
    CHECK(en_missing.next == zh_missing.next);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 16 god-only artefact fallback uses canonical keys",
                 "[zh-translation][issue-16][artefact]")
{
    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.flags = ISFLAG_RANDART | ISFLAG_IDENTIFIED;
    item.orig_monnum = -GOD_ASHENZARI;

    const auto observe = [&item](lang_t language)
    {
        Options.language = language;
        Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
        i18n_cache_clear();

        // Pick a deterministic stream where _pick_db_name() succeeds and
        // Ashenzari's fallback produces a name within the production limit.
        uint64_t seed = 0;
        for (uint64_t candidate = 1; candidate < 10000; ++candidate)
        {
            rng::subgenerator candidate_rng(candidate, 0x16a57eULL);
            if (!coinflip())
                continue;
            REQUIRE(getRandNameString("Ashenzari weapon").empty());
            const string candidate_name = replace_name_parts(
                getRandNameString("Ashenzari"), item);
            if (!candidate_name.empty() && strwidth(candidate_name) <= 25)
            {
                seed = candidate;
                break;
            }
        }
        REQUIRE(seed != 0);

        string fallback_name;
        {
            rng::subgenerator expected_rng(seed, 0x16a57eULL);
            REQUIRE(coinflip());
            REQUIRE(getRandNameString("Ashenzari weapon").empty());
            fallback_name = replace_name_parts(
                getRandNameString("Ashenzari"), item);
        }
        REQUIRE_FALSE(fallback_name.empty());

        const string base_name = item_base_name(item);
        const string expected = language == lang_t::ZH
            ? fallback_name + base_name
            : base_name + " " + fallback_name;
        rng::subgenerator actual_rng(seed, 0x16a57eULL);
        return std::make_pair(make_artefact_name(item), expected);
    };

    const auto english = observe(lang_t::EN);
    const auto chinese = observe(lang_t::ZH);
    CHECK(english.first == english.second);
    CHECK(chinese.first == chinese.second);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "shared names: branch substitution localizes only generated display",
                 "[zh-translation][shared-rereview][artefact][tags]")
{
    init_properties();
    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.rnd = 1;
    item.flags = ISFLAG_IDENTIFIED;
    item.pos = coord_def(-1, -1);
    REQUIRE(make_item_randart(item, true));

    vector<item_def> snapshots;
    vector<string> snapshot_names;
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        array<bool, NUM_BRANCHES> seen{};
        size_t count = 0;
        for (uint64_t seed = 1; seed < 4096 && count < seen.size(); ++seed)
        {
            int branch;
            {
                rng::subgenerator choice(seed, 0x5a4ed001ULL);
                branch = random2(NUM_BRANCHES);
            }
            const string raw = branches[branch].longname;
            const string expected = language == lang_t::ZH ? T_(raw.c_str()) : raw;
            rng::subgenerator actual(seed, 0x5a4ed001ULL);
            CHECK(replace_name_parts("@branch_name@", item) == expected);
            CHECK(string(branches[branch].longname) == raw);
            if (!seen[branch])
            {
                seen[branch] = true;
                ++count;
            }
        }
        REQUIRE(count == seen.size());
        CHECK(item.name(DESC_DBNAME) == item_base_name(item));
        CHECK(string(weapon_base_name(WPN_DAGGER)) == "dagger");

        // Exercise the complete DB-name generator, including its real width
        // retry, rather than inventing a name or exposing a test-only hook.
        string generated;
        for (uint64_t seed = 1; seed < 4096 && generated.empty(); ++seed)
        {
            rng::subgenerator actual(seed, 0x5a4ed002ULL);
            const string candidate = make_artefact_name(item);
            for (const auto &branch : branches)
            {
                const string place = T_(branch.longname);
                const string expected = language == lang_t::ZH
                    ? place + "之" + item_base_name(item)
                    : item_base_name(item) + " of " + place;
                if (candidate == expected)
                {
                    generated = candidate;
                    break;
                }
            }
        }
        REQUIRE_FALSE(generated.empty());
        set_artefact_name(item, generated);
        vector<unsigned char> bytes;
        writer output(&bytes);
        marshallItem(output, item, true);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        item_def loaded;
        unmarshallItem(input, loaded);
        snapshots.push_back(loaded);
        snapshot_names.push_back(generated);
        i18n_cache_clear();
        for (size_t i = 0; i < snapshots.size(); ++i)
        {
            CHECK(get_artefact_name(snapshots[i], true) == snapshot_names[i]);
            CHECK(snapshots[i].name(DESC_DBNAME) == item_base_name(item));
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "shared names: subject books keep owner subject and noun in order",
                 "[zh-translation][shared-rereview][randbook][tags]")
{
    init_properties();
    init_spell_descs();
    vector<item_def> snapshots;
    vector<string> snapshot_names;
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        item_def book;
        book.base_type = OBJ_BOOKS;
        book.quantity = 1;
        book.rnd = 1;
        book.pos = coord_def(-1, -1);
        init_book_theme_randart(book, {SPELL_MAGIC_DART});
        const string lookup_before = book.name(DESC_DBNAME);
        for (const string owner : {string("SharedOwner"), string("Xom")})
        {
            const uint64_t seed = 0x5a4ed003ULL;
            string noun;
            {
                rng::subgenerator expected_rng(seed, 0x5a4ed003ULL);
                noun = getRandNameString("book_noun");
            }
            REQUIRE_FALSE(noun.empty());
            const string display_owner = language == lang_t::ZH
                ? T_(owner.c_str()) : owner;
            const string prefix = apostrophise(display_owner)
                                  + (language == lang_t::ZH ? "" : " ");
            const string expected = language == lang_t::ZH
                ? prefix + "SharedSubject之" + noun
                : prefix + noun + " of SharedSubject";
            {
                rng::subgenerator actual(seed, 0x5a4ed003ULL);
                name_book_theme_randart(book, spschool::conjuration,
                                        spschool::conjuration,
                                        owner, "SharedSubject");
            }
            REQUIRE(get_artefact_name(book, true) == expected);
            CHECK(book.props[BOOK_TITLED_KEY].get_bool());
            CHECK(book.name(DESC_DBNAME) == lookup_before);
            {
                ScopedLangEn english;
                CHECK(book.name(DESC_DBNAME) == "book of Fixed Theme");
            }
            vector<unsigned char> bytes;
            writer output(&bytes);
            marshallItem(output, book, true);
            reader input(bytes);
            input.setMinorVersion(TAG_MINOR_VERSION);
            item_def loaded;
            unmarshallItem(input, loaded);
            snapshots.push_back(loaded);
            snapshot_names.push_back(expected);
        }

        bool saw_unowned = false;
        for (uint64_t seed = 1; seed < 512 && !saw_unowned; ++seed)
        {
            rng::subgenerator actual(seed, 0x5a4ed004ULL);
            name_book_theme_randart(book, spschool::conjuration,
                                    spschool::conjuration, "", "SharedSubject");
            if (book.props[BOOK_TITLED_KEY].get_bool())
                continue;
            const string name = get_artefact_name(book, true);
            if (language == lang_t::ZH)
            {
                CHECK(starts_with(name, "SharedSubject之"));
                CHECK(name.size() > string("SharedSubject之").size());
            }
            else
            {
                CHECK(ends_with(name, " of SharedSubject"));
                CHECK(name.size() > string(" of SharedSubject").size());
            }
            saw_unowned = true;
        }
        REQUIRE(saw_unowned);
        i18n_cache_clear();
        for (size_t i = 0; i < snapshots.size(); ++i)
            CHECK(get_artefact_name(snapshots[i], true) == snapshot_names[i]);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "shared names: ordinary school owner keys reach real book generation",
                 "[zh-translation][shared-rereview][randbook]")
{
    init_properties();
    init_spell_descs();
    using row = std::pair<spschool, spell_type>;
    const row rows[] = {
        {spschool::air, SPELL_SHOCK},
        {spschool::alchemy, SPELL_STING},
        {spschool::conjuration, SPELL_MAGIC_DART},
        {spschool::earth, SPELL_SANDBLAST},
        {spschool::forgecraft, SPELL_KINETIC_GRAPNEL},
        {spschool::hexes, SPELL_SLOW},
        {spschool::ice, SPELL_FREEZE},
        {spschool::necromancy, SPELL_SOUL_SPLINTER},
        {spschool::summoning, SPELL_SUMMON_SMALL_MAMMAL},
        {spschool::translocation, SPELL_APPORTATION},
    };
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (const auto &entry : rows)
        {
            const string school = spelltype_long_name_en(entry.first);
            INFO("school=" << school << " language=" << static_cast<int>(language));
            REQUIRE(get_spell_disciplines(entry.second) & entry.first);
            REQUIRE(getRandNameString(school + "owner").empty());
            string owner;
            for (uint64_t seed = 1; seed < 128; ++seed)
            {
                rng::subgenerator lookup(seed, 0x5a4ed005ULL);
                owner = getRandNameString(school + " owner");
                if (!owner.empty() && owner != "__NONE")
                    break;
            }
            REQUIRE_FALSE(owner.empty());
            REQUIRE(owner != "__NONE");
            const string display_owner = language == lang_t::ZH
                ? T_(owner.c_str()) : owner;
            const string prefix = apostrophise(display_owner)
                                  + (language == lang_t::ZH ? "" : " ");
            item_def book;
            book.base_type = OBJ_BOOKS;
            book.quantity = 1;
            book.rnd = 1;
            init_book_theme_randart(book, {entry.second});
            bool saw_owner = false;
            for (uint64_t seed = 1; seed < 2048 && !saw_owner; ++seed)
            {
                rng::subgenerator actual(seed, 0x5a4ed006ULL);
                name_book_theme_randart(book, entry.first, entry.first,
                                        "", "SharedSubject");
                saw_owner = starts_with(get_artefact_name(book, true), prefix);
            }
            REQUIRE(saw_owner);
            CHECK(string(spelltype_long_name_en(entry.first)) == school);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "shared names: god gift death overrides use a complete esteem template",
                 "[zh-translation][shared-rereview][artefact]")
{
    init_properties();
    unwind_var<string> player_name(you.your_name, "SharedPlayer");
    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.rnd = 1;
    item.flags = ISFLAG_IDENTIFIED;
    item.orig_monnum = -GOD_OKAWARU;
    item.pos = coord_def(-1, -1);
    REQUIRE(make_item_randart(item, true));
    vector<item_def> snapshots;
    vector<string> snapshot_names;
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        uint64_t chosen_seed = 0;
        string expected;
        for (uint64_t seed = 1; seed < 16384; ++seed)
        {
            rng::subgenerator lookup(seed, 0x5a4ed007ULL);
            if (!coinflip())
                continue;
            const string raw = getRandNameString("Okawaru weapon");
            if (raw.find("@player_death@") == string::npos
                && raw.find("@player_doom@") == string::npos)
            {
                continue;
            }
            const bool zh = language == lang_t::ZH;
            const string god = zh ? god_name(GOD_OKAWARU, false)
                                  : apostrophise(god_name(GOD_OKAWARU, false));
            const string esteem = getRandNameString(zh
                ? "_randart_divine_esteem_" : "divine_esteem");
            expected = zh ? "「" + god + "之" + esteem + "」"
                          : "of " + god + " " + esteem;
            if (strwidth(expected) <= 25)
            {
                chosen_seed = seed;
                break;
            }
        }
        REQUIRE(chosen_seed != 0);
        rng::subgenerator actual(chosen_seed, 0x5a4ed007ULL);
        const string generated = make_artefact_name(item);
        const string expected_name = language == lang_t::ZH
            ? expected + item_base_name(item)
            : item_base_name(item) + " " + expected;
        CHECK(generated == expected_name);
        if (language == lang_t::ZH)
            CHECK(generated.find("of ") == string::npos);
        CHECK(string(_god_name_en(GOD_OKAWARU)) == "Okawaru");
        set_artefact_name(item, generated);
        vector<unsigned char> bytes;
        writer output(&bytes);
        marshallItem(output, item, true);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        item_def loaded;
        unmarshallItem(input, loaded);
        snapshots.push_back(loaded);
        snapshot_names.push_back(generated);
        i18n_cache_clear();
        for (size_t i = 0; i < snapshots.size(); ++i)
            CHECK(get_artefact_name(snapshots[i], true) == snapshot_names[i]);

        // No-god and Xom gifts retain the player-specific path.
        for (god_type origin : {GOD_NO_GOD, GOD_XOM})
        {
            item.orig_monnum = origin == GOD_NO_GOD ? 0 : -origin;
            const string death = replace_name_parts("@player_death@", item);
            CHECK(death.find("SharedPlayer") != string::npos);
        }
        item.orig_monnum = -GOD_OKAWARU;
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 16 real score entries keep protocol fields English",
                 "[zh-translation][issue-16][hiscores][issue-114]")
{
    // Match game initialization. An all-zero lookup table aliases every
    // duration to legacy agility; this fixture activates only Haste.
    init_duration_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.your_name = "Issue16";
    you.birth_time = 1599999900;
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.set_position(coord_def(20, 20));

    const coord_def player_position = you.pos();
    const unsigned old_map_id = env.level_map_ids(player_position);
    unwinder restore_map_id([player_position, old_map_id]() {
        env.level_map_ids(player_position) = old_map_id;
    });
    env.level_map_ids(player_position) = INVALID_MAP_INDEX;

    for (skill_type sk = SK_FIRST_SKILL; sk < NUM_SKILLS; ++sk)
        you.skills[sk] = 0;
    you.skills[SK_FIGHTING] = 27;
    you.skills[SK_AXES] = 15;
    you.duration[DUR_HASTE] = 100;

    REQUIRE(Options.language == lang_t::ZH);
    scorefile_entry entry;
    entry.init_death_cause(0, MID_NOBODY, KILLED_BY_QUITTING, "", nullptr);
    entry.init(1600000000);
    const string raw = entry.raw_string();
    REQUIRE_FALSE(raw.empty());

    const xlog_fields fields = entry.get_fields();
    CHECK(fields.str_field("title") == "Conqueror");
    CHECK(fields.str_field("maxskills") == "Fighting");
    CHECK(fields.str_field("fifteenskills") == "Fighting,Axes");
    CHECK(fields.str_field("status") == "hasted");
    CHECK(raw.find("title=Conqueror") != string::npos);
    CHECK(raw.find("maxskills=Fighting") != string::npos);
    CHECK(raw.find("fifteenskills=Fighting,Axes") != string::npos);
    CHECK(raw.find("status=hasted") != string::npos);

    CHECK(fields.str_field("title") != player_title(false));
    CHECK(fields.str_field("maxskills") != skill_name(SK_FIGHTING));
    CHECK(fields.str_field("fifteenskills")
          != string(skill_name(SK_FIGHTING)) + "," + skill_name(SK_AXES));

    // A historic title belongs to that record, not the current player's
    // higher-ranked title. Only its display is translated; xlog stays English.
    for (const string& title : {string("Trooper"), string("Unknown legacy title")})
    {
        const string historical = replace_all(raw, "title=Conqueror",
                                             "title=" + title);
        scorefile_entry saved;
        REQUIRE(saved.parse(historical));
        const string chinese = saved.character_description(scorefile_entry::DDV_VERBOSE);
        CHECK(chinese.find(T_(title.c_str())) != string::npos);
        if (title == "Trooper")
            CHECK(chinese.find("Trooper") == string::npos);
        CHECK(saved.raw_string() == historical);
        CHECK(saved.get_fields().str_field("title") == title);
        {
            EnTranslationFixture english;
            const string description =
                saved.character_description(scorefile_entry::DDV_VERBOSE);
            CHECK(description.find(" the " + title + " (level ") != string::npos);
            CHECK(saved.raw_string() == historical);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: representative .des lists are language equivalent",
                 "[zh-translation][des-protocol][issue-15]")
{
    init_monsters();
    init_mon_name_cache();
    init_item_name_cache();

    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    i18n_cache_clear();
    mons_list english_monsters;
    item_list english_items;
    keyed_mapspec english_key;
    REQUIRE(english_monsters.add_mons("yak").empty());
    REQUIRE(english_items.add_item("potion of curing").empty());
    REQUIRE(english_key.set_mons("yak", false).empty());
    REQUIRE(english_key.set_item("potion of curing", false).empty());
    REQUIRE(english_key.set_feat(".", false).empty());

    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
    i18n_cache_clear();
    mons_list chinese_monsters;
    item_list chinese_items;
    keyed_mapspec chinese_key;
    REQUIRE(chinese_monsters.add_mons("yak").empty());
    REQUIRE(chinese_items.add_item("potion of curing").empty());
    REQUIRE(chinese_key.set_mons("yak", false).empty());
    REQUIRE(chinese_key.set_item("potion of curing", false).empty());
    REQUIRE(chinese_key.set_feat(".", false).empty());

    REQUIRE(english_monsters.get_monster(0, 0).type == MONS_YAK);
    REQUIRE(chinese_monsters.get_monster(0, 0).type
            == english_monsters.get_monster(0, 0).type);

    const item_spec english_item = english_items.get_item(0);
    const item_spec chinese_item = chinese_items.get_item(0);
    REQUIRE(english_item.base_type == OBJ_POTIONS);
    REQUIRE(english_item.sub_type == POT_CURING);
    REQUIRE(chinese_item.base_type == english_item.base_type);
    REQUIRE(chinese_item.sub_type == english_item.sub_type);

    REQUIRE(chinese_key.get_monsters().get_monster(0, 0).type
            == english_key.get_monsters().get_monster(0, 0).type);
    REQUIRE(chinese_key.get_items().get_item(0).base_type
            == english_key.get_items().get_item(0).base_type);
    REQUIRE(chinese_key.get_items().get_item(0).sub_type
            == english_key.get_items().get_item(0).sub_type);
    REQUIRE(english_key.feat.feats.size() == 1);
    REQUIRE(chinese_key.feat.feats.size() == 1);
    REQUIRE(english_key.feat.feats[0].glyph == '.');
    REQUIRE(chinese_key.feat.feats[0].glyph
            == english_key.feat.feats[0].glyph);
}

// =============================================================================
// M1 milestone scope:
//   1) Smoke test: assert ZhTranslationFixture actually flips the language,
//      i.e. in a fixture context T_("You hit %s.") returns a Chinese
//      translation (so source.txt was reachable). This guards plan v2's
//      B3 / Q1 acceptance before any enumerator is built.
//   2) Table-driven unit tests of the 8 scan rules (5 positives + 5
//      negatives each) — plan v2 §2.5.
//
// Tag: [zh-translation][zh-helpers].
//
// Note on the C++ standard: catch2-tests are built with -std=c++14
// (Makefile:864), so structured bindings are unavailable. We access
// GENERATE(table<...>) results via std::get<N>(row).
// =============================================================================

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: fixture smoke — T_(\"You attack %s.\") returns Chinese",
                 "[zh-translation][zh-helpers]")
{
    // Plan v2 §7 M1 acceptance: prove the fixture actually flips the language
    // so dat/i18n/zh/source.txt is consulted. Picking the "You attack %s."
    // key (verified to be translated to "你攻击了%s。" in source.txt) rather
    // than "You hit %s." because the latter is not present in source.txt; the
    // fixture's job here is to demonstrate a known-translated key actually
    // round-trips through lookup and returns Chinese bytes.
    const char* key = "You attack %s.";
    const char* tr  = T_(key);
    // Plan acceptance: NOT equal to the English key (string compare).
    INFO("T_(\"" << key << "\") returned: \"" << (tr ? tr : "(null)") << "\"");
    REQUIRE(tr != nullptr);
    REQUIRE(std::strcmp(tr, key) != 0);
    // And it must contain at least one non-ASCII byte — calling T_() ought
    // to return a Chinese translation (which is UTF-8 multi-byte for any
    // ideograph). A purely-ASCII return would mean the lookup fell back to
    // English again (e.g. options not actually toggled).
    bool has_non_ascii = false;
    for (char c : std::string(tr))
        if (static_cast<unsigned char>(c) >= 0x80)
        {
            has_non_ascii = true;
            break;
        }
    REQUIRE(has_non_ascii);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 21 display boundaries translate ugly, shout, and wall keys",
                 "[zh-translation][issue-21][display-boundary]")
{
    const auto require_translated = [](const char* key)
    {
        INFO("key=\"" << key << "\"");
        REQUIRE(std::string(T_(key)) != key);
    };

    for (const char* key : {
             " basks in your mutagenic energy and changes!",
             " basks in the mutagenic energy from its kin and changes!",
             " basks in the mutagenic energy and changes!",
             "slime", "weird stuff", "rock"})
    {
        require_translated(key);
    }

    for (const char* key : {"shout", "yell", "scream", "meow", "yowl",
                            "caterwaul", "croak", "ribbit", "bellow",
                            "bark", "howl", "screech", "wail", "shriek",
                            "growl", "hiss", "sporulate"})
    {
        require_translated(key);
    }

    // Species and form verbs are translated at the display boundary. The
    // Chinese article helper must still avoid English articles.
    CHECK(species::shout_verb(SP_BARACHI, 2, false) == T_("bellow"));
    CHECK(species::shout_verb(SP_FELID, 0, true) == T_("hiss"));
    CHECK(species::shout_verb(SP_POLTERGEIST, 1, false) == T_("shriek"));
    const transformation saved_form = you.form;
    you.form = transformation::fungus;
    CHECK(you.shout_verb(false) == T_("sporulate"));
    CHECK(uppercase_first(you.shout_verb(false)) == T_("sporulate"));
    you.form = saved_form;
    CHECK(article_a("howl") == "howl");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: contextual movement phrases select grammar complements",
                 "[zh-translation][zh-helpers][movement-i18n]")
{
    using Row = std::tuple<const char*, move_phrase_context, const char*>;
    const auto row = GENERATE(table<const char*, move_phrase_context,
                                    const char*>({
        Row{"walk", move_phrase_context::enter_area, "走进"},
        Row{"fly", move_phrase_context::enter_area, "飞入"},
        Row{"roll", move_phrase_context::enter_area, "翻滚进入"},
        Row{"walk", move_phrase_context::through_obstacle, "步行穿过"},
        Row{"stride", move_phrase_context::through_obstacle, "大步穿过"},
        Row{"rampage", move_phrase_context::toward_target, "冲向"},
        Row{"blink", move_phrase_context::onto_actor, "闪烁到"},
        Row{"step", move_phrase_context::onto_surface, "迈上"},
        Row{"fly", move_phrase_context::over_terrain, "飞到"},
    }));

    REQUIRE(std::string(translated_move_phrase(std::get<0>(row),
                                                std::get<1>(row)))
            == std::get<2>(row));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: movement phrase full-sentence golden samples",
                 "[zh-translation][zh-helpers][movement-i18n]")
{
    const char* enter = translated_move_phrase(
        "walk", move_phrase_context::enter_area);
    REQUIRE(make_stringf(T_("Really %s into a travel-excluded area?"), enter)
            == "确定要走进旅行禁区吗？");

    const char* through = translated_move_phrase(
        "stride", move_phrase_context::through_obstacle);
    REQUIRE(make_stringf(T_("You %s carefully through the %s."), through,
                         T_("plants"))
            == "你小心翼翼地大步穿过植物。");

    const char* onto = translated_move_phrase(
        "step", move_phrase_context::onto_surface);
    REQUIRE(make_stringf(T_("Really %s onto that %s?"), onto, "警报陷阱")
            == "确定要迈上那个警报陷阱吗？");

    const char* over = translated_move_phrase(
        "fly", move_phrase_context::over_terrain);
    REQUIRE(make_stringf(
                T_("Are you sure you want to %s over %s while you are "
                   "losing your buoyancy?"), over, T_("lava"))
            == "你确定要飞到熔岩上方吗？你的浮力正在消失。");

    REQUIRE(make_stringf(T_("Really %s into that cloud of %s?"), enter,
                         "毒气")
            == "确定要走进那片毒气吗？");
    // The generic "that" prompt accepts both a quantified cloud phrase and
    // a trap basename; neither should acquire an extra Chinese classifier.
    REQUIRE(make_stringf(T_("Really %s into that %s?"), enter, "一团钙化尘云")
            == "确定要走进那边的一团钙化尘云吗？");
    REQUIRE(make_stringf(T_("Really %s into that %s?"), enter, "警报陷阱")
            == "确定要走进那边的警报陷阱吗？");
    const char* blink = translated_move_phrase(
        "blink", move_phrase_context::bare);
    REQUIRE(make_stringf(T_("You cannot %s away from %s!"), blink, "怪物")
            == "你不能通过闪烁远离怪物！");
    const char* hop = translated_move_phrase(
        "hop", move_phrase_context::bare);
    REQUIRE(make_stringf(T_("Are you sure you want to cancel this %s?"), hop)
            == "你确定要取消此次跳跃吗？");
    {
        EnTranslationFixture english;
        const char* enter_en = translated_move_phrase(
            "walk", move_phrase_context::enter_area);
        REQUIRE(make_stringf(T_("Really %s into that %s?"), enter_en,
                             "cloud of calcifying dust")
                == "Really walk into that cloud of calcifying dust?");
        REQUIRE(make_stringf(T_("Really %s into that %s?"), enter_en, "alarm trap")
                == "Really walk into that alarm trap?");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: terrain swap messages preserve every visibility branch",
                 "[zh-translation][terrain-swap]")
{
    using Row = std::tuple<dungeon_feature_type, const char*, const char*,
                           const char*, bool, bool, const char*>;
    const auto row = GENERATE(table<dungeon_feature_type, const char*,
                                    const char*, const char*, bool, bool,
                                    const char*>({
        Row{DNGN_FLOOR, "石梯", "", "", true, false,
            "石梯突然消失了！"},
        Row{DNGN_STONE_ARCH, "石梯", "你", "", true, false,
            "石梯突然从你旁边消失了！"},
        Row{DNGN_FLOOR, "石梯", "", "", false, true,
            "石梯突然出现了！"},
        Row{DNGN_ROCK_WALL, "石梯", "", "你", false, true,
            "石梯突然出现在你周围！"},
        Row{DNGN_FLOOR, "石梯", "", "", true, true, "石梯移动了！"},
        Row{DNGN_ESCAPE_HATCH_UP, "石梯", "你", "", true, true,
            "石梯从你上方移走了！"},
        Row{DNGN_ESCAPE_HATCH_DOWN, "石梯", "", "兽人", true, true,
            "石梯移到了兽人下方！"},
        Row{DNGN_STONE_ARCH, "石梯", "你", "兽人", true, true,
            "石梯从你旁边移到了兽人旁边！"},
    }));
    REQUIRE(format_feature_swap_message(
                std::get<1>(row), std::get<0>(row), std::get<2>(row),
                std::get<3>(row), std::get<4>(row), std::get<5>(row))
            == std::get<6>(row));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: fixed artefact appearances translate only for display",
                 "[zh-translation][artefact-appearance]")
{
    using Row = std::tuple<int, const char*, const char*, const char*>;
    const auto row = GENERATE(table<int, const char*, const char*, const char*>({
        Row{UNRAND_CEREBOV, "great serpentine sword", "蛇形巨剑",
            "塞雷波夫之剑"},
        Row{UNRAND_ASMODEUS, "ruby sceptre", "红宝石权杖",
            "阿斯摩蒂斯之权杖"},
        Row{UNRAND_DRAGONSKIN, "opalescent scaly cloak",
            "乳白色鳞片斗篷", "龙皮斗篷"},
        Row{UNRAND_FORCE_LANCE, "Force Lance", "力场骑枪", "力场骑枪"},
    }));

    item_def item;
    item.quantity = 1;
    const unique_item_status_type prior_status =
        get_unique_item_status(std::get<0>(row));
    REQUIRE(make_item_unrandart(item, std::get<0>(row)));
    unwinder restore_status([&item, prior_status]() {
        set_unique_item_status(item, prior_status);
    });
    item.flags &= ~ISFLAG_IDENTIFIED;

    REQUIRE(item.props[ARTEFACT_APPEAR_KEY].get_string()
            == std::get<1>(row));
    REQUIRE(get_artefact_name(item) == std::get<2>(row));

    item.flags |= ISFLAG_IDENTIFIED;
    REQUIRE(get_artefact_name(item) == std::get<3>(row));

    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    i18n_cache_clear();
    item.flags &= ~ISFLAG_IDENTIFIED;
    REQUIRE(get_artefact_name(item) == std::get<1>(row));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: fixed artefact appearance identity survives save roundtrip",
                 "[zh-translation][artefact-appearance][tags]")
{
    item_def item;
    item.quantity = 1;
    const unique_item_status_type prior_status =
        get_unique_item_status(UNRAND_CEREBOV);
    REQUIRE(make_item_unrandart(item, UNRAND_CEREBOV));
    unwinder restore_status([&item, prior_status]() {
        set_unique_item_status(item, prior_status);
    });
    item.flags &= ~ISFLAG_IDENTIFIED;
    item.pos = coord_def(-1, -1);

    vector<unsigned char> buffer;
    writer output(&buffer);
    marshallItem(output, item, true);

    reader input(buffer);
    input.setMinorVersion(TAG_MINOR_VERSION);
    item_def loaded;
    unmarshallItem(input, loaded);

    REQUIRE(loaded.unrand_idx == UNRAND_CEREBOV);
    REQUIRE(loaded.props[ARTEFACT_APPEAR_KEY].get_string()
            == "great serpentine sword");
    REQUIRE(get_artefact_name(loaded) == "蛇形巨剑");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: fixed artefact descriptions use canonical English keys",
                 "[zh-translation][artefact-description]")
{
    item_def item;
    item.quantity = 1;
    const unique_item_status_type prior_status =
        get_unique_item_status(UNRAND_CEREBOV);
    REQUIRE(make_item_unrandart(item, UNRAND_CEREBOV));
    unwinder restore_status([&item, prior_status]() {
        set_unique_item_status(item, prior_status);
    });
    item.flags |= ISFLAG_IDENTIFIED;

    REQUIRE(get_artefact_name(item) == "塞雷波夫之剑");
    REQUIRE(string(get_unrand_name_en(item)) == "sword of Cerebov");
    REQUIRE(getLongDescription(get_artefact_name(item)).empty());
    const string canonical = getLongDescription(get_unrand_name_en(item));
    REQUIRE_FALSE(canonical.empty());
    REQUIRE(get_item_description(item).find(trimmed_string(canonical))
            != string::npos);
}

TEST_CASE("Tier B2-c item names use their gameplay contexts",
          "[zh-translation][tier-b2c][item-name]")
{
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);

    if (zh)
    {
        CHECK(string(T_("Aim the phial where?")) == "要用洪水瓶瞄准哪里？");
        CHECK(string(C_("attack prompt action", "release a tremorstone"))
              == "释放震颤石");
    }

    const struct
    {
        object_class_type base;
        int subtype;
        const char *en;
        const char *zh;
    } items[] = {
        {OBJ_SCROLLS, SCR_VULNERABILITY, "scroll of vulnerability", "意志削弱卷轴"},
        {OBJ_JEWELLERY, AMU_NOTHING, "amulet of nothing", "空白项链"},
        {OBJ_JEWELLERY, RING_POSITIVE_ENERGY, "ring of positive energy", "正能量戒指"},
        {OBJ_WANDS, WAND_LIGHT, "wand of light", "强光魔杖"},
    };
    for (const auto &entry : items)
    {
        CAPTURE(entry.en, zh);
        item_def item;
        item.base_type = entry.base;
        item.sub_type = entry.subtype;
        item.quantity = 1;
        item.flags |= ISFLAG_IDENTIFIED;
        CHECK(item.name(DESC_DBNAME) == (zh ? entry.zh : entry.en));
    }

    const struct
    {
        int subtype;
        special_armour_type ego;
        const char *en;
        const char *zh;
        const char *terse_en;
        const char *terse_zh;
    } armour[] = {
        {ARM_ORB, SPARM_PYROMANIA, "orb of pyromania", "狂焰之宝珠", "Pyromania", "狂焰"},
        {ARM_ORB, SPARM_COMMAND, "orb of command", "统御之宝珠", "Command", "统御"},
        {ARM_HELMET, SPARM_LIGHT, "helmet of light", "光辉之头盔", "Light", "光辉"},
        {ARM_LEATHER_ARMOUR, SPARM_POSITIVE_ENERGY, "leather armour of positive energy",
         "正能量之皮甲", "rN+", "负能抗+"},
    };
    for (const auto &entry : armour)
    {
        CAPTURE(entry.en, zh);
        item_def item;
        item.base_type = OBJ_ARMOUR;
        item.sub_type = entry.subtype;
        item.brand = entry.ego;
        item.quantity = 1;
        item.flags |= ISFLAG_IDENTIFIED;
        CHECK(item.name(DESC_PLAIN).find(zh ? entry.zh : entry.en) != string::npos);
        CHECK(string(armour_ego_name(item, true)) == (zh ? entry.terse_zh : entry.terse_en));
    }

    CHECK(string(brand_type_name(SPWPN_VULNERABILITY, false))
          == (zh ? "意志削弱" : "vulnerability"));
    CHECK(string(brand_type_name(SPWPN_VULNERABILITY, true))
          == (zh ? "意志削弱" : "vuln"));
    CHECK(string(brand_type_adj(SPWPN_VULNERABILITY))
          == (zh ? "意志削弱" : "will-reducing"));
    CHECK(string(T_("nothing")) == (zh ? "虚无" : "nothing"));
    CHECK(string(T_("light")) == (zh ? "光亮" : "light"));
    CHECK(string(T_("Command")) == (zh ? "命令" : "Command"));
}

TEST_CASE("Tier B2-c Singing Sword names are translated after loading",
          "[zh-translation][tier-b2c][artefact-name][tags]")
{
    init_properties();
    item_def sword;
    sword.quantity = 1;
    const auto prior_status = get_unique_item_status(UNRAND_SINGING_SWORD);
    REQUIRE(make_item_unrandart(sword, UNRAND_SINGING_SWORD));
    unwinder restore_status([&]() { set_unique_item_status(sword, prior_status); });
    sword.flags |= ISFLAG_IDENTIFIED;
    sword.pos = coord_def(-1, -1);

    const struct { const char *en; const char *zh; } states[] = {
        {"Singing Sword", "歌唱之剑"},
        {"Sulking Sword", "赌气之剑"},
        {"Screaming Sword", "尖叫之剑"},
    };
    for (const auto &state : states)
    {
        CAPTURE(state.en);
        // Older saves contain the same raw English property values.
        set_artefact_name(sword, state.en);
        vector<unsigned char> buffer;
        writer output(&buffer);
        marshallItem(output, sword, true);

        reader input(buffer);
        input.setMinorVersion(TAG_MINOR_VERSION);
        item_def loaded;
        unmarshallItem(input, loaded);
        REQUIRE(loaded.unrand_idx == UNRAND_SINGING_SWORD);

        for (const lang_t language : {lang_t::ZH, lang_t::EN})
        {
            const bool zh = language == lang_t::ZH;
            TranslationFixture translation(language, zh ? "zh" : nullptr);
            const char *expected = zh ? state.zh : state.en;
            CHECK(get_artefact_name(loaded) == expected);
            CHECK(loaded.name(DESC_PLAIN).find(expected) != string::npos);
            CHECK(loaded.props[ARTEFACT_NAME_KEY].get_string() == state.en);
            CHECK(string(get_unrand_name_en(loaded)) == "Singing Sword");
        }
    }
}

TEST_CASE("Tier B2-c fixed artefact inscriptions keep their meaning",
          "[zh-translation][tier-b2c][artefact-name]")
{
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);
    const struct { int id; const char *en; const char *zh; } items[] = {
        {UNRAND_SLICK_SLIPPERS, "slick, slippery,", "滑溜，滑步，"},
        {UNRAND_THIEF, "Quiet", "安静"},
        {UNRAND_ZHOR, "*Englaciate", "*寒霜减速"},
        {UNRAND_MULE, "backblast,", "后坐力，"},
        {UNRAND_CHARLATANS_ORB, "orb Charlatan", "宝珠 诈术"},
        {UNRAND_KRYIAS, "PotionHeal*2", "药疗*2"},
    };
    for (const auto &entry : items)
    {
        CAPTURE(entry.en, zh);
        const auto prior_status = get_unique_item_status(entry.id);
        item_def item;
        item.quantity = 1;
        REQUIRE(make_item_unrandart(item, entry.id));
        unwinder restore_status([&]() { set_unique_item_status(item, prior_status); });
        item.flags |= ISFLAG_IDENTIFIED;
        CHECK(artefact_inscription(item).find(zh ? entry.zh : entry.en) != string::npos);
        if (entry.id == UNRAND_KRYIAS)
        {
            const string description = get_item_description(item);
            const string title = string(zh ? entry.zh : entry.en) + ":";
            CHECK(description.find(title) != string::npos);
            CHECK(description.find(zh ? "药水对其穿戴者的治疗效果翻倍。"
                                      : "Potions heal its wearer twice as much.") != string::npos);
        }
    }
    CHECK(string(T_("Quiet")) == (zh ? "低微" : "Quiet"));
    CHECK(string(T_("PotionHeal")) == (zh ? "药疗" : "PotionHeal"));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: gizmo recipe identity localizes without consuming RNG",
                 "[zh-translation][gizmo][rng]")
{
    rng::subgenerator scoped_rng(0x2900290029002900ULL,
                                 0x29c09c09c09c09c0ULL);
    const misc_string_recipe noun = selectMiscStringRecipe("gizmo_noun");
    const misc_string_recipe modifier =
        selectMiscStringRecipe("gizmo_modifier");
    const misc_string_recipe adjective =
        selectMiscStringRecipe("gizmo_adjective");
    REQUIRE_FALSE(noun.locator.empty());
    REQUIRE_FALSE(modifier.locator.empty());
    REQUIRE_FALSE(adjective.locator.empty());

    item_def item;
    item.base_type = OBJ_GIZMOS;
    item.quantity = 1;
    item.rnd = 1;
    item.props[ARTEFACT_NAME_KEY].get_string() =
        adjective.english + " " + noun.english;
    item.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        "v1|2|" + noun.locator + "|" + modifier.locator + "|"
        + adjective.locator + "|";

    const uint64_t before_state = rng::current_generator().get_state();
    const uint64_t before_count = rng::current_generator().get_count();
    const string zh = get_gizmo_name(item);
    REQUIRE_FALSE(zh.empty());
    REQUIRE(rng::current_generator().get_state() == before_state);
    REQUIRE(rng::current_generator().get_count() == before_count);

    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    const string en = get_gizmo_name(item);
    REQUIRE(en == item.props[ARTEFACT_NAME_KEY].get_string());
    REQUIRE(rng::current_generator().get_state() == before_state);
    REQUIRE(rng::current_generator().get_count() == before_count);

    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
    REQUIRE(get_gizmo_name(item) == zh);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: adjective gizmo styles join Chinese parts without spaces",
                 "[zh-translation][gizmo]")
{
    rng::subgenerator scoped_rng(0x2900290029002901ULL,
                                 0x29c09c09c09c09c1ULL);
    const misc_string_recipe noun = selectMiscStringRecipe("gizmo_noun");
    const misc_string_recipe modifier =
        selectMiscStringRecipe("gizmo_modifier");
    const misc_string_recipe adjective =
        selectMiscStringRecipe("gizmo_adjective");
    REQUIRE_FALSE(noun.locator.empty());
    REQUIRE_FALSE(modifier.locator.empty());
    REQUIRE_FALSE(adjective.locator.empty());

    const string zh_noun = materializeMiscStringRecipe(noun.locator, true);
    const string zh_mod = materializeMiscStringRecipe(modifier.locator, true);
    const string zh_adj =
        materializeMiscStringRecipe(adjective.locator, true);
    const string en_noun = materializeMiscStringRecipe(noun.locator, false);
    const string en_mod = materializeMiscStringRecipe(modifier.locator, false);
    const string en_adj =
        materializeMiscStringRecipe(adjective.locator, false);

    const struct
    {
        char style;
        string zh;
        string en;
    } cases[] = {
        { '2', zh_adj + zh_noun, en_adj + " " + en_noun },
        { '3', zh_mod + zh_adj + zh_noun, en_mod + en_adj + " " + en_noun },
        { '4', zh_adj + zh_mod + zh_noun, en_adj + " " + en_mod + en_noun },
    };

    for (const auto &c : cases)
    {
        CAPTURE(c.style);
        item_def item;
        item.base_type = OBJ_GIZMOS;
        item.quantity = 1;
        item.rnd = 1;
        // A distinct stored name proves both languages render the recipe.
        item.props[ARTEFACT_NAME_KEY].get_string() = "fallback gizmo";
        item.props[GIZMO_NAME_RECIPE_KEY].get_string() =
            string("v1|") + c.style + "|" + noun.locator + "|"
            + modifier.locator + "|" + adjective.locator + "|";

        Options.language = lang_t::ZH;
        Options.lang_name = "zh";
        const string zh = get_gizmo_name(item);
        REQUIRE(zh == c.zh);
        REQUIRE(zh.find(' ') == string::npos);

        Options.language = lang_t::EN;
        Options.lang_name = nullptr;
        REQUIRE(get_gizmo_name(item) == c.en);
        REQUIRE(c.en.find(' ') != string::npos);

        {
            // Chinese mode without Chinese TextDB inputs falls back to the
            // English components, which must keep their word separator.
            Options.language = lang_t::ZH;
            Options.lang_name = "zz-no-textdb";
            databaseSystemInit();
            unwinder restore_textdb([]()
            {
                Options.language = lang_t::ZH;
                Options.lang_name = "zh";
                databaseSystemInit();
            });
            REQUIRE(get_gizmo_name(item) == c.en);
        }
    }

    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: graffiti production preserves every root and display RNG",
                 "[zh-translation][graffiti][issue-66][rng]")
{
    array<bool, 15> seen{};
    size_t seen_count = 0;
    for (int attempt = 0; attempt < 4096; ++attempt)
    {
        const uint64_t state_seed = 0x6601000000000000ULL
                                    + static_cast<uint64_t>(attempt);
        const uint64_t sequence_seed = 0x6602000000000000ULL;
        misc_string_recipe recipe;
        {
            rng::subgenerator recipe_rng(state_seed, sequence_seed);
            recipe = selectMiscStringRecipe("any_graffiti");
        }
        REQUIRE_FALSE(recipe.locator.empty());
        REQUIRE_FALSE(recipe.english.empty());
        INFO("locator=" << recipe.locator);

        const string prefix = "v1:any_graffiti:";
        REQUIRE(starts_with(recipe.locator, prefix));
        const size_t comma = recipe.locator.find(',', prefix.size());
        const size_t root_ordinal = static_cast<size_t>(stoul(
            recipe.locator.substr(prefix.size(), comma - prefix.size())));
        REQUIRE(root_ordinal < seen.size());
        if (!seen[root_ordinal])
        {
            seen[root_ordinal] = true;
            ++seen_count;
        }

        string en_display;
        string zh_display;
        uint64_t en_state;
        uint64_t en_count;
        uint64_t zh_state;
        uint64_t zh_count;
        {
            rng::subgenerator display_rng(state_seed, sequence_seed);
            Options.language = lang_t::EN;
            Options.lang_name = nullptr;
            en_display = do_mon_name_replacements(
                maybe_pick_random_substring(getMiscString("any_graffiti")));
            en_state = rng::current_generator().get_state();
            en_count = rng::current_generator().get_count();
        }
        {
            rng::subgenerator display_rng(state_seed, sequence_seed);
            Options.language = lang_t::ZH;
            Options.lang_name = "zh";
            zh_display = do_mon_name_replacements(
                maybe_pick_random_substring(getMiscString("any_graffiti")));
            zh_state = rng::current_generator().get_state();
            zh_count = rng::current_generator().get_count();
        }
        INFO("english=" << en_display);
        INFO("chinese=" << zh_display);
        REQUIRE_FALSE(en_display.empty());
        REQUIRE_FALSE(zh_display.empty());
        REQUIRE(en_state == zh_state);
        REQUIRE(en_count == zh_count);
        REQUIRE(en_display.find('@') == string::npos);
        REQUIRE(zh_display.find('@') == string::npos);
        REQUIRE(en_display.find('[') == string::npos);
        REQUIRE(zh_display.find('[') == string::npos);
    }
    REQUIRE(seen_count == seen.size());
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: gizmo recipe survives save and old saves fail safely",
                 "[zh-translation][gizmo][tags][compat]")
{
    rng::subgenerator scoped_rng(0x29aa29aa29aa29aaULL,
                                 0x29bb29bb29bb29bbULL);
    const misc_string_recipe noun = selectMiscStringRecipe("gizmo_noun");
    const misc_string_recipe modifier =
        selectMiscStringRecipe("gizmo_modifier");
    REQUIRE_FALSE(noun.locator.empty());
    REQUIRE_FALSE(modifier.locator.empty());

    item_def item;
    item.base_type = OBJ_GIZMOS;
    item.quantity = 1;
    item.rnd = 1;
    item.pos = coord_def(-1, -1);
    item.props[ARTEFACT_NAME_KEY].get_string() =
        modifier.english + noun.english + " Mk.1";
    item.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        "v1|0|" + noun.locator + "|" + modifier.locator + "|-|Mk.1";

    vector<unsigned char> buffer;
    writer output(&buffer);
    marshallItem(output, item, true);
    reader input(buffer);
    input.setMinorVersion(TAG_MINOR_VERSION);
    item_def loaded;
    unmarshallItem(input, loaded);
    REQUIRE(loaded.props[GIZMO_NAME_RECIPE_KEY].get_string()
            == item.props[GIZMO_NAME_RECIPE_KEY].get_string());
    REQUIRE(get_gizmo_name(loaded) == get_gizmo_name(item));

    item_def legacy = item;
    legacy.props.erase(GIZMO_NAME_RECIPE_KEY);
    legacy.props[ARTEFACT_NAME_KEY].get_string() = "legacy locale name";
    REQUIRE(get_gizmo_name(legacy) == "legacy locale name");

    item_def corrupt = item;
    corrupt.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        "v1|0|v1:gizmo_noun:999999|bad|-|Mk.1";
    REQUIRE(get_gizmo_name(corrupt)
            == item.props[ARTEFACT_NAME_KEY].get_string());
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: announcing after legacy gizmo names preserves indices",
                 "[zh-translation][gizmo][compat]")
{
    unwind_var<player> restore_player(you);
    you = player();
    CrawlVector &names = you.props[COGLIN_GIZMO_NAMES_KEY].get_vector();
    CrawlVector &recipes = you.props[COGLIN_GIZMO_RECIPES_KEY].get_vector();
    names.push_back("legacy locale name");
    REQUIRE(recipes.empty());

    coglin_announce_gizmo_name();

    REQUIRE(names.size() == 2);
    REQUIRE(recipes.size() == names.size());
    REQUIRE(recipes[0].get_string().empty());
    REQUIRE_FALSE(recipes[1].get_string().empty());

    item_def legacy;
    legacy.base_type = OBJ_GIZMOS;
    legacy.quantity = 1;
    legacy.rnd = 1;
    legacy.props[ARTEFACT_NAME_KEY].get_string() = names[0].get_string();
    legacy.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        recipes[0].get_string();
    REQUIRE(get_gizmo_name(legacy) == "legacy locale name");

    item_def announced;
    announced.base_type = OBJ_GIZMOS;
    announced.quantity = 1;
    announced.rnd = 1;
    announced.props[ARTEFACT_NAME_KEY].get_string() = names[1].get_string();
    announced.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        recipes[1].get_string();
    REQUIRE_FALSE(get_gizmo_name(announced).empty());
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "en: terrain swap messages preserve legacy output",
                 "[zh-translation][terrain-swap]")
{
    using Row = std::tuple<dungeon_feature_type, const char*, const char*,
                           bool, bool, const char*>;
    const auto row = GENERATE(table<dungeon_feature_type, const char*,
                                    const char*, bool, bool, const char*>({
        Row{DNGN_FLOOR, "", "", true, false,
            "the stone staircase suddenly disappears!"},
        Row{DNGN_STONE_ARCH, "you", "", true, false,
            "the stone staircase suddenly disappears from beside you!"},
        Row{DNGN_FLOOR, "", "", false, true,
            "the stone staircase suddenly appears!"},
        Row{DNGN_ROCK_WALL, "", "you", false, true,
            "the stone staircase suddenly appears around you!"},
        Row{DNGN_FLOOR, "", "", true, true,
            "the stone staircase moves!"},
        Row{DNGN_ESCAPE_HATCH_UP, "you", "", true, true,
            "the stone staircase moves from above you!"},
        Row{DNGN_ESCAPE_HATCH_DOWN, "", "the orc", true, true,
            "the stone staircase moves to beneath the orc!"},
        Row{DNGN_STONE_ARCH, "you", "the orc", true, true,
            "the stone staircase moves from beside you to beside the orc!"},
    }));

    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    i18n_cache_clear();
    REQUIRE(format_feature_swap_message(
                "the stone staircase", std::get<0>(row), std::get<1>(row),
                std::get<2>(row), std::get<3>(row), std::get<4>(row))
            == std::get<5>(row));
    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
    i18n_cache_clear();
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: possible forced movement prompt golden samples",
                 "[zh-translation][zh-helpers][movement-i18n]")
{
    using Row = std::tuple<possible_forced_prompt_context, const char*,
                           const char*>;
    const auto row = GENERATE(table<possible_forced_prompt_context,
                                    const char*, const char*>({
        Row{possible_forced_prompt_context::cloud, "毒气",
            "这可能使你踉跄着退入那片毒气。要继续吗？"},
        Row{possible_forced_prompt_context::zot_trap, "",
            "这可能使你踉跄着退入佐特陷阱。要继续吗？"},
        Row{possible_forced_prompt_context::onto_trap, "警报陷阱",
            "这可能使你踉跄着退到那个警报陷阱上。要继续吗？"},
        Row{possible_forced_prompt_context::into_trap, "传送陷阱",
            "这可能使你踉跄着退入那个传送陷阱。要继续吗？"},
        Row{possible_forced_prompt_context::binding_sigil, "",
            "这可能使你踉跄着退到束缚符文上。要继续吗？"},
        Row{possible_forced_prompt_context::toxic_bog, "",
            "这可能使你踉跄着退入毒沼。要继续吗？"},
        Row{possible_forced_prompt_context::exclusion, "",
            "这可能使你踉跄着退入旅行禁区。要继续吗？"},
        Row{possible_forced_prompt_context::over_losing_buoyancy, "熔岩",
            "你的浮力正在消失；这可能使你踉跄着退到熔岩上方。要继续吗？"},
        Row{possible_forced_prompt_context::into_losing_buoyancy, "熔岩",
            "你的浮力正在消失；这可能使你踉跄着退入熔岩。要继续吗？"},
        Row{possible_forced_prompt_context::over_expiring_transformation, "深水",
            "你的变形即将结束；这可能使你踉跄着退到深水上方。要继续吗？"},
        Row{possible_forced_prompt_context::into_expiring_transformation, "熔岩",
            "你的变形即将结束；这可能使你踉跄着退入熔岩。要继续吗？"},
    }));
    REQUIRE(possible_forced_move_prompt(std::get<0>(row), std::get<1>(row))
            == std::get<2>(row));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "en: movement phrase helper preserves runtime verbs",
                 "[zh-translation][zh-helpers][movement-i18n]")
{
    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    i18n_cache_clear();

    const std::array<move_phrase_context,
                     static_cast<size_t>(move_phrase_context::num_contexts)>
        contexts = {{
            move_phrase_context::bare,
            move_phrase_context::enter_area,
            move_phrase_context::onto_surface,
            move_phrase_context::onto_actor,
            move_phrase_context::through_obstacle,
            move_phrase_context::toward_target,
            move_phrase_context::over_terrain,
        }};
    for (move_phrase_context context : contexts)
        REQUIRE(std::strcmp(translated_move_phrase("walk", context), "walk") == 0);

    REQUIRE(make_stringf(T_("Really %s into a travel-excluded area?"),
                         translated_move_phrase(
                             "walk", move_phrase_context::enter_area))
            == "Really walk into a travel-excluded area?");

    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
    i18n_cache_clear();
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "en: possible forced movement prompt templates are unchanged",
                 "[zh-translation][zh-helpers][movement-i18n]")
{
    using Row = std::tuple<possible_forced_prompt_context, const char*,
                           const char*>;
    const auto row = GENERATE(table<possible_forced_prompt_context,
                                    const char*, const char*>({
        Row{possible_forced_prompt_context::cloud, "poison gas", "This might make you stumble backwards into that cloud of poison gas. Continue?"},
        Row{possible_forced_prompt_context::zot_trap, "", "This might make you stumble backwards into the Zot trap. Continue?"},
        Row{possible_forced_prompt_context::onto_trap, "alarm trap", "This might make you stumble backwards onto that alarm trap. Continue?"},
        Row{possible_forced_prompt_context::into_trap, "teleport trap", "This might make you stumble backwards into that teleport trap. Continue?"},
        Row{possible_forced_prompt_context::binding_sigil, "", "This might make you stumble backwards onto a binding sigil. Continue?"},
        Row{possible_forced_prompt_context::toxic_bog, "", "This might make you stumble backwards into a toxic bog. Continue?"},
        Row{possible_forced_prompt_context::exclusion, "", "This might make you stumble backwards into a travel-excluded area. Continue?"},
        Row{possible_forced_prompt_context::over_losing_buoyancy, "lava", "This might make you stumble backwards over lava while you are losing your buoyancy. Continue?"},
        Row{possible_forced_prompt_context::into_losing_buoyancy, "lava", "This might make you stumble backwards into lava while you are losing your buoyancy. Continue?"},
        Row{possible_forced_prompt_context::over_expiring_transformation, "deep water", "This might make you stumble backwards over deep water while your transformation is expiring. Continue?"},
        Row{possible_forced_prompt_context::into_expiring_transformation, "lava", "This might make you stumble backwards into lava while your transformation is expiring. Continue?"},
    }));

    Options.language = lang_t::EN;
    Options.lang_name = nullptr;
    i18n_cache_clear();
    REQUIRE(possible_forced_move_prompt(std::get<0>(row), std::get<1>(row))
            == std::get<2>(row));
    Options.language = lang_t::ZH;
    Options.lang_name = "zh";
    i18n_cache_clear();
}

// -----------------------------------------------------------------------------
// 1) UNTRANSLATED rule
// -----------------------------------------------------------------------------
TEST_CASE_METHOD(ZhTranslationFixture,
                 "contextual monster plural arms are extracted",
                 "[zh-translation][message-overlay]")
{
    REQUIRE(string(C_("monster body part plural", "arms")) == "手臂");
    REQUIRE(string(C_("monster body part plural", "strata")) == "云层");
    REQUIRE(string(C_("structured actor possessive", "neutral singular"))
            == "其");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 66 semantic collision contexts stay distinct",
                 "[zh-translation][issue-66]")
{
    REQUIRE(std::string(jewellery_effect_name(AMU_WILDSHAPE, false))
            == "野性变形");
    REQUIRE(std::string(jewellery_effect_name(AMU_WILDSHAPE, true))
            == "变形");
    REQUIRE(std::string(jewellery_effect_name(AMU_CHEMISTRY, false))
            == "炼金术");
    REQUIRE(std::string(jewellery_effect_name(AMU_CHEMISTRY, true))
            == "炼金");

    REQUIRE(std::string(card_name(CARD_WILD_MAGIC)) == "狂野魔法");
    REQUIRE(std::string(C_("death cause terse", "wild magic"))
            == "野性魔法");
    REQUIRE(std::string(C_("death cause terse", "smitten by Beogh"))
            == "被比欧弗击中");
    REQUIRE(std::string(C_("death cause", "Smitten by Beogh"))
            == "被比欧弗击杀");
    REQUIRE(std::string(C_("shop name suffix", "Shop")) == "店铺");

    init_spell_descs();
    init_spell_name_cache();
    REQUIRE(std::string(spell_title(SPELL_STING)) == "毒刺");
    REQUIRE(std::string(spell_title(SPELL_METAL_SPLINTERS)) == "金属碎片");
    REQUIRE(std::string(spell_title(SPELL_IOOD)) == "毁灭法球");
    REQUIRE(std::string(spell_title(SPELL_SIGN_OF_RUIN)) == "破灭印记");
    REQUIRE(std::string(spell_title(SPELL_SUMMON_UNDEAD)) == "召唤亡灵");
    REQUIRE(ability_name(ABIL_KIKU_SIGN_OF_RUIN) == "破灭印记");
    // The status display remains a separately qualified lowercase lookup.
    REQUIRE(std::string(C_("status", "sign of ruin")) == "破灭印记");
    REQUIRE(species::name(SP_POLTERGEIST) == "骚灵");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: repeat exegesis separates display and description keys",
                 "[zh-translation][ability][lookup]")
{
    init_spell_descs();
    init_spell_name_cache();
    unwind_var<CrawlHashTable> restore_props(you.props);

    you.props.erase(EXEGESIS_SPELL);
    REQUIRE(ability_name(ABIL_SIF_MUNA_REPEAT_EXEGESIS, true)
            == "Repeat Exegesis");
    REQUIRE(ability_name(ABIL_SIF_MUNA_REPEAT_EXEGESIS, false)
            == T_("Repeat Exegesis"));

    you.props[EXEGESIS_SPELL] = static_cast<int>(SPELL_FIREBALL);
    REQUIRE(ability_name(ABIL_SIF_MUNA_REPEAT_EXEGESIS, true)
            == "Repeat Exegesis");
    const string display_spell = spell_title(SPELL_FIREBALL);
    REQUIRE(display_spell != spell_english_name(SPELL_FIREBALL));
    const string display_ability = ability_name(ABIL_SIF_MUNA_REPEAT_EXEGESIS);
    REQUIRE(display_ability.find(display_spell) != string::npos);
    REQUIRE(display_ability.find(spell_english_name(SPELL_FIREBALL))
            == string::npos);

    const string description = getLongDescription("Fireball spell");
    REQUIRE_FALSE(description.empty());
    REQUIRE(get_ability_desc(ABIL_SIF_MUNA_REPEAT_EXEGESIS, false)
            .find(description) == 0);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: contextual item names do not overwrite spell or global terms",
                 "[zh-translation][item-name][context]")
{
    init_properties();

    const auto make_identified_item = [](object_class_type base_type,
                                         int sub_type)
    {
        item_def item;
        item.base_type = base_type;
        item.sub_type = sub_type;
        item.quantity = 1;
        item.flags |= ISFLAG_IDENTIFIED;
        return item;
    };

    item_def infusion_robe = make_identified_item(OBJ_ARMOUR, ARM_ROBE);
    infusion_robe.brand = SPARM_INFUSION;
    REQUIRE(infusion_robe.name(DESC_PLAIN) == "+0 灌注之长袍");

    item_def invisibility_robe = make_identified_item(OBJ_ARMOUR, ARM_ROBE);
    invisibility_robe.brand = SPARM_INVISIBILITY;
    REQUIRE(invisibility_robe.name(DESC_PLAIN) == "+0 隐形之长袍");

    const item_def invisibility_potion =
        make_identified_item(OBJ_POTIONS, POT_INVISIBILITY);
    const item_def might_potion =
        make_identified_item(OBJ_POTIONS, POT_MIGHT);
    const item_def expedience_potion =
        make_identified_item(OBJ_POTIONS, POT_EXPEDIENCE);
    const item_def experience_potion =
        make_identified_item(OBJ_POTIONS, POT_EXPERIENCE);
    const item_def necromancy_book =
        make_identified_item(OBJ_BOOKS, BOOK_NECROMANCY);
    const item_def flight_ring =
        make_identified_item(OBJ_JEWELLERY, RING_FLIGHT);
    REQUIRE(invisibility_potion.name(DESC_PLAIN) == "隐形药水");
    REQUIRE(might_potion.name(DESC_PLAIN) == "力量药水");
    REQUIRE(expedience_potion.name(DESC_PLAIN) == "经捷药水");
    REQUIRE(experience_potion.name(DESC_PLAIN) == "经验药水");
    REQUIRE(necromancy_book.name(DESC_PLAIN) == "死灵术之书");
    REQUIRE(flight_ring.name(DESC_PLAIN) == "飞行戒指");

    REQUIRE(std::string(brand_type_name(SPWPN_DRAINING, false)) == "汲取");
    REQUIRE(std::string(brand_type_name(SPWPN_DRAINING, true)) == "汲取");
    REQUIRE(std::string(brand_type_adj(SPWPN_DRAINING)) == "汲取");
    REQUIRE(std::string(T_("drain")) == "汲取");
    REQUIRE(std::string(T_("draining")) == "负能量");

    init_spell_descs();
    init_spell_name_cache();
    REQUIRE(std::string(spell_title(SPELL_INFUSION)) == "灌注术");
    REQUIRE(std::string(spell_title(SPELL_FLY)) == "飞行术");
    REQUIRE(std::string(spell_title(SPELL_INVISIBILITY)) == "隐身术");
    REQUIRE(std::string(spell_title(SPELL_MIGHT)) == "强壮");
}

TEST_CASE_METHOD(EnTranslationFixture,
                 "en: contextual book name keeps the canonical display",
                 "[zh-translation][item-name][context]")
{
    init_properties();
    item_def book;
    book.base_type = OBJ_BOOKS;
    book.sub_type = BOOK_NECROMANCY;
    book.quantity = 1;
    book.flags |= ISFLAG_IDENTIFIED;

    REQUIRE(book.name(DESC_PLAIN) == "book of Necromancy");
}

TEST_CASE("Tier A armour egos use suffixes on compact names",
          "[zh-translation][tier-a][item-name]")
{
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    item_def armour;
    armour.base_type = OBJ_ARMOUR;
    armour.sub_type = ARM_LEATHER_ARMOUR;
    armour.quantity = 1;
    armour.flags |= ISFLAG_IDENTIFIED;
    armour.brand = SPARM_FIRE_RESISTANCE;
    CHECK(armour.name(DESC_PLAIN) == (zh ? "+0 火焰抗性之皮甲"
                                        : "+0 leather armour of fire resistance"));
    CHECK(armour.name(DESC_PLAIN, true) == (zh ? "+0 皮甲 {火抗+}"
                                              : "+0 leather armour {rF+}"));

    armour.brand = SPARM_RESISTANCE;
    CHECK(armour.name(DESC_PLAIN, true) == (zh ? "+0 皮甲 {冰抗+ 火抗+}"
                                              : "+0 leather armour {rC+ rF+}"));
    armour.brand = SPARM_RAGE;
    CHECK(armour.name(DESC_PLAIN, true) == (zh ? "+0 皮甲 {*狂怒}"
                                              : "+0 leather armour {*Rage}"));
    armour.brand = SPARM_NORMAL;
    CHECK(armour.name(DESC_PLAIN, true) == (zh ? "+0 皮甲" : "+0 leather armour"));
}

TEST_CASE_METHOD(ZhTranslationFixture, "Tier A weapon brands use their display contexts",
                 "[zh-translation][tier-a][item-name]")
{
    const struct
    {
        brand_type brand;
        const char* verbose;
        const char* terse;
        const char* adjective;
    } cases[] = {
        {SPWPN_FLAMING,       "烈焰",     "烈焰", "烈焰"},
        {SPWPN_FREEZING,      "寒霜",     "寒霜", "寒霜"},
        {SPWPN_HOLY_WRATH,    "神圣惩戒", "圣光", "圣光"},
        {SPWPN_ELECTROCUTION, "电击",     "电击", "雷电"},
        {SPWPN_SPEED,         "疾速",     "疾速", "疾速"},
        {SPWPN_ACID,          "酸蚀",     "酸蚀", "酸蚀"},
        {SPWPN_WEAKNESS,      "弱化",     "弱化", "弱化"},
    };
    for (const auto& entry : cases)
    {
        CAPTURE(entry.brand);
        CHECK(string(brand_type_name(entry.brand, false)) == entry.verbose);
        CHECK(string(brand_type_name(entry.brand, true)) == entry.terse);
        CHECK(string(brand_type_adj(entry.brand)) == entry.adjective);
        const string en_verbose = brand_type_name_en(entry.brand, false);
        const string en_terse = brand_type_name_en(entry.brand, true);
        ScopedLangEn english;
        CHECK(string(brand_type_name(entry.brand, false)) == en_verbose);
        CHECK(string(brand_type_name(entry.brand, true)) == en_terse);
    }
    CHECK(string(T_("flame")) == "火焰");
    CHECK(string(T_("freeze")) == "冰冻");
    CHECK(string(T_("fast")) == "快速");
    CHECK(string(T_("weak")) == "虚弱");
}

TEST_CASE_METHOD(ZhTranslationFixture, "Tier A labels render through item, god, and mutation displays",
                 "[zh-translation][tier-a]")
{
    init_properties();
    item_def ring;
    ring.base_type = OBJ_JEWELLERY;
    ring.sub_type = RING_WIZARDRY;
    ring.quantity = 1;
    ring.flags |= ISFLAG_IDENTIFIED;
    CHECK(ring.name(DESC_PLAIN) == "施法精研戒指");
    CHECK(string(jewellery_effect_name(RING_WIZARDRY, true)) == "施法精研");
    ring.sub_type = AMU_MANA_REGENERATION;
    CHECK(ring.name(DESC_PLAIN, true).find("法力再生") != string::npos);

    unwind_var<player> restore_player(you);
    you = player();
    CHECK(god_title(GOD_FEDHAS, SP_HUMAN, 0) == "行走的肥料");
    CHECK(god_title(GOD_DITHMENOS, SP_HUMAN, piety_breakpoint(4)) == "行走的午夜");
    CHECK(god_title(GOD_CHEIBRIADOS, SP_HUMAN, piety_breakpoint(5)) == "人类永世者");
    CHECK(string(mutation_name(MUT_POISON_RESISTANCE)) == "毒素抗性");
    CHECK(string(T_("poison resistance")) == "抗毒");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: mouse-only partial pickup tooltip has no unbound key slot",
                 "[zh-translation][tiles][tooltip]")
{
    string partial_tip =
        T_("\n[Ctrl + L-Click] Partial pick up (%)");
    insert_commands(partial_tip, { CMD_PICKUP_QUANTITY });
    REQUIRE(partial_tip == "\n[Ctrl + 左键] 部分拾取");
    REQUIRE(partial_tip.find("NULL") == string::npos);
    REQUIRE(partial_tip.find('%') == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "guidance: throw hints reselect items without promising quiver replay",
                 "[zh-translation][guidance-rereview][hints][keybindings]")
{
    init_properties();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<hints_state> restore_hints(Hints);
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));
    for (int slot = 0; slot < 2; ++slot)
    {
        item_def &item = you.inv[slot];
        item.base_type = OBJ_MISSILES;
        item.sub_type = slot == 0 ? MI_STONE : MI_BOOMERANG;
        item.quantity = 5;
        item.rnd = 1;
        item.slot = 'a' + slot;
        item.link = slot;
        item.pos = ITEM_IN_INVENTORY;
    }
    REQUIRE(you.quiver_action.set_from_slot(0));
    REQUIRE(you.quiver_action.item_is_quivered(0));
    const int fire_key = command_to_key(CMD_FIRE);
    const int selection_key = command_to_key(CMD_FIRE_ITEM_NO_QUIVER);
    REQUIRE(fire_key != selection_key);
    unwinder restore_bindings([=]() {
        bind_command_to_key(CMD_FIRE, fire_key);
        bind_command_to_key(CMD_FIRE_ITEM_NO_QUIVER, selection_key);
    });
    for (bool rebound : {false, true})
    {
        bind_command_to_key(CMD_FIRE, rebound ? selection_key : fire_key);
        bind_command_to_key(CMD_FIRE_ITEM_NO_QUIVER,
                            rebound ? fire_key : selection_key);
        REQUIRE(name_to_command("CMD_FIRE_ITEM_NO_QUIVER")
                == CMD_FIRE_ITEM_NO_QUIVER);
        CHECK(context_for_command(CMD_FIRE_ITEM_NO_QUIVER) == KMC_DEFAULT);
        CHECK(key_to_command(command_to_key(CMD_FIRE_ITEM_NO_QUIVER), KMC_DEFAULT)
              == CMD_FIRE_ITEM_NO_QUIVER);
        CHECK(key_to_command(command_to_key(CMD_FIRE), KMC_DEFAULT) == CMD_FIRE);
        const string selection = command_to_string(CMD_FIRE_ITEM_NO_QUIVER);
        const string old_repeat = command_to_string(CMD_FIRE) + "f";
        for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            for (bool in_pack : {true, false})
            {
                item_def item = you.inv[1];
                if (!in_pack)
                {
                    item.slot = 0;
                    item.link = NON_ITEM;
                    item.pos = you.pos();
                }
                const string text = hints_describe_item(item);
                CHECK(text.find("<w>" + selection + "</w>") != string::npos);
                CHECK(text.find("<w>" + old_repeat + "</w>") == string::npos);
                CHECK(text.find(language == lang_t::ZH
                    ? "重新打开物品菜单" : "reopen the item menu") != string::npos);
                CHECK(text.find("$cmd[") == string::npos);
                CHECK(text.find("$1") == string::npos);
                if (in_pack)
                    CHECK(text.find("<w>b</w>") != string::npos);
                else
                    CHECK(text.find(language == lang_t::ZH
                        ? "先拾取此物品" : "first pick up the item") != string::npos);
                CHECK(you.quiver_action.item_is_quivered(0));
                CHECK_FALSE(you.quiver_action.item_is_quivered(1));
            }

            // The shared spell-target path still teaches its spell repeat;
            // the item-selection hint must not change that consumer.
            you.spells[0] = SPELL_MAGIC_DART;
            you.spell_no = 1;
            const string spell_hint = hints_memorise_info();
            const string spell_repeat = command_to_string(CMD_CAST_SPELL) + "ap";
            CHECK(spell_hint.find("<w>" + spell_repeat + "</w>") != string::npos);
            CHECK(spell_hint.find(language == lang_t::ZH
                ? "重新打开物品菜单" : "reopen the item menu") == string::npos);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "guidance: exclusion hints use targeting bindings rather than map bindings",
                 "[zh-translation][guidance-rereview][hints][keybindings]")
{
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<hints_state> restore_hints(Hints);
    you = player();
    you.species = SP_HUMAN;
    Hints.hints_explored = false;
    monster_info monster(MONS_OGRE);
    monster.attitude = ATT_HOSTILE;
    monster.threat = MTHRT_TOUGH;
    monster.mb.set(MB_UNAWARE);
    const command_type commands[] = {
        CMD_TARGET_EXCLUDE, CMD_TARGET_DESCRIBE,
        CMD_MAP_EXCLUDE_AREA, CMD_MAP_CLEAR_EXCLUDES,
        CMD_LOOK_AROUND, CMD_DISPLAY_MAP,
    };
    vector<std::pair<command_type, int>> bindings;
    for (command_type command : commands)
        bindings.emplace_back(command, command_to_key(command));
    unwinder restore_bindings([&bindings]() {
        for (const auto &binding : bindings)
            bind_command_to_key(binding.first, binding.second);
    });
    for (bool rebound : {false, true})
    {
        for (size_t i = 0; i < bindings.size(); i += 2)
        {
            bind_command_to_key(bindings[i].first,
                                bindings[i + (rebound ? 1 : 0)].second);
            bind_command_to_key(bindings[i + 1].first,
                                bindings[i + (rebound ? 0 : 1)].second);
        }
        REQUIRE(context_for_command(CMD_TARGET_EXCLUDE) == KMC_TARGETING);
        REQUIRE(context_for_command(CMD_MAP_EXCLUDE_AREA) == KMC_LEVELMAP);
        CHECK(key_to_command(command_to_key(CMD_TARGET_EXCLUDE), KMC_TARGETING)
              == CMD_TARGET_EXCLUDE);
        CHECK(key_to_command(command_to_key(CMD_MAP_EXCLUDE_AREA), KMC_LEVELMAP)
              == CMD_MAP_EXCLUDE_AREA);
        for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            const string text = hints_describe_monster(monster, false);
            CHECK(text.find("<w>" + command_to_string(CMD_LOOK_AROUND) + "</w>")
                  != string::npos);
            CHECK(text.find("<w>" + command_to_string(CMD_TARGET_EXCLUDE) + "</w>")
                  != string::npos);
            if (rebound)
            {
                CHECK(text.find("<w>" + command_to_string(CMD_MAP_EXCLUDE_AREA)
                                + "</w>") == string::npos);
            }
            CHECK(text.find("$cmd[") == string::npos);
            CHECK(text.find(language == lang_t::ZH
                ? "禁区" : "excluded") != string::npos);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "guidance: real tutorial output retains actions after platform filtering",
                 "[zh-translation][guidance-rereview][tutorial][keybindings]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
#ifdef USE_TILE_LOCAL
    unwind_var<bool> headless(crawl_state.tiles_disabled, true);
#endif
    struct row
    {
        const char *key;
        command_type command;
        const char *english_action;
        const char *chinese_action;
    };
    const row rows[] = {
        {"tutorial2 resting", CMD_REST, "heal by resting", "休息以恢复"},
        {"tutorial3 amulet", CMD_EQUIP, "Jewellery is put on", "即可佩戴"},
        {"tutorial3 artefact_armour", CMD_EQUIP,
         "Try equipping this cloak", "来装备这件披风"},
        {"tutorial3 autoexplore_reminder", CMD_EXPLORE,
         "explore the level automatically", "来自动探索本楼层"},
        {"tutorial3 potion", CMD_QUAFF, "quaff this potion", "来饮用这瓶药水"},
        {"tutorial3 scroll_noautopickup", CMD_PICKUP,
         "this scroll now", "来拾取它"},
        {"tutorial3 wand_fire", CMD_EVOKE, "evoke a wand", "来使用魔杖"},
        {"tutorial4 meph_reminder", CMD_MEMORISE_SPELL,
         "memorise your newly-available spell", "记忆新获得的法术"},
        {"tutorial4 ring_power", CMD_EQUIP, "Put on this ring", "戴上这枚戒指"},
        {"tutorial5 berserk", CMD_USE_ABILITY,
         "use Trog's Berserk power", "使用特洛格赐予你的狂暴能力"},
    };
    for (const auto &entry : rows)
    {
        const int original = command_to_key(entry.command);
        const command_type alternate = CMD_DISPLAY_CHARACTER_STATUS;
        const int alternate_key = command_to_key(alternate);
        REQUIRE(original != alternate_key);
        unwinder restore_bindings([=]() {
            bind_command_to_key(entry.command, original);
            bind_command_to_key(alternate, alternate_key);
        });
        for (bool rebound : {false, true})
        {
            bind_command_to_key(entry.command, rebound ? alternate_key : original);
            bind_command_to_key(alternate, rebound ? original : alternate_key);
            for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
            {
                TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
                const string raw = getHintString(entry.key);
                REQUIRE(raw.find("<localtiles>") != string::npos);
                msgwin_temporary_mode temporary;
                unwinder clear_messages([]() { msgwin_clear_temporary(); });
                msg::tee observed;
                tutorial_msg(entry.key);
                const string text = observed.get_store();
                INFO(entry.key << " rebound=" << rebound);
                CHECK(text.find(language == lang_t::ZH
                    ? entry.chinese_action : entry.english_action) != string::npos);
                CHECK(text.find("[" + command_to_string(entry.command) + "]")
                      != string::npos);
                CHECK(text.find("$cmd[") == string::npos);
                CHECK(text.find("<input>") == string::npos);
                CHECK(text.find("<localtiles>") == string::npos);
#ifndef USE_TILE_LOCAL
                CHECK(text.find("mouseclick") == string::npos);
                CHECK(text.find("点击") == string::npos);
#endif
                CHECK(key_to_command(command_to_key(entry.command), KMC_DEFAULT)
                      == entry.command);
            }
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: artefact text uses canonical skill terminology",
                 "[zh-translation][artefact][skill-name]")
{
    REQUIRE(std::string(T_("Evocations")) == "魔力释放");
    REQUIRE(std::string(T_("You are briefly shielded after casting or "
                           "invoking."))
            == "你施法或使用祈神能力后会短暂获得护盾。");
    REQUIRE(std::string(T_("Invo=14 Evo=0"))
            == "祈神=14 魔力释放=0");
    REQUIRE(std::string(T_("Invo=14")) == "祈神=14");
    REQUIRE(std::string(T_("Evo=0")) == "魔力释放=0");
    REQUIRE(std::string(T_("It sets your Invocations skill to 14."))
            == "将你的祈神技能设为14。");
    REQUIRE(std::string(T_("It sets your Evocations skill to 0."))
            == "将你的魔力释放技能设为0。");
    REQUIRE(std::string(T_("It can be activated via the 'a'bility menu to "
                           "radiate toxic energy, with effectiveness "
                           "depending on Evocations skill."))
            == "可以通过能力菜单激活，释放毒素能量，其效果取决于"
               "魔力释放技能。");
    REQUIRE(std::string(T_("It occasionally summons a dragon when using "
                           "Invocations with hostile monsters in sight. "
                           "Chance is 10% + twice the piety cost of the "
                           "ability used."))
            == "视野内有敌对怪物时使用祈神能力，偶尔会召唤一条龙。"
               "触发几率为10% + 所使用能力的虔诚消耗的两倍。");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Issue 66 status lights use full labels",
                 "[zh-translation][issue-66][status]")
{
    REQUIRE(std::string(C_("status", "Flooded")) == "淹水");
    REQUIRE(std::string(C_("status", "Rev")) == "暖机");
    REQUIRE(std::string(C_("status", "Slow")) == "减速");
    REQUIRE(std::string(C_("status", "Water")) == "水域");
    REQUIRE(std::string(C_("status", "Drain")) == "衰竭");
    REQUIRE(std::string(C_("status", "Might")) == "强效");
    REQUIRE(std::string(C_("status", "Invis")) == "隐形");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: potion status info keeps one root per effect",
                 "[zh-translation][status][potion-status]")
{
    init_duration_index();
    unwind_var<player> restore_player(you);
    you = player();

    // Ambrosia: light, short label and @ long description all use 神食, the
    // same root as the potion name (神食药水).
    you.duration[DUR_AMBROSIA] = 10;
    status_info ambrosia;
    REQUIRE(fill_status_info(DUR_AMBROSIA, ambrosia));
    CHECK(ambrosia.light_text == "神食");
    CHECK(ambrosia.short_text == "神食酣醉");
    CHECK(ambrosia.long_text == "你正在神食的作用下再生。");

    // Confused: the three display surfaces share the established 混乱 root.
    you.duration[DUR_CONF] = 10;
    status_info confused;
    REQUIRE(fill_status_info(DUR_CONF, confused));
    CHECK(confused.light_text == "混乱");
    CHECK(confused.short_text == "混乱");
    CHECK(confused.long_text == "你处于混乱状态。");

    // Enlightened: the @ long description uses the 启迪 effect root from the
    // same status entry and the potion name, not the epiphany prose.
    you.duration[DUR_ENLIGHTENED] = 10;
    status_info enlightened;
    REQUIRE(fill_status_info(DUR_ENLIGHTENED, enlightened));
    CHECK(enlightened.light_text == "意志+");
    CHECK(enlightened.short_text == "启迪");
    CHECK(enlightened.long_text == "你处于启迪状态。（意志+）");
}

TEST_CASE("UNTRANSLATED rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, std::string, bool>;
    auto row = GENERATE(table<std::string, std::string, bool>({
        // positives: T_ fallback returns the English key unchanged.
        Row{"You hit %s.",   "You hit %s.",   true},
        Row{"Choose weapon", "Choose weapon", true},
        Row{"plain",         "plain",         true},
        Row{"BIG LETTERS",   "BIG LETTERS",   true},
        Row{"hit it",        "hit it",        true},
        // negatives: actual translation (text != key).
        Row{"命中。",        "You hit %s.",   false},
        Row{"选择武器。",    "Choose weapon", false},
        // numbers-only key not flagged (ASCII letters required).
        Row{"123",           "123",           false},
        // empty text/key.
        Row{"",              "",              false},
        // text == key but key has no letters.
        Row{"()",            "()",            false},
    }));
    const std::string& text = std::get<0>(row);
    const std::string& key  = std::get<1>(row);
    const bool expect_issue = std::get<2>(row);
    INFO("text=\"" << text << "\" key=\"" << key << "\"");
    REQUIRE(rule_untranslated(text, key) == expect_issue);
}

// -----------------------------------------------------------------------------
// 2) MIXED_CN_EN rule
// -----------------------------------------------------------------------------
TEST_CASE("MIXED_CN_EN rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // positives — Chinese with non-whitelisted Latin run >= 3.
        Row{"你 hit it now。",            true},
        Row{"你好，Butterfly！",          true},
        Row{"这是 random text 示例。",     true},
        Row{"我用了 Holy Pleasure 之刃。", true},
        Row{"其名为 Example。",          true},
        // negatives — pure Chinese, or Chinese+whitelisted tag.
        Row{"你命中了它。",               false},
        Row{"他装备 rF+ 的护甲。",          false},   // "rF" 2-char whitelist
        Row{"AC 加 1。",                  false},
        Row{"Trog 暴怒了。",              false},
        Row{"你获得了 Slay +1 增益。",    false},
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("text=\"" << text << "\"");
    REQUIRE(rule_mixed_cn_en(text) == expect_issue);
}

TEST_CASE("MIXED_CN_EN exact command technical literals",
          "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // Exact technical literals required by command descriptions.
        Row{"写入 morgue 目录。",                         false},
        Row{"运行 CMD_EXPLORE 命令。",                   false},
        Row{"将 explore_auto_rest 视为 false。",         false},
        Row{"读取 explore_auto_rest_status 配置。",      false},
        // Legal command templates are syntax, not display-language leaks.
        Row{"按 $cmd[CMD_REPLAY_MESSAGES] 查看消息。",    false},
        Row{"按 $cmd[CMD_0_A] 查看消息。",              false},
        Row{"按 $cmd[CMD_EXPLORE]$cmd[CMD_WAIT] 自动探索。", false},
        Row{"按 $cmd[CMD_LEFT]$cmd[CMD_WAIT]$cmd[CMD_RIGHT] 移动。", false},
        Row{"按 CMD 查看命令。",                        false},
        // File names and Lua member calls are non-display technical syntax.
        Row{"请查阅 options_guide.txt 文件。",           false},
        Row{"第{{ return you.experience_level() }}级。", false},
        Row{"第{{you.experience_level()}}{{you.experience_level()}}级。", false},
        // Minimal mutations must not inherit the exception.
        Row{"写入 morgues 目录。",                        true},
        Row{"运行 CMD_EXPLORES 命令。",                  true},
        Row{"将 explore_auto_resting 视为 false。",      true},
        Row{"读取 explore_auto_rest_statuses 配置。",    true},
        Row{"将 falsey 视为 false。",                    true},
        Row{"将 true 视为 false。",                      true},
        // Compound identifiers are classified whole and case-sensitively.
        Row{"运行 cmd_explore 命令。",                   true},
        Row{"运行 Cmd_Explore 命令。",                   true},
        Row{"运行 X_CMD_EXPLORE 命令。",                 true},
        Row{"运行 CMD_EXPLORE_X 命令。",                 true},
        Row{"运行 _CMD_EXPLORE 命令。",                  true},
        Row{"运行 CMD_EXPLORE_ 命令。",                  true},
        Row{"运行 1CMD_EXPLORE 命令。",                  true},
        Row{"运行 CMD_EXPLORE1 命令。",                  true},
        Row{"按 $cmd[cmd_explore] 自动探索。",           true},
        Row{"按 $cmd[CMD_explore] 自动探索。",           true},
        Row{"按 $cmd[CMD_EXPLORe] 自动探索。",           true},
        Row{"按 $cmd[] 自动探索。",                      true},
        Row{"按 $cmd[CMD_] 自动探索。",                  true},
        Row{"按 $cmd[CMD_REPLAY_MESSAGES 查看消息。",    true},
        Row{"按 $cmd[CMD_EXPLORE-A] 自动探索。",         true},
        Row{"按 $cmd[CMD_EXPLORE]tail 自动探索。",       true},
        Row{"按 $cmd[CMD_EXPLORE]1 自动探索。",          true},
        Row{"按 $cmd[CMD_EXPLORE]_ 自动探索。",          true},
        Row{"按 $cmd[CMD_EXPLORE]$ 自动探索。",          true},
        Row{"按 $cmd[CMD_EXPLORE]$cmd[CMD_WAIT 自动探索。", true},
        Row{"按 $cmd[CMD_EXPLORE]$cmd[cmd_wait] 自动探索。", true},
        Row{"按 cmd[CMD_EXPLORE] 自动探索。",            true},
        Row{"按 $CMD[CMD_EXPLORE] 自动探索。",           true},
        Row{"按 $Cmd[CMD_EXPLORE] 自动探索。",           true},
        Row{"按 $cmd [CMD_EXPLORE] 自动探索。",          true},
        Row{"按 $cmd.[CMD_EXPLORE] 自动探索。",          true},
        Row{"按 $cmd\n[CMD_EXPLORE] 自动探索。",         true},
        Row{"按 $cmd\r[CMD_EXPLORE] 自动探索。",         true},
        Row{"按 $cmd\v[CMD_EXPLORE] 自动探索。",         true},
        Row{"按 $cmd(CMD_EXPLORE) 自动探索。",           true},
        Row{"按 $cmd{CMD_EXPLORE} 自动探索。",           true},
        Row{"按 $cmd",                                 true},
        Row{"按 $$cmd[CMD_EXPLORE] 自动探索。",          true},
        Row{"按 x$cmd[CMD_EXPLORE] 自动探索。",          true},
        Row{"按 1$cmd[CMD_EXPLORE] 自动探索。",          true},
        Row{"按 _$cmd[CMD_EXPLORE] 自动探索。",          true},
        Row{"这是 options_guide 示例。",                 true},
        Row{"这是 you.experience_level 示例。",          true},
        Row{"第{{ return other.experience_level() }}级。", true},
        Row{"第{{ return you.other() }}级。",            true},
        Row{"第{{ return experience_level() }}级。",     true},
        Row{"第{{ return you..experience_level() }}级。", true},
        Row{"第{{ return .you.experience_level() }}级。", true},
        Row{"第{{ return xyou.experience_level() }}级。", true},
        Row{"第{{ return 1you.experience_level() }}级。", true},
        Row{"第{{ return _you.experience_level() }}级。", true},
        Row{"第{{ return you.experience_level().x }}级。", true},
        Row{"第{{ return you.experience_level()x }}级。", true},
        Row{"第{{ return you.experience_level()1 }}级。", true},
        Row{"第{{ return you.experience_level()_ }}级。", true},
        Row{"第{{ return you.experience_level( }}级。",  true},
        Row{"第{{ return you.experience_level }}级。",   true},
        Row{"第{{ return you.experience_level () }}级。", true},
        Row{"第{{ return you.experience_level( ) }}级。", true},
        Row{"第{{ return you.experience_level(value) }}级。", true},
        Row{"第{{ return you.experience_level( }}级{{ ) }}。", true},
        Row{"第{{ return you. }}级{{ experience_level() }}。", true},
        Row{"第{{ return {{ you.experience_level() }} }}级。", true},
        Row{"第{{ return you.experience_level() }级。", true},
        Row{"第{ return you.experience_level() }}级。", true},
        Row{"第}} {{ return you.experience_level() }}级。", true},
        Row{"第{{ return you.experience_level() }} }}级。", true},
        Row{"第{{ return you.experience_level() }} {{级。", true},
        Row{"这是 ordinary_english_leak 示例。",          true},
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("text=\"" << text << "\"");
    REQUIRE(rule_mixed_cn_en(text) == expect_issue);
}

TEST_CASE("MIXED_CN_EN command template chains are linear and fail closed",
          "[zh-translation][zh-helpers]")
{
    constexpr size_t chain_length = 256;
    std::string chain = "按 ";
    for (size_t i = 0; i < chain_length; ++i)
        chain += "$cmd[CMD_WAIT]";

    SECTION("complete long chain")
    {
        REQUIRE_FALSE(rule_mixed_cn_en(chain + " 自动探索。"));
    }
    SECTION("isolated dollar after long chain")
    {
        REQUIRE(rule_mixed_cn_en(chain + "$ 自动探索。"));
    }
    SECTION("malformed template after long chain")
    {
        REQUIRE(rule_mixed_cn_en(chain + "$cmd[CMD_WAIT 自动探索。"));
    }
}

TEST_CASE("MIXED_CN_EN exact hint item templates and technical literals",
          "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // Exact item templates are TextDB protocol, including multiword keys.
        Row{"你捡到了 $item[gold]。",                  false},
        Row{"你捡到了 $item[jewellery]。",            false},
        Row{"你捡到了 $item[potion]。",               false},
        Row{"你捡到了 $item[scroll]。",               false},
        Row{"你捡到了 $item[magical staff]。",        false},
        Row{"你捡到了 $item[wand]。",                 false},
        Row{"你捡到了 $item[gold]$item[magical staff]。", false},
        // Exact Hints literals are display-preserved technical values.
        Row{"请查阅 <w>docs/</w> 目录。",              false},
        Row{"请查阅 <w>docs</w> 目录。",               false},
        Row{"设置 <w>auto_exclude</w> 选项。",         false},
        Row{"按 <w>Shift-right-click</w> 查看。",      false},
        Row{"按 <w>shift-numpad-5</w> 休息。",         false},
        Row{"按 <w>Shift-numpad 5</w> 休息。",         false},
        Row{"请访问 http://crawl.develz.org/。",       false},

        // Item protocol mutations fail closed.
        Row{"你捡到了 $item[]。",                      true},
        Row{"你捡到了 $Item[gold]。",                  true},
        Row{"你捡到了 $item[Gold]。",                  true},
        Row{"你捡到了 $item[gold。",                   true},
        Row{"你捡到了 $item[gold]tail。",              true},
        Row{"你捡到了 $items[gold]。",                 true},
        Row{"你捡到了 item[gold]。",                   true},
        Row{"你捡到了 $item [gold]。",                 true},
        Row{"你捡到了 $$item[gold]。",                 true},
        Row{"你捡到了 x$item[gold]。",                 true},
        Row{"你捡到了 $item[ magical staff]。",       true},
        Row{"你捡到了 $item[magical staff ]。",       true},
        Row{"你捡到了 $item[magical  staff]。",       true},
        Row{"你捡到了 $item[magical\tstaff]。",       true},
        Row{"你捡到了 $item[magic_staff]。",           true},
        Row{"你捡到了 $item[magic-staff]。",           true},
        Row{"你捡到了 $item[wand2]。",                 true},
        Row{"你捡到了 $item[gold]$。",                 true},
        Row{"你捡到了 $item[gold]$item[wand。",       true},
        Row{"你捡到了 $item[gold]$Item[wand]。",       true},

        // Literal near-matches must not inherit the narrow exceptions.
        Row{"请查阅 <w>Docs/</w> 目录。",              true},
        Row{"请查阅 <w>Docs</w> 目录。",               true},
        Row{"请查阅 <w>doc</w> 目录。",                true},
        Row{"请查阅 <w>docs2</w> 目录。",              true},
        Row{"请查阅 <w>docs2/</w> 目录。",             true},
        Row{"请查阅 <w>docs_guide</w> 目录。",         true},
        Row{"请查阅 <w>docs/guide</w> 目录。",         true},
        Row{"请查阅 <w>docs//</w> 目录。",             true},
        Row{"设置 <w>Auto_exclude</w> 选项。",         true},
        Row{"设置 <w>auto_excludes</w> 选项。",        true},
        Row{"设置 <w>auto-exclude</w> 选项。",         true},
        Row{"设置 <w>auto_exclude/path</w> 选项。",    true},
        Row{"按 <w>shift-right-click</w> 查看。",      true},
        Row{"按 <w>Shift-right-click2</w> 查看。",     true},
        Row{"按 <w>Shift-numpad-5</w> 休息。",         true},
        Row{"按 <w>Shift-numpad 50</w> 休息。",        true},
        Row{"按 <w>Shift-numpad 5/path</w> 休息。",    true},
        Row{"按 <w>shift-numpad-50</w> 休息。",        true},
        Row{"按 <w>shift-numpad-5/path</w> 休息。",    true},
        Row{"请访问 https://crawl.develz.org/。",      true},
        Row{"请访问 http://crawl.develz.org。",        true},
        Row{"请访问 http://crawl.develz.com/。",       true},
        Row{"请访问 http://crawl.develz.org/docs。",   true},
        Row{"请访问 http://crawl.develz.org/?lang=zh。", true},
        Row{"请访问 xhttp://crawl.develz.org/。",      true},
        // The new protocol and literals must not mask normal English leaks.
        Row{"这是 ordinary English leak 示例。",       true},
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("text=\"" << text << "\"");
    REQUIRE(rule_mixed_cn_en(text) == expect_issue);
}

TEST_CASE("MIXED_CN_EN item template chains are linear and fail closed",
          "[zh-translation][zh-helpers]")
{
    constexpr size_t chain_length = 256;
    std::string chain = "你捡到了 ";
    for (size_t i = 0; i < chain_length; ++i)
        chain += "$item[magical staff]";

    SECTION("complete long chain")
    {
        REQUIRE_FALSE(rule_mixed_cn_en(chain + "。"));
    }
    SECTION("isolated dollar after long chain")
    {
        REQUIRE(rule_mixed_cn_en(chain + "$。"));
    }
    SECTION("malformed template after long chain")
    {
        REQUIRE(rule_mixed_cn_en(chain + "$item[wand。"));
    }
}

TEST_CASE("MIXED_CN_EN sample is centred on the offending token",
          "[zh-translation][zh-helpers]")
{
    std::string text;
    for (int i = 0; i < 40; ++i)
        text += "前";
    text += "中文前缀 Butterfly 中文后缀";
    const auto issues = scan_text(text, "sample key", "test");
    const auto found = std::find_if(issues.begin(), issues.end(),
        [](const ZhIssue& issue)
        {
            return issue.kind == ZhIssue::MIXED_CN_EN;
        });
    REQUIRE(found != issues.end());
    CHECK(found->sample.find("Butterfly") != std::string::npos);
}

TEST_CASE("TextDB template masking preserves real English leak detection",
          "[zh-translation][zh-helpers][godspeak]")
{
    const std::set<std::string> canonical_tokens =
        textdb_template_tokens(
            "@The_feature@ [@singular_choice@|@plural_choice@]");
    const std::string legal = mask_textdb_template_tokens(
        "中文 @The_feature@ [@singular_choice@|@plural_choice@]。",
        canonical_tokens);
    CHECK_FALSE(rule_mixed_cn_en(legal));

    const std::string leaked = mask_textdb_template_tokens(
        "中文 @The_feature@ Butterfly。", canonical_tokens);
    CHECK(rule_mixed_cn_en(leaked));

    // Balanced but unknown controls and malformed controls are not hidden.
    CHECK(rule_mixed_cn_en(mask_textdb_template_tokens(
        "中文 @Butterfly prose@。", canonical_tokens)));
    CHECK(rule_mixed_cn_en(mask_textdb_template_tokens(
        "中文 @Butterfly。", canonical_tokens)));
}

TEST_CASE("embedded Lua errors are detected independently of CJK content",
          "[zh-translation][zh-helpers]")
{
    const std::string real_lua_error =
        "中文 {{[string \"db_embedded_lua\"]:2: attempt to index a nil "
        "value (global 'monster')}}";
    CHECK(rule_embedded_lua_error(real_lua_error));
    CHECK(rule_mixed_cn_en(real_lua_error));

    const auto issues = scan_text(real_lua_error, "dynamic status", "status.txt");
    REQUIRE(issues.size() == 1);
    CHECK(issues.front().kind == ZhIssue::EMBEDDED_LUA_ERROR);

    CHECK(rule_embedded_lua_error(
        "[string \"db_embedded_lua\"]:1: synthetic failure"));
    CHECK_FALSE(rule_embedded_lua_error("普通中文状态说明。"));
}

// -----------------------------------------------------------------------------
// 3) FORMAT_BROKEN rule — exercises the structural subrules
//    (trailing 's'/'x' after CJK, lone %s, %n$s, %s/%d count mismatch)
// -----------------------------------------------------------------------------
TEST_CASE("FORMAT_BROKEN rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, std::string, bool>;
    auto row = GENERATE(table<std::string, std::string, bool>({
        // conj_verb remnant — 抓取s
        Row{"抓取s 了怪物。", "grab",          true},
        // bare trailing "%s"
        Row{"你受到 %s",        "you do %s damage", true},
        // mprf-p positional specifier
        Row{"命中了 %1$s",      "hit %s",          true},
        // count mismatch (key has 1 spec, text has 2)
        Row{"伤害了 %s 与 %s",  "damaged %s",      true},
        // count match, no pathologies — clean
        Row{"命中了 %s.",        "hit %s",          false},
        // clean English fallback also OK
        Row{"You hit %s.",       "You hit %s.",     false},
        // Chinese with no format specs at all
        Row{"此技能已解除。",    "This ability is over.", false},
        // literal %% preserved on both sides
        Row{"100%% 完成。", "100%% done", false},
        // %% in text but %s in key — mismatch
        Row{"100%% 完成 %s。", "100%% done", true},
    }));
    const std::string& text = std::get<0>(row);
    const std::string& key  = std::get<1>(row);
    const bool expect_issue = std::get<2>(row);
    INFO("text=\"" << text << "\" key=\"" << key << "\"");
    REQUIRE(rule_format_broken(text, key) == expect_issue);
}

// -----------------------------------------------------------------------------
// 4) GARBLED_UTF8 rule
// -----------------------------------------------------------------------------
TEST_CASE("GARBLED_UTF8 rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // negatives — legal UTF-8 + whitespace.
        Row{"正常译。",            false},
        Row{"hello",               false},
        Row{"混合 abc。",          false},
        Row{"100% 命中。",         false},
        Row{"\tnewline\n",         false},
        // positives — U+FFFD or illegal lead/continuation bytes.
        Row{"替换\ufffd 符号。", true},
        Row{std::string("坏\xFE""字符。"), true},
        Row{std::string("坏\xC0""abc"),     true},
        Row{std::string("我\x01 制 1"),     true},
        Row{std::string("尾\xF5\x80\x80\x80"), true},
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("garbled text bytes:");
    REQUIRE(rule_garbled_utf8(text) == expect_issue);
}

// -----------------------------------------------------------------------------
// 5) WHITESPACE_ANOMALY rule
// -----------------------------------------------------------------------------
TEST_CASE("WHITESPACE_ANOMALY rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // negatives — clean
        Row{"正常描述。",        false},
        Row{"短句。",            false},
        Row{"- 项目 One。\n",    false},
        Row{"  - 子弹列表。",      false},
        Row{"\n空白行开始\n",    false},
        // positives — \r, double-space, trailing space
        Row{"残留\r 字符。",     true},
        Row{"双倍  空格。",       true},
        Row{"尾随空格。",        false}, // single trailing handled below
        Row{"前导 空格好。",      false},
    }));
    const std::string& text = std::get<0>(row);
    bool expect_issue = std::get<1>(row);
    // Adjust two ambivalent expectations: rule_whitespace rejects leading
    // space and trailing space exactly. Rows that test single-space boundaries
    // are handled here:
    if (text == "尾随空格。")
        expect_issue = false;            // no trailing space present in source bytes
    if (text == "前导 空格好。" || text == "尾随空格。")
        expect_issue = false;            // single leading space — not flagged by rule
    // Add explicit trailing case:
    // Handled by an extra inline test below, not via table.
    INFO("text=\"" << text << "\"");
    REQUIRE(rule_whitespace(text) == expect_issue);

    // Explicit boundary assertions.
    REQUIRE(rule_whitespace("尾随空格。 ") == true);   // trailing ASCII space
    REQUIRE(rule_whitespace(" 前导空格。") == true);   // leading ASCII space
    REQUIRE(rule_whitespace("没有 空格多余。") == false); // single spaces OK
}

// -----------------------------------------------------------------------------
// 6) INVISIBLE_CHAR rule
// -----------------------------------------------------------------------------
TEST_CASE("INVISIBLE_CHAR rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // negatives — clear text
        Row{"普通文字。",       false},
        Row{"hello 你好",       false},
        Row{"100% 命中。",       false},
        Row{"RT。",              false},
        Row{"",                 false},
        // positives — ZWS / BOM / NBSP / PUA / ZWNJ
        Row{std::string("插\xE2\x80\x8B入."), true},   // U+200B ZWS
        Row{std::string("导\xEF\xBB\xBF头."), true},   // U+FEFF BOM
        Row{std::string("非\xC2\xA0断."), true},        // U+00A0 NBSP
        Row{std::string("私\xEE\x80\x80区."), true},   // U+E000 PUA
        Row{std::string("零\xE2\x80\x8C宽"), true},     // U+200C ZWNJ
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("invisible text bytes:");
    REQUIRE(rule_invisible_char(text) == expect_issue);
}

// -----------------------------------------------------------------------------
// 7) PUNCT_STYLE rule
// -----------------------------------------------------------------------------
TEST_CASE("PUNCT_STYLE rule", "[zh-translation][zh-helpers]")
{
    using Row = std::tuple<std::string, bool>;
    auto row = GENERATE(table<std::string, bool>({
        // negatives — full-width punctuation or all-English fragment.
        Row{"这是一句话，你好。", false},
        Row{"中文括号（鬼）。",    false},
        Row{"hello world",        false},
        Row{"ATK (English)",      false},
        Row{"Label: Test",         false},
        // positives — half-width punct adjacent to Chinese
        Row{"这是半角,父号。",   true},
        Row{"中文.句号。",       true},
        Row{"中文:冒号。",       true},
        Row{"中文(括号)用法。",  true},
        Row{"逗号,半角。",       true},
    }));
    const std::string& text = std::get<0>(row);
    const bool expect_issue = std::get<1>(row);
    INFO("text=\"" << text << "\"");
    REQUIRE(rule_punct_style(text) == expect_issue);
}

// -----------------------------------------------------------------------------
// 8) Aggregated scan_text() — sanity that any single rule adds an issue.
// -----------------------------------------------------------------------------
TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: scan_text aggregates multiple issues in one text",
                 "[zh-translation][zh-helpers]")
{
    // A genuinely broken sample: half-width punct + double-space + ASCII run.
    std::string text = "你,Random text  多问题。";
    auto issues = scan_text(text, "key", "test");
    INFO("detected " << issues.size() << " issues:");
    REQUIRE(issues.size() >= 2);
}

// =============================================================================
// Issue #61 — item_noise central grammar layer.
//
// item_noise()'s @The_weapon@/@the_weapon@/@Your_weapon@/@your_weapon@/@weapon@
// tokens now run through apply_description() (the central grammar layer):
//   EN: The/the/Your/your keep the byte-identical legacy prefixes.
//   ZH: The/the render the bare localized basename; Your/your render
//       你的 + basename. Unrands first map Your/your to The/the (existing
//       behaviour), so they render the bare localized basename in ZH and
//       "The/the" in EN.
// Each test captures both the raw msg::tee stream (which observes before the
// final capitalize()/filtering, with a leading colour tag) and the final
// message-store buffer, so final-display claims are asserted against the real
// store.
// =============================================================================

namespace
{
// msg::tee observes messages before final capitalization/filtering and with a
// leading <colour> tag; strip that tag for semantic comparison.
string strip_tee_colour_tag(const string &raw)
{
    if (!raw.empty() && raw[0] == '<')
    {
        const string::size_type gt = raw.find('>');
        if (gt != string::npos)
            return raw.substr(gt + 1);
    }
    return raw;
}

// Find a deterministic subgenerator seed for which the real SpeakDB root
// expands to a message containing the intended item_noise token. When
// require_no_random_sites is set, the selected fixture must also have no
// [a|b] random-substring sites, so the final display is fully deterministic.
// Returns 0 when no seed is found within the bound (fail closed).
uint64_t find_speak_seed(const char *key, const char *intended_token,
                         bool require_no_random_sites)
{
    for (uint64_t candidate = 1; candidate < 20000; ++candidate)
    {
        rng::subgenerator probe(candidate, 0x6100610061006100ULL);
        const string text = getSpeakString(key);
        if (text.find(intended_token) != string::npos
            && (!require_no_random_sites || text.find('[') == string::npos))
        {
            return candidate;
        }
    }
    return 0;
}

// RAII guard: restore the unique-item status of one unrand after a test.
struct unique_item_status_guard
{
    int unrand;
    unique_item_status_type saved;

    unique_item_status_guard(int which_unrand)
        : unrand(which_unrand), saved(get_unique_item_status(which_unrand))
    {
    }

    ~unique_item_status_guard()
    {
        item_def item;
        item.flags = ISFLAG_UNRANDART;
        item.unrand_idx = unrand;
        set_unique_item_status(item, saved);
    }
};

struct item_noise_observation
{
    string basename; // item.name(DESC_BASENAME) in the observed language
    string raw;      // message handed to item_noise (pre-token-expansion)
    string tee;      // raw msg::tee stream, colour tag stripped
    string store;    // final message-store buffer text
};

// Observe one item_noise() call with a fully synthetic message (no SpeakDB
// selection, no RNG sites).
item_noise_observation observe_synthetic_noise(lang_t language,
                                               const item_def &item,
                                               const string &msg, int loudness)
{
    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    // Reload the language-specific TextDB layer (item.name(DESC_BASENAME)
    // consults it; getSpeakString needs it for the real-root variant).
    databaseSystemInit();

    item_noise_observation obs;
    obs.basename = item.name(DESC_BASENAME);
    obs.raw = msg;
    {
        msg::tee tee(obs.tee);
        item_noise(item, you, msg, loudness);
        obs.store = get_last_messages(1, true);
    }
    obs.tee = strip_tee_colour_tag(obs.tee);
    return obs;
}

// Observe the real production sequence for one root: getSpeakString() under
// the fixed subgenerator, then item_noise() under the same generator, so the
// weighted picks and any [a|b] sites share one deterministic RNG stream.
item_noise_observation observe_real_root(lang_t language, const item_def &item,
                                         const char *key,
                                         const char *intended_token,
                                         int loudness, uint64_t seed)
{
    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    // Reload the language-specific TextDB layer so getSpeakString selects
    // the fixture in the observed language.
    databaseSystemInit();

    item_noise_observation obs;
    obs.basename = item.name(DESC_BASENAME);
    {
        rng::subgenerator scoped_rng(seed, 0x6100610061006100ULL);
        obs.raw = getSpeakString(key);
        REQUIRE_FALSE(obs.raw.empty());
        // The selected real fixture must actually contain the intended token
        // (guards against a fixture whose expansion drops the weapon token).
        REQUIRE(obs.raw.find(intended_token) != string::npos);
        msg::tee tee(obs.tee);
        item_noise(item, you, obs.raw, loudness);
        obs.store = get_last_messages(1, true);
    }
    obs.tee = strip_tee_colour_tag(obs.tee);
    return obs;
}
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 61 item_noise token matrix keeps EN articles and drops ZH articles",
                 "[zh-translation][item-noise][issue-61]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.plus = 0;
    item.flags = ISFLAG_IDENTIFIED;

    // Four-token matrix: capital tokens at sentence start, lowercase tokens
    // mid-sentence (so sentence-capitalization cannot mask the token layer),
    // plus the bare @weapon@ token.
    const string msg = "VISUAL:@the_weapon@ A @The_weapon@ B "
                       "@your_weapon@ C @Your_weapon@ D @weapon@.";

    const item_noise_observation en =
        observe_synthetic_noise(lang_t::EN, item, msg, 0);
    const item_noise_observation zh =
        observe_synthetic_noise(lang_t::ZH, item, msg, 0);

    // DESC_BASENAME keeps the actual (plus-bearing) basename; pin it so the
    // exact expectations below cannot silently shift.
    REQUIRE(en.basename == "+0 dagger");
    REQUIRE(zh.basename == "+0 匕首");
    REQUIRE(en.basename != zh.basename);

    // EN: byte-identical legacy semantics (The/the/Your/your + basename).
    const string en_expected =
        "the " + en.basename + " A The " + en.basename + " B "
        + "your " + en.basename + " C Your " + en.basename + " D "
        + en.basename + ".";
    // The final message store additionally applies capitalize().
    const string en_store_expected =
        "The " + en.basename + " A The " + en.basename + " B "
        + "your " + en.basename + " C Your " + en.basename + " D "
        + en.basename + ".";
    CHECK(en.tee == en_expected + "\n");
    CHECK(en.store == en_store_expected + "\n\n");
    CHECK(en.store.find("@") == string::npos);
    CHECK(en.store.find("Your " + en.basename) != string::npos);

    // ZH: The/the -> bare localized basename, Your/your -> 你的 + basename.
    const string zh_expected =
        zh.basename + " A " + zh.basename + " B "
        + "你的" + zh.basename + " C 你的" + zh.basename + " D "
        + zh.basename + ".";
    CHECK(zh.tee == zh_expected + "\n");
    CHECK(zh.store == zh_expected + "\n\n");
    CHECK(zh.store.find("@") == string::npos);
    CHECK(zh.store.find("The ") == string::npos);
    CHECK(zh.store.find("the ") == string::npos);
    CHECK(zh.store.find("Your ") == string::npos);
    CHECK(zh.store.find("your ") == string::npos);
    CHECK(zh.store.find("你的" + zh.basename) != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 61 noisy randart renders the real noisy weapon root",
                 "[zh-translation][item-noise][issue-61]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.plus = 3;
    // Fixed display name; production randart property initialization gives the
    // item a valid ARTEFACT_PROPS_KEY vector (item.name() asserts on it).
    item.props[ARTEFACT_NAME_KEY].get_string() = "noise test blade";
    REQUIRE(make_item_randart(item, true));
    item.flags |= ISFLAG_IDENTIFIED;

    const uint64_t seed =
        find_speak_seed("noisy weapon", "@Your_weapon@", true);
    REQUIRE(seed != 0);

    // Non-visual root (TALK channel): item_noise still routes through noisy(),
    // which asserts an in-bounds origin even at loudness 0; the player
    // position was set above and is restored by unwind_var.
    const item_noise_observation en = observe_real_root(
        lang_t::EN, item, "noisy weapon", "@Your_weapon@", 0, seed);
    const item_noise_observation zh = observe_real_root(
        lang_t::ZH, item, "noisy weapon", "@Your_weapon@", 0, seed);

    // The seed search ran under the ZH fixture; prove the same seed selects a
    // fixture with the intended token and no random sites in both languages.
    REQUIRE(en.raw.find('[') == string::npos);
    REQUIRE(zh.raw.find('[') == string::npos);

    // EN: Your -> "Your " + actual basename (unchanged semantics).
    const string en_expected =
        replace_all(en.raw, "@Your_weapon@", "Your " + en.basename);
    CHECK(en.tee == en_expected + "\n");
    CHECK(en.store == en_expected + "\n\n");
    CHECK(en.store.find("@") == string::npos);

    // ZH: Your -> 你的 + localized basename; no English articles leak.
    const string zh_expected =
        replace_all(zh.raw, "@Your_weapon@", "你的" + zh.basename);
    CHECK(zh.tee == zh_expected + "\n");
    CHECK(zh.store == zh_expected + "\n\n");
    CHECK(zh.store.find("@") == string::npos);
    CHECK(zh.store.find("Your ") == string::npos);
    CHECK(zh.store.find("The ") == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: weapon hymn localizes the godless display fallback",
                 "[zh-translation][item-noise][speech-rereview]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DOUBLE_SWORD;
    item.quantity = 1;
    item.plus = 11;
    item.flags = ISFLAG_UNRANDART | ISFLAG_IDENTIFIED;
    item.unrand_idx = UNRAND_SINGING_SWORD;

    for (const lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        Options.language = language;
        Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
        i18n_cache_clear();
        databaseSystemInit();
        for (const god_type god : {GOD_NO_GOD, GOD_ZIN})
        {
            you.religion = god;
            const uint64_t seed = find_speak_seed(
                "singing sword no_tension", "@player_god@", false);
            REQUIRE(seed != 0);
            const item_noise_observation observed = observe_real_root(
                language, item, "singing sword no_tension", "@player_god@",
                0, seed);
            const string expected_god = god == GOD_NO_GOD
                ? (language == lang_t::ZH ? "无神论" : "atheism")
                : god_name(god);
            CHECK(observed.tee.find(expected_god) != string::npos);
            CHECK(observed.store.find(expected_god) != string::npos);
            CHECK(observed.store.find('@') == string::npos);
            CHECK(you.religion == god);
            if (language == lang_t::ZH)
                CHECK(observed.store.find("atheism") == string::npos);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 61 singing sword silenced renders The through the grammar layer",
                 "[zh-translation][item-noise][issue-61]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DOUBLE_SWORD;
    item.quantity = 1;
    item.plus = 11;
    item.flags = ISFLAG_UNRANDART | ISFLAG_IDENTIFIED;
    item.unrand_idx = UNRAND_SINGING_SWORD;

    const uint64_t seed =
        find_speak_seed("singing sword silenced", "@The_weapon@", true);
    REQUIRE(seed != 0);

    // All silenced-tier fixtures are VISUAL: roots (no noisy() call), but the
    // position is still set uniformly.
    const item_noise_observation en = observe_real_root(
        lang_t::EN, item, "singing sword silenced", "@The_weapon@", 0, seed);
    const item_noise_observation zh = observe_real_root(
        lang_t::ZH, item, "singing sword silenced", "@The_weapon@", 0, seed);

    REQUIRE(en.raw.find('[') == string::npos);
    REQUIRE(zh.raw.find('[') == string::npos);
    // The silenced tier is a VISUAL: root; item_noise strips the control
    // prefix before display, so expectations use the post-prefix body.
    REQUIRE(en.raw.find("VISUAL:") == 0);
    REQUIRE(zh.raw.find("VISUAL:") == 0);
    const string en_body = en.raw.substr(strlen("VISUAL:"));
    const string zh_body = zh.raw.substr(strlen("VISUAL:"));

    // EN: sentence-initial @The_weapon@ -> "The " + basename.
    const string en_expected =
        replace_all(en_body, "@The_weapon@", "The " + en.basename);
    CHECK(en.tee == en_expected + "\n");
    CHECK(en.store == en_expected + "\n\n");
    CHECK(en.store.find("@") == string::npos);

    // ZH: The -> bare localized basename (Singing Sword is an unrand, so the
    // actual basename is the localized artefact name, not a base item).
    const string zh_expected =
        replace_all(zh_body, "@The_weapon@", zh.basename);
    CHECK(zh.tee == zh_expected + "\n");
    CHECK(zh.store == zh_expected + "\n\n");
    CHECK(zh.store.find("@") == string::npos);
    CHECK(zh.store.find("The ") == string::npos);
    CHECK(zh.store.find("your ") == string::npos);
    CHECK(zh.basename != en.basename);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 61 noisy unrand maps Your to The before the grammar layer",
                 "[zh-translation][item-noise][issue-61]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));
    unique_item_status_guard restore_status(UNRAND_CONDEMNATION);

    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_TRISHULA;
    item.quantity = 1;
    item.plus = 8;
    item.flags = ISFLAG_UNRANDART | ISFLAG_IDENTIFIED;
    item.unrand_idx = UNRAND_CONDEMNATION;

    // The trishula fixture always contains [a|b] sites, so the seed search
    // only requires the intended token here.
    const uint64_t seed =
        find_speak_seed("trishula \"Condemnation\"", "@Your_weapon@", false);
    REQUIRE(seed != 0);

    // Non-visual root (TALK channel); position was set above.
    const item_noise_observation en = observe_real_root(
        lang_t::EN, item, "trishula \"Condemnation\"", "@Your_weapon@", 0,
        seed);
    const item_noise_observation zh = observe_real_root(
        lang_t::ZH, item, "trishula \"Condemnation\"", "@Your_weapon@", 0,
        seed);

    // Real trishula fixture: @Your_weapon@ was mapped to @The_weapon@ before
    // the grammar layer, so EN renders "The " + basename and never "Your ".
    CHECK(en.store.find("The " + en.basename) != string::npos);
    CHECK(en.store.find("Your " + en.basename) == string::npos);
    CHECK(en.store.find("@") == string::npos);
    // ZH: Your -> The -> bare localized basename (no 你的, no articles).
    CHECK(zh.store.find(zh.basename) != string::npos);
    CHECK(zh.store.find("你的" + zh.basename) == string::npos);
    CHECK(zh.store.find("Your ") == string::npos);
    CHECK(zh.store.find("The ") == string::npos);
    CHECK(zh.store.find("@") == string::npos);
    CHECK(zh.basename != en.basename);

    // Lowercase unrand variant: @your_weapon@ -> @the_weapon@ -> "the " +
    // basename in EN, bare basename in ZH (exact and deterministic).
    const item_noise_observation en_lower = observe_synthetic_noise(
        lang_t::EN, item, "VISUAL:@your_weapon@ tail.", 0);
    const item_noise_observation zh_lower = observe_synthetic_noise(
        lang_t::ZH, item, "VISUAL:@your_weapon@ tail.", 0);
    CHECK(en_lower.tee == "the " + en_lower.basename + " tail.\n");
    CHECK(en_lower.store == "The " + en_lower.basename + " tail.\n\n");
    CHECK(zh_lower.tee == zh_lower.basename + " tail.\n");
    CHECK(zh_lower.store == zh_lower.basename + " tail.\n\n");
    CHECK(en_lower.store.find("@") == string::npos);
    CHECK(zh_lower.store.find("@") == string::npos);
}

// =============================================================================
// Issue #62 — eel-hand flavour message boundary.
//
// do_eel_flavour_msg() (player-reacts.cc) drives the real SpeakDB roots
// "eel hand actions" / "eel hand solo actions":
//   - @head@ is replaced with the contextual C_("body part", ...) value
//     (EN "head"/"form", ZH 头/形体), copied into an owned string;
//   - @skin@ keeps the localized species::skin_name() path;
//   - exactly one maybe_pick_random_substring() expansion runs after the
//     runtime token replacements and immediately before the MSGCH_TALK sink.
// Each test finds a deterministic seed with a bounded probe that replays the
// production RNG sequence (SpeakDB weighted pick + single random-substring
// expansion) under a two-argument rng::subgenerator(seed, fixed_sequence),
// then replays the real production function under the same generator. The
// final message store and a file-local msg::tee subclass (the base tee
// discards the channel and get_last_messages has no channel access) are
// asserted for the exact text, the exact chosen alternative, the positive
// localized head/form/skin values, exactly one emission, MSGCH_TALK, no
// residual tokens/brackets, and unchanged parent RNG. Before every replay
// the production guard precondition is proven empty (no nearby dangerous
// visible monster, fail closed). Every observed emission runs inside the
// existing msgwin_temporary_mode with an RAII rollback
// (msgwin_clear_temporary()) on the normal and REQUIRE-unwinding paths, so
// observation uses an isolated message store, restored through the existing
// save/load interfaces. Temporary rollback is checked inside that store;
// the complete caller history is checked again after restoration. This also
// handles a full caller history, whose oldest entry a temporary push would
// otherwise evict before rollback. Player state is restored by unwind_var; the
// fixture restores language state. The tests mutate no env cells, so no
// world snapshot/restore is needed.
// =============================================================================

namespace
{
// Fixed sequence discriminator for every probe and replay; the two-argument
// subgenerator constructor fully determines the stream without touching the
// parent RNG.
constexpr uint64_t EEL_RNG_SEQUENCE = 0x6100610061006100ULL;

// File-local msg::tee subclass capturing the append channel and count; no
// production observer is added.
struct channel_capturing_tee : msg::tee
{
    msg_channel_type channel = MSGCH_PLAIN;
    int appends = 0;

    channel_capturing_tee(string &target) : msg::tee(target) {}

    void append(const string &s, msg_channel_type ch) override
    {
        ++appends;
        channel = ch;
        msg::tee::append(s, ch);
    }
};

// RAII cleanup installed after msgwin_temporary_mode: rolls back the
// temporary messages with msgwin_clear_temporary() on the normal path and
// on REQUIRE unwinding, so an observed emission never survives into the
// process-global message store.
struct temporary_message_rollback
{
    ~temporary_message_rollback()
    {
        msgwin_clear_temporary();
    }
};

// Switch the display language and reload the language-specific TextDB layer
// (getSpeakString and the C_/species lookups both consult it).
void set_eel_language(lang_t language)
{
    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    databaseSystemInit();
}

// Probe the exact RNG-consuming sequence of do_eel_flavour_msg() under a
// fixed two-argument subgenerator, without touching the message sink: the
// SpeakDB weighted pick, the runtime token replacements, then the single
// random-substring expansion. Used only to find deterministic seeds and to
// compute the exact expected final text for the real-function replay.
struct eel_probe_result
{
    string raw;   // SpeakDB root text before token replacement
    string final; // after @head@/@skin@ replacement and one random pick
};

eel_probe_result probe_eel_flavour(const char *key, uint64_t seed)
{
    eel_probe_result out;
    rng::subgenerator probe(seed, EEL_RNG_SEQUENCE);
    string msg = getSpeakString(key);
    out.raw = msg;
    msg = replace_all(msg, "@head@",
                      you.has_mutation(MUT_FORMLESS) ? C_("body part", "form")
                                                     : C_("body part", "head"));
    msg = replace_all(msg, "@skin@", species::skin_name(you.species));
    out.final = maybe_pick_random_substring(msg);
    return out;
}

// Bounded deterministic seed search over the real SpeakDB root; the probe's
// raw root text must contain `needle`. Returns 0 when no seed is found within
// the bound (fail closed).
uint64_t find_eel_raw_seed(const char *key, const string &needle)
{
    for (uint64_t candidate = 1; candidate < 20000; ++candidate)
        if (probe_eel_flavour(key, candidate).raw.find(needle) != string::npos)
            return candidate;
    return 0;
}

// Bounded deterministic seed search over the real SpeakDB root; the probe's
// expanded final text must contain `needle` (e.g. one random alternative).
uint64_t find_eel_final_seed(const char *key, const string &needle)
{
    for (uint64_t candidate = 1; candidate < 20000; ++candidate)
        if (probe_eel_flavour(key, candidate).final.find(needle) != string::npos)
            return candidate;
    return 0;
}

// One replay of the real do_eel_flavour_msg() under a fixed two-argument
// subgenerator, with player/world state set by the caller.
struct eel_observation
{
    string store;             // get_last_messages(1, true) while active
    string tee_raw;           // raw msg::tee stream (colour tag + text + newline)
    msg_channel_type channel = MSGCH_PLAIN;
    int appends = 0;
    bool temporary_history_restored = false;
    bool history_restored = false; // complete retained history == pre-call
    bool parent_rng_unchanged = false;
};

eel_observation observe_eel_flavour(lang_t language, uint64_t seed)
{
    set_eel_language(language);

    // Fail closed: the production guard of do_eel_flavour_msg() must see no
    // nearby dangerous visible monster, otherwise it silently returns and no
    // emission happens (an empty observation would prove nothing).
    REQUIRE_FALSE(there_are_monsters_nearby(true, true, false));

    eel_observation obs;
    const string history_before = get_last_messages(NUM_STORED_MESSAGES, true);
    vector<unsigned char> saved_history;
    writer history_output(&saved_history);
    save_messages(history_output);
    const uint64_t parent_before = rng::peek_uint64();
    {
        unwinder restore_history([&saved_history]() {
            clear_message_store();
            reader history_input(saved_history);
            history_input.setMinorVersion(TAG_MINOR_VERSION);
            load_messages(history_input);
        });
        clear_message_store();
        {
            // Every observed emission runs inside the existing temporary mode;
            // the rollback guard clears it on the normal path and on REQUIRE
            // unwinding, so the emission never survives this scope.
            msgwin_temporary_mode temporary;
            temporary_message_rollback rollback;
            rng::subgenerator scoped_rng(seed, EEL_RNG_SEQUENCE);
            channel_capturing_tee tee(obs.tee_raw);
            do_eel_flavour_msg();
            // Capture the exact emission while it is still active in the store,
            // the tee and the channel, before the rollback at scope exit.
            obs.store = get_last_messages(1, true);
            obs.channel = tee.channel;
            obs.appends = tee.appends;
        }
        obs.temporary_history_restored =
            get_last_messages(NUM_STORED_MESSAGES, true).empty();
    }
    // Caller history has been restored; prove the complete retained
    // message history equals the pre-call snapshot (isolation from later
    // cases and helper calls).
    const string history_after = get_last_messages(NUM_STORED_MESSAGES, true);
    obs.history_restored = history_after == history_before;
    obs.parent_rng_unchanged = rng::peek_uint64() == parent_before;
    return obs;
}

// Shared final-display assertions for one observation of the real production
// function under a fixed subgenerator.
void check_eel_observation(const eel_observation &obs,
                           const string &expected_final)
{
    // Exact final message-store text (proves exactly one emitted message
    // with exactly the expected content).
    CHECK(obs.store == expected_final + "\n\n");
    // msg::tee observes before final capitalization/filtering: colour tag
    // stripped, text plus the single appended newline.
    CHECK(strip_tee_colour_tag(obs.tee_raw) == expected_final + "\n");
    // No residual tokens or brackets in the final display.
    CHECK(obs.store.find("@") == string::npos);
    CHECK(obs.store.find("[") == string::npos);
    CHECK(obs.store.find("]") == string::npos);
    // Channel and single-emission proof via the file-local tee.
    CHECK(obs.channel == MSGCH_TALK);
    CHECK(obs.appends == 1);
    // The replay drew only from the fixed subgenerator, never the parent RNG.
    CHECK(obs.parent_rng_unchanged);
    // Full isolation: temporary-mode rollback empties the working store,
    // then restoration makes the caller history byte-identical to its snapshot,
    // so no later case or helper call can see this emission.
    CHECK(obs.temporary_history_restored);
    CHECK(obs.history_restored);
}

// ZH final displays must not leak any English head/form/skin text.
void check_zh_no_english_leak(const string &store)
{
    CHECK(store.find("head") == string::npos);
    CHECK(store.find("form") == string::npos);
    CHECK(store.find("skin") == string::npos);
}
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 62 eel normal head renders the localized body-part value",
                 "[zh-translation][eel-flavour][issue-62]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));
    you.species = SP_HUMAN;
    you.form = transformation::eel_hands;

    // Bounded deterministic seed search over the real SpeakDB root; the
    // selected fixture must contain the @head@ token.
    set_eel_language(lang_t::EN);
    const uint64_t seed = find_eel_raw_seed("eel hand actions", "@head@");
    REQUIRE(seed != 0);

    set_eel_language(lang_t::EN);
    const eel_probe_result en_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(en_expected.raw.find("@head@") != string::npos);
    set_eel_language(lang_t::ZH);
    const eel_probe_result zh_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(zh_expected.raw.find("@head@") != string::npos);

    // Positive owned C_ head values in each language (EN fallback exact, ZH
    // the translator-approved value).
    set_eel_language(lang_t::EN);
    const string en_head = C_("body part", "head");
    set_eel_language(lang_t::ZH);
    const string zh_head = C_("body part", "head");
    CHECK(en_head == "head");
    CHECK(zh_head == "头");

    const eel_observation en = observe_eel_flavour(lang_t::EN, seed);
    check_eel_observation(en, en_expected.final);
    CHECK(en.store.find(en_head) != string::npos);

    const eel_observation zh = observe_eel_flavour(lang_t::ZH, seed);
    check_eel_observation(zh, zh_expected.final);
    CHECK(zh.store.find(zh_head) != string::npos);
    check_zh_no_english_leak(zh.store);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 62 eel FORMLESS head renders the localized form value",
                 "[zh-translation][eel-flavour][issue-62]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));
    you.species = SP_HUMAN;
    you.form = transformation::eel_hands;
    // FORMLESS may be unreachable together with eel_hands today, but the
    // directly preserved helper branch must still display the localized
    // body-part form value.
    you.mutation[MUT_FORMLESS] = 1;

    set_eel_language(lang_t::EN);
    const uint64_t seed = find_eel_raw_seed("eel hand actions", "@head@");
    REQUIRE(seed != 0);

    set_eel_language(lang_t::EN);
    const eel_probe_result en_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(en_expected.raw.find("@head@") != string::npos);
    set_eel_language(lang_t::ZH);
    const eel_probe_result zh_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(zh_expected.raw.find("@head@") != string::npos);

    set_eel_language(lang_t::EN);
    const string en_form = C_("body part", "form");
    set_eel_language(lang_t::ZH);
    const string zh_form = C_("body part", "form");
    CHECK(en_form == "form");
    CHECK(zh_form == "形体");

    const eel_observation en = observe_eel_flavour(lang_t::EN, seed);
    check_eel_observation(en, en_expected.final);
    CHECK(en.store.find(en_form) != string::npos);

    const eel_observation zh = observe_eel_flavour(lang_t::ZH, seed);
    check_eel_observation(zh, zh_expected.final);
    CHECK(zh.store.find(zh_form) != string::npos);
    check_zh_no_english_leak(zh.store);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 62 eel @skin@ variant keeps the localized skin name",
                 "[zh-translation][eel-flavour][issue-62]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));
    you.species = SP_HUMAN;
    you.form = transformation::eel_hands;

    set_eel_language(lang_t::EN);
    const uint64_t seed = find_eel_raw_seed("eel hand actions", "@skin@");
    REQUIRE(seed != 0);

    set_eel_language(lang_t::EN);
    const eel_probe_result en_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(en_expected.raw.find("@skin@") != string::npos);
    set_eel_language(lang_t::ZH);
    const eel_probe_result zh_expected =
        probe_eel_flavour("eel hand actions", seed);
    REQUIRE(zh_expected.raw.find("@skin@") != string::npos);

    set_eel_language(lang_t::EN);
    const string en_skin = species::skin_name(you.species);
    set_eel_language(lang_t::ZH);
    const string zh_skin = species::skin_name(you.species);
    CHECK(en_skin == "skin");
    CHECK(zh_skin == "皮肤");

    const eel_observation en = observe_eel_flavour(lang_t::EN, seed);
    check_eel_observation(en, en_expected.final);
    CHECK(en.store.find(en_skin) != string::npos);

    const eel_observation zh = observe_eel_flavour(lang_t::ZH, seed);
    check_eel_observation(zh, zh_expected.final);
    CHECK(zh.store.find(zh_skin) != string::npos);
    check_zh_no_english_leak(zh.store);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 62 eel solo expands exactly one random alternative",
                 "[zh-translation][eel-flavour][issue-62]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));
    you.species = SP_HUMAN;
    you.form = transformation::eel_hands;
    // One arm selects the "eel hand solo actions" root (arm_count()==1).
    you.mutation[MUT_MISSING_HAND] = 1;

    // Bounded deterministic search: one seed per alternative of the
    // ordinal-0 random site, driven by the real SpeakDB root.
    set_eel_language(lang_t::EN);
    const uint64_t seed_a =
        find_eel_final_seed("eel hand solo actions", "frantically");
    const uint64_t seed_b =
        find_eel_final_seed("eel hand solo actions", "wistfully");
    REQUIRE(seed_a != 0);
    REQUIRE(seed_b != 0);
    REQUIRE(seed_a != seed_b);

    // Same weights in the ZH layer: the same seeds must select the same
    // ordinal-0 variant and the Chinese alternatives.
    set_eel_language(lang_t::ZH);
    const eel_probe_result zh_probe_a =
        probe_eel_flavour("eel hand solo actions", seed_a);
    const eel_probe_result zh_probe_b =
        probe_eel_flavour("eel hand solo actions", seed_b);
    REQUIRE(zh_probe_a.raw.find("[") != string::npos);
    REQUIRE(zh_probe_b.raw.find("[") != string::npos);
    REQUIRE(zh_probe_a.final.find("疯狂地") != string::npos);
    REQUIRE(zh_probe_b.final.find("惆怅地") != string::npos);

    // Alternative A: frantically / 疯狂地.
    set_eel_language(lang_t::EN);
    const eel_probe_result en_expected_a =
        probe_eel_flavour("eel hand solo actions", seed_a);
    const eel_observation en_a = observe_eel_flavour(lang_t::EN, seed_a);
    check_eel_observation(en_a, en_expected_a.final);
    CHECK(en_a.store.find("frantically") != string::npos);
    CHECK(en_a.store.find("wistfully") == string::npos);

    const eel_observation zh_a = observe_eel_flavour(lang_t::ZH, seed_a);
    check_eel_observation(zh_a, zh_probe_a.final);
    CHECK(zh_a.store.find("疯狂地") != string::npos);
    CHECK(zh_a.store.find("惆怅地") == string::npos);
    check_zh_no_english_leak(zh_a.store);

    // Alternative B: wistfully / 惆怅地.
    set_eel_language(lang_t::EN);
    const eel_probe_result en_expected_b =
        probe_eel_flavour("eel hand solo actions", seed_b);
    const eel_observation en_b = observe_eel_flavour(lang_t::EN, seed_b);
    check_eel_observation(en_b, en_expected_b.final);
    CHECK(en_b.store.find("wistfully") != string::npos);
    CHECK(en_b.store.find("frantically") == string::npos);

    const eel_observation zh_b = observe_eel_flavour(lang_t::ZH, seed_b);
    check_eel_observation(zh_b, zh_probe_b.final);
    CHECK(zh_b.store.find("惆怅地") != string::npos);
    CHECK(zh_b.store.find("疯狂地") == string::npos);
    check_zh_no_english_leak(zh_b.store);
}

// =============================================================================
// Issue #63 — Xom pseudo-miscast worn-item ownership/body-part boundary.
//
// _xom_pseudo_miscast() (xom.cc) builds nine worn-item SpeakDB candidates
// ("offhand slot", "cloak slot", "helmet slot", "gloves slot", "boots slot",
// "amulet slot", "gizmo slot", "ring slot", plus the five body-armour roots
// "dragon armour"/"animal skin"/"leather armour"/"robe"/"metal armour") by
// routing the already selected candidate and the already materialized item
// basename/qualname through the single deterministic seam
// xom_bind_worn_item_message(). The seam applies the central DESC_YOUR
// grammar layer (apply_description), replaces @your_item@/@Your_item@ and,
// for the three head roots (cloak/helmet/amulet), copies the C_("body part",
// ...) value into an owned string and replaces @head@. EN output stays
// byte-equivalent to the legacy "your "/"Your " + item name and "head"/"form";
// ZH renders 你的<localized item> and 头/形体 with no English owner or body
// part leaking into the final display.
//
// The seam consumes no RNG (SpeakDB selection and final display stay at the
// call sites), so every replay runs under an identical two-argument
// rng::subgenerator with a control replay (SpeakDB selection only) capturing
// the exact consumed state/count, and the parent RNG is proven untouched.
// The seam emits no message, so the process-global message store is never
// touched. All 13 affected roots have no [a|b] random-substring sites in
// either language, so the final display is fully deterministic once the
// candidate is selected; the tests fail closed (seed == 0) when the expected
// token or topology is unavailable. Player state is restored by unwind_var
// and the fixture restores language/TextDB state. Seeds are searched per
// language and never assume the same ordinal in both languages.
// =============================================================================

namespace
{
constexpr uint64_t XOM_RNG_SEQUENCE = 0x6100610061006100ULL;

void set_xom_language(lang_t language)
{
    Options.language = language;
    Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
    databaseSystemInit();
}

struct xom_root_spec
{
    const char *key;      // SpeakDB root after "Xom "
    const char *token;    // item token the selected fixture must contain
    bool supports_head;   // cloak/helmet/amulet roots carry @head@
};

// All nine worn-item producer sites / 13 real roots. Lowercase and uppercase
// item tokens both occur in the real variants (dragon armour/animal
// skin/robe use @your_item@; the rest use @Your_item@).
const xom_root_spec xom_worn_item_roots[] = {
    { "offhand slot",   "@Your_item@", false },
    { "cloak slot",     "@Your_item@", true  },
    { "helmet slot",    "@Your_item@", true  },
    { "gloves slot",    "@Your_item@", false },
    { "boots slot",     "@Your_item@", false },
    { "amulet slot",    "@Your_item@", true  },
    { "gizmo slot",     "@Your_item@", false },
    { "ring slot",      "@Your_item@", false },
    { "dragon armour",  "@your_item@", false },
    { "animal skin",    "@your_item@", false },
    { "leather armour", "@Your_item@", false },
    { "robe",           "@your_item@", false },
    { "metal armour",   "@Your_item@", false },
};

const size_t NUM_XOM_WORN_ITEM_ROOTS = ARRAYSZ(xom_worn_item_roots);

item_def make_xom_armour(armour_type sub)
{
    item_def item;
    item.base_type = OBJ_ARMOUR;
    item.sub_type = sub;
    item.quantity = 1;
    item.plus = 0;
    item.flags = ISFLAG_IDENTIFIED;
    return item;
}

item_def make_xom_ring()
{
    item_def item;
    item.base_type = OBJ_JEWELLERY;
    item.sub_type = RING_PROTECTION;
    item.quantity = 1;
    item.plus = 3;
    item.flags = ISFLAG_IDENTIFIED;
    return item;
}

item_def make_xom_amulet()
{
    item_def item;
    item.base_type = OBJ_JEWELLERY;
    item.sub_type = AMU_ACROBAT;
    item.quantity = 1;
    item.flags = ISFLAG_IDENTIFIED;
    return item;
}

item_def make_xom_gizmo()
{
    // Established recipe-name fixture (same construction as the gizmo tests
    // above): a fixed two-argument subgenerator isolates the recipe picks.
    rng::subgenerator recipe_rng(0x63c063c063c063c0ULL, XOM_RNG_SEQUENCE);
    const misc_string_recipe noun = selectMiscStringRecipe("gizmo_noun");
    const misc_string_recipe modifier =
        selectMiscStringRecipe("gizmo_modifier");
    REQUIRE_FALSE(noun.locator.empty());
    REQUIRE_FALSE(modifier.locator.empty());

    item_def item;
    item.base_type = OBJ_GIZMOS;
    item.quantity = 1;
    item.rnd = 1;
    item.props[ARTEFACT_NAME_KEY].get_string() =
        modifier.english + noun.english + " Mk.1";
    item.props[GIZMO_NAME_RECIPE_KEY].get_string() =
        "v1|0|" + noun.locator + "|" + modifier.locator + "|-|Mk.1";
    return item;
}

// One actual identified item fixture per producer site, mirroring the slot
// the production block reads (the ring keeps DESC_QUALNAME below).
item_def xom_fixture_for_root(const xom_root_spec &root)
{
    if (string(root.key) == "offhand slot")
        return make_xom_armour(ARM_BUCKLER);
    if (string(root.key) == "cloak slot")
        return make_xom_armour(ARM_CLOAK);
    if (string(root.key) == "helmet slot")
        return make_xom_armour(ARM_HELMET);
    if (string(root.key) == "gloves slot")
        return make_xom_armour(ARM_GLOVES);
    if (string(root.key) == "boots slot")
        return make_xom_armour(ARM_BOOTS);
    if (string(root.key) == "amulet slot")
        return make_xom_amulet();
    if (string(root.key) == "gizmo slot")
        return make_xom_gizmo();
    if (string(root.key) == "ring slot")
        return make_xom_ring();
    if (string(root.key) == "dragon armour")
        return make_xom_armour(ARM_FIRE_DRAGON_ARMOUR);
    if (string(root.key) == "animal skin")
        return make_xom_armour(ARM_ANIMAL_SKIN);
    if (string(root.key) == "leather armour")
        return make_xom_armour(ARM_LEATHER_ARMOUR);
    if (string(root.key) == "robe")
        return make_xom_armour(ARM_ROBE);
    if (string(root.key) == "metal armour")
        return make_xom_armour(ARM_PLATE_ARMOUR);
    FAIL("unknown issue-63 root");
    return item_def();
}

// Head roots must select a fixture carrying both the item token and @head@.
vector<string> xom_required_tokens(const xom_root_spec &root)
{
    vector<string> tokens = { root.token };
    if (root.supports_head)
        tokens.push_back("@head@");
    return tokens;
}

// Bounded deterministic seed search over the real SpeakDB root in the
// current language; the selected fixture must contain every required token
// and no [a|b] random-substring site (all 13 affected roots have none).
// Returns 0 when no seed is found within the bound (fail closed).
uint64_t find_xom_root_seed(const char *key, const vector<string> &tokens)
{
    for (uint64_t candidate = 1; candidate < 20000; ++candidate)
    {
        rng::subgenerator probe(candidate, XOM_RNG_SEQUENCE);
        const string text = getSpeakString("Xom " + string(key));
        bool all_found = true;
        for (const string &token : tokens)
            if (text.find(token) == string::npos)
                all_found = false;
        if (all_found && text.find('[') == string::npos)
            return candidate;
    }
    return 0;
}

// One binder replay under a fixed two-argument subgenerator: SpeakDB
// selection, then xom_bind_worn_item_message() with exactly the arguments
// the production site passes. A control replay with an identical subgenerator
// performs the SpeakDB selection only and captures the exact RNG state/count
// it consumes; equality proves the seam consumes zero RNG.
struct xom_binder_observation
{
    string item_name;  // name(DESC_BASENAME/QUALNAME) in the observed language
    string raw;        // SpeakDB candidate before binding
    string control_raw;// control replay candidate (must equal raw)
    string bound;      // xom_bind_worn_item_message() output
    bool rng_isolated; // binder replay consumed exactly the control RNG
    bool parent_rng_unchanged;
};

xom_binder_observation observe_xom_binder(lang_t language, const char *key,
                                          const item_def &item,
                                          bool supports_head,
                                          bool desc_qualname,
                                          bool formless,
                                          uint64_t seed)
{
    set_xom_language(language);
    you.mutation[MUT_FORMLESS] = formless ? 1 : 0;

    xom_binder_observation obs;
    obs.item_name = item.name(desc_qualname ? DESC_QUALNAME : DESC_BASENAME,
                              false, false, false);
    REQUIRE_FALSE(obs.item_name.empty());

    uint64_t control_state = 0;
    uint64_t control_count = 0;
    {
        rng::subgenerator control(seed, XOM_RNG_SEQUENCE);
        obs.control_raw = getSpeakString("Xom " + string(key));
        control_state = rng::current_generator().get_state();
        control_count = rng::current_generator().get_count();
    }

    const uint64_t parent_before = rng::peek_uint64();
    {
        rng::subgenerator probe(seed, XOM_RNG_SEQUENCE);
        obs.raw = getSpeakString("Xom " + string(key));
        obs.bound = xom_bind_worn_item_message(obs.raw, obs.item_name,
                                               supports_head);
        REQUIRE_FALSE(obs.bound.empty());
        obs.rng_isolated =
            rng::current_generator().get_state() == control_state
            && rng::current_generator().get_count() == control_count;
    }
    obs.parent_rng_unchanged = rng::peek_uint64() == parent_before;
    return obs;
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 63 EN binder byte-equals legacy replacements across all 13 roots",
                 "[zh-translation][xom][issue-63]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    for (const xom_root_spec &root : xom_worn_item_roots)
    {
        INFO("EN root: " << root.key);
        set_xom_language(lang_t::EN);
        const item_def item = xom_fixture_for_root(root);
        const uint64_t seed =
            find_xom_root_seed(root.key, xom_required_tokens(root));
        REQUIRE(seed != 0);

        const xom_binder_observation obs = observe_xom_binder(
            lang_t::EN, root.key, item, root.supports_head, false, false,
            seed);
        REQUIRE(obs.raw == obs.control_raw);

        // Legacy replacements: "your " + item name, "Your " +
        // uppercase_first, English "head" for the three head roots (normal
        // state). The binder must be byte-identical to them.
        string legacy = replace_all(obs.raw, "@your_item@",
                                    "your " + obs.item_name);
        legacy = replace_all(legacy, "@Your_item@",
                             "Your " + obs.item_name);
        if (root.supports_head)
            legacy = replace_all(legacy, "@head@", "head");
        CHECK(obs.bound == legacy);
        CHECK(obs.bound.find("@") == string::npos);
        CHECK(obs.bound.find("[") == string::npos);
        CHECK(obs.bound.find("]") == string::npos);
        CHECK(obs.rng_isolated);
        CHECK(obs.parent_rng_unchanged);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 63 ZH binder localizes all 13 worn-item roots",
                 "[zh-translation][xom][issue-63]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    for (const xom_root_spec &root : xom_worn_item_roots)
    {
        INFO("ZH root: " << root.key);
        set_xom_language(lang_t::ZH);
        const item_def item = xom_fixture_for_root(root);
        const uint64_t seed =
            find_xom_root_seed(root.key, xom_required_tokens(root));
        REQUIRE(seed != 0);

        const xom_binder_observation obs = observe_xom_binder(
            lang_t::ZH, root.key, item, root.supports_head, false, false,
            seed);
        REQUIRE(obs.raw == obs.control_raw);

        // apply_description(DESC_YOUR) must produce the documented 你的
        // prefix in ZH and the binder must use exactly it.
        const string zh_owned = "你的" + obs.item_name;
        CHECK(apply_description(DESC_YOUR, obs.item_name) == zh_owned);

        string expected = replace_all(obs.raw, "@your_item@", zh_owned);
        expected = replace_all(expected, "@Your_item@", zh_owned);
        if (root.supports_head)
            expected = replace_all(expected, "@head@", "头");
        CHECK(obs.bound == expected);
        CHECK(obs.bound.find("@") == string::npos);
        CHECK(obs.bound.find("[") == string::npos);
        CHECK(obs.bound.find("]") == string::npos);
        CHECK(obs.bound.find("your ") == string::npos);
        CHECK(obs.bound.find("Your ") == string::npos);
        CHECK(obs.bound.find("head") == string::npos);
        CHECK(obs.bound.find("form") == string::npos);
        CHECK(obs.rng_isolated);
        CHECK(obs.parent_rng_unchanged);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 63 head roots render localized head/form in normal and FORMLESS states",
                 "[zh-translation][xom][issue-63]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    for (const xom_root_spec &root : xom_worn_item_roots)
    {
        if (!root.supports_head)
            continue;
        for (const lang_t language : { lang_t::EN, lang_t::ZH })
        {
            INFO("head root: " << root.key << ", language: "
                 << (language == lang_t::ZH ? "zh" : "en"));
            set_xom_language(language);
            const item_def item = xom_fixture_for_root(root);
            const uint64_t seed =
                find_xom_root_seed(root.key, xom_required_tokens(root));
            REQUIRE(seed != 0);

            for (const bool formless : { false, true })
            {
                INFO("formless: " << (formless ? "yes" : "no"));
                const xom_binder_observation obs = observe_xom_binder(
                    language, root.key, item, true, false, formless, seed);
                REQUIRE(obs.raw == obs.control_raw);

                if (language == lang_t::EN)
                {
                    const string en_head = C_("body part", "head");
                    const string en_form = C_("body part", "form");
                    CHECK(en_head == "head");
                    CHECK(en_form == "form");

                    string expected = replace_all(
                        obs.raw, "@your_item@", "your " + obs.item_name);
                    expected = replace_all(expected, "@Your_item@",
                                           "Your " + obs.item_name);
                    expected = replace_all(expected, "@head@",
                                           formless ? "form" : "head");
                    CHECK(obs.bound == expected);
                    CHECK(obs.bound.find("@") == string::npos);
                }
                else
                {
                    const string zh_head = C_("body part", "head");
                    const string zh_form = C_("body part", "form");
                    CHECK(zh_head == "头");
                    CHECK(zh_form == "形体");

                    const string zh_owned = "你的" + obs.item_name;
                    string expected = replace_all(obs.raw, "@your_item@",
                                                  zh_owned);
                    expected = replace_all(expected, "@Your_item@",
                                           zh_owned);
                    expected = replace_all(expected, "@head@",
                                           formless ? zh_form : zh_head);
                    CHECK(obs.bound == expected);
                    CHECK(obs.bound.find("@") == string::npos);
                    CHECK(obs.bound.find("your ") == string::npos);
                    CHECK(obs.bound.find("Your ") == string::npos);
                    CHECK(obs.bound.find("head") == string::npos);
                    CHECK(obs.bound.find("form") == string::npos);
                }
                CHECK(obs.rng_isolated);
                CHECK(obs.parent_rng_unchanged);
            }
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 63 ring root supplies DESC_QUALNAME not the basename",
                 "[zh-translation][xom][issue-63]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    const item_def ring = make_xom_ring();

    for (const lang_t language : { lang_t::EN, lang_t::ZH })
    {
        INFO("ring language: " << (language == lang_t::ZH ? "zh" : "en"));
        set_xom_language(language);
        const string basename = ring.name(DESC_BASENAME, false, false, false);
        const string qualname = ring.name(DESC_QUALNAME, false, false, false);
        REQUIRE_FALSE(qualname.empty());
        REQUIRE(qualname != basename);

        const uint64_t seed = find_xom_root_seed("ring slot",
                                                 { "@Your_item@" });
        REQUIRE(seed != 0);

        const xom_binder_observation obs = observe_xom_binder(
            language, "ring slot", ring, false, true, false, seed);
        REQUIRE(obs.raw == obs.control_raw);
        // The binder must have received the DESC_QUALNAME string.
        REQUIRE(obs.item_name == qualname);

        if (language == lang_t::EN)
        {
            const string expected = replace_all(
                replace_all(obs.raw, "@your_item@", "your " + qualname),
                "@Your_item@", "Your " + qualname);
            CHECK(obs.bound == expected);
            // The qualname-based owner text is present; the bare-basename
            // owner text cannot appear (EN "Your ring" never occurs).
            CHECK(obs.bound.find("Your " + qualname) != string::npos);
            CHECK(obs.bound.find("Your " + basename) == string::npos);
        }
        else
        {
            const string zh_owned = "你的" + qualname;
            const string expected = replace_all(
                replace_all(obs.raw, "@your_item@", zh_owned),
                "@Your_item@", zh_owned);
            CHECK(obs.bound == expected);
            CHECK(obs.bound.find(zh_owned) != string::npos);
            CHECK(obs.bound.find("your ") == string::npos);
            CHECK(obs.bound.find("Your ") == string::npos);
            CHECK(obs.bound.find("@") == string::npos);
        }
        CHECK(obs.rng_isolated);
        CHECK(obs.parent_rng_unchanged);
    }
}

// =============================================================================
// Issue #64 — Xom pseudo-miscast fallback and random body-part display.
// =============================================================================

namespace
{
constexpr uint64_t XOM_BODY_RNG_SEQUENCE = 0x6400640064006400ULL;

bool contains_ascii_alpha(const string &text)
{
    return text.find_first_of(
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != string::npos;
}

void reset_xom_body_player(species_type species, transformation form
                                                = transformation::none)
{
    you = player();
    you.set_position(coord_def(20, 20));
    you.species = species;
    you.form = form;
}

struct body_rng_observation
{
    vector<string> parts;
    uint64_t state;
    uint64_t count;
};

body_rng_observation observe_body_rng(lang_t language, species_type species,
                                      int part_class, uint64_t seed)
{
    set_xom_language(language);
    reset_xom_body_player(species);

    body_rng_observation obs;
    rng::subgenerator scoped_rng(seed, XOM_BODY_RNG_SEQUENCE);
    // Exercise the same plural/singular alternation repeatedly so rejection
    // sampling, rather than a single lucky draw, determines the final state.
    for (int repeat = 0; repeat < 4; ++repeat)
    {
        obs.parts.push_back(random_body_part_name(true, part_class));
        obs.parts.push_back(random_body_part_name(false, part_class));
    }
    obs.state = rng::current_generator().get_state();
    obs.count = rng::current_generator().get_count();
    return obs;
}

uint64_t find_body_part_seed(species_type species, transformation form,
                             bool plural, int part_class,
                             const string &expected)
{
    set_xom_language(lang_t::EN);
    reset_xom_body_player(species, form);
    for (uint64_t seed = 1; seed < 20000; ++seed)
    {
        rng::subgenerator probe(seed, XOM_BODY_RNG_SEQUENCE);
        if (random_body_part_name(plural, part_class) == expected)
            return seed;
    }
    return 0;
}

struct binding_observation
{
    string result;
    uint64_t state;
    uint64_t count;
};

template <typename Binder>
binding_observation observe_binding(lang_t language, species_type species,
                                    uint64_t seed, Binder binder)
{
    set_xom_language(language);
    reset_xom_body_player(species);
    binding_observation obs;
    rng::subgenerator scoped_rng(seed, XOM_BODY_RNG_SEQUENCE);
    obs.result = binder();
    obs.state = rng::current_generator().get_state();
    obs.count = rng::current_generator().get_count();
    return obs;
}

const char * const all_body_tokens =
    "@random_body_part_any_singular@/"
    "@random_body_part_internal_singular@/"
    "@random_body_part_external_singular@/"
    "@random_body_part_any_plural@/"
    "@random_body_part_internal_plural@/"
    "@random_body_part_external_plural@";

string legacy_bind_body_parts(string msg, bool plural)
{
    const char *suffix = plural ? "plural" : "singular";
    msg = replace_all(msg,
        "@random_body_part_any_" + string(suffix) + "@",
        random_body_part_name(plural, BPART_ANY));
    msg = replace_all(msg,
        "@random_body_part_internal_" + string(suffix) + "@",
        random_body_part_name(plural, BPART_INTERNAL));
    msg = replace_all(msg,
        "@random_body_part_external_" + string(suffix) + "@",
        random_body_part_name(plural, BPART_EXTERNAL));
    return msg;
}

monster make_xom_body_monster()
{
    monster mons;
    // Exact fake-monster shape constructed by god_speaks(), the production
    // entry used by Xom's send-in-the-clones speech path.
    mons.type = MONS_PROGRAM_BUG;
    mons.mid = MID_NOBODY;
    mons.hit_points = 1;
    mons.god = GOD_XOM;
    mons.foe = MHITYOU;
    mons.mname = "FAKE GOD MONSTER";
    mons.set_position(you.pos());
    return mons;
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 64 fallback foot and arm preserve EN and localize ZH",
                 "[zh-translation][xom][issue-64]")
{
    init_properties();
    unwind_var<player> restore_player(you);

    set_xom_language(lang_t::EN);
    reset_xom_body_player(SP_HUMAN);
    CHECK(string(T_("Nothing appears to happen... Ominous!"))
          == "Nothing appears to happen... Ominous!");
    CHECK(you.foot_name(false) == "foot");
    CHECK(you.foot_name(true) == "feet");
    you.mutation[MUT_HOOVES] = 3;
    CHECK(you.foot_name(false) == "hoof");
    CHECK(you.foot_name(true) == "hooves");
    reset_xom_body_player(SP_NAGA);
    CHECK(you.foot_name(false) == "underbelly");
    CHECK(you.arm_name(false) == "scaled arm");
    CHECK(you.arm_name(true) == "scaled arms");
    you.species = SP_HUMAN;
    you.form = transformation::death;
    CHECK(you.arm_name(false) == "fossilised arm");
    CHECK(you.arm_name(true) == "fossilised arms");

    set_xom_language(lang_t::ZH);
    reset_xom_body_player(SP_HUMAN);
    CHECK(string(T_("Nothing appears to happen... Ominous!"))
          == "似乎什么都没有发生……不祥之兆！");
    CHECK(you.foot_name(false) == "脚");
    CHECK(you.foot_name(true) == "脚");
    you.mutation[MUT_HOOVES] = 3;
    CHECK(you.foot_name(false) == "蹄");
    CHECK(you.foot_name(true) == "蹄");
    reset_xom_body_player(SP_NAGA);
    CHECK(you.foot_name(false) == "腹部");
    CHECK(you.arm_name(false) == "鳞片覆盖的手臂");
    CHECK(you.arm_name(true) == "鳞片覆盖的手臂");
    you.species = SP_HUMAN;
    you.form = transformation::death;
    CHECK(you.arm_name(false) == "化石般的手臂");
    CHECK(you.arm_name(true) == "化石般的手臂");
}

TEST_CASE("zh: monster body-part names localize while EN stays canonical",
          "[zh-translation][body-part]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language,
                                   language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    init_monsters();

    struct part_case
    {
        monster_type type;
        const char *en;
        const char *zh;
        bool hand;
    };
    const part_case cases[] = {
        { MONS_HOUND,     "front paw", "前爪",   true  },
        { MONS_HOUND,     "paw",       "爪",     false },
        { MONS_SCORPION,  "pincer",    "螯钳",   true  },
        { MONS_ADDER,     "tail",      "尾巴",   false },
        { MONS_BAT,       "claw",      "爪",     false },
        { MONS_BAT,       "wing",      "翅膀",   true  },
        { MONS_PLANT,     "root",      "根部",   false },
        { MONS_ORC,       "hand",      "手",     true  },
    };

    for (const part_case &test : cases)
    {
        monster mons;
        mons.type = test.type;
        const string got = test.hand ? mons.hand_name(false)
                                     : mons.foot_name(false);
        INFO("type=" << test.type << " hand=" << test.hand);
        CHECK(got == (zh ? test.zh : test.en));
    }
}

TEST_CASE("zh: merged slime size stays visible in monster names",
          "[zh-translation][monster-name][slime]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language,
                                   language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    init_monsters();

    struct slime_case
    {
        int size;
        const char *en;
        const char *zh;
    };
    const slime_case cases[] = {
        { 1, "slime creature",           "史莱姆生物" },
        { 2, "large slime creature",     "大型史莱姆生物" },
        { 3, "very large slime creature", "超大型史莱姆生物" },
        { 4, "enormous slime creature",  "巨型史莱姆生物" },
        { 5, "titanic slime creature",   "泰坦级史莱姆生物" },
    };

    for (const slime_case &test : cases)
    {
        monster_info mi(MONS_SLIME_CREATURE);
        mi.slime_size = test.size;
        INFO("blob_size=" << test.size);
        CHECK(mi.common_name(DESC_PLAIN) == (zh ? test.zh : test.en));
    }
}

TEST_CASE("zh: dynamic monster name modifiers stay localized",
          "[zh-translation][monster-name]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language,
                                   language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    init_monsters();
    init_properties();

    // Draconian job colour: the base colour is dynamic, not part of the
    // job's static monster name.
    {
        monster_info mi(MONS_DRACONIAN_KNIGHT, MONS_RED_DRACONIAN);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "红龙人骑士" : "red draconian knight"));
    }

    // Ugly thing colour changes with its current attack/resistance set.
    {
        monster_info mi(MONS_UGLY_THING);
        mi._colour = RED;
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "红色丑陋之物" : "red ugly thing"));
    }

    // Xom battleshape geometry names.
    struct shape_case
    {
        int number;
        const char *en;
        const char *zh;
    };
    const shape_case shapes[] = {
        { 0, "battlepyramid",       "战斗金字塔" },
        { 2, "battlecube",          "战斗立方" },
        { 4, "battleoctahedron",    "战斗八面体" },
        { 6, "battledodecahedron",  "战斗十二面体" },
        { 7, "battlebifrustum",     "战斗双棱台" },
    };
    for (const shape_case &shape : shapes)
    {
        monster_info mi(MONS_CHAOS_BATTLESHAPE);
        mi.number = shape.number;
        INFO("battleshape number=" << shape.number);
        CHECK(mi.common_name(DESC_PLAIN) == (zh ? shape.zh : shape.en));
    }

    // Mannequins keep their base species and add a localized suffix.
    {
        monster_info mi(MONS_MANNEQUIN, MONS_ORC);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "兽人人偶" : "orc mannequin"));
    }

    // Animated weapon and armour names include the defining item.
    const auto make_item = [](object_class_type base_type, int sub_type)
    {
        item_def item;
        item.base_type = base_type;
        item.sub_type = sub_type;
        item.quantity = 1;
        item.flags |= ISFLAG_IDENTIFIED;
        return item;
    };

    {
        monster_info mi(MONS_DANCING_WEAPON);
        mi.inv[MSLOT_WEAPON].reset(
            new item_def(make_item(OBJ_WEAPONS, WPN_LONG_SWORD)));
        const string item_name = mi.inv[MSLOT_WEAPON]->name(DESC_PLAIN);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "舞动的" + item_name : "dancing " + item_name));
    }

    {
        monster_info mi(MONS_SPECTRAL_WEAPON);
        mi.inv[MSLOT_WEAPON].reset(
            new item_def(make_item(OBJ_WEAPONS, WPN_LONG_SWORD)));
        const string item_name = mi.inv[MSLOT_WEAPON]->name(DESC_PLAIN);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "灵体" + item_name : "dancing " + item_name));
    }

    {
        monster_info mi(MONS_ARMOUR_ECHO);
        mi.inv[MSLOT_ARMOUR].reset(
            new item_def(make_item(OBJ_ARMOUR, ARM_PLATE_ARMOUR)));
        const string item_name = mi.inv[MSLOT_ARMOUR]->name(DESC_PLAIN);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "回响的" + item_name : "echoed " + item_name));
    }

    {
        monster_info mi(MONS_HAUNTED_ARMOUR);
        mi.inv[MSLOT_ARMOUR].reset(
            new item_def(make_item(OBJ_ARMOUR, ARM_PLATE_ARMOUR)));
        const string item_name = mi.inv[MSLOT_ARMOUR]->name(DESC_QUALNAME);
        CHECK(mi.common_name(DESC_PLAIN)
              == (zh ? "怨灵" + item_name : "haunted " + item_name));
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 64 body RNG topology is language invariant for all classes and plural skins",
                 "[zh-translation][xom][issue-64]")
{
    init_properties();
    unwind_var<player> restore_player(you);

    const species_type skin_species[] = {
        SP_NAGA, SP_TENGU, SP_MUMMY, SP_REVENANT
    };
    const int part_classes[] = {
        BPART_INTERNAL, BPART_EXTERNAL, BPART_ANY
    };

    for (const species_type species : skin_species)
    {
        for (const int part_class : part_classes)
        {
            INFO("species=" << static_cast<int>(species)
                 << ", class=" << part_class);
            const body_rng_observation en = observe_body_rng(
                lang_t::EN, species, part_class, 0x64b0d1ULL);
            const body_rng_observation zh = observe_body_rng(
                lang_t::ZH, species, part_class, 0x64b0d1ULL);
            REQUIRE(en.parts.size() == zh.parts.size());
            CHECK(en.state == zh.state);
            CHECK(en.count == zh.count);
            for (const string &part : zh.parts)
            {
                CHECK_FALSE(part.empty());
                CHECK_FALSE(contains_ascii_alpha(part));
                CHECK(part.find('@') == string::npos);
            }
        }
    }

    const struct
    {
        species_type species;
        const char *english;
        const char *chinese;
    } skin_cases[] = {
        { SP_NAGA, "scales", "鳞片" },
        { SP_TENGU, "feathers", "羽毛" },
        { SP_MUMMY, "bandages", "绷带" },
        { SP_REVENANT, "bones", "骨骼" },
    };

    for (const auto &skin : skin_cases)
    {
        INFO("skin species=" << static_cast<int>(skin.species));
        const uint64_t seed = find_body_part_seed(
            skin.species, transformation::none, true, BPART_EXTERNAL,
            skin.english);
        REQUIRE(seed != 0);
        const body_rng_observation en = observe_body_rng(
            lang_t::EN, skin.species, BPART_EXTERNAL, seed);
        const body_rng_observation zh = observe_body_rng(
            lang_t::ZH, skin.species, BPART_EXTERNAL, seed);
        // The first draw is the specifically selected plural skin candidate;
        // all subsequent rejection draws must still leave identical topology.
        CHECK(en.parts.front() == skin.english);
        CHECK(zh.parts.front() == skin.chinese);
        CHECK(en.state == zh.state);
        CHECK(en.count == zh.count);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 64 fixed form and skin candidates localize at the body-part sink",
                 "[zh-translation][xom][issue-64]")
{
    init_properties();
    unwind_var<player> restore_player(you);

    const struct
    {
        species_type species;
        transformation form;
        bool plural;
        int part_class;
        const char *english;
        const char *chinese;
    } cases[] = {
        { SP_HUMAN, transformation::none, false, BPART_INTERNAL,
          "soul", "灵魂" },
        { SP_HUMAN, transformation::jelly, false, BPART_EXTERNAL,
          "jelly", "胶质" },
        { SP_NAGA, transformation::none, true, BPART_EXTERNAL,
          "scales", "鳞片" },
    };

    for (const auto &test : cases)
    {
        INFO("candidate=" << test.english);
        const uint64_t seed = find_body_part_seed(
            test.species, test.form, test.plural, test.part_class,
            test.english);
        REQUIRE(seed != 0);

        set_xom_language(lang_t::EN);
        reset_xom_body_player(test.species, test.form);
        string en;
        uint64_t en_state;
        uint64_t en_count;
        {
            rng::subgenerator scoped_rng(seed, XOM_BODY_RNG_SEQUENCE);
            en = random_body_part_name(test.plural, test.part_class);
            en_state = rng::current_generator().get_state();
            en_count = rng::current_generator().get_count();
        }

        set_xom_language(lang_t::ZH);
        reset_xom_body_player(test.species, test.form);
        string zh;
        uint64_t zh_state;
        uint64_t zh_count;
        {
            rng::subgenerator scoped_rng(seed, XOM_BODY_RNG_SEQUENCE);
            zh = random_body_part_name(test.plural, test.part_class);
            zh_state = rng::current_generator().get_state();
            zh_count = rng::current_generator().get_count();
        }

        CHECK(en == test.english);
        CHECK(zh == test.chinese);
        CHECK(en_state == zh_state);
        CHECK(en_count == zh_count);
        CHECK_FALSE(contains_ascii_alpha(zh));
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 64 pseudo brain and monster replacement paths preserve binding order",
                 "[zh-translation][xom][issue-64]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    const uint64_t seed = 0x64b1adULL;

    for (const lang_t language : { lang_t::EN, lang_t::ZH })
    {
        INFO("language=" << (language == lang_t::ZH ? "zh" : "en"));

        const binding_observation pseudo = observe_binding(
            language, SP_NAGA, seed, [] {
                string result = xom_bind_pseudo_body_parts(
                    all_body_tokens, false);
                return xom_bind_pseudo_body_parts(result, true);
            });
        const binding_observation pseudo_control = observe_binding(
            language, SP_NAGA, seed, [] {
                string result = legacy_bind_body_parts(all_body_tokens, false);
                return legacy_bind_body_parts(result, true);
            });
        CHECK(pseudo.result == pseudo_control.result);
        CHECK(pseudo.state == pseudo_control.state);
        CHECK(pseudo.count == pseudo_control.count);
        CHECK(pseudo.result.find("@random_body_part") == string::npos);

        const string branch = language == lang_t::ZH ? " [左|右]"
                                                     : " [left|right]";
        const string brain_input = string(all_body_tokens) + branch;
        const binding_observation brain = observe_binding(
            language, SP_NAGA, seed, [&brain_input] {
                return xom_bind_brain_drain_body_parts(brain_input);
            });
        const binding_observation brain_control = observe_binding(
            language, SP_NAGA, seed, [&brain_input] {
                string result = legacy_bind_body_parts(brain_input, false);
                result = legacy_bind_body_parts(result, true);
                return maybe_pick_random_substring(result);
            });
        CHECK(brain.result == brain_control.result);
        CHECK(brain.state == brain_control.state);
        CHECK(brain.count == brain_control.count);
        CHECK(brain.result.find("@random_body_part") == string::npos);
        CHECK(brain.result.find('[') == string::npos);

        const monster mons = make_xom_body_monster();
        const binding_observation mon = observe_binding(
            language, SP_NAGA, seed, [&brain_input, &mons] {
                return do_mon_str_replacements(brain_input, mons, S_SILENT);
            });
        const binding_observation mon_control = observe_binding(
            language, SP_NAGA, seed, [&brain_input] {
                string result = maybe_pick_random_substring(brain_input);
                result = legacy_bind_body_parts(result, false);
                return legacy_bind_body_parts(result, true);
            });
        // Production monster text passes through strip_cjk_spaces();
        // normalize the legacy control the same way for this parity check.
        CHECK(strip_cjk_spaces(mon.result)
              == strip_cjk_spaces(mon_control.result));
        CHECK(mon.state == mon_control.state);
        CHECK(mon.count == mon_control.count);
        CHECK(mon.result.find("@random_body_part") == string::npos);
        CHECK(mon.result.find('[') == string::npos);

        const binding_observation no_token = observe_binding(
            language, SP_NAGA, seed, [&mons] {
                return do_mon_str_replacements("plain body text", mons,
                                               S_SILENT);
            });
        CHECK(no_token.result == "plain body text");
        CHECK(no_token.count == 0);

        if (language == lang_t::ZH)
        {
            CHECK_FALSE(contains_ascii_alpha(pseudo.result));
            CHECK_FALSE(contains_ascii_alpha(brain.result));
            CHECK_FALSE(contains_ascii_alpha(mon.result));
            CHECK(brain.result.find('@') == string::npos);
            CHECK(mon.result.find('@') == string::npos);
        }
    }
}

// =============================================================================
// Issue #65 — Xom dragon-armour classification must use canonical identity.
// =============================================================================

namespace
{
struct xom_dragon_armour_case
{
    armour_type type;
    const char *english;
    const char *chinese;
};

const xom_dragon_armour_case xom_dragon_armours[] = {
    { ARM_FIRE_DRAGON_ARMOUR,        "+0 fire dragon scales",       "+0 火龙鳞甲" },
    { ARM_ICE_DRAGON_ARMOUR,         "+0 ice dragon scales",        "+0 冰龙鳞甲" },
    { ARM_STEAM_DRAGON_ARMOUR,       "+0 steam dragon scales",      "+0 蒸汽龙鳞甲" },
    { ARM_ACID_DRAGON_ARMOUR,        "+0 acid dragon scales",       "+0 酸龙鳞甲" },
    { ARM_STORM_DRAGON_ARMOUR,       "+0 storm dragon scales",      "+0 风暴龙鳞甲" },
    { ARM_GOLDEN_DRAGON_ARMOUR,      "+0 golden dragon scales",     "+0 金龙鳞甲" },
    { ARM_SWAMP_DRAGON_ARMOUR,       "+0 swamp dragon scales",      "+0 沼泽龙鳞甲" },
    { ARM_PEARL_DRAGON_ARMOUR,       "+0 pearl dragon scales",      "+0 珍珠龙鳞甲" },
    { ARM_SHADOW_DRAGON_ARMOUR,      "+0 shadow dragon scales",     "+0 暗影龙鳞甲" },
    { ARM_QUICKSILVER_DRAGON_ARMOUR, "quicksilver dragon scales", "水银龙鳞甲" },
};

struct xom_armour_candidate_observation
{
    string key;
    string item_name;
    string raw;
    string bound;
    size_t candidate_count;
    uint64_t state;
    uint64_t count;
    bool classifier_rng_unchanged;
    bool parent_rng_unchanged;
};

xom_armour_candidate_observation observe_xom_armour_candidate(
    lang_t language, const item_def &item, uint64_t seed)
{
    set_xom_language(language);

    xom_armour_candidate_observation obs;
    obs.item_name = item.name(DESC_BASENAME, false, false, false);
    obs.candidate_count = 0;

    const uint64_t parent_before = rng::peek_uint64();
    {
        rng::subgenerator scoped_rng(seed, XOM_RNG_SEQUENCE);
        const uint64_t classifier_state = rng::current_generator().get_state();
        const uint64_t classifier_count = rng::current_generator().get_count();

        obs.key = xom_body_armour_speech_key(item);
        obs.classifier_rng_unchanged =
            rng::current_generator().get_state() == classifier_state
            && rng::current_generator().get_count() == classifier_count;

        if (!obs.key.empty())
        {
            ++obs.candidate_count;
            obs.raw = getSpeakString("Xom " + obs.key);
            REQUIRE_FALSE(obs.raw.empty());
            obs.bound = xom_bind_worn_item_message(obs.raw, obs.item_name,
                                                   false);
        }
        obs.state = rng::current_generator().get_state();
        obs.count = rng::current_generator().get_count();
    }
    obs.parent_rng_unchanged = rng::peek_uint64() == parent_before;
    return obs;
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 65 body armour keys cover current compat and non-dragon subtypes",
                 "[zh-translation][xom][issue-65]")
{
    init_monsters();
    init_properties();

    for (const xom_dragon_armour_case &test : xom_dragon_armours)
    {
        INFO("current dragon armour subtype=" << static_cast<int>(test.type));
        const item_def item = make_xom_armour(test.type);
        CHECK_FALSE(item_type_removed(OBJ_ARMOUR, test.type));
        REQUIRE(armour_type_is_hide(test.type));
        CHECK(mons_genus(monster_for_hide(test.type)) == MONS_DRAGON);
        CHECK(xom_body_armour_speech_key(item) == "dragon armour");
    }

#if TAG_MAJOR_VERSION == 34
    const armour_type removed_dragon_hides[] = {
        ARM_FIRE_DRAGON_HIDE,
        ARM_ICE_DRAGON_HIDE,
        ARM_STEAM_DRAGON_HIDE,
        ARM_ACID_DRAGON_HIDE,
        ARM_STORM_DRAGON_HIDE,
        ARM_GOLDEN_DRAGON_HIDE,
        ARM_SWAMP_DRAGON_HIDE,
        ARM_PEARL_DRAGON_HIDE,
        ARM_SHADOW_DRAGON_HIDE,
        ARM_QUICKSILVER_DRAGON_HIDE,
    };
    for (const armour_type type : removed_dragon_hides)
    {
        INFO("removed dragon hide subtype=" << static_cast<int>(type));
        const item_def item = make_xom_armour(type);
        CHECK(item_type_removed(OBJ_ARMOUR, type));
        CHECK_FALSE(armour_type_is_hide(type));
        CHECK(xom_body_armour_speech_key(item).empty());
    }
#endif

    const struct
    {
        armour_type type;
        const char *key;
    } non_dragon_cases[] = {
        { ARM_ANIMAL_SKIN,          "animal skin" },
        { ARM_LEATHER_ARMOUR,       "leather armour" },
        { ARM_ROBE,                 "robe" },
        { ARM_RING_MAIL,            "metal armour" },
        { ARM_SCALE_MAIL,           "metal armour" },
        { ARM_CHAIN_MAIL,           "metal armour" },
        { ARM_PLATE_ARMOUR,         "metal armour" },
        { ARM_TROLL_LEATHER_ARMOUR, "" },
        { ARM_CRYSTAL_PLATE_ARMOUR, "" },
    };
    for (const auto &test : non_dragon_cases)
    {
        INFO("non-dragon armour subtype=" << static_cast<int>(test.type));
        const item_def item = make_xom_armour(test.type);
        CHECK(xom_body_armour_speech_key(item) == test.key);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: issue 65 dragon candidates keep EN ZH names and RNG topology aligned",
                 "[zh-translation][xom][issue-65]")
{
    init_monsters();
    init_properties();
    constexpr uint64_t seed = 0x6500650065006500ULL;

    for (const xom_dragon_armour_case &test : xom_dragon_armours)
    {
        INFO("dragon armour subtype=" << static_cast<int>(test.type));
        const item_def item = make_xom_armour(test.type);
        const xom_armour_candidate_observation en =
            observe_xom_armour_candidate(lang_t::EN, item, seed);
        const xom_armour_candidate_observation zh =
            observe_xom_armour_candidate(lang_t::ZH, item, seed);

        CHECK(en.key == "dragon armour");
        CHECK(zh.key == en.key);
        CHECK(en.candidate_count == 1);
        CHECK(zh.candidate_count == en.candidate_count);
        CHECK(en.item_name == test.english);
        CHECK(zh.item_name == test.chinese);
        CHECK(en.raw == "The scales on @your_item@ wiggle briefly.");
        CHECK(zh.raw == "@your_item@ 上的鳞片短暂地扭动了一下。");
        CHECK(en.bound == "The scales on your " + string(test.english)
                          + " wiggle briefly.");
        CHECK(zh.bound == "你的" + string(test.chinese)
                          + " 上的鳞片短暂地扭动了一下。");
        CHECK(en.bound.find('@') == string::npos);
        CHECK(zh.bound.find('@') == string::npos);
        CHECK(en.classifier_rng_unchanged);
        CHECK(zh.classifier_rng_unchanged);
        CHECK(en.state == zh.state);
        CHECK(en.count == zh.count);
        CHECK(en.count > 0);
        CHECK(en.parent_rng_unchanged);
        CHECK(zh.parent_rng_unchanged);
    }
}

// =============================================================================
// Issue #67 — decorlines species prefix lookup identity (I67-CODE-006).
//
// directn.cc::_walk_on_decor queries food-cache keys with a form wiz_name
// prefix, then a species raw-name prefix, then the bare key. The species
// prefix must stay the English raw name in ZH mode too: the canonical
// TextDB keys (EN and ZH decorlines.txt) are English, so a localized
// prefix (e.g. "小精灵 fruit cache") can never match and all 29 species
// cache keys would silently fall back to the generic line.
// =============================================================================

namespace
{
bool contains_non_ascii(const string &text)
{
    for (unsigned char c : text)
        if (c >= 0x80)
            return true;
    return false;
}
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: decorlines cache lookup resolves through the production chain",
                 "[zh-translation][decorlines][issue-67]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    struct decor_cache_case
    {
        species_type species;
        transformation form;
        const char *english_raw_name;
        const char *lookup;
        decor_cache_hit expected_hit;
    };
    const array<decor_cache_case, 3> cases = {{
        // form-hit: the serpent form wiz_name "amphisbaena" prefixes the
        // canonical key before any species prefix is tried.
        { SP_SPRIGGAN, transformation::serpent, "Spriggan", "fruit cache",
          decor_cache_hit::form },
        // species-hit: the "none" form misses, then the raw English
        // species name hits the canonical key.
        { SP_SPRIGGAN, transformation::none, "Spriggan", "fruit cache",
          decor_cache_hit::species },
        // generic-fallback: Armataur has no cache key, so the bare
        // generic key resolves the line.
        { SP_ARMATAUR, transformation::none, "Armataur", "fruit cache",
          decor_cache_hit::generic },
    }};

    for (const decor_cache_case &test : cases)
    {
        INFO("species=" << test.english_raw_name
             << " form=" << static_cast<int>(test.form)
             << " lookup=" << test.lookup);
        you.species = test.species;
        you.form = test.form;

        // The raw plain name is the English lookup identity even under ZH.
        REQUIRE(species::name(you.species, species::SPNAME_PLAIN, true)
                == test.english_raw_name);

        // Real production chain: decor_cache_lookup() is the exact helper
        // directn.cc::_walk_on_decor calls, and the hit proves which
        // branch resolved the key. If the species prefix were reverted
        // to raw=false, the localized key would miss and the chain would
        // silently fall back to the generic line - the hit assertion
        // below then fails even though a Chinese line is returned.
        string line;
        decor_cache_hit hit = decor_cache_hit::none;
        {
            rng::subgenerator scoped_rng(
                0x6701000000000000ULL + static_cast<uint64_t>(test.species),
                0x6702000000000000ULL);
            const decor_cache_result result =
                decor_cache_lookup(test.lookup);
            line = result.line;
            hit = result.hit;
        }
        INFO("hit=" << static_cast<int>(hit) << " line=" << line);
        REQUIRE(hit == test.expected_hit);
        REQUIRE_FALSE(line.empty());
        REQUIRE(contains_non_ascii(line));

        // The bare generic key is the documented final fallback and must
        // exist in ZH as well.
        string generic;
        {
            rng::subgenerator scoped_rng(
                0x6703000000000000ULL + static_cast<uint64_t>(test.species),
                0x6704000000000000ULL);
            generic = getMiscString(test.lookup);
        }
        INFO("generic=" << generic);
        REQUIRE_FALSE(generic.empty());

        // Anti-regression: the localized species prefix key (what
        // raw=false produces under ZH) must not match any TextDB key, so
        // reverting the consumer to species::name(you.species) fails here.
        const string localized_key =
            string(species::name(test.species)) + " " + test.lookup;
        INFO("localized key=" << localized_key);
        REQUIRE(getMiscString(localized_key) == "");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: sparkling fountain checks the actual worshipped god",
                 "[zh-translation][decorlines][speech-rereview]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));

    for (const lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh"
                                                                : nullptr);
        for (const god_type god : {GOD_NO_GOD, GOD_ZIN, GOD_CHEIBRIADOS})
        {
            you.religion = god;
            bool saw_sip = false;
            bool saw_refusal = false;
            for (uint64_t seed = 1; seed <= 64; ++seed)
            {
                rng::subgenerator sample(seed, 0xdec011ae20261101ULL);
                const string text = getMiscString(
                    "default peaceful fountain_sparkling");
                INFO("god=" << god << " language=" << int(language)
                     << " seed=" << seed << " text=" << text);
                REQUIRE_FALSE(text.empty());
                REQUIRE(text.find("{{") == string::npos);
                const bool sip = text.find(language == lang_t::ZH
                    ? "喝了一小口" : "take a small sip") != string::npos;
                const bool refusal = text.find(language == lang_t::ZH
                    ? "决定不喝" : "decide not to drink") != string::npos;
                saw_sip |= sip;
                saw_refusal |= refusal;
                if (god != GOD_NO_GOD)
                    CHECK_FALSE(sip);
            }
            CHECK(saw_refusal);
            CHECK(saw_sip == (god == GOD_NO_GOD));
            CHECK(you.religion == god);
        }
    }
}

// =============================================================================
// Issue #69 — ShoutDB lookup identity (I69-R4-CODE-001 / I69-R5-CODE-001).
//
// shout.cc::_shout_key builds the monster shout key from
// mons_type_name(mc, DESC_DBNAME), which under ZH returns the localized
// monster name (zh_monster_name); the shout.txt keys are English in every
// language, so a localized key can never match and every monster shout
// silently falls back to the default region. The key must use the
// canonical English accessor mons_type_name_en(). The same defect exists
// on the SpeakDB species-insult path: do_mon_str_replacements() feeds
// _get_species_insult() with the localized foe genus (species::name(...,
// SPNAME_GENUS) for players, mons_type_name(mons_genus(...), DESC_PLAIN)
// for monsters), so "insult <genus> <type>" becomes a Chinese key and
// every species-specific insult silently falls back to the generic ones.
// The canonical genus (raw=true / mons_type_name_en) is the lookup
// identity; the localized genus stays a display token.
//
// I69-R5-CODE-001: the tests drive the real production seams with real
// actor state instead of rebuilding the keys by hand: _shout_key() is the
// exact function monster_shout() calls, and do_mon_str_replacements() is
// exercised with a real player foe (hostile monster with foe == MHITYOU,
// the monster constructor default) and with real monster foes placed in
// env.mons slots through the production allocator. A revert of any
// production accessor to the localized one changes the DB keys under ZH
// and fails the assertions below even though every resolved line still
// contains Chinese text.
// =============================================================================

namespace
{
// I69-R5-CODE-001 shared body for the ShoutDB seam; runs under both
// display languages.  `zh` selects the language-specific expectations.
void check_shout_key_production_chain(bool zh)
{
    init_monsters();
    init_mon_name_cache();

    struct shout_key_case
    {
        monster_type type;
        const char *english_db_name;
        bool resolves_in_db; // the key resolves a shout.txt entry
    };
    const array<shout_key_case, 4> cases = {{
        // A simple VISUAL-only entry.
        { MONS_MOTH_OF_WRATH, "moth of wrath", true },
        // Another plain entry, from a different creature family.
        { MONS_BALLISTOMYCETE_SPORE, "ballistomycete spore", true },
        // The imp chain: the English key drives the @imp@ recursion.
        { MONS_IRON_IMP, "iron imp", true },
        // Special branch: pandemonium lords use the fixed key, never the
        // monster DB name.  shout.txt has no "pandemonium lord" entry, so
        // monster_shout() resolves it through the glyph/default fallback;
        // only the seam key is pinned here.
        { MONS_PANDEMONIUM_LORD, "pandemonium lord", false },
    }};

    for (const shout_key_case &test : cases)
    {
        INFO("monster=" << test.english_db_name);

        // Real producer: monster_shout() calls _shout_key(mons); the
        // monster object drives the seam exactly as the production
        // consumer does.
        monster mons;
        mons.type = test.type;
        const string key = _shout_key(mons);
        REQUIRE(key == test.english_db_name);
        REQUIRE_FALSE(contains_non_ascii(key));

        if (!test.resolves_in_db)
            continue;

        // The DB lookup with the seam-selected key must resolve the line
        // in the current display language (the ZH shout.txt keeps
        // English keys with Chinese bodies).
        string line;
        {
            rng::subgenerator scoped_rng(
                0x6901000000000000ULL + static_cast<uint64_t>(test.type),
                0x6902000000000000ULL);
            line = getShoutString(key, " seen");
        }
        INFO("shout line=" << line);
        REQUIRE_FALSE(line.empty());
        if (zh)
            REQUIRE(contains_non_ascii(line));

        // The display-mode DESC_DBNAME name is localized under ZH; a
        // revert of _shout_key() to mons_type_name() would query this
        // Chinese string and silently fall back to the default region.
        const string localized_db_name =
            mons_type_name(test.type, DESC_DBNAME);
        if (zh)
        {
            INFO("localized db name=" << localized_db_name);
            REQUIRE(contains_non_ascii(localized_db_name));
            string localized_lookup;
            {
                rng::subgenerator scoped_rng(
                    0x6903000000000000ULL + static_cast<uint64_t>(test.type),
                    0x6904000000000000ULL);
                localized_lookup =
                    getShoutString(localized_db_name, " seen");
            }
            INFO("localized lookup=" << localized_lookup);
            REQUIRE(localized_lookup.empty());
        }
        else
            REQUIRE(localized_db_name == test.english_db_name);
    }
}

// RAII holder for one real monster placed in an env.mons slot through the
// production allocator, restoring the affected env/player state on exit.
struct scoped_env_monster_slot
{
    const coord_def pos;
    const unsigned short old_mgrid;
    const int old_max_mon_index;
    const uint32_t old_last_mid;
    map<uint32_t, unsigned short> old_mid_cache;
    monster *placed;

    explicit scoped_env_monster_slot(const coord_def &p)
        : pos(p), old_mgrid(env.mgrid(p)),
          old_max_mon_index(env.max_mon_index),
          old_last_mid(you.last_mid),
          old_mid_cache(env.mid_cache), placed(nullptr)
    {
    }

    ~scoped_env_monster_slot()
    {
        if (placed)
        {
            env.mid_cache.erase(placed->mid);
            placed->reset();
        }
        env.mgrid(pos) = old_mgrid;
        env.max_mon_index = old_max_mon_index;
        you.last_mid = old_last_mid;
        env.mid_cache = old_mid_cache;
    }

    monster *place(monster_type type)
    {
        placed = get_free_monster();
        if (!placed)
            return nullptr;
        placed->type = type;
        placed->set_hit_dice(1);
        placed->hit_points = placed->max_hit_points = 5;
        placed->speed = 10;
        placed->base_attitude = ATT_HOSTILE;
        placed->behaviour = BEH_SEEK;
        placed->set_position(pos);
        placed->set_new_monster_id();
        env.mgrid(pos) = placed->mindex();
        return placed;
    }
};

// Mirrors mon-util.cc::_get_species_insult's RNG consumption for one
// feed: the species-specific SpeakDB entry when present, otherwise the
// generic fallback entry. The production chain evaluates all three
// feeds (adj1, adj2, noun) eagerly as replace_all() arguments, so tests
// that assert on the adj2/noun feed must replay the earlier draws first.
string species_insult_at_consumed_position(const string &species,
                                           const string &type)
{
    string lookup = "insult " + species + " " + type;
    string line = getSpeakString(lowercase(lookup));
    if (line.empty())
        line = getSpeakString("insult general " + type);
    return line;
}

// I69-R5-CODE-001 shared body for the SpeakDB species-insult seam; runs
// under both display languages.
void check_species_insult_production_chain(bool zh)
{
    init_monsters();
    init_properties();

    unwind_var<player> restore_player(you);
    you = player();
    you.set_position(coord_def(20, 20));

    // --- Player-foe path: for a hostile monster with foe == MHITYOU (the
    // monster constructor default) do_mon_str_replacements() resolves the
    // foe to the player and feeds the canonical English genus
    // species::name(SP_DEEP_ELF, SPNAME_GENUS, true) == "Elf" to
    // _get_species_insult(), which must select the species-specific
    // "insult elf adj1" SpeakDB entry.
    REQUIRE(species::name(SP_DEEP_ELF, species::SPNAME_GENUS, true)
            == "Elf");
    you.species = SP_DEEP_ELF;

    monster speaker;
    speaker.type = MONS_ORC;

    string player_result;
    {
        rng::subgenerator scoped_rng(0x690b000000000000ULL,
                                     0x690c000000000000ULL);
        player_result = do_mon_str_replacements("@species_insult_adj1@",
                                                speaker, S_SHOUT);
    }
    INFO("player-foe species insult=" << player_result);
    REQUIRE_FALSE(player_result.empty());
    if (zh)
        REQUIRE(contains_non_ascii(player_result));

    // Same RNG state, same key: the production result must be exactly
    // the elf-specific entry (the adj1 feed is the first draw of the
    // eager adj1/adj2/noun sequence), and that entry must differ from
    // the generic fallback line, so a revert to the localized or
    // raw=false genus (or a missing canonical feed) would select the
    // generic line and fail the equality below.
    string elf_insult;
    string generic_adj1;
    {
        rng::subgenerator scoped_rng(0x690b000000000000ULL,
                                     0x690c000000000000ULL);
        elf_insult = species_insult_at_consumed_position("Elf", "adj1");
    }
    {
        rng::subgenerator scoped_rng(0x690b000000000000ULL,
                                     0x690c000000000000ULL);
        generic_adj1 = getSpeakString("insult general adj1");
    }
    INFO("elf insult=" << elf_insult);
    INFO("generic adj1=" << generic_adj1);
    REQUIRE_FALSE(elf_insult.empty());
    REQUIRE_FALSE(generic_adj1.empty());
    REQUIRE(elf_insult != generic_adj1);
    REQUIRE(player_result == elf_insult);

    // Species-genus display split: the felid genus display is localized
    // under ZH (T_("Cat") == 猫) while the raw identity stays "Cat"; the
    // localized genus is a display token and must never become a SpeakDB
    // key.
    REQUIRE(species::name(SP_FELID, species::SPNAME_GENUS, true) == "Cat");
    const string localized_player_genus =
        species::name(SP_FELID, species::SPNAME_GENUS);
    INFO("localized player genus=" << localized_player_genus);
    if (zh)
    {
        REQUIRE(contains_non_ascii(localized_player_genus));
        REQUIRE(localized_player_genus
                != species::name(SP_FELID, species::SPNAME_GENUS, true));
        string felid_miss;
        {
            rng::subgenerator scoped_rng(0x690d000000000000ULL,
                                         0x690e000000000000ULL);
            string felid_lookup = "insult "
                + localized_player_genus + " adj1";
            felid_miss = getSpeakString(lowercase(felid_lookup));
        }
        INFO("felid localized key lookup=" << felid_miss);
        REQUIRE(felid_miss.empty());
    }

    // --- Monster-foe path: a real mummy in an env.mons slot is the
    // speaker's foe; production feeds
    // mons_type_name_en(mons_genus(MONS_MUMMY), DESC_PLAIN) == "mummy"
    // and must select "insult mummy adj2".
    REQUIRE(mons_type_name_en(mons_genus(MONS_MUMMY), DESC_PLAIN)
            == "mummy");
    {
        scoped_env_monster_slot slot(coord_def(20, 21));
        monster *foe_mons = slot.place(MONS_MUMMY);
        REQUIRE(foe_mons != nullptr);

        monster speaker_mummy;
        speaker_mummy.type = MONS_ORC_WARRIOR;
        speaker_mummy.foe = foe_mons->mindex();

        string monster_result;
        {
            rng::subgenerator scoped_rng(0x690f000000000000ULL,
                                         0x6910000000000000ULL);
            monster_result = do_mon_str_replacements(
                "@species_insult_adj2@", speaker_mummy, S_SHOUT);
        }
        INFO("monster-foe species insult=" << monster_result);
        REQUIRE_FALSE(monster_result.empty());
        if (zh)
            REQUIRE(contains_non_ascii(monster_result));

        // The species-specific SpeakDB entry exists and differs from the
        // generic line, so the equality below really pins the
        // species-specific selection.
        string mummy_insult;
        string generic_adj2;
        {
            rng::subgenerator scoped_rng(0x690f000000000000ULL,
                                         0x6910000000000000ULL);
            mummy_insult = species_insult_at_consumed_position(
                "mummy", "adj2");
        }
        {
            rng::subgenerator scoped_rng(0x690f000000000000ULL,
                                         0x6910000000000000ULL);
            generic_adj2 = getSpeakString("insult general adj2");
        }
        INFO("mummy insult=" << mummy_insult);
        INFO("generic adj2=" << generic_adj2);
        REQUIRE_FALSE(mummy_insult.empty());
        REQUIRE_FALSE(generic_adj2.empty());
        REQUIRE(mummy_insult != generic_adj2);

        // The adj2 feed is the second eager draw (the adj1 feed misses
        // and falls back to "insult general adj1" first), so replay the
        // preceding draw before comparing.
        string expected_mummy;
        {
            rng::subgenerator scoped_rng(0x690f000000000000ULL,
                                         0x6910000000000000ULL);
            (void)species_insult_at_consumed_position("mummy", "adj1");
            expected_mummy = species_insult_at_consumed_position(
                "mummy", "adj2");
        }
        REQUIRE(monster_result == expected_mummy);

        // Anti-regression under ZH: the display-mode genus of the mummy
        // is the localized name; the localized key must miss SpeakDB.
        const string localized_mummy_genus =
            mons_type_name(mons_genus(MONS_MUMMY), DESC_PLAIN);
        if (zh)
        {
            INFO("localized mummy genus=" << localized_mummy_genus);
            REQUIRE(contains_non_ascii(localized_mummy_genus));
            string localized_miss;
            {
                rng::subgenerator scoped_rng(0x6911000000000000ULL,
                                             0x6912000000000000ULL);
                string mummy_lookup = "insult "
                    + localized_mummy_genus + " adj2";
                localized_miss =
                    getSpeakString(lowercase(mummy_lookup));
            }
            INFO("localized mummy key lookup=" << localized_miss);
            REQUIRE(localized_miss.empty());
        }
        else
            REQUIRE(localized_mummy_genus == "mummy");
    }

    // --- Generic fallback: the orc genus has no species-specific SpeakDB
    // entry ("insult orc noun" misses), so _get_species_insult() falls
    // back to the real "insult general noun" entry.
    REQUIRE(mons_type_name_en(mons_genus(MONS_ORC_WARRIOR), DESC_PLAIN)
            == "orc");
    {
        scoped_env_monster_slot slot(coord_def(20, 22));
        monster *orc_foe = slot.place(MONS_ORC_WARRIOR);
        REQUIRE(orc_foe != nullptr);

        monster speaker_orc;
        speaker_orc.type = MONS_ORC_WARRIOR;
        speaker_orc.foe = orc_foe->mindex();

        // The species-specific key genuinely misses SpeakDB in both
        // display languages, which is what forces the fallback.
        string orc_species_miss;
        {
            rng::subgenerator scoped_rng(0x6913000000000000ULL,
                                         0x6914000000000000ULL);
            orc_species_miss = getSpeakString("insult orc noun");
        }
        INFO("orc species key lookup=" << orc_species_miss);
        REQUIRE(orc_species_miss.empty());

        string fallback_result;
        {
            rng::subgenerator scoped_rng(0x6915000000000000ULL,
                                         0x6916000000000000ULL);
            fallback_result = do_mon_str_replacements(
                "@species_insult_noun@", speaker_orc, S_SHOUT);
        }
        INFO("generic-fallback species insult=" << fallback_result);
        REQUIRE_FALSE(fallback_result.empty());
        if (zh)
            REQUIRE(contains_non_ascii(fallback_result));

        // All three feeds miss for the orc genus, so the noun feed is
        // the third eager draw (after the two generic fallback draws);
        // replay the full consumption and compare the last draw.
        string expected_fallback;
        {
            rng::subgenerator scoped_rng(0x6915000000000000ULL,
                                         0x6916000000000000ULL);
            (void)species_insult_at_consumed_position("orc", "adj1");
            (void)species_insult_at_consumed_position("orc", "adj2");
            expected_fallback =
                species_insult_at_consumed_position("orc", "noun");
        }
        INFO("expected fallback=" << expected_fallback);
        REQUIRE_FALSE(expected_fallback.empty());
        REQUIRE(fallback_result == expected_fallback);

        // Anti-regression under ZH: the localized orc genus key misses.
        const string localized_orc_genus =
            mons_type_name(mons_genus(MONS_ORC_WARRIOR), DESC_PLAIN);
        if (zh)
        {
            INFO("localized orc genus=" << localized_orc_genus);
            REQUIRE(contains_non_ascii(localized_orc_genus));
            string localized_miss;
            {
                rng::subgenerator scoped_rng(0x6917000000000000ULL,
                                             0x6918000000000000ULL);
                string orc_lookup = "insult "
                    + localized_orc_genus + " noun";
                localized_miss =
                    getSpeakString(lowercase(orc_lookup));
            }
            INFO("localized orc key lookup=" << localized_miss);
            REQUIRE(localized_miss.empty());
        }
        else
            REQUIRE(localized_orc_genus == "orc");
    }
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: ShoutDB monster keys resolve through the production seam",
                 "[zh-translation][shout][issue-69]")
{
    check_shout_key_production_chain(true);
}

TEST_CASE_METHOD(EnTranslationFixture,
                 "en: ShoutDB monster keys resolve through the production seam",
                 "[zh-translation][shout][issue-69]")
{
    check_shout_key_production_chain(false);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: species-insult SpeakDB keys resolve through the production seam",
                 "[zh-translation][shout][issue-69]")
{
    check_species_insult_production_chain(true);
}

TEST_CASE_METHOD(EnTranslationFixture,
                 "en: species-insult SpeakDB keys resolve through the production seam",
                 "[zh-translation][shout][issue-69]")
{
    check_species_insult_production_chain(false);
}

// Issue #70 — mons_speaks genus fallback (I70-R4-CODE-001 / CR-005).
//
// mon-speak.cc::mons_speaks resolves the genus fallback with
// mons_type_name_en(mons_genus(mons->type), DESC_DBNAME). Under ZH the old
// localized accessor returned the Chinese genus name, which can never match
// the English monspeak keys, so the orc genus speech silently fell through
// to the (absent) glyph/shape keys and the monster stayed silent. These
// tests drive the real mons_speaks() production entry with real monsters
// whose exact DB-name keys are absent while the genus key ("orc") or the
// glyph key ("'l'") exists, and capture the final emission through the
// production observer seam: canonical-English genus hit, localized key
// miss, EN output unchanged (the emission equals the direct "orc"
// production rendering replayed at the same RNG position), RNG state/count
// topology identical between languages, and the glyph/shape fallback still
// fires consistently when the genus genuinely misses.
// =============================================================================

namespace
{
// Final-emission capture through mon_speech_emission_observer plus the RNG
// state/count after the production path (mirrors test_mon_cast_target).
struct monspeak_capture
{
    vector<mon_speech_final_emission> emissions;
    uint64_t state = 0;
    uint64_t count = 0;

    static void observe(const mon_speech_final_emission &emission,
                        void *context)
    {
        static_cast<monspeak_capture *>(context)->emissions.push_back(
            emission);
    }
};

// Re-init the TextDB layers in the requested display language (mirrors
// scoped_zh_database; scoped_test_language alone cannot swap the loaded
// SpeakDB translation layer).
struct scoped_monspeak_database
{
    lang_t saved_language = Options.language;
    const char *saved_name = Options.lang_name;

    explicit scoped_monspeak_database(lang_t language)
    {
        databaseSystemShutdown();
        Options.language = language;
        Options.lang_name = language == lang_t::ZH ? "zh" : nullptr;
        databaseSystemInit();
        i18n_cache_clear();
    }

    ~scoped_monspeak_database()
    {
        databaseSystemShutdown();
        Options.language = saved_language;
        Options.lang_name = saved_name;
        databaseSystemInit();
        i18n_cache_clear();
    }
};

// Minimal real world for mons_speaks: a lit floor around the player, wizard
// vision (the lightweight player fixture has no populated LOS cache), and
// one real monster in an env.mons slot through the production allocator.
struct scoped_monspeak_world
{
    const coord_def player_pos;
    const bool old_test;
    const coord_def old_player_position;
    const bool old_on_current_level;
    const uint8_t old_current_vision;
    const bool old_wizard_vision;
    const mid_t old_last_mid;
    const int old_max_mon_index;
    const map<mid_t, unsigned short> old_mid_cache;
    vector<tuple<coord_def, dungeon_feature_type, unsigned short,
                 uint32_t>> cells;
    monster *placed = nullptr;

    explicit scoped_monspeak_world(coord_def p = coord_def(20, 20))
        : player_pos(p), old_test(crawl_state.test),
          old_player_position(you.pos()),
          old_on_current_level(you.on_current_level),
          old_current_vision(you.current_vision),
          old_wizard_vision(you.wizard_vision),
          old_last_mid(you.last_mid),
          old_max_mon_index(env.max_mon_index),
          old_mid_cache(env.mid_cache)
    {
        crawl_state.test = true;
        you.on_current_level = true;
        you.current_vision = LOS_DEFAULT_RANGE;
        you.wizard_vision = true;
        for (int x = 15; x <= 30; ++x)
            for (int y = 15; y <= 30; ++y)
            {
                const coord_def position(x, y);
                cells.emplace_back(position, env.grid(position),
                                   env.mgrid(position),
                                   env.level_map_ids(position));
                env.grid(position) = DNGN_FLOOR;
                env.mgrid(position) = NON_MONSTER;
                env.level_map_ids(position) = INVALID_MAP_INDEX;
            }
        you.set_position(player_pos);
        invalidate_los();
    }

    ~scoped_monspeak_world()
    {
        if (placed)
        {
            env.mid_cache.erase(placed->mid);
            placed->reset();
        }
        for (const auto &cell : cells)
        {
            env.grid(get<0>(cell)) = get<1>(cell);
            env.mgrid(get<0>(cell)) = get<2>(cell);
            env.level_map_ids(get<0>(cell)) = get<3>(cell);
        }
        you.set_position(old_player_position);
        you.on_current_level = old_on_current_level;
        you.current_vision = old_current_vision;
        you.wizard_vision = old_wizard_vision;
        you.last_mid = old_last_mid;
        env.max_mon_index = old_max_mon_index;
        env.mid_cache = old_mid_cache;
        crawl_state.test = old_test;
        invalidate_los();
    }

    monster *place(monster_type type, coord_def position = coord_def(20, 21))
    {
        placed = get_free_monster();
        if (!placed)
            return nullptr;
        placed->type = type;
        placed->set_hit_dice(1);
        placed->hit_points = placed->max_hit_points = 5;
        placed->speed = 10;
        placed->base_attitude = ATT_HOSTILE;
        placed->behaviour = BEH_SEEK;
        placed->foe = MHITYOU;
        placed->set_position(position);
        placed->set_new_monster_id();
        env.mgrid(position) = placed->mindex();
        return placed;
    }
};

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Tier B2-c Singing Sword stores English through live state changes",
                 "[zh-translation][tier-b2c][artefact-name]")
{
    init_properties();
    init_monsters();
    scoped_monspeak_world world;
    unwinder refresh_areas([]() { invalidate_agrid(); });
    unwind_var<int> silence(you.duration[DUR_SILENCE], 0);
    unwind_var<int> level(you.experience_level, 1);
    unwind_var<int> health(you.hp, 10);
    unwind_var<int> max_health(you.hp_max, 10);
    unwind_var<bool> redraw(you.wield_change, false);
    invalidate_agrid();

    item_def sword;
    sword.quantity = 1;
    const auto prior_status = get_unique_item_status(UNRAND_SINGING_SWORD);
    REQUIRE(make_item_unrandart(sword, UNRAND_SINGING_SWORD));
    unwinder restore_status([&]() { set_unique_item_status(sword, prior_status); });
    const auto react = get_unrand_entry(UNRAND_SINGING_SWORD)->world_reacts_func;

    CHECK(get_artefact_name(sword) == "歌唱之剑");
    react(&sword);
    CHECK_FALSE(you.wield_change);
    CHECK_FALSE(sword.props.exists(ARTEFACT_NAME_KEY));

    you.duration[DUR_SILENCE] = 100;
    invalidate_agrid();
    REQUIRE(silenced(you.pos()));
    react(&sword);
    CHECK(you.wield_change);
    CHECK(sword.props[ARTEFACT_NAME_KEY].get_string() == "Sulking Sword");
    CHECK(get_artefact_name(sword) == "赌气之剑");
    you.wield_change = false;
    react(&sword);
    CHECK_FALSE(you.wield_change);

    you.duration[DUR_SILENCE] = 0;
    invalidate_agrid();
    monster *foe = world.place(MONS_ORB_OF_FIRE);
    REQUIRE(foe != nullptr);
    foe->set_hit_dice(25);
    foe->hit_points = foe->max_hit_points = 100;
    REQUIRE(get_tension(GOD_NO_GOD) >= 60);
    react(&sword);
    CHECK(you.wield_change);
    CHECK(sword.props[ARTEFACT_NAME_KEY].get_string() == "Screaming Sword");
    CHECK(get_artefact_name(sword) == "尖叫之剑");
}

// One production mons_speaks run in one display language: the genus/glyph
// scenario monster is placed in a fresh world and the final emission is
// captured with the RNG state/count after the path.
struct monspeak_run_result
{
    monspeak_capture capture;
    string line;
    bool spoke = false;
};

monspeak_run_result observe_mons_speaks(
    lang_t language, monster_type type,
    uint64_t seed, uint64_t sequence)
{
    scoped_monspeak_database database(language);
    scoped_monspeak_world world;
    monster *mons = world.place(type);
    REQUIRE(mons != nullptr);

    monspeak_run_result result;
    const mon_speech_emission_observer observer = {
        monspeak_capture::observe, &result.capture };
    rng::subgenerator scoped_rng(seed, sequence);
    result.spoke = mons_speaks(mons, &observer);
    result.capture.state = rng::current_generator().get_state();
    result.capture.count = rng::current_generator().get_count();
    if (!result.capture.emissions.empty())
        result.line = result.capture.emissions[0].line;
    return result;
}

void check_mons_speaks_genus_fallback()
{
    init_monsters();
    init_mon_name_cache();
    unwind_var<player> restore_player(you);
    you = player();
    you.hp = you.hp_max = 10;
    // A real religion (not GOD_NO_GOD, whose _god_name_en() is the empty
    // string and would insert a stray space prefix that breaks the skip-all
    // fallback chain exactly like production for no-god players). Makhleb
    // is not a good god, so no extra coinflip is drawn while building the
    // prefix list.
    you.religion = GOD_MAKHLEB;

    // Canonical-English genus identity: the exact DB name, glyph and shape
    // keys of the orc warrior all miss monspeak, so the genus fallback is
    // the only possible speech source.
    REQUIRE(mons_type_name_en(mons_genus(MONS_ORC_WARRIOR), DESC_DBNAME)
            == "orc");
    REQUIRE(getSpeakString("orc warrior").empty());
    REQUIRE(getSpeakString("'o'").empty());
    REQUIRE(getSpeakString("humanoid").empty());

    // Localized key miss: under ZH the display-mode genus is the Chinese
    // name and must miss SpeakDB; under EN it equals the canonical key.
    const string localized_genus =
        mons_type_name(mons_genus(MONS_ORC_WARRIOR), DESC_DBNAME);
    if (Options.language == lang_t::ZH)
    {
        INFO("localized orc genus=" << localized_genus);
        REQUIRE(contains_non_ascii(localized_genus));
        REQUIRE(getSpeakString(localized_genus).empty());
    }
    else
        REQUIRE(localized_genus == "orc");

    // The seed is chosen so that the third production draw (the "orc"
    // weighted pick, random2(20) over the w:19 __NONE / w:1
    // @_generic_orc_speech_@ variants) selects the w:1 speak variant; the
    // replay below pins the exact draw position (verified against a PCG
    // re-implementation: draws 1,1,19 for this seed/sequence pair).
    constexpr uint64_t seed = 0x7000003aULL;
    constexpr uint64_t sequence = 0x47554e55ULL;

    const monspeak_run_result english =
        observe_mons_speaks(lang_t::EN, MONS_ORC_WARRIOR, seed, sequence);
    const monspeak_run_result chinese =
        observe_mons_speaks(lang_t::ZH, MONS_ORC_WARRIOR, seed, sequence);

    // Both languages reach the genus key and emit exactly one line; a
    // reverted localized genus accessor under ZH would miss "orc" (and the
    // glyph/shape keys), so mons_speaks would return false with no
    // emission.
    REQUIRE(english.spoke);
    REQUIRE(chinese.spoke);
    REQUIRE(english.capture.emissions.size() == 1);
    REQUIRE(chinese.capture.emissions.size() == 1);
    REQUIRE_FALSE(english.line.empty());
    REQUIRE_FALSE(chinese.line.empty());
    REQUIRE(english.line.find('@') == string::npos);
    REQUIRE(chinese.line.find('@') == string::npos);
    CHECK(english.capture.emissions[0].channel == MSGCH_TALK);
    CHECK(chinese.capture.emissions[0].channel == MSGCH_TALK);
    REQUIRE(contains_non_ascii(chinese.line));

    // RNG state/count topology: both languages consume exactly the same
    // draws through the production path (the exact-name miss, the genus
    // fallback and the nested token expansions), so the generator state and
    // count after the emission must be identical.
    CHECK(english.capture.state == chinese.capture.state);
    CHECK(english.capture.count == chinese.capture.count);

    // EN output unchanged + canonical-English genus hit: replaying the two
    // production coinflip draws before the "orc" lookup and rendering the
    // direct getSpeakString("orc") result through the production
    // replacement pipeline must reproduce the emission byte-for-byte in
    // each display language.
    for (const lang_t language : { lang_t::EN, lang_t::ZH })
    {
        scoped_monspeak_database database(language);
        scoped_monspeak_world world;
        monster *orc = world.place(MONS_ORC_WARRIOR);
        REQUIRE(orc != nullptr);
        rng::subgenerator scoped_rng(seed, sequence);
        (void)random2(2);   // exact-name miss coinflip
        (void)random2(2);   // genus __try_exact_string coinflip
        const string expected = strip_cjk_spaces(
            do_mon_str_replacements(getSpeakString("orc"), *orc));
        const string &emitted = language == lang_t::EN
            ? english.line : chinese.line;
        INFO("language=" << (language == lang_t::ZH ? "zh" : "en"));
        CHECK(expected == emitted);
    }
}

void check_mons_speaks_glyph_fallback()
{
    init_monsters();
    init_mon_name_cache();
    unwind_var<player> restore_player(you);
    you = player();
    you.hp = you.hp_max = 10;
    // Same real-religion setup as the genus scenario (see above).
    you.religion = GOD_MAKHLEB;

    // MONS_BASILISK: exact "basilisk" and genus "giant lizard" keys both
    // miss monspeak in every language, so the glyph key "'l'" is the next
    // fallback; the shape key "humanoid" also misses, so the glyph path is
    // the only possible speech source.
    REQUIRE(mons_type_name_en(MONS_BASILISK, DESC_DBNAME) == "basilisk");
    REQUIRE(mons_type_name_en(mons_genus(MONS_BASILISK), DESC_DBNAME)
            == "giant lizard");
    REQUIRE(getSpeakString("basilisk").empty());
    REQUIRE(getSpeakString("giant lizard").empty());
    REQUIRE_FALSE(getSpeakString("'l'").empty());

    constexpr uint64_t seed = 0x70474c59ULL;
    constexpr uint64_t sequence = 0x5048454eULL;

    const monspeak_run_result english =
        observe_mons_speaks(lang_t::EN, MONS_BASILISK, seed, sequence);
    const monspeak_run_result chinese =
        observe_mons_speaks(lang_t::ZH, MONS_BASILISK, seed, sequence);

    REQUIRE(english.spoke);
    REQUIRE(chinese.spoke);
    REQUIRE(english.capture.emissions.size() == 1);
    REQUIRE(chinese.capture.emissions.size() == 1);
    REQUIRE_FALSE(english.line.empty());
    REQUIRE_FALSE(chinese.line.empty());
    REQUIRE(english.line.find('@') == string::npos);
    REQUIRE(chinese.line.find('@') == string::npos);
    CHECK(english.capture.emissions[0].channel == MSGCH_TALK);
    CHECK(chinese.capture.emissions[0].channel == MSGCH_TALK);
    REQUIRE(contains_non_ascii(chinese.line));
    CHECK(english.capture.state == chinese.capture.state);
    CHECK(english.capture.count == chinese.capture.count);

    // Glyph/shape fallback consistency: replaying the three production
    // coinflip draws (exact miss, genus miss, glyph-path miss) before the
    // "'l'" lookup must reproduce the emission in each display language.
    for (const lang_t language : { lang_t::EN, lang_t::ZH })
    {
        scoped_monspeak_database database(language);
        scoped_monspeak_world world;
        monster *basilisk = world.place(MONS_BASILISK);
        REQUIRE(basilisk != nullptr);
        rng::subgenerator scoped_rng(seed, sequence);
        (void)random2(2);   // exact-name miss coinflip
        (void)random2(2);   // genus miss coinflip
        (void)random2(2);   // glyph-path __try_exact_string coinflip
        const string expected = strip_cjk_spaces(
            do_mon_str_replacements(getSpeakString("'l'"), *basilisk));
        const string &emitted = language == lang_t::EN
            ? english.line : chinese.line;
        INFO("language=" << (language == lang_t::ZH ? "zh" : "en"));
        CHECK(expected == emitted);
    }
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: monspeak removes English spacing between Chinese words",
                 "[zh-translation][monspeak][playtest]")
{
    init_monsters();
    init_mon_name_cache();
    scoped_monspeak_world world;
    monster *orc = world.place(MONS_ORC);
    REQUIRE(orc != nullptr);

    monspeak_capture capture;
    const mon_speech_emission_observer observer = {
        monspeak_capture::observe, &capture };
    REQUIRE(mons_speaks_msg(orc,
        "@The_monster@ 颤动着。 @The_monster@ 对 @foe@ 尖叫道：\"站住！\"",
        MSGCH_TALK, false, false, &observer));
    REQUIRE(capture.emissions.size() == 1);

    const string &rendered = capture.emissions[0].line;
    CHECK(rendered.find(' ') == string::npos);
    CHECK(rendered.find("兽人颤动着") != string::npos);
    CHECK(rendered.find("兽人对你尖叫道") != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: mons_speaks genus fallback resolves through the production seam",
                 "[zh-translation][monspeak][issue-70]")
{
    check_mons_speaks_genus_fallback();
    check_mons_speaks_glyph_fallback();
}

TEST_CASE_METHOD(EnTranslationFixture,
                 "en: mons_speaks genus fallback resolves through the production seam",
                 "[zh-translation][monspeak][issue-70]")
{
    check_mons_speaks_genus_fallback();
    check_mons_speaks_glyph_fallback();
}

namespace
{
void check_quiet_ability_preview()
{
    unwind_var<player> restore_player(you);
    unwind_var<command_type> restore_repeat(crawl_state.repeat_cmd, CMD_WAIT);
    unwind_var<bool> restore_again(crawl_state.doing_prev_cmd_again, true);
    you = player();
    you.species = SP_HUMAN;
    you.experience_level = 27;
    you.hp = you.hp_max = 100;
    you.magic_points = you.max_magic_points = 30;
    you.raw_piety = 200;

    ability_type ability = ABIL_DAMNATION;
    string expected;
    bool usable = false;
    SECTION("Current MP shortage")
    {
        ability = ABIL_SIPHON_ESSENCE;
        you.magic_points = 0;
        REQUIRE(get_real_mp(true) >= 20);
        expected = T_("You don't have enough magic right now.");
    }
    SECTION("MP capacity shortage")
    {
        ability = ABIL_SIPHON_ESSENCE;
        you.experience_level = 1;
        you.magic_points = 0;
        REQUIRE(get_real_mp(true) < 20);
        expected = T_("You don't have enough magic capacity right now.");
    }
    SECTION("HP shortage")
    {
        you.hp = 1;
        expected = T_("You don't have enough health right now.");
    }
    SECTION("HP casting uses the ability's effective HP cost")
    {
        ability = ABIL_SIPHON_ESSENCE;
        you.mutation[MUT_HP_CASTING] = 1;
        you.hp = 1;
        expected = T_("You don't have enough health right now.");
    }
    SECTION("Death's door is distinct from HP shortage")
    {
        you.duration[DUR_DEATHS_DOOR] = 10;
        expected = T_("You are functionally dead and cannot pay life.");
    }
    SECTION("Berserk")
    {
        you.duration[DUR_BERSERK] = 10;
        expected = T_("You are too berserk!");
    }
    SECTION("Confusion")
    {
        you.duration[DUR_CONF] = 10;
        expected = T_("You are too confused!");
    }
    SECTION("Trog exhaustion")
    {
        ability = ABIL_TROG_BERSERK;
        you.religion = GOD_TROG;
        you.duration[DUR_BERSERK_COOLDOWN] = 10;
        expected = T_("You're still recovering from your berserk rage.");
    }
    SECTION("Zin recitation cooldown")
    {
        ability = ABIL_ZIN_RECITE;
        you.religion = GOD_ZIN;
        you.duration[DUR_RECITE_COOLDOWN] = 10;
        expected = T_("You are not yet ready to recite again.");
    }
    SECTION("Sif cannot access magic")
    {
        ability = ABIL_SIF_MUNA_DIVINE_EXEGESIS;
        you.religion = GOD_SIF_MUNA;
        you.duration[DUR_NO_CAST] = 10;
        expected = T_("You are unable to access your magic!");
    }
    SECTION("Successful preview clears a previous reason")
    {
        usable = true;
    }
    SECTION("Blinkbolt cooldown")
    {
        ability = ABIL_BLINKBOLT;
        you.duration[DUR_BLINKBOLT_COOLDOWN] = 10;
        expected = T_("You can't do that yet.");
    }
    SECTION("Ready Blinkbolt clears a previous reason")
    {
        ability = ABIL_BLINKBOLT;
        usable = true;
    }

    const player before = you;
    const string history = get_last_messages(20, true);
    const uint64_t rng_state = rng::current_generator().get_state();
    const uint64_t rng_count = rng::current_generator().get_count();
    msg::tee messages;
    string reason = "stale failure";
    CHECK(check_ability_possible(ability, true, &reason) == usable);
    CHECK(reason == expected);
    if (!usable && Options.language == lang_t::ZH)
        CHECK(contains_non_ascii(reason));
    CHECK(messages.get_store().empty());
    CHECK(get_last_messages(20, true) == history);
    CHECK(you.hp == before.hp);
    CHECK(you.magic_points == before.magic_points);
    CHECK(you.raw_piety == before.raw_piety);
    CHECK(you.gold == before.gold);
    CHECK(you.num_turns == before.num_turns);
    CHECK(you.turn_is_over == before.turn_is_over);
    for (int i = 0; i < NUM_DURATIONS; ++i)
        CHECK(you.duration[i] == before.duration[i]);
    CHECK(crawl_state.repeat_cmd == CMD_WAIT);
    CHECK(crawl_state.doing_prev_cmd_again);
    CHECK(rng::current_generator().get_state() == rng_state);
    CHECK(rng::current_generator().get_count() == rng_count);
}
} // namespace

TEST_CASE_METHOD(ZhTranslationFixture, "zh: quiet ability preview explains failures",
                 "[zh-translation][ability-preview]")
{
    check_quiet_ability_preview();
}

TEST_CASE_METHOD(EnTranslationFixture, "en: quiet ability preview explains failures",
                 "[zh-translation][ability-preview]")
{
    check_quiet_ability_preview();
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: newgame job group titles preserve selection data across languages",
                 "[zh-translation][newgame-job-groups]")
{
#ifdef UNIX
    struct locale_restore
    {
        string saved = setlocale(LC_CTYPE, nullptr);
        ~locale_restore() { setlocale(LC_CTYPE, saved.c_str()); }
    } restore_ctype;
    REQUIRE(ensure_utf8_ctype());
#endif
    const auto& groups = newgame_job_groups();
    static const char* const english[] = {
        "Warrior", "Warrior-mage", "Zealot", "Adventurer", "Metamorph", "Mage"
    };
    static const char* const chinese[] = {
        "战士", "战法", "狂热者", "冒险家", "变形者", "法师"
    };
    // YAML determines category order, positions and membership. Metamorph
    // uses the existing generic catalog entry through C_() fallback.
    const coord_def positions[] = {
        coord_def(0, 0), coord_def(0, 6), coord_def(1, 0),
        coord_def(1, 4), coord_def(1, 8), coord_def(2, 0)
    };
    const int title_widths[] = { 4, 4, 6, 6, 6, 4 };
    const vector<job_type> jobs[] = {
        { JOB_FIGHTER, JOB_GLADIATOR, JOB_MONK, JOB_HUNTER, JOB_BRIGAND },
        { JOB_WARPER, JOB_HEXSLINGER, JOB_ENCHANTER, JOB_REAVER },
        { JOB_BERSERKER, JOB_CINDER_ACOLYTE, JOB_CHAOS_KNIGHT },
        { JOB_ARTIFICER, JOB_WANDERER, JOB_DELVER },
        { JOB_SHAPESHIFTER, JOB_STALKER, JOB_MYSTIC },
        { JOB_HEDGE_WIZARD, JOB_CONJURER, JOB_SUMMONER, JOB_NECROMANCER,
          JOB_FORGEWRIGHT, JOB_FIRE_ELEMENTALIST, JOB_ICE_ELEMENTALIST,
          JOB_AIR_ELEMENTALIST, JOB_EARTH_ELEMENTALIST, JOB_ALCHEMIST }
    };
    REQUIRE(groups.size() == sizeof(english) / sizeof(*english));
    for (size_t i = 0; i < groups.size(); ++i)
    {
        const auto& group = groups[i];
        INFO("job group=" << english[i]);
        CHECK(string(group.name) == english[i]);
        CHECK(group.position == positions[i]);
        CHECK(group.jobs == jobs[i]);
        const string saved_title = group.display_name();
        CHECK(strwidth(saved_title) == title_widths[i]);
        CHECK(saved_title == chinese[i]);
        i18n_cache_clear();
        CHECK(saved_title == chinese[i]);
        CHECK(group.display_name() == chinese[i]);
        {
            EnTranslationFixture english_mode;
            CHECK(group.display_name() == english[i]);
            CHECK(string(group.name) == english[i]);
        }
        CHECK(group.display_name() == chinese[i]);
        CHECK(group.jobs == jobs[i]);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: monster wound adjectives preserve severity and holiness selection",
                 "[zh-translation][monster-wounds]")
{
    struct wound_case
    {
        mon_dam_level_type level;
        const char* wounded;
        const char* damaged;
        const char* en_wounded;
        const char* en_damaged;
    };
    static const wound_case cases[] = {
        { MDAM_ALMOST_DEAD,         "奄奄一息", "几近毁坏",
          "almost dead",       "almost destroyed" },
        { MDAM_SEVERELY_DAMAGED,    "严重受伤", "严重受损",
          "severely wounded",  "severely damaged" },
        { MDAM_HEAVILY_DAMAGED,     "重度受伤", "重度受损",
          "heavily wounded",   "heavily damaged" },
        { MDAM_MODERATELY_DAMAGED,  "中度受伤", "中度受损",
          "moderately wounded", "moderately damaged" },
        { MDAM_LIGHTLY_DAMAGED,     "轻度受伤", "轻度受损",
          "lightly wounded",   "lightly damaged" },
        { MDAM_OKAY,                "未受伤",   "未受损",
          "not wounded",       "not damaged" },
    };
    for (const wound_case& c : cases)
    {
        INFO("damage level=" << static_cast<int>(c.level));
        // MH_HOLY is living -> wounded wording; MH_UNDEAD -> damaged wording.
        CHECK(get_damage_level_string(MH_HOLY, c.level) == c.wounded);
        CHECK(get_damage_level_string(MH_UNDEAD, c.level) == c.damaged);
        i18n_cache_clear();
        CHECK(get_damage_level_string(MH_HOLY, c.level) == c.wounded);
        {
            EnTranslationFixture english_mode;
            CHECK(get_damage_level_string(MH_HOLY, c.level) == c.en_wounded);
            CHECK(get_damage_level_string(MH_UNDEAD, c.level) == c.en_damaged);
        }
        CHECK(get_damage_level_string(MH_HOLY, c.level) == c.wounded);
    }

    // print_wounds() sentence assembly: EN " is <adj>." / ZH "<adj>。".
    CHECK(make_stringf(C_("monster wound sentence", " is %s."), "严重受伤")
          == "严重受伤。");
    {
        EnTranslationFixture english_mode;
        CHECK(make_stringf(C_("monster wound sentence", " is %s."),
                           "severely wounded") == " is severely wounded.");
    }
}

TEST_CASE("monster damage level thresholds stay frozen",
          "[zh-translation][monster-wounds]")
{
    monster mons;
    mons.max_hit_points = 100;
    struct threshold_case
    {
        int hit_points;
        mon_dam_level_type expected;
    };
    static const threshold_case cases[] = {
        { 100, MDAM_OKAY },
        {  99, MDAM_LIGHTLY_DAMAGED },
        {  81, MDAM_LIGHTLY_DAMAGED },
        {  80, MDAM_MODERATELY_DAMAGED },
        {  61, MDAM_MODERATELY_DAMAGED },
        {  60, MDAM_HEAVILY_DAMAGED },
        {  41, MDAM_HEAVILY_DAMAGED },
        {  40, MDAM_SEVERELY_DAMAGED },
        {  21, MDAM_SEVERELY_DAMAGED },
        {  20, MDAM_ALMOST_DEAD },
        {   1, MDAM_ALMOST_DEAD },
        {   0, MDAM_ALMOST_DEAD },
    };
    for (const threshold_case& c : cases)
    {
        mons.hit_points = c.hit_points;
        INFO("hit points=" << c.hit_points);
        CHECK(mons_get_damage_level(mons) == c.expected);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: poison status description assembles T_ poisoned without a language branch",
                 "[zh-translation][status-description]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;

    auto poison_perc = []() {
        return (you.hp <= 0) ? 100
             : ((you.hp - max(0, poison_survival())) * 100 / you.hp);
    };
    auto expected_adj = [](int perc) {
        return string((perc >= 100) ? T_("lethally") :
                      (perc > 65)   ? T_("seriously") :
                      (perc > 35)   ? T_("quite")
                                    : T_("mildly"));
    };
    auto expected_short_text = [&]() {
        string text = expected_adj(poison_perc()) + T_(" poisoned");
        text += make_stringf(T_(" (%d -> %d)"), you.hp, poison_survival());
        return text;
    };
    auto check_filled = [&](status_info& info) {
        REQUIRE(fill_status_info(DUR_POISONING, info));
        CHECK(info.db_key == "Pois");
        CHECK(info.short_text == expected_short_text());
        CHECK(info.short_db_key != "poisoned");
        const string short_text = info.short_text;
        const string long_text = info.long_text;
        const string db_key = info.db_key;
        i18n_cache_clear();
        CHECK(info.short_text == short_text);
        CHECK(info.long_text == long_text);
        CHECK(info.db_key == db_key);
        CHECK(db_key == "Pois");
    };

    CHECK(duration_by_name("poisoning") == DUR_POISONING);

    SECTION("mildly when remaining poison cannot reduce HP")
    {
        you.hp = 20;
        you.hp_max = 20;
        you.duration[DUR_POISONING] = 1;
        REQUIRE(poison_perc() == 0);

        status_info info;
        check_filled(info);
        CHECK(info.short_text.find(string(T_("mildly"))) != string::npos);
        {
            EnTranslationFixture english_mode;
            status_info english_info;
            REQUIRE(fill_status_info(DUR_POISONING, english_info));
            CHECK(english_info.db_key == "Pois");
            CHECK(english_info.short_text.find(" poisoned") != string::npos);
            CHECK(english_info.short_text.find("中毒") == string::npos);
            CHECK(english_info.short_text == expected_short_text());
        }
        status_info restored;
        REQUIRE(fill_status_info(DUR_POISONING, restored));
        CHECK(restored.db_key == "Pois");
        CHECK(restored.short_text.find(" poisoned") == string::npos);
        CHECK(restored.short_text.find(string(T_(" poisoned"))) != string::npos);
        CHECK(restored.short_text == expected_short_text());
    }

    SECTION("lethally when HP is already zero")
    {
        you.hp = 0;
        you.hp_max = 20;
        you.duration[DUR_POISONING] = 1;
        REQUIRE(poison_perc() == 100);

        status_info info;
        check_filled(info);
        CHECK(info.short_text.find(string(T_("lethally"))) != string::npos);
        {
            EnTranslationFixture english_mode;
            status_info english_info;
            REQUIRE(fill_status_info(DUR_POISONING, english_info));
            CHECK(english_info.db_key == "Pois");
            CHECK(english_info.short_text.find(" poisoned") != string::npos);
            CHECK(english_info.short_text.find("中毒") == string::npos);
        }
        status_info restored;
        REQUIRE(fill_status_info(DUR_POISONING, restored));
        CHECK(restored.short_text.find(string(T_(" poisoned"))) != string::npos);
    }

    SECTION("middle bands use the production percent formula")
    {
        you.hp = 100;
        you.hp_max = 100;
        const int durations[] = { 1000, 40000, 70000, 120000, 500000 };
        for (int duration : durations)
        {
            you.duration[DUR_POISONING] = duration;
            INFO("duration=" << duration
                 << " hp=" << you.hp
                 << " poison_survival=" << poison_survival()
                 << " perc=" << poison_perc());
            status_info info;
            check_filled(info);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: skill menu cause lists join every item with T_(comma)",
                 "[zh-translation][skill-menu-lists]")
{
    unwind_var<player> restore_player(you);
    you = player();

    SkillMenuSwitch sw("level", '_');
    sw.add(SKM_LEVEL_ENHANCED);

    const string zh_sep(T_(","));
    const string zh_and(T_(" and "));
    const string heroism(T_("Heroism"));
    const string scribal(T_("scribal knowledge"));
    const string enhanced_fmt(T_("Skills enhanced by: %s."));
    const string reduced_fmt(T_("Skills reduced by: %s."));
    const string bane(T_("Bane of the Dilettante"));
    const string ash_anger(make_stringf(T_("%s's anger"),
                                        god_name(GOD_ASHENZARI).c_str()));
    i18n_cache_clear();

    // Display-only help text: two smallest enhanced causes that
    // SkillMenuSwitch::get_help() actually pushes (Heroism duration and
    // walking_scroll scribal knowledge). Reduced uses Ashenzari penance
    // plus Bane of the Dilettante so jewellery/unrand setup is unnecessary.
    you.duration[DUR_HEROISM] = 10;
    you.form = transformation::walking_scroll;
    skm.set_flag(SKMF_ENHANCED);
    const string two_enhanced = sw.get_help();
    skm.clear_flag(SKMF_ENHANCED);

    const string enhanced_listed = heroism + zh_sep + scribal;
    CHECK(two_enhanced == make_stringf(enhanced_fmt.c_str(),
                                       enhanced_listed.c_str()));
    CHECK(two_enhanced.find(zh_sep) != string::npos);
    CHECK(two_enhanced.find(zh_and) == string::npos);
    CHECK(two_enhanced.find(" and ") == string::npos);

    you.form = transformation::none;
    skm.set_flag(SKMF_ENHANCED);
    const string one_enhanced = sw.get_help();
    skm.clear_flag(SKMF_ENHANCED);
    CHECK(one_enhanced == make_stringf(enhanced_fmt.c_str(), heroism.c_str()));
    CHECK(one_enhanced.find(zh_sep) == string::npos);
    CHECK(one_enhanced.find(zh_and) == string::npos);

    you.duration[DUR_HEROISM] = 0;
    you.penance[GOD_ASHENZARI] = 1;
    you.banes[BANE_DILETTANTE] = 1;
    skm.set_flag(SKMF_REDUCED);
    const string two_reduced = sw.get_help();
    skm.clear_flag(SKMF_REDUCED);
    const string reduced_listed = ash_anger + zh_sep + bane;
    CHECK(two_reduced == make_stringf(reduced_fmt.c_str(),
                                      reduced_listed.c_str()));
    CHECK(two_reduced.find(zh_sep) != string::npos);
    CHECK(two_reduced.find(zh_and) == string::npos);

    {
        EnTranslationFixture english;
        you.penance[GOD_ASHENZARI] = 0;
        you.banes[BANE_DILETTANTE] = 0;
        you.duration[DUR_HEROISM] = 10;
        you.form = transformation::walking_scroll;
        skm.set_flag(SKMF_ENHANCED);
        const string english_help = sw.get_help();
        skm.clear_flag(SKMF_ENHANCED);
        CHECK(english_help.find("Heroism and scribal knowledge") != string::npos);
        CHECK(english_help.find("Skills enhanced by ") != string::npos);
        CHECK(english_help.find(zh_sep) == string::npos);
        CHECK(english_help.find("、") == string::npos);
    }

    i18n_cache_clear();
    CHECK(duration_by_name("poisoning") == DUR_POISONING);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: god conduct lists join dislikes with or and likes with enumerative comma",
                 "[zh-translation][god-conduct-lists]")
{
    const string zh_or(T_(" or "));
    const string zh_comma_space(T_(", "));
    const string zh_comma(T_(","));
    const string zh_and(T_(" and "));
    i18n_cache_clear();

    const string dislikes = get_god_dislikes(GOD_SHINING_ONE);
    const string likes = get_god_likes(GOD_TROG);
    const string zh_list_comma = !zh_comma_space.empty() ? zh_comma_space
                                                         : zh_comma;

    auto count_occ = [](const string& hay, const string& needle) -> size_t
    {
        if (needle.empty())
            return 0;
        size_t n = 0;
        for (size_t pos = hay.find(needle); pos != string::npos;
             pos = hay.find(needle, pos + needle.size()))
        {
            ++n;
        }
        return n;
    };

    // Trog now forbids its former disliked acts outright. TSO still has
    // 4 really_dislikes, preserving both commas and the final disjunction.
    CHECK(dislikes.find(zh_or) != string::npos);
    CHECK(dislikes.find(zh_list_comma) != string::npos);
    CHECK(count_occ(dislikes, zh_list_comma) >= 2);
    CHECK(zh_or.find("或") != string::npos);
    CHECK(dislikes.find("或") != string::npos);
    CHECK(dislikes.find(zh_and) == string::npos);
    CHECK(dislikes.find("以及") == string::npos);

    // Trog has 5 likes: every join including last is enumerative comma.
    CHECK(likes.find(zh_list_comma) != string::npos);
    CHECK(count_occ(likes, zh_list_comma) >= 4);
    CHECK(likes.find(zh_and) == string::npos);
    CHECK(likes.find("以及") == string::npos);
    CHECK(likes.find(" and ") == string::npos);

    {
        EnTranslationFixture english;
        const string en_dislikes = get_god_dislikes(GOD_SHINING_ONE);
        const string en_likes = get_god_likes(GOD_TROG);
        CHECK(en_dislikes.find(" or ") != string::npos);
        CHECK(en_dislikes.find(", ") != string::npos);
        CHECK(en_likes.find(" and ") != string::npos);
        CHECK(en_likes.find(", ") != string::npos);
        CHECK(en_dislikes.find("、") == string::npos);
        CHECK(en_dislikes.find("或") == string::npos);
        CHECK(en_likes.find("、") == string::npos);
        CHECK(en_likes.find("或") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: ego lookup uses canonical English names in both languages",
                 "[zh-translation][ego-lookup]")
{
    const auto check = [] {
        REQUIRE(weapon_ego_from_name("draining (drain)") == SPWPN_DRAINING);
        REQUIRE(armour_ego_from_name("fire resistance (rF+)") == SPARM_FIRE_RESISTANCE);
        REQUIRE(missile_ego_from_name("poisoned (poison)") == SPMSL_POISONED);
        REQUIRE(string(special_missile_type_name_en(SPMSL_POISONED, MBN_NAME)) == "poisoned");
    };
    check();
    REQUIRE(ego_title_for_display("draining (drain) weapon ego").find(C_("weapon brand full name", "draining")) != string::npos);
    REQUIRE(ego_title_for_display("invisibility (+Inv) armour ego").find(
                C_("armour ego full name", "invisibility")) != string::npos);
    REQUIRE(ego_title_for_display("poisoned (poison) missile ego").find(
                C_("missile brand", "poisoned")) != string::npos);
    {
        EnTranslationFixture english;
        check();
        REQUIRE(ego_title_for_display("draining (drain) weapon ego") == "draining (drain) weapon ego");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: status tooltip uses the English database key and expiry state",
                 "[zh-translation][status-tooltip]")
{
    status_info info;
    info.light_text = T_("Fast");
    info.db_key = "Fast";
    info.short_text = T_("hasted");
    string expected = getLongDescription("Fast status");
    trim_string_right(expected);
    REQUIRE_FALSE(expected.empty());
    REQUIRE(status_light_description(info) == expected);
    info.is_expiring = true;
    REQUIRE(status_light_description(info) == expected + T_(" (expiring)"));
    status_info missing;
    missing.light_text = "no database entry";
    REQUIRE(status_light_description(missing) == T_("No description found"));
    {
        EnTranslationFixture english;
        expected = getLongDescription("Fast status");
        trim_string_right(expected);
        REQUIRE_FALSE(expected.empty());
        REQUIRE(status_light_description(info) == expected + " (expiring)");
    }
}


TEST_CASE("forms: status tooltips resolve canonical bodies in both languages",
          "[zh-translation][status-tooltip][form-status]")
{
    // Enumerate identities, not just a count: display names, wizmode names,
    // and historical TextDB stems differ for several forms.
    const pair<transformation, const char*> forms[] = {
        {transformation::spider, "Spider"},
        {transformation::blade, "Blade"},
        {transformation::statue, "Statue"},
        {transformation::serpent, "Serpent"},
        {transformation::dragon, "Dragon"},
        {transformation::death, "Death"},
        {transformation::bat, "Bat"},
        {transformation::pig, "Pig"},
#if TAG_MAJOR_VERSION == 34
        {transformation::appendage, "App"},
#endif
        {transformation::tree, "Tree"},
#if TAG_MAJOR_VERSION == 34
        {transformation::porcupine, "Porc"},
#endif
        {transformation::wisp, "Wisp"},
        {transformation::jelly, "Jelly"},
        {transformation::fungus, "Fungus"},
#if TAG_MAJOR_VERSION == 34
        {transformation::shadow, "Shadow"},
        {transformation::hydra, "Hydra"},
#endif
        {transformation::storm, "Storm"},
        {transformation::quill, "Quill"},
        {transformation::maw, "Maw"},
        {transformation::flux, "Flux"},
        {transformation::slaughter, "Slaughter"},
        {transformation::vampire, "Vampire"},
        {transformation::bat_swarm, "Swarm"},
        {transformation::rime_yak, "Yak"},
        {transformation::hive, "Hive"},
        {transformation::aqua, "Aqua"},
        {transformation::sphinx, "Sphinx"},
        {transformation::werewolf, "Werewolf"},
        {transformation::walking_scroll, "Scroll"},
        {transformation::fortress_crab, "Crab"},
        {transformation::sun_scarab, "Scarab"},
        {transformation::medusa, "Medusa"},
        {transformation::eel_hands, "Eel"},
        {transformation::spore, "Spore"},
        {transformation::vision, "Vision"},
        {transformation::jademantle, "Jade"},
        {transformation::hypnogecko, "Gecko"},
        {transformation::mistmane, "Mistmane"},
    };
    REQUIRE(ARRAYSZ(forms) + 1 == NUM_TRANSFORMS);
    init_duration_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.props[MAKHLEB_SLAUGHTER_BOOST_KEY] = 0;
        for (size_t i = 0; i < ARRAYSZ(forms); ++i)
        for (bool expiring : {false, true})
        {
            const auto& form = forms[i];
            CAPTURE(language, i, form.second, expiring);
            REQUIRE(static_cast<int>(form.first) == i + 1);
            you.form = form.first;
            you.duration[DUR_TRANSFORMATION] = expiring ? 1 : 1000;
            you.props[FLUX_ENERGY_KEY] = expiring ? 1 : FLUX_ENERGY_WARNING;
            status_info info;
            REQUIRE(fill_status_info(DUR_TRANSFORMATION, info));
            CHECK(info.db_key == form.second);
            CHECK(info.is_expiring == expiring);
            string expected = getLongDescription(string(form.second) + " status");
            trim_string_right(expected);
#if TAG_MAJOR_VERSION == 34
            // These compatibility-only forms have no English body. Preserve
            // the existing missing-description fallback rather than inventing
            // descriptions for obsolete mechanics.
            if (form.first == transformation::porcupine
                || form.first == transformation::hydra)
            {
                REQUIRE(expected.empty());
                expected = T_("No description found");
            }
            else
#endif
                REQUIRE_FALSE(expected.empty());
            if (expiring)
                expected += T_(" (expiring)");
            // A translated or subsequently reformatted light is never a key.
            info.light_text = "unusable display-only label";
            CHECK(status_light_description(info) == expected);
            i18n_cache_clear();
            CHECK(status_light_description(info) == expected);
        }
    }
}

TEST_CASE("forms: status lookup retains English fallback without a translation layer",
          "[zh-translation][status-tooltip][form-status]")
{
    init_duration_index();
    string english;
    {
        EnTranslationFixture translation;
        english = getLongDescription("Swarm status");
        trim_string_right(english);
        REQUIRE_FALSE(english.empty());
    }
    // The production loader permits a display language with no TextDB child.
    // This exercises the real root database fallback, not a mocked lookup.
    TranslationFixture translation(lang_t::ZH, nullptr);
    unwind_var<player> restore(you);
    you = player();
    you.species = SP_HUMAN;
    you.form = transformation::bat_swarm;
    you.duration[DUR_TRANSFORMATION] = 1000;
    status_info info;
    REQUIRE(fill_status_info(DUR_TRANSFORMATION, info));
    CHECK(info.db_key == "Swarm");
    CHECK(status_light_description(info) == english);
    info.db_key = "nonexistent form description regression key";
    CHECK(status_light_description(info) == T_("No description found"));
}


TEST_CASE("issue147: artefact removal localizes the real unequip path",
          "[zh-translation][issue147][artefact-removal]")
{
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (artefact_prop_type property : {ARTP_RAMPAGING, ARTP_ARCHMAGI})
    {
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.set_position(coord_def(20, 20));
        item_def& item = you.inv[0];
        item.base_type = OBJ_ARMOUR;
        item.sub_type = ARM_ROBE;
        item.quantity = 1;
        item.pos = ITEM_IN_INVENTORY;
        item.slot = 'a';
        item.link = 0;
        item.props[ARTEFACT_NAME_KEY].get_string() = "test robe";
        REQUIRE(make_item_randart(item, true));
        for (int prop = 0; prop < ART_PROPERTIES; ++prop)
            artefact_set_property(item, static_cast<artefact_prop_type>(prop), 0);
        artefact_set_property(item, property, 1);
        item.flags |= ISFLAG_IDENTIFIED;
        equip_item(SLOT_BODY_ARMOUR, 0, false, true);
        REQUIRE(you.body_armour() == &item);
        if (property == ARTP_RAMPAGING)
            REQUIRE(you.rampaging());
        const char* key = property == ARTP_RAMPAGING
            ? "You no longer feel able to rampage towards enemies."
            : "You feel strangely numb.";
        const string expected = T_(key);
        msg::tee messages;
        REQUIRE(unequip_item(item, true, false, false));
        CHECK(you.body_armour() == nullptr);
        CHECK_FALSE(you.rampaging());
        CHECK(messages.get_store().find(expected) != string::npos);
        if (language == lang_t::EN)
            CHECK(expected == key);
        else
        {
            CHECK(expected != key);
            CHECK(messages.get_store().find(key) == string::npos);
        }

        // Already-melded items must retain upstream's suppression of effects.
        msg::tee suppressed;
        bool show = true;
        unequip_artefact_effect(item, &show, false, true);
        CHECK(suppressed.get_store().find(expected) == string::npos);
    }
}

TEST_CASE("issue147: real summoning messages preserve upstream English and ZH arguments",
          "[zh-translation][issue147][summoning-format]")
{
    init_monsters();
    init_properties();
    init_zap_index();
    unwind_var<bool> restore_need_save(crawl_state.need_save, false);
    unwind_var<use_animations_type> restore_animations(
        Options.use_animations, use_animations_type());
    const char* cases[] = {"foxfire", "marshlight", "boulder", "two cannons",
                           "one cannon", "crocodile", "monarch", "detonate"};
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool player_agent : {true, false})
    for (int case_index = 0; case_index < 8; ++case_index)
    {
        CAPTURE(language, player_agent, cases[case_index]);
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 1000;
        scoped_monspeak_world world;
        unwind_var<map_markers> restore_markers(env.markers);
        vector<mid_t> old_mids;
        for (int i = 0; i < MAX_MONSTERS; ++i)
            old_mids.push_back(env.mons[i].mid);
        unwinder clear_summons([&]() {
            for (int i = 0; i < MAX_MONSTERS; ++i)
                if (env.mons[i].mid && env.mons[i].mid != old_mids[i])
                {
                    env.mid_cache.erase(env.mons[i].mid);
                    env.mons[i].reset();
                }
        });
        monster* other = world.place(MONS_ORC, coord_def(20, 21));
        REQUIRE(other != nullptr);
        other->hit_points = other->max_hit_points = 1000;
        actor& agent = player_agent ? static_cast<actor&>(you)
                                   : static_cast<actor&>(*other);
        const string name = agent.name(DESC_THE);
        const string possessive = agent.pronoun(PRONOUN_POSSESSIVE);
        const char* suffix = player_agent ? "" : "s";
        const bool chinese = language == lang_t::ZH;
        string expected;
        if (case_index == 4)
        {
            // Exactly one free cannon placement exercises num_seen == 1.
            for (int x = 15; x <= 30; ++x)
                for (int y = 15; y <= 30; ++y)
                    env.grid(coord_def(x, y)) = DNGN_ROCK_WALL;
            env.grid(you.pos()) = DNGN_FLOOR;
            env.grid(other->pos()) = DNGN_FLOOR;
            env.grid(coord_def(21, 20)) = DNGN_FLOOR;
            env.grid(coord_def(22, 20)) = DNGN_FLOOR;
            invalidate_los();
        }
        rng::subgenerator fixed_rng(147, case_index);
        msg::tee messages;
        switch (case_index)
        {
        case 0:
        case 1:
            REQUIRE(cast_foxfire(agent, 50, false, case_index == 1) == spret::success);
            expected = chinese
                ? make_stringf(T_("%s summons some %s!"), name.c_str(),
                               case_index == 1 ? T_("Marshlight") : T_("foxfire"))
                : make_stringf("%s conjure%s some %s!", name.c_str(), suffix,
                               case_index == 1 ? "marshlight" : "foxfire");
            break;
        case 2:
            REQUIRE(cast_broms_barrelling_boulder(agent, coord_def(24, 20), 50, false)
                    == spret::success);
            expected = chinese
                ? make_stringf(T_("%s sends a boulder rolling forward!"), name.c_str())
                : make_stringf("%s send%s a boulder barrelling forward!", name.c_str(), suffix);
            break;
        case 3:
        case 4:
            REQUIRE(cast_hoarfrost_cannonade(agent, 50, false) == spret::success);
            expected = chinese
                ? make_stringf(T_(case_index == 3 ? "%s sculpts two cannons from ice!"
                                                 : "%s sculpts a cannon from ice!"), name.c_str())
                : make_stringf(case_index == 3 ? "%s sculpt%s a pair of cannons out of ice!"
                                              : "%s sculpt%s a cannon out of ice!", name.c_str(), suffix);
            break;
        case 5:
            // Movement redraw requires a full game world. Exercise the exact
            // production emission builder, independently of dragging/combat.
            mpr(surprising_crocodile_dismount_message(agent));
            expected = chinese
                ? make_stringf(T_("%s dismounts %s alligator."), name.c_str(), possessive.c_str())
                : make_stringf("%s dismount%s %s crocodile.", name.c_str(), suffix, possessive.c_str());
            break;
        case 6:
            REQUIRE(cast_monarch_bomb(agent, 50, false) == spret::success);
            expected = chinese
                ? make_stringf(T_("%s constructs an explosive harbinger and releases it."), name.c_str())
                : make_stringf("%s construct%s an explosive harbinger and set it loose.", name.c_str(), suffix);
            break;
        case 7:
            REQUIRE(monarch_detonation(agent, 50, false) == spret::success);
            expected = chinese
                ? make_stringf(T_("%s orders the %s explosives to detonate!"), name.c_str(), possessive.c_str())
                : make_stringf("%s command%s %s explosives to detonate!", name.c_str(), suffix, possessive.c_str());
            break;
        }
        INFO(messages.get_store());
        CHECK(messages.get_store().find(expected + "\n") != string::npos);
        if (chinese)
        {
            CHECK(contains_non_ascii(expected));
            CHECK_FALSE(rule_mixed_cn_en(expected));
            CHECK_FALSE(rule_format_broken(messages.get_store(), ""));
            if (case_index < 2)
            {
                CHECK(messages.get_store().find(case_index == 0 ? "foxfire" : "marshlight")
                      == string::npos);
            }
        }
    }
}


TEST_CASE("issue147: terrain trap Lua API and safety hook share canonical tokens",
          "[zh-translation][issue147][trap-protocol]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        you.set_position(coord_def(20, 20));
        const coord_def trap_position(21, 20);
        unwind_var<map_cell> restore_trap(env.map_knowledge(trap_position));
        unwind_var<map_cell> restore_floor(env.map_knowledge(you.pos()));
        env.map_knowledge(trap_position) = map_cell();
        env.map_knowledge(trap_position).set_feature(DNGN_TRAP_TELEPORT_PERMANENT);
        env.map_knowledge(you.pos()) = map_cell();
        env.map_knowledge(you.pos()).set_feature(DNGN_FLOOR);
        const int result = clua.execstring(
            "local old_hook = c_trap_is_safe; "
            "local ok, err = pcall(function() "
            "local observed; "
            "c_trap_is_safe = function(token) observed = token; "
            "return token == 'trap_teleport_permanent' end; "
            "assert(view.trap_at(1, 0) == 'trap_teleport_permanent', 'trap token'); "
            "assert(view.trap_at(0, 0) == nil, 'floor token'); "
            "assert(view.trap_at(999, 999) == nil, 'out of bounds token'); "
            "assert(not view.is_safe_square(1, 0), 'terrain trap traversability'); "
            "assert(observed == 'trap_teleport_permanent', 'hook token'); "
            "end); c_trap_is_safe = old_hook; assert(ok, err)");
        INFO(clua.error);
        REQUIRE(result == 0);
    }
}

// Exercise capture -> score xlog and capture -> death UI separately. These
// tests do not replace the normal-death logfile/morgue acceptance run.
TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: death capture preserves canonical killer and weapon",
                 "[zh-translation][death-protocol][issue-167]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<player> restore_player(you);
    you = player();
    you.your_name = "Issue167Trunk";
    you.birth_time = 1599999900;
    you.last_keypress_time = chrono::system_clock::from_time_t(you.birth_time);
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.hp_max = 20;
    you.base_stats.init(10);
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    you.skills[SK_FIGHTING] = 1;
    you.equipment.update();
    you.set_position(coord_def(20, 20));
    const coord_def player_position = you.pos();
    const unsigned old_map_id = env.level_map_ids(player_position);
    unwinder restore_map_id([player_position, old_map_id]() {
        env.level_map_ids(player_position) = old_map_id;
    });
    env.level_map_ids(player_position) = INVALID_MAP_INDEX;
    const int hp = GENERATE(10, 0);
    const bool armed = GENERATE(false, true);
    const int modifier = GENERATE(0, 1, 2);
    const bool custom_name = GENERATE(false, true);
    you.hp = hp;
    you.gold = 123;
    you.num_turns = 42;
    you.elapsed_time = 420;
    no_notes suppress_notes;
    const bool old_autoinscribe = need_to_autoinscribe();
    unwinder restore_autoinscribe([old_autoinscribe]() {
        request_autoinscribe(old_autoinscribe);
    });
    request_autoinscribe(false);
    const size_t notes_before = note_list.size();

    scoped_env_monster_slot slot(coord_def(20, 21));
    monster *killer = slot.place(MONS_ORC);
    REQUIRE(killer != nullptr);
    if (custom_name)
        killer->mname = "自定义名字";
    if (armed)
        killer->add_ench(mon_enchant(ENCH_ARMED, killer, 100));
    if (modifier == 1)
        killer->add_ench(mon_enchant(ENCH_SHAPESHIFTER, killer, 100));
    if (modifier == 2)
    {
        killer->add_ench(mon_enchant(ENCH_GLOWING_SHAPESHIFTER, killer, 100));
        killer->add_ench(mon_enchant(ENCH_PHANTOM_MIRROR, killer, 100));
    }

    // Reserve an empty real item slot, without stealing an existing item.
    int weapon_index = NON_ITEM;
    for (int i = 0; i < MAX_ITEMS; ++i)
        if (!env.item[i].defined())
        {
            weapon_index = i;
            break;
        }
    REQUIRE(weapon_index != NON_ITEM);
    unwind_var<item_def> restore_weapon(env.item[weapon_index]);
    item_def &weapon = env.item[weapon_index];
    weapon = item_def();
    weapon.base_type = OBJ_WEAPONS;
    weapon.sub_type = WPN_DAGGER;
    weapon.quantity = 1;
    killer->inv[MSLOT_WEAPON] = weapon_index;
    weapon.set_holding_monster(*killer);
    const int monster_hp = killer->hit_points;

    scorefile_entry chinese(7, killer->mid, KILLED_BY_MONSTER, nullptr, true);
    REQUIRE(Options.language == lang_t::ZH);
    CHECK(weapon.is_identified() == (hp <= 0));
    CHECK(need_to_autoinscribe() == (hp <= 0));
    const auto flags_after_capture = weapon.flags;
    const string weapon_zh = weapon.name(DESC_A)
        + (armed ? T_(" (from an undying armoury)") : "");
    const bool reveal_source = hp <= 0 || you.can_see(*killer);
    const string monster_zh = reveal_source ? killer->full_name(DESC_A)
                                           : killer->name(DESC_A, false);
    // Death-cause-only capture must be completed before score serialization.
    chinese.init(1600000000);
    const string raw_zh = chinese.raw_string();
    const xlog_fields zh_fields = chinese.get_fields();
    CHECK(zh_fields.str_field("dam") == "7");
    {
        ScopedLangEn english;
        const string expected_weapon = weapon.name(DESC_A)
            + (armed ? " (from an undying armoury)" : "");
        string expected_killer = reveal_source ? killer->full_name(DESC_A)
                                               : killer->name(DESC_A, false);
        if (hp <= 0 && !custom_name)
            CHECK(expected_killer == "an orc");
        if (hp <= 0 && custom_name)
            CHECK(expected_killer.find("自定义名字") != string::npos);
        if (modifier == 1)
            expected_killer += " (shapeshifter)";
        if (modifier == 2)
            expected_killer += " (glowing shapeshifter) (illusionary)";
        scorefile_entry english_entry(7, killer->mid, KILLED_BY_MONSTER,
                                     nullptr, true);
        english_entry.init(1600000000);
        const xlog_fields raw_en(english_entry.raw_string());
        CHECK(raw_en.str_field("killer") == zh_fields.str_field("killer"));
        CHECK(raw_en.str_field("kaux") == zh_fields.str_field("kaux"));
        CHECK(english_entry.get_fields().str_field("killer") == expected_killer);
        CHECK(english_entry.get_fields().str_field("kaux") == expected_weapon);
        CHECK(zh_fields.str_field("killer") == expected_killer);
        CHECK(zh_fields.str_field("kaux") == expected_weapon);
        const string description = chinese.death_description(scorefile_entry::DDV_VERBOSE);
        CHECK(description.find(expected_killer) != string::npos);
        CHECK(description.find(expected_weapon) != string::npos);
        CHECK(Options.language == lang_t::EN);
    }
    REQUIRE(Options.language == lang_t::ZH);
    i18n_cache_clear();
    scorefile_entry copied(chinese);
    scorefile_entry assigned;
    assigned = chinese;
    for (const scorefile_entry *entry : {&chinese, &copied, &assigned})
    {
        for (auto verbosity : {scorefile_entry::DDV_TERSE,
                               scorefile_entry::DDV_LOGVERBOSE,
                               scorefile_entry::DDV_VERBOSE})
        {
            const string description = entry->death_description(verbosity);
            const auto terse_name = [verbosity](string name) {
                if (verbosity == scorefile_entry::DDV_TERSE)
                {
                    if (starts_with(name, "a "))
                        name.erase(0, 2);
                    else if (starts_with(name, "an "))
                        name.erase(0, 3);
                }
                return name;
            };
            CHECK(description.find(terse_name(monster_zh)) != string::npos);
            CHECK(description.find(terse_name(weapon_zh)) != string::npos);
            if (armed)
                CHECK(description.find(T_(" (from an undying armoury)")) != string::npos);
            if (modifier == 1)
                CHECK(description.find(T_(" (shapeshifter)")) != string::npos);
            if (modifier == 2)
            {
                CHECK(description.find(T_(" (glowing shapeshifter)")) != string::npos);
                CHECK(description.find(T_(" (illusionary)")) != string::npos);
            }
        }
        CHECK(entry->raw_string() == raw_zh);
    }
    // Reusing an entry for parsed scores must discard the live snapshots.
    scorefile_entry quitting(0, MID_NOBODY, KILLED_BY_QUITTING, "", true);
    quitting.init(1600000000);
    REQUIRE(assigned.parse(quitting.raw_string()));
    CHECK(assigned.death_description(scorefile_entry::DDV_VERBOSE).find(weapon_zh)
          == string::npos);
    CHECK(you.hp == hp);
    CHECK(you.gold == 123);
    CHECK(you.num_turns == 42);
    CHECK(you.elapsed_time == 420);
    CHECK(killer->hit_points == monster_hp);
    CHECK(killer->inv[MSLOT_WEAPON] == weapon_index);
    CHECK(weapon.flags == flags_after_capture);
    CHECK(weapon.held_by_monster());
    CHECK(note_list.size() == notes_before);
    CHECK_FALSE(notes_are_active());
    CHECK(need_to_autoinscribe() == (hp <= 0));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: special death sources retain canonical identities",
                 "[zh-translation][death-protocol][issue-167]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<player> restore_player(you);
    you = player();
    you.your_name = "Issue167Trunk";
    you.birth_time = 1599999900;
    you.last_keypress_time = chrono::system_clock::from_time_t(you.birth_time);
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.hp_max = 20;
    you.base_stats.init(10);
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    you.skills[SK_FIGHTING] = 1;
    you.equipment.update();
    you.set_position(coord_def(20, 20));
    const coord_def player_position = you.pos();
    const unsigned old_map_id = env.level_map_ids(player_position);
    unwinder restore_map_id([player_position, old_map_id]() {
        env.level_map_ids(player_position) = old_map_id;
    });
    env.level_map_ids(player_position) = INVALID_MAP_INDEX;
    you.hp = 0;
    const auto type = GENERATE(MONS_SIGMUND, MONS_PLAYER_SHADOW,
                               MONS_PANDEMONIUM_LORD);
    scoped_env_monster_slot slot(coord_def(20, 21));
    monster *killer = slot.place(type);
    REQUIRE(killer != nullptr);
    if (type == MONS_PLAYER_SHADOW)
        killer->base_attitude = ATT_FRIENDLY;
    if (type == MONS_PANDEMONIUM_LORD)
        killer->mname = "自定义领主";
    const string display = type == MONS_PLAYER_SHADOW
        ? string(T_("their own shadow"))
        : full_name_for_storage(*killer, DESC_A)
          + (type == MONS_PANDEMONIUM_LORD ? T_(" the pandemonium lord") : "");
    scorefile_entry entry(3, killer->mid, KILLED_BY_MONSTER, nullptr, true);
    entry.init(1600000000);
    const xlog_fields fields(entry.raw_string());
    REQUIRE(Options.language == lang_t::ZH);
    {
        ScopedLangEn english;
        const string canonical = type == MONS_PLAYER_SHADOW
            ? "their own shadow"
            : killer->full_name(DESC_A)
              + (type == MONS_PANDEMONIUM_LORD ? " the pandemonium lord" : "");
        CHECK(fields.str_field("killer") == canonical);
        CHECK(entry.death_description(scorefile_entry::DDV_VERBOSE).find(canonical)
              != string::npos);
        if (type == MONS_PANDEMONIUM_LORD)
            CHECK(canonical.find("自定义领主") != string::npos);
    }
    REQUIRE(Options.language == lang_t::ZH);
    i18n_cache_clear();
    CHECK(entry.death_description(scorefile_entry::DDV_VERBOSE).find(display)
          != string::npos);
    if (type == MONS_SIGMUND)
        CHECK(fields.str_field("killer_flags") == "unique");
    CHECK(you.hp == 0);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: rune and gem milestone producer feeds canonical sentences",
                 "[zh-translation][milestone-protocol][issue-168]")
{
    init_properties();
    init_duration_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<player> restore_player(you);
    you = player();
    you.your_name = "Issue168Trunk";
    you.hp = you.hp_max = 20;
    you.base_stats.init(10);
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.set_position(coord_def(20, 20));
    unwind_var<unsigned> map_id(env.level_map_ids(you.pos()), INVALID_MAP_INDEX);
    const auto base = GENERATE(OBJ_RUNES, OBJ_GEMS);
    item_def collectible;
    collectible.base_type = base;
    collectible.sub_type = base == OBJ_RUNES ? int(RUNE_SWAMP) : int(GEM_DUNGEON);
    collectible.quantity = 1;
    const auto flags = collectible.flags;
    const string display_name = collectible.name(DESC_A);
    REQUIRE(contains_non_ascii(display_name));
    string canonical_name;
    string english_sentence;
    {
        ScopedLangEn english;
        canonical_name = collectible.name(DESC_A);
        english_sentence = collectible_milestone(collectible);
        CHECK(Options.language == lang_t::EN);
    }
    REQUIRE(Options.language == lang_t::ZH);
    CHECK(english_sentence == "found " + canonical_name + ".");
    CHECK(collectible_milestone(collectible) == english_sentence);
    i18n_cache_clear();
    CHECK(collectible_milestone(collectible) == english_sentence);
    CHECK(collectible.name(DESC_A) == display_name);
    CHECK(collectible.flags == flags);
    const size_t notes_before = note_list.size();
    const auto runes_before = you.runes;
    const auto gems_before = you.gems_found;
    const int turns_before = you.num_turns;
#if (defined(USE_TILE_WEB) || defined(DGL_MILESTONES)) \
    && !defined(SCORE_WIZARD_CHARACTERS)
    // Exercise the real writer's saved protocol bundle without external file
    // or websocket output. This is not normal-character file evidence.
    unwind_var<bool> need_save(crawl_state.need_save, true);
    unwind_var<bool> crashed(crawl_state.game_crashed, true);
    you.wizard = true;
    const string type = base == OBJ_RUNES ? "rune" : "gem.found";
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        unwind_var<lang_t> lang(Options.language, language);
        you.props.erase("last_milestone");
        you.props.erase("last_milestone_type");
        you.props.erase("last_milestone_turn");
        milestone_check(collectible);
        CHECK(you.props["last_milestone"].get_string() == english_sentence);
        CHECK(you.props["last_milestone_type"].get_string() == type);
        CHECK(you.props["last_milestone_turn"].get_int() == turns_before);
        CHECK(Options.language == language);
    }
#endif
    REQUIRE(Options.language == lang_t::ZH);
    CHECK(collectible.flags == flags);
    CHECK(collectible.quantity == 1);
    CHECK(note_list.size() == notes_before);
    for (int i = 0; i < NUM_RUNE_TYPES; ++i)
        CHECK(you.runes[i] == runes_before[i]);
    for (int i = 0; i < NUM_GEM_TYPES; ++i)
        CHECK(you.gems_found[i] == gems_before[i]);
    CHECK(you.num_turns == turns_before);
}

#if defined(DGL_MILESTONES) && defined(UNIX)
TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: DGL file writer consumes rune and gem English milestones",
                 "[zh-translation][milestone-protocol][issue-168][dgl]")
{
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<bool> need_save(crawl_state.need_save, true);
    // Suppress only web transport in combined builds. The normal-character
    // DGL file gate remains active and is exercised below.
    unwind_var<bool> crashed(crawl_state.game_crashed, true);
    char temporary[] = "/tmp/catch2-trunk-issue168-XXXXXX";
    REQUIRE(mkdtemp(temporary) != nullptr);
    const string directory = temporary;
    const string filename = catpath(directory,
        "milestones" + crawl_state.game_type_qualifier());
    unwinder cleanup([&]() {
        unlink_u(filename.c_str());
        rmdir(directory.c_str());
    });
    unwind_var<string> shared_dir(Options.shared_dir, directory);
    const coord_def position(20, 20);
    unwind_var<unsigned> map_id(env.level_map_ids(position), INVALID_MAP_INDEX);

    const auto read_records = [&]() {
        std::ifstream file(filename);
        REQUIRE(file.good());
        vector<string> records;
        string line;
        while (std::getline(file, line))
            records.push_back(line);
        REQUIRE(file.eof());
        return records;
    };
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (object_class_type base : {OBJ_RUNES, OBJ_GEMS})
    {
        CAPTURE(language, base);
        TranslationFixture translation(language,
            language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.your_name = "Issue168Trunk";
        you.birth_time = 1599999900;
        you.species = SP_HUMAN;
        you.char_class = JOB_MONK;
        you.chr_class_name = get_job_name(you.char_class);
        you.hp = you.hp_max = 20;
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        you.num_turns = 42;
        you.set_position(position);
        REQUIRE_FALSE(crawl_state.game_is_arena());
        REQUIRE(crawl_state.need_save);
        REQUIRE_FALSE(you.wizard);
        REQUIRE_FALSE(you.explore);
        REQUIRE_FALSE(you.suppress_wizard);
        item_def collectible;
        collectible.base_type = base;
        collectible.sub_type = base == OBJ_RUNES ? int(RUNE_SWAMP) : int(GEM_DUNGEON);
        collectible.quantity = 1;
        collectible.flags |= ISFLAG_IDENTIFIED;
        string expected;
        {
            ScopedLangEn english;
            expected = "found " + collectible.name(DESC_A) + ".";
        }
        const string type = base == OBJ_RUNES ? "rune" : "gem.found";
        unlink_u(filename.c_str());
        milestone_check(collectible);
        REQUIRE(Options.language == language);
        const vector<string> records = read_records();
        REQUIRE(records.size() == 1);
        const xlog_fields fields(records.front());
        CHECK(fields.str_field("type") == type);
        CHECK(fields.str_field("milestone") == expected);
        CHECK(fields.int_field("turn") == you.num_turns);
        CHECK(fields.str_field("name") == you.your_name);
        CHECK(you.props["last_milestone"].get_string() == expected);
        CHECK(you.props["last_milestone_type"].get_string() == type);
        CHECK(you.props["last_milestone_turn"].get_int() == you.num_turns);
        // The same normal player repeats the real producer/consumer call;
        // the duplicate gate must leave the complete file unchanged.
        milestone_check(collectible);
        CHECK(Options.language == language);
        CHECK(read_records() == records);
        CHECK_FALSE(you.wizard);
        CHECK_FALSE(you.explore);
        CHECK_FALSE(you.suppress_wizard);
    }
    CHECK(Options.language == lang_t::ZH);
}
#endif

TEST_CASE("issue169: sticky flame cleanup follows real duration consumers",
          "[zh-translation][issue-169][sticky-flame]")
{
    init_properties();
    init_duration_index();
    init_mut_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<bool> need_save(crawl_state.need_save, false);
    no_notes suppress_notes;
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool invisible : {false, true})
    for (int power : {1, 6})
    {
        CAPTURE(language, invisible, power);
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 1000;
        you.duration[DUR_INVIS] = invisible ? 50 : 0;
        const int invis_duration = you.duration[DUR_INVIS];
        you.equipment.update();
        scoped_monspeak_world world;
        msgwin_temporary_mode temporary;
        temporary_message_rollback rollback;
        rng::subgenerator fixed_rng(169, power);
        const auto check_cleared = []() {
            CHECK(you.duration[DUR_STICKY_FLAME] == 0);
            CHECK_FALSE(you.props.exists(STICKY_FLAMER_KEY));
            CHECK_FALSE(you.props.exists(STICKY_FLAME_AUX_KEY));
            CHECK_FALSE(you.props.exists(STICKY_FLAME_POWER_KEY));
        };
        REQUIRE(sticky_flame_player(power, 3, "an orc", "sticky flame"));
        REQUIRE(you.duration[DUR_STICKY_FLAME] == 30);
        const int hp_before = you.hp;
        const int turns_before = you.num_turns;
        const string finished = T_("The liquid flame finally runs out.");
        {
            msg::tee messages;
            dec_sticky_flame_player(BASELINE_DELAY);
            CHECK(you.duration[DUR_STICKY_FLAME] == 20);
            CHECK(you.props[STICKY_FLAMER_KEY].get_string() == "an orc");
            CHECK(you.props[STICKY_FLAME_AUX_KEY].get_string() == "sticky flame");
            CHECK(you.props[STICKY_FLAME_POWER_KEY].get_int() == power);
            CHECK(messages.get_store().find(finished) == string::npos);
        }
        CHECK(you.hp < hp_before);
        CHECK(you.hp >= hp_before - 2 * power);
        CHECK(you.duration[DUR_INVIS] == invis_duration);
        {
            msg::tee messages;
            // The consumer clamps this delay to the remaining 20 aut.
            dec_sticky_flame_player(100);
            CHECK(messages.get_store().find(finished) != string::npos);
            check_cleared();
        }
        CHECK(you.hp > 0);
        CHECK(you.duration[DUR_INVIS] == invis_duration);
        CHECK(you.num_turns == turns_before);

        REQUIRE(sticky_flame_player(power, 9, "an orc", "sticky flame"));
        const int hp_before_moving = you.hp;
        shake_off_sticky_flame();
        CHECK(you.duration[DUR_STICKY_FLAME] == 30);
        CHECK(you.props.exists(STICKY_FLAME_POWER_KEY));
        {
            msg::tee messages;
            shake_off_sticky_flame();
            CHECK(messages.get_store().find(T_("You shake off the liquid flame."))
                  != string::npos);
            check_cleared();
        }
        CHECK(you.hp == hp_before_moving);
        REQUIRE(sticky_flame_player(power, 3, "an orc", "sticky flame"));
        env.grid(you.pos()) = DNGN_SHALLOW_WATER;
        const int hp_before_water = you.hp;
        {
            msg::tee messages;
            dec_sticky_flame_player(BASELINE_DELAY);
            CHECK(messages.get_store().find(
                T_("You dive into the water, extinguishing the flames!")) != string::npos);
            check_cleared();
        }
        CHECK(you.hp == hp_before_water);
        CHECK(you.duration[DUR_INVIS] == invis_duration);
        CHECK(Options.language == language);
    }
}

TEST_CASE("issue170: god pitch emits complete altar sentences and keeps default pauses",
          "[zh-translation][issue-170][altar][force-more]")
{
    init_properties();
    init_mut_index();
    init_duration_index();
    game_options defaults;
    defaults.include_utf8(datafile_path("defaults/messages.txt"), false, false);
    // Use the parsed production filters, rather than a test-only regex copy.
    const message_filter *english_pause = nullptr;
    const message_filter *chinese_pause = nullptr;
    for (const auto &filter : defaults.force_more_message)
    {
        if (filter.pattern.tostring() == "You .* the altar of")
            english_pause = &filter;
        if (filter.pattern.tostring() == "你.*的祭坛")
            chinese_pause = &filter;
    }
    REQUIRE(english_pause != nullptr);
    REQUIRE(chinese_pause != nullptr);
    struct prayer_case
    {
        species_type species;
        transformation form;
        bool flying;
        const char *action;
    };
    const prayer_case prayers[] = {
        {SP_HUMAN, transformation::none, false, "kneel at"},
        {SP_FELID, transformation::none, false, "sit before"},
        {SP_OCTOPODE, transformation::none, false, "curl up in front of"},
        {SP_NAGA, transformation::none, false, "coil in front of"},
        {SP_HUMAN, transformation::none, true, "hover solemnly before"},
        {SP_HUMAN, transformation::tree, false, "sway towards"},
        {SP_HUMAN, transformation::bat, true, "perch on"},
        {SP_HUMAN, transformation::wisp, true, "swirl around"},
        {SP_HUMAN, transformation::dragon, false, "bow your head before"},
        {SP_HUMAN, transformation::fungus, false, "release spores on"},
        {SP_HUMAN, transformation::jelly, false, "squish down before"},
        {SP_HUMAN, transformation::spider, false, "crawl onto"},
        {SP_HUMAN, transformation::storm, true, "place yourself before"},
        {SP_HUMAN, transformation::sphinx, false, "curl up before"},
        {SP_HUMAN, transformation::walking_scroll, false, "unroll yourself before"},
        {SP_HUMAN, transformation::fortress_crab, false, "scuttle before"},
        // Flying overrides the species verb but not a naturally flying form's
        // custom action; a form that forbids flight keeps its ground action.
        {SP_NAGA, transformation::none, true, "hover solemnly before"},
        {SP_HUMAN, transformation::tree, true, "sway towards"},
    };
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    // Keep this test noninteractive; filter matching is checked explicitly.
    unwind_var<vector<message_filter>> mores(Options.force_more_message, {});
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (const auto &prayer : prayers)
    {
        CAPTURE(language, prayer.action);
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = prayer.species;
        you.form = prayer.form;
        you.duration[DUR_FLIGHT] = prayer.flying ? 10 : 0;
        you.penance[GOD_TROG] = 1; // real early refusal, after the announcement
        you.turn_is_over = true;
        you.equipment.update();
        scoped_monspeak_world world;
        const string key = "You " + string(prayer.action) + " the altar of %s.";
        string expected;
        const string god = god_name(GOD_TROG);
        {
            ScopedLangEn canonical;
            CHECK(get_form()->player_prayer_action() == prayer.action);
        }
        CHECK(Options.language == language);
        expected = make_stringf(T_(key.c_str()), god.c_str());
        if (language == lang_t::ZH)
        {
            REQUIRE(string(T_(key.c_str())) != key);
            CHECK(contains_non_ascii(god));
            CHECK(expected.find(prayer.action) == string::npos);
        }
        const player before = you;
        msgwin_temporary_mode temporary;
        temporary_message_rollback rollback;
        msg::tee messages;
        god_pitch(GOD_TROG);
        const string first_line = strip_tee_colour_tag(
            messages.get_store().substr(0, messages.get_store().find('\n')));
        CHECK(first_line == expected);
        CHECK((language == lang_t::ZH ? chinese_pause : english_pause)
              ->is_filtered(MSGCH_PLAIN, first_line));
        CHECK(Options.language == language);
        CHECK(you.religion == before.religion);
        CHECK(you.penance[GOD_TROG] == before.penance[GOD_TROG]);
        CHECK(you.raw_piety == before.raw_piety);
        CHECK(you.species == before.species);
        CHECK(you.form == before.form);
        CHECK(you.duration[DUR_FLIGHT] == before.duration[DUR_FLIGHT]);
        CHECK_FALSE(you.turn_is_over);
    }
    // The missionary route is a separate preexisting complete sentence.
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.penance[GOD_BEOGH] = 1;
        you.equipment.update();
        scoped_monspeak_world world;
        REQUIRE(env.grid(you.pos()) != DNGN_ALTAR_BEOGH);
        msgwin_temporary_mode temporary;
        temporary_message_rollback rollback;
        msg::tee messages;
        god_pitch(GOD_BEOGH);
        CHECK(strip_tee_colour_tag(messages.get_store()).find(
            T_("You bow before the missionary of Beogh.")) == 0);
        CHECK(you.religion == GOD_NO_GOD);
        CHECK(Options.language == language);
    }
}

TEST_CASE("issue171: A-menu legend follows temporary mutation state",
          "[zh-translation][issue-171][mutation-legend]")
{
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool transient : {false, true})
    for (bool future : {false, true})
    for (bool suppressed : {false, true})
    {
        CAPTURE(language, transient, future, suppressed);
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.form = suppressed ? transformation::tree : transformation::none;
        if (transient)
        {
            you.mutation[MUT_STRONG] = 1;
            you.temp_mutation[MUT_STRONG] = 1;
        }
        if (suppressed)
            you.mutation[MUT_CLAWS] = 1;
        const player before = you;
        const char *transient_key = "<magenta>[]</magenta>: Transient mutations.\n";
        const string expected_transient = T_(transient_key);
        string expected;
        if (suppressed)
            expected += T_("<darkgrey>()</darkgrey>: Suppressed.\n");
        if (transient)
            expected += expected_transient;
        if (future)
        {
            expected += string(language == lang_t::ZH
                ? "<darkgrey>[]</darkgrey>：" : "<darkgrey>[]</darkgrey>: ")
                + string(T_("Gained at a future XL.")) + "\n";
        }
        const string legend = mutation_menu_legend(future);
        CHECK(legend == expected);
        if (suppressed && language == lang_t::ZH)
        {
            CHECK(legend.find("Suppressed") == string::npos);
            CHECK(legend.find("被抑制") != string::npos);
        }
        if (transient && language == lang_t::ZH)
        {
            CHECK(expected_transient != transient_key);
            CHECK(expected_transient.find("<magenta>[]</magenta>") == 0);
            CHECK(expected_transient.back() == '\n');
        }
        i18n_cache_clear();
        CHECK(mutation_menu_legend(future) == legend);
        CHECK(Options.language == language);
        for (int i = 0; i < NUM_MUTATIONS; ++i)
        {
            CHECK(you.mutation[i] == before.mutation[i]);
            CHECK(you.temp_mutation[i] == before.temp_mutation[i]);
            CHECK(you.innate_mutation[i] == before.innate_mutation[i]);
        }
    }
}

TEST_CASE("issue172: complete equipment refusals preserve the real operation gate",
          "[zh-translation][issue-172][equipment-refusal]")
{
    init_properties();
    init_mut_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool wear : {false, true})
    for (int domain : {0, 1, 2})
    {
        CAPTURE(language, wear, domain);
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.form = domain == 2 ? transformation::none : transformation::wisp;
        you.transform_uncancellable = true;
        if (domain == 2)
            you.mutation[MUT_NO_JEWELLERY] = 1;
        you.equipment.update();
        scoped_monspeak_world world;
        const operation_types oper = domain == 0
            ? (wear ? OPER_WEAR : OPER_TAKEOFF)
            : (wear ? OPER_PUTON : OPER_REMOVE);
        const char *key = domain == 0
            ? (wear ? "You can't wear anything in your present form."
                    : "You can't remove anything in your present form.")
            : domain == 1
                ? (wear ? "You can't wear jewellery in your present form."
                        : "You can't remove jewellery in your present form.")
                : (wear ? "You can't wear jewellery."
                        : "You can't remove jewellery.");
        if (domain == 0)
            REQUIRE_FALSE(form_can_wear());
        else
        {
            REQUIRE(you_can_wear(SLOT_RING, true) == false);
            REQUIRE(you_can_wear(SLOT_AMULET, true) == false);
        }
        you.hp = you.hp_max = 100;
        you.gold = 123;
        you.time_taken = 10;
        you.turn_is_over = false;
        item_def &target = you.inv[0];
        target.base_type = domain == 0 ? OBJ_ARMOUR : OBJ_JEWELLERY;
        target.sub_type = domain == 0 ? int(ARM_ROBE) : int(RING_PROTECTION);
        target.quantity = 1;
        target.flags = ISFLAG_IDENTIFIED;
        target.pos = ITEM_IN_INVENTORY;
        target.link = 0;
        const player before = you;
        const string expected = T_(key);
        msgwin_temporary_mode temporary;
        temporary_message_rollback rollback;
        msg::tee messages;
        CHECK_FALSE(use_an_item(oper, &target));
        CHECK(strip_tee_colour_tag(messages.get_store()) == expected + "\n");
        if (language == lang_t::ZH)
        {
            CHECK(expected != key);
            CHECK_FALSE(contains_non_ascii(key));
            CHECK(contains_non_ascii(expected));
            CHECK(messages.get_store().find(" in your present form") == string::npos);
        }
        CHECK(Options.language == language);
        CHECK(you.hp == before.hp);
        CHECK(you.gold == before.gold);
        CHECK(you.time_taken == before.time_taken);
        CHECK(you.turn_is_over == before.turn_is_over);
        CHECK(you.form == before.form);
        CHECK(you.inv[0].flags == before.inv[0].flags);
        CHECK(you.inv[0].quantity == before.inv[0].quantity);
        CHECK(you.equipment.get_slot_items(SLOT_ALL_EQUIPMENT).empty());
    }
}

TEST_CASE("issue172: real weapon removal and equipment preview use unwield",
          "[zh-translation][issue-172][unwield]")
{
    init_properties();
    init_mut_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<bool> need_save(crawl_state.need_save, true);
    no_notes suppress_notes;
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.equipment.update();
        scoped_monspeak_world world;
        item_def &weapon = you.inv[0];
        weapon.base_type = OBJ_WEAPONS;
        weapon.sub_type = WPN_SHORTBOW;
        weapon.quantity = 1;
        weapon.flags = ISFLAG_IDENTIFIED;
        weapon.pos = ITEM_IN_INVENTORY;
        weapon.link = 0;
        weapon.slot = 'a';
        rng::subgenerator fixed_rng(172, 172);
        REQUIRE(make_item_randart(weapon, true));
        weapon.flags |= ISFLAG_IDENTIFIED;
        for (int prop = 0; prop < ART_PROPERTIES; ++prop)
            artefact_set_property(weapon, static_cast<artefact_prop_type>(prop), 0);
        artefact_set_property(weapon, ARTP_AC, 3);
        equip_item(SLOT_WEAPON, 0, false, true);
        REQUIRE(you.weapon() == &weapon);
        const string verb = T_("unwield");
        CHECK(item_unequip_verb(weapon) == verb);
        if (language == lang_t::EN)
            CHECK(verb == "unwield");
        else
            CHECK(verb != "unwield");
        const string preview = get_item_description(weapon);
        const string preview_prefix = T_("If you ") + verb + T_(" this ");
        CHECK(preview.find(preview_prefix) != string::npos);
        CHECK(preview.find("take off weapon") == string::npos);
        const string expected = make_stringf(T_("You %s %s."), verb.c_str(),
                                             weapon.name(DESC_YOUR).c_str());
        string canonical;
        {
            ScopedLangEn english;
            canonical = weapon.name(DESC_A);
        }
        const auto flags = weapon.flags;
        you.time_taken = BASELINE_DELAY;
        msgwin_temporary_mode temporary;
        temporary_message_rollback rollback;
        msg::tee messages;
        do_equipment_change(nullptr, SLOT_WEAPON, {&weapon}, false);
        CHECK(strip_tee_colour_tag(messages.get_store()).find(expected + "\n") == 0);
        CHECK(messages.get_store().find("take off weapon") == string::npos);
        CHECK(you.weapon() == nullptr);
        CHECK(you.time_taken == BASELINE_DELAY / 2);
        CHECK(weapon.flags == flags);
        CHECK(weapon.quantity == 1);
        CHECK(you.hp == 100);
        CHECK(Options.language == language);
        {
            ScopedLangEn english;
            CHECK(weapon.name(DESC_A) == canonical);
        }
        CHECK(Options.language == language);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: monster equipment messages localize the final period",
                 "[zh-translation][monster-equipment]")
{
    init_properties();
    init_mut_index();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    scoped_monspeak_world world;
    monster *orc = world.place(MONS_ORC);
    REQUIRE(orc != nullptr);

    const int index = get_mitm_slot();
    REQUIRE(index != NON_ITEM);
    item_def &weapon = env.item[index];
    weapon.base_type = OBJ_WEAPONS;
    weapon.sub_type = WPN_CLUB;
    weapon.quantity = 1;
    weapon.flags = ISFLAG_IDENTIFIED;
    weapon.pos = coord_def(-1, -1);
    weapon.set_holding_monster(*orc);
    orc->inv[MSLOT_WEAPON] = index;

    msgwin_temporary_mode temporary;
    unwinder clear_messages([]() { msgwin_clear_temporary(); });

    msg::tee unequipped;
    REQUIRE(orc->unequip(MSLOT_WEAPON, true));
    CHECK(unequipped.get_store().find("卸下") != string::npos);
    CHECK(unequipped.get_store().find(".") == string::npos);
    CHECK(unequipped.get_store().find("。") != string::npos);

    msgwin_clear_temporary();
    msg::tee departed;
    simple_monster_message(*orc, T_(" departs this earthly plane."));
    CHECK(departed.get_store().find(" ") == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: axe category description has no English spacing or period",
                 "[zh-translation][item-description][playtest]")
{
    item_def axe;
    axe.base_type = OBJ_WEAPONS;
    axe.sub_type = WPN_HAND_AXE;
    axe.quantity = 1;
    axe.flags = ISFLAG_IDENTIFIED;
    axe.pos = coord_def(-1, -1);

    const string description = get_item_description(axe);
    CHECK(description.find("斧类") != string::npos);
    CHECK(description.find("。 它会") == string::npos);
    CHECK(description.find("较少伤害.") == string::npos);
    CHECK(description.find("较少伤害。") != string::npos);
}


namespace
{
// Expose inherited protected virtual interfaces, without duplicating rendering
// or introducing a test-only production hook. Dispatch remains melee_attack's.
struct extended_playtest_melee : melee_attack
{
    using melee_attack::melee_attack;
    using attack::set_attack_verb;
    using attack::announce_hit;
    using attack::calc_elemental_brand_damage;
    using attack::handle_phase_hit;
};
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: speech and custom weapon display boundaries",
                 "[zh-translation][extended-playtest]")
{
    init_monsters();
    init_properties();
    init_zap_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        scoped_monspeak_world world;
        monster *speaker = world.place(MONS_HOUND);
        REQUIRE(speaker);
        for (const auto feature : {DNGN_FLOOR, DNGN_SHALLOW_WATER,
                                   DNGN_DEEP_WATER, DNGN_LAVA,
                                   DNGN_ALTAR_ZIN})
        {
            env.grid(speaker->pos()) = feature;
            const string surface = do_mon_str_replacements("@surface@", *speaker);
            REQUIRE(surface.find('@') == string::npos);
            if (language == lang_t::ZH)
                CHECK(contains_non_ascii(surface));
            else
                CHECK(surface == (feature == DNGN_FLOOR ? "ground"
                                  : feature == DNGN_LAVA ? "lava"
                                  : feature == DNGN_ALTAR_ZIN ? "altar" : "water"));
        }
        env.grid(speaker->pos()) = DNGN_FLOOR;
        const string speech = do_mon_str_replacements("@says@", *speaker, S_SHOUT);
        if (language == lang_t::ZH)
            CHECK(contains_non_ascii(speech));
        else
            CHECK(speech == "shouts");
        for (const char *name : {"scythe", "hammer", "untranslated custom weapon"})
        {
            item_def weapon;
            weapon.base_type = OBJ_WEAPONS;
            weapon.sub_type = WPN_HALBERD;
            weapon.quantity = 1;
            weapon.props[ITEM_NAME_KEY] = name;
            const string display = weapon.name(DESC_PLAIN);
            CHECK(weapon.props[ITEM_NAME_KEY].get_string() == name);
            CHECK(item_base_name(weapon) == name);
            CHECK(weapon.name(DESC_DBNAME) == name);
            CHECK(item_english_name(weapon) == name);
            if (language == lang_t::ZH && string(name) != "untranslated custom weapon")
                CHECK(contains_non_ascii(display));
            else
                CHECK(display == name);
            // The real DB lookup uses the canonical custom name, including
            // the normal missing-entry fallback for an unknown custom name.
            const string database_description = getLongDescription(weapon.name(DESC_DBNAME));
            CHECK(database_description == getLongDescription(name));
            const string inspection = get_item_description(weapon);
            CHECK_FALSE(inspection.empty());
            if (string(name) != "untranslated custom weapon")
            {
                REQUIRE_FALSE(database_description.empty());
                REQUIRE(database_description.back() == '\n');
                // get_item_description replaces the DB's final newline with
                // a blank before appending weapon properties.
                CHECK(inspection.find(database_description.substr(
                          0, database_description.size() - 1)) != string::npos);
            }
            else
                CHECK(database_description.empty());
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: high damage production announcements",
                 "[zh-translation][extended-playtest]")
{
    init_monsters();
    init_properties();
    init_zap_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    you.mutation[MUT_WIELD_OFFHAND] = 1;
    you.equipment.update();
    for (int slot = 0; slot < 2; ++slot)
    {
        item_def &equipped = you.inv[slot];
        equipped.base_type = OBJ_WEAPONS;
        equipped.sub_type = WPN_DAGGER;
        equipped.quantity = 1;
        equipped.link = slot;
        equipped.pos = ITEM_IN_INVENTORY;
        you.equipment.add(equipped, SLOT_WEAPON);
    }
    REQUIRE(you.offhand_weapon());
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        scoped_monspeak_world world;
        monster *target = world.place(MONS_CYCLOPS);
        REQUIRE(target);
        target->hit_points = target->max_hit_points = 1000;
        item_def weapon;
        weapon.base_type = OBJ_WEAPONS;
        weapon.quantity = 1;
        // These real weapon damage types traverse the original random tables.
        for (auto subtype : {WPN_SPEAR, WPN_BROAD_AXE, WPN_MACE, WPN_WHIP})
        {
            weapon.sub_type = subtype;
            extended_playtest_melee hit(&you, target);
            hit.set_weapon(&weapon);
            hit.needs_message = true;
            hit.attacker_visible = hit.defender_visible = true;
            hit.damage_done = 60;
            hit.charge_pow = 10;
            set<string> selected;
            for (int i = 0; i < 200; ++i)
            {
                hit.set_attack_verb(60);
                selected.insert(hit.attack_verb + "/" + hit.verb_degree);
                msgwin_temporary_mode temporary;
                unwinder clear([]() { msgwin_clear_temporary(); });
                msg::tee observed;
                hit.announce_hit();
                const string line = strip_tee_colour_tag(observed.get_store());
                INFO(line);
                CHECK(line.find(target->name(DESC_THE)) != string::npos);
                CHECK(line.find(attack_strength_punctuation(60)) != string::npos);
                CHECK(line.find('%') == string::npos);
                CHECK(line.find(weapon.name(DESC_YOUR, false, false, false)) != string::npos);
                if (language == lang_t::ZH)
                {
                    CHECK_FALSE(rule_mixed_cn_en(line));
                    // Result clauses must contain target before the result;
                    // analogy clauses supply their own action, without the old
                    // bare modifier immediately before the inflected verb.
                    CHECK(line.find("成碎片剁") == string::npos);
                    CHECK(line.find("成碎条切") == string::npos);
                }
                else
                {
                    string degree = hit.verb_degree;
                    if (!degree.empty() && degree[0] != '\'')
                        degree = " " + degree;
                    const string expected = "You " + hit.attack_verb + " "
                        + target->name(DESC_THE) + degree
                        + T_(" with ") + weapon.name(DESC_YOUR, false, false, false)
                        + make_stringf(T_(" and electrocute %s"),
                            target->pronoun(PRONOUN_OBJECTIVE).c_str()) + "!!!";
                    CHECK(line == expected + "\n");
                }
            }
            CHECK(selected.size() == (subtype == WPN_WHIP ? 1 : subtype == WPN_SPEAR ? 4 : 5));
        }
        // Species-specific clauses bypass the random tables (turkey/ham/onion).
        weapon.sub_type = WPN_BROAD_AXE;
        for (auto type : {MONS_HOG, MONS_RAVEN, MONS_OGRE, MONS_DRAUGR})
        {
            target->type = type;
            extended_playtest_melee hit(&you, target);
            hit.set_weapon(&weapon);
            hit.needs_message = true;
            hit.attacker_visible = hit.defender_visible = true;
            hit.damage_done = 60;
            for (int i = 0; i < 30; ++i)
            {
                hit.set_attack_verb(60);
                msgwin_temporary_mode temporary;
                unwinder clear([]() { msgwin_clear_temporary(); });
                msg::tee observed;
                hit.announce_hit();
                const string line = observed.get_store();
                CHECK(line.find(target->name(DESC_THE)) != string::npos);
                CHECK(line.find(attack_strength_punctuation(60)) != string::npos);
                if (language == lang_t::ZH)
                    CHECK_FALSE(rule_mixed_cn_en(line));
            }
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: elemental severity and liquid fire production",
                 "[zh-translation][extended-playtest]")
{
    init_monsters();
    init_properties();
    init_zap_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        scoped_monspeak_world world;
        monster *target = world.place(MONS_UFETUBUS);
        REQUIRE(target);
        for (auto flavour : {BEAM_FIRE, BEAM_COLD})
        {
            // Ufetubi are fire-vulnerable but cold-resistant. A low cold
            // damage roll can legitimately become zero and produce no message.
            target->type = flavour == BEAM_FIRE ? MONS_UFETUBUS : MONS_HUMAN;
            REQUIRE(target->res_fire() == (flavour == BEAM_FIRE ? -1 : 0));
            REQUIRE(target->res_cold() == (flavour == BEAM_FIRE ? 1 : 0));
            extended_playtest_melee hit(&you, target);
            hit.damage_done = 60;
            hit.needs_message = true;
            hit.attacker_visible = hit.defender_visible = true;
            const string verb = flavour == BEAM_FIRE ? T_("burn")
                : C_("elemental brand verb", "freeze");
            hit.calc_elemental_brand_damage(flavour, verb.c_str());
            const string line = hit.special_damage_message;
            REQUIRE_FALSE(line.empty());
            if (language == lang_t::ZH)
            {
                CHECK_FALSE(rule_mixed_cn_en(line));
                if (flavour == BEAM_FIRE)
                {
                    const auto severity = line.find(T_("severely "));
                    CHECK(severity != string::npos);
                    CHECK(severity < line.find(verb));
                    CHECK(line.find(verb) < line.find(target->name(DESC_THE)));
                }
            }
            else
            {
                CHECK(line.find("you " + verb + " " + target->name(DESC_THE)) == 0);
                if (flavour == BEAM_FIRE)
                    CHECK(line.find("severely ") != string::npos);
            }
        }
        // The same production path must remain silent when resistance reduces
        // the minimum brand damage to zero; no random retry is necessary.
        target->type = MONS_UFETUBUS;
        extended_playtest_melee resisted(&you, target);
        resisted.damage_done = 1;
        resisted.needs_message = true;
        resisted.attacker_visible = resisted.defender_visible = true;
        resisted.calc_elemental_brand_damage(
            BEAM_COLD, C_("elemental brand verb", "freeze"));
        CHECK(resisted.special_damage == 0);
        CHECK(resisted.special_damage_message.empty());
        for (int repeat = 0; repeat < 2; ++repeat)
        {
            msgwin_temporary_mode temporary;
            unwinder clear([]() { msgwin_clear_temporary(); });
            msg::tee observed;
            REQUIRE(sticky_flame_player(10, 2, "test"));
            const string line = observed.get_store();
            if (language == lang_t::ZH)
                CHECK_FALSE(rule_mixed_cn_en(line));
            else
                CHECK(line.find("intense liquid fire") != string::npos);
        }
        you.duration[DUR_STICKY_FLAME] = 0;
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: complete high damage clause catalog",
                 "[zh-translation][extended-playtest]")
{
    const char *keys[] = {
        "You spit %1$s like the proverbial pig%2$s%3$s%4$s%5$s",
        "You attack %1$s's weak point%2$s%3$s%4$s%5$s",
        "You dice %1$s like an onion%2$s%3$s%4$s%5$s",
        "You fracture %1$s into splinters%2$s%3$s%4$s%5$s",
        "You carve %1$s like the proverbial ham%2$s%3$s%4$s%5$s",
        "You carve %1$s like a turkey%2$s%3$s%4$s%5$s",
        "You shatter %1$s into splinters%2$s%3$s%4$s%5$s",
        "You splatter %1$s into a gooey mess%2$s%3$s%4$s%5$s",
        "You thrash %1$s mercilessly%2$s%3$s%4$s%5$s",
        "You squash %1$s like the proverbial ant%2$s%3$s%4$s%5$s",
        "You beat %1$s into a bloody pulp%2$s%3$s%4$s%5$s",
        "You spit %1$s like a pig%2$s%3$s%4$s%5$s",
        "You skewer %1$s like a kebab%2$s%3$s%4$s%5$s",
        "You stick %1$s like a pincushion%2$s%3$s%4$s%5$s",
        "You perforate %1$s like a sieve%2$s%3$s%4$s%5$s",
        "You open %1$s like a pillowcase%2$s%3$s%4$s%5$s",
        "You slice %1$s like a ripe choko%2$s%3$s%4$s%5$s",
        "You cut %1$s into ribbons%2$s%3$s%4$s%5$s",
        "You carve %1$s like a ham%2$s%3$s%4$s%5$s",
        "You chop %1$s into pieces%2$s%3$s%4$s%5$s",
        "You crush %1$s like a grape%2$s%3$s%4$s%5$s",
        "You beat %1$s like a drum%2$s%3$s%4$s%5$s",
        "You hammer %1$s like a gong%2$s%3$s%4$s%5$s",
        "You pound %1$s like an anvil%2$s%3$s%4$s%5$s",
        "You flatten %1$s like a pancake%2$s%3$s%4$s%5$s",
        "You pound %1$s into fine dust%2$s%3$s%4$s%5$s",
        "You pummel %1$s like a punching bag%2$s%3$s%4$s%5$s",
        "You squash %1$s like an ant%2$s%3$s%4$s%5$s",
    };
    for (const char *key : keys)
    {
        INFO(key);
        const string translated = C_("melee hit", key);
        REQUIRE(translated != key);
        // Distinct sentinels verify that all five arguments survive, occur
        // exactly once, and no placeholder is left unresolved after format.
        const string rendered = make_stringf_p(translated.c_str(),
            "TARGET", "WEAPON", "CHARGE", "DAMAGE", "PUNCT");
        for (const char *sentinel : {"TARGET", "WEAPON", "CHARGE", "DAMAGE", "PUNCT"})
        {
            auto first = rendered.find(sentinel);
            REQUIRE(first != string::npos);
            CHECK(rendered.find(sentinel, first + 1) == string::npos);
        }
        CHECK(rendered.find('%') == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: polymorph messages and target list production",
                 "[zh-translation][extended-playtest]")
{
    init_monsters();
    init_properties();
    init_zap_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (bool shapeshifter : {false, true})
        {
            scoped_monspeak_world world;
            monster *target = world.place(MONS_HOUND);
            REQUIRE(target);
            define_monster(*target);
            if (shapeshifter)
                target->add_ench(ENCH_SHAPESHIFTER);
            const string old_name = target->name(DESC_THE);
            msgwin_temporary_mode temporary;
            unwinder clear([]() { msgwin_clear_temporary(); });
            msg::tee observed;
            REQUIRE(monster_polymorph(target, MONS_YAK));
            const string line = observed.get_store();
            INFO(line);
            CHECK(line.find(old_name) != string::npos);
            CHECK(line.find(mons_type_name(MONS_YAK, DESC_PLAIN)) != string::npos);
            CHECK(mons_type_name_en(MONS_YAK, DESC_A) == "a yak");
            if (language == lang_t::ZH)
            {
                CHECK(line.find("a ") == string::npos);
                CHECK_FALSE(rule_mixed_cn_en(line));
            }
            else
                CHECK(line.find(shapeshifter ? "changes into a yak!"
                                            : "evaporates and reforms as a yak!") != string::npos);
        }
        scoped_monspeak_world world;
        monster *target = world.place(MONS_HOUND);
        REQUIRE(target);
        define_monster(*target);
        auto &poly_set = target->props[POLY_SET_KEY].new_vector(SV_INT);
        poly_set.push_back(MONS_HORNET);
        poly_set.push_back(MONS_SWAMP_DRAKE);
        poly_set.push_back(MONS_ACID_DRAGON);
        monster_info info(target);
        targeter_beam beam(&you, 7, ZAP_POLYMORPH, SPELL_POLYMORPH, 50, 0, 0);
        const auto descriptions = desc_wl_success_chance(info, 50, &beam);
        REQUIRE(descriptions.size() == 2);
        INFO(descriptions[0]);
        if (language == lang_t::ZH)
        {
            CHECK(descriptions[0].find(" or ") == string::npos);
            CHECK_FALSE(rule_mixed_cn_en(descriptions[0]));
        }
        else
            CHECK(descriptions[0].find(", or ") != string::npos);
        for (auto type : {MONS_HORNET, MONS_SWAMP_DRAKE, MONS_ACID_DRAGON})
            CHECK(descriptions[0].find(mons_type_name(type, DESC_PLAIN)) != string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "spell world: polymorphed unique names preserve saved suffix identities",
                 "[zh-translation][spells-world-rereview]")
{
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    scoped_monspeak_world world;
    monster* serpent = world.place(MONS_SERPENT_OF_HELL);
    REQUIRE(serpent);
    define_monster(*serpent);
    REQUIRE(monster_polymorph(serpent, MONS_HELLWING));
    const string saved = "shaped Serpent of Hell";
    REQUIRE(serpent->mname == saved);
    REQUIRE(serpent->flags & MF_NAME_SUFFIX);
    for (lang_t language : {lang_t::ZH, lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string displayed = serpent->name(DESC_PLAIN);
        INFO(displayed);
        CHECK(displayed.find(mons_type_name(MONS_HELLWING, DESC_PLAIN)) != string::npos);
        CHECK((displayed.find(saved) != string::npos) == (language == lang_t::EN));
        CHECK(monster_info(serpent).full_name(DESC_PLAIN) == displayed);
        CHECK(serpent->name(DESC_DBNAME) == "hellwing");
        CHECK(serpent->mname == saved);
    }

    // Stored suffixes also reach the corpse display path. This fixture tests
    // saved-name rendering, not whether every original unique leaves a corpse.
    REQUIRE(mons_is_unique(MONS_CEREBOV));
    REQUIRE(mons_species(MONS_CEREBOV) == MONS_CEREBOV);
    for (const char* suffix : {"shaped Royal Jelly", "shaped Lernaean hydra",
                               "shaped Enchantress", "shaped Serpent of Hell",
                               "shaped CustomName"})
    {
        item_def corpse;
        corpse.base_type = OBJ_CORPSES;
        corpse.sub_type = CORPSE_BODY;
        corpse.quantity = 1;
        corpse.mon_type = MONS_YAK;
        corpse.props[CORPSE_NAME_KEY] = string(suffix);
        corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() = monster_flags_t(MF_NAME_SUFFIX).flags;
        for (lang_t language : {lang_t::ZH, lang_t::EN})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            const string displayed = corpse.name(DESC_PLAIN);
            INFO(displayed);
            CHECK(displayed.find(mons_type_name(MONS_YAK, DESC_PLAIN)) != string::npos);
            const bool literal = language == lang_t::EN || string(suffix) == "shaped CustomName";
            CHECK((displayed.find(suffix) != string::npos) == literal);
            CHECK(get_corpse_name(corpse) == suffix);
            // Database names and a suppressed unique species prefix retain
            // their existing raw suffix path, including custom identities.
            CHECK(corpse.name(DESC_DBNAME).find(suffix) != string::npos);
            corpse.mon_type = MONS_CEREBOV;
            CHECK(corpse.name(DESC_PLAIN).find(suffix) != string::npos);
            corpse.mon_type = MONS_YAK;
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "spell world: player spell details render complete conditional sentences",
                 "[zh-translation][spells-world-rereview]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    init_spell_descs();
    init_zap_index();
    unwind_var<player> restore_player(you);
    unwind_var<bool> live_game(crawl_state.need_save, true);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.experience_level = 20;
        const string inactive = player_spell_desc(SPELL_BATTLESPHERE);
        CHECK(inactive.find(language == lang_t::ZH ? "无法激活" : "not activated") != string::npos);
        REQUIRE(add_spell_to_memory(SPELL_MAGIC_DART));
        const string active = player_spell_desc(SPELL_BATTLESPHERE);
        INFO(active);
        CHECK(active.find(spell_title(SPELL_MAGIC_DART)) != string::npos);
        CHECK(active.find(language == lang_t::ZH ? "开火" : "fires when you cast") != string::npos);
        for (spell_type spell : {SPELL_SUMMON_ICE_BEAST, SPELL_SUMMON_SMALL_MAMMAL,
                                 SPELL_MARTYRS_KNELL})
        {
            const string description = player_spell_desc(spell);
            INFO(description);
            CHECK(description.find(number_in_words(summons_limit(spell, true))) != string::npos);
            CHECK(description.find(language == lang_t::ZH ? "此法术召唤的" : "summoned by this spell") != string::npos);
            if (spell == SPELL_MARTYRS_KNELL)
                CHECK(description.find(language == lang_t::ZH ? T_("martyred shade") : "martyred shade") != string::npos);
        }
        const string irradiate = player_spell_desc(SPELL_IRRADIATE);
        CHECK(irradiate.find("40%") != string::npos);
        CHECK(irradiate.find("40%%") == string::npos);
    }
}


namespace
{
struct extended_zero_damage_melee : extended_playtest_melee
{
    using extended_playtest_melee::extended_playtest_melee;
    // Control only combat randomness/AC. The actual hit/no-damage message,
    // monster attack lookup and its final rendering remain production code.
    int calc_damage() override { return 0; }
};
}

TEST_CASE("forms: pseudo-mutation help identities resolve real TextDB bodies",
          "[zh-translation][fakemutation-lookup]")
{
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        for (const char* id : {"vampire fangs", "bloodcurse", "hive swarm"})
        {
            CAPTURE(language, id);
            const string key = string(id) + " mutation";
            CHECK(mutation_from_name(id, false) == NUM_MUTATIONS);
            const auto keys = lookup_help_matching_keys(LOOKUP_HELP_MUTATION, id);
            CHECK(find(keys.begin(), keys.end(), key) != keys.end());
            CHECK_FALSE(getLongDescription(key).empty());
            const string title = uppercase_first(T_(id));
            if (language == lang_t::ZH)
                CHECK(title != uppercase_first(id));
            else
                CHECK(title == uppercase_first(id));
        }
    }
    // This covers the real help enumeration/lookup boundary; final popup
    // selection remains a separate interactive frontend check.
}

TEST_CASE("forms: eel messages use complete count-specific templates",
          "[zh-translation][form-display]")
{
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        for (species_type species : {SP_HUMAN, SP_OCTOPODE})
        for (int missing : {0, 1})
        {
            you.species = species;
            you.form = transformation::eel_hands;
            you.mutation[MUT_MISSING_HAND] = missing;
            const bool singular = you.arm_count() == 1;
            const string parts = hand_transform_parts();
            const Form* form = get_form();
            const string transformed = form->transform_message();
            const string restored = form->get_untransform_message();
            CHECK(transformed == make_stringf(singular
                      ? T_("Your %s turns into a wriggling electric eel!")
                      : T_("Your %s turn into a pair of wriggling electric eels!"),
                      parts.c_str()));
            CHECK(restored == make_stringf(singular
                      ? T_("Your %s reverts to its normal form.")
                      : T_("Your %s revert to their normal form."), parts.c_str()));
            const string eels = singular ? T_("an electric eel") : T_("electric eels");
            CHECK(form->get_description() == make_stringf_p(
                      T_("You have %1$s for your %2$s."), eels.c_str(), parts.c_str()));
            if (language == lang_t::ZH)
            {
                CHECK(restored.find("its") == string::npos);
                CHECK(restored.find("their") == string::npos);
                CHECK(transformed.find("electric eel") == string::npos);
            }
            else
            {
                CHECK(parts.find("a ") != 0);
                CHECK(transformed.find(singular ? "a wriggling electric eel!"
                                               : "a pair of wriggling electric eels!")
                      != string::npos);
            }
        }
    }
}

TEST_CASE("skills: title replacements localize genus and every weight class",
          "[zh-translation][skill-title]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        const string genus = C_("skill title genus", "God");
        // These words also describe an amulet property and a beam. A title
        // override must not replace the ordinary catalog meanings.
        if (language == lang_t::ZH)
        {
            CHECK(string(T_("Acrobat")) == "杂技");
            CHECK(string(T_("Vexing")) == "恼怒");
            CHECK(skill_title_by_rank(SK_DODGING, 3, SP_HUMAN,
                                      10, 20, 10, GOD_NO_GOD, 0, false) == "杂技师");
            CHECK(skill_title_by_rank(SK_HEXES, 0, SP_HUMAN,
                                      10, 20, 10, GOD_NO_GOD, 0, false) == "扰人者");
        }
        // Human has no separate adjective/genus data. Both fallback display
        // forms must localize while raw lookups retain their English identity.
        for (species::name_type type : {species::SPNAME_PLAIN,
                                       species::SPNAME_ADJ,
                                       species::SPNAME_GENUS})
        {
            CHECK(species::name(SP_HUMAN, type, true) == "Human");
            CHECK(species::name(SP_HUMAN, type) == T_("Human"));
        }
        const pair<skill_type, unsigned> human_titles[] = {
            {SK_LONG_BLADES, 3}, {SK_RANGED_WEAPONS, 2}, {SK_NECROMANCY, 4},
        };
        for (const auto& skill : human_titles)
        {
            const string actual = skill_title_by_rank(skill.first, skill.second,
                                                      SP_HUMAN, 10, 20, 10,
                                                      GOD_NO_GOD, 0, false);
            if (language == lang_t::ZH)
            {
                CHECK(actual.find(T_("Human")) != string::npos);
                CHECK(lowercase_string(actual).find("human") == string::npos);
            }
            else
                CHECK(lowercase_string(actual).find("human") != string::npos);
        }
        const string title = skill_title_by_rank(SK_NECROMANCY, 4, SP_DEMIGOD,
                                                 10, 20, 10, GOD_NO_GOD, 0, false);
        CHECK(title == replace_all(T_("@Genus_Short@ of Death"), "@Genus_Short@", genus));
        if (language == lang_t::ZH)
            CHECK(genus != "God");
        const pair<species_type, const char*> weights[] = {
            {SP_TROLL, "Heavy"}, {SP_NAGA, "Cruiser"},
            {SP_TENGU, "Feather"}, {SP_SPRIGGAN, "Fly"},
            {SP_DEEP_ELF, "Light"}, {SP_HUMAN, "Middle"},
        };
        for (const auto& weight : weights)
        {
            CAPTURE(language, weight.second);
            const string display = C_("skill title weight", weight.second);
            const string actual = skill_title_by_rank(SK_UNARMED_COMBAT, 4, weight.first,
                                                      10, 20, 10, GOD_NO_GOD, 0, false);
            CHECK(actual == replace_all(T_("@Weight@weight Champion"), "@Weight@", display));
            if (language == lang_t::ZH)
                CHECK(display != weight.second);
            else
                CHECK(actual == string(weight.second) + "weight Champion");
        }
        const string walker = skill_title_by_rank(SK_TRANSLOCATIONS, 4, SP_HUMAN,
                                                  10, 20, 10, GOD_NO_GOD, 0, false);
        if (language == lang_t::ZH)
        {
            CHECK(string(T_("Plane @Walker@")).find("@Walker@") != string::npos);
            CHECK(walker == replace_all(T_("Plane @Walker@"), "@Walker@",
                                        C_("skill title walker", "Walker")));
        }
        else
            CHECK(walker == "Plane Walker");
        CHECK(skill_title_by_rank(SK_NONE, 0) == T_("Adventurer"));
    }
}

TEST_CASE("forms: vampire gaze renders localized reflexives with one or two eyes",
          "[zh-translation][form-display]")
{
    init_monsters();
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.form = transformation::vampire;
        set_skill_level(SK_SHAPESHIFTING, 27);
        scoped_monspeak_world world;
        monster* target = world.place(MONS_CYCLOPS);
        REQUIRE(target);
        REQUIRE(you.can_see(*target));
        REQUIRE(target->can_see(you));
        for (int missing_eye : {0, 1})
        for (gender_type gender : {GENDER_NEUTER, GENDER_NEUTRAL})
        {
            CAPTURE(language, missing_eye, gender);
            you.mutation[MUT_MISSING_EYE] = missing_eye;
            target->props[MON_GENDER_KEY] = gender;
            target->del_ench(ENCH_DAZED);
            string message;
            for (int attempt = 0; attempt < 100 && !target->has_ench(ENCH_DAZED); ++attempt)
            {
                msgwin_temporary_mode temporary;
                unwinder clear([]() { msgwin_clear_temporary(); });
                msg::tee observed;
                vampire_mesmerism_check(*target);
                if (target->has_ench(ENCH_DAZED))
                    message = observed.get_store();
            }
            REQUIRE(target->has_ench(ENCH_DAZED));
            const string name = target->name(DESC_THE);
            const string reflexive = target->pronoun(PRONOUN_REFLEXIVE);
            const string expected = make_stringf_p(missing_eye
                      ? T_("%1$s loses %2$s in your eye.")
                      : T_("%1$s loses %2$s in your eyes."),
                      name.c_str(), reflexive.c_str());
            CHECK(message.find(expected) != string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(message.find("itself") == string::npos);
                CHECK(message.find("themself") == string::npos);
                CHECK(message.find(reflexive) == message.rfind(reflexive));
            }
        }
    }
}

TEST_CASE("forms: custom unarmed verbs localize only at player display sinks",
          "[zh-translation][form-display]")
{
    init_monsters();
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        no_notes suppress_notes;
        scoped_monspeak_world world;
        monster* target = world.place(MONS_CYCLOPS);
        REQUIRE(target);
        for (int index = 1; index < NUM_TRANSFORMS; ++index)
        {
            you.form = static_cast<transformation>(index);
            const FormAttackVerbs verbs = get_form()->uc_attack_verbs;
            if (!verbs.weak)
                continue;
            const char* raw[] = {verbs.weak, verbs.medium, verbs.strong, verbs.devastating};
            const int damage[] = {0, HIT_WEAK, HIT_MED, HIT_STRONG};
            for (size_t tier = 0; tier < ARRAYSZ(raw); ++tier)
            {
                CAPTURE(language, index, tier, raw[tier]);
                extended_playtest_melee hit(&you, target);
                hit.needs_message = true;
                hit.attacker_visible = hit.defender_visible = true;
                hit.damage_done = damage[tier];
                hit.set_attack_verb(damage[tier]);
                const string translated = C_("form unarmed attack", raw[tier]);
                CHECK(hit.attack_verb == translated);
                if (language == lang_t::ZH)
                    CHECK(translated != raw[tier]);
                else
                    CHECK(hit.attack_verb == raw[tier]);
                msgwin_temporary_mode temporary;
                unwinder clear([]() { msgwin_clear_temporary(); });
                msg::tee observed;
                hit.announce_hit();
                CHECK(observed.get_store().find(translated) != string::npos);
                // The immutable table stays English after rendering and cache
                // invalidation, including verbs used by quiver descriptions.
                i18n_cache_clear();
                CHECK(hit.attack_verb == translated);
            }
            const auto action = quiver::get_primary_action();
            REQUIRE(action);
            CHECK(action->quiver_verb() == C_("form unarmed attack", verbs.medium));
            CrawlHashTable saved;
            action->save(saved);
            CHECK(saved["type"].get_string() == "melee_action");
            const FormAttackVerbs after = get_form()->uc_attack_verbs;
            CHECK(string(after.medium) == verbs.medium);
        }
        // Use the real zero-damage message path, controlling only damage.
        you.form = transformation::fungus;
        extended_zero_damage_melee hit(&you, target);
        hit.needs_message = true;
        hit.attacker_visible = hit.defender_visible = true;
        hit.attk_flavour = AF_PLAIN;
        hit.set_attack_verb(0);
        msgwin_temporary_mode temporary;
        unwinder clear([]() { msgwin_clear_temporary(); });
        msg::tee observed;
        REQUIRE(hit.handle_phase_hit());
        const string line = observed.get_store();
        CHECK(line.find(C_("form unarmed attack", "release spores at")) != string::npos);
        if (language == lang_t::ZH)
            CHECK(line.find("release spores at") == string::npos);
        else
            CHECK(line.find("but do no damage.") != string::npos);
    }
}

TEST_CASE("forms: talisman previews and mutation dumps localize form labels",
          "[zh-translation][form-display]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_duration_index();
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.equipment.update();
        CHECK(get_form(transformation::wisp)->melding_description(true)
              == C_("form melding", "All Equipment"));
        CHECK(get_form(transformation::spider)->melding_description(true)
              == C_("form melding", "All Weapons and Armour"));
        for (int index = 1; index < NUM_TRANSFORMS; ++index)
        {
            you.form = static_cast<transformation>(index);
            const Form* form = get_form();
            if (talisman_for_form(you.form) == NUM_TALISMANS)
                continue;
            CAPTURE(language, index);
            item_def talisman;
            talisman.base_type = OBJ_TALISMANS;
            talisman.sub_type = talisman_for_form(you.form);
            talisman.quantity = 1;
            talisman.flags = ISFLAG_IDENTIFIED;
            const string preview = get_item_description(talisman);
            const pair<bool, const char*> labels[] = {
                {form->changes_anatomy, "Anatomy"},
                {form->changes_substance, "Substance"},
                {form->has_blood == FC_FORBID, "Blood"},
                {form->has_bones == FC_FORBID, "Bones"},
                {you.form == transformation::eel_hands, "Hands"},
            };
            for (const auto& label : labels)
            {
                if (!label.first)
                    continue;
                const string display = C_("form mutation suppression", label.second);
                CHECK(preview.find(display) != string::npos);
                if (language == lang_t::ZH)
                    CHECK(display != label.second);
            }
            if (you.form == transformation::spider)
            {
                CHECK(preview.find(C_("form melding", "All Weapons and Armour"))
                      != string::npos);
            }
            if (you.form == transformation::sphinx)
            {
                CHECK(preview.find(T_("Barding")) != string::npos);
                CHECK(preview.find(T_("Yes")) != string::npos);
                if (language == lang_t::ZH)
                    CHECK(preview.find("Yes") == string::npos);
            }
        }
        you.form = transformation::blade;
        set<string> variants;
        for (int skill : {17, 20, 25})
        {
            set_skill_level(SK_SHAPESHIFTING, skill);
            const int penalty = get_form()->get_body_ac_mult();
            const string fragment = penalty <= -45 ? "much less effective"
                                  : penalty < -20 ? "less effective"
                                                  : "slightly less effective";
            variants.insert(fragment);
            const string translated = T_(fragment.c_str());
            const string expected = make_stringf(T_("Your body armour is %s at protecting you."),
                                                 translated.c_str());
            CHECK(describe_muts_for_chardump(true).find(expected) != string::npos);
            if (language == lang_t::ZH)
                CHECK(translated != fragment);
        }
        CHECK(variants.size() == 3);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "extended playtest: monster spore and engulf production grammar",
                 "[zh-translation][extended-playtest]")
{
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    no_notes suppress_notes;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        scoped_monspeak_world world;
        monster *source = world.place(MONS_SLEEPCAP);
        REQUIRE(source);
        define_monster(*source);
        extended_zero_damage_melee spores(source, &you);
        spores.needs_message = true;
        spores.attacker_visible = spores.defender_visible = true;
        spores.attk_type = AT_SPORE;
        spores.attk_flavour = AF_PLAIN;
        {
            msgwin_temporary_mode temporary;
            unwinder clear([]() { msgwin_clear_temporary(); });
            msg::tee observed;
            REQUIRE(spores.handle_phase_hit());
            const string line = observed.get_store();
            INFO(line);
            if (language == lang_t::ZH)
            {
                CHECK(line.find("向你释放孢子，但没有造成伤害。") != string::npos);
                CHECK_FALSE(rule_mixed_cn_en(line));
            }
            else
                CHECK(line.find("releases spores at you but does no damage.") != string::npos);
        }
        source->type = MONS_UGLY_THING;
        define_monster(*source);
        extended_playtest_melee engulf(source, &you);
        engulf.needs_message = true;
        engulf.attacker_visible = engulf.defender_visible = true;
        engulf.attk_type = AT_ENGULF;
        engulf.attk_flavour = AF_PLAIN;
        engulf.damage_done = 10;
        {
            msgwin_temporary_mode temporary;
            unwinder clear([]() { msgwin_clear_temporary(); });
            msg::tee observed;
            engulf.announce_hit();
            const string line = observed.get_store();
            if (language == lang_t::ZH)
            {
                CHECK(line.find("engulf") == string::npos);
                CHECK_FALSE(rule_mixed_cn_en(line));
            }
            else
                CHECK(line.find("engulfs you") != string::npos);
        }
        monster_info info(source);
        describe_info description;
        bool stats = false;
        get_monster_db_desc(info, description, stats);
        const string text = description.body.str();
        if (language == lang_t::ZH)
        {
            const string expected = make_stringf_p(C_("monster description",
                "Despite %1$s appearance, %2$s can open doors.\n"),
                info.pronoun(PRONOUN_POSSESSIVE),
                info.pronoun(PRONOUN_SUBJECTIVE));
            CHECK(text.find(expected) != string::npos);
            CHECK(text.find("外表它的") == string::npos);
        }
        else
            CHECK(text.find("Despite its appearance, it can open doors.") != string::npos);
    }
}


TEST_CASE("round2: production mindburst messages preserve locale and identity",
          "[zh-translation][round2][messages]")
{
    init_monsters();
    init_zap_index();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (int heads : {1, 3})
    {
        CAPTURE(language, heads);
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        you.species = SP_HUMAN;
        scoped_monspeak_world world;
        monster* victim = world.place(MONS_HYDRA);
        REQUIRE(victim);
        victim->num_heads = heads;
        victim->hit_points = victim->max_hit_points = 1000;
        const string identity = victim->name(DESC_DBNAME);
        bolt beam;
        beam.flavour = BEAM_MINDBURST;
        beam.thrower = KILL_YOU;
        beam.source_id = MID_PLAYER;
        beam.damage = dice_def(1, 1);
        msg::tee messages;
        CHECK(beam.apply_enchantment_to_monster(victim) == MON_AFFECTED);
        const string output = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(output.find("精神受到冲击") != string::npos);
            CHECK(output.find("的的") == string::npos);
            CHECK(output.find(" is") == string::npos);
            CHECK(output.find(" are") == string::npos);
        }
        else
            CHECK(output.find(heads > 1 ? "minds are blasted" : "mind is blasted")
                  != string::npos);
        CHECK(victim->name(DESC_DBNAME) == identity);
        CHECK(victim->num_heads == heads);
    }
}

TEST_CASE("round2: discovery uses the real statue feature and keeps note snapshot",
          "[zh-translation][round2][notes]")
{
    init_monsters();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        scoped_monspeak_world world;
        const coord_def pos(21, 20);
        unwind_var<map_cell> restore_cell(env.map_knowledge(pos));
        unwind_var<vector<Note>> restore_notes(note_list);
        const bool old_notes_active = notes_are_active();
        unwinder restore_notes_active([&]() { activate_notes(old_notes_active); });
        activate_notes(true);
        note_list.clear();
        you.zot_orb_monster_known = true;
        you.zot_orb_monster = MONS_ORB_OF_WINTER;
        env.grid(pos) = DNGN_ZOT_STATUE;
        env.map_knowledge(pos) = map_cell();
        env.map_knowledge(pos).set_feature(DNGN_ZOT_STATUE);
        const string description = feature_description_at(pos, false, DESC_A);
        CHECK(description == (language == lang_t::ZH ? "寒冬之球雕像"
                             : "a statue of an orb of winter"));
        set_terrain_seen(pos);
        REQUIRE(note_list.size() == 1);
        CHECK(note_list[0].type == NOTE_SEEN_FEAT);
        CHECK(note_list[0].name == description + ".");
        CHECK(note_list[0].describe(false, false).find(description) != string::npos);
    }
}


TEST_CASE("round2: cornered fallback preserves speech protocol and monster identity",
          "[zh-translation][round2][messages]")
{
    init_monsters();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        scoped_monspeak_world world;
        monster* mon = world.place(MONS_ORC);
        REQUIRE(mon);
        mon->behaviour = BEH_CORNERED;
        const string identity = mon->name(DESC_DBNAME);
        REQUIRE(getSpeakString(identity + " cornered").empty());
        msg::tee messages;
        behaviour_event(mon, ME_CORNERED, &you);
        const string output = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(output.find("转身反击") != string::npos);
            CHECK(output.find("Cornered") == string::npos);
        }
        else
            CHECK(output.find("Cornered, the orc turns to fight!") != string::npos);
        CHECK(output.find("PLAIN:") == string::npos);
        CHECK(output.find("@the_monster@") == string::npos);
        CHECK(mon->name(DESC_DBNAME) == identity);
        CHECK(mon->behaviour == BEH_SEEK);
    }
}

TEST_CASE("round2: real digging wall messages preserve agent grammar",
          "[zh-translation][round2][messages]")
{
    init_monsters();
    init_zap_index();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool player_agent : {true, false})
    {
        CAPTURE(language, player_agent);
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        you = player();
        scoped_monspeak_world world;
        monster* mon = world.place(MONS_ORC);
        REQUIRE(mon);
        const coord_def wall(21, 20);
        unwind_var<map_cell> restore_wall(env.map_knowledge(wall));
        env.grid(wall) = DNGN_ROCK_WALL;
        bolt beam;
        zappy(ZAP_DIG, 50, !player_agent, beam);
        beam.source_id = player_agent ? MID_PLAYER : mon->mid;
        beam.thrower = player_agent ? KILL_YOU : KILL_MON;
        beam.target = wall;
        beam.use_target_as_pos = true;
        msg::tee messages;
        beam.affect_cell();
        CHECK(env.grid(wall) == DNGN_FLOOR);
        const string output = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(output.find("岩石碎成了小片") != string::npos);
            CHECK(output.find("The") == string::npos);
            CHECK(output.find("Some") == string::npos);
        }
        else
            CHECK(output.find(player_agent ? "The rock shatters into small pieces."
                                           : "Some rock shatters into small pieces.")
                  != string::npos);
    }
}

TEST_CASE("round2: summoned explosion residue uses a complete display sentence",
          "[zh-translation][round2][messages]")
{
    init_monsters();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::EN ? "en" : "zh");
        unwind_var<player> restore_player(you);
        unwind_var<bool> restore_need_save(crawl_state.need_save, false);
        unwind_var<use_animations_type> restore_animations(
            Options.use_animations, use_animations_type());
        you = player();
        you.hp = you.hp_max = 10000;
        scoped_monspeak_world world;
        monster* mon = world.place(MONS_ORC, coord_def(25, 25));
        REQUIRE(mon);
        mon->mark_summoned(SPELL_SUMMON_SMALL_MAMMAL, 20, false, true);
        mon->add_ench(mon_enchant(ENCH_INNER_FLAME, &you, 10, 1));
        const string name = mon->name(DESC_PLAIN);
        msg::tee messages;
        REQUIRE(explode_monster(mon, KILL_YOU, false));
        fire_final_effects();
        const string output = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(output.find(name + "的残留物") != string::npos);
            CHECK(output.find("residue") == string::npos);
            CHECK(output.find("The ") == string::npos);
        }
        else
            CHECK(output.find("The orc residue disappears in a puff of smoke.")
                  != string::npos);
    }
}

TEST_CASE("grouped: state intensification uses complete sentences",
          "[zh-translation][grouped-fixes]")
{
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool repeat : {false, true})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 1000;
        scoped_monspeak_world world;
        you.duration[DUR_CONF] = repeat ? 10 : 0;
        {
            msg::tee messages;
            REQUIRE(confuse_player(5, false, true));
            const string text = messages.get_store();
            CHECK(text.find(language == lang_t::ZH
                ? (repeat ? "你的混乱加重了。" : "你处于混乱状态。")
                : (repeat ? "You are more confused." : "You are confused.")) != string::npos);
        }
        you.duration[DUR_POISONING] = repeat ? 1000 : 0;
        {
            msg::tee messages;
            REQUIRE(poison_player(1, "test", "", true));
            CHECK(messages.get_store().find(language == lang_t::ZH
                ? (repeat ? "你的中毒加重了。" : "你中毒了。")
                : (repeat ? "You are more poisoned." : "You are poisoned.")) != string::npos);
        }
        you.duration[DUR_AGILITY] = repeat ? 10 : 0;
        {
            msg::tee messages;
            you.be_agile(5);
            const string text = messages.get_store();
            if (language == lang_t::ZH)
            {
                CHECK(text.find("更强的") == string::npos);
                CHECK(text.find("more ") == string::npos);
                CHECK((text.find("更加") != string::npos) == repeat);
            }
            else
                CHECK((text.find("more agile") != string::npos) == repeat);
        }
    }
}

TEST_CASE("grouped: potion adjective consumers localize repeated intensity",
          "[zh-translation][grouped-fixes]")
{
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (auto potion : {POT_BRILLIANCE, POT_ATTRACTION})
    for (bool repeat : {false, true})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.duration[potion == POT_BRILLIANCE ? DUR_BRILLIANCE : DUR_ATTRACTIVE] = repeat ? 10 : 0;
        msg::tee messages;
        REQUIRE(get_potion_effect(potion)->effect());
        const string text = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(text.find("更强的") == string::npos);
            CHECK(text.find("more ") == string::npos);
            CHECK((text.find("更加") != string::npos) == repeat);
        }
        else
            CHECK((text.find("more ") != string::npos) == repeat);
    }
}

TEST_CASE("grouped: custom shop fragments translate without changing stored names",
          "[zh-translation][grouped-fixes]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        shop_struct shop;
        shop.type = SHOP_GENERAL;
        shop.pos = coord_def(20, 20);
        shop.shop_name = "Corghil";
        shop.shop_type_name = "Information";
        shop.shop_suffix_name = "Kiosk";
        const string display = shop_name(shop);
        CHECK(display.find("Corghil") != string::npos);
        CHECK(display.find(language == lang_t::ZH ? "信息亭" : "Information Kiosk") != string::npos);
        CHECK(shop.shop_type_name == "Information");
        CHECK(shop.shop_suffix_name == "Kiosk");
        shop.shop_type_name = "Unregistered fixture specialty";
        CHECK(shop_name(shop).find(shop.shop_type_name) != string::npos);
    }
}

TEST_CASE("grouped: last unidentified item message localizes category only",
          "[zh-translation][grouped-fixes]")
{
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (auto base : {OBJ_WANDS, OBJ_POTIONS, OBJ_SCROLLS, OBJ_JEWELLERY})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        item_def item;
        item.base_type = base;
        item.sub_type = base == OBJ_WANDS ? WAND_FLAME : base == OBJ_POTIONS ? POT_HASTE
                      : base == OBJ_SCROLLS ? int(SCR_FEAR) : int(RING_PROTECTION);
        item.quantity = 1;
        for (int i = 0; i < get_max_subtype(base); ++i)
            you.type_ids[base][i] = true;
        you.type_ids[base][item.sub_type] = false;
        msg::tee messages;
        REQUIRE(maybe_identify_base_type(item));
        CHECK(type_is_identified(item));
        CHECK(item.base_type == base);
        const string text = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(text.find("你鉴定出了最后一种") != string::npos);
            for (const char* raw : {"wand", "potion", "scroll", "ring"})
                CHECK(text.find(raw) == string::npos);
        }
        else
            CHECK(text.find("You have identified the last ") != string::npos);
    }
}

TEST_CASE("grouped: expiring forms and durations keep canonical keys and translated display",
          "[zh-translation][grouped-fixes]")
{
    init_duration_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool expiring : {false, true})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.form = transformation::tree;
        you.duration[DUR_TRANSFORMATION] = expiring ? 1 : 1000;
        status_info info;
        REQUIRE(fill_status_info(DUR_TRANSFORMATION, info));
        CHECK(info.is_expiring == expiring);
        CHECK(info.short_db_key == (expiring ? "tree-form (expiring)" : "tree-form"));
        CHECK(info.short_text == (language == lang_t::ZH
            ? (expiring ? "树形态（即将消失）" : "树形态")
            : (expiring ? "tree-form (expiring)" : "tree-form")));
        CHECK(string(get_form()->wiz_name) == "tree");
        i18n_cache_clear();
        status_info rebuilt;
        REQUIRE(fill_status_info(DUR_TRANSFORMATION, rebuilt));
        CHECK(rebuilt.short_text == info.short_text);
        CHECK(rebuilt.short_db_key == info.short_db_key);
        you.duration[DUR_HASTE] = expiring ? 1 : 1000;
        status_info haste;
        REQUIRE(fill_status_info(STATUS_SPEED, haste));
        CHECK(haste.is_expiring == expiring);
        if (language == lang_t::ZH)
        {
            CHECK(haste.short_text.find("hasted") == string::npos);
            CHECK(haste.long_text.find("Your actions") == string::npos);
        }
    }
}

TEST_CASE("grouped: tree mutation menu and dump localize degree and suppressed legend",
          "[zh-translation][grouped-fixes]")
{
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.form = transformation::tree;
        you.mutation[MUT_CLAWS] = 1;
        const string text = describe_muts_for_chardump(false);
        const string legend = mutation_menu_legend(false);
        if (language == lang_t::ZH)
        {
            CHECK(text.find("greatly") == string::npos);
            CHECK(text.find("极大地") != string::npos);
            CHECK(legend.find("Suppressed") == string::npos);
            CHECK(legend.find("被抑制") != string::npos);
        }
        else
        {
            CHECK(text.find("greatly increased") != string::npos);
            CHECK(legend.find("Suppressed.") != string::npos);
        }
    }
}

TEST_CASE("grouped: single and multiple bat revival announcements use complete templates",
          "[zh-translation][grouped-fixes]")
{
    init_monsters();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (int count : {1, 4})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        scoped_monspeak_world world;
        monster* blork = world.place(MONS_BLORKULA_THE_ORCULA);
        REQUIRE(blork);
        const string identity = blork->name(DESC_DBNAME);
        msg::tee messages;
        blorkula_bat_merge_message(blork, count);
        const string text = messages.get_store();
        if (language == lang_t::ZH)
        {
            CHECK(text.find("重新出现") != string::npos);
            CHECK(text.find("The bat") == string::npos);
            CHECK(text.find(count == 1 ? "微微闪烁" : "重新聚集") != string::npos);
        }
        else
            CHECK(text.find(count == 1 ? "The bat shimmers and " : "The bats swarm back together and ") != string::npos);
        CHECK(blork->name(DESC_DBNAME) == identity);
    }
}

TEST_CASE("grouped: timed marker translates entity only at final display",
          "[zh-translation][grouped-fixes]")
{
    init_dungeon_lua();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        // Capture the Lua display boundary: crawl.mpr is deliberately disabled
        // before terminal initialization in this lightweight Catch environment.
        const int result = dlua.execstring(
            "crawl_require('dlua/lm_tmsg.lua'); "
            "local original = crawl.mpr; local output = {}; "
            "crawl.mpr = function(text) output[#output+1] = text end; "
            "local ok, err = pcall(function() "
            "local m = timed_msg{messages={}, entity='portcullis'}; "
            "m:emit_message(nil, '$F{The} has been lowered almost to the ground.'); "
            "assert(m.entity == 'portcullis', 'persistent entity changed'); "
            "m:emit_message(nil, {'$F', '$F{The}'}); "
            "local raw = timed_msg{messages={}, entity='fixture entity'}; "
            "raw:emit_message(nil, '$F'); "
            "assert(raw.entity == 'fixture entity'); "
            "assert(output[4] == 'a fixture entity' or output[4] == 'fixture entity', table.concat(output, ' | ')); "
            "if crawl.t_('portcullis') == 'portcullis' then "
            "assert(output[1] == 'the portcullis has been lowered almost to the ground.', table.concat(output, ' | ')); "
            "assert(output[2] == 'a portcullis', table.concat(output, ' | ')); assert(output[3] == 'the portcullis', table.concat(output, ' | ')); "
            "else assert(output[1] == '吊闸几乎已降至地面。', table.concat(output, ' | ')); "
            "assert(output[2] == '吊闸', table.concat(output, ' | ')); assert(output[3] == '吊闸', table.concat(output, ' | ')); end "
            "end); crawl.mpr = original; assert(ok, err)");
        INFO(dlua.error);
        REQUIRE(result == 0);
    }
}

TEST_CASE("grouped: regeneration attunement localizes ordinary equipment but preserves identity",
          "[zh-translation][grouped-fixes]")
{
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (auto amulet : {AMU_REGENERATION, AMU_MANA_REGENERATION})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.magic_points = you.max_magic_points = 20;
        item_def& item = you.inv[0];
        item.base_type = OBJ_JEWELLERY;
        item.sub_type = amulet;
        item.quantity = 1;
        item.link = 0;
        item.pos = ITEM_IN_INVENTORY;
        you.equipment.add(item, SLOT_AMULET);
        you.check_hp_regen_attunement = true;
        you.check_mp_regen_attunement = true;
        msg::tee messages;
        maybe_attune_regen_items();
        const string text = messages.get_store();
        CHECK(item.sub_type == amulet);
        CHECK_FALSE(you.check_hp_regen_attunement);
        CHECK_FALSE(you.check_mp_regen_attunement);
        if (language == lang_t::ZH)
        {
            CHECK(text.find("项链") != string::npos);
            CHECK(text.find("amulet") == string::npos);
            CHECK(text.find("attune") == string::npos);
        }
        else
            CHECK(text.find("Your amulet attunes itself to your body") != string::npos);
    }
}

TEST_CASE("grouped: fear wake message consumes player and monster possessives once",
          "[zh-translation][grouped-fixes]")
{
    init_monsters();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (int source_kind : {0, 1})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        scoped_monspeak_world world;
        monster* victim = world.place(MONS_ORC);
        REQUIRE(victim);
        victim->add_ench(mon_enchant(ENCH_FEAR, &you, 100));
        const string identity = victim->name(DESC_DBNAME);
        msg::tee messages;
        behaviour_event(victim, ME_WHACK, source_kind == 0 ? &you : nullptr);
        const string text = messages.get_store();
        INFO(text);
        CHECK_FALSE(victim->has_ench(ENCH_FEAR));
        if (language == lang_t::ZH)
        {
            CHECK(text.find(source_kind == 0 ? "你的攻击" : "这次攻击") != string::npos);
            CHECK(text.find("的的") == string::npos);
            CHECK(text.find("the") == string::npos);
        }
        else
            CHECK(text.find(source_kind == 0 ? "your attack" : "The attack") != string::npos);
        CHECK(victim->name(DESC_DBNAME) == identity);
    }
}

TEST_CASE("grouped: invisibility blockers and expiring status compose display separately from identity",
          "[zh-translation][grouped-fixes]")
{
    init_properties();
    init_duration_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool repeat : {false, true})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_HUMAN;
        you.duration[DUR_CORONA] = 100;
        you.duration[DUR_INVIS] = repeat ? 10 : 0;
        {
            msg::tee messages;
            REQUIRE(get_potion_effect(POT_INVISIBILITY)->effect());
            const string text = messages.get_store();
            INFO(text);
            if (language == lang_t::ZH)
            {
                CHECK(text.find("光晕的光芒") != string::npos);
                CHECK(text.find("你的的") == string::npos);
                CHECK(text.find("corona") == string::npos);
                CHECK(text.find("更强的") == string::npos);
                CHECK((text.find("更加") != string::npos) == repeat);
            }
            else
                CHECK(text.find("the glow from your corona prevents") != string::npos);
        }
        you.duration[DUR_INVIS] = 1;
        status_info info;
        REQUIRE(fill_status_info(STATUS_INVISIBLE, info));
        CHECK(info.short_db_key == "invisible (but backlit and visible)");
        if (language == lang_t::ZH)
        {
            CHECK(info.short_text.find("invisible") == string::npos);
            CHECK(info.long_text.find("invisible") == string::npos);
            CHECK(info.short_text.find("即将消失") != string::npos);
        }
        else
            CHECK(info.short_text == "invisible (but backlit and visible) (expiring)");
    }
}

TEST_CASE("grouped: real fragmentation puts damage punctuation after the player sentence",
          "[zh-translation][grouped-fixes]")
{
    init_monsters();
    init_zap_index();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.species = SP_GARGOYLE;
        you.mutation[MUT_STONE_BODY] = 1;
        you.hp = you.hp_max = 1000;
        scoped_monspeak_world world;
        monster* caster = world.place(MONS_KOBOLD_GEOMANCER);
        REQUIRE(caster);
        msg::tee messages;
        REQUIRE(cast_fragmentation(30, caster, you.pos(), false) == spret::success);
        const string text = messages.get_store();
        INFO(text);
        if (language == lang_t::ZH)
        {
            CHECK(text.find("你碎裂了") != string::npos);
            CHECK(text.find("你！") == string::npos);
            CHECK(text.find("你。") == string::npos);
        }
        else
            CHECK(text.find("You shatter") != string::npos);
    }
}

TEST_CASE("family: all valid Beogh species displays translate without altering species keys",
          "[zh-translation][family-fixes][names]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore(you);
        you = player();
        you.religion = GOD_BEOGH;
        for (int sp = 0; sp < NUM_SPECIES; ++sp)
        {
            const species_type species_id = static_cast<species_type>(sp);
            if (!species::is_valid(species_id))
                continue;
            you.species = species_id;
            const string key = species::orc_name(species_id);
            const string display = player_species_name();
            INFO(key << " => " << display);
            if (language == lang_t::ZH)
                CHECK(display != key);
            else
                CHECK(display == key);
            CHECK(species::orc_name(species_id) == key);
            if (species_id == SP_GARGOYLE && language == lang_t::ZH)
                CHECK(display == "石像鬼兽人");
        }
    }
}

TEST_CASE("family: custom shop fragments use shop context rather than unrelated global senses",
          "[zh-translation][family-fixes][shops]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (const char* fragment : {"Tomes", "Deal", "Range", "Timeless"})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        shop_struct shop;
        shop.type = SHOP_GENERAL;
        shop.pos = coord_def(20, 20);
        shop.shop_name = "Fixture";
        shop.shop_type_name = string(fragment) == "Timeless" ? fragment : "Information";
        shop.shop_suffix_name = string(fragment) == "Timeless" ? "Tomes" : fragment;
        const string text = shop_name(shop);
        INFO(text);
        if (language == lang_t::ZH)
        {
            CHECK(text.find(fragment) == string::npos);
            CHECK(text.find("Tomes") == string::npos);
            CHECK(text.find("发牌") == string::npos);
            CHECK(text.find("射程") == string::npos);
            CHECK(text.find("永恒者") == string::npos);
        }
        else
            CHECK(text.find(fragment) != string::npos);
        CHECK(shop.shop_type_name == (string(fragment) == "Timeless" ? fragment : "Information"));
        CHECK(shop.shop_suffix_name == (string(fragment) == "Timeless" ? "Tomes" : fragment));
    }
}

TEST_CASE("spell schools separate full names from compact list labels",
          "[zh-translation][spell-school-names]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    init_spell_descs();
    for (const auto school : spschools_type::range())
    {
        const string full = spelltype_long_name(school);
        const string short_name = spelltype_short_name(school);
        const string english = spelltype_long_name_en(school);
        INFO(english);
        if (language == lang_t::ZH)
        {
            CHECK(strwidth(full) == 6);
            CHECK(strwidth(short_name) == 4);
            CHECK(full == short_name + "系");
            CHECK(full == skill_name(spell_type2skill(school)));
        }
        else
            CHECK(full == english);
        // The .des/parser path must still accept English with Chinese display.
        CHECK(school_by_name(english) == school);
        CHECK(school_by_name(full) == school);
        CHECK(school_by_name(short_name) == school);
    }

    // Exercise production formatting with single- and mixed-school spells.
    const string compact = spell_schools_string(SPELL_BLINK, true);
    CHECK(compact == (language == lang_t::ZH ? "传送" : "Tloc"));
    CHECK(spell_schools_string(SPELL_BLINK)
          == (language == lang_t::ZH ? "传送系" : "Translocation"));
    CHECK(spell_schools_string(SPELL_FIREBALL, true)
          == (language == lang_t::ZH ? "咒法/火焰" : "Conj/Fire"));
    CHECK(spell_schools_string(SPELL_FIREBALL)
          == (language == lang_t::ZH ? "咒法系/火焰系" : "Conjuration/Fire"));
    if (language == lang_t::ZH)
    {
        CHECK(string(T_("Fire")) == "火焰");
        CHECK(string(T_("Ice")) == "寒冰");
        CHECK(string(T_("Air")) == "空气");
        CHECK(string(T_("Earth")) == "大地");
        CHECK(string(C_("book full name", "Necromancy")) == "死灵术");
        init_properties();
        CHECK(string(staff_type_name(STAFF_ALCHEMY)) == "炼金术");
        CHECK(string(staff_type_name(STAFF_NECROMANCY)) == "死灵术");
    }
}

TEST_CASE("spell details expand defence and resistance labels in context",
          "[zh-translation][spell-defence-labels]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    init_spell_descs();
    init_zap_index();
    struct defence_case
    {
        spell_type spell;
        const char *en_defence;
        const char *zh_defence;
        const char *en_resist;
        const char *zh_resist;
    };
    const defence_case cases[] = {
        { SPELL_AIRSTRIKE, "AC", "护甲", "None", "无" },
        { SPELL_STONE_ARROW, "AC, EV, SH", "护甲、闪避、盾牌格挡", "None", "无" },
        { SPELL_FIREBALL, "AC", "护甲", "rF", "火焰抗性" },
        { SPELL_DISCHARGE, "AC (50%)", "护甲（减伤效果为50%）", "rElec", "电击抗性" },
        { SPELL_FREEZING_CLOUD, "None", "无", "rC", "寒冷抗性" },
        { SPELL_POISONOUS_VAPOURS, "None", "无", "rPois", "毒素抗性" },
        { SPELL_NOXIOUS_BOG, "None", "无", "rPois (70%)", "毒素抗性（70%）" },
        { SPELL_GLACIATE, "AC", "护甲", "rC (50%)", "寒冷抗性（50%）" },
        { SPELL_JINXBITE, "None", "无", "Will", "意志力" },
        { SPELL_FULSOME_FUSILLADE,
          "AC (50% for electric explosions, 100% otherwise)",
          "护甲（电击爆炸的减伤为50%，其余为100%）",
          "Varies (rF / rC / rElec / rPois)",
          "视情况而定（火焰抗性、寒冷抗性、电击抗性、毒素抗性）" },
        { SPELL_LRD, "AC (x3) (x1 for icy explosions)", "护甲（3次减伤判定；冰爆为1次）",
          "None (50% rC for icy explosions)", "无（冰爆伤害的50%受寒冷抗性影响）" },
        { SPELL_PERMAFROST_ERUPTION, "AC (main blast only)", "护甲（仅主冲击）",
          "rC (explosion only)", "寒冷抗性（仅爆炸）" },
        { SPELL_PLASMA_BEAM, "AC, EV", "护甲、闪避",
          "rF, rElec (one beam each)", "火焰抗性、电击抗性（各影响一道射线）" },
        { SPELL_SHATTER, "AC", "护甲", "flying, gelatinous, insubstantial", "飞行、胶质、虚体" },
        { SPELL_UPHEAVAL, "AC (x3 for rubble, x1 otherwise)",
          "护甲（碎石为3次减伤判定，其余为1次）",
          "Varies (rF (50%) / rC (50%) / none)",
          "视情况而定（影响50%伤害的火焰抗性、影响50%伤害的寒冷抗性、无）" },
        { SPELL_SYMBOL_OF_TORMENT, "None", "无",
          "rNeg (5% per level), rTorment", "负能量抗性（每级5%）、折磨抗性" },
        { SPELL_RIMEBLIGHT, "AC (explosion only)", "护甲（仅爆炸）",
          "rC (50% for explosion, 100% otherwise)",
          "寒冷抗性（影响爆炸伤害的50%，其余伤害的100%）" },
        { SPELL_STICKY_FLAME, "None", "无",
          "rF, insubstantial", "火焰抗性、虚体" },
        { SPELL_SEISMIC_STOMP, "AC", "护甲", "flying", "飞行" },
        { SPELL_DRAGON_VEINS, "AC", "护甲", "Varies", "视情况而定" },
        { SPELL_POISONOUS_CLOUD,
          "AC (initial damage only), EV (initial damage only)",
          "护甲（仅初始伤害）、闪避（仅初始伤害）", "", "" },
        { SPELL_BLINK, "", "", "", "" },
    };
    for (const auto &test : cases)
    {
        INFO(spell_english_name(test.spell));
        CHECK(spell_defence_string(test.spell, false, 100)
              == (language == lang_t::ZH ? test.zh_defence : test.en_defence));
        CHECK(spell_resist_string(test.spell, false, 100)
              == (language == lang_t::ZH ? test.zh_resist : test.en_resist));
    }
    if (language == lang_t::ZH)
    {
        // Shared defence labels remain readable in monster and item details.
        CHECK(string(T_("AC")) == "护甲");
        CHECK(string(T_("EV")) == "闪避");
        CHECK(string(T_("SH")) == "格挡");
        CHECK(spell_resist_string(SPELL_BOLT_OF_DRAINING, true, 100) == "负能量抗性");
        CHECK(spell_resist_string(SPELL_SPIT_ACID, true, 100) == "腐蚀抗性");
        CHECK(spell_resist_string(SPELL_STEAM_BALL, true, 100) == "蒸汽抗性");
    }
}

TEST_CASE("mechanics: monster status details separate identity and display",
          "[zh-translation][mechanics-rereview]")
{
    init_monsters();
    unwind_var<player> restore_player(you);
    you = player();
    scoped_monspeak_world world;
    unwind_var<game_type> restore_game(crawl_state.type, GAME_TYPE_NORMAL);
    monster_info info(MONS_HOUND);
    info.pos = coord_def(20, 21);
    info.attitude = ATT_HOSTILE;
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);

    // Exercise every flag through the actual detail-page formatter. Some
    // display-only flags deliberately have no explanatory TextDB body.
    for (const auto& flag : monster_info_flag_names)
    {
        info.mb.reset();
        info.mb.set(flag.flag);
        const auto descriptors = get_monster_status_descriptors(info);
        REQUIRE(descriptors.size() == 1);
        const auto& descriptor = descriptors.front();
        INFO(descriptor.key);
        CHECK(descriptor.key.find(" monstatus") != string::npos);
        CHECK_FALSE(rule_mixed_cn_en(descriptor.key));
        const string body = getLongDescription(descriptor.key);
        const string rendered = get_monster_status_descriptions(info).tostring();
        if (body.empty())
            CHECK(rendered.empty());
        else
        {
            CHECK(rendered.find(uppercase_first(descriptor.description) + ":")
                  != string::npos);
            CHECK_FALSE(rule_embedded_lua_error(rendered));
            if (language == lang_t::ZH)
                CHECK_FALSE(rule_mixed_cn_en(rendered));
        }
    }

    for (auto gender : {GENDER_NEUTER, GENDER_MALE, GENDER_FEMALE, GENDER_NEUTRAL})
    {
        info.props[MON_GENDER_KEY] = static_cast<int>(gender);
        info.mb.reset();
        info.mb.set(MB_BREATH_WEAPON);
        auto descriptors = get_monster_status_descriptors(info);
        REQUIRE(descriptors.size() == 1);
        CHECK(descriptors[0].key == "catching its breath monstatus");
        REQUIRE_FALSE(get_monster_status_descriptions(info).tostring().empty());
        const string heading = descriptors[0].description;
        i18n_cache_clear();
        CHECK(descriptors[0].description == heading);
        CHECK(get_monster_status_descriptors(info)[0].description == heading);
    }

    info.mb.reset();
    info.mb.set(MB_PARALYSED);
    info.mb.set(MB_FROZEN_IN_TERROR);
    auto descriptors = get_monster_status_descriptors(info);
    REQUIRE(descriptors.size() == 1);
    CHECK(descriptors[0].key == "paralysed with fear monstatus");
    info.mb.reset();
    info.mb.set(MB_DISTRACTED);
    info.mb.set(MB_CANT_SEE_YOU);
    crawl_state.type = GAME_TYPE_ARENA;
    CHECK(get_monster_status_descriptors(info).empty());
    crawl_state.type = GAME_TYPE_NORMAL;
    CHECK(get_monster_status_descriptors(info).size() == 2);

    info.mb.reset();
    for (auto attitude : {ATT_GOOD_NEUTRAL, ATT_NEUTRAL})
    {
        info.attitude = attitude;
        descriptors = get_monster_status_descriptors(info);
        REQUIRE(descriptors.size() == 1);
        CHECK(descriptors[0].key == (attitude == ATT_GOOD_NEUTRAL
                                    ? "peaceful monstatus" : "indifferent monstatus"));
        CHECK_FALSE(get_monster_status_descriptions(info).tostring().empty());
    }
    info.mb.set(MB_FRENZIED);
    descriptors = get_monster_status_descriptors(info);
    REQUIRE(descriptors.size() == 1);
    CHECK(descriptors[0].key == "frenzied and wild monstatus");
}

TEST_CASE("mechanics: monster miasma ring reaches its status description",
          "[zh-translation][mechanics-rereview]")
{
    ZhTranslationFixture mode;
    init_monsters();
    unwind_var<player> restore_player(you);
    you = player();
    scoped_monspeak_world world;
    monster* source = world.place(MONS_HOUND);
    REQUIRE(source);
    define_monster(*source);
    source->add_ench(ENCH_RING_OF_MIASMA);
    monster_info info(source);
    CHECK(info.is(MB_CLOUD_RING_MIASMA));
    CHECK(get_monster_status_descriptions(info).tostring().find(
              T_("surrounded by foul miasma")) != string::npos);
}

TEST_CASE("mechanics: Ru sacrifice value boundaries render complete descriptions",
          "[zh-translation][mechanics-rereview]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.religion = GOD_RU;
    init_sac_index();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
    struct value_case { int piety; const char* en; };
    const value_case cases[] = {
        {1, "a trivial"}, {12, "a trivial"}, {13, "a modest"}, {20, "a modest"},
        {21, "a medium"}, {28, "a medium"}, {29, "a major"}, {39, "a major"},
        {40, "an incredible"}, {65, "an incredible"},
    };
    for (const auto& row : cases)
    {
        you.sacrifice_piety[ABIL_RU_SACRIFICE_EXPERIENCE] = row.piety;
        const string description = ru_sacrifice_description(ABIL_RU_SACRIFICE_EXPERIENCE);
        INFO(description);
        CHECK(description.find(C_("sacrifice value", row.en)) != string::npos);
        CHECK(description.find('%') == string::npos);
        if (language == lang_t::ZH)
            CHECK_FALSE(rule_mixed_cn_en(description));
        else
            CHECK(description.find("This is " + string(row.en) + " sacrifice.") == 0);
    }
    you.religion = GOD_NO_GOD;
    CHECK(ru_sacrifice_description(ABIL_RU_SACRIFICE_EXPERIENCE).empty());
}

TEST_CASE("mechanics: Nemelex abilities render deck contents and card counts",
          "[zh-translation][mechanics-rereview]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.religion = GOD_NEMELEX_XOBEH;
    you.props[NEMELEX_STACK_KEY].new_vector(SV_INT);
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
    for (auto ability : {ABIL_NEMELEX_DRAW_ESCAPE, ABIL_NEMELEX_DRAW_DESTRUCTION,
                         ABIL_NEMELEX_DRAW_SUMMONING, ABIL_NEMELEX_DRAW_STACK})
    {
        const deck_type deck = ability_deck(ability);
        for (int count : {0, 1, 3})
        {
            if (deck == DECK_STACK)
            {
                auto& stack = you.props[NEMELEX_STACK_KEY].get_vector();
                stack.clear();
                for (int i = 0; i < count; ++i)
                    stack.push_back(CARD_VELOCITY);
            }
            else
                you.props[deck_name(deck)] = count;
            const string description = get_ability_desc(ability, false);
            INFO(description);
            CHECK(description.find(deck_display_name(deck)) != string::npos);
            CHECK(description.find(deck_contents(deck)) != string::npos);
            CHECK(description.find('%') == string::npos);
            CHECK_FALSE(rule_embedded_lua_error(description));
            if (language == lang_t::ZH)
                CHECK_FALSE(rule_mixed_cn_en(description));
            else
                CHECK(description.find("Draw a card from ") == 0);
        }
    }
}

TEST_CASE("god details localize curse groups and apostle roles without changing identities",
          "[zh-translation][god-details]")
{
    init_properties();
    init_monsters();
    unwind_var<vector<apostle_data>> restore_apostles(apostles);
    apostles.clear();
    apostles.resize(2);
    scoped_monspeak_world world;
    monster& apostle = apostles[0].apostle.mons;
    // Role display uses the saved role property, independently of ghost powers.
    apostle.type = MONS_ORC;
    define_monster(apostle);
    REQUIRE(apostle.alive());
    apostle.mname = "Test Apostle";
    item_def& weapon = apostles[0].apostle.items[MSLOT_WEAPON];
    weapon.base_type = OBJ_WEAPONS;
    weapon.sub_type = WPN_DAGGER;
    weapon.quantity = 1;
    weapon.rnd = 1;
    const char* roles[] = { "warrior", "wizard", "priest" };
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (int value = CURSE_FIRST_CURSE; value < NUM_CURSES; ++value)
        {
#if TAG_MAJOR_VERSION == 34
            if (value >= CURSE_ELEMENTS && value <= CURSE_DEVICES)
                continue;
#endif
            const CrawlStoreValue curse(value);
            const string raw = curse_name(curse);
            const string display = curse_display_name(curse);
            CAPTURE(raw, language);
            CHECK_FALSE(raw.empty());
            if (language == lang_t::ZH)
                CHECK(display != raw);
            else
                CHECK(display == raw);
            i18n_cache_clear();
            CHECK(curse_display_name(curse) == display);
            CHECK(curse_name(curse) == raw);
        }
        for (int role = 0; role < NUM_APOSTLE_TYPES; ++role)
        {
            apostle.props[APOSTLE_TYPE_KEY] = role;
            const string plain = get_apostle_name(0);
            const string titled = get_apostle_name(0, true);
            CHECK(plain == "Test Apostle");
            CHECK(titled == plain + ", " + T_(roles[role]));
            if (language == lang_t::ZH)
                CHECK(titled.find(roles[role]) == string::npos);
            else
                CHECK(titled == plain + ", " + roles[role]);
            apostles[1] = apostles[0];
            CHECK(ability_name(ABIL_BEOGH_DISMISS_APOSTLE_1)
                  == make_stringf(T_("Dismiss %s"), titled.c_str()));
            CHECK(ability_name(ABIL_BEOGH_DISMISS_APOSTLE_1, true)
                  == "Dismiss Apostle");
            const string details = apostle_short_description(0);
            CHECK(details.find(">" + string(T_(roles[role])) + "</") != string::npos);
            CHECK(details.find(plain) != string::npos);
            CHECK(apostle_type_by_name(roles[role]) == role);
            CHECK(apostle_type_names[role] == roles[role]);
            i18n_cache_clear();
            CHECK(get_apostle_name(0, true) == titled);
            CHECK(apostle.props[APOSTLE_TYPE_KEY].get_int() == role);
        }
    }
}

TEST_CASE("Beogh challenge emits a fully localized introduction from the real producer",
          "[zh-translation][god-details][beogh-challenge]")
{
    init_properties();
    init_monsters();
    init_spell_descs();
    init_spell_name_cache();
    init_mut_index();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
        you = player();
        you.species = SP_HUMAN;
        you.religion = GOD_BEOGH;
        you.raw_piety = 200;
        you.hp = you.hp_max = 100;
        you.experience_level = 15;
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 6;
        you.props[BEOGH_CHALLENGE_PROGRESS_KEY] = 100;
        scoped_monspeak_world world(coord_def(16, 16));
        rng::subgenerator random_state(0xbe090001ULL, 0xbe090002ULL);
        msgwin_temporary_mode temporary;
        unwinder clear_messages([]() { msgwin_clear_temporary(); });
        // The first challenge has no band; clean every newly created apostle
        // even when a REQUIRE below exits the fixture early.
        set<mid_t> previous_monsters;
        for (monster_iterator mi; mi; ++mi)
            previous_monsters.insert(mi->mid);
        unwinder clear_apostle([&previous_monsters]()
        {
            for (monster_iterator mi; mi; ++mi)
            {
                if (previous_monsters.count(mi->mid)
                    || !(mi->flags & MF_APOSTLE_BAND))
                {
                    continue;
                }
                env.mgrid(mi->pos()) = NON_MONSTER;
                env.mid_cache.erase(mi->mid);
                mi->destroy_inventory();
                mi->reset();
            }
        });
        msg::tee observed;
        REQUIRE(maybe_generate_apostle_challenge());
        CHECK(you.duration[DUR_BEOGH_DIVINE_CHALLENGE] == 100);
        CHECK(you.num_total_gifts[GOD_BEOGH] == 1);
        const string line = observed.get_store();
        INFO(line);
        if (language == lang_t::ZH)
        {
            CHECK(line.find("speaks to you") == string::npos);
            CHECK(line.find(god_name(GOD_BEOGH)) != string::npos);
            CHECK_FALSE(rule_mixed_cn_en(line));
        }
        else
            CHECK(line.find("Beogh speaks to you: ") != string::npos);
        CHECK(Options.language == language);
    }
}

TEST_CASE("species display: innate text and divine substitutions retain raw identities",
          "[zh-translation][species-rereview]")
{
    init_mut_index();
    init_properties();
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        i18n_cache_clear();
        unwind_var<player> restore_player(you);
        for (int sp = 0; sp < NUM_SPECIES; ++sp)
        {
            const auto species_id = static_cast<species_type>(sp);
            if (!species::is_valid(species_id))
                continue;
            you = player();
            you.species = species_id;
            you.experience_level = 15;
            const auto raw_long = species::fake_mutations(species_id, false);
            const auto raw_short = species::fake_mutations(species_id, true);
            const string child = species::child_name(species_id);
            const string change = species::orcification_msg(species_id);
            const string title = god_title(GOD_HEPLIAKLQANA, species_id,
                                          piety_breakpoint(0));
            INFO(species::name(species_id, species::SPNAME_PLAIN, true));
            CHECK(title.find(T_(child.c_str())) != string::npos);
            if (language == lang_t::ZH)
                CHECK(string(T_(child.c_str())) != child);
            msg::tee messages;
            beogh_increase_orcification();
            CHECK(messages.get_store().find(T_(change.c_str())) != string::npos);
            CHECK(you.props[ORCIFICATION_LEVEL_KEY].get_int() == 1);
            if (language == lang_t::ZH)
                CHECK(string(T_(change.c_str())) != change);
            beogh_increase_orcification();
            CHECK(you.props[ORCIFICATION_LEVEL_KEY].get_int() == 2);
            CHECK(species::child_name(species_id) == child);
            CHECK(species::orcification_msg(species_id) == change);
            for (auto form : {transformation::none, transformation::bat})
            {
                you.form = form;
                const string verbose = describe_muts_for_chardump(true);
                const string terse_form = terse_mutation_list();
                CHECK(terse_form.find("()") == string::npos);
                for (const auto& raw : raw_short)
                {
                    if (!raw.empty())
                    {
                        CHECK(terse_form.find(T_(raw.c_str())) != string::npos);
                        if (language == lang_t::ZH)
                            CHECK(terse_form.find(raw) == string::npos);
                    }
                }
                for (const auto& raw : raw_long)
                {
                    if (raw.empty())
                        continue;
                    INFO(verbose);
                    CHECK(verbose.find(T_(raw.c_str())) != string::npos);
                    if (language == lang_t::ZH)
                        CHECK(verbose.find(raw) == string::npos);
                }
            }
            you.form = transformation::none;
            const string terse = terse_mutation_list();
            for (const auto& raw : raw_short)
            {
                if (raw.empty())
                    continue;
                CHECK(terse.find(T_(raw.c_str())) != string::npos);
                // The menu's help lookup uses raw English, while a missing
                // body falls back to the already displayed long description.
                const string body_key = raw + " mutation";
                const string body = getLongDescription(body_key);
                const auto matches = lookup_help_matching_keys(
                    LOOKUP_HELP_MUTATION, raw);
                CHECK((find(matches.begin(), matches.end(), body_key) != matches.end())
                      == !body.empty());
                if (raw == "insubstantial")
                {
                    CHECK_FALSE(body.empty());
                    CHECK(find(matches.begin(), matches.end(), body_key) != matches.end());
                }
                if (raw == "permanent stasis")
                {
                    CHECK(body.empty());
                    CHECK_FALSE(raw_long.empty());
                    CHECK(describe_muts_for_chardump(true).find(
                          T_(raw_long.front().c_str())) != string::npos);
                }
                if (language == lang_t::ZH)
                    CHECK(string(T_(raw.c_str())) != raw);
            }
            CHECK(species::fake_mutations(species_id, false) == raw_long);
            CHECK(species::fake_mutations(species_id, true) == raw_short);
            if (you.racial_ac(false) > 0 && !species::is_removed(species_id))
            {
                const int ac = you.racial_ac(false) / 100;
                const string expected = species_id == SP_NAGA
                    ? make_stringf(T_("Your serpentine skin is tough. (AC +%d)"), ac)
                    : make_stringf(T_("Your %s scales are hard. (AC +%d)"),
                                   T_(species::scale_type(species_id)), ac);
                const string verbose = describe_muts_for_chardump(true);
                CHECK(verbose.find(expected) != string::npos);
                if (language == lang_t::ZH)
                {
                    CHECK(verbose.find("scales are hard") == string::npos);
                    CHECK(verbose.find("serpentine skin") == string::npos);
                }
            }
        }
    }
}

#if defined(UNIX) && !defined(USE_TILE)
TEST_CASE("species display: actual draconian maturation translates every colour and aptitude change",
          "[zh-translation][species-rereview]")
{
    // The console headless backend has no leave operation. As in the existing
    // console-wrap tests, isolate it so this real level_change() path cannot
    // alter the parent suite's IO state. Every child assertion is fatal.
    const pid_t child = fork();
    REQUIRE(child >= 0);
    if (child != 0)
    {
        int status = 0;
        REQUIRE(waitpid(child, &status, 0) == child);
        REQUIRE(WIFEXITED(status));
        REQUIRE(WEXITSTATUS(status) == 0);
        return;
    }
    unwinder fail_child([]() { fflush(nullptr); _exit(1); });
    enter_headless_mode();
    crawl_view.termp = coord_def(1, 1);
    crawl_view.termsz = coord_def(80, 24);
    crawl_view.msgp = coord_def(1, 18);
    crawl_view.msgsz = coord_def(80, 6);
    cgotoxy(1, 1, GOTO_CRT);
    unwind_var<bool> no_live_screen(crawl_state.need_save, false);
    init_mut_index();
    init_properties();
    init_monsters();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        scoped_monspeak_world world;
        set<species_type> seen;
        set<pair<bool, bool>> aptitude_variants;
        for (uint64_t seed = 1; seed <= 128; ++seed)
        {
            rng::subgenerator scoped_rng(seed, 0x5eec1e5ULL);
            you = player();
            you.species = SP_BASE_DRACONIAN;
            you.set_position(coord_def(20, 20));
            you.experience_level = you.max_level = 6;
            you.experience = exp_needed(7);
            you.hp = you.hp_max = 100;
            you.base_stats[STAT_STR] = you.base_stats[STAT_INT]
                                    = you.base_stats[STAT_DEX] = 10;
            give_basic_mutations(you.species);
            msg::tee messages;
            level_change(true);
            REQUIRE(you.experience_level == 7);
            REQUIRE(you.species != SP_BASE_DRACONIAN);
            seen.insert(you.species);
            const string text = messages.get_store();
            INFO(text);
            const string colour = species::scale_type(you.species);
            REQUIRE(text.find(make_stringf(T_("Your scales start turning %s."),
                                         T_(colour.c_str()))) != string::npos);
            for (const auto& raw : species::fake_mutations(you.species, false))
                REQUIRE(text.find(T_(raw.c_str())) != string::npos);
            for (skill_type sk = SK_FIRST_SKILL; sk < NUM_SKILLS; ++sk)
            {
                const int oldapt = species_apt(sk, SP_BASE_DRACONIAN);
                const int newapt = species_apt(sk, you.species);
                if (oldapt == newapt)
                    continue;
                const bool slower = oldapt > newapt;
                const bool much = abs(oldapt - newapt) > 1;
                aptitude_variants.insert({slower, much});
                const string format = slower
                    ? (much ? T_("You learn %s much slower.") : T_("You learn %s slower."))
                    : (much ? T_("You learn %s much quicker.") : T_("You learn %s quicker."));
                REQUIRE(text.find(make_stringf(format.c_str(), skill_name(sk))) != string::npos);
            }
            if (language == lang_t::ZH)
            {
                REQUIRE(text.find("Your scales") == string::npos);
                REQUIRE(text.find("slower") == string::npos);
                REQUIRE(text.find("quicker") == string::npos);
                REQUIRE(text.find(colour) == string::npos);
            }
        }
        set<species_type> expected;
        for (int sp = 0; sp < NUM_SPECIES; ++sp)
        {
            const auto species_id = static_cast<species_type>(sp);
            if (species::is_valid(species_id) && species::is_draconian(species_id)
                && !species::is_removed(species_id) && species_id != SP_BASE_DRACONIAN)
            {
                expected.insert(species_id);
            }
        }
        REQUIRE(seen == expected);
        set<pair<bool, bool>> expected_aptitude_variants;
        for (species_type species_id : expected)
            for (skill_type sk = SK_FIRST_SKILL; sk < NUM_SKILLS; ++sk)
            {
                const int oldapt = species_apt(sk, SP_BASE_DRACONIAN);
                const int newapt = species_apt(sk, species_id);
                if (oldapt != newapt)
                {
                    expected_aptitude_variants.insert({oldapt > newapt,
                                                      abs(oldapt - newapt) > 1});
                }
            }
        REQUIRE(aptitude_variants == expected_aptitude_variants);
    }
    _exit(0);
}
#endif


TEST_CASE("items rereview: equipment previews render complete failure sentences",
          "[zh-translation][items-rereview][failure-preview]")
{
    init_properties();
    init_mut_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<bool> live_game(crawl_state.need_save, true);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.experience_level = 20;
        you.equipment.update();
        scoped_monspeak_world world;
        REQUIRE(add_spell_to_memory(SPELL_MAGIC_DART));
        item_def ring;
        ring.base_type = OBJ_JEWELLERY;
        ring.sub_type = RING_INTELLIGENCE;
        ring.quantity = 1;
        ring.flags = ISFLAG_IDENTIFIED;
        bool covered[2][2] = {};
        // Use one known spell and real stat previews. Vary intelligence until
        // both raw-only and visibly rounded changes occur in both directions.
        for (int intelligence = 4; intelligence <= 70; ++intelligence)
        {
            you.base_stats[STAT_INT] = intelligence;
            for (int sign : {-1, 1})
            {
                ring.plus = sign;
                const int current = raw_spell_fail(SPELL_MAGIC_DART);
                const player_stats next = you.preview_stats_with_specific_item(100, ring);
                const int after = next.fail[0];
                if (current == after)
                    continue;
                const bool worse = after > current;
                const int visible = abs(failure_rate_to_int(after)
                                        - failure_rate_to_int(current));
                if (covered[worse][visible != 0])
                    continue;
                const char* key = visible == 0
                    ? (worse ? "\nYour spell failure would worsen trivially."
                             : "\nYour spell failure would improve trivially.")
                    : (worse ? "\nYour spell failure would worsen by up to %d%% (press '!' for details)."
                             : "\nYour spell failure would improve by up to %d%% (press '!' for details).");
                const string expected = visible == 0
                    ? string(T_(key)) : make_stringf(T_(key), visible);
                const string description = get_item_description(ring);
                CAPTURE(language, intelligence, sign, current, after, description);
                CHECK(description.find(expected) != string::npos);
                if (language == lang_t::ZH)
                {
                    CHECK(string(T_(key)) != key);
                    CHECK(description.find("Your spell failure would") == string::npos);
                }
                CHECK(you.base_stats[STAT_INT] == intelligence);
                CHECK(you.equipment.get_slot_items(SLOT_ALL_EQUIPMENT).empty());
                covered[worse][visible != 0] = true;
            }
        }
        for (const auto& direction : covered)
            for (bool visible : direction)
                CHECK(visible);
    }
}

TEST_CASE("items rereview: cancellation distinguishes ending effects from contamination reduction",
          "[zh-translation][items-rereview][cancellation]")
{
    init_properties();
    init_mut_index();
    init_duration_index();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.equipment.update();
        scoped_monspeak_world world;
        item_def potion;
        potion.base_type = OBJ_POTIONS;
        potion.sub_type = POT_CANCELLATION;
        potion.quantity = 1;
        potion.flags = ISFLAG_IDENTIFIED;
        for (bool contaminated : {false, true})
            for (int status_count : {0, 1, 2, 3})
            {
                const bool enchanted = status_count > 0;
                you.magic_contamination = contaminated ? 5000 : 0;
                you.duration[DUR_MIGHT] = enchanted ? 100 : 0;
                you.duration[DUR_BRILLIANCE] = status_count > 1 ? 100 : 0;
                you.duration[DUR_AGILITY] = status_count > 2 ? 100 : 0;
                const string effects = describe_player_cancellation();
                CHECK(effects.empty() == !enchanted);
                if (enchanted)
                {
                    you.duration[DUR_MIGHT] = 1;
                    CHECK(describe_player_cancellation() == effects);
                    you.duration[DUR_MIGHT] = 100;
                }
                if (status_count > 1)
                    CHECK(effects.find(T_(" or ")) != string::npos);
                if (status_count > 2)
                    CHECK(effects.find(T_(", ")) != string::npos);
                // This is also the production quicksilver-bolt list: adding
                // contamination must never add a spurious removable status.
                you.magic_contamination = 0;
                CHECK(describe_player_cancellation() == effects);
                you.magic_contamination = contaminated ? 5000 : 0;
                const string description = get_item_description(potion);
                const char* key = "If you drink this now, you will no longer be %s.";
                const string ending = make_stringf(T_(key), effects.c_str());
                const string reduction = T_("Drinking this will reduce your magical contamination.");
                CAPTURE(language, contaminated, status_count, description);
                CHECK((description.find(ending) != string::npos) == enchanted);
                CHECK((description.find(reduction) != string::npos) == contaminated);
                CHECK(description.find("as magically contaminated") == string::npos);
                CHECK(you.magic_contamination == (contaminated ? 5000 : 0));
                CHECK(you.duration[DUR_MIGHT] == (enchanted ? 100 : 0));
                if (language == lang_t::ZH)
                {
                    CHECK(string(T_(key)) != key);
                    CHECK(reduction != "Drinking this will reduce your magical contamination.");
                    CHECK(description.find("If you drink this now") == string::npos);
                    CHECK(effects.find(" or ") == string::npos);
                    CHECK(effects.find(", ") == string::npos);
                }
            }
    }
}

TEST_CASE("items rereview: missile prefixes and compatibility display preserve English lookup identities",
          "[zh-translation][items-rereview][item-identities]")
{
    init_properties();
    init_mut_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.equipment.update();
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        item_def dart;
        dart.base_type = OBJ_MISSILES;
        dart.sub_type = MI_DART;
        dart.brand = SPMSL_POISONED;
        dart.quantity = 1;
        dart.flags = ISFLAG_IDENTIFIED;
        const string prefix = C_("missile brand", "poisoned");
        CHECK(dart.name(DESC_PLAIN).find(prefix) != string::npos);
        CHECK(string(special_missile_type_name_en(SPMSL_POISONED, MBN_NAME)) == "poisoned");
        CHECK(string(missile_brand_name(dart, MBN_BRAND)) == T_("poison"));
        CHECK(missile_ego_from_name("poisoned (poison)") == SPMSL_POISONED);
        vector<special_missile_type> partial;
        CHECK(missile_ego_from_name("poisoned", &partial) == SPMSL_POISONED);
        REQUIRE(partial.size() == 1);
        CHECK(partial.front() == SPMSL_POISONED);
        if (language == lang_t::ZH)
        {
            CHECK(prefix != "poisoned");
            CHECK(prefix != T_("poisoned"));
        }
        item_def looked_up;
        REQUIRE(get_item_by_exact_name(looked_up, "box of beasts"));
        CHECK(looked_up.is_type(OBJ_MISCELLANY, MISC_BOX_OF_BEASTS));
        CHECK(looked_up.name(DESC_DBNAME) == "box of beasts");
        CHECK(Options.language == language);
        const string box_query = "^" + string(T_("box of beasts")) + "$";
        const auto box_names = item_name_list_for_zh_regex(box_query);
        CHECK(find(box_names.begin(), box_names.end(), "box of beasts")
              != box_names.end());
        const auto box_help = lookup_help_matching_keys(LOOKUP_HELP_ITEM, box_query);
        CHECK(find(box_help.begin(), box_help.end(), "box of beasts")
              != box_help.end());
        i18n_cache_clear();
        const auto box_after_clear = item_name_list_for_zh_regex(box_query);
        CHECK(find(box_after_clear.begin(), box_after_clear.end(), "box of beasts")
              != box_after_clear.end());
        item_def rod;
        rod.base_type = OBJ_MISCELLANY;
        rod.sub_type = MISC_LIGHTNING_ROD;
        rod.quantity = 1;
        rod.flags = ISFLAG_IDENTIFIED;
        CHECK(rod.name(DESC_DBNAME) == "lightning rod");
        CHECK(god_title(GOD_QAZLAL, SP_HUMAN, piety_breakpoint(0))
              == (language == lang_t::ZH ? "避雷针" : "Lightning Rod"));
        if (language == lang_t::ZH)
            CHECK(rod.name(DESC_PLAIN).find("雷击杖") != string::npos);
#if TAG_MAJOR_VERSION == 34
        const pair<int, const char*> removed[] = {
            {MISC_DECK_OF_ESCAPE, "removed deck"},
            {MISC_CRYSTAL_BALL_OF_ENERGY, "removed crystal ball"},
            {MISC_BUGGY_EBONY_CASKET, "removed ebony casket"},
            {MISC_FAN_OF_GALES, "removed fan of gales"},
            {MISC_LAMP_OF_FIRE, "removed lamp of fire"},
            {MISC_BUGGY_LANTERN_OF_SHADOWS, "removed lantern of shadows"},
            {MISC_BOTTLED_EFREET, "empty flask"},
            {MISC_RUNE_OF_ZOT, "obsolete rune of zot"},
            {MISC_STONE_OF_TREMORS, "removed stone of tremors"},
            {MISC_XOMS_CHESSBOARD, "removed chess piece"},
        };
        for (const auto& entry : removed)
        {
            item_def item;
            item.base_type = OBJ_MISCELLANY;
            item.sub_type = entry.first;
            item.quantity = 1;
            item.flags = ISFLAG_IDENTIFIED;
            CAPTURE(language, entry.second);
            CHECK(item.name(DESC_DBNAME) == entry.second);
            CHECK(item.name(DESC_PLAIN) == T_(entry.second));
            const auto names = item_name_list_for_zh_regex(
                "^" + string(T_(entry.second)) + "$");
            CHECK(find(names.begin(), names.end(), entry.second) != names.end());
            if (language == lang_t::ZH)
                CHECK(string(T_(entry.second)) != entry.second);
        }
        const pair<int, const char*> jewels[] = {
            {RING_SUSTAIN_ATTRIBUTES, "It sustains your strength, intelligence and dexterity."},
            {RING_TELEPORTATION, "It may teleport you next to monsters."},
            {RING_TELEPORT_CONTROL, "It can be evoked for teleport control."},
            {AMU_THE_GOURMAND, "It allows you to eat raw meat even when not hungry."},
            {AMU_HARM, "It increases damage dealt and taken."},
            {AMU_CONSERVATION, "It protects your inventory from destruction."},
            {AMU_CONTROLLED_FLIGHT, "It allows you to control your flight when levitating."},
            {AMU_INACCURACY, "It reduces the accuracy of all your attacks."},
        };
        rng::subgenerator fixed_rng(0x1ee, 0x1ee);
        for (const auto& entry : jewels)
        {
            item_def item;
            item.base_type = OBJ_JEWELLERY;
            item.sub_type = entry.first;
            item.quantity = 1;
            REQUIRE(make_item_randart(item, true));
            item.flags |= ISFLAG_IDENTIFIED;
            const string description = get_item_description(item);
            CAPTURE(language, entry.second, description);
            CHECK(description.find(T_(entry.second)) != string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(string(T_(entry.second)) != entry.second);
                CHECK(description.find(entry.second) == string::npos);
            }
        }
#endif
    }
}


TEST_CASE("monsters rereview: revised TextDB bodies keep canonical lookups across display languages",
          "[zh-translation][monsters-rereview][textdb]")
{
    init_monsters();
    init_properties();
    init_mut_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    you.equipment.update();
    scoped_monspeak_world world;
    // Reuse the same monster snapshots through language/cache changes, as an
    // already open detail view does. TextDB identities must remain English.
    const monster_info donald(MONS_DONALD);
    const monster_info shifter(MONS_DRACONIAN_SHIFTER);
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        string donald_body;
        for (species_type species : {SP_HUMAN, SP_MERFOLK, SP_OCTOPODE, SP_BARACHI})
        {
            you.species = species;
            // Swimming also depends on form; Donald's description makes no
            // unsupported comparison with either permanent or temporary traits.
            for (transformation form : {transformation::none, transformation::serpent})
            {
                you.form = form;
                const string body = getLongDescription(donald.db_name());
                REQUIRE_FALSE(body.empty());
                CHECK_FALSE(rule_embedded_lua_error(body));
                if (donald_body.empty())
                    donald_body = body;
                CHECK(body == donald_body);
                CHECK(donald.db_name() == "Donald");
                CHECK(you.species == species);
                CHECK(you.form == form);
            }
        }
        you.species = SP_HUMAN;
        you.form = transformation::none;
        for (const monster_info* info : {&donald, &shifter})
        {
            const string raw = info->db_name();
            const string body = getLongDescription(raw);
            describe_info description;
            bool has_stats = false;
            get_monster_db_desc(*info, description, has_stats);
            CAPTURE(language, raw, body);
            CHECK(description.body.str().find(body) != string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(contains_non_ascii(body));
                CHECK_FALSE(rule_mixed_cn_en(body));
            }
            i18n_cache_clear();
            CHECK(getLongDescription(raw) == body);
            CHECK(info->db_name() == raw);
        }
        if (language == lang_t::EN)
        {
            CHECK(donald_body.find("Despite his hatred of water,") != string::npos);
            CHECK(donald_body.find("Unlike you") == string::npos);
            const string body = getLongDescription(shifter.db_name());
            CHECK(body.find("prevent its enemies from translocating") != string::npos);
            CHECK(body.find("outside of it") == string::npos);
        }
        CHECK(Options.language == language);
    }
}

TEST_CASE("monsters rereview: splinterfrost destruction damage uses a complete translated sentence",
          "[zh-translation][monsters-rereview][splinterfrost]")
{
    init_monsters();
    init_zap_index();
    init_spell_descs();
    monster_info info(MONS_SPLINTERFROST_BARRICADE);
    info.hd = 15;
    for (bool explicit_power : {false, true})
    {
        if (explicit_power)
            info.props[SPLINTERFROST_POWER_KEY] = 60;
        else
            info.props.erase(SPLINTERFROST_POWER_KEY);
        for (mid_t summoner : {MID_PLAYER, MID_NOBODY})
        {
            info.summoner_id = summoner;
            for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
            {
                TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
                bolt beam;
                // Reuse the real zap damage producer; do not duplicate its
                // player/monster scaling or dice arithmetic in the test.
                // These powers give integral player dice sizes, avoiding the
                // producer's random rounding between independent calls.
                zappy(ZAP_SPLINTERFROST_FRAGMENT, explicit_power ? 60 : 15,
                      summoner != MID_PLAYER, beam);
                const string dice = make_stringf(T_("%dd%d"),
                                                beam.damage.num, beam.damage.size);
                const char* key = "\nIt deals %s damage when destroyed.\n";
                const string expected = make_stringf(T_(key), dice.c_str());
                describe_info description;
                bool has_stats = false;
                get_monster_db_desc(info, description, has_stats);
                const string body = description.body.str();
                CAPTURE(language, explicit_power, summoner, dice, body);
                CHECK(body.find(expected) != string::npos);
                if (language == lang_t::ZH)
                {
                    CHECK(string(T_(key)) != key);
                    CHECK(body.find("damage when destroyed") == string::npos);
                }
                i18n_cache_clear();
                CHECK(info.db_name() == "splinterfrost barricade");
                CHECK(info.hd == 15);
                CHECK(info.summoner_id == summoner);
                CHECK(info.props.exists(SPLINTERFROST_POWER_KEY) == explicit_power);
                if (explicit_power)
                    CHECK(info.props[SPLINTERFROST_POWER_KEY].get_int() == 60);
            }
        }
    }
}


// tag_read/write_ghosts use this existing serialization scratch vector.
extern vector<ghost_demon> global_ghosts;

TEST_CASE("monsters rereview: canonical ghost snapshots localize known titles without using the viewer state",
          "[zh-translation][monsters-rereview][ghost-titles]")
{
    init_properties();
    init_monsters();
    init_mut_index();
    init_duration_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<vector<ghost_demon>> restore_ghosts(global_ghosts);
    no_notes suppress_notes;
    for (lang_t source_language : {lang_t::EN, lang_t::ZH})
        for (int scenario = 0; scenario < 5; ++scenario)
        {
            TranslationFixture source_mode(source_language,
                source_language == lang_t::ZH ? "zh" : nullptr);
            you = player();
            you.species = SP_HUMAN;
            you.char_class = JOB_FIGHTER;
            you.your_name = "Saved user @name";
            you.hp = you.hp_max = 100;
            you.experience_level = 12;
            you.base_stats[STAT_STR] = 8;
            you.base_stats[STAT_DEX] = 30;
            you.base_stats[STAT_INT] = 20;
            you.equipment.update();
            scoped_monspeak_world world;
            // Ordinary, stat-dependent, species-template, conduct, and divine
            // selectors all use their real production conditions at death.
            set_skill_level(SK_FIGHTING, 15);
            if (scenario == 1)
                set_skill_level(SK_UNARMED_COMBAT, 27);
            else if (scenario == 2)
                set_skill_level(SK_LONG_BLADES, 21);
            else if (scenario == 3)
                you.experience_level = 18;
            else if (scenario == 4)
            {
                set_skill_level(SK_SPELLCASTING, 20);
                you.religion = GOD_SIF_MUNA;
                you.raw_piety = 160;
            }
            string canonical;
            {
                ScopedLangEn protocol_language;
                canonical = player_title();
            }
            string chinese;
            {
                ZhTranslationFixture display_mode;
                chinese = player_title();
            }
            REQUIRE(canonical != chinese);
            ghost_demon saved;
            saved.init_player_ghost();
            CAPTURE(source_language, scenario, canonical, chinese);
            CHECK(saved.title == canonical);
            CHECK(saved.name == "Saved user @name");
            CHECK(Options.language == source_language);

            vector<unsigned char> buffer;
            writer output(&buffer);
            tag_write_ghosts(output, {saved});
            reader input(buffer);
            input.setMinorVersion(TAG_MINOR_VERSION);
            const vector<ghost_demon> loaded = tag_read_ghosts(input);
            REQUIRE(loaded.size() == 1);
            CHECK(loaded.front().title == canonical);
            CHECK(loaded.front().name == saved.name);
            CHECK(loaded.front().species == saved.species);
            CHECK(loaded.front().best_skill == saved.best_skill);

            monster* ghost = world.place(MONS_PLAYER_GHOST);
            REQUIRE(ghost);
            ghost->set_ghost(loaded.front());
            ghost->ghost_demon_init();
            ghost->mname = saved.name;
            const monster_info snapshot(ghost);
            REQUIRE(snapshot.i_ghost.title == canonical);
            // Remembered out-of-LOS monsters use the map-cell save path,
            // independently of the bones ghost_demon serialization above.
            map_cell remembered;
            remembered.set_monster(snapshot);
            vector<unsigned char> map_buffer;
            writer map_output(&map_buffer);
            marshallMapCell(map_output, remembered);
            reader map_input(map_buffer);
            map_input.setMinorVersion(TAG_MINOR_VERSION);
            map_cell restored;
            unmarshallMapCell(map_input, restored);
            REQUIRE(restored.monsterinfo());
            REQUIRE(restored.monsterinfo()->i_ghost.title == canonical);
            CHECK(restored.monsterinfo()->mname == saved.name);
            // A viewer's stats, god, wealth, penance, and conduct need not
            // resemble the deceased player's title-selection inputs.
            you.species = SP_OCTOPODE;
            you.religion = GOD_GOZAG;
            you.raw_piety = 0;
            you.gold = 99999;
            you.attribute[ATTR_TRAITOR] = GOD_MAKHLEB;
            you.penance[GOD_MAKHLEB] = 1;
            for (lang_t display_language : {lang_t::EN, lang_t::ZH, lang_t::EN})
            {
                TranslationFixture display_mode(display_language,
                    display_language == lang_t::ZH ? "zh" : nullptr);
                const string expected = display_language == lang_t::ZH
                    ? chinese : canonical;
                for (bool concise : {false, true})
                {
                    const string description = get_ghost_description(snapshot, concise);
                    CAPTURE(display_language, concise, description);
                    CHECK(description.find(expected) != string::npos);
                    CHECK(description.find(saved.name) != string::npos);
                    CHECK(get_ghost_description(*restored.monsterinfo(), concise)
                          == description);
                    if (display_language == lang_t::ZH)
                        CHECK(description.find(canonical) == string::npos);
                    i18n_cache_clear();
                    CHECK(get_ghost_description(snapshot, concise) == description);
                }
                CHECK(snapshot.i_ghost.title == canonical);
                CHECK(snapshot.mname == saved.name);
                CHECK(ghost->ghost->title == canonical);
                CHECK(loaded.front().title == canonical);
                CHECK(you.species == SP_OCTOPODE);
                CHECK(you.religion == GOD_GOZAG);
                CHECK(you.gold == 99999);
                CHECK(Options.language == display_language);
            }
            vector<unsigned char> after_display;
            writer unchanged_output(&after_display);
            tag_write_ghosts(unchanged_output, loaded);
            CHECK(after_display == buffer);
            vector<unsigned char> map_after_display;
            writer map_unchanged_output(&map_after_display);
            marshallMapCell(map_unchanged_output, restored);
            CHECK(map_after_display == map_buffer);
            if (scenario == 0)
            {
                // A recognized legacy English title may omit the article.
                monster_info legacy(snapshot);
                legacy.i_ghost.title = "Trooper";
                ZhTranslationFixture display_mode;
                const string translated = C_("skill title", "Trooper");
                REQUIRE(translated != "Trooper");
                CHECK(get_ghost_description(legacy, false).find(translated)
                      != string::npos);
                CHECK(legacy.i_ghost.title == "Trooper");
            }
            // Old ZH snapshots and unknown externally supplied strings are
            // preserved. Recognition never feeds arbitrary strings to T_/C_.
            for (const string& title : {chinese, string("You attack %s."),
                                       string("User supplied @title")})
            {
                monster_info legacy(snapshot);
                legacy.i_ghost.title = title;
                for (lang_t language : {lang_t::ZH, lang_t::EN})
                {
                    TranslationFixture display_mode(language,
                        language == lang_t::ZH ? "zh" : nullptr);
                    CHECK(get_ghost_description(legacy, false).find(title)
                          != string::npos);
                    CHECK(legacy.i_ghost.title == title);
                }
            }
        }
}


namespace
{
string first_world_des_lua_block(const char* relative_path)
{
    std::ifstream input(datafile_path(relative_path));
    REQUIRE(input.good());
    std::ostringstream contents;
    contents << input.rdbuf();
    const string text = contents.str();
    const size_t start = text.find("{{");
    REQUIRE(start != string::npos);
    const size_t finish = text.find("}}", start + 2);
    REQUIRE(finish != string::npos);
    return text.substr(start + 2, finish - start - 2);
}
}

TEST_CASE("world rereview: cloud descriptions use canonical reachable keys",
          "[zh-translation][world-rereview][cloud-descriptions]")
{
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (cloud_type type : {CLOUD_GOLD_DUST, CLOUD_FAINT_FROST})
        {
            const string raw = cloud_type_name_en(type);
            const string key = raw + " cloud";
            const string body = getLongDescription(key);
            CAPTURE(language, raw, key, body);
            REQUIRE_FALSE(body.empty());
            CHECK(get_cloud_desc(type, false).find(body) != string::npos);
            CHECK(get_cloud_desc(type, true).find(body) != string::npos);
            CHECK(cloud_name_to_type(raw) == type);
            i18n_cache_clear();
            CHECK(cloud_type_name_en(type) == raw);
            CHECK(getLongDescription(key) == body);
            if (language == lang_t::ZH)
            {
                CHECK(contains_non_ascii(body));
                CHECK_FALSE(rule_mixed_cn_en(body));
            }
        }
        CHECK(cloud_type_name_en(CLOUD_FAINT_FROST) == "faint frost");
        CHECK(Options.language == language);
    }
}

TEST_CASE("world rereview: Ash vision runs real vault callback with complete finite messages",
          "[zh-translation][world-rereview][ash-vision]")
{
    init_dungeon_lua();
    const string callback = first_world_des_lua_block(
        "des/altar/ashenzari_visionary.des");
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        // Load the real .des callback. Only terminal display and dungeon
        // dependencies are stubbed; translation and note fallback stay real.
        const string script = R"lua(
local previous = { speaks=crawl.god_speaks, note=crawl.take_note,
                   terrain=dgn.terrain_changed, replicas=iter.replica_iterator }
local old_callback = callback.grunt_ashenzari_visionary_reveal
local ok, err = pcall(function()
)lua" + callback + R"lua(
    local spoken, notes, changes = {}, {}, 0
    crawl.god_speaks = function(god, text)
        assert(god == "Ashenzari", "localized god protocol identity")
        spoken[#spoken+1] = text
    end
    crawl.take_note = function(text) notes[#notes+1] = text end
    iter.replica_iterator = function(name, count)
        assert(name == "revealing_wall" and count == 1)
        local used = false
        return function()
            if not used then used=true; return {x=21,y=22} end
        end
    end
    dgn.terrain_changed = function(x, y, feature, preserve)
        assert(x == 21 and y == 22 and feature == "clear_stone_wall"
               and preserve == false, "terrain protocol changed")
        changes = changes + 1
    end
    local names = {"Swamp", "Shoals", "Spider Nest", "Snake Pit"}
    local cases = {{}}
    for i, first in ipairs(names) do
        cases[#cases+1] = {first} -- defensive single-branch callback case
        for j=i,#names do cases[#cases+1] = {first,names[j]} end
    end
    for _, branches in ipairs(cases) do
        spoken, notes, changes = {}, {}, 0
        local original = table.concat(branches, "|")
        local data = {branches=branches}
        callback.grunt_ashenzari_visionary_reveal(data)
        assert(data.trig == true and changes == 1)
        assert(table.concat(data.branches, "|") == original,
               "display rewrote canonical branch identity")
        assert(#spoken == 2)
        assert(spoken[1] == crawl.t_("Ashenzari says: See what I see, mortal..."))
        local key, expected
        if #branches == 0 then
            key = "You have a sudden vision!"
            expected = crawl.t_(key)
            assert(#notes == 0)
        elseif #branches == 1 then
            key = "You have a sudden vision of the %s!"
            expected = string.format(crawl.t_(key), crawl.t_(branches[1]))
            assert(#notes == 1 and notes[1] == util.i18n_format_or_english(
                "Saw a vision of the %s.", branches[1]))
        else
            key = "You have a sudden vision of the %s and the %s!"
            expected = string.format(crawl.t_(key), crawl.t_(branches[1]),
                                     crawl.t_(branches[2]))
            assert(#notes == 1 and notes[1] == util.i18n_format_or_english(
                "Saw a vision of the %s and the %s.", branches[1], branches[2]))
        end
        assert(spoken[2] == expected, table.concat(spoken, " | "))
        if crawl.language() == "zh" then assert(crawl.t_(key) ~= key) end
        callback.grunt_ashenzari_visionary_reveal(data)
        assert(#spoken == 2 and changes == 1, "repeat trigger fired")
    end
    spoken, notes, changes = {}, {}, 0
    callback.grunt_ashenzari_visionary_reveal({branches={"Fixture Unknown Branch"}})
    assert(notes[1] == "Saw a vision of the Fixture Unknown Branch.",
           "incomplete note parameters did not fall back wholly to English")
end)
callback.grunt_ashenzari_visionary_reveal = old_callback
crawl.god_speaks, crawl.take_note = previous.speaks, previous.note
dgn.terrain_changed, iter.replica_iterator = previous.terrain, previous.replicas
assert(ok, err)
)lua";
        const int result = dlua.execstring(script.c_str(), "Ash vision real callback regression");
        INFO(dlua.error);
        REQUIRE(result == 0);
    }
}

TEST_CASE("world rereview: Trog wizard runs real vault callback for every cell state",
          "[zh-translation][world-rereview][trog-wizard]")
{
    init_dungeon_lua();
    const string callback = first_world_des_lua_block("des/altar/trog_wizard.des");
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string script = R"lua(
local previous = { speaks=crawl.god_speaks, turns=you.turns, sees=you.see_cell,
                   markers=dgn.find_marker_positions_by_prop,
                   cloud=dgn.place_cloud, monster=dgn.mons_at }
local old_callback = callback.trog_wizard_convert_wizard
local ok, err = pcall(function()
)lua" + callback + R"lua(
    local spoken, clouds, turn = {}, 0, 0
    local monster, visible, marker_exists
    crawl.god_speaks = function(god, text)
        assert(god == "Trog", "localized god protocol identity")
        spoken[#spoken+1] = text
    end
    you.turns = function() return turn end
    you.see_cell = function(x,y) assert(x==21 and y==22); return visible end
    dgn.find_marker_positions_by_prop = function(key, value)
        assert(key == "replica_name" and value == "trog_wizard")
        if marker_exists then return {{xy=function() return 21,22 end}} end
        return {}
    end
    dgn.place_cloud = function(x,y,kind,duration)
        assert(x==21 and y==22 and kind=="flame" and duration==15,
               "cloud protocol or behavior changed")
        clouds = clouds + 1
    end
    dgn.mons_at = function(x,y) assert(x==21 and y==22); return monster end
    local keys = {
        "Flames erupt from the bowels of the wizard! Trog roars with satisfaction!",
        "Flames erupt from the wizard's cell! Trog roars with frustration!",
        "Flames erupt from the wizard's empty cell! Trog roars with frustration!"
    }
    for state=1,3 do
        spoken, clouds, turn = {}, 0, 0
        monster = state==1 and {base_name="wizard"}
                  or state==2 and {base_name="orc"} or nil
        visible, marker_exists = true, true
        local data = {tc=0, turns=0}
        for i=1,4 do turn=i; callback.trog_wizard_convert_wizard(data) end
        assert(#spoken==0 and clouds==0 and data.tc==4)
        turn=5
        callback.trog_wizard_convert_wizard(data)
        assert(#spoken==1 and clouds==1 and data.triggered==true)
        assert(spoken[1] == crawl.t_(keys[state]), spoken[1])
        if monster then assert(monster.base_name == (state==1 and "wizard" or "orc")) end
        if crawl.language()=="zh" then assert(crawl.t_(keys[state]) ~= keys[state]) end
        turn=6
        callback.trog_wizard_convert_wizard(data)
        assert(#spoken==1 and clouds==1, "repeat trigger fired")
    end
    spoken, clouds, turn = {}, 0, 10
    visible, marker_exists = false, true
    local unseen = {tc=5, turns=10}
    callback.trog_wizard_convert_wizard(unseen)
    assert(#spoken==0 and clouds==0 and not unseen.triggered)
    visible, marker_exists = true, false
    callback.trog_wizard_convert_wizard({tc=5, turns=10})
    assert(#spoken==0 and clouds==0)
end)
callback.trog_wizard_convert_wizard = old_callback
crawl.god_speaks, you.turns, you.see_cell = previous.speaks, previous.turns, previous.sees
dgn.find_marker_positions_by_prop = previous.markers
dgn.place_cloud, dgn.mons_at = previous.cloud, previous.monster
assert(ok, err)
)lua";
        const int result = dlua.execstring(script.c_str(), "Trog wizard real callback regression");
        INFO(dlua.error);
        REQUIRE(result == 0);
    }
}

TEST_CASE("speech rereview: Beogh gaze retains its actual foe alternative",
          "[zh-translation][monspeak-gaze][speech-rereview]")
{
    init_monsters();
    init_properties();
    init_mon_name_cache();
    unwind_var<player> restore_player(you);
    you = player();
    you.hp = you.hp_max = 10;
    you.religion = GOD_BEOGH;
    uint64_t reference_state[2] = {};
    uint64_t reference_count[2] = {};
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        scoped_monspeak_database database(language);
        scoped_monspeak_world world;
        monster *speaker = world.place(MONS_ORC);
        REQUIRE(speaker);
        speaker->base_attitude = ATT_FRIENDLY;
        scoped_env_monster_slot foe_slot(coord_def(21, 21));
        monster *target = foe_slot.place(MONS_RAT);
        REQUIRE(target);
        string raw;
        for (uint64_t seed = 1; seed <= 512; ++seed)
        {
            rng::subgenerator random(seed, 0x67617a65);
            raw = getSpeakString("_friendly_beogh_speech_rare_");
            if (raw.find("@at_foe/around@") != string::npos)
                break;
        }
        REQUIRE(raw.find("@at_foe/around@") != string::npos);
        REQUIRE(raw.find("VISUAL:") == 0);
        for (int monster_foe = 0; monster_foe != 2; ++monster_foe)
        {
            speaker->foe = monster_foe ? target->mindex() : MHITYOU;
            rng::subgenerator random(0x67617a65, 0x72657669);
            const string rendered = do_mon_str_replacements(raw, *speaker, S_SILENT);
            CAPTURE(language, monster_foe, rendered);
            CHECK(rendered.find('@') == string::npos);
            CHECK(rendered.find("VISUAL:") == 0);
            if (language == lang_t::ZH)
            {
                CHECK(rendered.find("紧张地") != string::npos);
                if (monster_foe)
                {
                    CHECK(rendered.find("看向" + target->name(DESC_THE)) != string::npos);
                    CHECK(rendered.find("环顾四周") == string::npos);
                }
                else
                    CHECK(rendered.find("环顾四周") != string::npos);
            }
            else
            {
                CHECK(rendered.find(monster_foe
                      ? "looks at " + target->name(DESC_THE) + " nervously"
                      : "looks around nervously") != string::npos);
                if (!reference_state[monster_foe])
                {
                    reference_state[monster_foe] = rng::current_generator().get_state();
                    reference_count[monster_foe] = rng::current_generator().get_count();
                }
            }
            CHECK(rng::current_generator().get_state() == reference_state[monster_foe]);
            CHECK(rng::current_generator().get_count() == reference_count[monster_foe]);
        }
    }
}

TEST_CASE("source rereview: complete note sentences retain event fields across languages",
          "[zh-translation][source-notes-rereview]")
{
    unwind_var<player> restore_player(you);
    you = player();
    const vector<Note> events = {
        Note(NOTE_LOSE_GOD, GOD_ZIN),
        Note(NOTE_PENANCE, GOD_ZIN),
        Note(NOTE_MOLLIFY_GOD, GOD_ZIN),
        Note(NOTE_GOD_GIFT, GOD_ZIN, 0, "gift-name"),
        Note(NOTE_PARALYSIS, 25, 0, "source-name"),
        Note(NOTE_VEXED, 7, 0, "source-name"),
        Note(NOTE_INFERNAL_MARK, 0, 0, "mark-name"),
        Note(NOTE_GET_ITEM, 10, 0, "gem-name"),
        Note(NOTE_GET_ITEM, 21, 0, "gem-name"),
        Note(NOTE_LEARN_SPELL, SPELL_MAGIC_DART),
        Note(NOTE_OFFERED_SPELL, SPELL_MAGIC_DART),
    };
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        i18n_cache_clear();
        const string god = god_name(GOD_ZIN);
        const string spell = spell_title(SPELL_MAGIC_DART);
        const vector<string> expected = language == lang_t::ZH
            ? vector<string>{
                "失去了" + god + "的恩宠",
                "受到了" + god + "的惩戒",
                "得到了" + god + "的赦免",
                "收到了" + god + "的神赐 (gift-name)",
                "被source-name麻痹了2.5回合",
                "因source-name而陷入躁乱，持续7回合",
                "给自己烙上了mark-name",
                "获得了gem-name（距时限尚余1回合）",
                "获得了gem-name（距时限尚余3回合）",
                "学会了1级法术：" + spell,
                "获得了维胡梅特传授的" + spell + "法术知识。",
            }
            : vector<string>{
                "Fell from the grace of " + god,
                "Was placed under penance by " + god,
                "Was forgiven by " + god,
                "Received a gift from " + god + " (gift-name)",
                "Paralysed by source-name for 2.5 turns",
                "Vexed by source-name for 7 turns",
                "Branded self with the mark-name",
                "Got gem-name with 1 turn to spare",
                "Got gem-name with 3 turns to spare",
                "Learned a level 1 spell: " + spell,
                "Offered knowledge of " + spell + " by Vehumet.",
            };
        REQUIRE(events.size() == expected.size());
        for (size_t i = 0; i < events.size(); ++i)
        {
            CAPTURE(i, expected[i]);
            const Note before = events[i];
            CHECK(events[i].describe(false, false, true) == expected[i]);
            CHECK(events[i].name == before.name);
            CHECK(events[i].desc == before.desc);
            CHECK(events[i].first == before.first);
            CHECK(events[i].second == before.second);
            CHECK(events[i].type == before.type);
            CHECK(events[i].describe(false, false, false).empty());
        }
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: player frailty causes preserve canonical xlog and localize display",
                 "[zh-translation][player-rereview][death-protocol]")
{
    REQUIRE(Options.language == lang_t::ZH);
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.your_name = "PlayerRereview";
    you.birth_time = 1599999900;
    you.last_keypress_time = chrono::system_clock::from_time_t(you.birth_time);
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    you.hp_max = 20;
    you.base_stats.init(10);
    you.skills[SK_FIGHTING] = 1;
    you.equipment.update();
    you.set_position(coord_def(20, 20));
    const coord_def player_position = you.pos();
    const unsigned old_map_id = env.level_map_ids(player_position);
    unwinder restore_map_id([player_position, old_map_id]() {
        env.level_map_ids(player_position) = old_map_id;
    });
    env.level_map_ids(player_position) = INVALID_MAP_INDEX;
    const string mutation_en = mutation_name_en(MUT_FRAIL);
    const string mutation_display = mutation_name(MUT_FRAIL);
    REQUIRE(mutation_en != mutation_display);
    {
        ScopedLangEn english;
        CHECK(string(mutation_name(MUT_FRAIL)) == mutation_en);
    }

    struct cause_case { string canonical; string display; };
    const string form_en = transform_name(transformation::tree);
    const string form_display = get_form(transformation::tree)->get_short_name();
    const cause_case cases[] =
    {
        { "gaining the " + mutation_en + " mutation",
          make_stringf(T_("gaining the %s mutation"), mutation_display.c_str()) },
        { "losing the " + mutation_en + " mutation",
          make_stringf(T_("losing the %s mutation"), mutation_display.c_str()) },
        { "gaining the " + form_en + " transformation",
          make_stringf(T_("gaining the %s transformation"), form_display.c_str()) },
        { "losing the " + form_en + " form",
          make_stringf(T_("losing the %s form"), form_display.c_str()) },
        { "unknown historical frailty cause", "unknown historical frailty cause" },
        { "gaining the unknown historical form transformation",
          make_stringf(T_("gaining the %s transformation"), "unknown historical form") },
    };
    for (const cause_case& cause : cases)
    {
        INFO(cause.canonical);
        // Real score construction and xlog parsing, rather than a fixture
        // reimplementation of the production cause parser.
        scorefile_entry live(0, MID_NOBODY, KILLED_BY_FRAILTY,
                             cause.canonical.c_str(), true);
        live.init(1600000000);
        const string serialized = live.raw_string();
        REQUIRE_FALSE(serialized.empty());
        CHECK(xlog_fields(serialized).str_field("kaux") == cause.canonical);
        scorefile_entry restored;
        REQUIRE(restored.parse(serialized));
        const string display = restored.death_description(scorefile_entry::DDV_VERBOSE);
        CHECK(display.find(cause.display) != string::npos);
        {
            ScopedLangEn english;
            const string en = restored.death_description(scorefile_entry::DDV_VERBOSE);
            CHECK(en.find(cause.canonical) != string::npos);
        }
        CHECK(xlog_fields(restored.raw_string()).str_field("kaux") == cause.canonical);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: player flooded substances stay English across display language changes",
                 "[zh-translation][player-rereview][flooded]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));
    you.equipment.update();
    scoped_env_monster_slot attacker_slot(coord_def(20, 21));
    monster* attacker = attacker_slot.place(MONS_MERFOLK_AQUAMANCER);
    REQUIRE(attacker != nullptr);
    string attacker_en;
    const string attacker_zh = attacker->name(DESC_A, true);
    {
        ScopedLangEn english;
        attacker_en = attacker->name(DESC_A, true);
    }
    REQUIRE(attacker_en != attacker_zh);
    for (const char* substance : { "water", "ooze" })
    {
        INFO(substance);
        you.duration[DUR_FLOODED] = 0;
        you.duration[DUR_FLOODED_IMMUNITY] = 0;
        string message;
        {
            msg::tee tee(message);
            REQUIRE(you.floodify(attacker, 30, substance));
        }
        CHECK(you.props[WATER_HOLD_SUBSTANCE_KEY].get_string() == substance);
        CHECK(you.props[WATER_HOLDER_NAME_KEY].get_string() == attacker_en);
        const string expected_substance = string(substance) == "water" ? "水" : "软泥";
        CHECK(message.find(expected_substance) != string::npos);
        CHECK(message.find("深水") == string::npos);
        status_info chinese;
        REQUIRE(fill_status_info(DUR_FLOODED, chinese));
        CHECK(chinese.db_key == "Flooded");
        CHECK(chinese.long_text.find(expected_substance) != string::npos);
        CHECK(chinese.long_text.find("深水") == string::npos);
        {
            ScopedLangEn english;
            status_info en;
            REQUIRE(fill_status_info(DUR_FLOODED, en));
            CHECK(en.long_text.find(substance) != string::npos);
            CHECK(en.db_key == "Flooded");
            CHECK(you.props[WATER_HOLD_SUBSTANCE_KEY].get_string() == substance);
        }
        i18n_cache_clear();
        status_info rebuilt;
        REQUIRE(fill_status_info(DUR_FLOODED, rebuilt));
        CHECK(rebuilt.long_text == chinese.long_text);
        CHECK(you.props[WATER_HOLD_SUBSTANCE_KEY].get_string() == substance);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Zin recitation title localizes only its display book",
                 "[zh-translation][player-rereview][recitation]")
{
    for (const auto& book : { pair<int, const char*>{ RECITE_CHAOTIC, "Abominations" },
                             { RECITE_IMPURE, "Ablutions" },
                             { RECITE_HERETIC, "Apostates" },
                             { RECITE_UNHOLY, "Anathema" } })
    {
        // Chapter/verse seed arithmetic is unchanged at its real consumer.
        const string zh = zin_recite_text(28, book.first, -1);
        CHECK(zh == string(C_("Zin recitation book", book.second)) + " 2:2");
        {
            ScopedLangEn english;
            CHECK(zin_recite_text(28, book.first, -1) == string(book.second) + " 2:2");
        }
        CHECK(zin_recite_text(28, book.first, -1) == zh);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: mountain boots translate fixed events and a dynamic puller at the sink",
                 "[zh-translation][player-rereview][dislodge]")
{
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));
    you.equipment.update();
    unique_item_status_guard restore_unique(UNRAND_MOUNTAIN_BOOTS);
    item_def& boots = you.inv[0];
    boots.quantity = 1;
    REQUIRE(make_item_unrandart(boots, UNRAND_MOUNTAIN_BOOTS));
    boots.link = 0;
    boots.pos = ITEM_IN_INVENTORY;
    you.equipment.add(boots, SLOT_BOOTS);
    you.equipment.update(); // production caches are rebuilt separately from add()
    REQUIRE(you.unrand_equipped(UNRAND_MOUNTAIN_BOOTS));
    for (const char* event : { "being knocked back", "being dragged", "being pulled",
                               "being lured by song", "being moved by the vortex",
                               "falling", "falling into an unexpected shaft" })
    {
        const string canonical = event;
        string output;
        {
            msg::tee tee(output);
            REQUIRE(you.resists_dislodge(event));
        }
        CHECK(string(event) == canonical);
        const string display = C_("dislodge event", event);
        CHECK(output.find(display) != string::npos);
        CHECK(output.find(event) == string::npos);
        {
            ScopedLangEn english;
            string en;
            {
                msg::tee tee(en);
                REQUIRE(you.resists_dislodge(event));
            }
            CHECK(en.find(event) != string::npos);
        }
    }
    scoped_env_monster_slot slot(coord_def(20, 21));
    monster* puller = slot.place(MONS_KRAKEN_TENTACLE);
    REQUIRE(puller != nullptr);
    string output;
    const string display_name = puller->name(DESC_THE);
    {
        msg::tee tee(output);
        REQUIRE(you.resists_dislodge("being pulled", puller));
    }
    CHECK(output.find(display_name) != string::npos);
    CHECK(output.find("being pulled") == string::npos);
    string empty_output;
    {
        msg::tee tee(empty_output);
        CHECK(you.resists_dislodge());
    }
    CHECK(empty_output.empty());
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Abyss distortion notes serialize English and translate only known display causes",
                 "[zh-translation][player-rereview][note-protocol]")
{
    for (const char* cause : { "rebranding a weapon of distortion",
                               "unwielding a weapon of distortion", "" })
    {
        const string canonical = make_stringf("Cast into level %d of the Abyss", 2)
            + (*cause ? " (" + string(cause) + ")" : "");
        Note original(NOTE_MESSAGE, 0, 0, canonical, "abyss entry");
        vector<unsigned char> buffer;
        writer output(&buffer);
        original.save(output);
        reader input(buffer);
        input.setMinorVersion(TAG_MINOR_VERSION);
        Note loaded;
        loaded.load(input);
        CHECK(loaded.name == canonical);
        CHECK(loaded.desc == "abyss entry");
        const Note snapshot(NOTE_MESSAGE, 0, 0, canonical);
        CHECK(snapshot.describe(false, false, true) == canonical);
        const string display = *cause
            ? make_stringf(T_("Cast into level %d of the Abyss (%s)"), 2, T_(cause))
            : make_stringf(T_("Cast into level %d of the Abyss"), 2);
        CHECK(loaded.describe(false, false, true) == display);
        CHECK(loaded.name == canonical);
        {
            ScopedLangEn english;
            CHECK(loaded.describe(false, false, true) == canonical);
        }
        CHECK(loaded.describe(false, false, true) == display);
        vector<unsigned char> after;
        writer after_output(&after);
        loaded.save(after_output);
        CHECK(after == buffer);
    }
    // Unknown causes and malformed prefix lookalikes stay entirely unchanged.
    for (const char* text : {
        "Cast into level 2 of the Abyss (unknown old cause)",
        "Cast into level 2 of the Abyss (unwielding a weapon of distortion) extra",
        "Cast into level 0 of the Abyss (unwielding a weapon of distortion)",
        "Cast into level 02 of the Abyss (unwielding a weapon of distortion)",
        "Cast into level 999999999999999999 of the Abyss (unwielding a weapon of distortion)",
        "arbitrary user note",
    })
    {
        Note note(NOTE_MESSAGE, 0, 0, text, "abyss entry");
        CHECK(note.describe(false, false, true) == text);
        CHECK(note.name == text);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: invisibility refusal joins one through four real glowing sources",
                 "[zh-translation][player-rereview][invisibility]")
{
    init_monsters();
    init_properties();
    const int count = GENERATE(1, 2, 3, 4);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));
    you.equipment.update();
    unique_item_status_guard restore_eos(UNRAND_EOS);
    unique_item_status_guard restore_crown(UNRAND_VAINGLORY);
    item_def& weapon = you.inv[0];
    weapon.quantity = 1;
    REQUIRE(make_item_unrandart(weapon, UNRAND_EOS));
    weapon.link = 0;
    weapon.pos = ITEM_IN_INVENTORY;
    you.equipment.add(weapon, SLOT_WEAPON);
    if (count >= 2)
    {
        item_def& crown = you.inv[1];
        crown.quantity = 1;
        REQUIRE(make_item_unrandart(crown, UNRAND_VAINGLORY));
        crown.link = 1;
        crown.pos = ITEM_IN_INVENTORY;
        you.equipment.add(crown, SLOT_HELMET);
    }
    if (count >= 3)
    {
        item_def& armour = you.inv[2];
        armour.base_type = OBJ_ARMOUR;
        armour.sub_type = ARM_ROBE;
        armour.quantity = 1;
        armour.link = 2;
        armour.pos = ITEM_IN_INVENTORY;
        REQUIRE(set_item_ego_type(armour, OBJ_ARMOUR, SPARM_LIGHT));
        you.equipment.add(armour, SLOT_BODY_ARMOUR);
    }
    if (count >= 4)
        you.religion = GOD_SHINING_ONE;
    you.equipment.update(); // refresh active unrand and armour-ego caches
    invalidate_agrid();
    unwinder restore_areas([]() { invalidate_agrid(); });
    const char* source_keys[] = { "weapon", "crown", "armour", "divine halo" };
    const char* english[] = {
        "Your weapon glows too brightly for you to become invisible.",
        "Your weapon and crown glow too brightly for you to become invisible.",
        "Your weapon, crown and armour glow too brightly for you to become invisible.",
        "Your weapon, crown, armour and divine halo glow too brightly for you to become invisible."
    };
    string reason;
    REQUIRE_FALSE(invis_allowed(true, &reason));
    CHECK(reason.find('\n') == string::npos);
    string joined;
    for (int i = 0; i < count; ++i)
    {
        if (i)
        {
            joined += i == count - 1 ? C_("invisibility sources", " and ")
                                     : C_("invisibility sources", ", ");
        }
        const string display = T_(source_keys[i]);
        CHECK(reason.find(display) != string::npos);
        joined += display;
    }
    const string expected = make_stringf(count == 1
        ? T_("Your %s glows too brightly for you to become invisible.")
        : T_("Your %s glow too brightly for you to become invisible."), joined.c_str());
    CHECK(reason == expected);
    {
        ScopedLangEn en;
        string en_reason;
        REQUIRE_FALSE(invis_allowed(true, &en_reason));
        CHECK(en_reason == english[count - 1]);
    }
}

namespace
{
struct divine_prompt_answer
{
    lua_State* state = clua.state();
    int previous;
    explicit divine_prompt_answer(bool yes)
    {
        lua_getglobal(state, "c_answer_prompt");
        previous = luaL_ref(state, LUA_REGISTRYINDEX);
        lua_pushboolean(state, yes);
        lua_pushcclosure(state, [](lua_State* ls) -> int
        {
            lua_pushvalue(ls, lua_upvalueindex(1));
            return 1;
        }, 1);
        lua_setglobal(state, "c_answer_prompt");
    }
    ~divine_prompt_answer()
    {
        lua_rawgeti(state, LUA_REGISTRYINDEX, previous);
        lua_setglobal(state, "c_answer_prompt");
        luaL_unref(state, LUA_REGISTRYINDEX, previous);
    }
};
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: real Makhleb inscription preserves canonical milestone and note",
                 "[zh-translation][divine-rereview][mark-protocol]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    init_mut_index();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list);
    const bool old_notes_active = notes_are_active();
    unwinder restore_note_state([&]() { activate_notes(old_notes_active); });
    activate_notes(true);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<bool> crashed(crawl_state.game_crashed, true);
    unwind_var<bool> need_save(crawl_state.need_save, true);
#if defined(DGL_MILESTONES) && defined(UNIX)
    char temporary[] = "/tmp/catch2-divine-mark-XXXXXX";
    REQUIRE(mkdtemp(temporary) != nullptr);
    const string directory = temporary;
    const string filename = catpath(directory,
        "milestones" + crawl_state.game_type_qualifier());
    unwind_var<string> shared_dir(Options.shared_dir, directory);
    unwinder cleanup([&]() { unlink_u(filename.c_str()); rmdir(directory.c_str()); });
#endif
    const mutation_type mark = MUT_MAKHLEB_MARK_HAEMOCLASM;
    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        unwind_var<lang_t> lang(Options.language, language);
        you = player();
        you.your_name = "DivineMark";
        you.birth_time = 1599999900;
        you.species = SP_GARGOYLE; // no blood terrain changes in this fixture
        you.char_class = JOB_MONK;
        you.chr_class_name = get_job_name(you.char_class);
        you.religion = GOD_MAKHLEB;
        you.hp = you.hp_max = 90;
        you.base_stats.init(10);
        you.equipment.update();
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        you.num_turns += static_cast<int>(note_list.size()) + 1;
        scoped_monspeak_world world;
        divine_prompt_answer answer(true);
        rng::subgenerator random(7, 0x4456494e454d4152ULL);
        makhleb_inscribe_mark(mark);
        CHECK(Options.language == language);
        CHECK(you.hp == 30);
        CHECK(you.mutation[mark] == 1);
        CHECK(you.one_time_ability_used.get(GOD_MAKHLEB));
        const auto note = std::find_if(note_list.rbegin(), note_list.rend(),
            [](const Note& entry) { return entry.type == NOTE_INFERNAL_MARK; });
        REQUIRE(note != note_list.rend());
        CHECK(note->name == "Mark of Haemoclasm");
        CHECK(note->describe(false, false, true)
              == make_stringf(T_("Branded self with the %s"), mutation_name(mark)));
#if defined(USE_TILE_WEB) || defined(DGL_MILESTONES)
        CHECK(you.props["last_milestone_type"].get_string() == "mark");
        CHECK(you.props["last_milestone"].get_string() == "accepted the Mark of Haemoclasm");
#endif
#if defined(DGL_MILESTONES) && defined(UNIX)
        std::ifstream file(filename);
        REQUIRE(file.good());
        string line, last;
        while (std::getline(file, line)) last = line;
        REQUIRE(file.eof());
        CHECK(xlog_fields(last).str_field("type") == "mark");
        CHECK(xlog_fields(last).str_field("milestone") == "accepted the Mark of Haemoclasm");
#endif
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: every known mark note roundtrips canonically with legacy fallback",
                 "[zh-translation][divine-rereview][mark-notes]")
{
    init_mut_index();
    int marks = 0;
    for (int i = 0; i < NUM_MUTATIONS; ++i)
    {
        const mutation_type mark = static_cast<mutation_type>(i);
        if (!mutation_name(mark) || !is_makhleb_mark(mark)) continue;
        ++marks;
        string canonical;
        { ScopedLangEn english; canonical = mutation_name(mark); }
        Note original(NOTE_INFERNAL_MARK, 0, 0, canonical);
        vector<unsigned char> bytes;
        writer output(&bytes);
        original.save(output);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        Note loaded;
        loaded.load(input);
        for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
        {
            unwind_var<lang_t> lang(Options.language, language);
            CHECK(loaded.describe(false, false, true)
                  == make_stringf(T_("Branded self with the %s"), mutation_name(mark)));
            CHECK(loaded.name == canonical);
            vector<unsigned char> after;
            writer after_output(&after);
            loaded.save(after_output);
            CHECK(after == bytes);
        }
    }
    REQUIRE(marks > 0);
    const Note unknown(NOTE_INFERNAL_MARK, 0, 0, "legacy unknown mark");
    CHECK(unknown.describe(false, false, true)
          == make_stringf(T_("Branded self with the %s"), "legacy unknown mark"));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: real Ignis anointment reaches English blame score and monster save",
                 "[zh-translation][divine-rereview][blame-protocol]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    constexpr uint64_t sequence = 0x4456494e4549474eULL;
    uint64_t seed = 0;
    // Probe only the two published branch-guard RNG draws. The actual wrath
    // call below must prove it reached the intended producer (fail closed).
    for (uint64_t candidate = 1; candidate < 100; ++candidate)
    {
        rng::subgenerator probe(candidate, sequence);
        one_chance_in(3);
        if (coinflip()) { seed = candidate; break; }
    }
    REQUIRE(seed != 0);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        unwind_var<lang_t> lang(Options.language, language);
        you = player();
        you.your_name = "DivineIgnis";
        you.birth_time = 1599999900;
        you.last_keypress_time = chrono::system_clock::from_time_t(you.birth_time);
        you.species = SP_HUMAN;
        you.char_class = JOB_MONK;
        you.chr_class_name = get_job_name(you.char_class);
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        you.hp = you.hp_max = 100;
        you.base_stats.init(10);
        you.equipment.update();
        you.duration[DUR_BEOGH_DIVINE_CHALLENGE] = 100; // disallow shaft transitions
        // The wrath scans the full LOS radius, beyond this fixture's cleared
        // rectangle. Zero-initialized cells otherwise alias monster slot 0.
        unwind_var<decltype(env.mgrid)> restore_grid(env.mgrid);
        env.mgrid.init(NON_MONSTER);
        scoped_monspeak_world world;
        monster* champion = world.place(MONS_ORC);
        REQUIRE(champion);
        champion->set_hit_dice(10);
        REQUIRE_FALSE(you.shaftable());
        {
            rng::subgenerator random(seed, sequence);
            REQUIRE(divine_retribution(GOD_IGNIS, true, true));
        }
        REQUIRE(champion->has_ench(ENCH_FIRE_CHAMPION));
        const CrawlVector& blame = champion->props[BLAME_KEY].get_vector();
        REQUIRE(blame.size() == 1);
        CHECK(blame[0].get_string() == "anointed by Ignis");
        scorefile_entry score(1, champion->mid, KILLED_BY_MONSTER, nullptr, true);
        score.init(1600000000);
        const xlog_fields fields(score.raw_string());
        CHECK(fields.str_field("ikiller") == "Ignis");
        CHECK(fields.str_field("kpath") == "anointed by Ignis");
        const string before = score.raw_string();
        const string display = score.death_description(scorefile_entry::DDV_VERBOSE);
        if (language == lang_t::ZH)
            CHECK(display.find(make_stringf_p(T_("anointed by %1$s"), god_name(GOD_IGNIS).c_str())) != string::npos);
        CHECK(score.raw_string() == before);
        // The final producer entry determines ikiller; the full ordered chain
        // must survive both the score consumer and monster serialization.
        mons_add_blame(champion, "summoned by the wrath of Zin", true);
        scorefile_entry chained(1, champion->mid, KILLED_BY_MONSTER, nullptr, true);
        chained.init(1600000000);
        const xlog_fields chain(chained.raw_string());
        CHECK(chain.str_field("ikiller") == "Ignis");
        CHECK(chain.str_field("kpath") == "summoned by the wrath of Zin:anointed by Ignis");
        vector<unsigned char> bytes;
        writer output(&bytes);
        marshallMonster(output, *champion);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        monster loaded;
        unmarshallMonster(input, loaded);
        REQUIRE(loaded.props[BLAME_KEY].get_vector().size() == 2);
        CHECK(loaded.props[BLAME_KEY].get_vector()[0].get_string() == "summoned by the wrath of Zin");
        CHECK(loaded.props[BLAME_KEY].get_vector()[1].get_string() == "anointed by Ignis");
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: Xom known note shapes render without changing save payloads",
                 "[zh-translation][divine-rereview][xom-notes]")
{
    init_monsters();
    init_spell_descs();
    init_spell_name_cache();
    const pair<string, string> cases[] =
    {
        { "buffed friendly orc 2 times", make_stringf(T_("buffed friendly %s %d times"), mons_type_name(MONS_ORC, DESC_PLAIN).c_str(), 2) },
        { "charmed 1 monster", make_stringf(T_("charmed %d monster"), 1) },
        { "charmed 2 monsters", make_stringf(T_("charmed %d monsters"), 2) },
        { "give mutations", T_("give mutations") },
        { "lit up 2 webs", make_stringf(T_("lit up %d webs"), 2) },
        { "summons 2 friends", make_stringf(T_("summons %d friends"), 2) },
        { "summons friendly orc", make_stringf(T_("summons friendly %s"), mons_type_name(MONS_ORC, DESC_PLAIN).c_str()) },
        { "made a garden", T_("made a garden") },
        { "spooky wave of despair", T_("spooky wave of despair") },
        { "3-stop teleportation journey", make_stringf(T_("%d-stop teleportation journey"), 3) },
        { "3-stop teleportation journey (dangerous)", make_stringf(T_("%d-stop teleportation journey (dangerous)"), 3) },
        { "cast spell 'Magic Dart'", make_stringf(T_("cast spell '%s'"), spell_title(SPELL_MAGIC_DART)) },
        { "potion effect (curing)", make_stringf(T_("potion effect (%s)"), potion_type_name(POT_CURING)) },
        { "divine lightning + 2 bolts", make_stringf(T_("divine lightning + %d bolts"), 2) },
        { "made a ring of doors, pushed 1 other out", make_stringf(T_("made a ring of doors, pushed %d other out"), 1) },
        { "made a ring of doors, pulled 2 others in", make_stringf(T_("made a ring of doors, pulled %d others in"), 2) },
        { "made a ring of doors, pulled 2 in and pushed 1 out", make_stringf(T_("made a ring of doors, pulled %d in and pushed %d out"), 2, 1) },
        { "summons 2 living force lances", make_stringf(T_("summons %d living force lances"), 2) },
        { "summons 2 hostile shadow creatures", make_stringf(T_("summons %d hostile shadow creatures"), 2) },
        { "summons 1 hostile chaos creature", make_stringf(T_("summons %d hostile chaos creature"), 1) },
        { "summoned 1 hostile illusion + 2 friendly illusions", make_stringf(T_("summoned %d hostile illusions + %d friendly illusions"), 1, 2) },
        { "torment player (25/50 hp)", make_stringf(T_("torment player (%d/%d hp)"), 25, 50) },
        { "torment all (25/50 hp)", make_stringf(T_("torment all (%d/%d hp)"), 25, 50) },
        { "drained mp", T_("drained mp") },
        { "drained mp, created monsters", T_("drained mp, created monsters") },
        { "good polymorph orc -> something unseen", make_stringf(T_("%s polymorph %s -> %s"), T_("good"), mons_type_name(MONS_ORC, DESC_PLAIN).c_str(), T_("something unseen")) },
        { "scenery: 2 fountains blood, 3 doors open", string(T_("scenery: ")) + make_stringf(T_("%d fountains blood"), 2) + C_("Xom scenery list", ", ") + make_stringf(T_("%d doors open"), 3) },
    };
    for (const auto& value : cases)
    {
        CAPTURE(value.first);
        REQUIRE(value.first != value.second);
        Note original(NOTE_XOM_EFFECT, 100, -1, value.first);
        vector<unsigned char> bytes;
        writer output(&bytes);
        original.save(output);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        Note loaded;
        loaded.load(input);
        CHECK(loaded.name == value.first);
        CHECK(loaded.describe(false, false, true) == string(T_("XOM: ")) + value.second);
        {
            ScopedLangEn en;
            CHECK(loaded.describe(false, false, true) == "XOM: " + value.first);
        }
        vector<unsigned char> after;
        writer after_output(&after);
        loaded.save(after_output);
        CHECK(after == bytes);
    }
    // Minimal malformed/unknown mutations must retain the complete payload.
    for (const char* name : { "charmed -1 monsters", "charmed 1 monsters extra",
        "divine lightning + 99999999999999999999 bolts", "good polymorph orc -> ",
        "buffed friendly orc unknown times", "buffed friendly  2 times",
        "summons friendly ", "torment all (25/x hp)",
        "made a ring of doors, pulled 2 in and pushed unknown out",
        "scenery: 2 unknown scenery objects", "future unknown Xom action" })
    {
        Note note(NOTE_XOM_EFFECT, 100, -1, name);
        CHECK(note.describe(false, false, true) == string(T_("XOM: ")) + name);
    }
    for (const char* text : { "god gift: a +13 unknown future item",
                              "god gift: unknown saved artefact" })
    {
        const Note gift(NOTE_XOM_EFFECT, 100, -1, text);
        CHECK(gift.describe(false, false, true) == "XOM: " + string(text));
        CHECK(gift.name == text);
    }
    string effect_en;
    { ScopedLangEn english; effect_en = description_for_ench(ENCH_HASTE); }
    const Note enchant(NOTE_XOM_EFFECT, 100, -1,
        "enchant monsters (good, " + effect_en + ")");
    CHECK(enchant.describe(false, false, true) == string(T_("XOM: "))
        + make_stringf(T_("enchant monsters (%s, %s)"), T_("good"),
                       description_for_ench(ENCH_HASTE).c_str()));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: canonical wrath names translate only through real display consumers",
                 "[zh-translation][divine-rereview][wrath-display]")
{
    init_monsters();
    init_properties();
    rng::subgenerator test_rng(0x5752415448ULL, 0x54455354ULL);
    const uint64_t rng_state = rng::current_generator().get_state();
    const uint64_t rng_count = rng::current_generator().get_count();
    for (const char *source : {"the enmity of Fedhas Madash",
                              "the rancor of the Wu Jian Council",
                              "the fiery vengeance of Ignis"})
    {
        CHECK(god_wrath_display_name(source) != source);
        CHECK(death_source_display_name(source) == god_wrath_display_name(source));
    }
    const string canonical = "the fiery rage of Trog";
    const string expected = make_stringf_p(C_("god wrath", "the %1$s of %2$s"),
        C_("god wrath noun", "fiery rage"), god_name(GOD_TROG).c_str());
    CHECK(god_wrath_display_name(canonical) == expected);
    CHECK(god_wrath_display_name("the unknown rage of Trog") == "the unknown rage of Trog");
    {
        ScopedLangEn en;
        CHECK(god_wrath_display_name(canonical) == canonical);
    }
    monster avatar;
    avatar.type = MONS_GOD_WRATH_AVATAR;
    avatar.flags = MF_NAME_REPLACE;
    avatar.mname = canonical;
    monster_info info(&avatar, MILEV_NAME);
    CHECK(info.common_name(DESC_PLAIN) == expected);
    CHECK(avatar.mname == canonical);
    // An ordinary named creature does not inherit the avatar naming rule.
    avatar.type = MONS_ORC;
    monster_info ordinary(&avatar, MILEV_NAME);
    CHECK(ordinary.common_name(DESC_PLAIN) == canonical);
    const Note paralysis(NOTE_PARALYSIS, 25, 0, canonical);
    CHECK(paralysis.describe(false, false, true)
          == make_stringf(T_("Paralysed by %s for %.2g turns"), expected.c_str(), 2.5));
    CHECK(paralysis.name == canonical);
    CHECK(rng::current_generator().get_state() == rng_state);
    CHECK(rng::current_generator().get_count() == rng_count);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: all Ru offer branches localize without applying declined sacrifices",
                 "[zh-translation][divine-rereview][ru-offers]")
{
    init_properties();
    init_mut_index();
    init_sac_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.religion = GOD_RU;
    you.hp = you.hp_max = 100;
    you.base_stats.init(10);
    you.equipment.update();
    const auto before = you.mutation;
    you.props[PURITY_SAC_KEY].new_vector(SV_INT).push_back(MUT_WEAK);
    you.props[ESSENCE_SAC_KEY].new_vector(SV_INT).push_back(MUT_LOW_MAGIC);
    you.props[HEALTH_SAC_KEY].new_vector(SV_INT).push_back(MUT_FRAIL);
    auto& arcana = you.props[ARCANA_SAC_KEY].new_vector(SV_INT);
    arcana.push_back(MUT_NO_FIRE_MAGIC);
    arcana.push_back(MUT_NO_ICE_MAGIC);
    arcana.push_back(MUT_NO_AIR_MAGIC);
    const pair<ability_type, const char*> offers[] =
    {
        { ABIL_RU_SACRIFICE_PURITY, "corrupt yourself such that" },
        { ABIL_RU_SACRIFICE_ESSENCE, "corrupt yourself such that" },
        { ABIL_RU_SACRIFICE_HEALTH, "corrupt yourself such that" },
        { ABIL_RU_SACRIFICE_WORDS, "sacrifice your ability to read unless badly injured" },
        { ABIL_RU_SACRIFICE_DRINK, "sacrifice your ability to drink unless badly injured" },
        { ABIL_RU_SACRIFICE_STEALTH, "sacrifice your ability to go unnoticed" },
        { ABIL_RU_SACRIFICE_ARTIFICE, "sacrifice all use of magical tools" },
        { ABIL_RU_SACRIFICE_LOVE, "sacrifice your ability to be loved" },
        { ABIL_RU_SACRIFICE_COURAGE, "sacrifice your courage" },
        { ABIL_RU_SACRIFICE_ARCANA, "sacrifice all use of" },
        { ABIL_RU_SACRIFICE_NIMBLENESS, "sacrifice your Dodging skill" },
        { ABIL_RU_SACRIFICE_DURABILITY, "sacrifice your Armour skill" },
        { ABIL_RU_SACRIFICE_HAND, "sacrifice one of your %s" },
        { ABIL_RU_SACRIFICE_EXPERIENCE, "sacrifice your experiences" },
        { ABIL_RU_SACRIFICE_SKILL, "sacrifice your skill" },
        { ABIL_RU_SACRIFICE_EYE, "sacrifice an eye" },
        { ABIL_RU_SACRIFICE_RESISTANCE, "sacrifice your resistance to extreme temperatures" },
        { ABIL_RU_SACRIFICE_FORMS, "sacrifice your ability to change forms" },
    };
    divine_prompt_answer decline(false);
    for (const auto& offer : offers)
    {
        CAPTURE(offer.first, offer.second);
        you.sacrifice_piety[offer.first] = 10;
        string output;
        {
            msg::tee capture(output);
            REQUIRE_FALSE(ru_do_sacrifice(offer.first));
        }
        const string phrase = offer.first == ABIL_RU_SACRIFICE_HAND
            ? make_stringf(C_("Ru sacrifice offer", offer.second), you.hand_name(true).c_str())
            : string(C_("Ru sacrifice offer", offer.second));
        CHECK(output.find(phrase) != string::npos);
        CHECK(output.find(offer.second) == string::npos);
        for (int mutation = 0; mutation < NUM_MUTATIONS; ++mutation)
            CHECK(you.mutation[mutation] == before[mutation]);
        CHECK(you.hp == 100);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: actual Xom torment notes match the player-only or area branch",
                 "[zh-translation][divine-rereview][xom-torment]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list);
    const bool active = notes_are_active();
    activate_notes(true);
    unwinder restore_active([&]() { activate_notes(active); });
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    for (bool player_only : {false, true})
    {
        unwind_var<lang_t> lang(Options.language, language);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 100;
        you.base_stats.init(10);
        you.gift_timeout = 100;
        you.penance[GOD_XOM] = player_only ? 1 : 0;
        you.equipment.update();
        scoped_monspeak_world world;
        rng::subgenerator random(19, 0x4456494e45544f52ULL);
        const size_t before = note_list.size();
        xom_take_action(XOM_BAD_TORMENT, 50);
        REQUIRE(note_list.size() > before);
        const Note& note = note_list.back();
        REQUIRE(note.type == NOTE_XOM_EFFECT);
        // Upstream's tension rework stores the note in English; penance makes
        // the torment affect the whole area instead of only the player.
        const char* format = player_only
            ? "torment all (player (%d/%d hp)" : "torment (%d/%d hp)";
        const string expected = make_stringf(format, you.hp, you.hp_max);
        CHECK(note.name == expected);
        CHECK(note.describe(false, false, true) == string(T_("XOM: "))
              + make_stringf(T_(format), you.hp, you.hp_max));
        CHECK(you.hp < 100);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: actual Xom non-stasis time messages cover all three effects",
                 "[zh-translation][divine-rereview][xom-time]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list);
    const bool active = notes_are_active();
    activate_notes(true);
    unwinder restore_active([&]() { activate_notes(active); });
    const char* keys[] = {
        "You and everything else in sight speed up!",
        "You and everything else in sight slow down!",
        "You and everything else in sight suddenly stop moving!"
    };
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        unwind_var<lang_t> lang(Options.language, language);
        bool seen[] = { false, false, false };
        for (uint64_t seed = 1; seed < 64 && !(seen[0] && seen[1] && seen[2]); ++seed)
        {
            you = player();
            you.species = SP_HUMAN;
            you.hp = you.hp_max = 100;
            you.base_stats.init(10);
            you.gift_timeout = 100;
            you.equipment.update();
            scoped_monspeak_world world;
            rng::subgenerator random(seed, 0x4456494e4554494dULL);
            string output;
            {
                msg::tee tee(output);
                xom_take_action(XOM_BAD_TIME_CONTROL, 50);
            }
            int matches = 0;
            for (int i = 0; i < 3; ++i)
            {
                if (output.find(T_(keys[i])) == string::npos) continue;
                seen[i] = true;
                ++matches;
                if (language == lang_t::ZH)
                    CHECK(output.find(keys[i]) == string::npos);
            }
            REQUIRE(matches == 1);
        }
        REQUIRE(seen[0]);
        REQUIRE(seen[1]);
        REQUIRE(seen[2]);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "divine rereview: every ordinary and hyper enchantment uses a complete predicate",
                 "[zh-translation][divine-rereview][xom-predicates]")
{
    // Exact live producer domains: 8 ordinary and 15 hyper entries, with four
    // shared effects. This checks the finite interface rather than flag labels.
    const enchant_type ordinary[] = { ENCH_PETRIFYING, ENCH_PARALYSIS,
        ENCH_VITRIFIED, ENCH_SLOW, ENCH_HASTE, ENCH_MIGHT, ENCH_REGENERATION,
        ENCH_RESISTANCE };
    const enchant_type hyper[] = { ENCH_MIGHT, ENCH_SWIFT, ENCH_HASTE, ENCH_INVIS,
        ENCH_EMPOWERED_SPELLS, ENCH_DEFLECT_MISSILES, ENCH_RESISTANCE,
        ENCH_REGENERATION, ENCH_TOXIC_RADIANCE, ENCH_CHAOS_LACE, ENCH_WARDING,
        ENCH_DOUBLED_VIGOUR, ENCH_MIRROR_DAMAGE, ENCH_STRONG_WILLED,
        ENCH_PARADOX_TOUCHED };
    for (const auto effect : ordinary)
    {
        const string predicate = xom_enchantment_predicate(effect);
        CHECK(contains_non_ascii(predicate));
        CHECK(predicate.find('\n') == string::npos);
        ScopedLangEn en;
        CHECK_FALSE(contains_non_ascii(xom_enchantment_predicate(effect)));
    }
    for (const auto effect : hyper)
    {
        const string predicate = xom_enchantment_predicate(effect);
        CHECK(contains_non_ascii(predicate));
        CHECK(predicate.find('\n') == string::npos);
        ScopedLangEn en;
        CHECK_FALSE(contains_non_ascii(xom_enchantment_predicate(effect)));
    }
    init_monsters();
    init_properties();
    init_duration_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list);
    for (bool multiple : {false, true})
    {
        you = player();
        you.species = SP_HUMAN;
        you.experience_level = 20;
        you.hp = you.hp_max = 100;
        you.base_stats.init(10);
        you.gift_timeout = 100;
        you.equipment.update();
        scoped_monspeak_world world;
        monster* target = world.place(MONS_ORC);
        REQUIRE(target);
        if (multiple) target->base_attitude = ATT_FRIENDLY;
        string output;
        {
            rng::subgenerator random(11, 0x4456505245444943ULL);
            msg::tee tee(output);
            xom_take_action(multiple ? XOM_GOOD_HYPER_ENCHANT_MONSTER
                                     : XOM_GOOD_ENCHANT_MONSTER, 50);
        }
        int emitted = 0;
        if (multiple)
        {
            for (const auto effect : hyper)
                if (target->has_ench(effect))
                {
                    ++emitted;
                    CHECK(output.find(xom_enchantment_predicate(effect)) != string::npos);
                }
            CHECK(emitted > 1);
        }
        else
        {
            for (const auto effect : ordinary)
                if (target->has_ench(effect))
                {
                    ++emitted;
                    CHECK(output.find(xom_enchantment_predicate(effect)) != string::npos);
                }
            CHECK(emitted == 1);
        }
    }
}

TEST_CASE("divine rereview: real deck summaries use bare categories and locale separators",
          "[zh-translation][divine-rereview][deck-summary]")
{
    unwind_var<player> restore_player(you);
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    you = player();
    you.props[NEMELEX_STACK_KEY].new_vector(SV_INT);
    const deck_type types[] = { DECK_OF_ESCAPE, DECK_OF_DESTRUCTION, DECK_OF_SUMMONING };
    const char* names[] = { "escape", "destruction", "summoning" };
    CHECK(deck_name(DECK_STACK) == "stacked deck");
    for (int i = 0; i < 3; ++i)
        CHECK(deck_name(types[i]) == "deck of " + string(names[i]));
    for (int count : {1, 2, 3})
    {
        reset_cards();
        for (int i = 0; i < count; ++i)
        {
            const string canonical_key = "deck of " + string(names[i]);
            you.props[canonical_key] = i + 1;
            CHECK(deck_cards(types[i]) == i + 1);
        }
        const string summary = deck_summary();
        for (int i = 0; i < count; ++i)
            CHECK(you.props["deck of " + string(names[i])].get_int() == i + 1);
        CHECK(summary.find('\n') == string::npos);
        CHECK(summary.find("deck of") == string::npos);
        for (int i = 0; i < count; ++i)
        {
            CHECK(summary.find(make_stringf(i == 0 ? T_("%d %s card")
                                                  : T_("%d %s cards"), i + 1, T_(names[i]))) != string::npos);
        }
        if (language == lang_t::EN && count == 3)
            CHECK(summary == "1 escape card, 2 destruction cards and 3 summoning cards");
    }
    // The actual gift producer must still read the same canonical properties;
    // saturating every deck forces its display-only sufficiency branch.
    you.religion = GOD_NEMELEX_XOBEH;
    for (int i = 0; i < 3; ++i)
        you.props["deck of " + string(names[i])] = 999;
    rng::subgenerator random(1, 0x4456494e45444543ULL);
    string output;
    {
        msg::tee messages(output);
        CHECK_FALSE(gift_cards());
    }
    CHECK_FALSE(output.empty());
    bool displayed_category = false;
    for (int i = 0; i < 3; ++i)
    {
        CHECK(you.props["deck of " + string(names[i])].get_int() == 999);
        displayed_category |= output.find(T_(names[i])) != string::npos;
        if (language == lang_t::ZH)
            CHECK(output.find(names[i]) == string::npos);
    }
    CHECK(displayed_category);
}

TEST_CASE("Tier A status lights localize before adding countdowns",
          "[zh-translation][tier-a][status][topbar-status]")
{
#if defined(UNIX) && !defined(__ANDROID__)
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&] { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
#endif
    init_properties();
    init_duration_index();
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    you = player();
    you.species = SP_HUMAN;
    you.where_are_you = BRANCH_DUNGEON;
    scoped_monspeak_world world;
    monster* paragon = world.place(MONS_PLATINUM_PARAGON);
    REQUIRE(paragon);
    paragon->summoner = you.mid;
    paragon->mark_summoned(SPELL_PLATINUM_PARAGON, 0, false, false);

    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    const auto check_light = [zh](int status, const char* key,
                                  const char* en, const char* translated)
    {
        status_info info;
        REQUIRE(fill_status_info(status, info));
        CAPTURE(status, key);
        CHECK(info.db_key == key);
        CHECK(info.light_text == (zh ? translated : en));
        CHECK(status_light_text(status, false).tostring() == (zh ? translated : en));
        CHECK(status_light_text(status, true).tostring() == (zh ? translated : en));
        return info;
    };

    you.duration[DUR_STICKY_FLAME] = 10;
    you.props[STICKY_FLAME_POWER_KEY] = 7;
    // A previous fallback-enabled lookup must not populate the exact lookup.
    CHECK(string(i18n_source_lookup("topbar status", "Fire"))
          == (zh ? "火焰" : "Fire"));
    check_light(DUR_STICKY_FLAME, "Fire", "Fire", "着火");
    you.props[STICKY_FLAME_POWER_KEY] = 8;
    check_light(DUR_STICKY_FLAME, "Fire+", "Fire+", "着火+");
    you.props[STICKY_FLAME_POWER_KEY] = 13;
    check_light(DUR_STICKY_FLAME, "Fire++", "Fire++", "着火++");

    you.duration[DUR_GROWING_DESTRUCTION] = 100;
    you.props[MAKHLEB_ATROCITY_STACKS_KEY] = 1;
    check_light(DUR_GROWING_DESTRUCTION, "Destr", "Destr", "毁灭");
    you.props[MAKHLEB_ATROCITY_STACKS_KEY] = 2;
    check_light(DUR_GROWING_DESTRUCTION, "Destr", "Destr+", "毁灭+");
    you.props[MAKHLEB_ATROCITY_STACKS_KEY] = 3;
    check_light(DUR_GROWING_DESTRUCTION, "Destr", "Destr++", "毁灭++");

    you.duration[DUR_HASTE] = 100;
    const auto fast = check_light(STATUS_SPEED, "Fast", "Fast", "加速");
    CHECK(fast.short_db_key == "hasted");
    CHECK(fast.short_text == (zh ? "加速中" : "hasted"));
    you.duration[DUR_HASTE] = 10;
    const auto expiring = check_light(STATUS_SPEED, "Fast", "Fast", "加速");
    CHECK(expiring.is_expiring);
    CHECK(expiring.short_db_key == "hasted (expiring)");
    CHECK(expiring.short_text == string(zh ? "加速中" : "hasted") + T_(" (expiring)"));

    you.attribute[ATTR_HELD] = 1;
    const auto held = check_light(STATUS_NET, "Held", "Held", "受困");
    CHECK(held.short_db_key == "held");
    CHECK(held.short_text == (zh ? "受困" : "held"));
    CHECK(held.long_text == (zh ? "你被蛛网缠住了。" : "You are stuck in a web."));

    you.duration[DUR_PARAGON_ACTIVE] = 10;
    check_light(DUR_PARAGON_ACTIVE, "Protected", "Protected", "防护");

    you.duration[DUR_PRIMORDIAL_NIGHTFALL] = 100;
    CHECK(status_light_text(DUR_PRIMORDIAL_NIGHTFALL, false).tostring()
          == (zh ? "原初夜幕" : "Nightfall"));
    const auto nightfall = status_light_text(DUR_PRIMORDIAL_NIGHTFALL, true);
    CHECK(nightfall.tostring() == (zh ? "夜幕" : "Nightfall"));
    CHECK(nightfall.width() == (zh ? 4 : 9));

    you.attribute[ATTR_CHANNEL_DURATION] = 3;
    you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_FLAME_WAVE;
    check_light(STATUS_CHANNELLING_SPELL, "Wave", "Wave++", "火焰波++");
    CHECK(string(i18n_source_lookup("topbar status", "Wave"))
          == (zh ? "波" : "Wave"));
    you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_SEARING_RAY;
    check_light(STATUS_CHANNELLING_SPELL, "Ray", "Ray++", "射线++");
    you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_CLOCKWORK_BEE;
    check_light(STATUS_CHANNELLING_SPELL, "Winding", "Winding..", "上弦..");

    you.duration[DUR_FORTRESS_BLAST_TIMER] = 20;
    const auto blast = check_light(DUR_FORTRESS_BLAST_TIMER, "Blast", "Blast..", "冲击..");
    CHECK(blast.short_db_key == "fortress blast");
    CHECK(blast.short_text == (zh ? "堡垒冲击" : "fortress blast"));
    CHECK(blast.long_text == (zh ? "正在准备堡垒冲击。" : "Preparing a Fortress Blast."));

    you.spells[0] = SPELL_GRAVE_CLAW;
    you.props[GRAVE_CLAW_CHARGES_KEY] = 0;
    check_light(STATUS_GRAVE_CLAW_UNAVAILABLE, "-GClaw", "-GClaw", "-墓爪");

    set_turns_until_zot(80);
    const auto zot = check_light(STATUS_ZOT, "Zot", "Zot (80)", "佐特（80）");
    CHECK(zot.short_db_key == "bezotted");
    CHECK(zot.short_text == (zh ? "佐特逼近" : "bezotted"));
}

TEST_CASE("Issue 237 simultaneous speed effects retain display and identity",
          "[zh-translation][issue237]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.duration[DUR_SLOW] = 100;
    you.duration[DUR_HASTE] = 100;
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
    status_info info;
    REQUIRE(fill_status_info(STATUS_SPEED, info));
    CHECK(info.db_key == "Fast+Slow");
    CHECK(info.light_text == (language == lang_t::ZH ? "加速+减速" : "Fast+Slow"));
#if defined(UNIX) && !defined(__ANDROID__)
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&] { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
#endif
    CHECK(status_light_text(STATUS_SPEED, false).tostring()
          == (language == lang_t::ZH ? "加速+减速" : "Fast+Slow"));
    CHECK(status_light_text(STATUS_SPEED, true).tostring()
          == (language == lang_t::ZH ? "速缓" : "Fast+Slow"));
}

TEST_CASE("Lua unarmed ego names are canonical in both display languages",
          "[zh-translation][tier-a][lua-unarmed-ego]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture display(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<transformation> restore_form(you.form);
    const struct
    {
        transformation form;
        const char* full;
        const char* terse;
    } cases[] = {
        {transformation::jelly, "acid", "acid"},
        {transformation::storm, "electrocution", "elec"},
        {transformation::none, nullptr, nullptr},
    };
    lua_State* ls = clua.state();
    for (const auto& entry : cases)
    {
        you.form = entry.form;
        CAPTURE(language, entry.form);
        lua_stack_cleaner restore_stack(ls);
        REQUIRE(clua.execstring("return you.unarmed_ego(), you.unarmed_ego(true), "
                                "you.unarmed_ego(false)", "unarmed-ego", 3) == 0);
        const char* expected[] = {entry.full, entry.terse, entry.full};
        for (int i = 0; i < 3; ++i)
        {
            const int index = i - 3;
            if (expected[i])
            {
                REQUIRE(lua_type(ls, index) == LUA_TSTRING);
                CHECK(string(lua_tostring(ls, index)) == expected[i]);
            }
            else
                CHECK(lua_isnil(ls, index));
        }
    }
}

TEST_CASE("Issue 237 compact item properties preserve resistance levels",
          "[zh-translation][issue237]")
{
    init_properties();
    item_def item;
    item.base_type = OBJ_ARMOUR;
    item.sub_type = ARM_ROBE;
    item.quantity = 1;
    item.rnd = 1;
    item.pos = coord_def(-1, -1);
    REQUIRE(make_item_randart(item, true));
    for (int prop = 0; prop < ART_PROPERTIES; ++prop)
        artefact_set_property(item, static_cast<artefact_prop_type>(prop), 0);
    artefact_set_property(item, ARTP_NEGATIVE_ENERGY, 2);
    item.flags |= ISFLAG_IDENTIFIED;
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    CHECK(artefact_inscription(item) == (zh ? "负能抗++" : "rN++"));
    CHECK(string(jewellery_effect_name(RING_PROTECTION, true))
          == (zh ? "护甲" : "AC"));
    CHECK(string(jewellery_effect_name(RING_EVASION, true))
          == (zh ? "闪避" : "EV"));
    item.flags &= ~ISFLAG_ARTEFACT_MASK;
    item.special = SPARM_POSITIVE_ENERGY;
    CHECK(string(armour_ego_name(item, true)) == (zh ? "负能抗+" : "rN+"));
}

TEST_CASE("playtest: contamination display localizes at the sink and keeps English status keys",
          "[zh-translation][playtest-fixes][contamination][status]")
{
    init_duration_index();
    init_zap_index();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);

    const char *const verbose_keys[] = {
        "You are lightly contaminated with residual magic.",
        "You are dangerously contaminated with residual magic.",
        "You are extremely contaminated with residual magic.",
        "You are completely saturated with residual magic!",
    };
    const char *const terse_keys[] = {
        "lightly contaminated",
        "dangerously contaminated",
        "extremely contaminated",
        "completely saturated",
    };

    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const bool zh = language == lang_t::ZH;
        you = player();
        you.species = SP_HUMAN;
        you.experience_level = 12;
        set<string> seen_verbose;
        set<string> seen_terse;

        for (int level = 0; level < 4; ++level)
        {
            // 0..3 map to the four documented contamination tiers; keep the
            // production thresholds and the 3000 cap untouched.
            you.magic_contamination = level == 0 ? 500 : level * 1000;
            CAPTURE(language, level, you.magic_contamination);

            const int damage = contam_max_damage();
            const string verbose_plain = describe_contamination(true, false);
            const string terse_plain = describe_contamination(false, false);
            const string verbose = describe_contamination(true, true);
            const string terse = describe_contamination(false, true);

            CHECK(verbose_plain == T_(verbose_keys[level]));
            CHECK(terse_plain == T_(terse_keys[level]));
            if (zh)
            {
                CHECK(verbose_plain != verbose_keys[level]);
                CHECK(terse_plain != terse_keys[level]);
            }
            else
            {
                CHECK(verbose_plain == verbose_keys[level]);
                CHECK(terse_plain == terse_keys[level]);
            }
            // Levels stay distinguishable and severity is not collapsed.
            CHECK(seen_verbose.insert(verbose_plain).second);
            CHECK(seen_terse.insert(terse_plain).second);

            // The maximum-damage suffix is unchanged and keeps its number.
            if (level > 0)
            {
                REQUIRE(damage > 0);
                CHECK(verbose == make_stringf(T_("%s (up to %d damage)"),
                                              verbose_plain.c_str(), damage));
                CHECK(terse == make_stringf(T_("%s (up to %d damage)"),
                                            terse_plain.c_str(), damage));
            }
            else
            {
                CHECK(damage == 0);
                CHECK(verbose == verbose_plain);
                CHECK(terse == terse_plain);
            }

            // Owned display copies survive a cache clear; no borrowed T_()
            // pointer may be retained across i18n_cache_clear().
            const string verbose_before = verbose;
            const string terse_before = terse;
            i18n_cache_clear();
            CHECK(verbose == verbose_before);
            CHECK(terse == terse_before);
            CHECK(describe_contamination(true, true) == verbose_before);
            CHECK(describe_contamination(false, true) == terse_before);

            if (level == 0)
                continue;

            // The @: status identity stays English and the light/db keys stay
            // canonical, while the descriptions follow the display language.
            status_info info;
            REQUIRE(fill_status_info(STATUS_CONTAMINATION, info));
            CAPTURE(info.db_key, info.short_db_key, info.light_text,
                    info.short_text, info.long_text);
            CHECK(info.db_key == "Contam");
            CHECK(info.light_text == T_("Contam"));
            CHECK(info.short_text == terse_before);
            CHECK(info.long_text == verbose_before);
            string english_terse;
            {
                ScopedLangEn english;
                english_terse = describe_contamination(false);
            }
            CHECK(info.short_db_key == english_terse);
            CHECK(info.short_db_key == make_stringf("%s (up to %d damage)",
                                                    terse_keys[level], damage));
            if (zh)
                CHECK(info.short_db_key != info.short_text);
            else
                CHECK(info.short_db_key == info.short_text);
        }

        // No contamination: no status text and no bare English frame.
        you.magic_contamination = 0;
        CHECK(describe_contamination() == "");
        CHECK(describe_contamination(false) == "");
    }

    // The safe-level recovery message is translated at the emission sink.
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.magic_contamination = 1000;
        REQUIRE(player_harmful_contamination());
        string observed;
        {
            msgwin_temporary_mode temporary;
            unwinder clear_messages([]() { msgwin_clear_temporary(); });
            contaminate_player(-500, false, true);
            observed = get_last_messages(4, true);
        }
        CAPTURE(language, observed);
        CHECK(you.magic_contamination == 500);
        CHECK_FALSE(player_harmful_contamination());
        const char *faded = "Your magical contamination has faded to a safe level.";
        CHECK(observed.find(T_(faded)) != string::npos);
        if (language == lang_t::ZH)
            CHECK(observed.find(faded) == string::npos);
        else
            CHECK(observed.find(faded) != string::npos);
    }
}

TEST_CASE("playtest: Maxwell's coupling charge light keeps raw frames and translates at the sink",
          "[zh-translation][playtest-fixes][status][charge]")
{
    init_duration_index();
    unwind_var<player> restore_player(you);
    const char *const frames[] = { "Charge-", "Charge/", "Charge|", "Charge\\" };
    // English status.txt details, fetched under an EN layer for comparison.
    string english_detail[4];
    {
        EnTranslationFixture english;
        for (int i = 0; i < 4; ++i)
        {
            english_detail[i] = getLongDescription(string(frames[i]) + " status");
            // status_light_description() trims the trailing newline itself.
            trim_string_right(english_detail[i]);
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        CAPTURE(i, frames[i], english_detail[i]);
        REQUIRE_FALSE(english_detail[i].empty());
        REQUIRE(english_detail[i].find("channelling electrical charge")
                != string::npos);
    }

    for (lang_t language : {lang_t::EN, lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const bool zh = language == lang_t::ZH;
        you = player();
        you.species = SP_HUMAN;
        you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_MAXWELLS_COUPLING;
        you.attribute[ATTR_CHANNEL_DURATION] = 5;

        // One full rotation: the frame cycle mechanism must keep all four raw
        // frames, with their symbols, in the same order-independent set.
        set<string> seen;
        for (int step = 0; step < 8; ++step)
        {
            status_info info;
            REQUIRE(fill_status_info(STATUS_CHANNELLING_SPELL, info));
            CAPTURE(language, step, info.light_text, info.db_key,
                    info.long_text);
            CHECK(info.light_colour == LIGHTCYAN);
            // The canonical key is always one raw English frame with its
            // trailing symbol, never localized text.
            int frame = -1;
            for (int i = 0; i < 4; ++i)
                if (info.db_key == frames[i])
                    frame = i;
            REQUIRE(frame >= 0);
            CHECK(info.db_key.back() == string(frames[frame]).back());
            seen.insert(info.db_key);
            if (step < 4)
                CHECK(seen.size() == static_cast<size_t>(step) + 1);

            // Each frame uses its raw key for both lookups.
            CHECK(info.light_text == C_("status", info.db_key.c_str()));
            CHECK(info.light_text.back() == info.db_key.back());
            if (zh)
            {
                CHECK(info.light_text != info.db_key);
                CHECK(info.light_text.rfind("蓄电", 0) == 0);
            }
            else
                CHECK(info.light_text == info.db_key);

            // The detail line resolves through the canonical key, so Chinese
            // mode hits the translated status.txt body instead of falling back.
            const string detail = status_light_description(info);
            string raw_detail = getLongDescription(info.db_key + " status");
            trim_string_right(raw_detail);
            CAPTURE(detail, raw_detail);
            CHECK(detail == raw_detail);
            CHECK(detail != T_("No description found"));
            CHECK(detail.find("<Charge- status>") == string::npos);
            if (zh)
                CHECK(detail != english_detail[frame]);
            else
                CHECK(detail == english_detail[frame]);

            // The mechanism itself is untouched.
            CHECK(you.attribute[ATTR_CHANNELLED_SPELL] == SPELL_MAXWELLS_COUPLING);
            CHECK(you.attribute[ATTR_CHANNEL_DURATION] == 5);
        }
        CHECK(seen.size() == 4);
        for (const char *frame : frames)
            CHECK(seen.count(frame) == 1);
    }
}

TEST_CASE("status identities remain English across display languages",
          "[zh-translation][status][status-identities]")
{
    init_duration_index();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> restore_game(crawl_state.type, GAME_TYPE_NORMAL);
    struct status_case
    {
        int status;
        std::function<void()> setup;
        const char *prefix;
    };
    const status_case cases[] = {
        {STATUS_BACKLIT, [] { you.duration[DUR_CORONA] = 100; }, "glowing"},
        {STATUS_NO_POTIONS, [] { you.duration[DUR_NO_POTIONS] = 100; }, "unable to drink"},
        {STATUS_MANUAL, [] { you.skill_manual_points[SK_CONJURATIONS] = 100; }, "studying "},
        {STATUS_MANUAL, [] {
            you.skill_manual_points[SK_CONJURATIONS] = 100;
            you.skill_manual_points[SK_FIRE_MAGIC] = 100;
        }, "studying 2 skills"},
        {STATUS_DRAINED, [] { you.hp_max_adj_temp = -30; }, ""},
        {DUR_FORTRESS_BLAST_TIMER, [] { you.duration[DUR_FORTRESS_BLAST_TIMER] = 20; }, "fortress blast"},
        {DUR_VAPOURISE, [] {
            you.duration[DUR_VAPOURISE] = 100;
            you.props[MISTMANE_VAPOUR_KEY] = int(POT_MIGHT);
        }, "vapourise ("},
        {DUR_POISONING, [] { you.duration[DUR_POISONING] = 100; }, ""},
        {DUR_TRANSFORMATION, [] {
            you.form = transformation::tree;
            you.duration[DUR_TRANSFORMATION] = 1;
        }, "tree-form (expiring)"},
        // Existing canonical defaults must stay unchanged when a producer
        // overrides its displayed description.
        {DUR_CORROSION, [] { you.duration[DUR_CORROSION] = 100; }, "corroded"},
        {DUR_INDOMITABLE, [] { you.duration[DUR_INDOMITABLE] = 300; }, "indomitable (3)"},
    };
    for (const auto &entry : cases)
    {
        you = player();
        you.species = SP_HUMAN;
        you.experience_level = 12;
        you.hp = 30;
        you.hp_max = 40;
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        entry.setup();
        status_info english;
        {
            EnTranslationFixture language;
            REQUIRE(fill_status_info(entry.status, english));
            REQUIRE_FALSE(english.short_db_key.empty());
            CHECK(english.short_db_key.find(entry.prefix) == 0);
        }
        for (lang_t language : {lang_t::ZH, lang_t::EN, lang_t::ZH})
        {
            TranslationFixture display(language, language == lang_t::ZH ? "zh" : nullptr);
            status_info info;
            REQUIRE(fill_status_info(entry.status, info));
            CAPTURE(entry.status, language, info.short_db_key, info.short_text);
            CHECK(info.short_db_key == english.short_db_key);
            CHECK(info.db_key == english.db_key);
            if (language == lang_t::ZH)
                CHECK(info.short_text != english.short_text);
            else
                CHECK(info.short_text == english.short_text);
            const string saved_display = info.short_text;
            i18n_cache_clear();
            status_info rebuilt;
            REQUIRE(fill_status_info(entry.status, rebuilt));
            CHECK(rebuilt.short_db_key == english.short_db_key);
            CHECK(rebuilt.short_text == saved_display);
        }
    }
}

TEST_CASE("Lua status lookup accepts the English key in Chinese display mode",
          "[zh-translation][status][status-identities]")
{
    init_duration_index();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> restore_game(crawl_state.type, GAME_TYPE_NORMAL);
    you = player();
    you.species = SP_HUMAN;
    you.experience_level = 12;
    you.hp = 30;
    you.hp_max = 40;
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    you.duration[DUR_CORONA] = 100;
    for (lang_t language : {lang_t::ZH, lang_t::EN, lang_t::ZH})
    {
        TranslationFixture display(language, language == lang_t::ZH ? "zh" : nullptr);
        lua_State *ls = clua.state();
        lua_stack_cleaner restore_stack(ls);
        REQUIRE(clua.execstring("return you.status('glowing')",
                               "status-identity-language", 1) == 0);
        REQUIRE(lua_isboolean(ls, -1));
        CHECK(lua_toboolean(ls, -1));
        i18n_cache_clear();
    }
}

TEST_CASE("elemental text colours preserve complete UTF-8 characters",
          "[zh-translation][quicksilver-colour][colour]")
{
    if (str_to_colour("magic", -1, false, true) != ETC_MAGIC)
        init_element_colours();
    const uint64_t parent_state = rng::current_generator().get_state();
    const uint64_t parent_count = rng::current_generator().get_count();
    const colour_t colours[] = {ETC_MAGIC, ETC_FIRE, ETC_ORB_GLOW, RED, BLACK};
    for (const colour_t colour : colours)
        for (const string text : {"(3d20)", "（3d20）", "水银", "A水银🧪z", "𠀀", ""})
        {
            CAPTURE(colour, text);
            const string coloured = colourize_str(text, colour);
            CHECK_FALSE(rule_garbled_utf8(coloured));
            CHECK(formatted_string::parse_string(coloured).tostring() == text);
        }
    // Preserve the existing ASCII palette order and the ordinary-colour path.
    CHECK(colourize_str("Ab3", ETC_MAGIC)
          == "<lightmagenta>A</lightmagenta><lightblue>b</lightblue><magenta>3</magenta>");
    CHECK(colourize_str("（3d20）", RED) == "<red>（3d20）</red>");
    CHECK(colourize_str("A", BLACK) == "<darkgrey>A</darkgrey>");
    // Elemental colours are hashes/palettes, not draws from gameplay RNG.
    CHECK(rng::current_generator().get_state() == parent_state);
    CHECK(rng::current_generator().get_count() == parent_count);
}

TEST_CASE("quicksilver monster spell descriptions preserve localized effects",
          "[zh-translation][quicksilver-colour][monster-spells]")
{
    if (str_to_colour("magic", -1, false, true) != ETC_MAGIC)
        init_element_colours();
    init_properties();
    init_monsters();
    init_zap_index();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.hp = you.hp_max = 100;
    rng::subgenerator random(0x515549434bULL, 0x53494c564552ULL);
    for (const monster_type type : {MONS_QUICKSILVER_ELEMENTAL, MONS_QUICKSILVER_DRAGON})
    {
        scoped_monspeak_world world;
        monster* source = world.place(type);
        REQUIRE(source);
        define_monster(*source);
        const monster_info info(source);
        REQUIRE(info.has_spells());
        const string effect = spell_effect_string(SPELL_QUICKSILVER_BOLT, &info);
        REQUIRE_FALSE(effect.empty());
        formatted_string description;
        describe_spellset(monster_spellset(info), nullptr, description, &info);
        const string markup = description.to_colour_string();
        CAPTURE(language, type, effect, markup);
        CHECK_FALSE(rule_garbled_utf8(markup));
        CHECK(description.tostring().find(effect) != string::npos);
        CHECK(description.tostring().find(spell_title(SPELL_QUICKSILVER_BOLT)) != string::npos);
    }
}

TEST_CASE("upheaval beam hits translate names while preserving raw identities",
          "[zh-translation][playtest-fixes][upheaval-names]")
{
    init_properties();
    init_monsters();
    init_zap_index();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 1000;
    scoped_monspeak_world world;
    monster* source = world.place(MONS_SALAMANDER_TYRANT);
    REQUIRE(source);
    no_notes suppress_notes;
    rng::subgenerator random(0x555048454156ULL, 0x414c4e414d45ULL);
    const pair<const char*, beam_type> cases[] = {
        {"blast of magma", BEAM_LAVA}, {"blast of ice", BEAM_ICE},
        {"cutting wind", BEAM_AIR}, {"blast of rubble", BEAM_FRAG},
    };
    for (const auto& test : cases)
    {
        bolt beam;
        beam.name = test.first;
        beam.flavour = beam.real_flavour = test.second;
        beam.thrower = KILL_MON_MISSILE;
        beam.source_id = source->mid;
        // Upheaval fires a local beam at each affected square.
        beam.source = beam.target = you.pos();
        beam.hit = AUTOMATIC_HIT;
        beam.damage = dice_def(1, 1);
        if (test.second == BEAM_LAVA)
            beam.hit_verb = "engulfs";
        msg::tee messages;
        beam.fire();
        const string output = messages.get_store();
        const string display = T_(test.first);
        CAPTURE(language, beam.name, output);
        CHECK(beam.msg_generated);
        CHECK(output.find(display) != string::npos);
        CHECK(beam.name == test.first);
        CHECK(beam.origin_spell == SPELL_NO_SPELL);
        if (language == lang_t::ZH)
        {
            CHECK(display != test.first);
            CHECK(output.find(test.first) == string::npos);
        }
    }
}


TEST_CASE("zh: monster beam hit verbs are localized",
          "[zh-translation][beam-hit-verb][creeping-frost]")
{
    init_properties();
    init_monsters();
    init_zap_index();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    CHECK(string(T_("grips")) == (zh ? "攫住" : "grips"));
    CHECK(string(T_("grasp")) == (zh ? "攫住" : "grasp"));
    CHECK(string(T_("batters")) == (zh ? "砸中" : "batters"));
    CHECK(string(T_("slices through")) == (zh ? "贯穿" : "slices through"));

    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 1000;
    scoped_monspeak_world world;
    monster* source = world.place(MONS_SALAMANDER_TYRANT);
    REQUIRE(source);
    no_notes suppress_notes;

    // Mirrors _setup_creeping_frost(): the displayed beam name comes from
    // the spell title, while hit_verb is the raw English verb.
    bolt beam;
    beam.name = "frost";
    beam.origin_spell = SPELL_CREEPING_FROST;
    beam.flavour = beam.real_flavour = BEAM_COLD;
    beam.thrower = KILL_MON_MISSILE;
    beam.source_id = source->mid;
    beam.source = beam.target = you.pos();
    beam.hit = AUTOMATIC_HIT;
    beam.damage = dice_def(1, 1);
    beam.hit_verb = "grips";
    msg::tee messages;
    beam.fire();
    const string output = messages.get_store();
    CAPTURE(language, output);
    if (zh)
    {
        CHECK(output.find("蔓延冰霜攫住了你") != string::npos);
        CHECK(output.find("grips") == string::npos);
    }
    else
        CHECK(output.find("frost grips you") != string::npos);
}

TEST_CASE("zh: dynamic verbs are localized without shadowing spell names",
          "[zh-translation][verb]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language,
                                   language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    // Verb contexts avoid the capitalized spell/ability keys.
    CHECK(string(C_("verb", "freeze")) == (zh ? "冻住" : "freeze"));
    CHECK(string(C_("verb", "envenom")) == (zh ? "毒害" : "envenom"));
    CHECK(string(C_("verb", "shock")) == (zh ? "电击" : "shock"));
    CHECK(string(C_("verb", "constrict")) == (zh ? "缠住" : "constrict"));
    CHECK(string(C_("attack verb", "touch")) == (zh ? "触碰" : "touch"));
    CHECK(string(C_("attack verb", "constrict"))
          == (zh ? "缠住" : "constrict"));

    // The capitalized spell, ability and property names stay distinct.
    CHECK(string(T_("Touch")) == (zh ? "接触" : "Touch"));
    CHECK(string(T_("Constrict")) == (zh ? "束缚" : "Constrict"));
    CHECK(string(T_("Envenom")) == (zh ? "淬毒" : "Envenom"));
    CHECK(string(T_("Freeze")) == (zh ? "冰冻" : "Freeze"));
    CHECK(string(T_("Shock")) == (zh ? "电击" : "Shock"));
    CHECK(string(T_("Jump")) == (zh ? "跳跃" : "Jump"));

    // Constriction escape verbs use their own context, avoiding the
    // capitalized ability key for "Jump".
    CHECK(string(C_("escape verb", "slip")) == (zh ? "滑脱" : "slip"));
    CHECK(string(C_("escape verb", "burst")) == (zh ? "猛然" : "burst"));
    CHECK(string(C_("escape verb", "dance")) == (zh ? "舞动" : "dance"));
    CHECK(string(C_("escape verb", "jump")) == (zh ? "跃起" : "jump"));

    // Monster attack verbs use the contextual keys.
    CHECK(mon_attack_name(AT_TOUCH) == (zh ? "触碰" : "touch"));
    CHECK(mon_attack_name(AT_CONSTRICT) == (zh ? "缠住" : "constrict"));

    // verb_for_display exercises the same production lookup.
    monster mons;
    mons.type = MONS_ORC;
    CHECK(mons.verb_for_display(NC_("verb", "freeze"), "verb")
          == (zh ? "冻住" : "freezes"));
    CHECK(mons.verb_for_display(NC_("verb", "envenom"), "verb")
          == (zh ? "毒害" : "envenoms"));
    CHECK(mons.verb_for_display(NC_("verb", "shock"), "verb")
          == (zh ? "电击" : "shocks"));
    CHECK(mons.verb_for_display(NC_("verb", "constrict"), "verb")
          == (zh ? "缠住" : "constricts"));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: bad-target prompts localize the action phrase",
                 "[zh-translation][targeting]")
{
    CHECK(string(T_("Cast it anyway?")) == "仍要施放吗？");
    CHECK(string(T_("Attack anyway?")) == "仍要攻击吗？");
    CHECK(string(T_("The arc blade's discharge")) == "电弧之刃的放电");
    CHECK(string(T_("Detonate Monarch Bomb")) == "引爆君主炸弹");
    CHECK(string(T_("Static Discharge")) == "静电释放");

    const string prompt = make_stringf(T_("%s might hit %s%s.%s %s"),
                                       T_("Static Discharge"),
                                       "兽人", "", "",
                                       T_("Cast it anyway?"));
    CHECK(prompt.find("静电释放可能击中兽人") != string::npos);
    CHECK(prompt.find("仍要施放吗？") != string::npos);
    CHECK(prompt.find("Cast it anyway?") == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: eldritch tentacle portal return messages are localized",
                 "[zh-translation][tentacle][portal]")
{
    CHECK(string(T_("The tentacle is hauled back through the portal!"))
          == "触手被拖回了传送门！");
    CHECK(string(T_("With a roar, the tentacle is hauled back through the portal!"))
          == "伴随着一声咆哮，触手被拖回了传送门！");
}

// The existing stream registry has no public initialized-state accessor.
// Inspect it only here so this fixture never duplicates or destroys streams
// already owned by its caller; no production API is added.
namespace msg
{
extern vector<ostream*> stream_ptrs;
}

TEST_CASE("saved artefact line breaks stay inside one coloured floor message",
          "[zh-translation][artefact][artefact-name-newline]")
{
    const bool owns_streams = msg::stream_ptrs.empty();
    if (owns_streams)
        msg::initialise_mpr_streams();
    unwinder restore_streams([owns_streams]() {
        if (owns_streams)
            msg::deinitialise_mpr_streams();
    });
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    scoped_monspeak_world world;
    unwind_var<map_cell> restore_cell(env.map_knowledge(you.pos()));
    env.map_knowledge(you.pos()).set_feature(DNGN_FLOOR);
    unwind_var<int> restore_grid(env.igrid(you.pos()), NON_ITEM);
    int slot = NON_ITEM;
    for (int i = 0; i < MAX_ITEMS; ++i)
        if (!env.item[i].defined())
        {
            slot = i;
            break;
        }
    REQUIRE(slot != NON_ITEM);
    unwind_var<item_def> restore_item(env.item[slot]);
    item_def& item = env.item[slot];
    item.clear();
    item.base_type = OBJ_ARMOUR;
    item.sub_type = ARM_ROBE;
    item.quantity = 1;
    item.flags = ISFLAG_IDENTIFIED;
    rng::subgenerator random(0x4e414d454c494e45ULL, 0x464c4f4f52ULL);
    REQUIRE(make_item_randart(item, true));
    item.pos = you.pos();
    item.link = NON_ITEM;
    env.igrid(you.pos()) = slot;
    unwind_var<vector<colour_mapping>> restore_colours(
        Options.menu_colour_mappings, {colour_mapping("white:.*")});

    // Simulate the already-stored name: no random name needs regenerating.
    for (const string line_break : {"\n", "\r", "\r\n", ""})
    {
        const string first = language == lang_t::ZH ? "干净的毛皮匠" : "Clean Furrier";
        const string second = language == lang_t::ZH ? "王子" : "Prince";
        const string raw_name = first + line_break + second;
        set_artefact_name(item, raw_name);
        const string raw_full_name = item.name(DESC_A);
        const string expected_name = line_break.empty() ? raw_full_name
            : replace_all(raw_full_name, line_break, " ");
        const string coloured = menu_colour_item_name(item, DESC_A);
        CAPTURE(language, line_break, raw_full_name, coloured);
        CHECK(coloured == "<white>" + expected_name + "</white>");
        CHECK(formatted_string::parse_string(coloured).tostring() == expected_name);
        CHECK(coloured.find('\n') == string::npos);
        CHECK(coloured.find('\r') == string::npos);

        // Flush the caller's pending message before serializing its history.
        const string history_before = get_last_messages(NUM_STORED_MESSAGES, true);
        vector<unsigned char> saved_history;
        writer history_output(&saved_history);
        save_messages(history_output);
        {
            unwinder restore_history([&saved_history]() {
                clear_message_store();
                reader history_input(saved_history);
                history_input.setMinorVersion(TAG_MINOR_VERSION);
                load_messages(history_input);
            });
            clear_message_store();
            string observed;
            channel_capturing_tee messages(observed);
            item_check();
            CHECK(messages.appends == 1);
            CHECK(messages.channel == MSGCH_FLOOR_ITEMS);
            const string captured = messages.get_store();
            CHECK(captured.find(coloured) != string::npos);
            CHECK(std::count(captured.begin(), captured.end(), '\n') == 1);
            const string rendered = get_last_messages(1, false);
            CHECK(rendered.find(expected_name) != string::npos);
            CHECK(rendered.find("</white>") == string::npos);
        }
        CHECK(get_last_messages(NUM_STORED_MESSAGES, true) == history_before);
        CHECK(item.props[ARTEFACT_NAME_KEY].get_string() == raw_name);
        CHECK(get_artefact_name(item, true) == raw_name);
        CHECK(item.name(DESC_A) == raw_full_name);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Ashenzari columns and weapon crop use display width",
                 "[zh-translation][ashenzari-ui]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<int> restore_width(crawl_view.hudsz.x, 40);
    you = player();
    you.species = SP_HUMAN;
    you.equipment.update();
    item_def &item = you.inv[0];
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.link = 0;
    item.pos = ITEM_IN_INVENTORY;
    REQUIRE(make_item_randart(item, true));
    item.flags |= ISFLAG_IDENTIFIED | ISFLAG_CURSED;
    item.props[CURSE_KNOWLEDGE_KEY].new_vector(SV_INT);
    you.equipment.add(item, SLOT_WEAPON);

    for (const string name : {string("测试blade"), string(45, 'x')})
    {
        item.props[ARTEFACT_NAME_KEY].get_string() = name;
        const string full = item.name(DESC_QUALNAME, true, false, false);
        const string table = describe_ash_skill_boost();
        const size_t start = table.find(full);
        REQUIRE(start != string::npos);
        const size_t bonus = table.find(T_("None"), start + full.size());
        REQUIRE(bonus != string::npos);
        CHECK(strwidth(table.substr(start, bonus - start))
              == max(40, strwidth(full) + 1));
        CHECK(table[bonus - 1] == ' ');
    }

    item.props[ARTEFACT_NAME_KEY].get_string() = "测试测试测试blade";
    crawl_view.hudsz.x = 200;
    const string full = item.name(DESC_PLAIN, true, false, false);
    crawl_view.hudsz.x = 40;
    REQUIRE(strwidth(full) < 37);
    REQUIRE(full.size() > 37);
    CHECK(item.name(DESC_PLAIN, true, false, false, false) == full);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Ashenzari abbreviations use context and lists use enumeration",
                 "[zh-translation][ashenzari-ui]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    CrawlVector &curses = you.props[CURSE_KNOWLEDGE_KEY].new_vector(SV_INT);
    curses.push_back(CURSE_MELEE);
    curses.push_back(CURSE_RANGED);
    const string cost = make_cost_description(ABIL_ASHENZARI_BIND);
    for (curse_type curse : {CURSE_MELEE, CURSE_RANGED})
    {
        CHECK(cost.find(C_("curse abbreviation", curse_abbr(curse).c_str()))
              != string::npos);
    }
    const string skills = desc_curse_skills(curses);
    CHECK(skills.find(T_(",")) != string::npos);
    CHECK(skills.find(", ") == string::npos);
    CHECK(skills.find(T_(" and ")) == string::npos);
    EnTranslationFixture english;
    const string en = desc_curse_skills(curses);
    CHECK(en.find(", ") != string::npos);
    CHECK(en.find(" and ") != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: bound inscription display preserves saved and functional text",
                 "[zh-translation][ashenzari-ui]")
{
    init_properties();
    item_def item;
    item.base_type = OBJ_WEAPONS;
    item.sub_type = WPN_DAGGER;
    item.quantity = 1;
    item.rnd = 1;
    item.inscription = "Melee, Fire, custom, !w, @w1, =g";
    const string saved = item.inscription;
    CHECK(item.name(DESC_PLAIN).find(saved) != string::npos);
    item.props[CURSE_KNOWLEDGE_KEY].new_vector(SV_INT).push_back(CURSE_MELEE);
    const string expected = string(C_("curse abbreviation", "Melee"))
                            + ", Fire, custom, !w, @w1, =g";
    CHECK(item.name(DESC_PLAIN).find(expected) != string::npos);
    CHECK(item.inscription == saved);
    item.inscription = "custom, !w";
    CHECK(item.name(DESC_PLAIN).find(item.inscription) != string::npos);
    item.inscription = saved;
    EnTranslationFixture english;
    CHECK(item.name(DESC_PLAIN).find(saved) != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: chaotic armour prefix translates at display",
                 "[zh-translation][ashenzari-ui]")
{
    init_properties();
    item_def item;
    item.base_type = OBJ_ARMOUR;
    item.sub_type = ARM_ROBE;
    item.quantity = 1;
    item.rnd = 1;
    item.flags = ISFLAG_CHAOTIC;
    CHECK(item.name(DESC_PLAIN).find(T_("chaotic ")) != string::npos);
    CHECK(item.name(DESC_DBNAME).find(T_("chaotic ")) == string::npos);
    EnTranslationFixture english;
    CHECK(item.name(DESC_PLAIN).find("chaotic ") != string::npos);
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: every Zin recitation line localizes with canonical English unchanged",
                 "[zh-translation][god-gaps][zin-recitation]")
{
    rng::subgenerator random(0x5a494eULL, 0x54455354ULL);
    const auto state = rng::current_generator().get_state();
    const auto count = rng::current_generator().get_count();
    uint64_t english_hash = 14695981039346656037ULL;
    for (int prayer = 0; prayer < 4; ++prayer)
        for (int seed = 0; seed < 27 * 81; ++seed)
            for (int step : {2, 1, 0})
            {
                CAPTURE(prayer, seed, step);
                const string zh = zin_recite_text(seed, prayer, step);
                CHECK(zh.find('@') == string::npos);
                CHECK_FALSE(any_of(zh.begin(), zh.end(), [](unsigned char c) {
                    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
                }));
                const ScopedLangEn english;
                const string en = zin_recite_text(seed, prayer, step);
                for (unsigned char byte : en)
                    english_hash = (english_hash ^ byte) * 1099511628211ULL;
                english_hash *= 1099511628211ULL; // NUL separates displayed lines.
            }
    // Generated independently from the unmodified HEAD tables and algorithm.
    CHECK(english_hash == 0x555b7363ea12fc09ULL);
    CHECK(rng::current_generator().get_state() == state);
    CHECK(rng::current_generator().get_count() == count);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: god duration messages and ability details use Chinese",
                 "[zh-translation][god-gaps][god-messages]")
{
    init_properties();
    init_duration_index();
    init_spell_descs();
    init_spell_name_cache();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    you.magic_points = you.max_magic_points = 100;
    you.base_stats.init(10);
    you.equipment.update();
    you.religion = GOD_OKAWARU;
    you.raw_piety = 200;
    you.skills[SK_INVOCATIONS] = 27;
    for (const char* key : { "You gain the combat prowess of a mighty hero.",
                            "You feel more confident with your borrowed prowess." })
    {
        REQUIRE(activate_talent({ ABIL_OKAWARU_HEROISM, 'a', 0, true }));
        CHECK(get_last_messages(1).find(T_(key)) != string::npos);
    }
    for (const auto& message : {
            pair<xom_event_type, const char*>{ XOM_BLESSING_CLEAVE, "Your cleaving frenzy subsides." },
            { XOM_BLESSING_MANNEQUINS, "Xom cuts the strings." },
            { XOM_BLESSING_PROTEAN, "Your body no longer feels quite so unstable." },
            { XOM_BLESSING_SNEAKY, "You feel abruptly conspicuous." } })
    {
        CAPTURE(message.second);
        you.attribute[ATTR_XOM_BLESSING] = message.first;
        CHECK(xom_remove_blessing() == T_(message.second));
        const ScopedLangEn en;
        you.attribute[ATTR_XOM_BLESSING] = message.first;
        CHECK(xom_remove_blessing() == message.second);
    }
    you.religion = GOD_XOM;
    you.props[EISEGESIS_SPELL] = SPELL_MAGIC_DART;
    CHECK(get_ability_desc(ABIL_XOM_CHAOS_EISEGESIS).find(
        string("\n") + T_("Magic contamination")) != string::npos);
    CHECK(get_ability_desc(ABIL_IGNIS_FOXFIRE).find(T_("1d8/foxfire")) != string::npos);
    {
        const ScopedLangEn en;
        CHECK(get_ability_desc(ABIL_XOM_CHAOS_EISEGESIS).find("\nMagic contamination") != string::npos);
        CHECK(get_ability_desc(ABIL_IGNIS_FOXFIRE).find("1d8/foxfire") != string::npos);
    }
    // Exercise both Nemelex glow branches at the minimum rank using the real emitter.
    for (bool glow : {false, true})
    {
        you.duration[DUR_CORONA] = glow ? 10 : 0;
        you.raw_piety = 1;
        nemelex_death_message();
        const string line = get_last_messages(1);
        CHECK(line.find("你的身体") != string::npos);
        CHECK(line.find("Your body") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: sanctuary contains each monster effect in a complete sentence",
                 "[zh-translation][god-gaps][sanctuary]")
{
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    unwind_var<int> sanctuary_time(env.sanctuary_time, 10);
    for (monster_type type : {MONS_BALL_LIGHTNING, MONS_LURKING_HORROR, MONS_BENNU, MONS_ORC})
    {
        scoped_monspeak_world world;
        monster* mon = world.place(type);
        REQUIRE(mon);
        const auto old_props = env.pgrid(mon->pos());
        unwinder restore_sanctuary([&]() { env.pgrid(mon->pos()) = old_props; });
        env.pgrid(mon->pos()) |= FPROP_SANCTUARY_1;
        if (type == MONS_ORC)
            mon->add_ench(mon_enchant(ENCH_INNER_FLAME, &you, 100));
        REQUIRE(you.can_see(*mon));
        const string name = mon->name(DESC_THE);
        REQUIRE_FALSE(explode_monster(mon, KILL_NON_ACTOR, false));
        const string line = get_last_messages(1);
        const string expected = type == MONS_ORC
            ? make_stringf(T_("By Zin's power, the %s is contained."), T_("fiery explosion"))
            : make_stringf(T_(type == MONS_BENNU
                ? "By Zin's power, %s's fires are quelled."
                : type == MONS_LURKING_HORROR
                ? "By Zin's power, %s's torment is averted."
                : "By Zin's power, %s's explosion is contained."), name.c_str());
        CHECK(line.find(expected) != string::npos);
        CHECK(line.find("By Zin") == string::npos);
        CHECK(line.find("'s") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Wu Jian sifu names translate only at the speaker boundary",
                 "[zh-translation][god-gaps][sifu]")
{
    CHECK(god_speaker(GOD_WU_JIAN) == "无间门派");
    {
        const ScopedLangEn english;
        CHECK(god_speaker(GOD_WU_JIAN) == "The Council");
    }
    const vector<string> canonical = {"Yunchang", "Lu Zhishen", "Xiang Ba", "Ma Yunglu",
                                      "Hu Sanniang", "Gene Jian Bin", "Cai Fang"};
    const vector<string> translated = {"云长", "鲁智深", "项羽", "马云騄",
                                       "扈三娘", "张三丰", "越女"};
    vector<int> choices;
    uint64_t expected_count, expected_state;
    {
        rng::subgenerator random(0x53494655ULL, 0x54455354ULL);
        for (int i = 0; i < 100; ++i)
        {
            const string name = wu_jian_random_sifu_name();
            const auto found = find(canonical.begin(), canonical.end(), name);
            REQUIRE(found != canonical.end());
            choices.push_back(found - canonical.begin());
        }
        expected_count = rng::current_generator().get_count();
        expected_state = rng::current_generator().get_state();
    }
    rng::subgenerator random(0x53494655ULL, 0x54455354ULL);
    for (int choice : choices)
    {
        wu_jian_sifu_message("。");
        CHECK(get_last_messages(1).find(translated[choice]) != string::npos);
        CHECK(get_last_messages(1).find(canonical[choice]) == string::npos);
    }
    CHECK(rng::current_generator().get_count() == expected_count);
    CHECK(rng::current_generator().get_state() == expected_state);
    for (size_t i = 0; i < canonical.size(); ++i)
        CHECK(string(C_("Wu Jian sifu", canonical[i].c_str())) == translated[i]);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: Ru sacrifice lists use Chinese enumeration",
                 "[zh-translation][god-gaps][god-lists]")
{
    init_mut_index();
    init_sac_index();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.religion = GOD_RU;
    auto& arcana = you.props[ARCANA_SAC_KEY].new_vector(SV_INT);
    arcana.push_back(MUT_NO_FIRE_MAGIC);
    arcana.push_back(MUT_NO_ICE_MAGIC);
    arcana.push_back(MUT_NO_AIR_MAGIC);
    const string zh = get_ability_desc(ABIL_RU_SACRIFICE_ARCANA);
    CHECK(zh.find(T_(",")) != string::npos);
    CHECK(zh.find(", ") == string::npos);
    const ScopedLangEn en;
    const string english = get_ability_desc(ABIL_RU_SACRIFICE_ARCANA);
    CHECK(english.find(", ") != string::npos);
    CHECK(english.find(" and ") != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: god death causes and blame chains translate without changing xlog",
                 "[zh-translation][god-gaps][god-deaths]")
{
    init_monsters();
    init_properties();
    init_duration_index();
    unwind_var<player> restore_player(you);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    you = player();
    you.your_name = "GodGaps";
    you.birth_time = 1599999900;
    you.last_keypress_time = chrono::system_clock::from_time_t(you.birth_time);
    you.species = SP_HUMAN;
    you.char_class = JOB_MONK;
    you.chr_class_name = get_job_name(you.char_class);
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    you.hp_max = 20;
    you.base_stats.init(10);
    you.equipment.update();
    scoped_monspeak_world world;
    for (const char* cause : {"Zin's holy word", "the Shining One's holy word",
            "Kikubaaqudgha's torment", "Xom's lightning strike", "Xom's destruction",
            "the malice of Kikubaaqudgha", "the malice of Vehumet", "the storm",
            "electrical discharge", "unknown historical god cause"})
        for (kill_method_type method : {KILLED_BY_BEAM, KILLED_BY_WILD_MAGIC, KILLED_BY_DIVINE_WRATH, KILLED_BY_SOMETHING})
        {
            CAPTURE(cause, method);
            const string aux = cause;
            scorefile_entry score(3, MID_NOBODY, method, aux.c_str(), true);
            score.init(1600000000);
            const string raw = score.raw_string();
            CHECK(xlog_fields(raw).str_field("kaux") == aux);
            scorefile_entry restored;
            REQUIRE(restored.parse(raw));
            const string display = restored.death_description(scorefile_entry::DDV_VERBOSE);
            CHECK(display.find(T_(cause)) != string::npos);
            {
                const ScopedLangEn english;
                CHECK(restored.death_description(scorefile_entry::DDV_VERBOSE).find(cause) != string::npos);
            }
            CHECK(restored.raw_string() == raw);
        }
    monster* killer = world.place(MONS_ORC);
    REQUIRE(killer);
    for (const char* source : {"the anger of Yredelemnul", "Lugonu's corruption",
                              "Fedhas Madash", "the will of Dithmenos."})
    {
        CAPTURE(source);
        const string expected = death_source_display_name(source);
        REQUIRE(expected != source);
        killer->props.erase(BLAME_KEY);
        mons_add_blame(killer, "animated by " + string(source));
        scorefile_entry score(3, killer->mid, KILLED_BY_MONSTER, nullptr, true);
        score.init(1600000000);
        const string raw = score.raw_string();
        CHECK(xlog_fields(raw).str_field("kpath") == "animated by " + string(source));
        CHECK(score.death_description(scorefile_entry::DDV_VERBOSE).find(expected) != string::npos);
        CHECK(score.raw_string() == raw);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "zh: all Xom note families render only at display and retain saved bytes",
                 "[zh-translation][god-gaps][xom-note-gaps]")
{
    init_monsters();
    init_spell_descs();
    init_spell_name_cache();
    vector<string> notes = {
        "give mutation",
        "give mutations",
        "give good mutation",
        "give good mutations",
        "give random mutation",
        "give random mutations",
        "made a garden",
        "spooky wave of despair",
        "divination: all",
        "banished to a bazaar",
        "confuse monster(s)",
        "swap monsters",
        "snakes to sticks",
        "fake shatter",
        "scenery: changed the scenery",
        "scenery: summon butterflies",
        "destruction",
        "fake destruction",
        "hasted everything in sight",
        "hasted player and everything else in sight",
        "slowed everything in sight",
        "slowed player and everything else",
        "paralysed everything in sight",
        "paralysed player and everything else",
        "fog",
        "silly message",
        "chaos upgrade",
        "confusion",
        "confusion (+ monsters)",
        "confusion (+ might)",
        "confusion (+ monsters) (+ might)",
        "repel stairs",
        "cloud trail",
        "inflicting Doom",
        "revert banishment",
        "noise",
        "blink monster(s)",
        "made traps",
        "chaos reinforcements",
        "duel",
        "chaos cloud",
        "floor lock",
        "minibane",
        "blessing of mannequins",
        "blessing of battleshape",
        "blessing of protean form",
        "sneaky",
        "butterfly on damage",
        "smoke on damage",

        "warped sight and space for 0 monster",
        "warped sight and space for 1 monster",
        "warped sight and space for 2 monsters",
        "chaos laced + vexed 1 monster", "chaos laced + vexed 2 monsters",
        "blessing of guardians: 1 orc", "blessing of guardians: 2 orc",
        "blessing of cleaving (flaming)", "blessing of eisegesis (Magic Dart)",
        "blessing of spellstride (Quicksilver Bolt)",
        "knowledge: Fighting, Axes and Invocations", "knowledge: Fighting and Axes",
        "torment (25/50 hp)", "torment all (player (25/50 hp)",
        "draining", "reaching",
    };
    notes.push_back("blessing of guardians: 2 " + mons_type_name(MONS_ORC, DESC_PLAIN));
    notes.push_back(make_stringf("blessing of cleaving (%s)", brand_type_name(SPWPN_FLAMING, false)));
    notes.push_back(make_stringf("blessing of eisegesis (%s)", spell_title(SPELL_MAGIC_DART)));
    notes.push_back(make_stringf("blessing of spellstride (%s)", spell_title(SPELL_QUICKSILVER_BOLT)));
    const vector<string> skills = {skill_name(SK_FIGHTING), skill_name(SK_AXES), skill_name(SK_INVOCATIONS)};
    notes.push_back("knowledge: " + comma_separated_line(skills.begin(), skills.end()));
    const auto state = rng::current_generator().get_state();
    const auto count = rng::current_generator().get_count();
    for (const string& text : notes)
    {
        CAPTURE(text);
        Note original(NOTE_XOM_EFFECT, 100, -1, text);
        vector<unsigned char> bytes;
        writer output(&bytes);
        original.save(output);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        Note loaded;
        loaded.load(input);
        const string display = loaded.describe(false, false, true);
        CHECK(display != string(T_("XOM: ")) + text);
        const string body = display.substr(string(T_("XOM: ")).size());
        CHECK(body.find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") == string::npos);
        if (text == "chaos laced + vexed 1 monster")
            CHECK(body == "以混沌浸染了1只怪物，使其陷入躁乱");
        if (text == "chaos laced + vexed 2 monsters")
            CHECK(body == "以混沌浸染了2只怪物，使其陷入躁乱");
        CHECK(loaded.name == text);
        {
            const ScopedLangEn english;
            CHECK(loaded.describe(false, false, true) == "XOM: " + text);
        }
        vector<unsigned char> after;
        writer after_output(&after);
        loaded.save(after_output);
        CHECK(after == bytes);
    }
    CHECK(rng::current_generator().get_state() == state);
    CHECK(rng::current_generator().get_count() == count);
    for (const char* malformed : {
        "warped sight and space for -1 monster", "warped sight and space for 01 monster",
        "warped sight and space for 1 monsters", "warped sight and space for 2 monster",
        "warped sight and space for 2 monsters extra", "chaos laced + vexed 1 monsters",
        "blessing of guardians: -1 orc", "blessing of guardians: 1 ",
        "blessing of guardians: 1 unknown future monster", "blessing of guardians: 2 orc extra",
        "blessing of cleaving (future unknown brand)", "blessing of cleaving ()",
        "blessing of eisegesis (magic dart)", "blessing of eisegesis (unknown future spell)",
        "blessing of spellstride (Magic Dart) extra", "cast spell 'magic dart'",
        "knowledge: ", "knowledge: Fighting, Axes", "knowledge: Fighting and unknown skill",
        "knowledge: Fighting,, Axes and Invocations", "torment (25/x hp)",
        "torment all (player (25/50 hp))", "future Xom note",
        "summoned 01 hostile illusion + 2 friendly illusions" })
    {
        const Note note(NOTE_XOM_EFFECT, 100, -1, malformed);
        CHECK(note.describe(false, false, true) == string(T_("XOM: ")) + malformed);
    }
    const Note prayer(NOTE_MESSAGE, 0, 0, "Prayed at the altar of an unknown god.");
    CHECK(prayer.describe(false, false, true) == T_("Prayed at the altar of an unknown god."));
    CHECK(prayer.name == "Prayed at the altar of an unknown god.");
    const Note other(NOTE_MESSAGE, 0, 0, "Prayed at the altar of an unknown god. extra");
    CHECK(other.describe(false, false, true) == other.name);
    const ScopedLangEn english;
    CHECK(prayer.describe(false, false, true) == prayer.name);
}

TEST_CASE("domain gaps: gift inscriptions localize display and preserve note snapshots",
          "[zh-translation][domain-gaps]")
{
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    unwind_var<maybe_bool> restore_gifts(Options.show_god_gift, true);
    item_def gift;
    gift.base_type = OBJ_ARMOUR;
    gift.sub_type = ARM_ROBE;
    gift.quantity = 1;
    gift.flags = ISFLAG_IDENTIFIED;
    gift.orig_monnum = -GOD_OKAWARU;
    gift.inscription = "custom, !w";
    const string display = gift.name(DESC_A);
    const string snapshot = gift.name(DESC_A, false, false, true, false, false);
    CHECK(snapshot.find(" {god gift, custom, !w}") != string::npos);
    CHECK(display.find(language == lang_t::ZH ? " {神赐、custom, !w}"
                                            : " {god gift, custom, !w}") != string::npos);
    CHECK(gift.inscription == "custom, !w");
    CHECK(gift.orig_monnum == -GOD_OKAWARU);
}

TEST_CASE("domain gaps: mutation tags and spell defence lists use display punctuation",
          "[zh-translation][domain-gaps]")
{
    init_mut_index();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    const string tags = formatted_string::parse_string(get_mutation_tags(MUT_TOUGH_SKIN)).tostring();
    CHECK(tags == (language == lang_t::ZH ? "[身体构造、身体材质]" : "[Anatomy, Substance]"));
    init_spell_descs();
    init_zap_index();
    const string defences = spell_defence_string(SPELL_STONE_ARROW, false, 100);
    CHECK(defences == (language == lang_t::ZH ? "护甲、闪避、盾牌格挡" : "AC, EV, SH"));
}

TEST_CASE("domain gaps: monster constriction lists localize every separator",
          "[zh-translation][domain-gaps]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    monster_info info(MONS_ORC);
    info.constrictor_name = language == lang_t::ZH ? "被缠绕" : "constricted";
    info.constricting_name = language == lang_t::ZH
        ? vector<string>{"兽人", "巨魔", "娜迦"}
        : vector<string>{"orc", "troll", "naga"};
    CHECK(info.constriction_description() == (language == lang_t::ZH
        ? "被缠绕、兽人、巨魔、娜迦" : "constricted, orc, troll and naga"));
}

TEST_CASE("domain gaps: branch bribes separate English database keys from display",
          "[zh-translation][domain-gaps]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    unwind_var<decltype(branch_bribe)> restore_bribes(branch_bribe);
    you = player();
    you.where_are_you = BRANCH_DUNGEON;
    branch_bribe.init(0);
    for (branch_type br : {BRANCH_DUNGEON, BRANCH_ORC, BRANCH_LAIR})
        branch_bribe[br] = 2000;
    status_info info;
    REQUIRE(fill_status_info(STATUS_BRIBE, info));
    CHECK(info.short_db_key == "bribing [the Dungeon, the Orcish Mines, the Lair of Beasts]");
    if (language == lang_t::ZH)
    {
        CHECK(info.short_text.find("the Dungeon") == string::npos);
        CHECK(info.short_text.find(T_(branches[BRANCH_ORC].longname)) != string::npos);
        CHECK(info.short_text.find("、") != string::npos);
        CHECK(info.long_text.find(", ") == string::npos);
    }
    else
    {
        CHECK(info.short_text == info.short_db_key);
        CHECK(info.long_text == "You are bribing the Dungeon, the Orcish Mines and the Lair of Beasts.");
    }
}

TEST_CASE("domain gaps: exact persisted note conversion preserves bytes and unknown history",
          "[zh-translation][domain-gaps]")
{
    init_mut_index();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    const auto rng_before = rng::current_generator().get_state();
    const auto count_before = rng::current_generator().get_count();
    for (const char* key : {"Voluntarily entered the Abyss.", "Took an exit into the Abyss.",
                           "Escaped the Abyss", "Escaped Pandemonium", "Escaped into the Abyss",
                           "Glimpsed the power of Zot."})
    {
        Note note(NOTE_MESSAGE, 0, 0, key);
        vector<unsigned char> before, after;
        writer out_before(&before);
        note.save(out_before);
        CHECK(note.describe(false, false, true) == T_(key));
        if (language == lang_t::ZH)
            CHECK(note.describe(false, false, true) != key);
        writer out_after(&after);
        note.save(out_after);
        CHECK(after == before);
        reader input(before);
        input.setMinorVersion(TAG_MINOR_VERSION);
        Note loaded;
        loaded.load(input);
        CHECK(loaded.name == key);
        CHECK(loaded.desc.empty());
        CHECK(loaded.describe(false, false, true) == note.describe(false, false, true));
        const Note user(NOTE_USER_NOTE, 0, 0, key);
        CHECK(user.describe(false, false, true) == Options.user_note_prefix + key);
        const Note marked(NOTE_MESSAGE, 0, 0, key, "unknown marker");
        CHECK(marked.describe(false, false, true) == key);
    }
    const Note unknown(NOTE_MESSAGE, 0, 0, "Escaped the Abyss (historical suffix)");
    CHECK(unknown.describe(false, false, true) == unknown.name);
    for (NOTE_TYPES type : {NOTE_GET_MUTATION, NOTE_LOSE_MUTATION, NOTE_PERM_MUTATION})
    for (const char* key : {"hidden defects", "hidden potential", "hidden defects expressed",
                           "hidden potential expressed", "breaking open a mutation catalyst",
                           "hidden potential (unknown historical cause)"})
    {
        const Note note(type, MUT_TOUGH_SKIN, 1, key);
        const string display = note.describe(false, false, true);
        CHECK(ends_with(display, string(" [") + T_(key) + "]"));
        CHECK(note.name == key);
        if (language == lang_t::ZH && string(key).find("unknown") == string::npos)
            CHECK(display.find(key) == string::npos);
    }
    CHECK(rng::current_generator().get_state() == rng_before);
    CHECK(rng::current_generator().get_count() == count_before);
}

#ifndef TARGET_OS_WINDOWS
TEST_CASE("domain gaps: real note and piety dumps align Chinese columns and translate stash output",
          "[zh-translation][domain-gaps]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list);
    unwind_var<StashTracker> restore_stashes(StashTrack);
    unwind_var<vector<string>> restore_order(Options.dump_order, {"notes", "piety_info"});
    char temporary[] = "/tmp/crawl-domain-gaps-XXXXXX";
    REQUIRE(mkdtemp(temporary) != nullptr);
    const string directory = temporary;
    unwind_var<string> restore_directory(Options.morgue_dir, directory);
    unwinder cleanup([&]() {
        unlink_u((directory + "/columns.txt").c_str());
        unlink_u((directory + "/columns.lst").c_str());
        rmdir(directory.c_str());
    });
    you = player();
    you.your_name = "domain-gaps";
    StashTrack = StashTracker();
    Note note(NOTE_MESSAGE, 0, 0, string(100, 'x') + " end");
    note.place = level_id(BRANCH_SPIDER, 2);
    note_list = {note};
    RankPietyInfo rank;
    rank.god = GOD_CHEIBRIADOS;
    you.piety_info.rank_info.push_back(rank);
    REQUIRE(dump_char("columns", true, true));
    ifstream dump(directory + "/columns.txt");
    const string text((istreambuf_iterator<char>(dump)), istreambuf_iterator<char>());
    const string prefix = note.describe(true, true, false);
    // Production note prefixes use canonical ASCII branch abbreviations.
    CHECK(prefix.size() == static_cast<size_t>(strwidth(prefix)));
    CHECK(text.find(prefix) != string::npos);
    CHECK(text.find("\n" + string(strwidth(prefix) - 2, ' ') + "| ") != string::npos);
    const string deity = chop_string(god_name(rank.god), 16);
    const string aligned = " " + string(16 - strwidth(deity), ' ') + deity + " |";
    CHECK(text.find(aligned) != string::npos);
    CHECK(strwidth(aligned.substr(0, aligned.size() - 1)) == 18);
    if (language == lang_t::EN)
        CHECK(starts_with(aligned, make_stringf(" %16s |", deity.c_str())));
    ifstream stash(directory + "/columns.lst");
    const string contents((istreambuf_iterator<char>(stash)), istreambuf_iterator<char>());
    CHECK(contents == (language == lang_t::ZH ? "domain-gaps\n\n  你没有藏物点。\n"
                                            : "domain-gaps\n\n  You have no stashes.\n"));
}
#endif

TEST_CASE("Long formatted Unicode paragraphs split only at complete code points",
          "[zh-translation][fts456][format-chunks]")
{
    for (const string unit : {string("中文段落"), string("🐌"), string("ASCII")})
    for (const string prefix : {string(), string("a"), string("ab"), string("abc"),
                                string(990, 'x') + "\n"})
    {
        string plain = prefix;
        for (int i = 0; i < 400; ++i)
            plain += unit;
        const formatted_string formatted = formatted_string::parse_string(
            "<red>" + plain + "</red>");
        string joined;
        int colour = LIGHTGREY;
        size_t chunks = 0;
        for (const auto &op : formatted.ops)
        {
            if (op.type == FSOP_COLOUR)
                colour = op.colour;
            if (op.type == FSOP_TEXT && !op.text.empty())
            {
                CAPTURE(unit, prefix.size(), chunks, op.text.size());
                CHECK(colour == RED);
                CHECK_FALSE(rule_garbled_utf8(op.text));
                CHECK(op.text.size() <= 999);
                joined += op.text;
                ++chunks;
            }
        }
        CHECK(chunks >= 2);
        CHECK(joined == plain);
        CHECK(formatted.tostring() == plain);
        CHECK(colour == LIGHTGREY);
    }
}

TEST_CASE("Torpor snail display variants share the approved name and English identity",
          "[zh-translation][fts456][torpor-name]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    init_monsters();
    const string name = language == lang_t::ZH ? "迟滞蜗牛" : "torpor snail";
    CHECK(mons_type_name(MONS_TORPOR_SNAIL, DESC_PLAIN) == name);
    CHECK(mons_type_name_en(MONS_TORPOR_SNAIL, DESC_PLAIN) == "torpor snail");
    const monster_info info(MONS_TORPOR_SNAIL);
    CHECK(info.db_name() == "torpor snail");
    for (description_level_type article : {DESC_PLAIN, DESC_A, DESC_THE})
        CHECK(info.common_name(article).find(name) != string::npos);
    CHECK(info.pluralised_name() == (language == lang_t::ZH ? "迟滞蜗牛" : "torpor snails"));
    for (int count : {1, 2})
    {
        string pane;
        int colour;
        info.to_string(count, pane, colour);
        CHECK(pane.find(name) != string::npos);
        CHECK(pane.find("休眠蜗牛") == string::npos);
    }
}

TEST_CASE("Tier B1 Harm uses the same name on armour and artefacts",
          "[zh-translation][tier-b1][item-name]")
{
    init_properties();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    item_def scarf;
    scarf.base_type = OBJ_ARMOUR;
    scarf.sub_type = ARM_SCARF;
    scarf.quantity = 1;
    scarf.flags |= ISFLAG_IDENTIFIED;
    scarf.brand = SPARM_HARM;
    CHECK(scarf.name(DESC_PLAIN) == (zh ? "伤害增幅之围巾" : "scarf of harm"));
    CHECK(scarf.name(DESC_PLAIN, true) == (zh ? "围巾 {伤害增幅}" : "scarf {Harm}"));
    CHECK(string(special_armour_type_name_en(SPARM_HARM, false)) == "harm");
    CHECK(string(special_armour_type_name_en(SPARM_HARM, true)) == "Harm");

    item_def robe;
    robe.base_type = OBJ_ARMOUR;
    robe.sub_type = ARM_ROBE;
    robe.quantity = 1;
    robe.rnd = 1;
    robe.pos = coord_def(-1, -1);
    REQUIRE(make_item_randart(robe, true));
    for (int prop = 0; prop < ART_PROPERTIES; ++prop)
        artefact_set_property(robe, static_cast<artefact_prop_type>(prop), 0);
    artefact_set_property(robe, ARTP_HARM, 1);
    robe.flags |= ISFLAG_IDENTIFIED;
    CHECK(artefact_inscription(robe) == (zh ? "伤害增幅" : "Harm"));
}

TEST_CASE("Tier B1 spells and player status lights keep distinct meanings",
          "[zh-translation][tier-b1][status][topbar-status]")
{
#if defined(UNIX) && !defined(__ANDROID__)
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&] { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
#endif
    init_duration_index();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.religion = GOD_MAKHLEB;
    you.duration[DUR_JINXBITE] = 100;
    you.duration[DUR_SIGN_OF_RUIN] = 100;
    you.duration[DUR_GROWING_DESTRUCTION] = 100;
    you.props[MAKHLEB_ATROCITY_STACKS_KEY] = 1;
    you.attribute[ATTR_OSTRACISM] = 100;

    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;
    CHECK(string(spell_title(SPELL_JINXBITE)) == (zh ? "厄灵之咬" : "Jinxbite"));
    CHECK(string(spell_title(SPELL_OSTRACISE)) == (zh ? "隔绝神恩" : "Ostracise"));
    CHECK(string(spell_title(SPELL_SIGN_OF_RUIN))
          == (zh ? "破灭印记" : "Sign of Ruin"));
    CHECK(string(spell_english_name(SPELL_JINXBITE)) == "Jinxbite");
    CHECK(string(spell_english_name(SPELL_OSTRACISE)) == "Ostracise");

    const struct
    {
        int status;
        const char* key;
        const char* light;
        const char* topbar;
    } lights[] = {
        {DUR_JINXBITE, "Jinx", "厄灵", "厄灵"},
        {DUR_GROWING_DESTRUCTION, "Destr", "毁灭", "毁灭"},
        {DUR_SIGN_OF_RUIN, "Ruin", "破灭", "破灭"},
        {STATUS_OSTRACISM, "Ostracised", "神恩隔绝", "失佑"},
    };
    for (const auto& light : lights)
    {
        CAPTURE(light.status);
        status_info info;
        REQUIRE(fill_status_info(light.status, info));
        CHECK(info.db_key == light.key);
        CHECK(status_light_text(light.status, false).tostring()
              == (zh ? light.light : light.key));
        const auto topbar = status_light_text(light.status, true);
        CHECK(topbar.tostring() == (zh ? light.topbar : light.key));
        if (zh)
            CHECK(topbar.width() == 4);
    }
    status_info info;
    REQUIRE(fill_status_info(DUR_JINXBITE, info));
    CHECK(info.short_text == (zh ? "厄灵环绕" : "jinxed"));
    REQUIRE(fill_status_info(DUR_SIGN_OF_RUIN, info));
    CHECK(info.short_text == (zh ? "破灭印记" : "sign of ruin"));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Tier B2-d skill ranks render contextual titles and expand the genus",
                 "[zh-translation][tier-b2d][skill-title]")
{
    unwind_var<player> restore_player(you, player());
    const struct
    {
        skill_type skill;
        uint8_t rank;
        const char *display;
    } titles[] = {
        {SK_CONJURATIONS, 0, "咒法师"}, {SK_CONJURATIONS, 1, "摧毁者"},
        {SK_CONJURATIONS, 2, "毁灭者"}, {SK_CONJURATIONS, 3, "破灭者"},
        {SK_CONJURATIONS, 4, "湮灭者"}, {SK_FIRE_MAGIC, 0, "玩火者"},
        {SK_RANGED_WEAPONS, 4, "绿林人类"}, {SK_RANGED_WEAPONS, 3, "神准射手"},
        {SK_STAVES, 4, "执杖宗师"}, {SK_SPELLCASTING, 0, "魔法师"},
        {SK_EVOCATIONS, 2, "拜物者"}, {SK_EVOCATIONS, 3, "御器师"},
        {SK_LONG_BLADES, 1, "斩削者"}, {SK_SHORT_BLADES, 1, "割裂者"},
        {SK_AIR_MAGIC, 1, "疾风术士"},
    };
    for (const auto &title : titles)
    {
        CAPTURE(title.skill, title.rank);
        CHECK(skill_title_by_rank(title.skill, title.rank, SP_HUMAN,
                                  10, 20, 10, GOD_NO_GOD, 0, false) == title.display);
    }
    CHECK(string(T_("Destroyer")) == "毁灭者");
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Tier B2-d mutation descriptions and Trickster status keep their display forms",
                 "[zh-translation][tier-b2d][status]")
{
    init_mut_index();
    unwind_var<player> restore_player(you, player());
    you.species = SP_POLTERGEIST;
    you.mutation[MUT_TRICKSTER] = 1;
    you.props[TRICKSTER_POW_KEY].get_int() = 250;
    status_info info;
    REQUIRE(fill_status_info(STATUS_TRICKSTER, info));
    CHECK(info.short_db_key == "trickster (+2.5 AC)");
    CHECK(info.short_text == "诡术（AC +2.5）");
    CHECK(string(mutation_name(MUT_TRICKSTER)) == "诡术者");
    CHECK(mutation_desc(MUT_DEFORMED, 1, false) == "护甲在你形状怪异的身体上不合身。");
}

TEST_CASE("Tier B monster flags distinguish their effects",
          "[zh-translation][tier-b1][tier-b2a][tier-b2d][monster-status]")
{
    init_monsters();
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    const struct
    {
        monster_info_flags flag;
        const char* short_en;
        const char* long_en;
        const char* short_zh;
        const char* long_zh;
    } flags[] = {
        {MB_SILENCING, "silencing", "radiating silence", "沉默场", "散发沉默场"},
        {MB_MUTE, "mute", "mute", "失声", "失声"},
        {MB_SILENCE_IMMUNE, "unsilenced", "unaffected by silence",
         "免疫沉默", "不受沉默影响"},
        {MB_SAP_MAGIC, "magic-sapped", "magic-sapped", "施法受阻", "施法受阻"},
        {MB_VEXED, "vexed", "lashing out in frustration", "躁乱", "狂躁乱击"},
        {MB_PYRRHIC_RECOLLECTION, "ablaze", "ablaze with memories", "焚忆", "追忆燃烧"},
        {MB_BURNING, "burning", "covered in liquid flames", "燃烧中", "被液体火焰覆盖"},
        {MB_CLOUD_RING_FOG, "clouds", "surrounded by fog", "云雾环", "被雾气环绕"},
        {MB_ANGUISH, "anguished", "anguished", "哀痛", "哀痛"},
        {MB_AWAITING_RECRUITMENT, "anointable", "ready to become your apostle",
         "可招募", "准备好成为你的使徒"},
        {MB_CHAOS_LACE, "chaos-laced", "interlaced with chaos", "混沌浸染", "受混沌浸染"},
    };
    CHECK(string(T_("clouds")) == (zh ? "云朵" : "clouds"));
    for (const auto& flag : flags)
    {
        CAPTURE(flag.flag);
        monster_info info(MONS_HOUND);
        info.mb.reset();
        info.mb.set(flag.flag);
        const auto descriptors = get_monster_status_descriptors(info);
        REQUIRE(descriptors.size() == 1);
        CHECK(descriptors.front().key == string(flag.long_en) + " monstatus");
        CHECK(descriptors.front().description == (zh ? flag.long_zh : flag.long_en));
        CHECK_FALSE(get_monster_status_descriptions(info).tostring().empty());
        const vector<monster_info> monsters{info, info};
        for (const int count : {1, 2})
        {
            string pane;
            mons_conditions_string(pane, monsters, 0, count, false);
            CHECK(pane == string(" (") + (zh ? flag.short_zh : flag.short_en) + ")");
        }
    }
}

TEST_CASE("Tier B2-a status lights, short states and descriptions agree",
          "[zh-translation][tier-b2a][status][topbar-status]")
{
#if defined(UNIX) && !defined(__ANDROID__)
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&] { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
#endif
    init_mut_index();
    init_duration_index();
    unwind_var<player> restore_player(you, player());
    you.species = SP_COGLIN;
    you.mutation[MUT_WARMUP_STRIKES] = 1;
    you.hp = you.hp_max = 50;
    you.magic_points = you.max_magic_points = 10;
    you.equipment.update();

    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);

    const struct
    {
        duration_type duration;
        const char* key;
        const char* light;
        const char* short_key;
        const char* short_zh;
        const char* body_zh;
    } durations[] = {
        {DUR_SAP_MAGIC, "Sap", "阻滞", "magic-sapped", "施法受阻", "法术阻滞"},
        {DUR_FUSILLADE, "Fusillade", "弹幕", "raining reagents", "倾泻试剂", "倾泻"},
        {DUR_FATHOMLESS_SHACKLES, "Shackles", "镣铐", "enshackling", "镣铐领域", "镣铐领域"},
        {DUR_VEXED, "Vexed", "躁乱", "vexed", "躁乱", "心神躁乱"},
    };
    for (const auto& entry : durations)
    {
        CAPTURE(entry.key);
        you.duration[entry.duration] = 100;
        status_info info;
        REQUIRE(fill_status_info(entry.duration, info));
        CHECK(info.db_key == entry.key);
        CHECK(info.short_db_key == entry.short_key);
        const char* short_en = entry.duration == DUR_VEXED ? entry.key : entry.short_key;
        CHECK(info.short_text == (zh ? entry.short_zh : short_en));
        for (bool topbar : {false, true})
        {
            CHECK(status_light_text(entry.duration, topbar).tostring()
                  == (zh ? entry.light : entry.key));
        }
        const string detail = status_light_description(info);
        if (zh)
            CHECK(detail.find(entry.body_zh) != string::npos);
        else
            CHECK(detail == trimmed_string(getLongDescription(string(entry.key) + " status")));
        if (entry.duration == DUR_SAP_MAGIC)
            CHECK(describe_player_cancellation().find(info.short_text) != string::npos);
        you.duration[entry.duration] = 0;
    }

    const struct
    {
        int gain_aut;
        const char* key;
        const char* light;
        const char* short_en;
        const char* short_zh;
        const char* body_en;
        const char* body_zh;
    } rev_tiers[] = {
        {1, "Rev", "暖机", "revving", "暖机中",
         "You're starting to limber up.", "你开始暖机了"},
        {16, "Rev+", "暖机+", "revving", "暖机中",
         "You're limbering up.", "你正在暖机"},
        {50, "Rev*", "暖机*", "revved", "暖机完毕",
         "You're limbered up.", "你已暖机完毕"},
    };
    status_info info;
    for (const auto& tier : rev_tiers)
    {
        CAPTURE(tier.key, zh);
        you.rev_up(tier.gain_aut);
        REQUIRE(fill_status_info(STATUS_REV, info));
        CHECK(info.db_key == tier.key);
        CHECK(info.short_text == (zh ? tier.short_zh : tier.short_en));
        for (bool topbar : {false, true})
        {
            CHECK(status_light_text(STATUS_REV, topbar).tostring()
                  == (zh ? tier.light : tier.key));
        }
        const string detail = status_light_description(info);
        CHECK(detail.find(zh ? tier.body_zh : tier.body_en) == 0);
        CHECK(detail == trimmed_string(getLongDescription(string(tier.key) + " status")));
    }
    you.duration[DUR_HASTE] = 100;
    REQUIRE(fill_status_info(STATUS_SPEED, info));
    CHECK(info.short_text == (zh ? "加速中" : "hasted"));

    you.penance[GOD_IGNIS] = 1;
    REQUIRE(fill_status_info(STATUS_RF_ZERO, info));
    CHECK(info.short_text == (zh ? "无法抗火" : "fire susceptible"));
    CHECK(status_light_text(STATUS_RF_ZERO, true).tostring() == "rF0");
    CHECK(status_light_description(info).find(zh ? "无法抵抗火焰" : "prevents you")
          != string::npos);
    you.duration[DUR_FIRE_VULN] = 100;
    REQUIRE(fill_status_info(DUR_FIRE_VULN, info));
    CHECK(info.short_text == (zh ? "火焰易伤" : "fire vulnerable"));
    CHECK(status_light_text(DUR_FIRE_VULN, true).tostring() == "rF-");

    you.banes[BANE_CLAUSTROPHOBIA] = 1;
    you.props[CLAUSTROPHOBIA_KEY] = 2;
    REQUIRE(fill_status_info(STATUS_CLAUSTROPHOBIA, info));
    CHECK(info.db_key == "Phobia");
    for (bool topbar : {false, true})
    {
        CHECK(status_light_text(STATUS_CLAUSTROPHOBIA, topbar).tostring()
              == (zh ? "幽闭(-2)" : "Phobia (-2)"));
    }
    CHECK(status_light_description(info).find(zh ? "周围的墙壁" : "number of walls")
          != string::npos);

    you.duration[DUR_SALVO] = 100;
    you.props[SALVO_KEY] = 2;
    CHECK(status_light_text(DUR_SALVO, true).tostring() == (zh ? "齐射（2）" : "Salvo (2)"));
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Elemental wizardry matches in inscriptions and property titles",
                 "[zh-translation][artefact-description][item-name]")
{
    init_properties();
    for (const auto &entry : {
            pair<int, const char*>{UNRAND_FIRE_DRAGON_OCCULTIST_SCALES, "火焰施法精研"},
            {UNRAND_ICE_DRAGON_ARCANIST_SCALES, "寒冰施法精研"}})
    {
        CAPTURE(entry.first);
        unique_item_status_guard restore_unique(entry.first);
        item_def scales;
        scales.quantity = 1;
        REQUIRE(make_item_unrandart(scales, entry.first));
        scales.flags |= ISFLAG_IDENTIFIED;
        CHECK(artefact_inscription(scales).find(entry.second) != string::npos);
        const string title = string("\n") + entry.second + ":";
        CHECK(get_item_description(scales).find(title) != string::npos);
    }
}

TEST_CASE("Tier B2-a Storm Queen's Shield separates its property from the Shock spell",
          "[zh-translation][tier-b2a][artefact-description]")
{
    init_properties();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);

    unique_item_status_guard restore_unique(UNRAND_STORM_QUEEN);
    item_def shield;
    shield.quantity = 1;
    REQUIRE(make_item_unrandart(shield, UNRAND_STORM_QUEEN));
    shield.flags |= ISFLAG_IDENTIFIED;
    REQUIRE(shield.is_identified());

    const string inscription = artefact_inscription(shield);
    const string detail = get_item_description(shield);
    CHECK(inscription.find(zh ? "电击" : "shock") != string::npos);
    CHECK(detail.find(zh ? "\n电击:" : "\nShock:") != string::npos);
    if (zh)
    {
        CHECK(inscription.find("电击术") == string::npos);
        CHECK(detail.find("电击术:") == string::npos);
    }
    CHECK(string(spell_title(SPELL_SHOCK)) == (zh ? "电击术" : "Shock"));
}

TEST_CASE("Tier B2-a wand, terrain and cloud displays use their English lookup identities",
          "[zh-translation][tier-b2a][items][world-rereview]")
{
    init_monsters();
    init_properties();
    init_feat_desc_cache();
    init_spell_descs();
    init_dungeon_lua();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);
    unwind_var<player> restore_player(you, player());
    you.species = SP_HUMAN;
    scoped_monspeak_world world;

    item_def wand;
    wand.base_type = OBJ_WANDS;
    wand.sub_type = WAND_MINDBURST;
    wand.flags = ISFLAG_IDENTIFIED;
    wand.quantity = 1;
    CHECK(wand.name(DESC_PLAIN, false) == (zh ? "心智爆裂魔杖" : "wand of mindburst"));
    CHECK(get_item_description(wand).find(zh ? "心智爆裂" : "blows their mind") != string::npos);

    const coord_def portal(20, 21);
    unwind_var<map_cell> restore_portal(env.map_knowledge(portal));
    env.grid(portal) = DNGN_ENTER_BAILEY;
    env.map_knowledge(portal).set_feature(DNGN_ENTER_BAILEY);
    describe_info feature;
    get_feature_desc(portal, feature, false);
    CHECK(feature.title.find(zh ? "旗标传送门" : "flagged portal") != string::npos);
    CHECK(feature.body.str().find(zh ? "旗标传送门" : "leading to a bailey") != string::npos);
    CHECK(feat_by_desc("flagged portal") == DNGN_ENTER_BAILEY);

    const coord_def sparks(20, 22);
    unwind_var<map<coord_def, cloud_struct>> restore_clouds(env.cloud, {});
    REQUIRE(place_cloud(CLOUD_ELECTRICITY, sparks, 10, nullptr));
    REQUIRE(cloud_at(sparks) != nullptr);
    CHECK(cloud_at(sparks)->cloud_name(true) == (zh ? "电火花" : "sparks"));
    CHECK(cloud_name_to_type("sparks") == CLOUD_ELECTRICITY);
    const string inspected_cloud = get_cloud_desc(CLOUD_ELECTRICITY);
    CHECK(inspected_cloud.find(zh ? "一团电火花" : "A cloud of sparks") != string::npos);
    CHECK(inspected_cloud.find(zh ? "没有危害" : "harmless") != string::npos);
    const int result = dlua.execstring("assert(dgn.cloud_at(20, 22) == 'sparks')",
                                      "Tier B2-a canonical cloud name");
    INFO(dlua.error);
    CHECK(result == 0);
}

TEST_CASE("Tier B1 ophan and mutation displays preserve their English identities",
          "[zh-translation][tier-b1]")
{
    init_monsters();
    init_mut_index();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    const bool zh = language == lang_t::ZH;

    const monster_info info(MONS_OPHAN);
    CHECK(info.db_name() == "ophan");
    CHECK(mons_type_name(MONS_OPHAN, DESC_PLAIN) == (zh ? "座天使" : "ophan"));
    CHECK(info.common_name(DESC_A) == (zh ? "座天使" : "an ophan"));
    CHECK(info.common_name(DESC_THE) == (zh ? "座天使" : "the ophan"));
    CHECK(info.pluralised_name() == (zh ? "座天使" : "ophanim"));

    CHECK(string(mutation_name(MUT_MEEK)) == (zh ? "软弱" : "meek"));
    CHECK(string(mutation_name(MUT_COWARDICE)) == (zh ? "懦弱" : "cowardly"));
    CHECK(string(mutation_name_en(MUT_MEEK)) == "meek");
    CHECK(string(mutation_name_en(MUT_COWARDICE)) == "cowardly");
}

TEST_CASE("Mannequin kill names localize the complete modifier template",
          "[zh-translation][fts456][mannequin-kill]")
{
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    init_monsters();
    kill_monster_desc description;
    description.monnum = MONS_ORC;
    description.modifier = kill_monster_desc::M_MANNEQUIN;
    const kill_def killed;
    CHECK(killed.base_name(description) == (language == lang_t::ZH
          ? "兽人人偶" : "orc mannequin"));
    CHECK(description.monnum == MONS_ORC);
    CHECK(description.modifier == kill_monster_desc::M_MANNEQUIN);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: real death curse keeps killer and death snapshot undecorated",
                 "[zh-translation][special-name-quotes]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list, {});
    const bool prior_notes = notes_are_active();
    activate_notes(true);
    unwinder restore_active([prior_notes]() { activate_notes(prior_notes); });
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 20;
        you.equipment.update();
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        scoped_monspeak_world world;
        monster *source = world.place(MONS_KHUFU);
        REQUIRE(source);
        unwind_var<decltype(crawl_state.disables)> restore_disables(crawl_state.disables);
        crawl_state.disables.set(DIS_DEATH, false);
        const string identity = name_for_storage(*source, DESC_A, true);
        bool smitten = false;
        for (uint64_t seed = 1; seed <= 64 && !smitten; ++seed)
        {
            you.hp = 1;
            note_list.clear();
            rng::subgenerator sequence(seed, 0x418);
            msg::tee emitted;
            death_curse(you, source, "Khufu's death curse", 0);
            for (const Note &note : note_list)
            {
                if (note.type == NOTE_DEATH && note.name.find(identity) != string::npos)
                {
                    CHECK(note.name.find("「") == string::npos);
                    smitten = true;
                }
            }
        }
        REQUIRE(smitten);
        scorefile_entry entry(5, source->mid, KILLED_BY_DEATH_CURSE,
                             "Khufu's death curse", true, identity.c_str());
        entry.init(1600000000);
        const xlog_fields fields(entry.raw_string());
        CHECK(fields.str_field("killer") == identity);
        CHECK(fields.str_field("killer").find("「") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: actual summon blame persists raw summoner identity",
                 "[zh-translation][special-name-quotes]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 50;
        you.equipment.update();
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        scoped_monspeak_world world;
        monster *summoner = world.place(MONS_SIGMUND);
        REQUIRE(summoner);
        mgen_data mg(MONS_RAT, BEH_HOSTILE, coord_def(22, 22), MHITYOU);
        mg.set_summoned(summoner, SPELL_SUMMON_SMALL_MAMMAL, 3);
        monster *child = create_monster(mg, false);
        REQUIRE(child);
        unwinder cleanup([child]() { child->reset(); });
        REQUIRE(child->props.exists(BLAME_KEY));
        const string expected = "summoned by " + full_name_for_storage(*summoner, DESC_A);
        CHECK(child->props[BLAME_KEY].get_vector()[0].get_string() == expected);
        CHECK(expected.find("「") == string::npos);
        vector<unsigned char> bytes;
        writer output(&bytes);
        marshallMonster(output, *child);
        reader input(bytes);
        input.setMinorVersion(TAG_MINOR_VERSION);
        monster restored;
        unmarshallMonster(input, restored);
        CHECK(restored.props[BLAME_KEY].get_vector()[0].get_string() == expected);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: actual type change stores the original unique name",
                 "[zh-translation][special-name-quotes]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 50;
    you.equipment.update();
    scoped_monspeak_world world;
    monster *source = world.place(MONS_SIGMUND);
    REQUIRE(source);
    const string identity = name_for_storage(*source, DESC_PLAIN, true);
    change_monster_type(source, MONS_RAT, false);
    CHECK(source->mname == identity);
    CHECK(source->mname.find("「") == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: actual pan lord miasma keeps poison killer undecorated",
                 "[zh-translation][special-name-quotes][miasma]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = you.hp_max = 50;
        you.equipment.update();
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        scoped_monspeak_world world;
        rng::subgenerator sequence(73518041, 0x418);
        monster *source = create_monster(mgen_data(MONS_PANDEMONIUM_LORD,
            BEH_HOSTILE, coord_def(22, 22), MHITYOU), false);
        REQUIRE(source);
        unwinder cleanup([source]() { source->reset(); });
        source->mname = "Houn";
        REQUIRE(you.can_see(*source));
        CHECK(source->name(DESC_A)
              == (language == lang_t::ZH ? "「Houn」" : "Houn"));
        REQUIRE(miasma_player(source, "a miasma cloud"));
        CHECK(you.props[POISONER_KEY].get_string() == "Houn");
        CHECK(you.props[POISON_AUX_KEY].get_string() == "a miasma cloud");
        scorefile_entry death(5, MID_NOBODY, KILLED_BY_POISON,
                              "a miasma cloud");
        death.init(1600000000);
        const xlog_fields fields(death.raw_string());
        CHECK(fields.str_field("killer") == "Houn");
        CHECK(source->mname == "Houn");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: actual collision keeps death snapshot undecorated",
                 "[zh-translation][special-name-quotes][special-name-storage-followup]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<vector<Note>> restore_notes(note_list, {});
    const bool prior_notes = notes_are_active();
    activate_notes(true);
    unwinder restore_active([prior_notes]() { activate_notes(prior_notes); });
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    for (bool player_moves : {false, true})
    {
        INFO(player_moves);
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        you = player();
        you.species = SP_HUMAN;
        you.hp = 1;
        you.hp_max = 50;
        you.equipment.update();
        you.where_are_you = BRANCH_DUNGEON;
        you.depth = 1;
        scoped_monspeak_world world;
        monster *source = world.place(MONS_SIGMUND);
        REQUIRE(source);
        source->hit_points = source->max_hit_points = 500;
        unwind_var<decltype(crawl_state.disables)> restore_disables(crawl_state.disables);
        crawl_state.disables.set(DIS_DEATH, false);
        note_list.clear();
        msg::tee emitted;
        rng::subgenerator sequence(73518041, 0xC011);
        if (player_moves)
            you.collide(source->pos(), source, 40);
        else
            source->collide(you.pos(), source, 40);
        const auto found = find_if(note_list.begin(), note_list.end(),
            [](const Note &note) { return note.type == NOTE_DEATH; });
        REQUIRE(found != note_list.end());
        if (language == lang_t::ZH)
            CHECK(emitted.get_store().find("「西格蒙德」") != string::npos);
        CHECK(found->name.find("「") == string::npos);
        const string collided_with = name_for_storage(*source, DESC_A, true);
        CHECK(found->name.find(collided_with) != string::npos);
        // The real collision above exercises both hurt argument orientations
        // through the global player and records NOTE_DEATH. Wizard simulation
        // returns before logfile writing; exercise its production xlog consumer
        // separately with the same participants' undecorated source/aux values.
        const string player_source = name_for_storage(you, DESC_A, true);
        scorefile_entry death(40, source->mid, KILLED_BY_COLLISION,
                             collided_with.c_str(), true, player_source.c_str());
        death.init(1600000000);
        const xlog_fields fields(death.raw_string());
        CHECK(fields.str_field("ktyp") == "collision");
        CHECK(fields.str_field("killer") == "Sigmund");
        CHECK(fields.str_field("kaux") == collided_with);
        CHECK(fields.str_field("killer").find("「") == string::npos);
        CHECK(fields.str_field("kaux").find("「") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "special names: actual unrand callbacks keep poison and fire sources raw",
                 "[zh-translation][special-name-quotes][special-name-storage-followup]")
{
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (unrand_type type : {UNRAND_SNAKEBITE, UNRAND_FLAMING_DEATH})
        {
            INFO(static_cast<int>(type));
            you = player();
            you.species = SP_HUMAN;
            you.hp = you.hp_max = 500;
            you.equipment.update();
            you.where_are_you = BRANCH_DUNGEON;
            you.depth = 1;
            scoped_monspeak_world world;
            monster *source = world.place(MONS_SIGMUND);
            REQUIRE(source);
            item_def weapon;
            weapon.quantity = 1;
            const auto prior_status = get_unique_item_status(type);
            REQUIRE(make_item_unrandart(weapon, type));
            unwinder restore_status([&weapon, prior_status]() {
                set_unique_item_status(weapon, prior_status);
            });
            const auto callback = get_unrand_entry(type)->melee_effects;
            REQUIRE(callback);
            const string key = type == UNRAND_SNAKEBITE
                ? POISONER_KEY : STICKY_FLAMER_KEY;
            rng::subgenerator sequence(73518041, 0xA47);
            for (int i = 0; i < 100 && !you.props.exists(key); ++i)
                callback(&weapon, source, &you, 10, nullptr);
            REQUIRE(you.props.exists(key));
            CHECK(you.props[key].get_string()
                  == (language == lang_t::ZH ? "西格蒙德" : "Sigmund"));
            CHECK(source->name(DESC_PLAIN)
                  == (language == lang_t::ZH ? "「西格蒙德」" : "Sigmund"));
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture, "artefact name cores reach actual monster combat announcements",
                 "[zh-translation][special-name-quotes][artefact-core-quotes]")
{
    struct named_weapon_attack : melee_attack
    {
        using melee_attack::melee_attack;
        using attack::announce_hit;
        using attack::set_attack_verb;
    };
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        scoped_monspeak_world world;
        monster *attacker = world.place(MONS_ORC);
        REQUIRE(attacker);
        item_def weapon;
        weapon.base_type = OBJ_WEAPONS;
        weapon.sub_type = WPN_LONG_SWORD;
        weapon.quantity = 1;
        weapon.rnd = 1;
        weapon.flags = ISFLAG_IDENTIFIED;
        REQUIRE(make_item_randart(weapon, true));
        weapon.plus = 9;
        weapon.props[ARTEFACT_NAME_KEY].get_string() = "「巨人杀手」长剑";
        named_weapon_attack hit(attacker, &you);
        hit.set_weapon(&weapon);
        hit.needs_message = true;
        hit.attacker_visible = hit.defender_visible = true;
        hit.damage_done = 5;
        hit.set_attack_verb(5);
        msgwin_temporary_mode temporary;
        unwinder clear([]() { msgwin_clear_temporary(); });
        msg::tee observed;
        hit.announce_hit();
        const string line = strip_tee_colour_tag(observed.get_store());
        INFO(line);
        CHECK(line.find("+9 「巨人杀手」长剑") != string::npos);
        CHECK(line.find("『") == string::npos);
        CHECK(line.find("{勇武") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture, "Xom stimulation translates stock and custom reactions",
                 "[zh-translation][xom]")
{
    unwind_var<god_type> religion(you.religion, GOD_XOM);
    const char* const stock[] = {
        "Xom is interested.", "Xom is mildly amused.", "Xom is amused.",
        "Xom is highly amused!", "Xom thinks this is hilarious!",
        "Xom roars with laughter!", "Xom is very interested.",
        "Xom is extremely interested.", "Xom is intrigued!",
        "Xom is very intrigued!", "Xom is fascinated!",
    };
    for (const char* key : stock)
    {
        CAPTURE(key);
        CHECK(string(T_(key)) != key);
    }

    msg::tee messages;
    // The minimum positive stimulation always selects the first stock line.
    xom_is_stimulated(1, XM_NORMAL, true);
    xom_is_stimulated(1, XM_INTRIGUED, true);
    xom_is_stimulated(1, "Xom snickers.", true);
    xom_is_stimulated(1, "Xom snickers loudly.", true);
    const string output = messages.get_store();
    CHECK(output.find("佐姆感到好奇。") != string::npos);
    CHECK(output.find("佐姆窃笑着。") != string::npos);
    CHECK(output.find("佐姆大声嗤笑着。") != string::npos);
    CHECK(output.find("Xom ") == string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture, "Xom reaching localizes and deduplicates limbs",
                 "[zh-translation][xom]")
{
    unwind_var<player> restore_player(you);
    you = player();
    you.religion = GOD_XOM;
    you.hp = you.hp_max = 20;
    no_notes suppress_notes;
    const pair<species_type, const char*> cases[] = {
        {SP_OCTOPODE, "你的触手变得无比修长！"},
        {SP_HUMAN, "你的手臂和腿变得无比修长！"},
        {SP_NAGA, "你的鳞片覆盖的手臂和尾巴变得无比修长！"},
        {SP_DJINNI, "你的手臂和烟尾变得无比修长！"},
    };
    for (const auto& entry : cases)
    {
        you.species = entry.first;
        you.duration[DUR_REACH] = 0;
        msg::tee messages;
        xom_take_action(XOM_GOOD_REACHING, 0);
        CAPTURE(entry.first, messages.get_store());
        CHECK(messages.get_store().find(entry.second) != string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture, "Xom status lights resolve descriptions and short rainbow labels",
                 "[zh-translation][xom]")
{
    init_monsters();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.attribute[ATTR_XOM_FLOOR_LOCK] = 2;
    you.props[XOM_DISGUISE_RECOVERY_KEY] = 1;
    you.props[XOM_CLEAVE_BRAND_KEY] = static_cast<int>(SPWPN_FLAMING);
    you.props[EISEGESIS_SPELL] = static_cast<int>(SPELL_MAGIC_DART);
    you.props[XOM_SPELLSTRIDE_SPELL] = static_cast<int>(SPELL_MAGIC_DART);

    const auto check_status = [](int status, const char* key)
    {
        status_info zh;
        REQUIRE(fill_status_info(status, zh));
        CAPTURE(status, key);
        CHECK(zh.db_key == key);
        string expected = getLongDescription(string(key) + " status");
        trim_string_right(expected);
        REQUIRE_FALSE(expected.empty());
        CHECK(status_light_description(zh) == expected);
        {
            ScopedLangEn english;
            status_info en;
            REQUIRE(fill_status_info(status, en));
            CHECK(en.db_key == key);
            CHECK(zh.short_db_key == en.short_text);
            CHECK(en.short_db_key == en.short_text);
        }
        return zh;
    };
    check_status(STATUS_FLOOR_LOCK, "Lock");
    const struct
    {
        int blessing;
        const char* key;
        string rainbow;
    } cases[] = {
        {XOM_BLESSING_CLEAVE, "Cleave+", "<red>顺<yellow>劈<lightmagenta>+<white>烈"},
        {XOM_BLESSING_CHAOS_EISEGESIS, "Eisegesis", "<red>曲<cyan>解"},
        {XOM_BLESSING_GUARDIAN, "Guardian", "<red>守<cyan>卫"},
        {XOM_BLESSING_SPELLSTRIDE, "Spellstride", "<red>法<yellow>术<cyan>阔<lightmagenta>步"},
        {XOM_BLESSING_MANNEQUINS, "Troupe", "<red>剧<cyan>团 "},
        {XOM_BLESSING_BATTLESHAPE, "Battleshape", "<red>战<cyan>形"},
        {XOM_BLESSING_PROTEAN, "Protean", "<red>千<cyan>变"},
        {XOM_BLESSING_SNEAKY, "Sneaky", "<red>诡<lightmagenta>秘"},
    };
    for (const auto& entry : cases)
    {
        you.attribute[ATTR_XOM_BLESSING] = entry.blessing;
        const status_info info = check_status(STATUS_XOM_BLESSING, entry.key);
        CAPTURE(entry.key);
        REQUIRE_FALSE(info.short_db_key.empty());
        CHECK(info.short_text != info.short_db_key);
        CHECK(info.light_text_formatted == entry.rainbow);
    }
    const status_info disguise = check_status(STATUS_DISGUISE_COOLDOWN, "-Disguise");
    CHECK(disguise.short_db_key == "on disguise cooldown");

    you.attribute[ATTR_XOM_BLESSING] = XOM_BLESSING_MANNEQUINS;
    auto& troupe = you.props[XOM_MANNEQUIN_TROUPE].get_vector();
    troupe.push_back(1);
    troupe.push_back(2);
    CHECK(check_status(STATUS_XOM_BLESSING, "Troupe+").light_text_formatted
          == "<red>剧<cyan>团 <lightblue>(+2)</lightblue>");

    scoped_monspeak_world world;
    monster* shape = world.place(MONS_CHAOS_BATTLESHAPE);
    REQUIRE(shape);
    you.props[CHAOS_BATTLESHAPE_KEY] = static_cast<int>(shape->mid);
    REQUIRE(shape->add_ench(mon_enchant(ENCH_SPELL_CHARGED, shape, INFINITE_DURATION)));
    you.attribute[ATTR_XOM_BLESSING] = XOM_BLESSING_BATTLESHAPE;
    CHECK(check_status(STATUS_XOM_BLESSING, "Battleshape").light_text_formatted
          == "<red>战<cyan>形<white>!!!");
}

TEST_CASE_METHOD(ZhTranslationFixture, "Xom's weakened Pan lord has a localized descriptor",
                 "[zh-translation][xom]")
{
    init_monsters();
    monster_info lord(MONS_PANDEMONIUM_LORD);
    lord.mname = "Pitiful";
    lord.props[XOM_PAN_LORD_DESC] = "most pitiful";
    describe_info description;
    bool has_stats = false;
    get_monster_db_desc(lord, description, has_stats);
    CHECK(description.body.str().find("最可怜的") != string::npos);
    CHECK(lord.props[XOM_PAN_LORD_DESC].get_string() == "most pitiful");
}

TEST_CASE("Plinking beam hits display the individual projectile in both languages",
          "[zh-translation][xom][beam]")
{
    init_properties();
    init_monsters();
    init_zap_index();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 1000;
    scoped_monspeak_world world;
    monster* source = world.place(MONS_SALAMANDER_TYRANT);
    REQUIRE(source);
    unwind_var<int> restore_items(env.igrid(you.pos()), NON_ITEM);
    unwinder clear_gold([] { destroy_item(env.igrid(you.pos()), true); });
    no_notes suppress_notes;
    rng::subgenerator random(0x504C494E4BULL, 0x584F4DULL);
    const pair<const char*, const char*> projectiles[] = {
        {"pebble", "小石子"}, {"tiny gold coin", "小金币"},
        {"orange crystal pebble", "橙色水晶小石子"},
        {"fossilised glass eye", "石化玻璃眼珠"}, {"glittering crystal", "闪光水晶"},
    };
    for (const auto& entry : projectiles)
    {
        bolt beam;
        beam.name = entry.first;
        beam.flavour = beam.real_flavour = BEAM_MMISSILE;
        beam.thrower = KILL_MON_MISSILE;
        beam.source_id = source->mid;
        beam.origin_spell = SPELL_PLINKING;
        beam.source = beam.target = you.pos();
        beam.hit = AUTOMATIC_HIT;
        beam.damage = dice_def(1, 1);
        msg::tee messages;
        beam.fire();
        CAPTURE(language, entry.first, messages.get_store());
        CHECK(beam.msg_generated);
        CHECK(messages.get_store().find(language == lang_t::ZH ? entry.second : entry.first)
              != string::npos);
        CHECK(beam.name == entry.first);
        if (beam.name == "tiny gold coin")
        {
            const int gold = env.igrid(you.pos());
            REQUIRE(gold != NON_ITEM);
            CHECK(env.item[gold].base_type == OBJ_GOLD);
        }
    }
}

TEST_CASE("0.35 remaining Chinese translation gaps stay fixed",
          "[zh-translation]")
{
    init_properties();
    init_monsters();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    TranslationFixture translation(language,
                                   language == lang_t::ZH ? "zh" : nullptr);
    unwind_var<player> restore_player(you);
    you = player();
    you.species = SP_HUMAN;
    you.hp = you.hp_max = 100;

    SECTION("targeter_single_monster default hostile-only prompt translates")
    {
        scoped_monspeak_world world;
        monster* ally = world.place(MONS_GOBLIN);
        REQUIRE(ally != nullptr);
        ally->base_attitude = ATT_FRIENDLY;

        targeter_single_monster hitfunc;
        CHECK_FALSE(hitfunc.valid_aim(ally->pos()));
        if (language == lang_t::ZH)
            CHECK(hitfunc.why_not == "你只能瞄准敌对目标。");
        else
            CHECK(hitfunc.why_not == "You can only target hostiles.");
    }

    SECTION("Gozag powers reflects Purchase Blessing in 0.35")
    {
        const string desc = getLongDescription("Gozag powers");
        if (language == lang_t::ZH)
        {
            CHECK(desc.find("短期祝福") != string::npos);
            CHECK(desc.find("即时药水效果") == string::npos);
        }
        else
            CHECK(desc.find("short-term blessings") != string::npos);
    }

    SECTION("Partisan of Prune curse message uses updated weapon name")
    {
        const string msg = T_("The curse of the Prune grips you.");
        if (language == lang_t::ZH)
            CHECK(msg == "梅干阔头枪的诅咒攫住了你。");
        else
            CHECK(msg == "The curse of the Prune grips you.");
    }
}

TEST_CASE("Tier B2b Ru costs and divine statuses use the current display names",
          "[zh-translation][tier-b2b][status]")
{
#if defined(UNIX) && !defined(__ANDROID__)
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([&] { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
#endif
    init_sac_index();
    init_duration_index();
    unwind_var<player> restore_player(you, player());
    you.species = SP_HUMAN;

    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);
    CHECK(make_cost_description(ABIL_RU_SACRIFICE_NIMBLENESS)
          == (zh ? "灵巧" : "Nimbleness"));
    CHECK(make_cost_description(ABIL_RU_SACRIFICE_ARTIFICE)
          == (zh ? "器物" : "Artifice"));

    you.duration[DUR_DIVINE_STAMINA] = 100;
    you.duration[DUR_FINESSE] = 100;
    you.duration[DUR_SLIMIFY] = 200;
    you.duration[DUR_SLIMIFYING] = 100;
    you.duration[DUR_PRIMORDIAL_NIGHTFALL] = 200;
    you.duration[DUR_CACOPHONY] = 100;
    you.duration[DUR_ENKINDLED] = 100;
    you.attribute[ATTR_SERPENTS_LASH] = 2;
    you.props[ENKINDLE_CHARGES_KEY] = 5;

    const struct
    {
        int status;
        const char *key;
        const char *light_en;
        const char *light_zh;
        const char *compact_zh;
        const char *short_en;
        const char *short_zh;
    } statuses[] = {
        {DUR_DIVINE_STAMINA, "Vit", "Vit", "活力", "活力", "vitalised", "活力祝福"},
        {DUR_FINESSE, "Finesse", "Finesse", "神速", "神速", "finesse-ful", "攻击神速"},
        {DUR_SLIMIFY, "Slime", "Slime", "黏液", "黏液",
         "slimy", "裹满黏液"},
        {DUR_SLIMIFYING, "Slimifying", "Slimifying", "黏液化中", "黏化", "", ""},
        {STATUS_SERPENTS_LASH, "Lash", "Lash (2)", "疾闪(2)", "闪2",
         "serpent's lash", "灵蛇疾闪"},
        {DUR_CACOPHONY, "Cacophony", "Cacophony", "喧嚣", "喧嚣",
         "making a cacophony", "喧嚣"},
        {DUR_ENKINDLED, "Enkindled", "Enkindled (5)", "燃魂(5)", "魂5",
         "Enkindled", "燃魂"},
        {DUR_PRIMORDIAL_NIGHTFALL, "Nightfall", "Nightfall", "原初夜幕", "夜幕",
         "Nightfall", "原初夜幕"},
    };
    for (const auto& row : statuses)
    {
        CAPTURE(row.key, zh);
        status_info info;
        REQUIRE(fill_status_info(row.status, info));
        CHECK(info.db_key == row.key);
        CHECK(info.short_text == (zh ? row.short_zh : row.short_en));
        CHECK(status_light_text(row.status, false).tostring()
              == (zh ? row.light_zh : row.light_en));
        const string topbar = status_light_text(row.status, true).tostring();
        CHECK(topbar == (zh ? row.compact_zh : row.light_en));
        if (zh)
            CHECK(strwidth(topbar) <= 4);
        const string body = getLongDescription(string(row.key) + " status");
        REQUIRE_FALSE(body.empty());
        CHECK(status_light_description(info) == trimmed_string(body)
              + (info.is_expiring ? T_(" (expiring)") : ""));
    }
    you.attribute[ATTR_SERPENTS_LASH] = 1;
    CHECK(status_light_text(STATUS_SERPENTS_LASH, true).tostring()
          == (zh ? "闪1" : "Lash (1)"));
    you.props[ENKINDLE_CHARGES_KEY] = 4;
    CHECK(status_light_text(DUR_ENKINDLED, true).tostring()
          == (zh ? "魂4" : "Enkindled (4)"));

    CHECK(string(C_("status", "Fast")) == (zh ? "加速" : "Fast"));
    CHECK(string(C_("status", "Swift")) == (zh ? "迅捷" : "Swift"));
}

TEST_CASE("Tier B2b divine titles and long names render in both languages",
          "[zh-translation][tier-b2b][god]")
{
    unwind_var<player> restore_player(you, player());
    you.species = SP_HUMAN;
    set_skill_level(SK_INVOCATIONS, 10);
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);
    const struct
    {
        god_type god;
        int piety;
        const char *en;
        const char *zh;
    } titles[] = {
        {GOD_MAKHLEB, piety_breakpoint(2), "Fiendish", "邪魔之徒"},
        {GOD_MAKHLEB, piety_breakpoint(4), "Pandemonic", "万魔殿行者"},
        {GOD_FEDHAS, piety_breakpoint(2), "Fruitful", "丰饶者"},
        {GOD_CHEIBRIADOS, piety_breakpoint(3), "Epochal", "跨纪元者"},
        {GOD_JIYVA, 1, "Squelcher", "踏泥者"},
        {GOD_HEPLIAKLQANA, 0, "Damnatio Memoriae", "记忆被抹除者"},
    };
    for (const auto& row : titles)
    {
        CAPTURE(row.en, zh);
        you.religion = row.god;
        you.raw_piety = row.piety;
        CHECK(player_title(false) == (zh ? row.zh : row.en));
        CHECK(player_title() == (zh ? row.zh : " the " + string(row.en)));
    }

    CHECK(god_name(GOD_FEDHAS, true) == (zh ? "费德哈·马达什" : "Fedhas Madash"));

    CHECK(death_source_display_name("Fedhas Madash")
          == (zh ? "费德哈·马达什" : "Fedhas Madash"));
    CHECK(string(_god_name_en(GOD_FEDHAS)) == "Fedhas");
    CHECK(string(_god_name_en(GOD_XOM)) == "Xom");
}

TEST_CASE("Vault and derived monster name modifiers translate at display time only",
          "[zh-translation][vault-mname]")
{
    init_monsters();
    init_properties();
    init_spell_descs();
    const lang_t language = GENERATE(lang_t::EN, lang_t::ZH);
    const bool zh = language == lang_t::ZH;
    TranslationFixture translation(language, zh ? "zh" : nullptr);

    // 1. bog mummy: display translation, canonical identity, and description lookup
    {
        monster_info bog(MONS_MUMMY);
        bog.mname = "bog";
        bog.mb.set(MB_NAME_ADJECTIVE);
        CHECK(bog.full_name(DESC_PLAIN) == (zh ? "沼泽木乃伊" : "bog mummy"));
        CHECK(bog.mname == "bog");
        CHECK(bog.db_name() == "mummy");

        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(bog, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "沼泽的咸水" : "brackish waters of a bog")
              != string::npos);
    }

    // 2. Representative MB_NAME_ADJECTIVE (including space-normalized and multi-word)
    const struct
    {
        monster_type type;
        const char* adj;
        const char* en;
        const char* zh;
    } adj_cases[] = {
        {MONS_STATUE, "fire elementalist", "fire elementalist statue", "火元素使雕像"},
        {MONS_STATUE, "frost-covered", "frost-covered statue", "覆霜雕像"},
        {MONS_BAT, "giga", "giga bat", "超巨型蝙蝠"},
        {MONS_HUMAN, "emaciated", "emaciated human", "消瘦的人类"},
        {MONS_ACID_BLOB, "sulphuric", "sulphuric acid blob", "含硫酸液团"},
    };
    for (const auto& row : adj_cases)
    {
        CAPTURE(row.adj, zh);
        monster_info mi(row.type);
        mi.mname = row.adj;
        mi.mb.set(MB_NAME_ADJECTIVE);
        CHECK(mi.full_name(DESC_PLAIN) == (zh ? row.zh : row.en));
        CHECK(mi.mname == row.adj);
    }

    // C++-derived undead adjectives (Lernaean, Enchantress)
    {
        monster lerny_zombie;
        lerny_zombie.type = MONS_ZOMBIE;
        lerny_zombie.base_monster = MONS_LERNAEAN_HYDRA;
        name_zombie_from_class(lerny_zombie, MONS_LERNAEAN_HYDRA, "Lernaean hydra");
        REQUIRE(lerny_zombie.mname == "Lernaean");
        REQUIRE(lerny_zombie.flags & MF_NAME_ADJECTIVE);
        monster_info mi(&lerny_zombie, MILEV_NAME);
        CHECK(mi.full_name(DESC_PLAIN)
              == (zh ? "勒拿多头蛇丧尸" : "Lernaean hydra zombie"));
        CHECK(lerny_zombie.mname == "Lernaean");
    }
    {
        monster ench_zombie;
        ench_zombie.type = MONS_ZOMBIE;
        ench_zombie.base_monster = MONS_ENCHANTRESS;
        name_zombie_from_class(ench_zombie, MONS_ENCHANTRESS, "Enchantress");
        REQUIRE(ench_zombie.mname == "Enchantress");
        REQUIRE(ench_zombie.flags & MF_NAME_ADJECTIVE);
        monster_info mi(&ench_zombie, MILEV_NAME);
        CHECK(mi.full_name(DESC_PLAIN)
              == (zh ? "妖术女王小精灵丧尸" : "Enchantress spriggan zombie"));
        CHECK(ench_zombie.mname == "Enchantress");
    }

    // 3. Representative MB_NAME_SUFFIX (vault + existing shaped suffix)
    const struct
    {
        monster_type type;
        const char* suf;
        const char* en;
        const char* zh;
    } suf_cases[] = {
        {MONS_GOBLIN, "sharper", "goblin sharper", "地精老千"},
        {MONS_SPRIGGAN, "baker", "spriggan baker", "小精灵烘焙师"},
        {MONS_VAULT_GUARD, "captain", "vault guard captain", "宝库守卫队长"},
        {MONS_OKLOB_PLANT, "demonologist", "oklob plant demonologist", "奥克罗布植物恶魔学家"},
        {MONS_OKLOB_PLANT, "shifter", "oklob plant shifter", "奥克罗布植物移位者"},
        {MONS_YAK, "shaped Royal Jelly", "yak shaped Royal Jelly", "变成牦牛模样的果冻王"},
    };
    for (const auto& row : suf_cases)
    {
        CAPTURE(row.suf, zh);
        monster_info mi(row.type);
        mi.mname = row.suf;
        mi.mb.set(MB_NAME_SUFFIX);
        CHECK(mi.full_name(DESC_PLAIN) == (zh ? row.zh : row.en));
        CHECK(mi.mname == row.suf);
    }

    // 4. Representative MB_NAME_REPLACE (vault + C++-derived Royal Jelly)
    const struct
    {
        monster_type type;
        const char* rpl;
        const char* en;
        const char* zh;
    } rpl_cases[] = {
        {MONS_BAT, "megabat", "megabat", "大蝙蝠"},
        {MONS_ORANGE_STATUE, "Statue of Wucad Mu",
         "Statue of Wucad Mu", "吴卡德·穆雕像"},
        {MONS_IRON_GOLEM, "flesh golem", "flesh golem", "血肉魔像"},
        {MONS_MUTANT_BEAST, "Cigotuvi's Monster",
         "Cigotuvi's Monster", "西格图维的怪物"},
        {MONS_DISPATER, "The Meatlord", "The Meatlord", "「肉之领主」"},
    };
    for (const auto& row : rpl_cases)
    {
        CAPTURE(row.rpl, zh);
        monster_info mi(row.type);
        mi.mname = row.rpl;
        mi.mb.set(MB_NAME_REPLACE);
        CHECK(mi.full_name(DESC_PLAIN) == (zh ? row.zh : row.en));
        CHECK(mi.mname == row.rpl);
    }
    {
        monster trj_zombie;
        trj_zombie.type = MONS_ZOMBIE;
        trj_zombie.base_monster = MONS_ROYAL_JELLY;
        name_zombie_from_class(trj_zombie, MONS_ROYAL_JELLY, "Royal Jelly");
        REQUIRE(trj_zombie.mname == "Royal Jelly");
        REQUIRE((trj_zombie.flags & MF_NAME_MASK) == MF_NAME_REPLACE);
        monster_info mi(&trj_zombie, MILEV_NAME);
        CHECK(mi.full_name(DESC_PLAIN) == (zh ? "果冻王丧尸" : "Royal Jelly zombie"));
        CHECK(trj_zombie.mname == "Royal Jelly");

        // Derived unique without MF_NAME_ZOMBIE must keep the generic zombie
        // description rather than reading the living Royal Jelly boss entry.
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(mi, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "史莱姆的无可争议" : "undisputed ruler of the slimes")
              == string::npos);
        CHECK(body.find(zh ? "被死灵法术复活的尸体"
                           : "corpse raised to undeath") != string::npos);
    }

    // 4b. Vault undead bats with name_zombie_from_class() default DBNAME_KEY
    const struct
    {
        monster_type type;
        const char* default_dbname;
        const char* mname;
        const char* zh_name;
        const char* en_desc;
        const char* zh_desc;
    } undead_bat_cases[] = {
        {MONS_DRAUGR, "draugr", "skeletal bat", "骷髅蝙蝠",
         "bat skeleton without the decency", "骷髅蝙蝠就是不肯"},
        {MONS_SIMULACRUM, "simulacrum", "ice bat", "寒冰蝙蝠",
         "shape of a bat, made of ice", "蝙蝠形的亡灵生物，它的身体是由冰构成的"},
        {MONS_SPECTRAL_THING, "spectral thing", "ghost-faced bat", "鬼面蝙蝠",
         "spectral visage", "幽灵般面孔的蝙蝠"},
        {MONS_ZOMBIE, "zombie", "rotten bat", "腐烂蝙蝠",
         "past its sell-by date", "过了保质期的蝙蝠"},
    };
    for (const auto& row : undead_bat_cases)
    {
        CAPTURE(row.mname, zh);
        monster bat;
        bat.type = row.type;
        bat.base_monster = MONS_BAT;
        name_zombie_from_class(bat, MONS_BAT, row.mname);
        bat.flags |= MF_NAME_REPLACE | MF_NAME_DESCRIPTOR
                     | MF_NAME_SPECIES | MF_NAME_ZOMBIE;
        REQUIRE(bat.props.exists(DBNAME_KEY));
        REQUIRE(bat.props[DBNAME_KEY].get_string() == row.default_dbname);

        monster_info mi(&bat, MILEV_NAME);
        CHECK(mi.full_name(DESC_PLAIN) == (zh ? row.zh_name : row.mname));

        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(mi, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? row.zh_desc : row.en_desc) != string::npos);
    }

    // Explicit vault DBNAME_KEY always takes precedence over variant mname.
    {
        monster_info wizard(MONS_ARCANIST);
        wizard.mname = "wizard";
        wizard.mb.set(MB_NAME_REPLACE);
        wizard.props[DBNAME_KEY] = string("captured wizard");
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(wizard, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "舌头已被割下" : "tongue has been cut out")
              != string::npos);
    }
    {
        monster_info deformed(MONS_ORC);
        deformed.mname = "deformed";
        deformed.mb.set(MB_NAME_ADJECTIVE);
        deformed.props[DBNAME_KEY] = string("deformed humanoid");
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(deformed, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "外表严重畸形" : "hideously deformed")
              != string::npos);
    }
    {
        monster overridden_bat;
        overridden_bat.type = MONS_ZOMBIE;
        overridden_bat.base_monster = MONS_BAT;
        overridden_bat.props[DBNAME_KEY] = string("captured wizard");
        name_zombie_from_class(overridden_bat, MONS_BAT, "rotten bat");
        overridden_bat.flags |= MF_NAME_REPLACE | MF_NAME_DESCRIPTOR
                                | MF_NAME_SPECIES | MF_NAME_ZOMBIE;
        monster_info mi(&overridden_bat, MILEV_NAME);
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(mi, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "舌头已被割下" : "tongue has been cut out")
              != string::npos);
    }
    {
        monster unknown_bat;
        unknown_bat.type = MONS_ZOMBIE;
        unknown_bat.base_monster = MONS_BAT;
        name_zombie_from_class(unknown_bat, MONS_BAT, "unknown vault bat");
        unknown_bat.flags |= MF_NAME_REPLACE | MF_NAME_DESCRIPTOR
                             | MF_NAME_SPECIES | MF_NAME_ZOMBIE;
        monster_info mi(&unknown_bat, MILEV_NAME);
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(mi, desc, has_stats);
        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? "被死灵法术复活的尸体"
                           : "corpse raised to undeath") != string::npos);
    }

    // 4c. meat.des unique-backed bosses: inspect titles must match variant
    // identity without leaking underlying unique titles, while preserving
    // caller-provided titles and ordinary uniques.
    const struct
    {
        monster_type type;
        const char* mname;
        const char* zh_name;
        const char* leaked_en;
        const char* leaked_zh;
        const char* en_desc;
        const char* zh_desc;
    } meat_boss_cases[] = {
        {MONS_HAROLD, "The Servant", "仆从", "Harold", "哈罗德",
         "flames of hell", "地狱的火焰"},
        {MONS_SIGMUND, "The Captor", "囚禁者", "Sigmund", "西格蒙德",
         "will not escape", "无法再逃脱"},
        {MONS_EDMUND, "The Defiler", "亵渎者", "Edmund", "埃德蒙",
         "infernal flames", "地狱火的图案"},
        {MONS_DISPATER, "The Meatlord", "肉之领主", "Dispater", "迪斯帕特",
         "the Meatlord", "肉之领主"},
    };
    for (const auto& row : meat_boss_cases)
    {
        CAPTURE(row.mname, zh);
        monster boss;
        boss.type = row.type;
        boss.mname = row.mname;
        boss.flags |= MF_NAME_REPLACE;
        monster_info mi(&boss, MILEV_NAME);

        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(mi, desc, has_stats);
        INFO(desc.title);
        CHECK(desc.title.find(zh ? row.zh_name : row.mname) != string::npos);
        CHECK(desc.title.find(row.leaked_en) == string::npos);
        CHECK(desc.title.find(row.leaked_zh) == string::npos);

        const string body = desc.body.str();
        INFO(body);
        CHECK(body.find(zh ? row.zh_desc : row.en_desc) != string::npos);

        // Preserve explicitly supplied caller title.
        describe_info preset;
        preset.title = "Custom Caller Title";
        get_monster_db_desc(mi, preset, has_stats);
        CHECK(preset.title == "Custom Caller Title");
    }
    {
        monster_info sigmund(MONS_SIGMUND);
        describe_info desc;
        bool has_stats = false;
        get_monster_db_desc(sigmund, desc, has_stats);
        CHECK(desc.title == (zh ? "可怕的西格蒙德" : "Sigmund the Dreaded"));
    }
    if (zh)
    {
        monster_info fleshlord(MONS_HELL_KNIGHT);
        fleshlord.mname = "fleshlord";
        fleshlord.mb.set(MB_NAME_REPLACE);
        describe_info fl_desc;
        bool has_stats = false;
        get_monster_db_desc(fleshlord, fl_desc, has_stats);
        CHECK(fl_desc.body.str().find("肉之领主") != string::npos);
        CHECK(fl_desc.body.str().find("血肉领主") == string::npos);

        monster_info wucad(MONS_ORANGE_STATUE);
        wucad.mname = "Statue of Wucad Mu";
        wucad.mb.set(MB_NAME_REPLACE);
        describe_info wu_desc;
        has_stats = false;
        get_monster_db_desc(wucad, wu_desc, has_stats);
        CHECK(wu_desc.body.str().find("吴卡德·穆") != string::npos);
        CHECK(wu_desc.body.str().find("乌卡德·穆") == string::npos);
    }

    // 5. Corpse & skeleton naming paths in item-name.cc
    {
        item_def corpse;
        corpse.base_type = OBJ_CORPSES;
        corpse.sub_type = CORPSE_BODY;
        corpse.quantity = 1;
        corpse.mon_type = MONS_SPRIGGAN;
        corpse.props[CORPSE_NAME_KEY] = string("baked");
        corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() =
            monster_flags_t(MF_NAME_ADJECTIVE | MF_NAME_SPECIES
                            | MF_NAME_DESCRIPTOR).flags;
        CHECK(corpse.name(DESC_PLAIN)
              == (zh ? "烤熟的小精灵尸体" : "baked spriggan corpse"));
        CHECK(get_corpse_name(corpse) == "baked");
        CHECK(corpse.name(DESC_DBNAME).find("baked") != string::npos);
    }
    {
        item_def corpse;
        corpse.base_type = OBJ_CORPSES;
        corpse.sub_type = CORPSE_BODY;
        corpse.quantity = 1;
        corpse.mon_type = MONS_BAT;
        corpse.props[CORPSE_NAME_KEY] = string("megabat");
        corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() =
            monster_flags_t(MF_NAME_REPLACE | MF_NAME_SPECIES
                            | MF_NAME_DESCRIPTOR).flags;
        CHECK(corpse.name(DESC_PLAIN) == (zh ? "大蝙蝠尸体" : "megabat corpse"));
        CHECK(get_corpse_name(corpse) == "megabat");
        CHECK(corpse.name(DESC_DBNAME).find("megabat") != string::npos);
        corpse.sub_type = CORPSE_SKELETON;
        CHECK(corpse.name(DESC_PLAIN) == (zh ? "大蝙蝠骷髅" : "megabat skeleton"));
    }
    {
        item_def corpse;
        corpse.base_type = OBJ_CORPSES;
        corpse.sub_type = CORPSE_BODY;
        corpse.quantity = 1;
        corpse.mon_type = MONS_SPRIGGAN;
        corpse.props[CORPSE_NAME_KEY] = string("baker");
        corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() =
            monster_flags_t(MF_NAME_SUFFIX).flags;
        CHECK(corpse.name(DESC_PLAIN)
              == (zh ? "小精灵烘焙师尸体" : "spriggan baker corpse"));
    }
    {
        item_def corpse;
        corpse.base_type = OBJ_CORPSES;
        corpse.sub_type = CORPSE_BODY;
        corpse.quantity = 1;
        corpse.mon_type = MONS_IRON_GOLEM;
        corpse.props[CORPSE_NAME_KEY] = string("flesh golem");
        corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() =
            monster_flags_t(MF_NAME_REPLACE).flags;
        CHECK(corpse.name(DESC_PLAIN)
              == (zh ? "血肉魔像的铁魔像尸体" : "iron golem corpse of flesh golem"));
    }

    // 6. Unregistered custom mname falls back safely without mis-translation
    {
        monster_info adj_custom(MONS_MUMMY);
        adj_custom.mname = "mysticcustom";
        adj_custom.mb.set(MB_NAME_ADJECTIVE);
        CHECK(adj_custom.full_name(DESC_PLAIN)
              == (zh ? "mysticcustom 木乃伊" : "mysticcustom mummy"));
        CHECK(adj_custom.mname == "mysticcustom");

        monster_info suf_custom(MONS_GOBLIN);
        suf_custom.mname = "customsuffix";
        suf_custom.mb.set(MB_NAME_SUFFIX);
        CHECK(suf_custom.full_name(DESC_PLAIN)
              == (zh ? "地精 customsuffix" : "goblin customsuffix"));
        CHECK(suf_custom.mname == "customsuffix");

        monster_info rpl_custom(MONS_BAT);
        rpl_custom.mname = "WizardCustom %s";
        rpl_custom.mb.set(MB_NAME_REPLACE);
        CHECK(rpl_custom.full_name(DESC_PLAIN) == "WizardCustom %s");
        CHECK(rpl_custom.mname == "WizardCustom %s");

        item_def custom_corpse;
        custom_corpse.base_type = OBJ_CORPSES;
        custom_corpse.sub_type = CORPSE_BODY;
        custom_corpse.quantity = 1;
        custom_corpse.mon_type = MONS_SPRIGGAN;
        custom_corpse.props[CORPSE_NAME_KEY] = string("customadj");
        custom_corpse.props[CORPSE_NAME_TYPE_KEY].get_int64() =
            monster_flags_t(MF_NAME_ADJECTIVE | MF_NAME_SPECIES).flags;
        CHECK(custom_corpse.name(DESC_PLAIN)
              == (zh ? "customadj 小精灵尸体" : "customadj spriggan corpse"));
    }
}
