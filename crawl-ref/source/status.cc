#include "AppHdr.h"

#include "status.h"

#include "ability.h"

#include "art-enum.h" // bearserk
#include "artefact.h"
#include "branch.h"
#include "colour.h"
#include "positional_format.h"
#include "database.h"
#include "dungeon.h" // DESCENT_STAIRS_KEY
#include "duration-type.h"
#include "env.h"
#include "evoke.h"
#include "fight.h" // weapon_cleaves
#include "item-prop.h"
#include "lang-en-guard.h"
#include "level-state-type.h"
#include "mon-abil.h"
#include "mutation.h"
#include "options.h"
#include "orb.h" // orb_limits_translocation in fill_status_info
#include "player-stats.h"
#include "religion.h"
#include "spl-damage.h" // COUPLING_TIME_KEY
#include "state.h" // crawl_state
#include "stringutil.h"
#include "unicode.h"
#include "throw.h"
#include "transform.h"
#include "traps.h"
#include "xom.h"
#include "zot.h" // bezotting_level

#include "duration-data.h"
#include "database.h"

static int duration_index[NUM_DURATIONS];

void init_duration_index()
{
    COMPILE_CHECK(ARRAYSZ(duration_data) == NUM_DURATIONS);
    for (int i = 0; i < NUM_DURATIONS; ++i)
        duration_index[i] = -1;

    for (unsigned i = 0; i < ARRAYSZ(duration_data); ++i)
    {
        duration_type dur = duration_data[i].dur;
        ASSERT_RANGE(dur, 0, NUM_DURATIONS);
        // Catch redefinitions.
        ASSERT(duration_index[dur] == -1);
        duration_index[dur] = i;
    }
}

static const duration_def* _lookup_duration(duration_type dur)
{
    ASSERT_RANGE(dur, 0, NUM_DURATIONS);
    if (duration_index[dur] == -1)
        return nullptr;
    else
        return &duration_data[duration_index[dur]];
}

const char *duration_name(duration_type dur)
{
    return _lookup_duration(dur)->name();
}

duration_type duration_by_name(const string &name)
{
    string match_str = lowercase_string(name);
    for (int i = 0; i < NUM_DURATIONS; i++)
    {
        const duration_def& def = duration_data[i];

        string light_text = def.light_text;
        string short_text = def.short_text;
        string name_text  = def.name_text;

        lowercase(light_text);
        lowercase(short_text);
        lowercase(name_text);

        if (match_str == short_text
            || match_str == name_text
            || match_str == light_text
            || light_text.find(match_str) != string::npos
            || short_text.find(match_str) != string::npos
            || name_text.find(match_str) != string::npos)
        {
            return def.dur;
        }
    }
    return NUM_DURATIONS;
}

/**
 * Vector of all durations with flag
 *
 */
vector<duration_type> all_duration_with_flag(uint64_t flag)
{
    vector<duration_type> durations_with_flag = {};
    for (int i = 0; i < NUM_DURATIONS; i++)
    {
        duration_type type = (duration_type) duration_index[i];
        const duration_def* def = _lookup_duration(type);
        if (def && def->duration_has_flag(flag)) {
            durations_with_flag.push_back(type);
        }
    }
    return durations_with_flag;
}

bool duration_dispellable(duration_type dur)
{
    return _lookup_duration(dur)->duration_has_flag(D_DISPELLABLE);
}

bool duration_negative(duration_type dur)
{
    return _lookup_duration(dur)->duration_has_flag(D_NEGATIVE);
}

bool duration_extended_by_attacks(duration_type dur)
{
    return _lookup_duration(dur)->duration_has_flag(D_ATTACK_EXTENDED);
}

static int _bad_ench_colour(int lvl, int orange, int red)
{
    if (lvl >= red)
        return RED;
    else if (lvl >= orange)
        return LIGHTRED;

    return YELLOW;
}

static int _dur_colour(int exp_colour, bool expiring)
{
    if (expiring)
        return exp_colour;
    else
    {
        switch (exp_colour)
        {
        case GREEN:
            return LIGHTGREEN;
        case BLUE:
            return LIGHTBLUE;
        case MAGENTA:
            return LIGHTMAGENTA;
        case LIGHTGREY:
            return WHITE;
        default:
            return exp_colour;
        }
    }
}

// Keep the English @: key for Lua even when the short text is localized.
static void _set_short_status(status_info& inf, const char* key)
{
    if (inf.short_db_key.empty())
        inf.short_db_key = key;
    inf.short_text = C_("status", key);
}

static void _mark_expiring(status_info& inf, bool expiring)
{
    inf.is_expiring = expiring;
    if (expiring)
    {
        if (!inf.short_text.empty())
            inf.short_text += T_(" (expiring)");
        if (!inf.long_text.empty())
            inf.long_text = string(T_("Expiring: ")) + inf.long_text;
    }
}

/**
 * Populate a status_info struct from the duration_data struct corresponding
 * to the given duration_type.
 *
 * @param[in] dur    The duration in question.
 * @param[out] inf   The status_info struct to be filled.
 * @return           Whether a duration_data struct was found.
 */
static bool _fill_inf_from_ddef(duration_type dur, status_info& inf)
{
    const duration_def* ddef = _lookup_duration(dur);
    if (!ddef)
        return false;

    inf.light_colour = ddef->light_colour;
    inf.db_key       = ddef->light_text; // English TextDB key (before translation)
    inf.short_db_key = ddef->short_text;
    // When the light and short labels differ only by case, both use the light
    // key: the catalog rejects case-only alias pairs and Chinese has no case.
    const bool same_label = lowercase_string(ddef->light_text)
                            == lowercase_string(ddef->short_text);
    inf.light_text   = C_("status", ddef->light_text);
    inf.short_text   = C_("status", same_label ? ddef->light_text
                                               : ddef->short_text);
    const bool can_expire = ddef->duration_has_flag(D_EXPIRES);
    const bool expiring = can_expire && dur_expiring(dur);
    inf.long_text = C_("status", ddef->long_text);
    if (can_expire)
    {
        inf.light_colour = _dur_colour(inf.light_colour, expiring);
        _mark_expiring(inf, expiring);
    }

    return true;
}

static void _describe_airborne(status_info& inf);
static void _describe_glow(status_info& inf);
static void _describe_regen(status_info& inf);
static void _describe_speed(status_info& inf);
static void _describe_poison(status_info& inf);
static void _describe_transform(status_info& inf);
static void _describe_terrain(status_info& inf);
static void _describe_invisible(status_info& inf);
static void _describe_zot(status_info& inf);
static void _describe_gem(status_info& inf);
static void _describe_rev(status_info& inf);
static void _describe_channelled_spell(status_info& inf);
static void _describe_xom_blessing(status_info& inf);

bool fill_status_info(int status, status_info& inf)
{
    inf = status_info();

    bool found = false;

    // Sort out inactive durations, and fill in data from duration_data
    // for the simple durations.
    if (status >= 0 && status < NUM_DURATIONS)
    {
        duration_type dur = static_cast<duration_type>(status);

        if (!you.duration[dur])
            return false;

        found = _fill_inf_from_ddef(dur, inf);
    }

    // Now treat special status types and durations, possibly
    // completing or overriding the defaults set above.
    switch (status)
    {
    case STATUS_STAT_ZERO:
    {
        if (!you.attribute[ATTR_STAT_ZERO])
            break;

        vector<string> stat_str;
        vector<string> stat_keys;
        for (int i = STAT_STR; i <= STAT_DEX; ++i)
        {
            stat_type stat = static_cast<stat_type>(i);
            if (you.stat(stat, false) <= 0)
            {
                stat_str.emplace_back(stat_desc(stat, SD_NAME));
                ScopedLangEn en;
                stat_keys.emplace_back(stat_desc(stat, SD_NAME));
            }
        }

        string msg = comma_separated_line(stat_str.begin(), stat_str.end(),
                Options.language == lang_t::ZH ? T_(",") : T_(" and "),
                Options.language == lang_t::ZH ? T_(",") : ", ");
        const string key = comma_separated_line(stat_keys.begin(), stat_keys.end(),
                                                " and ", ", ");

        inf.light_text   = C_("status", "Crippled");
        inf.db_key       = "Crippled";
        inf.light_colour = LIGHTRED;
        inf.short_db_key = make_stringf("lost %s", key.c_str());
        inf.short_text   = make_stringf(T_("lost %s"), msg.c_str());
        inf.long_text    = make_stringf(T_("You have no %s!"), msg.c_str());
    }
    break;

    case STATUS_DRACONIAN_BREATH:
    {
        if ((!species::is_draconian(you.species)
             || you.experience_level < 7
             || form_changes_anatomy())
            && you.form != transformation::dragon)
        {
            break;
        }

        inf.light_text = C_("status", "Breath");
        inf.db_key     = "Breath";

        const int num = draconian_breath_uses_available();
        if (num == 0)
            inf.light_colour = DARKGREY;
        else
        {
            inf.light_colour = LIGHTCYAN;
            if (num == 2)
                inf.light_text += "+";
            else if (num == 3)
                inf.light_text += "++";
        }
        break;
    }

    case STATUS_BLACK_TORCH:
        if (!you_worship(GOD_YREDELEMNUL))
            break;

        if (!yred_torch_is_raised())
        {
            if (yred_cannot_light_torch_reason().empty())
            {
                inf.light_colour = DARKGRAY;
                inf.light_text = C_("status", "Torch");
                inf.db_key     = "Torch";
            }
        }
        else
        {
            inf.light_colour = MAGENTA;

            if (player_has_ability(ABIL_YRED_HURL_TORCHLIGHT))
            {
                inf.light_text = make_stringf(T_("Torch (%d)"),
                                    yred_get_torch_power());
            }
            else
                inf.light_text = C_("status", "Torch");

            inf.db_key     = "Torch";
            inf.short_db_key = "lit torch";
            inf.short_text = T_("lit torch");
        }
    break;

    case DUR_DIVINE_SHIELD:
    {
        inf.light_text = make_stringf(T_("Shield (%d)"),
                                        you.duration[DUR_DIVINE_SHIELD]);
        inf.db_key     = "Shield";
    }
    break;

    case STATUS_CORROSION:
        // No blank or double lights
        if (you.corrosion_amount() == 0 || you.duration[DUR_CORROSION])
            break;
        _fill_inf_from_ddef(DUR_CORROSION, inf);
        // Intentional fallthrough
    case DUR_CORROSION:
        inf.light_text = make_stringf(T_("Corr (%d)"),
                          (-1 * you.corrosion_amount()));
        inf.db_key     = "Corr";
        inf.short_text = make_stringf(T_("corroded (%d)"), (-1 * you.corrosion_amount()));
        break;

    case DUR_FLAYED:
        inf.light_text = make_stringf(T_("Flay (%d)"),
                          (-1 * you.props[FLAY_DAMAGE_KEY].get_int()));
        inf.db_key     = "Flay";
        break;

    case DUR_BERSERK:
        if (you.unrand_equipped(UNRAND_BEAR_SPIRIT))
        {
            inf.light_text = T_("Bearserk");
            inf.db_key     = "Bearserk";
        }
        break;

    case STATUS_NO_POTIONS:
        if (you.duration[DUR_NO_POTIONS] || player_in_branch(BRANCH_COCYTUS)
            || (you.has_mutation(MUT_RENOUNCE_POTIONS)
                && you.props.exists(RENOUNCE_POTIONS_TIMER_KEY)))
        {
            inf.light_colour = !you.can_drink(false) ? DARKGREY : RED;
            inf.light_text   = C_("status", "-Potion");
            inf.db_key       = "-Potion";
            inf.short_db_key = "unable to drink";
            inf.short_text   = C_("status", "unable to drink");
            inf.long_text    = T_("You cannot drink potions.");
        }
        break;

    case STATUS_ZOT:
        _describe_zot(inf);
        break;

    case STATUS_GEM:
        _describe_gem(inf);
        break;

    case STATUS_REV:
        _describe_rev(inf);
        break;

    case STATUS_AIRBORNE:
        _describe_airborne(inf);
        break;

    case STATUS_BEHELD:
        if (you.beheld())
        {
            inf.light_colour = RED;
            inf.light_text   = C_("status", "Mesm");
            inf.db_key       = "Mesm";
            inf.short_db_key = "mesmerised";
            inf.short_text   = C_("status", "mesmerised");
            inf.long_text    = T_("You are mesmerised.");
        }
        break;

    case STATUS_PEEKING:
        if (crawl_state.game_is_descent() && !env.properties.exists(DESCENT_STAIRS_KEY)
            && you.elapsed_time > 0)
        {
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Peek");
            inf.db_key       = "Peek";
            inf.short_db_key = "peeking";
            inf.short_text   = C_("status", "peeking");
            inf.long_text    = T_("You are peeking down the stairs.");
        }
        break;

    case STATUS_CONTAMINATION:
        _describe_glow(inf);
        break;

    case STATUS_BACKLIT:
        if (you.backlit())
        {
            inf.short_db_key = "glowing";
            inf.short_text = C_("status", "glowing");
            inf.long_text  = T_("You are glowing.");
        }
        break;

    case STATUS_UMBRA:
        if (you.umbra())
        {
            inf.short_db_key = "wreathed by umbra";
            inf.short_text   = T_("wreathed by umbra");
            inf.long_text    = T_("You are wreathed by an umbra.");
        }
        break;

    case STATUS_NET:
        if (you.attribute[ATTR_HELD])
        {
            inf.light_colour = RED;
            inf.light_text   = C_("status", "Held");
            inf.db_key       = "Held";
            _set_short_status(inf, NC_("status", "held"));
            inf.long_text    = make_stringf(C_("status", "You are %s."), held_status());
        }
        break;

    case STATUS_REGENERATION:
        // DUR_TROGS_HAND and inhibited regeneration
        _describe_regen(inf);
        break;

    case STATUS_SPEED:
        _describe_speed(inf);
        break;

    case STATUS_LIQUEFIED:
    {
        if (you.liquefied_ground() || you.duration[DUR_LIQUEFYING])
        {
            inf.light_colour = BROWN;
            inf.light_text   = T_("SlowM");
            inf.db_key       = "SlowM";
            inf.short_db_key = "slowed movement";
            inf.short_text   = T_("slowed movement");
            inf.long_text    = T_("Your movement is slowed on this liquid ground.");
        }
        break;
    }

    case STATUS_AUGMENTED:
    {
        int level = augmentation_amount();

        if (level > 0)
        {
            inf.light_colour = (level == 3) ? WHITE :
                               (level == 2) ? LIGHTBLUE
                                            : BLUE;

            inf.light_text = T_("Aug");
            inf.db_key     = "Aug";
        }
        break;
    }

    case DUR_CONFUSING_TOUCH:
    {
        inf.long_text = you.hands_act("are", "glowing red.");
        break;
    }

    case DUR_SLIMIFY:
    {
        inf.long_text = you.hands_act("are", "covered in slime.");
        break;
    }

    case DUR_POISONING:
        _describe_poison(inf);
        break;

    case DUR_POWERED_BY_DEATH:
    {
        const int pbd_str = you.props[POWERED_BY_DEATH_KEY].get_int();
        if (pbd_str > 0)
        {
            inf.light_colour = LIGHTMAGENTA;
            inf.light_text   = make_stringf(T_("Regen (%d)"), pbd_str);
            inf.db_key       = "Regen";
        }
        break;
    }

    case STATUS_INVISIBLE:
        _describe_invisible(inf);
        break;

    case STATUS_MANUAL:
    {
        string skills = manual_skill_names();
        if (!skills.empty())
        {
            {
                ScopedLangEn english;
                inf.short_db_key = "studying " + manual_skill_names(true);
            }
            inf.short_text = T_("studying ") + manual_skill_names(true);
            inf.long_text = T_("You are studying ") + skills + T_(".");
        }
        break;
    }

    case DUR_TRANSFORMATION:
        _describe_transform(inf);
        break;

    case STATUS_CONSTRICTED:
        if (you.is_constricted())
        {
            // Our constrictor isn't, valid so don't report this status.
            if (you.has_invalid_constrictor())
                return false;

            const monster * const cstr = monster_by_mid(you.constricted_by);
            ASSERT(cstr);

            inf.light_colour = YELLOW;
            inf.light_text   = C_("status", "Constr");
            inf.db_key       = "Constr";

            if (you.constricted_type == CONSTRICT_ROOTS)
                _set_short_status(inf, NC_("status", "constricted (roots)"));
            else if (you.constricted_type == CONSTRICT_BVC)
                _set_short_status(inf, NC_("status", "constricted (zombie hands)"));
            else
                _set_short_status(inf, NC_("status", "constricted"));
        }
        break;

    case STATUS_TERRAIN:
        _describe_terrain(inf);
        break;

    // Also handled by DUR_SILENCE, see duration-data.h
    case STATUS_SILENCE:
        if (silenced(you.pos()) && !you.duration[DUR_SILENCE])
        {
            // Only display the status light if not using the noise bar.
            if (Options.equip_bar)
            {
                inf.light_colour = LIGHTRED;
                inf.light_text   = C_("status", "Sil");
                inf.db_key       = "Sil";
            }
            _set_short_status(inf, NC_("status", "silenced"));
            inf.long_text    = C_("status", "You are silenced.");
        }
        if (Options.equip_bar && you.duration[DUR_SILENCE])
        {
            inf.light_colour = LIGHTMAGENTA;
            inf.light_text = C_("status", "Sil");
            inf.db_key     = "Sil";
        }
        break;

    case STATUS_SERPENTS_LASH:
        if (you.attribute[ATTR_SERPENTS_LASH] > 0)
        {
            const unsigned int remaining = you.attribute[ATTR_SERPENTS_LASH];
            inf.light_colour = WHITE;
            inf.db_key = "Lash";
            inf.light_text = make_stringf(C_("status", "Lash (%u)"), remaining);
            _set_short_status(inf, NC_("status", "serpent's lash"));
            inf.long_text = C_("status", "You are moving at supernatural speed.");
        }
        break;

    case STATUS_HEAVENLY_STORM:
        if (you.props.exists(WU_JIAN_HEAVENLY_STORM_KEY))
        {
            inf.light_colour = WHITE;
            inf.light_text
                = make_stringf(T_("Heavenly (%d)"),
                               you.props[WU_JIAN_HEAVENLY_STORM_KEY].get_int());
        }
        break;

    case DUR_FUGUE:
    {
        int fugue_pow = you.props[FUGUE_KEY].get_int();
        // Hey now / you're a damned star / get your fugue on / go slay
        const char* fugue_star = fugue_pow == FUGUE_MAX_STACKS ? "*" : "";
        inf.light_text = make_stringf(T_("Fugue (%s%u%s)"),
                                      fugue_star, fugue_pow, fugue_star);
        inf.db_key     = "Fugue";
    }
    break;

    case DUR_WEREFURY:
        inf.light_text = make_stringf(T_("Slay +%d"), you.props[WEREFURY_KEY].get_int());
        // No status.txt entry for "Slay" — keep db_key empty
    break;

    case DUR_DEVIOUS:
    {
        const int stacks = you.props[DEVIOUS_KEY].get_int();
        if (stacks == 1)
            inf.light_colour = BLUE;
        else if (stacks == 2)
            inf.light_colour = LIGHTBLUE;
        else
            inf.light_colour = WHITE;
    }
    break;

    case STATUS_CLAUSTROPHOBIA:
        if (you.has_bane(BANE_CLAUSTROPHOBIA))
        {
            const int stacks = you.props[CLAUSTROPHOBIA_KEY].get_int();
            if (stacks > 0)
            {
                inf.light_colour = LIGHTRED;
                inf.light_text = make_stringf(C_("status", "Phobia (-%d)"), stacks);
                inf.db_key = "Phobia";
            }
        }
    break;

    case DUR_STICKY_FLAME:
    {
        int intensity = you.props[STICKY_FLAME_POWER_KEY].get_int();

        // These thresholds are fairly arbitrary and likely could use adjusting.
        if (intensity >= 13)
        {
            inf.light_colour = LIGHTRED;
            inf.light_text = C_("status", "Fire++");
            inf.db_key     = "Fire++";
        }
        else if (intensity > 7)
        {
            inf.light_text = C_("status", "Fire+");
            inf.db_key     = "Fire+";
        }
        else
        {
            inf.light_text = C_("status", "Fire");
            inf.db_key     = "Fire";
        }
        break;
    }

    case STATUS_BEOGH:
        if (env.level_state & LSTATE_BEOGH && can_convert_to_beogh())
        {
            inf.light_colour = WHITE;
            inf.light_text = C_("status", "Beogh");
            inf.db_key     = "Beogh";
        }
        break;

    case DUR_FLOODED:
        inf.light_text  = C_("status", "Flooded");
        inf.db_key      = "Flooded";
        _set_short_status(inf, NC_("status", "flooded lungs"));
        inf.long_text   = make_stringf(T_("Your lungs are flooded with %s and you "
                                       "cannot breathe."),
                                       C_("flood substance", you.props[WATER_HOLD_SUBSTANCE_KEY].get_string().c_str()));
        break;

    case STATUS_DRAINED:
    {
        const int drain_perc = 100 * -you.hp_max_adj_temp / get_real_hp(false, false);

        if (drain_perc >= 50)
        {
            inf.light_colour = MAGENTA;
            inf.light_text   = C_("status", "Drain");
            inf.db_key       = "Drain";
            inf.short_db_key = "extremely drained";
            inf.short_text   = C_("status", "extremely drained");
            inf.long_text    = C_("status", "Your life force is extremely drained.");
        }
        else if (drain_perc >= 30)
        {
            inf.light_colour = RED;
            inf.light_text   = C_("status", "Drain");
            inf.db_key       = "Drain";
            inf.short_db_key = "very heavily drained";
            inf.short_text   = C_("status", "very heavily drained");
            inf.long_text    = C_("status", "Your life force is very heavily drained.");
        }
        else if (drain_perc >= 20)
        {
            inf.light_colour = LIGHTRED;
            inf.light_text   = C_("status", "Drain");
            inf.db_key       = "Drain";
            inf.short_db_key = "heavily drained";
            inf.short_text   = C_("status", "heavily drained");
            inf.long_text    = C_("status", "Your life force is heavily drained.");
        }
        else if (drain_perc >= 10)
        {
            inf.light_colour = YELLOW;
            inf.light_text   = C_("status", "Drain");
            inf.db_key       = "Drain";
            inf.short_db_key = "drained";
            inf.short_text   = C_("status", "drained");
            inf.long_text    = C_("status", "Your life force is drained.");
        }
        else if (you.hp_max_adj_temp)
        {
            inf.light_colour = LIGHTGREY;
            inf.light_text   = C_("status", "Drain");
            inf.db_key       = "Drain";
            inf.short_db_key = "lightly drained";
            inf.short_text   = C_("status", "lightly drained");
            inf.long_text    = C_("status", "Your life force is lightly drained.");
        }
        break;

    }
    case STATUS_CHANNELLING_SPELL:
        _describe_channelled_spell(inf);
        break;

    case STATUS_DIG:
        if (you.digging)
        {
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Dig");
            inf.db_key       = "Dig";
        }
        break;

    case STATUS_BRIBE:
    {
        int bribe = 0;
        vector<const char *> places;
        vector<string> display_places;
        for (int i = 0; i < NUM_BRANCHES; i++)
        {
            branch_type br = gozag_fixup_branch(static_cast<branch_type>(i));

            if (branch_bribe[br] > 0)
            {
                if (player_in_branch(static_cast<branch_type>(i)))
                    bribe = branch_bribe[br];

                places.push_back(branches[static_cast<branch_type>(i)]
                                 .longname);
                display_places.emplace_back(T_(places.back()));
            }
        }

        if (bribe > 0)
        {
            inf.light_colour = (bribe >= 2000) ? WHITE :
                                (bribe >= 1000) ? LIGHTBLUE
                                                : BLUE;

            inf.light_text = C_("status", "Bribe");
            inf.db_key     = "Bribe";
            inf.short_db_key = make_stringf("bribing [%s]",
                comma_separated_line(places.begin(), places.end(), ", ", ", ").c_str());
            inf.short_text = make_stringf(T_("bribing [%s]"),
                                           comma_separated_line(display_places.begin(),
                                                                display_places.end(),
                                                                Options.language == lang_t::ZH ? T_(",") : ", ",
                                                                Options.language == lang_t::ZH ? T_(",") : ", ")
                                                                .c_str());
            inf.long_text = make_stringf(T_("You are bribing %s."),
                comma_separated_line(display_places.begin(), display_places.end(),
                    Options.language == lang_t::ZH ? T_(",") : T_(" and "),
                    Options.language == lang_t::ZH ? T_(",") : ", ").c_str());
        }
        break;
    }

    case DUR_HORROR:
    {
        const int horror = you.props[HORROR_PENALTY_KEY].get_int();
        inf.light_text = make_stringf(T_("Horr (%d)"), -1 * horror);
        inf.db_key     = "Horr";
        if (horror >= HORROR_LVL_OVERWHELMING)
        {
            inf.light_colour = RED;
            _set_short_status(inf, NC_("status", "overwhelmed with horror"));
            inf.long_text    = C_("status", "Horror overwhelms you!");
        }
        else if (horror >= HORROR_LVL_EXTREME)
        {
            inf.light_colour = LIGHTRED;
            _set_short_status(inf, NC_("status", "extremely horrified"));
            inf.long_text    = C_("status", "You are extremely horrified!");
        }
        else if (horror)
        {
            inf.light_colour = YELLOW;
            _set_short_status(inf, NC_("status", "horrified"));
            inf.long_text    = C_("status", "You are horrified!");
        }
        break;
    }

    case STATUS_CLOUD:
    {
        cloud_type cloud = cloud_type_at(you.pos());
        if (Options.cloud_status && cloud != CLOUD_NONE)
        {
            inf.light_text = C_("status", "Cloud");
            inf.db_key     = "Cloud";
            // TODO: make the colour based on the cloud's color; requires elemental
            // status lights, though.
            const bool yours = cloud_is_yours_at(you.pos());
            const bool danger = cloud_damages_over_time(cloud, true, yours);
            inf.light_colour = danger ? LIGHTRED : DARKGREY;
        }
        break;
    }

    case STATUS_ORB:
    {
        if (player_has_orb())
        {
            inf.light_colour = LIGHTMAGENTA;
            inf.light_text = C_("status", "Orb");
            inf.db_key     = "Orb";
        }
        else if (you.unrand_equipped(UNRAND_CHARLATANS_ORB))
        {
            inf.light_colour = LIGHTMAGENTA;
            inf.light_text = T_("Orb?");
            inf.db_key     = "Orb";
        }
        else if (orb_limits_translocation())
        {
            inf.light_colour = MAGENTA;
            inf.light_text = C_("status", "Orb");
            inf.db_key     = "Orb";
        }

        break;
    }

    case STATUS_STILL_WINDS:
        if (env.level_state & LSTATE_STILL_WINDS)
        {
            inf.light_colour = BROWN;
            inf.light_text = T_("-Clouds");
            inf.db_key     = "-Clouds";
        }
        break;

    case STATUS_DUEL:
        if (okawaru_duel_active())
        {
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Duel");
            inf.db_key       = "Duel";
            _set_short_status(inf, NC_("status", "duelling"));
            inf.long_text    = C_("status", "You are engaged in single combat.");
        }
        break;

    case STATUS_CANINE_FAMILIAR_ACTIVE:
        if (canine_familiar_is_alive())
        {
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Dog");
            inf.db_key       = "Dog";
            _set_short_status(inf, NC_("status", "inugami summoned"));
            inf.long_text    = C_("status", "Your inugami has been summoned.");
        }
        break;

    case STATUS_NO_SCROLL:
        if (you.duration[DUR_NO_SCROLLS] || player_in_branch(BRANCH_GEHENNA)
            || (you.has_mutation(MUT_RENOUNCE_SCROLLS)
                && you.props.exists(RENOUNCE_SCROLLS_TIMER_KEY)))
        {
            inf.light_colour = RED;
            inf.light_text   = T_("-Scroll");
            inf.db_key       = "-Scroll";
            _set_short_status(inf, NC_("status", "unable to read"));
            inf.long_text    = C_("status", "You cannot read scrolls.");
        }
        break;

    case STATUS_RF_ZERO:
        if (!you.penance[GOD_IGNIS]
            || player_res_fire(false, true, true) < 0)
        {
            // XXX: would it be better to only show this
            // if you would otherwise have rF+ & to warn
            // on using a potion of resistance..?
            break;
        }
        inf.light_colour = RED;
        inf.light_text   = C_("status", "rF0");
        inf.db_key       = "rF0";
        _set_short_status(inf, NC_("status", "fire susceptible"));
        inf.long_text    = C_("status", "You cannot resist fire.");
        break;

    case STATUS_LOWERED_WL:
        // Don't double the light if under a duration
        if (!player_in_branch(BRANCH_TARTARUS) || you.duration[DUR_LOWERED_WL])
            break;
        if (player_in_branch(BRANCH_TARTARUS))
            _fill_inf_from_ddef(DUR_LOWERED_WL, inf);
        break;

    case DUR_FUSILLADE:
        if (!enough_mp(2, true))
            inf.light_colour = DARKGREY;
        break;

    case STATUS_GRAVE_CLAW_UNAVAILABLE:
        if (you.has_spell(SPELL_GRAVE_CLAW)
            && you.props[GRAVE_CLAW_CHARGES_KEY].get_int() == 0)
        {
            inf.light_colour = DARKGREY;
            inf.light_text = C_("status", "-GClaw");
            inf.db_key     = "-GClaw";
        }
        break;

    case DUR_GROWING_DESTRUCTION:
    {
        const int stacks = you.props[MAKHLEB_ATROCITY_STACKS_KEY].get_int();
        inf.light_text = string(C_("status", "Destr"))
                         + string(max(stacks - 1, 0), '+');
        if (stacks == MAKHLEB_ATROCITY_MAX_STACKS)
            inf.light_colour = LIGHTBLUE;
    }
    break;

    case STATUS_CRUCIBLE_DEBT:
    {
        if (player_in_branch(BRANCH_CRUCIBLE))
        {
            inf.light_text = C_("status", "Pact");
            inf.db_key     = "Pact";
            const int debt = you.props[MAKHLEB_CRUCIBLE_DEBT_KEY].get_int();
            if (debt > 20)
                inf.light_colour = MAGENTA;
            else if (debt > 10)
                inf.light_colour = RED;
            else if (debt > 5)
                inf.light_colour = LIGHTRED;
            else if (debt > 0)
                inf.light_colour = YELLOW;
            else
            {
                inf.light_text = T_("Escape!");
                inf.db_key     = "Escape!";
                inf.light_colour = WHITE;
            }
        }
        break;
    }

    case DUR_PARAGON_ACTIVE:
    {
        if (paragon_defense_bonus_active())
        {
            inf.light_colour = WHITE;
            inf.light_text = C_("status", "Protected");
            inf.db_key     = "Protected";
        }
        break;
    }

    case DUR_FORTRESS_BLAST_TIMER:
        inf.light_colour = WHITE;
        inf.light_text = C_("status", "Blast") + string(max(0, (40 - you.duration[DUR_FORTRESS_BLAST_TIMER]) / 10), '.');
        inf.db_key     = "Blast";
        inf.short_db_key = "fortress blast";
        inf.short_text = C_("status", "fortress blast");
        inf.long_text = T_("Preparing a Fortress Blast.");
        break;

    case DUR_TELEPORT:
        if (you.props.exists(TELEPORTITIS_SOURCE))
        {
            inf.light_text   = T_("!Tele!");
            inf.db_key       = "!Tele!";
            inf.light_colour = RED;
            _set_short_status(inf, NC_("status", "teleporting to hostiles"));
            inf.long_text    = C_("status", "You are about to teleport to other enemies.");
        }
        break;

    case STATUS_TRICKSTER:
        if (you.has_mutation(MUT_TRICKSTER))
        {
            const int bonus = trickster_bonus();
            if (bonus > 0)
            {
                double ac = bonus / 100.0;
                inf.short_db_key = make_stringf("trickster (+%.1f AC)", ac);
                inf.short_text = make_stringf(T_("trickster (+%.1f AC)"), ac);
                inf.long_text = make_stringf(T_("You are bolstered by spread misfortune (+%.1f AC)"), ac);
            }
        }
        break;

    case DUR_DROWSY:
        if (you.duration[DUR_DROWSY] > 70)
            inf.light_colour = LIGHTRED;
        else if (you.duration[DUR_DROWSY] >= 35)
            inf.light_colour = RED;
        else
            inf.light_colour = LIGHTGREY;
        break;

    case DUR_SLIMIFYING:
        if (you.duration[DUR_SLIMIFYING] > 140)
            inf.light_colour = LIGHTMAGENTA;
        else if (you.duration[DUR_SLIMIFYING] >= 75)
            inf.light_colour = RED;
        else
            inf.light_colour = YELLOW;
        break;

    case STATUS_MNEMOPHAGE:
        if (!you.duration[DUR_ENKINDLED] && you.has_mutation(MUT_MNEMOPHAGE))
        {
            inf.light_colour = CYAN;
            inf.light_text = make_stringf(T_("Memories (%d)"), you.props[ENKINDLE_CHARGES_KEY].get_int());
            inf.db_key     = "Memories";
        }
        break;

    case DUR_ENKINDLED:
    {
        const int memories = you.props[ENKINDLE_CHARGES_KEY].get_int();
        inf.light_text = make_stringf(C_("status", "Enkindled (%d)"), memories);
        break;
    }

    case STATUS_SHROUD:
        if (you.has_mutation(MUT_SLIME_SHROUD)
                && !you.duration[DUR_SHROUD_TIMEOUT])
        {
            inf.light_colour = GREEN;
            inf.light_text   = C_("status", "Shroud");
            inf.db_key       = "Shroud";
            _set_short_status(inf, NC_("status", "slimy shroud"));
        }
        break;

    case STATUS_OSTRACISM:
        if (you.attribute[ATTR_OSTRACISM] > 0)
        {
            inf.light_text = C_("status", "Ostracised");
            inf.db_key     = "Ostracised";
            if (!god_cares_about_ostracism())
                inf.light_colour = DARKGREY;
            else if (you.attribute[ATTR_OSTRACISM] > 120)
                inf.light_colour = MAGENTA;
            else if (you.attribute[ATTR_OSTRACISM] > 80)
                inf.light_colour = RED;
            else
                inf.light_colour = YELLOW;
        }
        break;

    case STATUS_TESSERACT:
        if (level_id::current() == level_id(BRANCH_ZOT, 5)
            && you.props.exists(TESSERACT_SPAWN_COUNTER_KEY))
        {
            const int count = you.props[TESSERACT_SPAWN_COUNTER_KEY].get_int();
            if (count >= 50)
                inf.light_colour = LIGHTMAGENTA;
            else
                inf.light_colour = RED;

            inf.light_text = C_("status", "Tesseract");
            inf.db_key     = "Tesseract";
        }
        break;

    case STATUS_SUNDER_READY:
        if (you.sunder_is_ready())
        {
            inf.light_colour = WHITE;
            inf.light_text = C_("status", "Sunder");
            inf.db_key     = "Sunder";
        }
        break;

    case DUR_INDOMITABLE:
        inf.light_text = make_stringf(T_("Indom (%d)"),
                                     you.duration[DUR_INDOMITABLE] / 100);
        inf.short_db_key = make_stringf("indomitable (%d)",
                                       you.duration[DUR_INDOMITABLE] / 100);
        inf.short_text = make_stringf(T_("indomitable (%d)"),
                                     you.duration[DUR_INDOMITABLE] / 100);
        break;

    case DUR_SALVO:
        inf.short_db_key = make_stringf("salvo (%d)", you.props[SALVO_KEY].get_int());
        inf.light_text = make_stringf(T_("Salvo (%d)"), you.props[SALVO_KEY].get_int());
        inf.short_text = make_stringf(T_("salvo (%d)"), you.props[SALVO_KEY].get_int());
        break;

    case STATUS_JADEMANTLE_CRYSTALS:
    {
        if (you.form == transformation::jademantle && you.props.exists(JADEMANTLE_CRYSTAL_KEY))
        {
            inf.light_text = C_("status", "Crystals");
            inf.db_key = "Crystals";
            inf.light_colour = LIGHTGREEN;

            const int crystals = you.props[JADEMANTLE_CRYSTAL_KEY].get_int();
            inf.light_text_formatted =
                make_stringf_p(C_("status crystals", "<%1$s>Cr<%2$s>ys<%3$s>ta<%4$s>ls"),
                            (crystals & (int)spschool::earth) ? "yellow"    : "darkgrey",
                            (crystals & (int)spschool::fire)  ? "lightred"  : "darkgrey",
                            (crystals & (int)spschool::air)   ? "lightcyan" : "darkgrey",
                            (crystals & (int)spschool::ice)   ? "lightblue" : "darkgrey");
        }
    }
    break;

    case STATUS_HYPNOTAIL:
        if (you.form == transformation::hypnogecko)
        {
            if (you.props.exists(HYPNOGECKO_LOST_TAIL_KEY))
            {
                inf.light_text = C_("status", "-Tail");
                inf.db_key = "-Tail";
                inf.light_colour = YELLOW;
            }
        }
        break;

    case DUR_VAPOURISE:
    {
        cloud_struct dummy;
        dummy.type = mistmane_cloud_type(static_cast<potion_type>(you.props[MISTMANE_VAPOUR_KEY].get_int()));
        inf.light_text = C_("status", "Vapour");
        inf.db_key = "Vapour";
        inf.light_colour = element_colour(get_cloud_colour(dummy), you.pos(), true);
        {
            ScopedLangEn english;
            inf.short_db_key = make_stringf("vapourise (%s)",
                                           cloud_type_name(dummy.type, true).c_str());
        }
        inf.short_text = make_stringf(T_("vapourise (%s)"), cloud_type_name(dummy.type, true).c_str());
        inf.long_text = make_stringf(T_("producing %s"), cloud_type_name(dummy.type).c_str());
    }
    break;

    case STATUS_FLOOR_LOCK:
    {
        if (you.attribute[ATTR_XOM_FLOOR_LOCK] > 0)
        {
            inf.db_key = "Lock";
            inf.light_text = make_stringf(T_("Lock (%d)"), you.attribute[ATTR_XOM_FLOOR_LOCK]);
            inf.light_colour = LIGHTMAGENTA;
        }
    }
    break;

    case STATUS_XOM_BLESSING:
        _describe_xom_blessing(inf);
        break;

    case STATUS_DISGUISE_COOLDOWN:
        if (you.attribute[ATTR_XOM_BLESSING] == XOM_BLESSING_SNEAKY
            && you.props.exists(XOM_DISGUISE_RECOVERY_KEY))
        {
            inf.db_key = "-Disguise";
            inf.light_text = C_("status", "-Disguise");
            inf.light_colour = YELLOW;
            _set_short_status(inf, NC_("status", "on disguise cooldown"));
        }
        break;

    default:
        if (!found)
        {
            inf.light_colour = RED;
            inf.light_text   = C_("status", "Missing");
            inf.db_key       = "Missing";
            inf.short_text   = "missing status";
            inf.long_text    = "Missing status description.";
            return false;
        }
        else
            break;
    }
    return true;
}

string status_light_description(const status_info& inf)
{
    // db_key is the canonical English stem, without translated text or counts.
    string dbname = inf.db_key;
    // Don't claim Zot is impending when it's not near.
    if (dbname == "Zot" && inf.light_colour == WHITE)
        dbname = "Zot count";
    string dbdesc = getLongDescription(dbname + " status");
    trim_string_right(dbdesc);

    if (dbdesc.empty())
        dbdesc = T_("No description found");

    if (inf.is_expiring)
        dbdesc += T_(" (expiring)");

    return dbdesc;
}

static colour_t _gem_light_colour(int d_aut_left)
{
    if (d_aut_left < 100)
        return LIGHTMAGENTA;
    if (d_aut_left < 250)
        return RED;
    if (d_aut_left < 500)
        return YELLOW;
    return WHITE;
}

static void _describe_gem(status_info& inf)
{
    if (!Options.always_show_gems)
        return;

    const gem_type gem = gem_for_branch(you.where_are_you);
    if (gem == NUM_GEM_TYPES)
        return;

    if (!Options.more_gem_info && you.gems_found[gem])
        return;

    const int time_taken = you.gem_time_spent[gem];
    const int limit = gem_time_limit(gem);
    if (time_taken >= limit)
        return; // already lost...

    if (!gem_clock_active() && !you.gems_found[gem])
    {
        // player has picked up the orb, but the gem has not yet shattered
        inf.light_text = T_(" Gem (*)");
        inf.db_key     = "Gem";
        inf.light_colour = CYAN;
        return;
    }
    const int d_aut_left = (limit - time_taken + 9) / 10;
    inf.light_text = make_stringf(T_("Gem (%d)"), d_aut_left);
    inf.db_key     = "Gem";
    inf.light_colour = _gem_light_colour(d_aut_left);
}

static void _describe_zot(status_info& inf)
{
    const int lvl = bezotting_level();
    if (lvl > 0)
    {
        inf.short_db_key = "bezotted";
        inf.short_text = C_("status", "bezotted");
        inf.long_text = T_("Zot is approaching!");
    }
    else if (!Options.always_show_zot && !you.has_mutation(MUT_SHORT_LIFESPAN)
             || !zot_clock_active())
    {
        return;
    }

    // XX code dup with overview screen
    inf.light_text = make_stringf(T_("Zot (%d)"), turns_until_zot());
    inf.db_key     = "Zot";
    switch (lvl)
    {
        case 0:
            inf.light_colour = WHITE;
            break;
        case 1:
            inf.light_colour = YELLOW;
            break;
        case 2:
            inf.light_colour = RED;
            break;
        case 3:
        default:
            inf.light_colour = LIGHTMAGENTA;
            break;
    }
}

static void _describe_glow(status_info& inf)
{
    // Don't show a status light until we have contam that does something.
    if (!player_harmful_contamination())
        return;

    if (you.magic_contamination >= 2000)
        inf.light_colour = RED;
    else
        inf.light_colour = YELLOW;
    inf.light_text = T_("Contam");
    inf.db_key     = "Contam";

    // short_db_key is a canonical English @:-status identity consumed by
    // C_("status", ...) and Lua status queries, so keep it English while the
    // @: and long descriptions are displayed in the current language.
    {
        ScopedLangEn english;
        inf.short_db_key = describe_contamination(false);
    }
    inf.short_text = describe_contamination(false);
    inf.long_text = describe_contamination();
}

static void _describe_rev(status_info& inf)
{
    if (!you.has_mutation(MUT_WARMUP_STRIKES) || !you.rev_percent())
        return;

    const int tier = you.rev_tier();
    switch (tier)
    {
        case 1:
            inf.light_colour = BLUE;
            inf.light_text   = C_("status", "Rev");
            inf.db_key       = "Rev";
            _set_short_status(inf, NC_("status", "revving"));
            inf.long_text    = C_("status", "You're starting to limber up.");
            return;

        case 2:
            inf.light_colour = LIGHTBLUE;
            inf.light_text   = C_("status", "Rev+");
            inf.db_key       = "Rev+";
            _set_short_status(inf, NC_("status", "revving"));
            inf.long_text    = C_("status", "You're limbering up.");
            return;

        case 3:
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Rev*");
            inf.db_key       = "Rev*";
            _set_short_status(inf, NC_("status", "revved"));
            inf.long_text    = C_("status", "You're fully limbered up.");
            return;
    }
}

static void _describe_regen(status_info& inf)
{
    if (you.duration[DUR_TROGS_HAND])
    {
        const bool expiring = dur_expiring(DUR_TROGS_HAND);
        inf.light_colour = _dur_colour(BLUE, expiring);
        inf.light_text = C_("status", "Regen Will++");
        inf.db_key     = "Regen Will++";
        _set_short_status(inf, NC_("status", "regenerating"));
        inf.long_text  = C_("status", "You are regenerating.");
        if (expiring)
            inf.short_db_key += " (expiring)";
        _mark_expiring(inf, expiring);
    }
    else if (regeneration_is_inhibited())
    {
        inf.light_colour = RED;
        inf.light_text = T_("-Regen");
        inf.db_key     = "-Regen";
        _set_short_status(inf, NC_("status", "inhibited regen"));
        inf.long_text = C_("status", "Your regeneration is inhibited by nearby monsters.");
    }
}

static void _describe_poison(status_info& inf)
{
    int pois_perc = (you.hp <= 0) ? 100
                                  : ((you.hp - max(0, poison_survival())) * 100 / you.hp);
    inf.light_colour = (player_res_poison(false) >= 3
                        ? DARKGREY : _bad_ench_colour(pois_perc, 35, 100));
    inf.light_text   = C_("status", "Pois");
    inf.db_key       = "Pois";
    const char *const adj_key =
         (pois_perc >= 100) ? N_("lethally") :
         (pois_perc > 65)   ? N_("seriously") :
         (pois_perc > 35)   ? N_("quite")
                            : N_("mildly");
    const int survival = poison_survival();
    inf.short_db_key = make_stringf("%s poisoned (%d -> %d)",
                                   adj_key, you.hp, survival);
    inf.short_text   = string(T_(adj_key)) + T_(" poisoned");
    inf.short_text  += make_stringf(T_(" (%d -> %d)"), you.hp, survival);
    inf.long_text    = T_("You are ") + inf.short_text + T_(".");
}

static void _describe_speed(status_info& inf)
{
    bool slow = you.duration[DUR_SLOW] || have_stat_zero();
    bool fast = you.duration[DUR_HASTE];

    if (slow && fast)
    {
        inf.light_colour = MAGENTA;
        inf.light_text   = C_("status", "Fast+Slow");
        inf.db_key       = "Fast+Slow";
        _set_short_status(inf, NC_("status", "hasted and slowed"));
        inf.long_text = C_("status", "You are under both slowing and hasting effects.");
    }
    else if (slow)
    {
        inf.light_colour = RED;
        inf.light_text   = C_("status", "Slow");
        inf.db_key       = "Slow";
        _set_short_status(inf, NC_("status", "slowed"));
        inf.long_text    = C_("status", "You are slowed.");
    }
    else if (fast)
    {
        const bool expiring = dur_expiring(DUR_HASTE);
        inf.light_colour = _dur_colour(BLUE, expiring);
        inf.light_text   = C_("status", "Fast");
        inf.db_key       = "Fast";
        _set_short_status(inf, NC_("status", "hasted"));
        inf.long_text = C_("status", "Your actions are hasted.");
        if (expiring)
            inf.short_db_key += " (expiring)";
        _mark_expiring(inf, expiring);
    }
}

static void _describe_airborne(status_info& inf)
{
    if (!you.airborne())
        return;

    const bool perm      = you.permanent_flight();
    const bool expiring  = (!perm && dur_expiring(DUR_FLIGHT));
    const bool emergency = you.props[EMERGENCY_FLIGHT_KEY].get_bool();

    inf.light_colour = perm ? WHITE : emergency ? LIGHTRED : BLUE;
    inf.light_text   = C_("status", "Fly");
    inf.db_key       = "Fly";
    _set_short_status(inf, NC_("status", "flying"));
    inf.long_text    = C_("status", "You are flying.");
    inf.light_colour = _dur_colour(inf.light_colour, expiring);
    if (expiring)
        inf.short_db_key += " (expiring)";
    _mark_expiring(inf, expiring);
}

/**
 * Populate a status info struct with a description of the player's current
 * form.
 *
 * @param[out] inf  The status info struct to be populated.
 */
static void _describe_transform(status_info& inf)
{
    if (you.form == transformation::none)
        return;

    const Form * const form = get_form();
    // short_name is the untranslated formdata identity, before status display
    // localization. Bat Swarm retains its historical TextDB stem.
    inf.db_key = you.form == transformation::bat_swarm ? "Swarm" : form->short_name;
    inf.light_text = form->get_short_name();
    inf.short_text = form->get_long_name();
    inf.long_text = form->get_description();

    const bool expire  = dur_expiring(DUR_TRANSFORMATION);
    {
        ScopedLangEn english;
        inf.short_db_key = form->get_long_name();
    }
    // Most forms return their English long name. Special forms can already
    // return localized descriptions with dynamic values.
    if (inf.short_text == inf.short_db_key)
        inf.short_text = C_("status", inf.short_db_key.c_str());
    if (expire && !inf.short_db_key.empty())
        inf.short_db_key += " (expiring)";
    inf.light_colour = _dur_colour(GREEN, expire);
    _mark_expiring(inf, expire);
}

static void _describe_terrain(status_info& inf)
{
    switch (env.grid(you.pos()))
    {
    case DNGN_SHALLOW_WATER:
        inf.light_colour = LIGHTBLUE;
        inf.light_text = C_("status", "Water");
        inf.db_key     = "Water";
        break;
    case DNGN_DEEP_WATER:
        inf.light_colour = BLUE;
        inf.light_text = C_("status", "Water");
        inf.db_key     = "Water";
        break;
    case DNGN_LAVA:
        inf.light_colour = RED;
        inf.light_text = C_("status", "Lava");
        inf.db_key     = "Lava";
        break;
    default:
        ;
    }
}

static void _describe_invisible(status_info& inf)
{
    if (!you.duration[DUR_INVIS])
        return;

    inf.light_colour = _dur_colour(BLUE, dur_expiring(DUR_INVIS));
    inf.light_text   = C_("status", "Invis");
    inf.db_key       = "Invis";
    inf.short_db_key = "invisible";
    inf.short_text = C_("status", "invisible");
    inf.long_text = T_("You are invisible.");
    if (you.backlit())
    {
        inf.light_colour = DARKGREY;
        inf.short_db_key += " (but backlit and visible)";
        inf.short_text += C_("status", " (but backlit and visible)");
        inf.long_text = T_("You are invisible (but backlit and visible).");
    }
    _mark_expiring(inf, dur_expiring(DUR_INVIS));
}

static vector<string> _charge_strings = { "Charge-", "Charge/",
                                          "Charge|", "Charge\\"};

static string _charge_text()
{
    static int charge_index = 0;
    charge_index = (charge_index + 1) % 4;
    return _charge_strings[charge_index];
}

static void _describe_channelled_spell(status_info& inf)
{
    const spell_type spell = (spell_type)you.attribute[ATTR_CHANNELLED_SPELL];
    if (spell == SPELL_NO_SPELL)
        return;

    const int turns = you.attribute[ATTR_CHANNEL_DURATION];

    switch (spell)
    {
        // It's only possible to hit the prop = 0 case if we reprint the
        // screen after the spell was cast but before the end of the
        // player's turn, which mostly happens in webtiles. Great!
        case SPELL_FLAME_WAVE:
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Wave") + string(max(turns - 1, 0), '+');
            inf.db_key       = "Wave";
            break;

        case SPELL_SEARING_RAY:
            inf.light_colour = WHITE;
            inf.light_text   = C_("status", "Ray") + string(max(turns - 1, 0), '+');
            inf.db_key       = "Ray";
            break;

        case SPELL_MAXWELLS_COUPLING:
            inf.light_colour = LIGHTCYAN;
            inf.db_key       = _charge_text();
            inf.light_text   = C_("status", inf.db_key.c_str());
            break;

        case SPELL_CLOCKWORK_BEE:
            inf.light_colour = CYAN;
            inf.light_text = C_("status", "Winding") + string(max(turns - 1, 0), '.');
            inf.db_key     = "Winding";
            break;

        default:
            break;
    }
}

static void _describe_xom_blessing(status_info& inf)
{
    switch (you.attribute[ATTR_XOM_BLESSING])
    {
        case XOM_BLESSING_CLEAVE:
        {
            const brand_type brand = static_cast<brand_type>(you.props[XOM_CLEAVE_BRAND_KEY].get_int());
            // Initial of the (possibly localized) brand name; take a whole
            // UTF-8 glyph so CJK names are not truncated mid-character.
            const string brand_name = uppercase_first(brand_type_name(brand, true));
            const size_t suffix_len = next_glyph(const_cast<char*>(brand_name.c_str()))
                                      - brand_name.c_str();
            const string suffix = brand_name.substr(0, suffix_len);
            inf.db_key = "Cleave+";
            inf.light_text = T_("Cleave+");
            inf.light_text_formatted = make_stringf(T_("<red>C<yellow>l<green>e<cyan>a<lightblue>v<magenta>e<lightmagenta>+<white>%s"),
                                                    suffix.c_str());
            inf.short_text = make_stringf(T_("blessing of cleaving (%s)"),
                                          brand_type_name(brand, false));
            {
                ScopedLangEn english;
                inf.short_db_key = make_stringf("blessing of cleaving (%s)",
                                                brand_type_name(brand, false));
            }
        }
        break;

        case XOM_BLESSING_CHAOS_EISEGESIS:
        {
            const spell_type spell = static_cast<spell_type>(you.props[EISEGESIS_SPELL].get_int());
            inf.db_key = "Eisegesis";
            inf.light_text = C_("status", "Eisegesis");
            inf.light_text_formatted = T_("<red>E<lightred>i<yellow>s<green>e<cyan>g<lightcyan>e<blue>s<magenta>i<lightmagenta>s");
            inf.short_text = make_stringf(T_("blessing of eisegesis (%s)"),
                                          spell_title(spell));
            {
                ScopedLangEn english;
                inf.short_db_key = make_stringf("blessing of eisegesis (%s)",
                                                spell_title(spell));
            }
            break;
        }

        case XOM_BLESSING_GUARDIAN:
        {
            const monster_type gtype = xom_guardian_type();
            inf.db_key = "Guardian";
            inf.light_text = T_("Guardian");
            inf.light_text_formatted = T_("<red>G<lightred>u<yellow>a<green>r<lightgreen>d<blue>i<lightblue>a<lightmagenta>n");
            inf.short_text = make_stringf(T_("blessing of guardians (%s)"),
                                          mons_type_name(gtype, DESC_PLAIN).c_str());
            {
                ScopedLangEn english;
                inf.short_db_key = make_stringf("blessing of guardians (%s)",
                                                mons_type_name(gtype, DESC_PLAIN).c_str());
            }
            break;
        }

        case XOM_BLESSING_SPELLSTRIDE:
        {
            const spell_type spell = static_cast<spell_type>(you.props[XOM_SPELLSTRIDE_SPELL].get_int());
            inf.db_key = "Spellstride";
            inf.light_text = T_("Spellstride");
            inf.light_text_formatted = T_("<red>S<lightred>p<yellow>e<green>l<lightgreen>l<lightcyan>s"
                                          "<cyan>t<blue>r<lightblue>i<magenta>d<lightmagenta>e");
            inf.short_text = make_stringf(T_("blessing of spellstride (%s)"),
                                          spell_title(spell));
            {
                ScopedLangEn english;
                inf.short_db_key = make_stringf("blessing of spellstride (%s)",
                                                spell_title(spell));
            }
            break;
        }

        case XOM_BLESSING_MANNEQUINS:
        {
            const int count = you.props.exists(XOM_MANNEQUIN_TROUPE)
                                ? you.props[XOM_MANNEQUIN_TROUPE].get_vector().size() : 0;
            inf.light_text = count > 1 ? T_("Troupe+") : T_("Troupe");
            // Publish the raw English stem so the status-light description
            // lookup reaches the matching status.txt entry.
            inf.db_key = count > 1 ? "Troupe+" : "Troupe";
            string count_msg = make_stringf(T_("<lightblue>(+%d)</lightblue>"), count);
            inf.light_text_formatted = make_stringf(T_("<red>T<yellow>r<green>o<cyan>u<lightblue>p<magenta>e %s"),
                                                    count > 0 ? count_msg.c_str() : "");
            inf.short_db_key = "blessing of mannequins";
            inf.short_text = T_("blessing of mannequins");
            break;
        }

        case XOM_BLESSING_BATTLESHAPE:
        {
            const monster* shape = find_chaos_battleshape();
            const bool charged = shape && shape->has_ench(ENCH_SPELL_CHARGED);
            inf.db_key = "Battleshape";
            inf.light_text = C_("status", "Battleshape");
            inf.light_text_formatted = make_stringf(T_("<red>B<lightred>a<yellow>t<green>t<lightgreen>l<cyan>e"
                                                       "<lightcyan>s<blue>h<lightblue>a<magenta>p<lightmagenta>e%s"),
                                                    charged ? "<white>!!!" : "");
            inf.short_db_key = "blessing of battleshape";
            inf.short_text = T_("blessing of battleshape");
            break;
        }

        case XOM_BLESSING_PROTEAN:
            inf.db_key = "Protean";
            inf.light_text = T_("Protean");
            inf.light_text_formatted = T_("<red>P<yellow>r<green>o<cyan>t<blue>e<lightblue>a<magenta>n");
            inf.short_db_key = "blessing of protean form";
            inf.short_text = T_("blessing of protean form");
            break;

        case XOM_BLESSING_SNEAKY:
            inf.db_key = "Sneaky";
            inf.light_text = T_("Sneaky");
            inf.light_text_formatted = T_("<red>S<yellow>n<green>e<blue>a<lightblue>k<lightmagenta>y");
            inf.short_db_key = "blessing of disguise";
            inf.short_text = T_("blessing of disguise");
            break;

        default:
        break;
    }
}

/**
 * Does a given duration tick down simply over time?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      Whether the duration's end_msg is non-null.
 */
bool duration_decrements_normally(duration_type dur)
{
    return _lookup_duration(dur)->decr.end.msg != nullptr;
}

/**
 * What message should a given duration print when it expires, if any?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      A message to print for the duration when it ends.
 */
const char *duration_end_message(duration_type dur)
{
    return _lookup_duration(dur)->decr.end.msg;
}

/**
 * What message should a given duration print when it passes its
 * expiring threshold, if any?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      A message to print.
 */
const char *duration_expire_message(duration_type dur)
{
    return _lookup_duration(dur)->decr.expire_msg.msg;
}

/**
 * How much should the duration be decreased by when it passes its
 * expiring threshold (to fuzz the remaining time), if at all?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      A random value to reduce the remaining duration by; may be 0.
 */
int duration_expire_offset(duration_type dur)
{
    return _lookup_duration(dur)->decr.expire_msg.offset();
}

/**
 * At what number of turns remaining is the given duration considered to be
 * 'expiring', for purposes of messaging & status light colouring?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      The maximum number of remaining turns at which the duration
 *              is considered 'expiring'; may be 0.
 */
int duration_expire_point(duration_type dur)
{
    return _lookup_duration(dur)->expire_threshold * BASELINE_DELAY;
}

/**
 * What channel should the duration messages be printed in?
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 * @return      The appropriate message channel, e.g. MSGCH_RECOVERY.
 */
msg_channel_type duration_expire_chan(duration_type dur)
{
    return _lookup_duration(dur)->decr.recovery ? MSGCH_RECOVERY
                                                : MSGCH_DURATION;
}

/**
 * If a duration has some special effect when ending, trigger it.
 *
 * @param dur   The duration in question (e.g. DUR_PETRIFIED).
 */
void duration_end_effect(duration_type dur)
{
    if (_lookup_duration(dur)->decr.end.on_end)
        _lookup_duration(dur)->decr.end.on_end();
}

// Order of 'priority' status lights, to be drawn left-to-right on the HUD.
// Any durations or statuses not listed here will be drawn afterward in enum order.
static const vector<unsigned int> important_statuses =
{
    STATUS_XOM_BLESSING,
    STATUS_TESSERACT,
    STATUS_ORB,
    STATUS_ZOT,
    STATUS_STAT_ZERO,
    DUR_PARALYSIS,
    DUR_CONF,
    DUR_PETRIFYING,
    DUR_PETRIFIED,
    DUR_BERSERK,
    DUR_TELEPORT,
    DUR_ENKINDLED,
    STATUS_MNEMOPHAGE,
    DUR_HASTE,
    DUR_SLOW,
    STATUS_SPEED,
    DUR_DEATHS_DOOR,
    DUR_BLINK_COOLDOWN,
    DUR_BERSERK_COOLDOWN,
    DUR_EXHAUSTED,
    DUR_WORD_OF_CHAOS_COOLDOWN,
    DUR_DEATHS_DOOR_COOLDOWN,
    DUR_QUAD_DAMAGE,
    STATUS_SERPENTS_LASH,
};

status_iterator::status_iterator()
    : current(0), in_priority_phase(true)
{
    done.reset(false);
}

status_iterator::operator bool() const
{
    return current <= STATUS_LAST_STATUS;
}

int status_iterator::operator *() const
{
    if (in_priority_phase)
        return important_statuses[current];
    return current;
}

const int* status_iterator::operator->() const
{
    return &current;
}

void status_iterator::operator ++()
{
    if (in_priority_phase)
    {
        done.set(important_statuses[current]);
        if (++current >= (int)important_statuses.size())
        {
            in_priority_phase = false;
            current = -1;
            ++(*this);
        }
    }
    else
    {
        if (current <= STATUS_LAST_STATUS)
            ++current;
        while (current <= STATUS_LAST_STATUS && done[current])
            ++current;
    }
}

void status_iterator::operator++(int)
{
    ++(*this);
}
