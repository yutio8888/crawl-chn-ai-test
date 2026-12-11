/**
 * @file
 * @brief Code for the god menu.
 * @todo The god menu.
 */

#include "AppHdr.h"

#include "god-menu.h"

#include "colour.h"
#include "i18n.h"
#include "libutil.h"
#include "religion.h"
#include "terrain.h"
#include "tilepick.h"
#include "tileview.h"

GodMenuEntry::GodMenuEntry(god_type god_, bool long_name) :
    MenuEntry(god_name(god_, long_name), MEL_ITEM, 1, 0),
    god(god_)
{
    if (god == GOD_SHINING_ONE)
        hotkeys.push_back('1');
    else
    {
        // Use the first letter of the English short name as the hotkey,
        // so that Chinese (CJK) display names don't break keyboard shortcuts.
        const char key_char = _god_name_en(god)[0];
        hotkeys.push_back(key_char);
        hotkeys.push_back(toalower(key_char));
    }
    int c = god_message_altar_colour(god);
    colour_text = colour_to_str(c);
    data = &text;

    const dungeon_feature_type feat = altar_for_god(god_);
    if (feat)
    {
        const tileidx_t idx = tileidx_feature_base(feat);
        add_tile(tile_def(pick_dngn_tile(idx, ui_random(INT_MAX))));
    }
}

string GodMenuEntry::get_filter_text() const
{
    // Xom's detail title is weighted. Keep searches for the Elder title
    // independent of which name the next visit happens to draw.
    const string long_name = god == GOD_XOM ? T_("Xom the Elder Chaos God")
                                            : god_name(god, true);
    return text + "\n" + _god_name_en(god) + "\n" + long_name;
}

string GodMenuEntry::_get_text_preface() const
{
    if (level == MEL_ITEM && hotkeys.size())
    {
        char buf[300];
        // XX this probably breaks local tiles hotkey handling?
        snprintf(buf, sizeof buf, " <%s>%c</%s> - ",  colour_text.c_str(),
                 hotkeys[0], colour_text.c_str());
        return string(buf);
    }
    return "";
}
