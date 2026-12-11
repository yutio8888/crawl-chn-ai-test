#include "AppHdr.h"
#include "database.h"
#ifdef USE_TILE_LOCAL
#include "tilereg-spl.h"
#include "cio.h"
#include "describe.h"
#include "libutil.h"
#include "macro.h"
#include "message.h"
#include "output.h"
#include "prompt.h"
#include "spl-cast.h"
#include "spl-util.h"
#include "stringutil.h"
#include "tile-inventory-flags.h"
#include "rltiles/tiledef-icons.h"
#include "rltiles/tiledef-main.h"
#include "tilepick.h"
#include "tiles-build-specific.h"
#include "tilereg-cmd.h"
#include "topbar-drawer.h"
#include "tilefont.h"
#include "rltiles/tiledef-gui.h"
SpellRegion::SpellRegion(const TileRegionInit &init, bool check_range,
                         bool quick_access)
    : GridRegion(init), m_check_range(check_range), m_quick_access(quick_access)
{
}
// A category icon with a visible plus denotes access to the complete list.
// Draw the label at the reading font size, independently of tile scaling.
void SpellRegion::render()
{
    GridRegion::render();
    if (!m_quick_access || mx <= 0 || m_items.empty() || m_items.back().idx != -1)
        return;
    const int index = m_items.size() - 1;
    auto* font = tiles.get_msg_font();
    font->render_string(sx + ox + (index % mx + 1) * dx - font->char_width(),
                        sy + oy + (index / mx + 1) * dy - font->char_height(),
                        formatted_string("+", YELLOW));
}
void SpellRegion::activate()
{
    if (!you.spell_no)
    {
        canned_msg(MSG_NO_SPELLS);
        flush_prev_message();
    }
}
void SpellRegion::draw_tag()
{
    if (m_cursor == NO_CURSOR)
        return;
    int curs_index = cursor_index();
    if (curs_index >= (int)m_items.size())
        return;
    int idx = m_items[curs_index].idx;
    if (idx == -1)
    {
        if (m_quick_access)
            draw_desc(T_("All spells"));
        return;
    }
    const spell_type spell = (spell_type) idx;
    const string failure = failure_rate_to_string(raw_spell_fail(spell));
    string desc = make_stringf(T_("%d MP    %s    (%s)"), spell_mana(spell),
                               spell_title(spell), failure.c_str());
    draw_desc(desc.c_str());
}
int SpellRegion::handle_mouse(wm_mouse_event &event)
{
    unsigned int item_idx = UINT_MAX;
    const bool selected = place_cursor(event, item_idx);
    // GridRegion marks idx=-1 as empty, but sets item_idx only for a valid
    // command-mode press. Intercept our overflow before any spell/talent API.
    if (m_quick_access && item_idx < m_items.size() && m_items[item_idx].idx == -1)
    {
        if (event.button != wm_mouse_event::LEFT && event.button != wm_mouse_event::RIGHT)
            return 0;
        show_topbar_command_menu(nullptr, CommandMenuSection::SPELLS);
        return CK_MOUSE_CMD;
    }
    if (!selected || tile_command_not_applicable(CMD_CAST_SPELL, true))
        return 0;
    const spell_type spell = (spell_type) m_items[item_idx].idx;
    if (event.button == wm_mouse_event::LEFT)
    {
        m_last_clicked_item = item_idx;
        tiles.set_need_redraw();
        if (cast_a_spell(m_check_range, spell) == spret::abort)
            flush_input_buffer(FLUSH_ON_FAILURE);
        return CK_MOUSE_CMD;
    }
    else if (spell != NUM_SPELLS && event.button == wm_mouse_event::RIGHT)
    {
        describe_spell(spell);
        redraw_screen();
        update_screen();
        return CK_MOUSE_CMD;
    }
    return 0;
}
bool SpellRegion::update_tab_tip_text(string &tip, bool active)
{
    const string prefix1 = active ? "" : string(T_("[L-Click]")) + " ";
    const char *prefix2 = active ? "" : "          ";
    tip = make_stringf("%s%s\n%s%s",
                       prefix1.c_str(), T_("Display memorised spells"),
                       prefix2, T_("Cast spells"));
    return true;
}
bool SpellRegion::update_tip_text(string& tip)
{
    if (m_cursor == NO_CURSOR)
        return false;
    unsigned int item_idx = cursor_index();
    if (item_idx >= m_items.size())
        return false;
    if (m_items[item_idx].idx == -1)
    {
        if (!m_quick_access)
            return false;
        tip = T_("All spells");
        return true;
    }
    int flag = m_items[item_idx].flag;
    vector<command_type> cmd;
    if (flag & TILEI_FLAG_INVALID)
        tip = T_("You cannot cast this spell right now.");
    else
    {
        tip = T_("[L-Click] Cast (%)");
        cmd.push_back(CMD_CAST_SPELL);
    }
    tip += T_("\n[R-Click] Describe (%)");
    cmd.push_back(CMD_DISPLAY_SPELLS);
    insert_commands(tip, cmd);
    return true;
}
bool SpellRegion::update_alt_text(string &alt)
{
    if (m_cursor == NO_CURSOR)
        return false;
    unsigned int item_idx = cursor_index();
    if (item_idx >= m_items.size())
        return false;
    if (m_items[item_idx].idx == -1)
    {
        if (!m_quick_access)
            return false;
        alt = T_("All spells");
        return true;
    }
    if (m_last_clicked_item >= 0
        && item_idx == (unsigned int) m_last_clicked_item)
    {
        return false;
    }
    int idx = m_items[item_idx].idx;
    const spell_type spell = (spell_type) idx;
    describe_info inf;
    get_spell_desc(spell, inf);
    alt = process_description(inf, false);
    return true;
}
int SpellRegion::get_max_slots()
{
    return MAX_KNOWN_SPELLS;
}
void SpellRegion::pack_buffers()
{
    if (m_items.size()==0)
        return;
    int i = 0;
    for (int y = 0; y < my; y++)
    {
        if (i >= (int)m_items.size())
            break;
        for (int x = 0; x < mx; x++)
        {
            if (i >= (int)m_items.size())
                break;
            InventoryTile &item = m_items[i++];
            if (item.flag & TILEI_FLAG_INVALID)
                m_buf.add_icons_tile(TILEI_MESH, x, y);
            if (item.flag & TILEI_FLAG_CURSOR)
                m_buf.add_icons_tile(TILEI_CURSOR, x, y);
            // Vehumet gift
            if (item.flag & TILEI_FLAG_EQUIP)
                m_buf.add_main_tile(TILE_ITEM_SLOT_VEHUMET, x, y);
            if (item.quantity != -1)
                draw_number(x, y, item.quantity);
            if (item.tile)
                m_buf.add_spell_tile(item.tile, x, y);
        }
    }
}
void SpellRegion::update()
{
    m_items.clear();
    m_dirty = true;
    if (mx * my == 0)
        return;
    const bool overflow = m_quick_access && you.spell_no > min(22, mx*my);
    const unsigned int max_spells = min(22, mx*my - (overflow ? 1 : 0));
    for (int i = 0; i < 52 && m_items.size() < max_spells; ++i)
    {
        const char letter = index_to_letter(i);
        const spell_type spell = get_spell_by_letter(letter);
        if (spell == SPELL_NO_SPELL)
            continue;
        InventoryTile desc;
        desc.tile     = tileidx_spell(spell);
        desc.idx      = (int) spell;
        desc.quantity = spell_mana(spell);
        if (tile_command_not_applicable(CMD_CAST_SPELL, true)
            || spell_is_useless(spell, true, true))
        {
            desc.flag |= TILEI_FLAG_INVALID;
        }
        m_items.push_back(desc);
    }
    if (overflow)
    {
        InventoryTile more;
        more.tile = TILEG_MENU_SPELLS;
        m_items.push_back(more);
    }
}
#endif
