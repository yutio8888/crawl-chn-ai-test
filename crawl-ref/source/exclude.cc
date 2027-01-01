/**
 * @file
 * @brief Code related to travel exclusions.
**/

#include "AppHdr.h"

#include "exclude.h"

#include <algorithm>
#include <sstream>

#include "act-iter.h"
#include "cloud.h"
#include "coord.h"
#include "coordit.h"
#include "database.h"
#include "dgn-overview.h"
#include "english.h"
#include "env.h"
#include "hints.h"
#include "feature.h"
#include "lang-en-guard.h"
#include "libutil.h"
#include "mon-util.h"
#include "options.h"
#include "player-notices.h"
#include "stringutil.h"
#include "tags.h"
#include "terrain.h"
#include "tiles-build-specific.h"
#include "travel.h"
#include "view.h"
#include "unwind.h"

// defined in dgn-overview.cc
extern set<pair<string, level_id> > auto_unique_annotations;

static bool _mon_needs_auto_exclude(const monster* mon, bool sleepy = false)
{
    // These include the base monster's name in their name, but we don't
    // want things in the auto_exclude option to match them.
    if (mons_class_is_remnant(mon->type)
        || mons_class_is_test(mon->type)) // don't autoexclude test statues/spawners
    {
        return false;
    }

    // Please don't autoexclude your friends. It'll hurt their feelings.
    if (mon->wont_attack())
        return false;

    if (mon->is_stationary())
        return !sleepy;

    // Auto exclusion only makes sense if the monster is still asleep.
    return mon->asleep();
}

// Check whether a given monster is listed in the auto_exclude option.
static bool _need_auto_exclude(const monster* mon, bool sleepy = false)
{
    // Use English name for pattern matching — mon->name() returns Chinese
    // in ZH mode, which would never match the English option patterns.
    const monsterentry *me = get_monster_data(mon->type);
    if (!me)
        return false;
    string name = me->name;
    lowercase(name);

    for (const text_pattern &pat : Options.auto_exclude)
    {
        if (pat.matches(name)
            && _mon_needs_auto_exclude(mon, sleepy)
            && (mon->base_attitude == ATT_HOSTILE))
        {
            return true;
        }
    }

    return false;
}

/**
 * Adds auto-exclusions for any monsters in LOS that need them.
 */
void add_auto_excludes()
{
    if (!is_map_persistent() || !map_bounds(you.pos()))
        return;

    vector<monster*> mons;
    // We don't use LOS_DEFAULT because we want to include monsters that are
    // currently visible via revelation.
    for (monster_near_iterator mi(you.pos(), LOS_NONE); mi; ++mi)
    {
        monster *mon = *mi;
        if (!you.can_see(*mon))
            continue;

        if (mon->is_summoned())
            continue;

        // Something of a speed hack, but some vaults have a TON of plants.
        if (mon->is_firewood())
            continue;
        if (_need_auto_exclude(mon) && !is_exclude_root(mon->pos()))
        {
            int radius = LOS_MAX_RANGE;
            // Sting and Harpoon Shot's minimum ranges, respectively.
            if (mon->type == MONS_SCRUB_NETTLE)
                radius = min(radius, 4);
            else if (mon->type == MONS_STARFLOWER)
                radius = min(radius, 6);

            set_exclude(mon->pos(), radius, true);
            mons.emplace_back(mon);
        }
    }

    if (mons.empty())
        return;

    mprf(MSGCH_WARN, T_("Marking area around %s as unsafe for travelling."),
            describe_monsters_condensed(mons).c_str());
    learned_something_new(HINT_AUTO_EXCLUSION);
}

// The opacity for an exclusion rooted at p.
static const opacity_func &_exclusion_opacity(const coord_def &p)
{
    const monster_info *mi = env.map_knowledge(p).monsterinfo();
    // Don't exclude past glass for stationary monsters.
    if (mi && mi->is_stationary())
        return opc_excl_no_trans;
    return opc_excl;
}

travel_exclude::travel_exclude(const coord_def &p, int r,
                               bool autoexcl, string dsc, bool vaultexcl)
    : pos(p), radius(r),
      los(p, _exclusion_opacity(p), circle_def(r, C_SQUARE)),
      uptodate(false), autoex(autoexcl), desc(dsc), vault(vaultexcl)
{
    set_los();
}

// For exclude_map[p] = foo;
travel_exclude::travel_exclude()
    : pos(-1, -1), radius(-1),
      los(coord_def(-1, -1), opc_excl, circle_def(-1, C_SQUARE)),
      uptodate(false), autoex(false), desc(""), vault(false)
{
}

extern exclude_set curr_excludes; // in travel.cc

void travel_exclude::set_los()
{
    uptodate = true;
    if (radius > 1)
    {
        los.set_opacity(_exclusion_opacity(pos));
        // Radius might have been changed, and this is cheap.
        los.set_bounds(circle_def(radius, C_SQUARE));
        los.update();
    }
}

bool travel_exclude::affects(const coord_def& p) const
{
    if (!uptodate)
    {
        mprf(MSGCH_ERROR, "exclusion not up-to-date: e (%d,%d) p (%d,%d)",
             pos.x, pos.y, p.x, p.y);
    }
    if (radius == 0)
        return p == pos;
    else if (radius == 1)
        return (p - pos).rdist() <= 1;
    else
        return los.see_cell(p);
}

bool travel_exclude::in_bounds(const coord_def &p) const
{
    return radius == 0 && p == pos
           || radius == 1 && (p - pos).rdist() <= 1
           || los.in_bounds(p);
}

/////////////////////////////////////////////////////////////////////////

exclude_set::exclude_set()
{
}

void exclude_set::clear()
{
    exclude_roots.clear();
    exclude_points.clear();
}

void exclude_set::erase(const coord_def &p)
{
    auto it = exclude_roots.find(p);

    if (it == exclude_roots.end())
        return;

    travel_exclude old_ex = it->second;
    exclude_roots.erase(it);

    recompute_excluded_points();
}

void exclude_set::add_exclude(travel_exclude &ex)
{
    add_exclude_points(ex);
    exclude_roots[ex.pos] = ex;
}

void exclude_set::add_exclude(const coord_def &p, int radius,
                              bool autoexcl, string desc,
                              bool vaultexcl)
{
    travel_exclude ex(p, radius, autoexcl, desc, vaultexcl);
    add_exclude(ex);
}

void exclude_set::add_exclude_points(travel_exclude& ex)
{
    if (ex.radius == 0)
    {
        exclude_points.insert(ex.pos);
        return;
    }

    if (!ex.uptodate)
        ex.set_los();
    else
        ex.los.update();

    // Cap the range of any exclusion by the player's default LoS in their
    // current form and equipment.
    const int radius = min(ex.radius, (int)you.normal_vision);
    for (radius_iterator ri(ex.pos, radius, C_SQUARE); ri; ++ri)
        if (ex.affects(*ri))
            exclude_points.insert(*ri);
}

void exclude_set::update_excluded_points(bool recompute_los)
{
    for (iterator it = exclude_roots.begin(); it != exclude_roots.end(); ++it)
    {
        travel_exclude &ex = it->second;
        if (!ex.uptodate)
        {
            recompute_excluded_points(recompute_los);
            return;
        }
    }
}

void exclude_set::recompute_excluded_points(bool recompute_los)
{
    exclude_points.clear();
    for (iterator it = exclude_roots.begin(); it != exclude_roots.end(); ++it)
    {
        travel_exclude &ex = it->second;
        if (recompute_los)
            ex.set_los();
        add_exclude_points(ex);
    }
}

bool exclude_set::is_excluded(const coord_def &p) const
{
    return exclude_points.count(p);
}

bool exclude_set::is_exclude_root(const coord_def &p) const
{
    return exclude_roots.count(p);
}

travel_exclude* exclude_set::get_exclude_root(const coord_def &p)
{
    return map_find(exclude_roots, p);
}

size_t exclude_set::size() const
{
    return exclude_roots.size();
}

bool exclude_set::empty() const
{
    return exclude_roots.empty();
}

exclude_set::const_iterator exclude_set::begin() const
{
    return exclude_roots.begin();
}

exclude_set::const_iterator exclude_set::end() const
{
    return exclude_roots.end();
}

exclude_set::iterator exclude_set::begin()
{
    return exclude_roots.begin();
}

exclude_set::iterator exclude_set::end()
{
    return exclude_roots.end();
}

/////////////////////////////////////////////////////////////////////////

static void _mark_excludes_non_updated(const coord_def &p)
{
    for (auto &entry : curr_excludes)
    {
        travel_exclude &ex = entry.second;
        ex.uptodate = ex.uptodate && !ex.in_bounds(p);
    }
}

void init_exclusion_los()
{
    curr_excludes.recompute_excluded_points(true);
}

static bool _is_gate_that_spreads_exclusion(coord_def c,
                                            dungeon_feature_type type)
{
    if (!map_bounds(c))
        return false;

    if (env.grid(c) != type)
        return false;

    travel_exclude* exc = curr_excludes.get_exclude_root(c);
    if (!exc || exc->radius != 0)
        return false;

    string prop = env.markers.property_at(c, MAT_ANY, "connected_exclude");
    if (!prop.empty())
        return false;

    return true;
}

static void _exclude_gate(const coord_def& p, bool del = false)
{
    set<coord_def> all_doors;
    find_connected_identical(p, all_doors, true);
    for (const auto& dc : all_doors)
    {
        if (del)
            del_exclude(dc);
        else
            set_exclude(dc, 0);
    }
}

static void _update_gate_exclusions(coord_def c)
{
    const dungeon_feature_type feat = env.map_knowledge(c).feat();
    if (!feat_is_door(feat))
        return;

    travel_exclude* exc = curr_excludes.get_exclude_root(c);
    if (exc)
        return;

    string prop = env.markers.property_at(c, MAT_ANY, "connected_exclude");
    if (!prop.empty())
        return;

    if (_is_gate_that_spreads_exclusion(c + coord_def(1, 0), feat)
        || _is_gate_that_spreads_exclusion(c + coord_def(-1, 0), feat)
        || _is_gate_that_spreads_exclusion(c + coord_def(0, 1), feat)
        || _is_gate_that_spreads_exclusion(c + coord_def(0, -1), feat))
    {
        _exclude_gate(c);
    }
}

/*
 * Update exclusions' LOS to reflect changes within their range.
 * "changed" is a list of coordinates that have been changed.
 * Only exclusions that might have one of the changed points
 * in view are updated.
 */
void update_exclusion_los(vector<coord_def> changed)
{
    if (changed.empty())
        return;

    for (coord_def c : changed)
    {
        _mark_excludes_non_updated(c);
        _update_gate_exclusions(c);
    }

    curr_excludes.update_excluded_points(true);
}

bool is_excluded(const coord_def &p, const exclude_set &exc)
{
    return exc.is_excluded(p);
}

bool is_exclude_root(const coord_def &p)
{
    return curr_excludes.get_exclude_root(p);
}

int get_exclusion_radius(const coord_def &p)
{
    if (travel_exclude *exc = curr_excludes.get_exclude_root(p))
    {
        if (!exc->radius)
            return 1;
        else
            return exc->radius;
    }
    return 0;
}

// Older Chinese saves contain display names. Recognise only exact known
// names; arbitrary user/vault descriptions remain unchanged.
static string _exclusion_description(const string &description, bool display)
{
    string name = description;
    bool detected = false;
    {
        unwind_var<lang_t> chinese(Options.language, lang_t::ZH);
        const string suffixes[] = { " (detected)", T_(" (detected)") };
        for (const string &suffix : suffixes)
            if (!suffix.empty() && ends_with(name, suffix))
            {
                name.resize(name.size() - suffix.size());
                detected = true;
                break;
            }
    }
    string result = name;
    bool known = false;
    for (int i = 0; i < NUM_MONSTERS; ++i)
    {
        const monster_type type = static_cast<monster_type>(i);
        if (!get_monster_data(type))
            continue;
        const string english = mons_type_name_en(type, DESC_PLAIN);
        string chinese;
        {
            unwind_var<lang_t> language(Options.language, lang_t::ZH);
            chinese = mons_type_name(type, DESC_PLAIN);
        }
        // Old Chinese snapshots included the English article for M_NAME_THE.
        const bool legacy_the = mons_is_the(type) && name == "the " + chinese;
        if (name == english || name == chinese || legacy_the)
        {
            result = display ? mons_type_name(type, DESC_PLAIN) : english;
            known = true;
            break;
        }
    }
    if (!known)
        for (int i = 0; i < NUM_FEATURES; ++i)
        {
            const auto feat = static_cast<dungeon_feature_type>(i);
            if (is_valid_feature_type(feat) && name == feat_type_name(feat))
            {
                result = !display ? name : name == "water"
                    ? C_("exclusion terrain", "water") : T_(name.c_str());
                known = true;
                break;
            }
        }
    if (!known)
        return description;
    if (detected)
        result += display ? T_(" (detected)") : " (detected)";
    return result;
}

bool is_cloud_exclusion(const string &description)
{
    unwind_var<lang_t> chinese(Options.language, lang_t::ZH);
    for (int i = CLOUD_NONE + 1; i < NUM_CLOUD_TYPES; ++i)
    {
        const auto type = static_cast<cloud_type>(i);
        if (description == cloud_type_name_en(type, true) + " cloud"
            || description == make_stringf(T_("%s cloud"),
                                           cloud_type_name(type, true).c_str()))
        {
            return true;
        }
    }
    return false;
}

string get_exclusion_desc(const coord_def &p)
{
    if (travel_exclude *exc = curr_excludes.get_exclude_root(p))
        return exc->desc;
    return "";
}

#ifdef USE_TILE
// update Gmap for squares surrounding exclude centre
static void _tile_exclude_gmap_update(const coord_def &p)
{
    for (int x = -8; x <= 8; x++)
        for (int y = -8; y <= 8; y++)
        {
            const coord_def pc(p.x + x, p.y + y);
            tiles.update_minimap(pc);
        }
}
#endif

static void _exclude_update()
{
    set_level_exclusion_annotation(curr_excludes.get_exclusion_desc(level_id::current()));
    travel_cache.update_excludes();
}

static void _exclude_update(const coord_def &p)
{
#ifdef USE_TILE
    _tile_exclude_gmap_update(p);
#else
    UNUSED(p);
#endif
    _exclude_update();
}

// Catch up exclude updates from set_exclude with defer_updates=true.
//
// Warning: For tiles, this assumes all changed exclude centres
//          are still there, so this won't work as is for
//          del_exclude.
void deferred_exclude_update()
{
    _exclude_update();
#ifdef USE_TILE
    for (const auto &entry : curr_excludes)
        _tile_exclude_gmap_update(entry.second.pos);
#endif
}

void clear_excludes()
{
#ifdef USE_TILE
    // Tiles needs to update the minimap for each exclusion that is removed,
    // but the exclusions need to be removed first. Therefore, make a copy
    // of the current set of exclusions and iterate through the copy below.
    exclude_set excludes = curr_excludes;
#endif

    curr_excludes.clear();
    clear_level_exclusion_annotation();

#ifdef USE_TILE
    for (const auto &entry : excludes)
        _tile_exclude_gmap_update(entry.second.pos);
#endif

    _exclude_update();
}

// Cycles the radius of an exclusion, including "off" state;
// may start at 0 < radius < LOS_RADIUS, but won't cycle there.
void cycle_exclude_radius(const coord_def &p)
{
    if (travel_exclude *exc = curr_excludes.get_exclude_root(p))
    {
        if (feat_is_door(env.map_knowledge(p).feat()))
        {
            _exclude_gate(p, exc->radius == 0);
            return;
        }
        if (exc->radius > 0)
            set_exclude(p, 0);
        else
            del_exclude(p);
    }
    else
        set_exclude(p, LOS_MAX_RANGE);
}

// Remove a possible exclude.
void del_exclude(const coord_def &p)
{
    curr_excludes.erase(p);
    _exclude_update(p);
}

// Set or update an exclude.
void set_exclude(const coord_def &p, int radius, bool autoexcl, bool vaultexcl,
                 bool defer_updates)
{
    if (!is_map_persistent())
        return;

    if (!in_bounds(p))
        return;

    if (travel_exclude *exc = curr_excludes.get_exclude_root(p))
    {
        if (exc->desc.empty() && defer_updates)
        {
            if (cloud_struct* cloud = cloud_at(p))
                exc->desc = cloud_type_name_en(cloud->type, true) + " cloud";
        }
        else if (exc->radius == radius)
            return;

        exc->radius   = radius;
        exc->uptodate = false;
        curr_excludes.recompute_excluded_points();
    }
    else
    {
        string desc = "";
        if (!defer_updates)
        {
            // Don't list a monster in the exclusion annotation if the
            // exclusion was triggered by e.g. the flamethrowers' lua check.
            const map_cell& cell = env.map_knowledge(p);
            if (cell.mon_type() != MONS_NO_MONSTER)
            {
                desc = mons_type_name_en(cell.mon_type(), DESC_PLAIN);
                if (cell.detected_monster())
                    desc += " (detected)";
            }
            else
            {
                const dungeon_feature_type feat = cell.feat();
                desc = feat_type_name(feat);
            }
        }
        else if (cloud_struct* cloud = cloud_at(p))
            desc = cloud_type_name_en(cloud->type, true) + " cloud";

        curr_excludes.add_exclude(p, radius, autoexcl, desc, vaultexcl);
    }

    if (!defer_updates)
        _exclude_update(p);
}

// If a cell that was placed automatically no longer contains the original
// monster (or it is invisible), or if the player is no longer vulnerable to a
// damaging cloud, then remove the exclusion.
void maybe_remove_autoexclusion(const coord_def &p)
{
    if (travel_exclude *exc = curr_excludes.get_exclude_root(p))
    {
        if (!exc->autoex)
            return;

        const monster* m = monster_at(p);
        // We don't want to remove excluded clouds, check exc desc
        // XXX: This conditional is a mess.
        string desc = exc->desc;
        bool cloudy_exc = is_cloud_exclusion(desc);
        if ((!m || !you.can_see(*m)
                || !_need_auto_exclude(m)
                || mons_type_name_en(m->type, DESC_PLAIN)
                   != _exclusion_description(desc, false))
            && !cloudy_exc)
        {
            del_exclude(p);
        }
        else if (cloudy_exc && you.cloud_immune())
            del_exclude(p);
    }
}

// Summarise structured exclusions for either storage or display. Group by
// canonical identity before applying display names and Chinese grammar.
string exclude_set::get_exclusion_desc(level_id level, bool display) const
{
    map<string, int> counts;
    set<string> unique_names;
    for (const auto &annotation : auto_unique_annotations)
        if (annotation.second == level)
            unique_names.insert(_exclusion_description(annotation.first, false));
    int count_other = 0;
    for (const auto &entry : exclude_roots)
    {
        const string &raw = entry.second.desc;
        if (is_cloud_exclusion(raw))
            continue;
        const string name = _exclusion_description(raw, false);
        if (unique_names.count(name))
            continue;
        if (name.empty())
            ++count_other;
        else
            ++counts[name];
    }

    const auto format = [&]() -> string
    {
        vector<string> descriptions;
        for (const auto &entry : counts)
        {
            const string name = display
                ? _exclusion_description(entry.first, true) : entry.first;
            if (entry.second == 1)
                descriptions.push_back(name);
            else
            {
                const string plural = Options.language == lang_t::ZH
                    ? name : pluralise(name);
                descriptions.push_back(make_stringf(T_("%d %s"),
                                                    entry.second, plural.c_str()));
            }
        }
        if (count_other)
        {
            const string count_format = descriptions.empty()
                ? (count_other == 1 ? T_("%d exclusion") : T_("%d exclusions"))
                : (count_other == 1 ? T_("%d more exclusion")
                                    : T_("%d more exclusions"));
            descriptions.push_back(make_stringf(count_format.c_str(), count_other));
        }
        if (descriptions.empty())
            return "";
        string prefix;
        if (descriptions.size() > 1 || !count_other)
        {
            prefix = descriptions.size() > 1 ? T_("exclusions:")
                                             : T_("exclusion:");
        }
        if (!prefix.empty() && Options.language != lang_t::ZH)
            prefix += " ";
        return prefix + comma_separated_line(descriptions.begin(),
                                             descriptions.end(),
                Options.language == lang_t::ZH ? T_(",") : T_(" and "),
                Options.language == lang_t::ZH ? T_(",") : ", ");
    };
    if (display)
        return format();
    ScopedLangEn english;
    return format();
}

void marshallExcludes(writer& outf, const exclude_set& excludes)
{
    marshallShort(outf, excludes.size());
    if (excludes.size())
    {
        for (const auto &entry : excludes)
        {
            const travel_exclude &ex = entry.second;
            marshallCoord(outf, ex.pos);
            marshallShort(outf, ex.radius);
            marshallBoolean(outf, ex.autoex);
            marshallString(outf, ex.desc);
            // XXX: marshall travel_exclude::vault?
        }
        marshallSet(outf, excludes.exclude_points, marshallCoord);
    }
}

void unmarshallExcludes(reader& inf, int minorVersion, exclude_set &excludes)
{
    UNUSED(minorVersion);
    excludes.clear();
    int nexcludes = unmarshallShort(inf);
    if (nexcludes)
    {
        for (int i = 0; i < nexcludes; ++i)
        {
            const coord_def c      = unmarshallCoord(inf);
            const int radius       = unmarshallShort(inf);
            const bool autoexcl    = unmarshallBoolean(inf);
            const string desc      = unmarshallString(inf);
            excludes.add_exclude(c, radius, autoexcl, desc);
        }
#if TAG_MAJOR_VERSION == 34
        if (minorVersion >= TAG_MINOR_SAVE_EXCLUDE_POINTS)
#endif
            unmarshallSet(inf, excludes.exclude_points, unmarshallCoord);
    }
}
