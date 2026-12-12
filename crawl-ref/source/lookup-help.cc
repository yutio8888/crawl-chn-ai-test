/**
 * @file
 * @brief Let the player search for descriptions of monsters, items, etc.
 **/

#include "AppHdr.h"

#include "lookup-help.h"

#include <functional>

#include "ability.h"
#include "abyss.h"
#include "artefact.h"
#include "branch.h"
#include "cio.h"
#include "colour.h"
#include "options.h"
#include "cloud.h"
#include "database.h"
#include "dbg-util.h"
#include "decks.h"
#include "describe.h"
#include "describe-god.h"
#include "directn.h"
#include "english.h"
#include "enum.h"
#include "env.h"
#include "god-menu.h"
#include "item-prop.h"
#include "item-name.h"
#include "items.h"
#include "lang-en-guard.h"
#include "libutil.h" // map_find
#include "macro.h"
#include "makeitem.h" // item_colour
#include "menu.h"
#include "message.h"
#include "mon-info.h"
#include "mon-tentacle.h"
#include "mutation.h"
#include "output.h"
#include "pattern.h"
#include "prompt.h"
#include "religion.h"
#include "rltiles/tiledef-main.h"
#include "scroller.h"
#include "skills.h"
#include "spl-book.h"
#include "spl-util.h"
#include "stringutil.h"
#include "tag-version.h"
#include "terrain.h"
#include "tile-flags.h"
#include "tilepick.h"
#include "tileview.h"
#include "ui.h"
#include "unicode.h"
#include "viewchar.h"
#include "view.h"
#include "positional_format.h"


typedef vector<string> (*keys_by_glyph)(char32_t showchar);
typedef vector<string> (*simple_key_list)();
typedef void (*db_keys_recap)(vector<string>&);
typedef MenuEntry* (*menu_entry_generator)(char letter, const string &str,
                                           string &key);
typedef function<int (const string &, const string &, string)> key_describer;

/// A set of optional functionality for lookup types.
enum class lookup_type
{
    none            = 0,
    /// append the 'type' to the db lookup (e.g. "<input> spell")
    db_suffix       = 1<<0,
    /// whether the sorting functionality should be turned off
    disable_sort    = 1<<1,
    /// whether the display menu for this has toggleable sorting
    toggleable_sort = 1<<2,
};
DEF_BITFIELD(lookup_type_flags, lookup_type);

/// A description of a lookup that the player can do. (e.g. (M)onster data)
class LookupType
{
public:
    LookupType(char _symbol, string _type, string _display_key, db_keys_recap _recap,
               db_find_filter _filter_forbid, keys_by_glyph _glyph_fetch,
               simple_key_list _simple_key_fetch,
               menu_entry_generator _menu_gen, key_describer _describer,
               lookup_type_flags _flags)
    : symbol(_symbol), type(_type), display_key(_display_key), filter_forbid(_filter_forbid),
      flags(_flags),
      simple_key_fetch(_simple_key_fetch), glyph_fetch(_glyph_fetch),
      recap(_recap), menu_gen(_menu_gen), describer(_describer)
    {
        // XXX: will crash at startup; compile-time would be better
        // also, ugh
        ASSERT(menu_gen != nullptr || type == "monster");
        ASSERT(describer != nullptr);
    }

    string prompt_string() const;
    string suffix() const;
    vector<string> matching_keys(string regex) const;
    void display_keys(vector<string> &key_list) const;

    /**
     * Does this lookup type have special support for single-character input
     * (looking up corresponding glyphs - e.g. 'o' for orc, '(' for ammo...)
     */
    bool supports_glyph_lookup() const { return glyph_fetch != nullptr; }

    /**
     * Does this lookup type return a list of keys without taking a search
     * request (e.g. branches or gods)?
     */
    bool no_search() const { return simple_key_fetch != nullptr; }

    /// Translate the deferred key only when displaying the type.
    string name() const { return C_("lookup type", display_key.c_str()); }

    bool find_description(lookup_help_type lht, string &response) const;
    int describe(const string &key, bool exact_match = false) const;
    MenuEntry* make_menu_entry(char letter, string &key) const;

public:
    /// The letter pressed to choose this (e.g. 'M'). case insensitive
    char symbol;
    /// A description of the lookup type (e.g. "monster"). case insensitive
    string type;
    /// An English deferred display key; never a cached translation.
    string display_key;
    /// a function returning 'true' if the search result corresponding to
    /// the corresponding search should be filtered out of the results
    db_find_filter filter_forbid;
    /// A set of optional functionality; see lookup_type for details
    lookup_type_flags flags;
private:
    string key_to_menu_str(const string &key) const;
    vector<string> get_desc_keys(string regex) const;

    /**
     * Does this lookup type support toggling the sort order of results?
     */
    bool toggleable_sort() const
    {
        return bool(flags & lookup_type::toggleable_sort);
    }

private:
    /// Function that fetches a list of keys, without taking arguments.
    simple_key_list simple_key_fetch;
    /// a function taking a single character & returning a list of keys
    /// corresponding to that glyph
    keys_by_glyph glyph_fetch;
    /// take the list of keys that were automatically found and fix them
    /// up if necessary
    db_keys_recap recap;
    /// take a letter & a key, return a corresponding new menu entry
    menu_entry_generator menu_gen;
    /// A function to handle describing & interacting with a given key.
    key_describer describer;
};




/**
 * What monster enum corresponds to the given Serpent of Hell name?
 *
 * @param soh_name  The name of the monster; e.g. "Serpent of Hell dis".
 * @return          The corresponding enum; e.g. MONS_SERPENT_OF_HELL_DIS.
 */
static monster_type _soh_type(string &soh_name)
{
    // If no branch or no valid branch was specified, this will be "hell", in
    // which case we default to Gehenna below.
    const string flavour = lowercase_string(soh_name.substr(soh_name.find_last_of(' ')+1));

    branch_type branch = NUM_BRANCHES;
    for (int b = BRANCH_FIRST_HELL; b <= BRANCH_LAST_HELL; ++b)
        if (ends_with(flavour, lowercase_string(branches[b].shortname)))
            branch = (branch_type)b;

    switch (branch)
    {
        case BRANCH_COCYTUS:
            return MONS_SERPENT_OF_HELL_COCYTUS;
        case BRANCH_DIS:
            return MONS_SERPENT_OF_HELL_DIS;
        case BRANCH_TARTARUS:
            return MONS_SERPENT_OF_HELL_TARTARUS;
        case BRANCH_GEHENNA:
        default:
            return MONS_SERPENT_OF_HELL;
    }
}

static bool _is_soh(string name)
{
    return starts_with(lowercase(name), "serpent of hell");
}

static string _soh_name(monster_type m_type)
{
    branch_type b = serpent_of_hell_branch(m_type);
    return make_stringf(T_("Serpent of Hell (%s)"), T_(branches[b].longname));
}

static monster_type _mon_by_name(string name)
{
    return _is_soh(name) ? _soh_type(name) : get_monster_by_name(name);
}

static string _monster_menu_name(monster_type type)
{
    return mons_species(type) == MONS_SERPENT_OF_HELL ? _soh_name(type)
                                                     : mons_type_name(type, DESC_PLAIN);
}

static bool _compare_mon_names(MenuEntry *entry_a, MenuEntry* entry_b)
{
    monster_info* a = static_cast<monster_info* >(entry_a->data);
    monster_info* b = static_cast<monster_info* >(entry_b->data);

    if (a->type == b->type)
        return false;

    string a_name = mons_type_name(a->type, DESC_PLAIN);
    string b_name = mons_type_name(b->type, DESC_PLAIN);
    return lowercase(a_name) < lowercase(b_name);
}

// Compare monsters by location-independent level, or by hitdice if
// levels are equal, or by name if both level and hitdice are equal.
static bool _compare_mon_toughness(MenuEntry *entry_a, MenuEntry* entry_b)
{
    monster_info* a = static_cast<monster_info* >(entry_a->data);
    monster_info* b = static_cast<monster_info* >(entry_b->data);

    if (a->type == b->type)
        return false;

    int a_toughness = mons_avg_hp(a->type);
    int b_toughness = mons_avg_hp(b->type);

    if (a_toughness == b_toughness)
    {
        string a_name = mons_type_name(a->type, DESC_PLAIN);
        string b_name = mons_type_name(b->type, DESC_PLAIN);
        return lowercase(a_name) < lowercase(b_name);
    }
    return a_toughness > b_toughness;
}

namespace
{
    class DescMenu : public Menu
    {
    public:
        DescMenu(int _flags, bool _toggleable_sort) : Menu(_flags, ""),
            sort_alpha(true), toggleable_sort(_toggleable_sort)
        {
            set_highlighter(nullptr);

            if (_toggleable_sort)
                toggle_sorting();

            set_prompt();
        }

        bool sort_alpha;
        bool toggleable_sort;

        void set_prompt()
        {
            string prompt = T_("Describe which? ");

            if (toggleable_sort)
            {
                if (sort_alpha)
                    prompt += T_("(CTRL-S to sort by monster toughness)");
                else
                    prompt += T_("(CTRL-S to sort by name)");
            }
            if (is_set(MF_ALLOW_FILTER))
                prompt += menu_keyhelp_cmd(CMD_MENU_SEARCH) + string(T_(" search"));
            set_title(new MenuEntry(prompt, MEL_TITLE));
        }

        bool skip_process_command(int keyin) override
        {
            if (keyin == '!')
                return true; // Gauntlet branch help hotkey
            return Menu::skip_process_command(keyin);
        }

        void sort()
        {
            if (!toggleable_sort)
                return;

            if (sort_alpha)
                ::sort(items.begin(), items.end(), _compare_mon_names);
            else
                ::sort(items.begin(), items.end(), _compare_mon_toughness);

            for (unsigned int i = 0, size = items.size(); i < size; i++)
            {
                const char letter = index_to_letter(i % 52);

                items[i]->hotkeys.clear();
                items[i]->add_hotkey(letter);
            }
        }

        void toggle_sorting()
        {
            if (!toggleable_sort)
                return;

            sort_alpha = !sort_alpha;

            sort();
            set_prompt();
        }
    };
}

static ability_type _ability_from_lookup_key(string key)
{
    if (!strip_suffix(key, " ability"))
        return ABIL_NON_ABILITY;
    return ability_by_english_name(key);
}

static string _lookup_title(const string &key, const string &suffix);

static spell_type _spell_from_lookup_key(string name)
{
    if (!strip_suffix(name, " spell"))
        return SPELL_NO_SPELL;
    return spell_by_name(name);
}

// This subtype is reserved for fixed artefacts, but has its own help entry.
static const char empty_amulet_key[] = "amulet of nothing";

static string _item_lookup_key(const string &key)
{
    const string name = lowercase_string(key);
    if (name == "sulking sword" || name == "screaming sword")
        return "singing sword";
    return key;
}

static item_def _empty_amulet_for_help()
{
    item_def amulet;
    amulet.base_type = OBJ_JEWELLERY;
    amulet.sub_type = AMU_NOTHING;
    amulet.quantity = 1;
    amulet.flags |= ISFLAG_IDENTIFIED;
    return amulet;
}

vector<string> LookupType::get_desc_keys(string regex) const
{
    vector<string> key_matches, body_matches;

    // Search by school skips regular searching.
    if (type == "spell" && starts_with(regex, "@"))
    {
        regex.erase(0, 1);
        const spschool school = school_by_name(regex);
        if (school == spschool::none)
            return {};

        for (spell_type i = SPELL_NO_SPELL; i < NUM_SPELLS; ++i)
        {
            if ((get_spell_disciplines(i) & school) && is_player_book_spell(i))
            {
                string str = lowercase_string(string(spell_english_name(i))
                                              + " spell");
                key_matches.push_back(str);
            }
        }
    }
    else
    {
        key_matches = getLongDescKeysByRegex(regex, filter_forbid);
        body_matches = getLongDescBodiesByRegex(regex, filter_forbid);
        if (Options.language != lang_t::EN && type == "item")
        {
            const bool names_only = key_matches.empty() && body_matches.empty();
            for (const string &key : item_name_list_for_zh_regex(regex))
            {
                if (names_only || !getLongDescription(key).empty())
                    key_matches.push_back(key);
            }
            const text_pattern title_pattern(regex, true);
            if (title_pattern.matches(_empty_amulet_for_help().name(DESC_DBNAME)))
                key_matches.push_back(empty_amulet_key);
        }
        else if (Options.language != lang_t::EN
                 && (type == "monster" || type == "mutation" || type == "bane"
                     || type == "spell" || type == "ability" || type == "status"
                     || ends_with(type, " Ego")))
        {
            const text_pattern title_pattern(regex, true);
            const string ending = suffix();
            for (const string &key : getLongDescKeysByRegex(ending + "$", filter_forbid))
            {
                // Match display names, but keep the English keys for menu
                // construction, enum lookup and description selection.
                string title = _lookup_title(key, ending);
                if (type == "monster")
                    title = _monster_menu_name(_mon_by_name(key));
                else if (type == "mutation")
                    title = C_("mutation", title.c_str());
                else if (type == "bane")
                {
                    const bane_type bane = bane_from_name(title);
                    if (bane != NUM_BANES)
                        title = bane_name(bane);
                }
                if (title_pattern.matches(title))
                    key_matches.push_back(key);
            }
        }

        // Draw Stack shares Nemelex's dynamic Draw description.
        if (type == "ability")
        {
            const text_pattern title_pattern(regex, true);
            if (title_pattern.matches(ability_name(ABIL_NEMELEX_DRAW_STACK, true))
                || title_pattern.matches(ability_name(ABIL_NEMELEX_DRAW_STACK)))
            {
                key_matches.emplace_back("draw stack ability");
            }
        }
    }

    // Merge all types of matches, discarding duplicates.
    vector<string> tmp = key_matches;
    tmp.insert(tmp.end(), body_matches.begin(), body_matches.end());
    if (type == "item")
        for (string &key : tmp)
            key = _item_lookup_key(key);
    sort(tmp.begin(), tmp.end());
    vector<string> all_matches;
    for (unsigned int i = 0, size = tmp.size(); i < size; i++)
        if (i == 0 || all_matches[all_matches.size() - 1] != tmp[i])
            all_matches.push_back(tmp[i]);

    return all_matches;
}

static vector<string> _get_monster_keys(char32_t showchar)
{
    vector<string> mon_keys;

    for (monster_type i = MONS_0; i < NUM_MONSTERS; ++i)
    {
        if (i == MONS_PROGRAM_BUG)
            continue;

        const monsterentry *me = get_monster_data(i);

        if (me == nullptr || me->name == nullptr || me->name[0] == '\0')
            continue;

        if (me->mc != i)
            continue;

        // Match either the default glyph or any player-remapped glyph for this monster.
        if (me->basechar != showchar && mons_char(i) != showchar)
            continue;

        if (mons_species(i) == MONS_SERPENT_OF_HELL)
        {
            mon_keys.push_back(string(me->name) + " "
                               + serpent_of_hell_flavour(i));
            continue;
        }

        if (getLongDescription(me->name).empty())
            continue;

        mon_keys.push_back(me->name);
    }

    return mon_keys;
}

static vector<string> _get_card_keys()
{
    vector<string> names;
    for (int i = 0; i < NUM_CARDS; ++i)
    {
        card_type card = static_cast<card_type>(i);
        if (!card_is_removed(card))
            names.push_back(string(card_name_en(card)) + " card");
    }
    return names;
}

static vector<string> _get_god_keys()
{
    vector<string> names;

    for (int i = GOD_NO_GOD + 1; i < NUM_GODS; i++)
    {
        god_type which_god = static_cast<god_type>(i);
#if TAG_MAJOR_VERSION == 34
        // XXX: currently disabled.
        if (which_god == GOD_PAKELLAS)
            continue;
#endif
        names.push_back(_god_name_en(which_god));
    }

    return names;
}

static vector<string> _get_branch_keys()
{
    vector<string> names;

    for (branch_iterator it; it; ++it)
    {
        // Skip unimplemented branches
        if (branch_is_unfinished(it->id))
            continue;

        names.push_back(it->shortname);
    }
    return names;
}

static vector<string> _get_cloud_keys()
{
    vector<string> names;

    for (int i = CLOUD_NONE + 1; i < NUM_CLOUD_TYPES; i++)
    {
        const cloud_type cloud = static_cast<cloud_type>(i);
        bool show = !cloud_is_removed(cloud);
#if TAG_MAJOR_VERSION == 34
        // Retain help for the legacy gloom cloud.
        show = show || cloud == CLOUD_GLOOM;
#endif
        if (show)
            names.push_back(cloud_type_name_en(cloud) + " cloud");
    }

    return names;
}

/**
 * Return a list of all skill names.
 */
static vector<string> _get_skill_keys()
{
    vector<string> names;
    for (skill_type sk = SK_FIRST_SKILL; sk < NUM_SKILLS; ++sk)
    {
        const string name = lowercase_string(skill_name_en(sk));
#if TAG_MAJOR_VERSION == 34
        if (getLongDescription(name).empty())
            continue; // obsolete skills
#endif

        names.emplace_back(name);
    }
    return names;
}

static bool _monster_filter(string key, string /*body*/)
{
    const monster_type mon_num = _mon_by_name(key);
    return mons_class_flag(mon_num, M_CANT_SPAWN)
           || mons_is_tentacle_segment(mon_num);
}

static bool _spell_filter(string key, string /*body*/)
{
    const spell_type spell = _spell_from_lookup_key(key);

    if (spell == SPELL_NO_SPELL)
        return true;

    if (get_spell_flags(spell) & spflag::testing)
        return !you.wizard;

    return false;
}

static bool _item_filter(string key, string /*body*/)
{
    if (lowercase_string(key) == empty_amulet_key)
        return false;
    item_kind ik = item_kind_by_name(key);
    return ik.base_type == OBJ_UNASSIGNED
        && !item_type_removed(ik.base_type, ik.sub_type)
        && !extant_unrandart_by_exact_name(_item_lookup_key(key));
}

static bool _feature_filter(string key, string /*body*/)
{
    return feat_by_desc(key) == DNGN_UNSEEN;
}

static bool _ability_filter(string key, string /*body*/)
{
    return _ability_from_lookup_key(lowercase_string(key)) == ABIL_NON_ABILITY;
}

static bool _status_filter(string key, string /*body*/)
{
    return !strip_suffix(lowercase(key), " status");
}

static bool _mutation_filter(string key, string /*body*/)
{
    lowercase(key);

    if (!strip_suffix(key, " mutation"))
        return true;

    // Keep form/talisman pseudo-mutations browsable: _describe_mutation()
    // falls back to their canonical TextDB bodies instead of erroring, so the
    // upstream fix for that error (hide them) is unnecessary here. Only the
    // potion entry has no real mutation description and stays hidden.
    return starts_with(key, "potion of");
}

static bool _bane_filter(string key, string /*body*/)
{
    lowercase(key);

    return !strip_suffix(key, " bane");
}

static bool _passive_filter(string key, string /*body*/)
{
    return !strip_suffix(lowercase(key), " passive");
}

static bool _weapon_ego_filter(string key, string /*body*/)
{
    lowercase(key);

    return !strip_suffix(key, " weapon ego");
}

static bool _armour_ego_filter(string key, string /*body*/)
{
    lowercase(key);

    return !strip_suffix(key, " armour ego");
}

static bool _missile_ego_filter(string key, string /*body*/)
{
    lowercase(key);

    return !strip_suffix(key, " missile ego");
}

static void _recap_mon_keys(vector<string> &keys)
{
    for (unsigned int i = 0, size = keys.size(); i < size; i++)
    {
        if (!_is_soh(keys[i]))
        {
            monster_type type = get_monster_by_name(keys[i]);
            // No "the Royal Jelly".
            keys[i] = remove_prepended_the(mons_type_name(type, DESC_PLAIN));
        }
    }
}

static void _recap_item_keys(vector<string> &keys)
{
    for (unsigned int i = 0, size = keys.size(); i < size; i++)
    {
        const int unrand_idx = extant_unrandart_by_exact_name(keys[i]);
        if (unrand_idx)
            keys[i] = get_unrand_entry(unrand_idx)->name; // fix capitalization
    }
}

static void _recap_feat_keys(vector<string> &keys)
{
    for (unsigned int i = 0, size = keys.size(); i < size; i++)
    {
        dungeon_feature_type type = feat_by_desc(keys[i]);
        if (type == DNGN_ENTER_SHOP)
            keys[i] = "A shop";
        else
            keys[i] = feature_description(type, "", DESC_A, NUM_BRANCHES);
    }
}

/**
 * Make a basic, no-frills ?/<foo> menu entry.
 *
 * @param letter    The letter for the entry. (E.g. 'e' for the fifth entry.)
 * @param str       A processed string for the entry. (E.g. "Blade".)
 * @param key       The raw database key for the entry. (E.g. "blade card".)
 * @return          A new menu entry.
 */
static MenuEntry* _simple_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = new MenuEntry(str, MEL_ITEM, 1, letter);
    me->data = &key;
    return me;
}

static MenuEntry* _ego_menu_gen(char letter, const string& str, string& key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);
    me->text = uppercase_first(ego_title_for_display(key));
    return me;
}

/**
 * Generate a ?/M entry.
 *
 * @param letter      The letter for the entry. (E.g. 'e' for the fifth entry.)
 * @param str         A processed string for the entry. (E.g. "Blade".)
 * @param mslot[out]  A space in memory to store a fake monster.
 * @return            A new menu entry.
 */
static MenuEntry* _monster_menu_gen(char letter, const string &str,
                                    monster_info &mslot)
{
    // Create and store fake monsters, so the menu code will
    // have something valid to refer to.
    monster_type m_type = _mon_by_name(str);
    const string name = _monster_menu_name(m_type);

    monster_type base_type = MONS_NO_MONSTER;
    // HACK: Set an arbitrary humanoid monster as base type.
    if (mons_class_is_derived(m_type))
        base_type = MONS_GOBLIN;

    monster_info fake_mon(m_type, base_type);
    fake_mon.props[FAKE_MON_KEY] = true;

    mslot = fake_mon;

#ifndef USE_TILE_LOCAL
    int colour = fake_mon.colour();
    if (colour == BLACK)
        colour = LIGHTGREY;

    string prefix = "(<";
    prefix += colour_to_str(colour);
    prefix += ">";
    prefix += stringize_glyph(mons_char(m_type));
    prefix += "</";
    prefix += colour_to_str(colour);
    prefix += ">) ";

    const string title = prefix + name;
#else
    const string &title = name;
#endif

    // NOTE: MonsterMenuEntry::get_tiles() takes care of setting
    // up a fake weapon when displaying a fake dancing weapon's
    // tile.
    return new MonsterMenuEntry(title, &mslot, letter);
}

static bool _make_item_fake_unrandart(item_def &item, int unrand_index)
{
    // fill in the item info without marking the unrand as actually generated
    // use API rather than unwinds so that sanity checks don't need to be
    // duplicated
    const auto prior_status = get_unique_item_status(unrand_index);
    unwind_var<uint8_t> octo(you.octopus_king_rings, 0x0); // easier to do unconditionally
    item.quantity = 1;
    const bool r = make_item_unrandart(item, unrand_index);
    set_unique_item_status(item, prior_status);
    return r;
}

/**
 * Generate a ?/I menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _item_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);
    item_def item;
    item_kind kind = item_kind_by_name(key);
    if (key == empty_amulet_key)
        item = _empty_amulet_for_help();
    else if (kind.base_type == OBJ_UNASSIGNED)
        _make_item_fake_unrandart(item, extant_unrandart_by_exact_name(key));
    else
    {
        ScopedLangEn en;
        get_item_by_name(&item, key.c_str(), kind.base_type);
    }
    item_colour(item);
    me->text = item.name(DESC_PLAIN, !is_unrandom_artefact(item));
    tileidx_t idx = tileidx_item(item);
    tileidx_t base_item = tileidx_known_base_item(idx);
    if (base_item)
        me->add_tile(tile_def(base_item));
    me->add_tile(tile_def(idx));
    return me;
}

/**
 * Generate a ?/F menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _feature_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = new MenuEntry(str, MEL_ITEM, 1, letter);
    me->data = &key;

    const dungeon_feature_type feat = feat_by_desc(str);
    if (feat)
    {
        const tileidx_t idx = tileidx_feature_base(feat);
        me->add_tile(tile_def(idx));
    }

    return me;
}

/**
 * Generate a ?/G menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _god_menu_gen(char /*letter*/, const string &/*str*/, string &key)
{
    GodMenuEntry* me = new GodMenuEntry(str_to_god(key));
    me->data = &key;
    return me;
}

/**
 * Generate a ?/A menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _ability_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const ability_type ability = _ability_from_lookup_key(key);
    if (ability != ABIL_NON_ABILITY)
        me->add_tile(tile_def(tileidx_ability(ability)));

    return me;
}

/**
 * Generate a ?/C menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _card_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);
    me->add_tile(tile_def(TILEG_NEMELEX_CARD));
    const card_type c = name_to_card(str);
    if (c != NUM_CARDS)
        me->text = card_name(c);
    return me;
}

/**
 * Generate a ?/S menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _spell_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const spell_type spell = _spell_from_lookup_key(key);
    if (spell != SPELL_NO_SPELL)
    {
        me->text = spell_title(spell);
        me->add_tile(tile_def(tileidx_spell(spell)));
    }
    me->colour = is_player_spell(spell) ? WHITE
                                        : DARKGREY; // monster-only

    return me;
}

/**
 * Generate a ?/K menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _skill_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const skill_type skill = str_to_skill_safe(str);
    me->add_tile(tile_def(tileidx_skill(skill, TRAINING_ENABLED)));
    me->text = skill_name(skill);

    return me;
}

/**
 * Generate a ?/B menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _branch_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const branch_type branch = branch_by_shortname(str);
    int hotkey = branches[branch].travel_shortcut;
    me->hotkeys = {hotkey, tolower_safe(hotkey)};
    me->add_tile(tile_def(tileidx_branch(branch)));
    me->text = T_(branches[branch].longname);

    return me;
}

static cloud_type _cloud_from_lookup_key(string key)
{
    ASSERT(ends_with(key, " cloud"));
    strip_suffix(key, " cloud");
    const cloud_type cloud = cloud_name_to_type(key);
    ASSERT(cloud != CLOUD_NONE);
    return cloud;
}

/**
 * Generate a ?/L menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _cloud_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const cloud_type cloud = _cloud_from_lookup_key(key);
    me->text = cloud_type_name(cloud);

    cloud_struct fake_cloud;
    fake_cloud.type = cloud;
    fake_cloud.decay = 1000;
    me->colour = element_colour(get_cloud_colour(fake_cloud), fake_cloud.pos);

    cloud_info fake_cloud_info;
    fake_cloud_info.type = cloud;
    fake_cloud_info.colour = me->colour;
    const tileidx_t idx = tileidx_cloud(fake_cloud_info);
    me->add_tile(tile_def(idx));

    return me;
}

/**
 * Generate a ?/U menu entry. (ref. _simple_menu_gen()).
 */
static MenuEntry* _mut_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const mutation_type mut = mutation_from_name(str, false);
    if (mut == NUM_MUTATIONS)
        return me;

    // Override display text with T_()'d Chinese name (Issue 51 pattern).
    me->text = mutation_name(mut);

    const tileidx_t tile = get_mutation_tile(mut);
    if (tile)
        me->add_tile(tile_def(tile + mutation_max_levels(mut) - 1));

    return me;
}

/**
 * Generate a ?/N menu entry. (ref. _mut_menu_gen).
 */
static MenuEntry* _bane_menu_gen(char letter, const string &str, string &key)
{
    MenuEntry* me = _simple_menu_gen(letter, str, key);

    const bane_type bane = bane_from_name(str.c_str());
    if (bane == NUM_BANES)
        return me;

    // Override display text with T_()'d Chinese name (Issue 51 pattern).
    me->text = bane_name(bane, false);

    return me;
}


/**
 * How should this type be expressed in the prompt string?
 *
 * @return The 'type', with the first instance of the 'symbol' found &
 *          replaced with an uppercase version surrounded by parens
 *          e.g. "monster", 'm' -> "(M)onster"
 */
string LookupType::prompt_string() const
{
    string prompt_str = lowercase_string(type);
    const size_t symbol_pos = prompt_str.find(tolower_safe(symbol));
    ASSERT(symbol_pos != string::npos);

    prompt_str.replace(symbol_pos, 1, make_stringf(T_("(%c)"), toupper_safe(symbol)));
    return prompt_str;
}

/**
 * A suffix to be appended to the provided search string when looking for
 * db info.
 *
 * @return      An appropriate suffix for types that need them (e.g.
 *              " cards"); otherwise "".
 */
string LookupType::suffix() const
{
    if (flags & lookup_type::db_suffix)
        return " " + type;
    return "";
}

/**
 * Get a list of string corresponding to the given regex.
 */
vector<string> LookupType::matching_keys(string regex) const
{
    vector<string> key_list;

    if (no_search())
        key_list = simple_key_fetch();
    else if (strwidth(regex) == 1 && supports_glyph_lookup())
    {
        char32_t c;
        utf8towc(&c, &regex[0]);
        key_list = glyph_fetch(c);
    }
    else
        key_list = get_desc_keys(regex);

    if (recap != nullptr)
        (*recap)(key_list);

    return key_list;
}

static string _mons_desc_key(monster_type type)
{
    // Use raw English DB name (me->name) so the key survives a
    // round-trip through _describe_monster -> _mon_by_name, which
    // only matches English entries in Mon_Name_Cache. No
    // remove_prepended_the needed — raw DB names never have "the".
    const monsterentry *me = get_monster_data(type);
    const string name = (me && me->name) ? string(me->name) : "program bug";
    if (mons_species(type) == MONS_SERPENT_OF_HELL)
        return name + " " + serpent_of_hell_flavour(type);
    return name;
}

/**
 * Build a menu listing the given keys, and allow the player to interact
 * with them.
 */
void LookupType::display_keys(vector<string> &key_list) const
{
    DescMenu desc_menu(MF_SINGLESELECT | MF_ANYPRINTABLE | MF_ALLOW_FORMATTING
                | MF_USE_TWO_COLUMNS | MF_ARROWS_SELECT | MF_INIT_HOVER
                | (type == "god" ? MF_ALLOW_FILTER : 0), toggleable_sort());
    desc_menu.set_tag("description");

    // XXX: ugh
    const bool doing_mons = type == "monster";
    vector<monster_info> monster_list(key_list.size());
    int letter_i = 0;
    for (unsigned int i = 0, size = key_list.size(); i < size; i++)
    {
        const char letter = index_to_letter(letter_i % 52);
        string &key = key_list[i];
        // XXX: double ugh
        auto *entry = doing_mons
            ? _monster_menu_gen(letter, key_to_menu_str(key), monster_list[i])
            : make_menu_entry(letter, key);

        if (!entry)
            continue;
        desc_menu.add_entry(entry);
        letter_i++;
    }

    desc_menu.sort();

    desc_menu.on_single_selection = [this, doing_mons](const MenuEntry& item)
    {
        ASSERT(item.hotkeys.size() >= 1);

        string key;

        if (doing_mons)
        {
            monster_info* mon = (monster_info*) item.data;
            key = _mons_desc_key(mon->type);
        }
        else
            key = *((string*) item.data);

        describe(key);
        return true;
    };

    while (true)
    {
        const auto selected = desc_menu.show();
        // Regex selection returns the matching entry from Menu::show().
        if (type == "god" && !selected.empty())
            describe(*static_cast<const string *>(selected.front()->data));

        if (toggleable_sort() && desc_menu.getkey() == CONTROL('S'))
            desc_menu.toggle_sorting();
        else
            break;
    }
}

/**
 * Generate a description menu entry for the given key.
 *
 * @param letter    The letter with which the entry should be labeled.
 * @param key       The key for the entry.
 * @return          A pointer to a new MenuEntry object.
 */
MenuEntry* LookupType::make_menu_entry(char letter, string &key) const
{
    ASSERT(menu_gen);
    return menu_gen(letter, key_to_menu_str(key), key);
}

static string _status_lookup_title(const string &name)
{
    if (const char* exact = i18n_source_lookup_exact("status", name.c_str()))
        return exact;

    // A progress tier may share the base status's display name.
    const size_t base_end = name.find_last_not_of('+');
    if (base_end != string::npos && base_end + 1 < name.size())
    {
        const string base = name.substr(0, base_end + 1);
        const string translated = C_("status", base.c_str());
        if (translated != base)
            return translated + name.substr(base_end + 1);
    }

    return C_("status", name.c_str());
}

static string _lookup_title(const string &key, const string &suffix)
{
    if (ends_with(suffix, " Ego"))
        return uppercase_first(ego_title_for_display(key));

    string title = key;
    if (strip_suffix(title, suffix))
    {
        if (suffix == " spell")
        {
            const spell_type spell = _spell_from_lookup_key(key);
            if (spell != SPELL_NO_SPELL)
                return spell_title(spell);
        }
        else if (suffix == " ability")
        {
            const ability_type ability = _ability_from_lookup_key(key);
            if (ability != ABIL_NON_ABILITY)
                return ability_name(ability);
        }
        else if (suffix == " status")
            title = _status_lookup_title(title);
        else if (suffix == " passive")
            title = T_(title.c_str());
    }
    return uppercase_first(title);
}

/**
 * Turn a DB string into a nice menu title.
 *
 * @param key       The key in question. (E.g. "blade card").
 * @return          A nicer string. (E.g. "Blade").
 */
string LookupType::key_to_menu_str(const string &key) const
{
    return _lookup_title(key, suffix());
}

/**
 * Handle describing & interacting with a given key.
 * @return the last key pressed.
 */
int LookupType::describe(const string &key, bool exact_match) const
{
    const string footer
        = exact_match ? make_stringf(T_("This entry is an exact match for '%s'. To see non-exact matches, press space."), key.c_str())
        : "";
    return describer(key, suffix(), footer);
}

static describe_info _key_description(const string &key, const string &suffix,
                                      const string &footer,
                                      const string &extra_info,
                                      const string &override_title)
{
    describe_info inf;
    inf.quote = getQuoteString(key);
    inf.body << getLongDescription(key) << extra_info;
    inf.title = override_title.empty() ? _lookup_title(key, suffix) : override_title;
    inf.footer = footer;
    return inf;
}

/**
 * Describe the thing with the given name.
 *
 * @param key           The name of the thing in question.
 * @param suffix        A suffix to trim from the key when making the title.
 * @param footer        A footer to append to the end of descriptions.
 * @param extra_info    Extra info to append to the database description.
 * @return              The keypress the user made to exit.
 */
static int _describe_key(const string &key, const string &suffix,
                         string footer, const string &extra_info,
                         const tile_def *tile = nullptr,
                         const string &override_title = "")
{
    const describe_info inf = _key_description(key, suffix, footer, extra_info,
                                               override_title);
    return show_description(inf, tile);
}

/**
 * Describe the thing with the given name.
 *
 * @param key       The name of the thing in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_generic(const string &key, const string &suffix,
                             string footer)
{
    return _describe_key(key, suffix, footer, "");
}

static map<monster_type, monster_type> draconian_job_to_colour =
{
    { MONS_DRACONIAN_STORMCALLER,   MONS_WHITE_DRACONIAN },
    { MONS_DRACONIAN_MONK,          MONS_GREEN_DRACONIAN },
    { MONS_DRACONIAN_SHIFTER,       MONS_PURPLE_DRACONIAN },
    { MONS_DRACONIAN_ANNIHILATOR,   MONS_YELLOW_DRACONIAN },
    { MONS_DRACONIAN_KNIGHT,        MONS_BLACK_DRACONIAN },
    { MONS_DRACONIAN_SCORCHER,      MONS_RED_DRACONIAN }
};

/**
 * Describe & allow examination of the monster with the given name.
 *
 * @param key       The name of the monster in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_monster(const string &key, const string &suffix,
                             string footer)
{
    const monster_type mon_num = _mon_by_name(key);
    ASSERT(mon_num != MONS_PROGRAM_BUG);
    // Don't attempt to get more information on ghost demon
    // monsters, as the ghost struct has not been initialised, which
    // will cause a crash. Similarly for derived monsters, since
    // they require a base monster.
    if (mons_is_ghost_demon(mon_num) || mons_class_is_derived(mon_num))
        return _describe_generic(key, suffix, footer);

    monster_type base_type = MONS_NO_MONSTER;
    if (mons_is_draconian_job(mon_num))
    {
        // Classed draconians have a fixed colour per job since 0.28
        const auto colour_it = draconian_job_to_colour.find(mon_num);
        if (colour_it != draconian_job_to_colour.end())
            base_type = colour_it -> second;
        else
        {
            // Might be better to show all possible combinations rather than
            // picking one at random as this does?
            base_type = random_draconian_monster_species();
        }
    }
    monster_info mi(mon_num, base_type);
    // Avoid slime creature being described as "buggy"
    if (mi.type == MONS_SLIME_CREATURE)
        mi.slime_size = 1;
    mi.props[FAKE_MON_KEY] = true;
    return describe_monster(mi, footer);
}


/**
 * Describe the spell with the given name.
 *
 * @param key       The name of the spell in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_spell(const string &key, const string &/*suffix*/,
                             string /*footer*/)
{
    const spell_type spell = _spell_from_lookup_key(key);
    ASSERT(spell != SPELL_NO_SPELL);
    describe_spell(spell);
    return 0;
}

static int _describe_skill(const string &key, const string &suffix,
                             string /*footer*/)
{
    string skill_name = key;
    if (!strip_suffix(skill_name, suffix))
        skill_name = key.substr(0, key.size() - suffix.size());
    const skill_type skill = skill_from_name(skill_name.c_str());
    describe_skill(skill);
    return 0;
}

static int _describe_ability(const string &key, const string &/*suffix*/,
                             string /*footer*/)
{
    describe_ability(_ability_from_lookup_key(key));
    return 0;
}

/**
 * Describe the card with the given name.
 *
 * @param key       The name of the card in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_card(const string &key, const string &suffix,
                           string footer)
{
    string card_name = key;
    if (!strip_suffix(card_name, suffix))
        card_name = key.substr(0, key.size() - suffix.size());
    card_type card = name_to_card(card_name);
    if (card == NUM_CARDS)
        card = name_to_card(key);
    ASSERT(card != NUM_CARDS);
#ifdef USE_TILE
    tile_def tile = tile_def(TILEG_NEMELEX_CARD);
    return _describe_key(key, suffix, footer, which_decks(card) + "\n", &tile);
#else
    return _describe_key(key, suffix, footer, which_decks(card) + "\n");
#endif
}

static describe_info _cloud_description(const string &key, const string &suffix,
                                        const string &footer, cloud_type cloud)
{
    const string extra = cloud_is_removed(cloud)
        ? T_("This cloud appeared in earlier versions of Crawl.")
        : extra_cloud_info(cloud);
    return _key_description(key, suffix, footer, extra,
                            uppercase_first(cloud_type_name(cloud)));
}

/**
 * Describe the cloud with the given name.
 *
 * @param key       The name of the cloud in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_cloud(const string &key, const string &suffix,
                           string footer)
{
    const cloud_type cloud = _cloud_from_lookup_key(key);
    const describe_info info = _cloud_description(key, suffix, footer, cloud);
#ifdef USE_TILE
    cloud_info fake_cloud_info;
    fake_cloud_info.type = cloud;
    const tileidx_t idx = tileidx_cloud(fake_cloud_info);
    tile_def tile = tile_def(idx);
    return show_description(info, &tile);
#else
    return show_description(info);
#endif
}

static bool _get_lookup_item(item_def &item, const string &name)
{
    if (lowercase_string(name) == empty_amulet_key)
    {
        item = _empty_amulet_for_help();
        return true;
    }
    if (get_item_by_exact_name(item, name.c_str()))
        return true;
    const int unrand_idx = extant_unrandart_by_exact_name(_item_lookup_key(name));
    return unrand_idx && _make_item_fake_unrandart(item, unrand_idx);
}

/**
 * Describe the item with the given name.
 *
 * @param key       The name of the item in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_item(const string &key, const string &suffix,
                           string /*footer*/)
{
    string item_name = key;
    if (!strip_suffix(item_name, suffix))
        item_name = key.substr(0, key.size() - suffix.size());
    item_def item;
    if (!_get_lookup_item(item, item_name))
    {
        ui::error(make_stringf(T_("Unable to get item '%s' by name"), key.c_str()));
        return 0;
    }
    describe_item_popup(item);
    return 0;
}

static int _describe_feature(const string &key, const string &suffix,
                             string /*footer*/)
{
    string feat_name = key;
    if (!strip_suffix(feat_name, suffix))
        feat_name = key.substr(0, key.size() - suffix.size());
    const dungeon_feature_type feat = feat_by_desc(feat_name);
    describe_feature_type(feat);
    return 0;
}

/**
 * Describe the god with the given name.
 *
 * @param key       The name of the god in question.
 * @return          0.
 */
static int _describe_god(const string &key, const string &/*suffix*/,
                          string /*footer*/)
{
    const god_type which_god = str_to_god(key);
    ASSERT(which_god != GOD_NO_GOD);
    describe_god(which_god);

    return 0; // no exact matches for gods, so output doesn't matter
}

static string _branch_transit_runes(branch_type br)
{
    if (br != BRANCH_VAULTS && br != BRANCH_ZOT)
        return "";

    string desc;
    const bool exit = br == BRANCH_VAULTS;
    const int num_runes = br == BRANCH_ZOT ? ZOT_ENTRY_RUNES : 1;
    return make_stringf_p(exit
        ? T_("\n\nThis branch can only be exited while carrying at least %1$d rune%2$s of Zot.")
        : T_("\n\nThis branch can only be entered while carrying at least %1$d rune%2$s of Zot."),
        num_runes, num_runes > 1 ? "s" : "");
}

static string _branch_depth(branch_type br)
{
    string desc;
    const int depth = branches[br].numlevels;

    // Abyss depth is explained in the description.
    if (br == BRANCH_ABYSS)
    {
        desc = make_stringf(T_("\n(If you entered the Abyss now, you could be "
                            "pulled as deep as Abyss:%d.)"), abyss_default_depth(true));
    }
    if (depth > 1 && br != BRANCH_ABYSS)
    {
        desc = make_stringf(T_("\n\nThis %s is %d levels deep."),
                            br == BRANCH_ZIGGURAT ? T_("portal")
                                                  : T_("branch"),
                            depth);
    }

    return desc;
}

static string _branch_location(branch_type br)
{
    string desc;
    const branch_type parent = branches[br].parent_branch;
    const int min = branches[br].mindepth;
    const int max = branches[br].maxdepth;

    // Ziggurat locations are explained in the description.
    if (parent != NUM_BRANCHES && br != BRANCH_ZIGGURAT)
    {
        const char* parent_name = T_(branches[parent].longname);
        if (min == max)
        {
            if (branches[parent].numlevels == 1)
            {
                desc = make_stringf_p(
                        T_("\n\nThe entrance to this branch can be found in %s."),
                        parent_name);
            }
            else
                desc = make_stringf_p(
                        T_("\n\nThe entrance to this branch can be found on level %d of %s."),
                        min, parent_name);
        }
        else
            desc = make_stringf_p(
                    T_("\n\nThe entrance to this branch can be found between levels %d and %d of %s."),
                    min, max, parent_name);
    }

    return desc;
}

static string _branch_subbranches(branch_type br)
{
    string desc;
    vector<string> subbranch_names;

    for (branch_iterator it; it; ++it)
        if (it->parent_branch == br && !branch_is_unfinished(it->id))
            subbranch_names.push_back(T_(it->longname));

    // Lair's random branches are explained in the description.
    if (!subbranch_names.empty() && br != BRANCH_LAIR)
    {
        desc += make_stringf(subbranch_names.size() > 1
            ? T_("\n\nThis branch contains the entrances to %s.")
            : T_("\n\nThis branch contains the entrance to %s."),
            comma_separated_line(begin(subbranch_names), end(subbranch_names),
                C_("branch entrance list", " and "),
                C_("branch entrance list", ", ")).c_str());
    }

    return desc;
}

/**
 * Describe the branch with the given name.
 *
 * @param key       The name of the branch in question.
 * @param suffix    A suffix to trim from the key when making the title.
 * @param footer    A footer to append to the end of descriptions.
 * @return          The keypress the user made to exit.
 */
static int _describe_branch(const string &key, const string &suffix,
                            string footer)
{
    string branch_name = key;
    if (!strip_suffix(branch_name, suffix))
        branch_name = key.substr(0, key.size() - suffix.size());
    const branch_type branch = branch_by_shortname(branch_name);
    ASSERT(branch != NUM_BRANCHES);

    string info = "";
    const string noise_desc = branch_noise_desc(branch);
    if (!noise_desc.empty())
        info += "\n\n" + noise_desc;

    info += _branch_location(branch)
            + _branch_transit_runes(branch)
            + _branch_depth(branch)
            + _branch_subbranches(branch)
            + "\n\n"
            + branch_rune_desc(branch, false);

    tile_def tile = tile_def(tileidx_branch(branch));
    const string branch_title = T_(branches[branch].shortname);
    return _describe_key(key, suffix, footer, info, &tile, branch_title);
}

static int _describe_mutation(const string &key, const string &suffix,
                              string footer)
{
    string mutation_name = key;
    if (!strip_suffix(mutation_name, suffix))
        mutation_name = key.substr(0, key.size() - suffix.size());
    const mutation_type mutation = mutation_from_name(mutation_name.c_str(),
                                                      false);
    if (mutation == NUM_MUTATIONS)
    {
        // Form and other pseudo-mutations have canonical TextDB keys but no
        // mutation enum. Use the generic body display for those help entries.
        if (!getLongDescription(key).empty())
        {
            return _describe_key(key, suffix, footer, "", nullptr,
                                 uppercase_first(T_(mutation_name.c_str())));
        }
        ui::error(make_stringf(T_("Unable to get '%s' by name"), key.c_str()));
        return 0;
    }
    describe_mutation(mutation);
    return 0;
}

static int _describe_bane(const string &key, const string &suffix,
                          string /*footer*/)
{
    string bane_name = key;
    if (!strip_suffix(bane_name, suffix))
        bane_name = key.substr(0, key.size() - suffix.size());
    const bane_type bane = bane_from_name(bane_name.c_str());
    if (bane == NUM_BANES)
    {
        ui::error(make_stringf(T_("Unable to get '%s' by name"), key.c_str()));
        return 0;
    }
    describe_bane(bane);
    return 0;
}

static int _describe_weapon_ego(const string &key, const string &suffix,
                                string /*footer*/)
{
    const string weapon_ego_name = key.substr(0, key.size() - suffix.size());
    const brand_type wpn = weapon_ego_from_name(weapon_ego_name.c_str());
    if (wpn == NUM_SPECIAL_WEAPONS)
    {
        ui::error(make_stringf(T_("Unable to get '%s' by name"), key.c_str()));
        return 0;
    }
    describe_weapon_ego(wpn);
    return 0;
}

static special_armour_type _armour_ego_from_lookup_key(const string &key,
                                                       const string &suffix)
{
    const string armour_ego_name = key.substr(0, key.size() - suffix.size());
    return armour_ego_from_name(armour_ego_name.c_str());
}

static int _describe_armour_ego(const string &key, const string &suffix,
                               string /*footer*/)
{
    const special_armour_type arm = _armour_ego_from_lookup_key(key, suffix);
    if (arm == NUM_SPECIAL_ARMOURS)
    {
        ui::error(make_stringf(T_("Unable to get '%s' by name"), key.c_str()));
        return 0;
    }
    describe_armour_ego(arm);
    return 0;
}

static int _describe_missile_ego(const string &key, const string &suffix,
                                 string /*footer*/)
{
    const string missile_ego_name = key.substr(0, key.size() - suffix.size());
    const special_missile_type msl = missile_ego_from_name(missile_ego_name.c_str());
    if (msl == NUM_SPECIAL_MISSILES)
    {
        ui::error(make_stringf(T_("Unable to get '%s' by name"), key.c_str()));
        return 0;
    }
    describe_missile_ego(msl);
    return 0;
}

/// All types of ?/ queries the player can enter.
static const vector<LookupType> lookup_types = {
    LookupType('M', "monster", NC_("lookup type", "monster"), nullptr, _monster_filter,
               _get_monster_keys, nullptr, nullptr,
               _describe_monster, lookup_type::toggleable_sort),
    LookupType('S', "spell", NC_("lookup type", "spell"), nullptr, _spell_filter,
               nullptr, nullptr, _spell_menu_gen,
               _describe_spell, lookup_type::db_suffix),
    LookupType('K', "skill", NC_("lookup type", "skill"), nullptr, nullptr,
               nullptr, _get_skill_keys, _skill_menu_gen,
               _describe_skill, lookup_type::none),
    LookupType('A', "ability", NC_("lookup type", "ability"), nullptr, _ability_filter,
               nullptr, nullptr, _ability_menu_gen,
               _describe_ability, lookup_type::db_suffix),
    LookupType('C', "card", NC_("lookup type", "card"), nullptr, nullptr,
               nullptr, _get_card_keys, _card_menu_gen,
               _describe_card, lookup_type::db_suffix),
    LookupType('I', "item", NC_("lookup type", "item"), _recap_item_keys, _item_filter,
               item_name_list_for_glyph, nullptr, _item_menu_gen,
               _describe_item, lookup_type::none),
    LookupType('F', "feature", NC_("lookup type", "feature"), _recap_feat_keys, _feature_filter,
               nullptr, nullptr, _feature_menu_gen,
               _describe_feature, lookup_type::none),
    LookupType('G', "god", NC_("lookup type", "god"), nullptr, nullptr,
               nullptr, _get_god_keys, _god_menu_gen,
               _describe_god, lookup_type::none),
    LookupType('B', "branch", NC_("lookup type", "branch"), nullptr, nullptr,
               nullptr, _get_branch_keys, _branch_menu_gen,
               _describe_branch, lookup_type::disable_sort),
    LookupType('L', "cloud", NC_("lookup type", "cloud"), nullptr, nullptr,
               nullptr, _get_cloud_keys, _cloud_menu_gen,
               _describe_cloud, lookup_type::db_suffix),
    LookupType('P', "passive", NC_("lookup type", "passive"), nullptr, _passive_filter,
               nullptr, nullptr, _simple_menu_gen,
               _describe_generic, lookup_type::db_suffix),
    LookupType('T', "status", NC_("lookup type", "status"), nullptr, _status_filter,
               nullptr, nullptr, _simple_menu_gen,
               _describe_generic, lookup_type::db_suffix),
    LookupType('U', "mutation", NC_("lookup type", "mutation"), nullptr, _mutation_filter,
               nullptr, nullptr, _mut_menu_gen,
               _describe_mutation, lookup_type::db_suffix),
    LookupType('N', "bane", NC_("lookup type", "bane"), nullptr, _bane_filter,
               nullptr, nullptr, _bane_menu_gen,
               _describe_bane, lookup_type::db_suffix),
    // XXX: Capitalise "Ego" when it's the second word in the menu
    // titles that use it, so that it matches when the first word is
    // capitalised, and so that the default settings in
    // dat/defaults/menu_colours.txt don't colour the menu titles green
    // just for containing "ego".
    LookupType('W', "weapon Ego", NC_("lookup type", "weapon Ego"), nullptr, _weapon_ego_filter,
               nullptr, nullptr, _ego_menu_gen,
               _describe_weapon_ego, lookup_type::db_suffix),
    LookupType('R', "armour Ego", NC_("lookup type", "armour Ego"), nullptr, _armour_ego_filter,
               nullptr, nullptr, _ego_menu_gen,
               _describe_armour_ego, lookup_type::db_suffix),
    LookupType('E', "missile Ego", NC_("lookup type", "missile Ego"), nullptr, _missile_ego_filter,
               nullptr, nullptr, _ego_menu_gen,
               _describe_missile_ego, lookup_type::db_suffix),
};

/**
 * Build a mapping from LookupTypes' symbols to the objects themselves.
 */
static map<char, const LookupType*> _build_lookup_type_map()
{
    ASSERT(lookup_types.size() == NUM_LOOKUP_HELP_TYPES);
    map<char, const LookupType*> lookup_map;
    for (auto &lt : lookup_types)
        lookup_map[lt.symbol] = &lt;
    return lookup_map;
}
static const map<char, const LookupType*> _lookup_types_by_symbol
    = _build_lookup_type_map();

/// Return the display name (localized in ZH mode) for the given lookup type.
string lookup_help_type_name(lookup_help_type lht)
{
    ASSERT(lht >= 0 && lht < NUM_LOOKUP_HELP_TYPES);
    return C_("lookup type", lookup_types[lht].display_key.c_str());
}

/// Return the hotkey character for the given lookup type.
char lookup_help_type_shortcut(lookup_help_type lht)
{
    ASSERT(lht >= 0 && lht < NUM_LOOKUP_HELP_TYPES);
    return lookup_types[lht].symbol;
}

/**
 * Prompt the player for a search string for the given lookup type.
 *
 * @param lookup_type  The LookupType in question (e.g. monsters, items...)
 * @param err[out]     Will be set to a non-empty string if the user failed to
 *                     provide a string.
 * @return             A search string, if one was provided; else "".
 */
static string _prompt_for_regex(const LookupType &lookup_type, string &err)
{
    const string type_name = lookup_type.name();
    const string extra = lookup_type.supports_glyph_lookup() ?
        make_stringf_p(T_(" Enter a single letter to list %s displayed by that"
                     " symbol."), type_name.c_str())
        : lookup_type.type == "spell" ? T_("Preface with '@' to search by school.")
        : "";
    const string prompt = make_stringf_p(
         T_("Describe %s; partial names and regexps are fine.%s\n"
         "Describe what? "),
         type_name.c_str(), extra.c_str());

    char buf[80];
    if (msgwin_get_line(prompt, buf, sizeof(buf)) || buf[0] == '\0')
    {
        err = T_("Okay, then.");
        return "";
    }

    const string regex = strlen(buf) == 1 ? buf : trimmed_string(buf);
    return regex;
}

static bool _exact_lookup_match(const LookupType &lookup_type,
                                const string &regex)
{
    if (lookup_type.no_search())
        return false; // no search, no exact match

    if (lookup_type.supports_glyph_lookup() && strwidth(regex) == 1)
        return false; // glyph search doesn't have the concept

    if (lookup_type.filter_forbid && (*lookup_type.filter_forbid)(regex, ""))
        return false; // match found, but incredibly illegal to display

    return !getLongDescription(regex + lookup_type.suffix()).empty();
}

// Shared by the interactive menu and non-interactive lookup callers.
vector<string> lookup_help_matching_keys(lookup_help_type lht, const string &regex,
                                         bool *exact_match)
{
    ASSERT(lht >= 0 && lht < NUM_LOOKUP_HELP_TYPES);
    const auto &lookup = lookup_types[lht];
    if (exact_match)
        *exact_match = _exact_lookup_match(lookup, regex);
    return lookup.matching_keys(regex);
}

describe_info lookup_help_text_entry_for_test(lookup_help_type lht, string key,
                                              string &label,
                                              string *selected_key)
{
    ASSERT(lht == LOOKUP_HELP_STATUS || lht == LOOKUP_HELP_PASSIVE
           || lht == LOOKUP_HELP_SPELL || lht == LOOKUP_HELP_CLOUD
           || lht == LOOKUP_HELP_ABILITY || lht == LOOKUP_HELP_GOD
           || lht == LOOKUP_HELP_ITEM || lht == LOOKUP_HELP_ARMOUR_EGO);
    const auto &lookup = lookup_types[lht];
    const unique_ptr<MenuEntry> entry(lookup.make_menu_entry('a', key));
    label = entry->text;
    const string &description_key = *static_cast<const string *>(entry->data);
    if (selected_key)
        *selected_key = description_key;
    if (lht == LOOKUP_HELP_ABILITY)
        return get_ability_description(_ability_from_lookup_key(description_key));
    if (lht == LOOKUP_HELP_GOD)
        return get_god_description(str_to_god(description_key));
    if (lht == LOOKUP_HELP_SPELL)
    {
        describe_info inf;
        get_spell_desc(_spell_from_lookup_key(description_key), inf);
        return inf;
    }
    if (lht == LOOKUP_HELP_CLOUD)
    {
        return _cloud_description(description_key, lookup.suffix(), "",
                                  _cloud_from_lookup_key(description_key));
    }
    if (lht == LOOKUP_HELP_ITEM)
    {
        item_def item;
        describe_info inf;
        if (_get_lookup_item(item, description_key))
        {
            get_item_desc(item, inf);
            inf.quote = get_item_popup_quote(item);
        }
        return inf;
    }
    if (lht == LOOKUP_HELP_ARMOUR_EGO)
    {
        return get_armour_ego_description(
            _armour_ego_from_lookup_key(description_key, lookup.suffix()));
    }
    return _key_description(description_key, lookup.suffix(), "", "", "");
}

/**
 * Check if the provided keylist is invalid; if so, return the reason why.
 *
 * @param key_list      The list of keys to be checked before display.
 * @param type          The singular name of the things being listed.
 * @param regex         The search term that was used to fetch this list.
 * @param by_symbol     Whether the search is by regex or by glyph.
 * @return              A reason why the list is invalid, if it is
 *                      (e.g. "No monsters with symbol '👻'."),
 *                      or the empty string if the list is valid.
 */
static string _keylist_invalid_reason(const vector<string> &key_list,
                                      const string &type_name,
                                      const string &regex,
                                      bool by_symbol)
{
    if (key_list.empty())
    {
        if (by_symbol)
        {
            return make_stringf_p(T_("No %s with symbol '%s'."),
                                  type_name.c_str(), regex.c_str());
        }
        return make_stringf_p(T_("No matching %s for search string '%s'."),
            type_name.c_str(), regex.c_str());
    }

    // we're good!
    return "";
}

static void _show_type_response(string response)
{
    // possibly overkill, but this renders very reliably
    formatted_scroller fs(FS_EASY_EXIT);
    fs.set_more();
    fs.add_text(response);
    fs.show();
}

bool find_description_of_type(lookup_help_type lht)
{
    ASSERT(lht >= 0 && lht < NUM_LOOKUP_HELP_TYPES);
    string response;
    bool done = lookup_types[lht].find_description(lht, response);
    if (!response.empty() && response != "Okay, then.") // TODO: ...
        _show_type_response(response);
    return done;
}

/**
 * Run an iteration of ?/ for the given lookup type.
 *
 * @param response[out]   A response to input, to print before the next iter.
 * @return                true if the ?/ loop should continue
 *                        false if it should return control to the caller
 */
bool LookupType::find_description(lookup_help_type lht, string &response) const
{
    const bool want_regex = !no_search();
    const string regex = want_regex ?
                         _prompt_for_regex(*this, response) :
                         "";

    if (!response.empty())
        return true;

    // not actually sure how to trigger this branch...
    if (want_regex && regex.empty())
    {
        response = "Description must contain at least one non-space.";
        return true;
    }

    // Try to get an exact match first.
    bool exact_match = false;
    vector<string> key_list = lookup_help_matching_keys(lht, regex, &exact_match);

    const bool by_symbol = supports_glyph_lookup() && strwidth(regex) == 1;
    response = _keylist_invalid_reason(key_list, name(),
                                       regex, by_symbol);
    if (!response.empty())
        return true;

    if (key_list.size() == 1)
    {
        describe(key_list[0]);
        return true;
    }

    if (exact_match && describe(regex, true) != ' ')
        return true;

    if (!(flags & lookup_type::disable_sort))
        sort(key_list.begin(), key_list.end());

    display_keys(key_list);
    return true;
}

class LookupHelpMenu : public Menu
{
public:
    class LookupHelpMenuEntry : public MenuEntry
    {
    public:
        LookupHelpMenuEntry(lookup_help_type lht)
        : MenuEntry(make_stringf("(%c) %s",
                    toupper_safe(lookup_help_type_shortcut(lht)),
                    lookup_help_type_name(lht).c_str()),
                    MEL_ITEM, 1, tolower(lookup_help_type_shortcut(lht))),
          typ(lht)
        {
            // TODO: tiles!
        }

        lookup_help_type typ;
    };

    LookupHelpMenu(command_type where_from=CMD_NO_CMD)
        : Menu(MF_SINGLESELECT | MF_ALLOW_FORMATTING
                | MF_ARROWS_SELECT | MF_WRAP),
          back_cmd(where_from)
    {
        action_cycle = Menu::CYCLE_NONE;
        menu_action  = Menu::ACT_EXECUTE;
        set_title(new MenuEntry(T_("Lookup information about:"), MEL_TITLE));
        on_single_selection = [](const MenuEntry& item)
        {
            const LookupHelpMenuEntry *lhme
                        = dynamic_cast<const LookupHelpMenuEntry *>(&item);
            if (!lhme)
                return false; // back button
            find_description_of_type(lhme->typ);
            return true;
        };
    }

    void fill_entries()
    {
        clear();
        // XX `?/esc` doesn't go back to the main help menu, possibly should
        const string back = back_cmd == CMD_GAME_MENU
                                ? T_("Back to game menu")
                                : T_("Exit help lookup");
        auto back_button = new MenuEntry(back, MEL_ITEM, 1, CK_ESCAPE);
        if (back_cmd != CMD_NO_CMD)
            back_button->add_tile(tileidx_command(back_cmd));

        for (int i = FIRST_LOOKUP_HELP_TYPE; i < NUM_LOOKUP_HELP_TYPES; ++i)
            add_entry(new LookupHelpMenuEntry((lookup_help_type)i));

        add_entry(new MenuEntry("", MEL_SUBTITLE));
        add_entry(back_button);
    }

    vector<MenuEntry *> show(bool reuse_selections = false) override
    {
        fill_entries();
        cycle_hover();
        return Menu::show(reuse_selections);
    }

private:
    command_type back_cmd;
};

void keyhelp_query_descriptions(command_type where_from)
{
    rng::generator rng(rng::UI);

    // force a sequence point
    {
        LookupHelpMenu m(where_from);
        m.show();
    }
}
