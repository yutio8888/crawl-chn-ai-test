#include "catch_amalgamated.hpp"

#include "AppHdr.h"

#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <tuple>
#include <utility>

#include "ability.h"
#include "areas.h"
#include "artefact.h"
#include "beam.h"
#include "chardump.h"
#include "cio.h"
#include "colour.h"
#include "clua.h"
#include "branch.h"
#include "dgn-overview.h"
#include "database.h"
#include "dungeon.h"
#include "env.h"
#include "evoke.h"
#include "describe.h"
#include "directn.h"
#include "files.h"
#include "format.h"
#include "hiscores.h"
#include "god-conduct.h"
#include "god-abil.h"
#include "item-prop.h"
#include "item-name.h"
#include "items.h"
#include "i18n.h"
#include "lang-en-guard.h"
#include "losglobal.h"
#include "message.h"
#include "mon-info.h"
#include "mon-death.h"
#include "monster.h"
#include "mon-util.h"
#include "mon-place.h"
#include "mutation.h"
#include "notes.h"
#include "options.h"
#include "output.h"
#include "pattern.h"
#include "player.h"
#include "player-notices.h"
#include "player-equip.h"
#include "religion.h"
#include "spl-cast.h"
#include "spl-util.h"
#include "state.h"
#include "stash.h"
#include "status.h"
#include "syscalls.h"
#include "stringutil.h"
#include "test_zh_fixture.h"
#include "travel.h"
#include "transform.h"
#include "traps.h"
#include "unicode.h"
#include "unwind.h"
#include "viewgeom.h"

#if defined(UNIX) && !defined(USE_TILE)
#include <sys/wait.h>
#include <unistd.h>
#endif

// The overview has no public snapshot API; preserve its existing discovery
// table while preparing a fixture with an undiscovered Temple.
extern map<branch_type, set<level_id>> stair_level;

namespace
{
bool contains_non_ascii(const string &text)
{
    for (unsigned char c : text)
        if (c >= 0x80)
            return true;
    return false;
}

void issue149_player()
{
    you = player();
    you.species = SP_HUMAN;
    you.set_position(coord_def(20, 20));
    you.hp = you.hp_max = 28;
    you.experience_level = 12;
    you.base_stats[STAT_INT] = 25;
}
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 weapon description separates numeric fields",
                 "[zh-translation][issue149][descriptions]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<bool> game_started(crawl_state.game_started, false);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        item_def dagger;
        dagger.base_type = OBJ_WEAPONS;
        dagger.sub_type = WPN_DAGGER;
        dagger.quantity = 1;
        dagger.flags = ISFLAG_IDENTIFIED;
        const string description = get_item_description(dagger);
        if (language == lang_t::ZH)
        {
            CHECK(description.find("伤害: 4  基础攻击延迟") != string::npos);
            CHECK(description.find("这 武器") == string::npos);
            CHECK(description.find("短刃") != string::npos);
        }
        else
        {
            CHECK(description.find("Base damage: 4  Base attack delay: 1.0")
                  != string::npos);
            CHECK(description.find("This weapon falls into the 'Short Blades'")
                  != string::npos);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 surviving damage notes do not claim death",
                 "[zh-translation][issue149][notes]")
{
    init_monsters();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        you.hp = 1;
        for (kill_method_type cause : {KILLED_BY_MONSTER, KILLED_BY_HEADBUTT,
                                       KILLED_BY_ROLLING, KILLED_BY_SPINES})
        {
            INFO("cause=" << cause);
            scorefile_entry entry(5, MID_NOBODY, cause, "+0 spear", true, "Robin");
            const string source = entry.death_description(scorefile_entry::DDV_TERSE);
            const Note injury(NOTE_HP_CHANGE, 1, 28, source);
            const string displayed = injury.describe(false, false);
            CHECK(displayed.find("1/28") != string::npos);
            CHECK(displayed.find("5") != string::npos);
            CHECK(displayed.find(language == lang_t::ZH ? "罗宾" : "Robin")
                  != string::npos);
            CHECK(source.find("杀死") == string::npos);
            CHECK(source.find("击杀") == string::npos);
            CHECK(source.find("压死") == string::npos);
            if (language == lang_t::ZH && cause == KILLED_BY_MONSTER)
            {
                const string death = entry.death_description(scorefile_entry::DDV_ONELINE);
                CHECK(death.find("杀死") != string::npos);
            }
        }
        Note defeated(NOTE_DEFEAT_MONSTER, 0, 0, "Robin", "killed");
        CHECK(defeated.describe(false, false)
              == (language == lang_t::ZH ? "击杀Robin" : "Killed Robin"));
        CHECK(defeated.name == "Robin");
        CHECK(defeated.desc == "killed");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 monster display distinguishes attack and remembered state",
                 "[zh-translation][issue149][monsters]")
{
    init_monsters();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (bool with_object : {false, true})
        {
            CHECK(mon_attack_name(AT_GORE, with_object)
                  == (language == lang_t::ZH ? "顶撞" : "gore"));
        }
        monster_info remembered(MONS_SHADOWGHAST);
        remembered.mb.set(MB_REMEMBERED_INVIS);
        const auto attributes = remembered.attributes();
        const string flag = language == lang_t::ZH ? "曾在此处" : "remembered";
        CHECK(find(attributes.begin(), attributes.end(), flag) != attributes.end());
        if (language == lang_t::ZH)
        {
            CHECK(find(attributes.begin(), attributes.end(), "remembered")
                  == attributes.end());
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 hit chance describes chance with a complete sentence",
                 "[zh-translation][issue149][descriptions]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        item_def staff;
        staff.base_type = OBJ_STAVES;
        staff.sub_type = STAFF_CONJURATION;
        staff.quantity = 1;
        staff.flags = ISFLAG_IDENTIFIED;
        ostringstream displayed;
        describe_hit_chance(97, displayed, &staff, true);
        const string text = displayed.str();
        CHECK(text.find("97%") != string::npos);
        CHECK(text.find(language == lang_t::ZH ? "咒法法杖" : "staff of conjuration")
              != string::npos);
        CHECK(text.find(language == lang_t::ZH ? "命中率" : "% to hit")
              != string::npos);
        CHECK(text.find("命中用你的") == string::npos);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 151 ordinary item origins localize complete sentences",
                 "[zh-translation][issue149][issue151][descriptions]")
{
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<bool> game_started(crawl_state.game_started, false);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        item_def item;
        item.base_type = OBJ_WEAPONS;
        item.sub_type = WPN_DAGGER;
        item.quantity = 1;
        item.flags = ISFLAG_IDENTIFIED;
        item.orig_place = level_id(BRANCH_DUNGEON, 3);
        for (monster_type monster : {MONS_GOBLIN, MONS_ROBIN, MONS_ENCHANTRESS,
                                     MONS_PLAYER_GHOST,
                                     MONS_PANDEMONIUM_LORD})
        {
            INFO("monster=" << monster);
            item.orig_monnum = monster;
            REQUIRE(origin_describable(item));
            string name = language == lang_t::ZH
                          ? mons_type_name(monster, DESC_PLAIN)
                          : mons_type_name_en(monster, DESC_A);
            if (language == lang_t::ZH && monster == MONS_PLAYER_GHOST)
                name = T_("player ghost");
            else if (language == lang_t::ZH && monster == MONS_PANDEMONIUM_LORD)
                name = T_("pandemonium lord");
            else if (language == lang_t::ZH && monster == MONS_ENCHANTRESS)
                name = "妖术女王";
            const string expected = language == lang_t::ZH
                ? "在地牢第3层你从" + name + "身上拿走了它"
                : "You took it off " + name + " on level 3 of the Dungeon";
            CHECK(origin_desc(item) == expected);
            // The actual description consumer adds one sentence terminator.
            const string description = get_item_description(item);
            const string terminator = language == lang_t::ZH ? "。" : ".";
            CHECK(description.find(expected + terminator) != string::npos);
            CHECK(description.find(expected + terminator + terminator) == string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(description.find(" off ") == string::npos);
                CHECK(origin_desc(item).find("a ") == string::npos);
                CHECK(origin_desc(item).find("an ") == string::npos);
                CHECK(origin_desc(item).find("the ") == string::npos);
            }
            CHECK(item.orig_monnum == monster);
            CHECK(item.orig_place == level_id(BRANCH_DUNGEON, 3));
            CHECK(mons_type_name_en(monster, DESC_PLAIN).find("罗宾")
                  == string::npos);
            if (monster == MONS_ENCHANTRESS)
                CHECK(mons_type_name_en(monster, DESC_PLAIN) == "the Enchantress");
        }
        item.orig_monnum = 0;
        CHECK(origin_desc(item) == (language == lang_t::ZH
              ? "在地牢第3层你找到了它"
              : "You found it on level 3 of the Dungeon"));
        CHECK(item.orig_monnum == 0);
        CHECK(item.orig_place == level_id(BRANCH_DUNGEON, 3));
        item.orig_monnum = -IT_SRC_SHOP;
        const string purchased = language == lang_t::ZH
            ? "在地牢第3层你在商店中购买了它"
            : "You bought it in a shop on level 3 of the Dungeon";
        CHECK(origin_desc(item) == purchased);
        const string terminator = language == lang_t::ZH ? "。" : ".";
        const string purchased_description = get_item_description(item);
        CHECK(purchased_description.find(purchased + terminator) != string::npos);
        CHECK(purchased_description.find(purchased + terminator + terminator)
              == string::npos);
        CHECK(item.orig_monnum == -IT_SRC_SHOP);
        CHECK(item.orig_place == level_id(BRANCH_DUNGEON, 3));
        item.orig_monnum = -AQ_WIZMODE;
        REQUIRE(origin_describable(item));
        const string conjured = origin_desc(item);
        REQUIRE_FALSE(conjured.empty());
        CHECK(conjured.back() != ' ');
        CHECK(get_item_description(item).find(conjured + terminator) != string::npos);
        if (language == lang_t::EN)
            CHECK(conjured == "Your wizardly powers created it on level 3 of the Dungeon");
        CHECK(item.orig_monnum == -AQ_WIZMODE);
        CHECK(item.orig_place == level_id(BRANCH_DUNGEON, 3));
        item.quantity = 2;
        CHECK_FALSE(origin_describable(item));
        CHECK(origin_desc(item).empty());
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 religion dumps retain attitude and English tense",
                 "[zh-translation][issue149][morgue]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() {
        setlocale(LC_CTYPE, saved_locale.c_str());
    });
    REQUIRE(ensure_utf8_ctype());
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order, {"religion"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    unwind_var<bool> updating(crawl_state.updating_scores);
    unwind_var<bool> saving(crawl_state.need_save);
    const string name = "catch2-issue149-religion-" + to_string(getpid());
    unwinder cleanup([name]() {
        unlink_u((name + ".txt").c_str());
        unlink_u((name + ".lst").c_str());
    });
    const scorefile_entry death;
    const vector<pair<int, const char *>> ranks = {
        {0, "noncommittal"},
        {100, "aware of your devotion"},
        {500, "pleased with you"},
        {1000, "most pleased with you"},
        {5000, "greatly pleased with you"},
        {10000, "extremely pleased with you"},
        {50000, "exalted by your worship"}
    };
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (bool dead : {false, true})
        {
            INFO("dead=" << dead);
            crawl_state.updating_scores = dead;
            crawl_state.need_save = !dead;
            for (const auto &rank : ranks)
            {
                INFO("gold=" << rank.first);
                issue149_player();
                you.religion = GOD_GOZAG;
                you.gold = rank.first;
                REQUIRE(dump_char(name, true, false, dead ? &death : nullptr));
                ifstream file(name + ".txt");
                REQUIRE(file.good());
                const string dump((istreambuf_iterator<char>(file)),
                                  istreambuf_iterator<char>());
                const string expected = language == lang_t::ZH
                    ? string(dead ? "哥萨戈当时" : "哥萨戈") + T_(rank.second) + "。"
                    : string(dead ? "Gozag was " : "Gozag is ") + rank.second + ".";
                INFO("expected=" << expected << "; dump=" << dump);
                CHECK(dump.find(expected + "\n") != string::npos);
                CHECK(dump.find("原为") == string::npos);
                CHECK(you.religion == GOD_GOZAG);
                CHECK(you.gold == rank.first);
                CHECK(string(_god_name_en(you.religion)) == "Gozag");
            }
            issue149_player();
            you.religion = GOD_XOM;
            you.raw_piety = 100;
            you.gift_timeout = 10;
            REQUIRE(dump_char(name, true, false, dead ? &death : nullptr));
            ifstream file(name + ".txt");
            REQUIRE(file.good());
            const string dump((istreambuf_iterator<char>(file)),
                              istreambuf_iterator<char>());
            INFO("Xom dump=" << dump);
            CHECK(dump.find(language == lang_t::ZH
                            ? dead ? "你曾是佐姆的玩物。\n" : "你是佐姆的玩物。\n"
                            : dead ? "You were a plaything of Xom.\n"
                                   : "You are a plaything of Xom.\n")
                  != string::npos);
            CHECK(dump.find("柯苏特") == string::npos);
            CHECK(you.religion == GOD_XOM);
            CHECK(string(_god_name_en(you.religion)) == "Xom");
        }
        // Wizard numeric/text summaries still use the generic, separate key.
        CHECK(string(T_("%s was %s."))
              == (language == lang_t::ZH ? "%s原为%s。" : "%s was %s."));
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 spell dump retains composite damage and failure rate",
                 "[zh-translation][issue149][morgue]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() {
        setlocale(LC_CTYPE, saved_locale.c_str());
    });
    REQUIRE(ensure_utf8_ctype());
    init_spell_descs();
    init_zap_index();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order, {"spells"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    const string name = "catch2-issue149-dump-" + to_string(getpid());
    unwinder cleanup([name]() {
        unlink_u((name + ".txt").c_str());
        unlink_u((name + ".lst").c_str());
    });
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (bool memorised : {false, true})
        {
            INFO("memorised=" << memorised);
            issue149_player();
            you.spell_library.set(SPELL_ISKENDERUNS_MYSTIC_BLAST);
            if (memorised)
                REQUIRE(add_spell_to_memory(SPELL_ISKENDERUNS_MYSTIC_BLAST));
            const string damage = spell_damage_string(SPELL_ISKENDERUNS_MYSTIC_BLAST);
            REQUIRE(damage.find('(') != string::npos);
            REQUIRE(damage.find(')') != string::npos);
            const string failure = failure_rate_to_string(raw_spell_fail(SPELL_ISKENDERUNS_MYSTIC_BLAST));
            REQUIRE(dump_char(name, true));
            ifstream file(name + ".txt");
            REQUIRE(file.good());
            const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            INFO("damage=" << damage << "; dump=" << dump);
            const size_t pos = dump.find(damage);
            REQUIRE(pos != string::npos);
            const size_t end = dump.find('\n', pos);
            const string tail = dump.substr(pos + damage.size(), end - pos - damage.size());
            REQUIRE_FALSE(tail.empty());
            CHECK(tail.front() == ' ');
            CHECK(tail.find(failure) != string::npos);
        }
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 157 staff and armour comparisons preserve bilingual delays",
                 "[zh-translation][issue149][issue157][descriptions]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_monsters();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<bool> started(crawl_state.game_started, false);
    unwind_var<bool> saving(crawl_state.need_save, true);
    for (int scenario : {0, 1, 2})
    {
        INFO("scenario=" << scenario);
        string english_numbers;
        for (lang_t language : {lang_t::EN, lang_t::ZH})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            issue149_player();
            you.base_stats[STAT_STR] = you.base_stats[STAT_DEX] = 10;
            if (scenario != 0)
            {
                item_def& weapon = you.inv[0];
                weapon.base_type = OBJ_WEAPONS;
                weapon.sub_type = scenario == 1 ? WPN_LONG_SWORD : WPN_LONGBOW;
                weapon.quantity = 1;
                weapon.flags = ISFLAG_IDENTIFIED;
                weapon.pos = ITEM_IN_INVENTORY;
                weapon.link = 0;
                you.equipment.add(weapon, SLOT_WEAPON);
                you.equipment.update();
                REQUIRE(you.weapon() == &weapon);
            }
            item_def candidate;
            candidate.base_type = scenario == 2 ? OBJ_ARMOUR : OBJ_STAVES;
            candidate.sub_type = scenario == 2 ? ARM_ROBE : STAFF_CONJURATION;
            candidate.quantity = 1;
            candidate.flags = ISFLAG_IDENTIFIED;
            const player_stats before = you.calc_stats(100);
            const string description = get_item_description(candidate);
            INFO(description);
            const string prefix = language == lang_t::EN ? "Your attack delay would " : "你的攻击延迟";
            const size_t begin = description.find(prefix);
            REQUIRE(begin != string::npos);
            const string line = description.substr(begin, description.find('\n', begin) - begin);
            if (language == lang_t::EN)
            {
                CHECK(line.find(scenario == 0 ? "increase" : scenario == 1 ? "decrease" : "remain unchanged") != string::npos);
                if (scenario != 2)
                {
                    const size_t numbers = line.find('(');
                    REQUIRE(numbers != string::npos);
                    english_numbers = line.substr(numbers, line.find(')', numbers) - numbers + 1);
                    if (scenario == 0)
                        CHECK(english_numbers == "(1.0 -> 1.2)");
                }
            }
            else
            {
                CHECK(line.find("Your attack delay") == string::npos);
                CHECK(line.find(scenario == 0 ? "增加" : scenario == 1 ? "减少" : "不变") != string::npos);
                if (scenario != 2)
                    CHECK(line.find(english_numbers) != string::npos);
            }
            CHECK(you.calc_stats(100).delay == before.delay);
            CHECK(candidate.sub_type == (scenario == 2 ? ARM_ROBE : STAFF_CONJURATION));
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 157 frost death localizes morgue without changing kaux",
                 "[zh-translation][issue149][issue157][morgue][protocol]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order, {"hiscore"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    unwind_var<bool> updating(crawl_state.updating_scores, true);
    unwind_var<bool> saving(crawl_state.need_save, false);
    issue149_player();
    // Match the normal level initialization and the existing real-score
    // fixture: an uninitialized zero map ID indexes a nonexistent vault.
    const coord_def player_position = you.pos();
    const unsigned old_map_id = env.level_map_ids(player_position);
    unwinder restore_map_id([player_position, old_map_id]() {
        env.level_map_ids(player_position) = old_map_id;
    });
    env.level_map_ids(player_position) = INVALID_MAP_INDEX;
    you.your_name = "Issue157";
    you.hp = 0;
    const string filename = "catch2-issue157-death-" + to_string(getpid());
    unwinder cleanup([filename]() {
        unlink_u((filename + ".txt").c_str());
        unlink_u((filename + ".lst").c_str());
    });
    // Lowercase names are raw beam identities. Uppercase kaux is the separate
    // historic protocol for an already assembled shooting sentence.
    for (const char* cause : {"puff of frost", "unknown legacy beam"})
    {
        scorefile_entry entry(2, MID_NOBODY, KILLED_BY_BEAM, cause, true,
                              "Blorkula the Orcula");
        entry.init(1600000000);
        const string raw = entry.raw_string();
        REQUIRE_FALSE(raw.empty());
        REQUIRE(entry.get_fields().str_field("kaux") == cause);
        for (lang_t language : {lang_t::ZH, lang_t::EN})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            scorefile_entry saved;
            REQUIRE(saved.parse(raw));
            const string verbose = saved.death_description(scorefile_entry::DDV_VERBOSE);
            INFO(verbose);
            const string display_cause = language == lang_t::ZH ? T_(cause) : cause;
            CHECK(verbose.find(display_cause) != string::npos);
            if (language == lang_t::ZH && string(cause) == "puff of frost")
                CHECK(verbose.find(cause) == string::npos);
            REQUIRE(dump_char(filename, true, false, &saved));
            ifstream file(filename + ".txt");
            REQUIRE(file.good());
            const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            INFO(dump);
            CHECK(dump.find(display_cause) != string::npos);
            if (language == lang_t::ZH && string(cause) == "puff of frost")
                CHECK(dump.find(cause) == string::npos);
            CHECK(saved.get_fields().str_field("kaux") == cause);
            CHECK(saved.raw_string() == raw);
            // The log producer enforces canonical English. The verbosity
            // enum alone is also used by display paths in the current language.
            CHECK(saved.long_kill_message().find(cause) != string::npos);
            CHECK(saved.short_kill_message().find("Blorkula the Orcula") != string::npos);
            CHECK(Options.language == language);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 154 and 155 named monsters assemble display grammar once",
                 "[zh-translation][issue149][issue154][issue155][monsters]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<bool> saving(crawl_state.need_save, false);
    issue149_player();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (monster_type type : {MONS_ANCESTOR, MONS_ANCESTOR_KNIGHT,
                                  MONS_ANCESTOR_ELEMENTALIST, MONS_ANCESTOR_HEXER})
        {
            monster_info ancestor(type);
            ancestor.mname = "Xochitl";
            ancestor.props[MON_GENDER_KEY] = GENDER_NEUTRAL;
            const string name = ancestor.full_name();
            CHECK(name.find("Xochitl") != string::npos);
            CHECK(name.find(ancestor.common_name()) != string::npos);
            CHECK((name.find(" the ") != string::npos) == (language == lang_t::EN));
            CHECK(string(ancestor.pronoun(PRONOUN_SUBJECTIVE)) == (language == lang_t::ZH ? "他" : "they"));
            CHECK(ancestor.pronoun_plurality() == (language == lang_t::EN));
            CHECK(ancestor.props[MON_GENDER_KEY].get_int() == GENDER_NEUTRAL);
            CHECK(ancestor.mname == "Xochitl");
            monster actual;
            actual.type = type;
            actual.props[MON_GENDER_KEY] = GENDER_NEUTRAL;
            CHECK(actual.pronoun(PRONOUN_SUBJECTIVE, true) == ancestor.pronoun(PRONOUN_SUBJECTIVE));
            CHECK(actual.pronoun_plurality(true) == (language == lang_t::EN));
        }
        for (monster_type type : {MONS_PLAYER_GHOST, MONS_PLAYER_ILLUSION})
        {
            monster_info ghost(type);
            ghost.mname = "SpecialOrigin";
            const string displayed = ghost.full_name();
            CHECK(displayed.find("的的") == string::npos);
            CHECK(displayed == (language == lang_t::ZH
                ? string("「SpecialOrigin的") + (type == MONS_PLAYER_GHOST ? "鬼魂」" : "幻象」")
                : string("SpecialOrigin's ") + (type == MONS_PLAYER_GHOST ? "ghost" : "illusion")));
            CHECK(ghost.mname == "SpecialOrigin");
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 155 every panlord body adjective fits its full template",
                 "[zh-translation][issue149][issue155][descriptions]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<bool> saving(crawl_state.need_save, false);
    unwind_var<bool> started(crawl_state.game_started, false);
    issue149_player();
    const set<string> expected = {"armoured", "vast, spindly", "fat", "obese",
        "muscular", "spiked", "splotchy", "slender", "tentacled", "emaciated",
        "bug-like", "skeletal", "mantis", "slithering"};
    set<string> covered;
    for (int n = 0; n < 160; ++n)
    {
        const string name = n == 0 ? "Ugrogiot" : "Issue155Panlord" + to_string(n);
        for (bool flying : {false, true})
        {
            monster_info demon(MONS_PANDEMONIUM_LORD);
            demon.mname = name;
            demon.ghost_colour = ETC_RANDOM;
            demon.mb.set(MB_AIRBORNE, flying);
            for (lang_t language : {lang_t::EN, lang_t::ZH})
            {
                TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
                describe_info description;
                bool has_stats = false;
                get_monster_db_desc(demon, description, has_stats);
                const string text = description.body.str();
                INFO(name << " flying=" << flying << ": " << text);
                CHECK(text.find(name) != string::npos);
                CHECK(text.find("的的") == string::npos);
                if (language == lang_t::EN)
                {
                    bool found = false;
                    for (const string& adjective : expected)
                        if (text.find(adjective + " body") != string::npos)
                        {
                            covered.insert(adjective);
                            found = true;
                        }
                    CHECK(found);
                }
                else
                    for (const string& adjective : expected)
                        CHECK(text.find(adjective + "的躯体") == string::npos);
                CHECK(demon.mname == name);
            }
        }
    }
    CHECK(covered == expected);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 156 named corpse creation keeps English identities",
                 "[zh-translation][issue149][issue156][items][protocol]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    issue149_player();
    for (monster_type type : {MONS_ROBIN, MONS_JESSICA, MONS_ENCHANTRESS})
    {
        monster dead;
        dead.type = type;
        dead.set_position(coord_def(20, 21));
        unwind_var<dungeon_feature_type> floor(env.grid(dead.pos()), DNGN_FLOOR);
        item_def* corpse = place_corpse_or_gold(dead, true);
        REQUIRE(corpse != nullptr);
        const int index = corpse->index();
        unwinder cleanup([index]() { destroy_item(index); });
        const string identity = mons_type_name_en(type, DESC_PLAIN);
        REQUIRE(get_corpse_name(*corpse) == identity);
        for (lang_t language : {lang_t::ZH, lang_t::EN})
        {
            TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
            for (int form : {CORPSE_BODY, CORPSE_SKELETON})
            {
                corpse->sub_type = form;
                const string displayed = corpse->name(DESC_PLAIN);
                INFO(displayed);
                CHECK((displayed.find(" of ") != string::npos) == (language == lang_t::EN));
                const string translated_name = language == lang_t::ZH
                    ? type == MONS_ENCHANTRESS ? T_("Enchantress") : mons_type_name(type, DESC_PLAIN)
                    : identity;
                CHECK(displayed.find(translated_name) != string::npos);
                if (language == lang_t::ZH && type == MONS_ENCHANTRESS)
                    CHECK(displayed.find("the ") == string::npos);
                CHECK(get_corpse_name(*corpse) == identity);
                CHECK(corpse->orig_monnum == type);
            }
        }
        // Purchasing or acquiring an item can replace orig_monnum with a
        // non-monster source. It must not be used to resolve a custom name.
        {
            TranslationFixture chinese(lang_t::ZH, "zh");
            corpse->orig_monnum = -IT_SRC_SHOP;
            corpse->props[CORPSE_NAME_KEY] = "the CustomName";
            CHECK(corpse->name(DESC_PLAIN).find("the CustomName") != string::npos);
            CHECK(get_corpse_name(*corpse) == "the CustomName");
            CHECK(corpse->orig_monnum == -IT_SRC_SHOP);
        }
        // A historic localized snapshot and a custom name have no lookup key.
        for (const string& legacy : {string("旧名字"), string("CustomName")})
        {
            corpse->props[CORPSE_NAME_KEY] = legacy;
            CHECK(corpse->name(DESC_PLAIN).find(legacy) != string::npos);
            CHECK(get_corpse_name(*corpse) == legacy);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 carried stash and unexplored temple localize display labels",
                 "[zh-translation][issue149][stash][overview]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_monsters();
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<branch_type> root(root_branch, BRANCH_DUNGEON);
    unwind_var<int> depth(brdepth[BRANCH_DUNGEON], 15);
    unwind_var<int> temple_depth(brdepth[BRANCH_TEMPLE], 1);
    unwind_var<int> lair_depth(brdepth[BRANCH_LAIR], 5);
    unwind_var<int> shoals_depth(brdepth[BRANCH_SHOALS], 4);
    unwind_var<game_type> game(crawl_state.type, GAME_TYPE_NORMAL);
    unwind_var<TravelCache> explored(travel_cache, TravelCache());
    unwind_var<map<branch_type, set<level_id>>> discovered(stair_level, {});
    issue149_player();
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 5;
    // A real D:5 arrival has a travel record for the stairs back to D:4.
    // Unseen branch ranges are conditional on that explored-level cache.
    stair_level[BRANCH_SHOALS].insert(level_id(BRANCH_LAIR, 3));
    stair_info arrival;
    arrival.position = you.pos();
    arrival.grid = DNGN_STONE_STAIRS_UP_I;
    arrival.destination = level_pos(level_id(BRANCH_DUNGEON, 4), you.pos());
    arrival.guessed_pos = false;
    travel_cache.get_level_info(level_id::current()).get_stairs().push_back(arrival);
    REQUIRE(find_deepest_explored(level_id(BRANCH_DUNGEON, 0)) == level_id::current());
    item_def& dagger = you.inv[0];
    dagger.base_type = OBJ_WEAPONS;
    dagger.sub_type = WPN_DAGGER;
    dagger.quantity = 1;
    dagger.flags = ISFLAG_IDENTIFIED;
    dagger.pos = ITEM_IN_INVENTORY;
    dagger.link = 0;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string canonical = Stash::stash_item_name(dagger);
        CHECK(canonical.find(dagger.name(DESC_INVENTORY_EQUIP)) != string::npos);
        CHECK(canonical.find("[carried] ") == 0);
        stash_search_result result;
        result.in_inventory = true;
        result.match = result.primary_sort = canonical;
        const string displayed = result.display_match();
        CHECK(displayed.find(language == lang_t::ZH ? "[携带] " : "[carried] ") == 0);
        CHECK(result.match == canonical);
        CHECK(result.primary_sort == canonical);
        CHECK(dagger.link == 0);
        CHECK(dagger.pos == ITEM_IN_INVENTORY);
        for (bool onscreen : {false, true})
        {
            const string overview = overview_description_string(onscreen);
            INFO(overview);
            CHECK(overview.find("(5/15)") != string::npos);
            CHECK(overview.find(language == lang_t::ZH ? "神殿" : "Temple") != string::npos);
            CHECK((overview.find("Temple:") != string::npos) == (language == lang_t::EN));
            CHECK(overview.find(":4-7") != string::npos);
            CHECK(overview.find(language == lang_t::ZH ? "兽巢:3" : "Lair:3")
                  != string::npos);
            CHECK((overview.find("Lair:3") != string::npos)
                  == (language == lang_t::EN));
            CHECK(level_id(BRANCH_LAIR, 3).describe() == "Lair:3");
            for (const string &line : split_string("\n", overview, false))
            {
                if (line.find("(5/15)") == string::npos)
                    continue;
                const string plain = formatted_string::parse_string(line).tostring();
                CHECK(strwidth(plain.substr(0, plain.find("(5/15)"))) == 8);
                CHECK(strwidth(plain) % 26 == 0);
            }
            CHECK(string(branches[BRANCH_TEMPLE].abbrevname) == "Temple");
            CHECK(string(branches[BRANCH_DUNGEON].abbrevname) == "D");
        }
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest round4: inventory search preserves compound carried queries",
                 "[zh-translation][playtest-round4-search][stash]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    issue149_player();
    you.where_are_you = BRANCH_DUNGEON;
    you.depth = 1;
    item_def& dagger = you.inv[0];
    dagger.base_type = OBJ_WEAPONS;
    dagger.sub_type = WPN_DAGGER;
    dagger.quantity = 1;
    dagger.flags = ISFLAG_IDENTIFIED;
    dagger.pos = ITEM_IN_INVENTORY;
    dagger.link = 0;
    dagger.plus = 0;
    dagger.slot = 'a';
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string canonical = Stash::stash_item_name(dagger);
        const auto check_query = [&](const base_pattern& query)
        {
            const auto results = inventory_search(query);
            REQUIRE(results.size() == 1);
            CHECK(results[0].match == canonical);
            CHECK(results[0].primary_sort == canonical);
            CHECK(results[0].in_inventory);
            CHECK(results[0].item.link == 0);
            CHECK(results[0].display_match()
                  == string(T_("[carried]")) + " "
                     + dagger.name(DESC_INVENTORY_EQUIP));
        };
        INFO((language == lang_t::ZH ? "ZH" : "EN"));
        check_query(plaintext_pattern("carried", true));
        if (language == lang_t::ZH)
        {
            check_query(plaintext_pattern("携带", true));
            check_query(plaintext_pattern("[携带] a - +0 匕首", true));
            check_query(text_pattern("携带.*匕首", true));
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 149 ancestor and neutral monsters localize actual lists and dumps",
                 "[zh-translation][issue149][issue154][monsters][morgue]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_monsters();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<bool> started(crawl_state.game_started, false);
    unwind_var<bool> testing(crawl_state.test, true);
    unwind_var<vector<string>> order(Options.dump_order, {"monlist"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    const mid_t old_last_mid = you.last_mid;
    const int old_max_mon_index = env.max_mon_index;
    const auto old_mid_cache = env.mid_cache;
    vector<tuple<coord_def, dungeon_feature_type, unsigned short, uint32_t>> cells;
    vector<monster*> monsters;
    issue149_player();
    you.last_mid = old_last_mid;
    you.on_current_level = true;
    you.current_vision = LOS_DEFAULT_RANGE;
    you.wizard_vision = true;
    // Match the existing lit-floor monster consumer fixture. Preserve every
    // grid cell and allocator identity that this test changes.
    unwinder restore_world([&]() {
        for (monster* mon : monsters)
            mon->reset();
        env.mid_cache = old_mid_cache;
        env.max_mon_index = old_max_mon_index;
        for (const auto& cell : cells)
        {
            env.grid(get<0>(cell)) = get<1>(cell);
            env.mgrid(get<0>(cell)) = get<2>(cell);
            env.level_map_ids(get<0>(cell)) = get<3>(cell);
        }
        invalidate_los();
        invalidate_agrid();
    });
    for (int x = 12; x <= 28; ++x)
        for (int y = 12; y <= 28; ++y)
        {
            const coord_def pos(x, y);
            cells.emplace_back(pos, env.grid(pos), env.mgrid(pos), env.level_map_ids(pos));
            env.grid(pos) = DNGN_FLOOR;
            env.mgrid(pos) = NON_MONSTER;
            env.level_map_ids(pos) = INVALID_MAP_INDEX;
        }
    invalidate_los();
    invalidate_agrid();
    for (int which : {0, 1})
    {
        monster* mon = get_free_monster();
        REQUIRE(mon != nullptr);
        monsters.push_back(mon);
        mon->type = which == 0 ? MONS_ANCESTOR_HEXER : MONS_GOBLIN;
        mon->mname = which == 0 ? "Xochitl" : "";
        mon->props["issue149_identity"] = "English identity";
        mon->set_hit_dice(1);
        mon->hit_points = mon->max_hit_points = 30;
        mon->speed = 10;
        mon->base_attitude = which == 0 ? ATT_FRIENDLY : ATT_NEUTRAL;
        mon->behaviour = BEH_SEEK;
        mon->foe = MHITYOU;
        mon->set_position(coord_def(20 + which, 21));
        mon->set_new_monster_id();
        env.mgrid(mon->pos()) = mon->mindex();
    }
    const string filename = "catch2-issue149-monlist-" + to_string(getpid());
    unwinder cleanup([filename]() {
        unlink_u((filename + ".txt").c_str());
        unlink_u((filename + ".lst").c_str());
    });
    const scorefile_entry death;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (bool past : {false, true})
        {
            const string listed = mpr_monster_list(past);
            INFO(listed);
            CHECK(listed.find(language == lang_t::ZH ? "友善" : "friendly") != string::npos);
            CHECK(listed.find(language == lang_t::ZH ? "中立" : "neutral") != string::npos);
            CHECK(listed.find(language == lang_t::ZH ? "妖术师Xochitl" : "Xochitl the hexer") != string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(listed.find("friendly") == string::npos);
                CHECK(listed.find("neutral") == string::npos);
            }
            REQUIRE(dump_char(filename, true, false, past ? &death : nullptr));
            ifstream file(filename + ".txt");
            REQUIRE(file.good());
            const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            INFO(dump);
            const string glyph_list = mpr_monster_list(past, true);
            CHECK(glyph_list != listed);
            CHECK(glyph_list.find(" (") != string::npos);
            CHECK(dump.find(glyph_list) != string::npos);
            CHECK(monsters[0]->base_attitude == ATT_FRIENDLY);
            CHECK(monsters[1]->base_attitude == ATT_NEUTRAL);
            CHECK(monsters[0]->mname == "Xochitl");
            CHECK(monsters[0]->type == MONS_ANCESTOR_HEXER);
            CHECK(monsters[0]->props["issue149_identity"].get_string() == "English identity");
            CHECK(monsters[1]->props["issue149_identity"].get_string() == "English identity");
            CHECK(monsters[1]->mname.empty());
            CHECK(monsters[1]->type == MONS_GOBLIN);
            CHECK(mons_type_name_en(monsters[0]->type, DESC_PLAIN) == "hexer");
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 154 ancestor life descriptions agree across actual consumers",
                 "[zh-translation][issue149][issue154][abilities][mutations][morgue]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_monsters();
    init_spell_descs();
    init_mut_index();
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order, {"mutations"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    issue149_player();
    you.religion = GOD_HEPLIAKLQANA;
    you.raw_piety = 80;
    you.props[HEPLIAKLQANA_ALLY_NAME_KEY] = "Xochitl";
    you.props[HEPLIAKLQANA_ALLY_TYPE_KEY] = MONS_ANCESTOR_HEXER;
    // The dump includes the mutation section only for a mutated player; use
    // the ordinary innate caster mutation of the reported deep elf character.
    you.species = SP_DEEP_ELF;
    you.mutation[MUT_INNATE_CASTER] = you.innate_mutation[MUT_INNATE_CASTER] = 1;
    REQUIRE(you.has_any_mutations());
    const string filename = "catch2-issue154-life-" + to_string(getpid());
    unwinder cleanup([filename]() {
        unlink_u((filename + ".txt").c_str());
        unlink_u((filename + ".lst").c_str());
    });
    const string english_life = "Your life essence is reduced to manifest your ancestor. (-10% HP)";
    const string chinese_life = "你的生命精华因显现先祖而减少。（-10% 生命值）";
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string life = language == lang_t::ZH ? chinese_life : english_life;
        const string mutations = describe_muts_for_chardump(false);
        INFO(mutations);
        CHECK(mutations.find(life) != string::npos);
        REQUIRE(dump_char(filename, true));
        ifstream file(filename + ".txt");
        REQUIRE(file.good());
        const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        INFO(dump);
        CHECK(dump.find(life) != string::npos);
        if (language == lang_t::ZH)
        {
            CHECK(mutations.find(english_life) == string::npos);
            CHECK(dump.find(english_life) == string::npos);
        }
        const string menu = ability_name(ABIL_HEPLIAKLQANA_TYPE_HEXER, false);
        CHECK(menu == (language == lang_t::ZH ? "先祖生涯：妖术师" : "Ancestor Life: Hexer"));
        CHECK(ability_name(ABIL_HEPLIAKLQANA_TYPE_HEXER, true) == "Ancestor Life: Hexer");
        const string details = get_ability_desc(ABIL_HEPLIAKLQANA_TYPE_HEXER, false);
        INFO(details);
        CHECK(details.find(language == lang_t::ZH
            ? "回想起你的先祖是个妖术师，一个刀法迅捷、擅长施展削弱性法术的狡猾贼人。"
            : "Remembers your ancestor as a hexer") != string::npos);
        const string type_name = language == lang_t::ZH
            ? mons_type_name(MONS_ANCESTOR_HEXER, DESC_PLAIN)
            : mons_type_name_en(MONS_ANCESTOR_HEXER, DESC_A);
        const string confirmation = make_stringf(
            T_("Are you sure you want to remember your ancestor as %s?"), type_name.c_str());
        CHECK(confirmation == (language == lang_t::ZH
            ? "你确定要将你的先祖铭记为妖术师吗？"
            : "Are you sure you want to remember your ancestor as a hexer?"));
        monster_info ancestor(MONS_ANCESTOR_HEXER);
        ancestor.mname = "Xochitl";
        CHECK(ancestor.full_name() == (language == lang_t::ZH ? "妖术师Xochitl" : "Xochitl the hexer"));
        const string identity = mons_type_name_en(MONS_ANCESTOR_HEXER, DESC_A);
        const Note note(NOTE_ANCESTOR_TYPE, 0, 0, identity);
        const string displayed_note = note.describe(false, false);
        INFO(displayed_note);
        CHECK(displayed_note.find(language == lang_t::ZH ? "妖术师" : "a hexer") != string::npos);
        CHECK(note.name == "a hexer");
        CHECK(identity == "a hexer");
        CHECK(you.props[HEPLIAKLQANA_ALLY_NAME_KEY].get_string() == "Xochitl");
        CHECK(you.props[HEPLIAKLQANA_ALLY_TYPE_KEY].get_int() == MONS_ANCESTOR_HEXER);
        CHECK(you.raw_piety == 80);
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 147 player kill sink emits one article and preserves identities",
                 "[zh-translation][issue147][combat]")
{
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<bool> started(crawl_state.game_started, false);
    unwind_var<bool> testing(crawl_state.test, true);
    const mid_t old_last_mid = you.last_mid;
    const int old_max_mon_index = env.max_mon_index;
    const auto old_mid_cache = env.mid_cache;
    vector<tuple<coord_def, dungeon_feature_type, unsigned short, uint32_t>> cells;
    monster *target = nullptr;
    issue149_player();
    you.last_mid = old_last_mid;
    you.on_current_level = true;
    you.current_vision = LOS_DEFAULT_RANGE;
    you.wizard_vision = true;
    // Use the real allocator and lit-floor convention of the monster-list
    // consumer test above; restore all touched world and allocator state.
    unwinder restore_world([&]() {
        if (target)
            target->reset();
        env.mid_cache = old_mid_cache;
        env.max_mon_index = old_max_mon_index;
        for (const auto& cell : cells)
        {
            env.grid(get<0>(cell)) = get<1>(cell);
            env.mgrid(get<0>(cell)) = get<2>(cell);
            env.level_map_ids(get<0>(cell)) = get<3>(cell);
        }
        invalidate_los();
        invalidate_agrid();
    });
    for (int x = 12; x <= 28; ++x)
        for (int y = 12; y <= 28; ++y)
        {
            const coord_def pos(x, y);
            cells.emplace_back(pos, env.grid(pos), env.mgrid(pos), env.level_map_ids(pos));
            env.grid(pos) = DNGN_FLOOR;
            env.mgrid(pos) = NON_MONSTER;
            env.level_map_ids(pos) = INVALID_MAP_INDEX;
        }
    invalidate_los();
    invalidate_agrid();
    target = get_free_monster();
    REQUIRE(target != nullptr);
    target->set_hit_dice(1);
    target->hit_points = target->max_hit_points = 20;
    target->base_attitude = ATT_HOSTILE;
    target->set_position(coord_def(20, 21));
    target->set_new_monster_id();
    env.mgrid(target->pos()) = target->mindex();
    struct kill_capture : msg::tee
    {
        msg_channel_type channel = MSGCH_PLAIN;
        int appends = 0;
        void append(const string &s, msg_channel_type ch) override
        {
            ++appends;
            channel = ch;
            msg::tee::append(s, ch);
        }
    };
    struct rollback_messages
    {
        ~rollback_messages() { msgwin_clear_temporary(); }
    };
    // The exact production sink used by monster_die's existing guarded
    // melee/missile/confusion branches; no death mechanics are recreated.
    for (monster_type type : {MONS_RAT, MONS_SIGMUND, MONS_ROYAL_JELLY})
    {
        target->type = type;
        REQUIRE(you.can_see(*target));
        string canonical;
        {
            ScopedLangEn english;
            canonical = target->name(DESC_THE);
            CHECK(canonical == (type == MONS_RAT ? "the rat" :
                type == MONS_SIGMUND ? "Sigmund" : "the Royal Jelly"));
        }
        for (lang_t language : {lang_t::ZH, lang_t::EN})
        {
            TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
            const string name = target->name(DESC_THE);
            for (int action : {0, 1, 2})
            {
                const string verb = T_(action == 0 ? "kill" :
                                       action == 1 ? "destroy" : "blow up");
                const string expected = language == lang_t::EN
                    ? "You " + verb + " " + name + "!"
                    : "你" + verb + "了" + name + "！";
                const player before = you;
                const string history = get_last_messages(NUM_STORED_MESSAGES, true);
                {
                    msgwin_temporary_mode temporary;
                    rollback_messages rollback;
                    kill_capture capture;
                    announce_player_kill(*target, action == 2, action == 1);
                    const string emitted = formatted_string::parse_string(capture.get_store()).tostring();
                    CAPTURE(type, language, action, emitted);
                    CHECK(emitted == expected + "\n");
                    CHECK(capture.appends == 1);
                    CHECK(capture.channel == MSGCH_MONSTER_DAMAGE);
                    CHECK(get_last_messages(1, true).find(expected) != string::npos);
                }
                CHECK(get_last_messages(NUM_STORED_MESSAGES, true) == history);
                CHECK(target->name(DESC_THE) == name);
                CHECK(target->type == type);
                CHECK(target->hit_points == 20);
                CHECK(you.time_taken == before.time_taken);
                CHECK(you.num_turns == before.num_turns);
                CHECK(you.turn_is_over == before.turn_is_over);
                {
                    ScopedLangEn english;
                    CHECK(target->name(DESC_THE) == canonical);
                }
                CHECK(Options.language == language);
            }
        }
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "Issue 147 actual diagnostic dumps translate labels but preserve canonical data",
                 "[zh-translation][issue147][morgue][protocol]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order, {"piety_info", "dlua_errors"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    unwind_var<vector<CLuaError>> restore_errors(dlua_errors);
    issue149_player();
    you.max_level = 9;
    you.religion = GOD_TROG;
    auto &conducts = you.piety_info.conduct_info_by_god[GOD_TROG][1];
    map<conduct_type, string> canonical;
    for (int i = 0; i < NUM_CONDUCTS; ++i)
    {
        const auto conduct = static_cast<conduct_type>(i);
        canonical[conduct] = conduct_description(conduct);
        if (!canonical[conduct].empty())
        {
            conducts.piety_from_conducts[conduct] = 42.0f;
            conducts.conducts_count[conduct] = 17;
        }
    }
    const auto original_piety = conducts.piety_from_conducts;
    const auto original_counts = conducts.conducts_count;
    dlua_errors.clear();
    CLuaError error;
    error.message = "dlua test failure: Kill Living [source.lua:42]";
    error.stack_trace = "stack traceback:\n  source.lua:42: in function 'Kill Demon'";
    dlua_errors.push_back(error);
    const string name = "catch2-issue147-diagnostics-" + to_string(getpid());
    unwinder cleanup([name]() {
        unlink_u((name + ".txt").c_str());
        unlink_u((name + ".lst").c_str());
    });
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        // An ordinary living-character dump still hides numeric piety;
        // the diagnostic header and raw error remain available.
        you.wizard = false;
        you.suppress_wizard = false;
        REQUIRE(dump_char(name, true, false));
        {
            ifstream live_file(name + ".txt");
            REQUIRE(live_file.good());
            const string live_dump((istreambuf_iterator<char>(live_file)), istreambuf_iterator<char>());
            CHECK(live_dump.find(T_("Piety from conduct\n")) == string::npos);
            CHECK(live_dump.find(string(T_("DLua errors:\n")) + error.message + "\n" + error.stack_trace + "\n") != string::npos);
        }
        // full_id permits the real post-game numeric piety section without
        // broadening its normal living-character information gate.
        REQUIRE(dump_char(name, true, true));
        ifstream file(name + ".txt");
        REQUIRE(file.good());
        const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        const string title = T_("DLua errors:\n");
        CHECK(dump.find(title + error.message + "\n" + error.stack_trace + "\n") != string::npos);
        if (language == lang_t::ZH)
        {
            CHECK(title != "DLua errors:\n");
            CHECK(contains_non_ascii(title));
        }
        const size_t diagnostics = dump.find(title);
        REQUIRE(diagnostics != string::npos);
        const string piety_dump = dump.substr(0, diagnostics);
        for (const auto &entry : canonical)
        {
            CHECK(conduct_description(entry.first) == entry.second);
            if (entry.second.empty())
                continue;
            const string displayed = C_("piety conduct", entry.second.c_str());
            CAPTURE(language, entry.second, displayed);
            if (language == lang_t::ZH)
            {
                CHECK(displayed != entry.second);
                CHECK(contains_non_ascii(displayed));
            }
            // Exercise both production conduct tables, including their values
            // and totals, rather than formatting a substitute table in a test.
            const string prefix = make_stringf("%20s ", displayed.c_str());
            const size_t gain = piety_dump.find(prefix);
            REQUIRE(gain != string::npos);
            CHECK(piety_dump.substr(gain, piety_dump.find('\n', gain) - gain).find("42") != string::npos);
            const size_t count = piety_dump.find(prefix, gain + prefix.size());
            REQUIRE(count != string::npos);
            CHECK(piety_dump.substr(count, piety_dump.find('\n', count) - count).find("17") != string::npos);
        }
        CHECK(conducts.piety_from_conducts == original_piety);
        CHECK(conducts.conducts_count == original_counts);
        REQUIRE(dlua_errors.size() == 1);
        CHECK(dlua_errors[0].message == error.message);
        CHECK(dlua_errors[0].stack_trace == error.stack_trace);
        CHECK(Options.language == language);
    }
}


TEST_CASE("trunk sync: new Lua bindings retain English identities",
          "[zh-translation][trunk-sync][lua-protocol]")
{
    init_properties();
    init_spell_descs();
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        unwind_var<player> restore_player(you);
        issue149_player();
        you.mutation[MUT_CLARITY] = 1;
        you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_NO_SPELL;
        int result = clua.execstring(
            "assert(you.channelled_spell() == nil, 'idle channel identity'); "
            "local found = false; for _, value in ipairs(you.passives()) do "
            "if value == 'clarity' then found = true end end; "
            "assert(found, 'canonical passive identity')");
        INFO(clua.error);
        REQUIRE(result == 0);
        CHECK(Options.language == language);
        const auto displayed = player_passive_effects();
        CHECK(find(displayed.begin(), displayed.end(), string(T_("clarity"))) != displayed.end());
        if (language == lang_t::ZH)
            CHECK(string(T_("clarity")) != "clarity");
        you.attribute[ATTR_CHANNELLED_SPELL] = SPELL_SEARING_RAY;
        result = clua.execstring(
            "assert(you.channelled_spell() == 'Searing Ray', 'canonical channel identity')");
        INFO(clua.error);
        REQUIRE(result == 0);
        CHECK(Options.language == language);
        CHECK(you.attribute[ATTR_CHANNELLED_SPELL] == SPELL_SEARING_RAY);
    }
}

TEST_CASE("playtest: timed indomitable display preserves duration identity",
          "[zh-translation][playtest-fixes][status]")
{
    init_duration_index();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        for (int duration : {100, 3350})
        {
            you.duration[DUR_INDOMITABLE] = duration;
            status_info displayed;
            REQUIRE(fill_status_info(DUR_INDOMITABLE, displayed));
            CHECK(displayed.light_text
                  == make_stringf(T_("Indom (%d)"), duration / 100));
            CHECK(displayed.short_text
                  == make_stringf(T_("indomitable (%d)"), duration / 100));
            CHECK(displayed.db_key == "Indom");
            CHECK(displayed.short_db_key
                  == make_stringf("indomitable (%d)", duration / 100));
            CHECK(duration_by_name("Indom") == DUR_INDOMITABLE);
            CHECK(you.duration[DUR_INDOMITABLE] == duration);
            const string light = displayed.light_text;
            const string short_text = displayed.short_text;
            if (language == lang_t::ZH)
            {
                CHECK(light != make_stringf("Indom (%d)", duration / 100));
                CHECK(short_text != make_stringf("indomitable (%d)", duration / 100));
                ScopedLangEn protocol_language;
                status_info english;
                REQUIRE(fill_status_info(DUR_INDOMITABLE, english));
                CHECK(english.light_text == make_stringf("Indom (%d)", duration / 100));
                CHECK(english.short_text == displayed.short_db_key);
            }
            i18n_cache_clear();
            CHECK(displayed.light_text == light);
            CHECK(displayed.short_text == short_text);
            CHECK(Options.language == language);
        }
        you.duration[DUR_INDOMITABLE] = 0;
        status_info inactive;
        CHECK_FALSE(fill_status_info(DUR_INDOMITABLE, inactive));
    }
}

TEST_CASE("playtest: autofight formats localized caught states in production Lua",
          "[zh-translation][playtest-fixes][autofight]")
{
    unwind_var<player> restore_player(you);
    CLua lua;
    lua.init_libraries();
    REQUIRE(lua.execstring("chk_lua_option = {}") == 0);
    REQUIRE(lua.execfile("clua/autofight.lua", true) == 0);
    REQUIRE(lua.execstring(
        "caught_messages = {}; "
        "crawl.mpr = function(message) table.insert(caught_messages, message) end; "
        "function verify_caught(expected, held) "
        "  assert(you.caught() == held); caught_messages = {}; "
        "  assert(autofight_check_preconditions(true) == false); "
        "  assert(#caught_messages == 1 and caught_messages[1] == expected); "
        "  assert(autofight_check_preconditions(false) == true); "
        "  AUTOFIGHT_CAUGHT = true; "
        "  assert(autofight_check_preconditions(true) == true); "
        "  AUTOFIGHT_CAUGHT = false; assert(#caught_messages == 1); "
        "end") == 0);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        for (bool net : {false, true})
        {
            you.attribute[ATTR_HELD] = 1;
            if (net)
                you.props[NET_IS_REAL_KEY] = true;
            else
                you.props.erase(NET_IS_REAL_KEY);
            const string held = held_status(&you);
            const string expected = make_stringf(T_("You are %s!"), held.c_str());
            if (language == lang_t::ZH)
                CHECK(expected != "You are " + held + "!");
            INFO(lua.error);
            REQUIRE(lua.callfn("verify_caught", "ss", expected.c_str(), held.c_str()));
            CHECK(you.caught());
            CHECK(you.caught_by() == (net ? CAUGHT_NET : CAUGHT_WEB));
            CHECK(Options.language == language);
        }
        you.attribute[ATTR_HELD] = 0;
        REQUIRE(lua.execstring(
            "caught_messages = {}; assert(you.caught() == nil); "
            "assert(autofight_check_preconditions(true) == true); "
            "assert(#caught_messages == 0)") == 0);
    }
}

TEST_CASE("playtest: Trogs Hand activation localizes its full message",
          "[zh-translation][playtest-fixes][trog]")
{
    unwind_var<player> restore_player(you);
    unwind_var<bool> started(crawl_state.game_started, false);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        issue149_player();
        const string expected = string(T_("Your skin crawls.")) + "\n"
                                + T_("You feel resolute.") + "\n";
        msgwin_temporary_mode temporary;
        unwinder clear_messages([]() { msgwin_clear_temporary(); });
        msg::tee capture;
        trog_do_trogs_hand(30);
        const string emitted = formatted_string::parse_string(capture.get_store()).tostring();
        CHECK(emitted == expected);
        if (language == lang_t::ZH)
            CHECK(emitted.find("Your skin crawls.") == string::npos);
        CHECK(you.duration[DUR_TROGS_HAND] > 0);
        CHECK(you.duration[DUR_TROGS_HAND] <= 100 * BASELINE_DELAY);
        CHECK(Options.language == language);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest: piety rank notes reorder complete display text",
                 "[zh-translation][playtest-fixes][piety-note]")
{
    unwind_var<player> restore_player(you);
    issue149_player();
    for (god_type god : {GOD_TROG, GOD_USKAYAW})
        for (int rank : {1, 3, 6})
        {
            const Note note(NOTE_PIETY_RANK, god, rank);
            const string stars(rank, '*');
            const string chinese = "对" + god_name(god) + "的虔诚等级达到了"
                                   + stars + "。";
            CHECK(note.describe(false, false) == chinese);
            {
                EnTranslationFixture english;
                CHECK(note.describe(false, false)
                      == "Reached " + stars + " piety under " + god_name(god));
            }
            CHECK(note.describe(false, false) == chinese);
            // The saved note retains enum/rank identities and no localized name.
            CHECK(note.type == NOTE_PIETY_RANK);
            CHECK(note.first == god);
            CHECK(note.second == rank);
            CHECK(note.name.empty());
            CHECK(note.desc.empty());
        }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest: maximum resource notes localize whole sentences",
                 "[zh-translation][playtest-fixes][resource-note]")
{
    unwind_var<player> restore_player(you);
    issue149_player();
    for (NOTE_TYPES type : {NOTE_MAXHP_CHANGE, NOTE_MAXMP_CHANGE})
        for (int maximum : {1, 25, 123})
        {
            const Note note(type, maximum);
            const string chinese = (type == NOTE_MAXHP_CHANGE
                ? "生命上限达到了" : "法力上限达到了") + to_string(maximum) + "。";
            CHECK(note.describe(false, false) == chinese);
            {
                EnTranslationFixture english;
                CHECK(note.describe(false, false) == "Reached " + to_string(maximum)
                      + (type == NOTE_MAXHP_CHANGE ? " max health" : " max magic points"));
            }
            CHECK(note.describe(false, false) == chinese);
            CHECK(note.type == type);
            CHECK(note.first == maximum);
            CHECK(note.second == 0);
            CHECK(note.name.empty());
            CHECK(note.desc.empty());
        }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest: hive talisman scaling table translates dynamic labels",
                 "[zh-translation][playtest-fixes][form-table]")
{
    // Production startup establishes a UTF-8 CTYPE; Catch's minimal main does
    // not. The real column composer needs Unicode display-cell widths.
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() {
        setlocale(LC_CTYPE, saved_locale.c_str());
    });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    unwind_var<player> restore_player(you);
    unwind_var<bool> game_started(crawl_state.game_started, false);
    issue149_player();
    item_def item;
    item.base_type = OBJ_TALISMANS;
    item.sub_type = TALISMAN_HIVE;
    item.quantity = 1;
    item.flags = ISFLAG_IDENTIFIED;
    const string chinese = get_item_description(item);
    CAPTURE(chinese);
    CHECK(chinese.find("法力再生") != string::npos);
    CHECK(chinese.find("蜜蜂数") != string::npos);
    CHECK(chinese.find("MP Regen") == string::npos);
    CHECK(chinese.find("# of Bees") == string::npos);
    {
        EnTranslationFixture english;
        const string original = get_item_description(item);
        CHECK(original.find("MP Regen") != string::npos);
        CHECK(original.find("# of Bees") != string::npos);
    }
    CHECK(get_item_description(item) == chinese);
    CHECK(item.sub_type == TALISMAN_HIVE);
    CHECK(you.form == transformation::none);
}

TEST_CASE("playtest: blocked autofire and failed targets translate production Lua messages",
          "[zh-translation][playtest-fixes][autofight]")
{
    CLua lua;
    lua.init_libraries();
    REQUIRE(lua.execstring("chk_lua_option = {}") == 0);
    REQUIRE(lua.execfile("clua/autofight.lua", true) == 0);
    // Use the real attack/get_target/attack_fire control flow. Perception and
    // aiming are deterministic doubles: one visible target and a blocked shot.
    // This does not simulate monster placement, beam tracing or a game turn.
    REQUIRE(lua.execstring(R"lua(
        local ranged = true
        local aims = 0
        local messages = {}
        you = {
            hp = function() return 100, 100 end,
            confused = function() return false end,
            caught = function() return nil end,
            los = function() return 2 end,
            reach_range = function() return 1 end,
            see_cell_no_trans = function() return true end,
            see_cell_solid_see = function() return false end,
            has_good_stab = function() return false end,
        }
        items = {equipped_at = function()
            return {is_ranged = ranged, is_melded = false}
        end}
        local target = {
            name = function() return "yak" end,
            is_damage_immune = function() return false end,
            is_safe = function() return false end,
            is_constricting_you = function() return false end,
            stabbability = function() return 0 end,
            damage_level = function() return 0 end,
            threat = function() return 1 end,
            is = function() return false end,
        }
        monster = {get_monster_at = function() return target end}
        autofight = {
            is_piercing = function() return false end,
            is_candidate_for_attack = function(x, y) return x == 2 and y == 0 end,
            best_aim = function() aims = aims + 1; return 0, 0 end,
        }
        crawl.mpr = function(message) table.insert(messages, message) end
        crawl.do_commands = function() error("unexpected action") end
        crawl.do_targeted_command = function() error("unexpected shot") end
        function verify_unreachable(expected)
            for _, use_ranged in ipairs({true, false}) do
                ranged = use_ranged
                AUTOFIGHT_FORCE_FIRE = not ranged
                for i = 1, 3 do
                    aims = 0
                    messages = {}
                    attack(true, true)
                    assert(#messages == 1 and messages[1] == expected)
                    assert(aims == (ranged and 1 or 0))
                end
            end
        end
    )lua") == 0);
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture translation(language, language == lang_t::ZH ? "zh" : nullptr);
        const char* expected = language == lang_t::ZH
            ? "视线内没有可到达的目标！" : "No reachable target in view!";
        INFO(lua.error);
        REQUIRE(lua.callfn("verify_unreachable", "s", expected));
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Trunk starting skill notes localize display and preserve identity",
                 "[zh-translation][trunk-sync][notes]")
{
    unwind_var<player> restore_player(you);
    issue149_player();
    const Note note(NOTE_START_SKILL, SK_FIGHTING, 3);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        CHECK(note.describe(false, false, true)
              == (language == lang_t::ZH ? "初始格斗技能等级为3。"
                                        : "Started with skill level 3 in Fighting"));
        CHECK(note.type == NOTE_START_SKILL);
        CHECK(note.first == SK_FIGHTING);
        CHECK(note.second == 3);
        for (bool enabled : {false, true})
        {
            unwind_var<bool> visible(Options.note_starting_skills, enabled);
            CHECK(note.hidden() == !enabled);
        }
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest round4: action dump localizes labels without changing counts",
                 "[zh-translation][playtest-round4][morgue][tier-b2c]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_monsters();
    init_spell_descs();
    unwind_var<player> restore_player(you);
    unwind_var<uint32_t> restore_level_state(env.level_state, 0);
    unwind_var<vector<string>> order(Options.dump_order, {"action_counts"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    issue149_player();
    you.experience_level = you.max_level = 3;
    count_action(CACT_FIRE, WPN_SHORTBOW);
    count_action(CACT_INVOKE, ABIL_USKAYAW_STOMP);
    count_action(CACT_INVOKE, ABIL_USKAYAW_LINE_PASS);
    count_action(CACT_MELEE, WPN_SPEAR);
    count_action(CACT_MELEE, UNRAND_WYRMBANE);
    count_action(CACT_MELEE, UNRAND_DARK_MAUL);
    count_action(CACT_EVOKE, UNRAND_WUCAD_MU);
    count_action(CACT_EVOKE, MISC_CONDENSER_VANE, OBJ_MISCELLANY);
    item_def vane;
    vane.base_type = OBJ_MISCELLANY;
    vane.sub_type = MISC_CONDENSER_VANE;
    vane.quantity = 1;
    expend_xp_evoker(vane.sub_type);
    REQUIRE(evoker_charges(vane.sub_type) == 0);
    const auto original_counts = you.action_count;
    const string filename = "catch2-playtest-round4-actions-" + to_string(getpid());
    unwinder cleanup([filename]() {
        unlink_u((filename + ".txt").c_str());
        unlink_u((filename + ".lst").c_str());
    });
    for (lang_t language : {lang_t::ZH, lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const bool zh = language == lang_t::ZH;
        CHECK(cannot_evoke_item_reason(&vane) == (zh ? "凝云风标目前处于休眠状态。"
                                                   : "The condenser vane is presently inert."));
        REQUIRE(dump_char(filename, true));
        ifstream file(filename + ".txt");
        REQUIRE(file.good());
        const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        INFO(dump);
        if (language == lang_t::ZH)
        {
            CHECK(dump.find("射击:") != string::npos);
            CHECK(dump.find("火焰:") == string::npos);
            CHECK(dump.find("重踏") != string::npos);
            CHECK(dump.find("穿行") != string::npos);
            CHECK(dump.find("Stomp") == string::npos);
            CHECK(dump.find("Line Pass") == string::npos);
            CHECK(string(T_("Fire")) == "火焰");
            CHECK(dump.find("长矛") != string::npos);
            CHECK(dump.find("战锤") != string::npos);
            CHECK(dump.find("吴卡德") != string::npos);
            CHECK(dump.find("凝云风标") != string::npos);
            CHECK(dump.find("Condenser vane") == string::npos);
            CHECK(dump.find("Lance") == string::npos);
            CHECK(dump.find("Maul") == string::npos);
        }
        else
        {
            CHECK(dump.find("Fire:") != string::npos);
            CHECK(dump.find("Stomp") != string::npos);
            CHECK(dump.find("Line Pass") != string::npos);
            CHECK(dump.find("Lance") != string::npos);
            CHECK(dump.find("Maul") != string::npos);
            CHECK(dump.find("Crystal ball of W") != string::npos);
            CHECK(dump.find("Condenser vane") != string::npos);
        }
        int action_rows = 0;
        for (const string &line : split_string("\n", dump, false))
        {
            const size_t separator = line.find(" ||");
            if (separator == string::npos || line.find("----") != string::npos)
                continue;
            if (line.find(':') == string::npos && line.find("         ") != 0)
                continue;
            CHECK(strwidth(line.substr(0, separator)) == 26);
            ++action_rows;
        }
        CHECK(action_rows == 8);
        const size_t spear = dump.find(language == lang_t::ZH ? "长矛" : "Spear");
        const size_t lance = dump.find(language == lang_t::ZH ? "骑枪" : "Lance");
        REQUIRE(spear != string::npos);
        REQUIRE(lance != string::npos);
        CHECK((spear < lance ? dump.find('\n', spear) < lance
                             : dump.find('\n', lance) < spear));
        REQUIRE(you.action_count.size() == original_counts.size());
        for (const auto &entry : original_counts)
        {
            const auto it = you.action_count.find(entry.first);
            REQUIRE(it != you.action_count.end());
            for (int xl = 0; xl < 27; ++xl)
                CHECK(it->second[xl] == entry.second[xl]);
        }
        CHECK(ability_name(ABIL_USKAYAW_STOMP, true) == "Stomp");
        CHECK(ability_name(ABIL_USKAYAW_LINE_PASS, true) == "Line Pass");
    }
}


TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest round4 related: dump tables align localized labels by columns",
                 "[zh-translation][playtest-round4-related][morgue]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    init_properties();
    init_monsters();
    unwind_var<player> restore_player(you);
    unwind_var<vector<string>> order(Options.dump_order,
        {"turns_by_place", "xp_by_level", "piety_info"});
    unwind_var<string> directory(Options.morgue_dir, ".");
    issue149_player();
    you.max_level = 3;
    auto &conduct = you.piety_info.conduct_info_by_god[GOD_TROG][1];
    conduct.conducts_count[DID_KILL_LIVING] = 2;
    conduct.piety_from_conducts[DID_KILL_LIVING] = 3;
    const string filename = "catch2-playtest-round4-tables-" + to_string(getpid());
    unwinder cleanup([filename]() {
        unlink_u((filename + ".txt").c_str());
        unlink_u((filename + ".lst").c_str());
    });
    for (lang_t language : {lang_t::ZH, lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        REQUIRE(dump_char(filename, true, true));
        ifstream file(filename + ".txt");
        REQUIRE(file.good());
        const string dump((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        int total_rows = 0;
        int conduct_rows = 0;
        const string label = C_("piety conduct", conduct_description(DID_KILL_LIVING).c_str());
        for (const string &line : split_string("\n", dump, false))
        {
            INFO(line);
            const size_t separator = line.find('|');
            if (separator == string::npos)
                continue;
            if (trimmed_string(line.substr(0, separator)) == T_("Total"))
            {
                const int width = strwidth(line.substr(0, separator));
                CHECK((width == 15 || width == 12));
                ++total_rows;
            }
            if (line.find(label) != string::npos)
            {
                CHECK(strwidth(line.substr(0, separator)) == 22);
                ++conduct_rows;
            }
        }
        CHECK(total_rows == 2);
        CHECK(conduct_rows == 2);
        CHECK(you.piety_info.conduct_info_by_god[GOD_TROG][1]
                  .conducts_count[DID_KILL_LIVING] == 2);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest round4: joined combat messages do not duplicate punctuation",
                 "[zh-translation][playtest-round4][messages]")
{
    unwind_var<player> restore_player(you);
    issue149_player();
    unwind_var<bool> condense(Options.msg_condense_repeats, true);
    msgwin_temporary_mode temporary;
    unwinder clear([]() { msgwin_clear_temporary(); });
    msg::tee observed;
    mpr("你勉强未命中地狱犬。");
    mpr("<darkgrey>地狱犬咬了你，但没有造成伤害。</darkgrey>");
    mprf(T_("%s%s misses %s."), "地狱犬", T_(" barely"), you.name(DESC_THE).c_str());
    const string emitted = observed.get_store();
    const string history = get_last_messages(10, true);
    INFO(emitted);
    INFO(history);
    CHECK(emitted.find("地狱犬勉强未命中你。") != string::npos);
    CHECK(emitted.find("。。") == string::npos);
    CHECK(history.find("。。") == string::npos);
}


#if defined(UNIX) && !defined(USE_TILE)
TEST_CASE_METHOD(ZhTranslationFixture,
                 "playtest round4: production wrapping counts display columns",
                 "[zh-translation][playtest-round4][console-wrap]")
{
    const string saved_locale = setlocale(LC_CTYPE, nullptr);
    unwinder restore_locale([saved_locale]() { setlocale(LC_CTYPE, saved_locale.c_str()); });
    REQUIRE(ensure_utf8_ctype());
    const auto row = GENERATE(table<int, int, const char *, int, int, bool>({
        {52, 2, "abcdefghijklmnopqrst", 72, 2, false},
        {52, 2, "地狱犬勉强未命中你。", 72, 2, false},
        {61, 2, "地狱犬勉强未命中你。", 1, 3, false},
        {61, 2, "abcdefghijklmnopqrst", 1, 3, false},
        {80, 2, "界", 3, 3, false},
        {52, 6, "地狱犬勉强未命中你。", 72, 6, false},
        {2, 2, "你勉强未命中地狱犬。<darkgrey>地狱犬咬了你，但没有造成伤害。</darkgrey>地狱犬勉强未命中你。", 72, 2, true},
    }));
    // The existing console headless backend is process-global and has no
    // leave operation. Isolate it with the same fork/wait convention used
    // by TextDB tests, without changing the parent suite's IO state.
    const pid_t child = fork();
    REQUIRE(child >= 0);
    if (child == 0)
    {
        enter_headless_mode();
        crawl_view.termp = coord_def(1, 1);
        crawl_view.termsz = coord_def(80, 24);
        crawl_view.msgp = coord_def(1, 18);
        crawl_view.msgsz = coord_def(80, 6);
        cgotoxy(get<0>(row), get<1>(row), GOTO_MSG);
        if (get<5>(row))
            formatted_string::parse_string(get<2>(row)).display();
        else
            wrapcprintf("%s", get<2>(row));
        const coord_def actual = cgetpos(GOTO_MSG);
        _exit(actual == coord_def(get<3>(row), get<4>(row)) ? 0 : 1);
    }
    int status = 0;
    REQUIRE(waitpid(child, &status, 0) == child);
    REQUIRE(WIFEXITED(status));
    CAPTURE(get<0>(row), get<1>(row), get<2>(row));
    CHECK(WEXITSTATUS(status) == 0);
}
#endif

TEST_CASE_METHOD(ZhTranslationFixture,
                 "Wyrmbane name messages and lore share its identity",
                 "[zh-translation][wyrmbane]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    you = player();
    item_def item;
    item.quantity = 1;
    const auto prior_status = get_unique_item_status(UNRAND_WYRMBANE);
    REQUIRE(make_item_unrandart(item, UNRAND_WYRMBANE));
    unwinder restore_status([&item, prior_status]() {
        set_unique_item_status(item, prior_status);
    });
    item.flags |= ISFLAG_IDENTIFIED;
    const string key = get_unrand_name_en(item);
    REQUIRE(key == "lance \"Wyrmbane\"");
    const char *message = "<green>Wyrmbane glows as a worthy foe approaches.</green>";
    const char *skewer = "<green>The lance glows as it skewers %s.</green>";
    CHECK(get_artefact_name(item) == "「屠龙者」骑枪");
    CHECK(string(T_(message)) == "<green>屠龙者在强大的敌人接近时发出光芒。</green>");
    CHECK(string(T_(skewer)) == "<green>骑枪刺穿%s时发出光芒。</green>");
    CHECK(getLongDescription(key).find("屠龙者") != string::npos);
    CHECK(getLongDescription(key).find("魔法骑枪") != string::npos);
    CHECK(getLongDescription(key).find("每当它对一条强大的龙造成致命一击，威力就会增强。")
          != string::npos);
    TranslationFixture canonical(lang_t::EN, nullptr);
    CHECK(get_artefact_name(item) == key);
    CHECK(string(T_(message)) == message);
    CHECK(string(T_(skewer)) == skewer);
    CHECK(getLongDescription(key).find("An enchanted lance") != string::npos);
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "stone stack display counts preserve identity and English quantities",
                 "[zh-translation][playtest-004][items]")
{
    init_properties();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (missile_type subtype : {MI_STONE, MI_LARGE_ROCK})
        {
            item_def item;
            item.base_type = OBJ_MISSILES;
            item.sub_type = subtype;
            item.quantity = 1;
            item.flags = ISFLAG_IDENTIFIED;
            const string basename = item.name(DESC_BASENAME);
            const string dbname = item.name(DESC_DBNAME);
            const string qualname = item.name(DESC_QUALNAME);
            item.quantity = 5;
            CHECK(item.name(DESC_DBNAME) == dbname);
            CHECK(item.name(DESC_BASENAME) == basename);
            CHECK(item.name(DESC_QUALNAME) == qualname);
            const string displayed = item.name(DESC_A);
            if (language == lang_t::ZH)
            {
                CHECK(displayed == "5块" + basename);
                CHECK(make_stringf(T_("Found %s."), displayed.c_str())
                      == "发现了5块" + basename + "。");
                CHECK(make_stringf(T_("You see here %s."), displayed.c_str())
                      == "这里有5块" + basename + "。");
                CHECK(item.name(DESC_A, false, false, false, true)
                      == "五块" + basename);
            }
            else
            {
                CHECK(displayed == (subtype == MI_STONE ? "5 stones" : "5 large rocks"));
                CHECK(item.name(DESC_A, false, false, false, true)
                      == (subtype == MI_STONE ? "five stones" : "five large rocks"));
            }
            ScopedLangEn english_identity;
            CHECK(item.name(DESC_DBNAME)
                  == (subtype == MI_STONE ? "stone" : "large rock"));
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "unarmed hit chance describes body parts independently of weapon phrasing",
                 "[zh-translation][playtest-004][descriptions]")
{
    init_properties();
    init_mut_index();
    unwind_var<player> restore_player(you);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (species_type species : {SP_HUMAN, SP_FELID, SP_OCTOPODE})
        {
            issue149_player();
            you.species = species;
            you.duration[DUR_BLIND] = 1;
            ostringstream displayed;
            describe_hit_chance(73, displayed, nullptr, true, 2);
            const string text = displayed.str();
            CHECK(text.find("73%") != string::npos);
            CHECK(text.find(you.hand_name(true)) != string::npos);
            if (language == lang_t::ZH)
            {
                CHECK(text.find("你用" + you.hand_name(true) + "攻击的命中率") != string::npos);
                CHECK(text.find("使用手") == string::npos);
            }
            else
                CHECK(text.find("% to hit with your ") != string::npos);
        }
    }
}

#ifdef USE_TILE_LOCAL
#include "tilereg-dgn.h"

TEST_CASE_METHOD(ZhTranslationFixture,
                 "local tiles dungeon tooltip translates movement and description actions",
                 "[zh-translation][playtest-004][tiles]")
{
    init_properties();
    unwind_var<player> restore_player(you);
    issue149_player();
    you.on_current_level = true;
    you.wizard_vision = true;
    you.current_vision = 8;
    you.equipment.update();
    const coord_def target = you.pos() + coord_def(1, 0);
    unwind_var<dungeon_feature_type> restore_floor(env.grid(target), DNGN_FLOOR);
    unwind_var<unsigned short> restore_monster(env.mgrid(target), NON_MONSTER);
    unwind_var<map_cell> restore_map(env.map_knowledge(target), map_cell());
    env.map_knowledge(target).set_feature(DNGN_FLOOR);
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        string displayed;
        REQUIRE(tile_dungeon_tip(target, displayed));
        CHECK(displayed == string(T_("[L-Click] Move")) + "\n" + T_("[R-Click] Describe"));
        CHECK(displayed.find(language == lang_t::ZH ? "[左键]" : "[L-Click]") != string::npos);
        if (language == lang_t::ZH)
            CHECK(displayed.find("Describe") == string::npos);
    }
}
#endif

TEST_CASE_METHOD(ZhTranslationFixture,
                 "corpse display joins species without changing persisted names",
                 "[zh-translation][playtest-round2][items]")
{
    init_monsters();
    init_properties();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (monster_type species : {MONS_BALL_PYTHON, MONS_BAT})
        {
            item_def corpse;
            corpse.base_type = OBJ_CORPSES;
            corpse.quantity = 1;
            corpse.mon_type = species;
            corpse.orig_monnum = species;
            for (int form : {CORPSE_BODY, CORPSE_SKELETON})
            {
                corpse.sub_type = form;
                const string body = T_(form == CORPSE_BODY ? "corpse" : "skeleton");
                const string name = mons_type_name(species, DESC_PLAIN);
                CHECK(corpse.name(DESC_PLAIN)
                      == name + (language == lang_t::ZH ? "" : " ") + body);
                const string identity = corpse.name(DESC_DBNAME);
                corpse.props[CORPSE_NAME_KEY] = "CustomName";
                corpse.props[CORPSE_NAME_TYPE_KEY] = static_cast<int64_t>(0);
                CHECK(corpse.name(DESC_PLAIN).find("CustomName") != string::npos);
                CHECK(get_corpse_name(corpse) == "CustomName");
                CHECK(corpse.name(DESC_DBNAME) == identity);
                corpse.props.erase(CORPSE_NAME_KEY);
                corpse.props.erase(CORPSE_NAME_TYPE_KEY);
                CHECK(corpse.orig_monnum == species);
            }
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "encounter lists keep English count spacing and join Chinese conjunctions",
                 "[zh-translation][playtest-round2][messages]")
{
    init_monsters();
    unwind_var<player> restore_player(you);
    issue149_player();
    // The production notice consumer expects already-visible monsters. Use
    // the same lightweight wizard-vision setup as the other consumer tests;
    // no allocator or dungeon cells are changed by these stack-local actors.
    you.on_current_level = true;
    you.wizard_vision = true;
    you.current_vision = LOS_DEFAULT_RANGE;
    monster kobold, rat, second_rat;
    kobold.type = MONS_KOBOLD;
    rat.type = second_rat.type = MONS_RAT;
    kobold.set_position(you.pos() + coord_def(1, 0));
    rat.set_position(you.pos() + coord_def(0, 1));
    second_rat.set_position(you.pos() + coord_def(1, 1));
    REQUIRE(you.can_see(kobold));
    REQUIRE(you.can_see(rat));
    REQUIRE(you.can_see(second_rat));
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string pair = describe_monsters_condensed({&kobold, &rat});
        if (language == lang_t::ZH)
        {
            CHECK(pair.find("和") != string::npos);
            CHECK(pair.find(' ') == string::npos);
            CHECK(describe_monsters_condensed({&rat, &second_rat}).find(' ')
                  == string::npos);
        }
        else
        {
            CHECK(pair.find(" and ") != string::npos);
            CHECK(describe_monsters_condensed({&rat, &second_rat}) == "2 rats");
        }
        CHECK(kobold.type == MONS_KOBOLD);
        CHECK(rat.type == MONS_RAT);
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "feature notes localize punctuation without rewriting saved snapshots",
                 "[zh-translation][playtest-round2][notes]")
{
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string feature = language == lang_t::ZH ? "褪色祭坛" : "a faded altar";
        const Note note(NOTE_SEEN_FEAT, 0, 0, feature + ".");
        CHECK(note.describe(false, false)
              == make_stringf(C_("feature note", "Found %s."), feature.c_str()));
        CHECK(note.name == feature + ".");
        const Note historic(NOTE_SEEN_FEAT, 0, 0, "historic feature");
        CHECK(historic.describe(false, false) == string(T_("Found ")) + historic.name);
        CHECK(historic.name == "historic feature");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "verbose score date grammar and punctuation preserve canonical xlog",
                 "[zh-translation][playtest-round2][protocol]")
{
    const string raw = "v=0.35:name=TilesReview:race=Human:cls=Fighter:xl=1:"
        "sk=Fighting:title=Adventurer:br=D:lvl=5:god=No God:ktyp=mon:"
        "killer=an orc:start=20261003120000S:end=20261003130000S";
    scorefile_entry saved;
    REQUIRE(saved.parse(raw));
    string english_birth, english_place;
    for (lang_t language : {lang_t::EN, lang_t::ZH})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string birth = saved.character_description(scorefile_entry::DDV_VERBOSE);
        const string place = saved.death_place(scorefile_entry::DDV_VERBOSE);
        if (language == lang_t::ZH)
        {
            CHECK(birth.find("2026年11月03日") < birth.find("人类战士"));
            CHECK(place.find("……") == 0);
            CHECK(place.find("。") != string::npos);
            CHECK(place.find("...") == string::npos);
            ScopedLangEn canonical;
            CHECK(saved.character_description(scorefile_entry::DDV_VERBOSE) == english_birth);
            CHECK(saved.death_place(scorefile_entry::DDV_VERBOSE) == english_place);
        }
        else
        {
            CHECK(birth.find("Began as a Human Fighter on 2026-11-03.") != string::npos);
            CHECK(place.find("... ") == 0);
            english_birth = birth;
            english_place = place;
        }
        CHECK(saved.raw_string() == raw);
        CHECK(saved.get_fields().str_field("race") == "Human");
        CHECK(saved.get_fields().str_field("cls") == "Fighter");
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "derived monster display joins suffixes and retains names and hydra head counts",
                 "[zh-translation][playtest-round3][monster-info]")
{
    init_monsters();
    const vector<pair<monster_type, const char*>> forms = {
        {MONS_ZOMBIE, "zombie"}, {MONS_DRAUGR, "draugr"},
        {MONS_SIMULACRUM, "simulacrum"}
    };
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (const auto& form : forms)
        {
            monster_info ordinary(form.first, MONS_KOBOLD);
            const string displayed = ordinary.full_name(DESC_PLAIN);
            const string species = mons_type_name(MONS_KOBOLD, DESC_PLAIN);
            const string suffix = T_(form.second);
            CHECK(displayed.find(species) != string::npos);
            CHECK(displayed.find(suffix) != string::npos);
            CHECK(displayed.find(species + " " + suffix)
                  == (language == lang_t::ZH ? string::npos : 0));
            CHECK(displayed.find(species + suffix)
                  == (language == lang_t::ZH ? 0 : string::npos));

            ordinary.mname = "Legacy Name";
            CHECK(ordinary.full_name(DESC_A).find("Legacy Name") != string::npos);
            CHECK(ordinary.proper_name() == "Legacy Name");
            CHECK(ordinary.mname == "Legacy Name");
            CHECK(ordinary.type == form.first);
            CHECK(ordinary.base_type == MONS_KOBOLD);

            monster_info hydra(form.first, MONS_HYDRA);
            for (int heads : {1, 10, 11})
            {
                hydra.num_heads = heads;
                const string name = hydra.full_name(DESC_PLAIN);
                INFO(name);
                if (language == lang_t::ZH)
                {
                    CHECK(name.find(" " + suffix) == string::npos);
                    CHECK(name.find(heads == 1 ? "（一头）"
                                    : heads == 10 ? "（十头）" : "（11头）")
                          != string::npos);
                }
                else
                {
                    CHECK(name.find(heads == 1 ? "one-headed hydra "
                                    : heads == 10 ? "ten-headed hydra "
                                                  : "11-headed hydra ") == 0);
                    CHECK(name.find(suffix) != string::npos);
                }
                CHECK(hydra.num_heads == heads);
                CHECK(hydra.base_type == MONS_HYDRA);
            }
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "prefix dart brands join Chinese names without changing lookup or terse forms",
                 "[zh-translation][playtest-round3][items]")
{
    init_properties();
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        for (special_missile_type brand : {SPMSL_POISONED, SPMSL_CURARE,
                                           SPMSL_BLINDING, SPMSL_FRENZY})
        {
            item_def dart;
            dart.base_type = OBJ_MISSILES;
            dart.sub_type = MI_DART;
            dart.brand = brand;
            dart.quantity = 1;
            dart.flags = ISFLAG_IDENTIFIED;
            const string noun = missile_name(MI_DART);
            const string modifier = missile_brand_name(dart, MBN_NAME);
            const string displayed = dart.name(DESC_PLAIN);
            CHECK(displayed.find(modifier) == 0);
            CHECK(displayed.substr(displayed.size() - noun.size()) == noun);
            CHECK(displayed.find(modifier + " " + noun)
                  == (language == lang_t::ZH ? string::npos : 0));
            CHECK(dart.name(DESC_DBNAME) == noun);
            CHECK(dart.name(DESC_BASENAME) == noun);
            const string terse = dart.name(DESC_PLAIN, true);
            CHECK(terse.find(noun) == 0);
            CHECK(terse.find(" (") != string::npos);
            CHECK(terse.find(missile_brand_name(dart, MBN_TERSE)) != string::npos);
            {
                ScopedLangEn canonical;
                CHECK(dart.name(DESC_DBNAME) == "dart");
                CHECK(dart.name(DESC_BASENAME) == "dart");
            }
            CHECK(dart.brand == brand);
            CHECK(dart.sub_type == MI_DART);
            CHECK(dart.quantity == 1);
        }
    }
}

TEST_CASE_METHOD(ZhTranslationFixture,
                 "visible monster equipment joins weapon armour and branded darts in both languages",
                 "[zh-translation][playtest-round3][equipment]")
{
    init_properties();
    init_monsters();
    // A visible monster_info inventory is the snapshot consumed by targeting
    // descriptions. Exercise the complete public producer, including the
    // weapon action, armour list, missile naming, and final conjunction.
    monster_info target(MONS_KOBOLD);
    for (mon_inv_type slot : {MSLOT_WEAPON, MSLOT_ARMOUR, MSLOT_MISSILE})
    {
        target.inv[slot].reset(new item_def);
        target.inv[slot]->quantity = 1;
        target.inv[slot]->flags = ISFLAG_IDENTIFIED;
    }
    item_def& weapon = *target.inv[MSLOT_WEAPON];
    weapon.base_type = OBJ_WEAPONS;
    weapon.sub_type = WPN_DAGGER;
    item_def& armour = *target.inv[MSLOT_ARMOUR];
    armour.base_type = OBJ_ARMOUR;
    armour.sub_type = ARM_ROBE;
    item_def& missile = *target.inv[MSLOT_MISSILE];
    missile.base_type = OBJ_MISSILES;
    missile.sub_type = MI_DART;
    missile.brand = SPMSL_CURARE;
    for (lang_t language : {lang_t::ZH, lang_t::EN})
    {
        TranslationFixture mode(language, language == lang_t::ZH ? "zh" : nullptr);
        const string displayed = get_monster_equipment_desc(target, DESC_FULL);
        CHECK(displayed.find(weapon.name(DESC_A)) != string::npos);
        CHECK(displayed.find(armour.name(DESC_A)) != string::npos);
        CHECK(displayed.find(missile.name(DESC_PLAIN)) != string::npos);
        if (language == lang_t::ZH)
        {
            const string conjunction = C_("monster equipment", " and ");
            const size_t join = displayed.find(conjunction);
            REQUIRE(join != string::npos);
            REQUIRE(join > 0);
            REQUIRE(join + conjunction.size() < displayed.size());
            CHECK(displayed[join - 1] != ' ');
            CHECK(displayed[join + conjunction.size()] != ' ');
            CHECK(displayed.find(" wielding ") == string::npos);
            CHECK(displayed.find(" and ") == string::npos);
        }
        else
        {
            CHECK(displayed.find("wielding ") != string::npos);
            CHECK(displayed.find(" and ") != string::npos);
            CHECK(displayed.find("curare-tipped darts") != string::npos);
        }
        CHECK(weapon.sub_type == WPN_DAGGER);
        CHECK(armour.sub_type == ARM_ROBE);
        CHECK(missile.sub_type == MI_DART);
        CHECK(missile.brand == SPMSL_CURARE);
        CHECK(weapon.quantity == 1);
        CHECK(armour.quantity == 1);
        CHECK(missile.quantity == 1);
        ScopedLangEn canonical;
        CHECK(weapon.name(DESC_DBNAME) == "dagger");
        CHECK(armour.name(DESC_DBNAME) == "robe");
        CHECK(missile.name(DESC_DBNAME) == "dart");
    }
}
