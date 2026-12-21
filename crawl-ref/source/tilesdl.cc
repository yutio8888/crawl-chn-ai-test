#include "AppHdr.h"

#ifdef USE_TILE_LOCAL

#include "tilesdl.h"

#include "ability.h"
#include "artefact.h"
#include "cio.h"
#include "command.h"
#include "coord.h"
#include "env.h"
#include "files.h"
#include "glwrapper.h"
#include "i18n.h"
#include "libutil.h"
#include "map-knowledge.h"
#include "menu.h"
#include "message.h"
#include "mon-util.h"
#include "options.h"
#include "output.h"
#include "player.h"
#include "state.h"
#include "rltiles/tiledef-dngn.h"
#include "rltiles/tiledef-gui.h"
#include "rltiles/tiledef-main.h"
#include "tilefont.h"
#include "tilereg-abl.h"
#include "tilereg-cmd.h"
#include "tilereg-crt.h"
#include "tilereg-dgn.h"
#include "tilereg-doll.h"
#include "tilereg.h"
#include "tilereg-inv.h"
#include "tilereg-map.h"
#include "tilereg-mem.h"
#include "tilereg-mon.h"
#include "tilereg-msg.h"
#include "tilereg-skl.h"
#include "tilereg-spl.h"
#include "tilereg-stat.h"
#include "tilereg-tab.h"
#include "tilereg-text.h"
#include "tileview.h"
#include "travel.h"
#include "ui.h"
#include "unwind.h"
#include "version.h"
#include "viewgeom.h"
#include "view.h"
#include "windowmanager.h"

#ifdef __ANDROID__
# include "database.h"
# include "stringutil.h"
# include "syscalls.h"
# include "terrain.h"
# include "topbar-drawer.h"
#endif

#ifdef TARGET_OS_WINDOWS
# include <windows.h>
#endif

// Default Screen Settings
// width, height, map, crt, stat, msg, tip, lbl
#ifndef __ANDROID__
static int _screen_sizes[4][8] =
{
    // Default
    {1024, 700, 3, 15, 16, 14, 15, 14},
    // Eee PC 900+
    {1024, 600, 2, 14, 14, 12, 13, 12},
    // Small screen
    {800, 600, 2, 14, 11, 12, 13, 12},
    // Eee PC
    {800, 480, 2, 13, 12, 10, 13, 11}
};
#else
// Extra values for viewport and map scale
// width, height, map, crt, stat, msg, tip, lbl, view scale, map scale
static int _screen_sizes[5][10] =
{
    {800, 800, 1, 15, 17, 17, 15, 15, 148, 74},
    {720, 720, 1, 13, 15, 15, 13, 13, 132, 66},
    {640, 640, 1, 12, 14, 14, 12, 12, 120, 60},
    {540, 540, 1, 10, 12, 12, 10, 10, 100, 50},
    {480, 480, 1, 9, 11, 11, 9, 9, 90, 45}
};
#endif

HiDPIState display_density(1,1,1);

TilesFramework tiles;


/**
 * Update the DPI, e.g. after a window move.
 *
 * @return whether the ratio changed.
 */
bool HiDPIState::update(int ndevice, int nlogical, int ngame_scale)
{
    HiDPIState old = *this;
    game_scale = ngame_scale;
    nlogical = apply_game_scale(nlogical);
    // sanity check: should be impossible for this to happen without changing
    // code.
    ASSERT(nlogical != 0);
    if (nlogical == ndevice)
        logical = device = 1;
    else
    {
        device = ndevice;
        logical = nlogical;
    }

    // check if the ratios remain the same.
    // yes, this is kind of a dumb way to do it.
    return (old.device * 100 / old.logical) != (device * 100 / logical);
}

TilesFramework::TilesFramework() :
    m_windowsz(1024, 768),
    m_fullscreen(false),
    m_need_redraw(false),
    m_active_layer(LAYER_CRT),
    m_mouse(-1, -1),
    m_last_tick_redraw(0)
{
    m_layout_policy = make_layout_policy();
}

TilesFramework::~TilesFramework()
{
}

bool TilesFramework::fonts_initialized()
{
    // TODO should in principle check the m_fonts vector as well
    return m_crt_font && m_msg_font && m_stat_font && m_tip_font && m_lbl_font
        && m_glyph_font;
}

static void _init_consoles()
{
#ifdef TARGET_OS_WINDOWS
    // Windows has an annoying habit of disconnecting GUI apps from
    // consoles at startup, and insisting that console apps start with
    // consoles.
    //
    // We build tiles as a GUI app, so we work around this by
    // reconnecting ourselves to the parent process's console (if
    // any), on capable systems.

    // The AttachConsole() function is XP/2003 Server and up, so we
    // need to do the GetModuleHandle()/GetProcAddress() dance.
    using ac_func = BOOL (WINAPI *)(DWORD);
    ac_func attach_console = (ac_func)(void *)GetProcAddress(
        GetModuleHandle(TEXT("kernel32.dll")), "AttachConsole");

    if (attach_console)
    {
        // Direct output to the console if it isn't already directed
        // somewhere.

        // Grab our parent's console (if any), unless we somehow
        // already have a console.
        attach_console((DWORD)-1); // ATTACH_PARENT_PROCESS

        // FIXME: this overrides redirection.
        //
        // We can get the current stdout/stderr handles with
        // GetStdHandle, but we can't check their validity by
        // comparing against either INVALID_HANDLE_VALUE or 0 ...
        freopen("CONOUT$", "wb", stdout);
        freopen("CONOUT$", "wb", stderr);
    }
#endif
}

static void _shutdown_console()
{
#ifdef TARGET_OS_WINDOWS
    using fc_func = BOOL (WINAPI *)();
    fc_func free_console = (fc_func)(void *)GetProcAddress(
        GetModuleHandle(TEXT("kernel32.dll")), "FreeConsole");
    if (free_console)
        free_console();
#endif
}
void TilesFramework::shutdown()
{
    delete m_region_tile;
    delete m_region_stat;
    delete m_region_msg;
    delete m_region_map;
    delete m_region_tab;
    delete m_region_inv;
    delete m_region_abl;
    delete m_region_spl;
    delete m_region_quick_spl;
    delete m_region_quick_abl;
#ifdef __ANDROID__
    delete m_region_android_map;
    delete m_region_android_mon;
#endif
    delete m_region_mem;
    delete m_region_mon;
    delete m_region_cmd;
    delete m_region_cmd_meta;
    delete m_region_cmd_map;
    delete m_region_crt;

    m_region_tile  = nullptr;
    m_region_stat  = nullptr;
    m_region_msg   = nullptr;
    m_region_map   = nullptr;
    m_region_tab   = nullptr;
    m_region_inv   = nullptr;
    m_region_abl   = nullptr;
    m_region_spl   = nullptr;
    m_region_quick_spl = nullptr;
    m_region_quick_abl = nullptr;
    m_quick_row_shown = false;
#ifdef __ANDROID__
    m_region_android_map = nullptr;
    m_region_android_mon = nullptr;
    m_android_minimap_collapsed = false;
    m_android_minimap_user_toggled = false;
    m_android_overlay_captured = false;
    m_android_hud_layout = AndroidHudOverlayLayout();
#endif
    m_region_mem   = nullptr;
    m_region_mon   = nullptr;
    m_region_cmd   = nullptr;
    m_region_cmd_meta = nullptr;
    m_region_cmd_map  = nullptr;
    m_region_crt   = nullptr;

    for (tab_iterator it = m_tabs.begin(); it != m_tabs.end(); ++it)
        delete it->second;

    m_tabs.clear();

    for (Layer &layer : m_layers)
        layer.m_regions.clear();

    for (font_info &font : m_fonts)
    {
        delete font.font;
        font.font = nullptr;
    }

    delete m_image;

    GLStateManager::shutdown();
    WindowManager::shutdown();

    _shutdown_console();
}

void TilesFramework::draw_doll_edit()
{
    DollEditRegion reg(m_image, m_msg_font);
    reg.run();
}

void TilesFramework::set_map_display(const bool display)
{
    m_map_mode_enabled = display;
    if (!display && m_layout_policy
        && m_layout_policy->uses_legacy_tabbed_sidebar()
        && !tiles.is_using_small_layout() && m_region_tab)
    {
        m_region_tab->activate_tab(TAB_ITEM);
    }
    do_layout(); // recalculate the viewport setup for zoom levels
    redraw_screen(false);
    update_screen();
}

bool TilesFramework::get_map_display()
{
    return m_map_mode_enabled;
}

void TilesFramework::do_map_display()
{
    m_map_mode_enabled = true;
    do_layout(); // recalculate the viewport setup for zoom levels
    redraw_screen(false);
    update_screen();
    if (m_layout_policy && m_layout_policy->uses_legacy_tabbed_sidebar()
        && !tiles.is_using_small_layout() && m_region_tab)
    {
        m_region_tab->activate_tab(TAB_NAVIGATION);
    }
}

#ifdef __ANDROID__
// Snapshot before filling defaults, including after character-specific rc loading.
void TilesFramework::record_android_font_options()
{
    m_auto_reading_font[0] = Options.tile_font_msg_size == 0;
    m_auto_reading_font[1] = Options.tile_font_tip_size == 0;
    m_auto_reading_font[2] = Options.tile_font_lbl_size == 0;
}

void TilesFramework::update_android_fonts(int auto_size)
{
    const int pixels = static_cast<int>(ceil(jni_get_reading_font_pixels()));
    const int floor = display_density.apply_game_scale(pixels + Options.game_scale - 1);
    int *const sizes[] = { &Options.tile_font_msg_size, &Options.tile_font_tip_size,
                           &Options.tile_font_lbl_size };
    FontWrapper *const fonts[] = { m_msg_font, m_tip_font, m_lbl_font };
    bool changed = false;
    for (int i = 0; i < 3; ++i)
    {
        if (m_auto_reading_font[i])
            *sizes[i] = max(floor, _screen_sizes[auto_size][i + 5]);
        // Keep existing region and widget pointers valid across a scale change.
        for (auto &info : m_fonts)
            if (info.font == fonts[i] && info.size != *sizes[i])
            {
                info.font->resize(*sizes[i]);
                info.size = *sizes[i];
                changed = true;
            }
    }
    if (changed)
    {
        m_region_msg->dx = m_msg_font->char_width();
        m_region_msg->dy = m_msg_font->char_height();
        ui::invalidate_font_metrics();
    }
}
#endif

void TilesFramework::calculate_default_options()
{
    // Find which set of _screen_sizes to use.
    // TODO: this whole thing needs refactoring for code clarity
    int auto_size = 0;
    int num_screen_sizes = ARRAYSZ(_screen_sizes);
    do
    {
#ifndef __ANDROID__
        const bool screen_size_matches =
            m_windowsz.x >= _screen_sizes[auto_size][0]
            && m_windowsz.y >= _screen_sizes[auto_size][1];
#else
        // In android we define screen sizes from 480 to 800. Bigger screens
        // are adjusted with the game scale. E.g. A 1920x1080 device would use:
        //     * game scale  => 2
        //     * screen size => 540x540 (usually it can be rotated)
        int adjust_scale = 1;
        int ref_display_size = jni_ref_display_size();
        if (Options.game_scale == ref_display_size/960+1)
            adjust_scale = Options.game_scale;
        const bool screen_size_matches =
            ref_display_size >= _screen_sizes[auto_size][0] * adjust_scale;
#endif
        if (screen_size_matches)
            break;
    }
    while (++auto_size < num_screen_sizes - 1);

    m_map_pixels = Options.tile_map_pixels;
#ifdef __ANDROID__
    update_android_fonts(auto_size);
#endif
    // Auto pick map and font sizes if option is zero.
    // XX this macro is silly
#define AUTO(x,y) (x = (x) ? (x) : _screen_sizes[auto_size][(y)])
    AUTO(m_map_pixels, 2);
    AUTO(Options.tile_font_crt_size, 3);
    AUTO(Options.tile_font_stat_size, 4);
    AUTO(Options.tile_font_msg_size, 5);
    AUTO(Options.tile_font_tip_size, 6);
    AUTO(Options.tile_font_lbl_size, 7);
# ifdef __ANDROID__
    if (Options.tile_viewport_scale == 0)
        Options.tile_viewport_scale = fixedp<int,100>::from_scaled(_screen_sizes[auto_size][8]);
    if (Options.tile_map_scale == 0)
        Options.tile_map_scale = fixedp<int,100>::from_scaled(_screen_sizes[auto_size][9]);
# endif
#undef AUTO

    m_tab_margin = Options.tile_font_lbl_size + 4;
#ifdef __ANDROID__
    if (m_region_android_map)
        m_region_android_map->init_colours();
#endif
}

bool TilesFramework::initialise()
{
    if (crawl_state.tiles_disabled)
        return true;
    _init_consoles();

#ifdef DATA_DIR_PATH
    const char *icon_name =
        DATA_DIR_PATH "dat/tiles/stone_soup_icon-512x512.png";
#else
    const char *icon_name = "dat/tiles/stone_soup_icon-512x512.png";
#endif

    string title = string(CRAWL " ") + Version::Long;

    // Do our initialization here.

    // Create an instance of UIWrapper for the library we were compiled for
    WindowManager::create();
    if (!wm)
        return false;

    // Initialize the wrapper
    // hidpi initialization happens here
    if (!wm->init(&m_windowsz))
        return false;

    wm->set_window_title(title.c_str());
    wm->set_window_icon(icon_name);

    // Copy over constants that need to have been set by the wrapper
    m_screen_width = wm->screen_width();
    m_screen_height = wm->screen_height();

    GLStateManager::init();

    // TODO: what is the minimal startup here needed so that an error dialog
    // can be shown on not found files?

    m_image = new ImageManager();

    // If the window size is less than the view height, the textures will
    // have to be shrunk. If this isn't the case, then don't create mipmaps,
    // as this appears to make things blurry on some users machines.
    bool need_mips = (m_windowsz.y < 32 * VIEW_MIN_HEIGHT);
    if (!m_image->load_textures(need_mips))
        return false;

#ifdef __ANDROID__
    record_android_font_options();
#endif
    calculate_default_options();

    m_crt_font    = load_font(Options.tile_font_crt_file.c_str(),
                              Options.tile_font_crt_size, true);
#ifdef __ANDROID__
    // Equal initial sizes may diverge. Never resize a shared CRT, HUD or rc font.
    m_stat_font = load_font(Options.tile_font_stat_file.c_str(),
                            Options.tile_font_stat_size, true);
    m_msg_font = load_font(Options.tile_font_msg_file.c_str(),
                           Options.tile_font_msg_size, true, false);
    m_tip_font = load_font(Options.tile_font_tip_file.c_str(),
                           Options.tile_font_tip_size, true, false);
    m_lbl_font = load_font(Options.tile_font_lbl_file.c_str(),
                           Options.tile_font_lbl_size, true, false);
#else
    m_msg_font    = load_font(Options.tile_font_msg_file.c_str(),
                              Options.tile_font_msg_size, true);
    m_stat_font   = load_font(Options.tile_font_stat_file.c_str(),
                              Options.tile_font_stat_size, true);
    m_tip_font    = load_font(Options.tile_font_tip_file.c_str(),
                              Options.tile_font_tip_size, true);
    m_lbl_font    = load_font(Options.tile_font_lbl_file.c_str(),
                              Options.tile_font_lbl_size, true);
#endif
    // XX separate option?
    m_glyph_font  = load_font(Options.tile_font_crt_file.c_str(),
                              Options.tile_font_crt_size, true, false);

    if (!fonts_initialized())
        return false;

    const auto font = tiles.is_using_small_layout() ? m_crt_font : m_lbl_font;
    m_init = TileRegionInit(m_image, font, Options.tile_sidebar_pixels,
                            Options.tile_sidebar_pixels);
#ifdef __ANDROID__
    // Keep the live label font even when the sidebar uses the small layout.
    auto dungeon_init = m_init;
    dungeon_init.tag_font = m_lbl_font;
    m_region_tile = new DungeonRegion(dungeon_init);
#else
    m_region_tile = new DungeonRegion(m_init);
#endif
    m_region_tab  = new TabbedRegion(m_init);
    m_region_inv  = new InventoryRegion(m_init);
    m_region_spl  = new SpellRegion(m_init);
    // Android quick row: separate instances from the sidebar grids, so the row
    // has its own cells and its own casting semantics (see place_quick_row()).
    // The sidebar SpellRegion keeps its mouse cast; the row asks for the range
    // check the z command performs after its own selection step.
    m_region_quick_spl = new SpellRegion(m_init, true, true);
    m_region_quick_abl = new AbilityRegion(m_init, true);
#ifdef __ANDROID__
    m_region_android_map = new MapRegion(max(1, m_map_pixels));
    m_region_android_map->set_android_overlay(true);
    m_region_android_mon = new MonsterRegion(m_init);
    m_region_android_mon->set_visible_only(true);
#endif
    m_region_mem  = new MemoriseRegion(m_init);
    m_region_abl  = new AbilityRegion(m_init);
    m_region_mon  = new MonsterRegion(m_init);
    m_region_skl  = new SkillRegion(m_init);
    m_region_cmd  = new CommandRegion(m_init, ct_action_commands,
                                      ARRAYSZ(ct_action_commands));
    m_region_cmd_meta = new CommandRegion(m_init, ct_system_commands,
                                          ARRAYSZ(ct_system_commands),
                                          "System Commands",
                                          "Execute system commands");
    m_region_cmd_map = new CommandRegion(m_init, ct_map_commands,
                                         ARRAYSZ(ct_map_commands),
                                         "Navigation", "Navigate around map");

    TAB_ITEM    = m_region_tab->push_tab_region(m_region_inv, TILEG_TAB_ITEM);
    TAB_SPELL   = m_region_tab->push_tab_region(m_region_spl, TILEG_TAB_SPELL);
    m_region_tab->push_tab_region(m_region_mem, TILEG_TAB_MEMORISE);
    TAB_ABILITY = m_region_tab->push_tab_region(m_region_abl, TILEG_TAB_ABILITY);
    m_region_tab->push_tab_region(m_region_mon, TILEG_TAB_MONSTER);
    m_region_tab->push_tab_region(m_region_skl, TILEG_TAB_SKILL);
    TAB_COMMAND = m_region_tab->push_tab_region(m_region_cmd, TILEG_TAB_COMMAND);
    m_region_tab->push_tab_region(m_region_cmd_meta,
                                  TILEG_TAB_COMMAND2);
    TAB_NAVIGATION = m_region_tab->push_tab_region(m_region_cmd_map,
                                                   TILEG_TAB_NAVIGATION);
    m_region_tab->set_enabled(
        m_layout_policy && m_layout_policy->uses_legacy_tabbed_sidebar());
    m_region_tab->activate_tab(TAB_ITEM);

    m_region_msg  = new MessageRegion(m_msg_font);
    m_region_stat = new StatRegion(m_stat_font);
    m_region_crt  = new CRTRegion(m_crt_font);

    m_layers[LAYER_NORMAL].m_regions.push_back(m_region_tile);
    m_layers[LAYER_NORMAL].m_regions.push_back(m_region_msg);
    m_layers[LAYER_NORMAL].m_regions.push_back(m_region_stat);
    m_layers[LAYER_NORMAL].m_regions.push_back(m_region_tab);

    m_layers[LAYER_CRT].m_regions.push_back(m_region_crt);

    cgotoxy(1, 1, GOTO_CRT);

    resize();

    return true;
}

void TilesFramework::reconfigure_fonts()
{
    // call this if DPI changes to regenerate the font
    for (auto finfo : m_fonts)
        finfo.font->configure_font();
}

FontWrapper* TilesFramework::load_font(const char *font_file, int font_size,
                              bool default_on_fail, bool use_cached)
{
    if (use_cached)
        for (unsigned int i = 0; i < m_fonts.size(); i++)
        {
            font_info &finfo = m_fonts[i];
            if (finfo.name == font_file && finfo.size == font_size)
                return finfo.font;
        }

    FontWrapper *font = FontWrapper::create();

    if (!font->load_font(font_file, font_size))
    {
        delete font;
        if (default_on_fail)
        {
            // TODO: this never happens because load_font will die on a missing
            // font file. This setup needs to be smoothed out, but also maybe
            // MONOSPACE_FONT needs to be validated first.
            mprf(MSGCH_ERROR, T_("Couldn't find font '%s', falling back on '%s'"),
                                            font_file, MONOSPACED_FONT);
            return load_font(MONOSPACED_FONT, 12, false);
        }
        else
            return nullptr;
    }

    font_info finfo;
    finfo.font = font;
    finfo.name = font_file;
    finfo.size = font_size;
    m_fonts.push_back(finfo);

    return font;
}

bool TilesFramework::is_cjk_primary_font() const
{
    return (m_stat_font && m_stat_font->is_cjk_primary())
        || (m_lbl_font && m_lbl_font->is_cjk_primary());
}

int TilesFramework::layout_tab_margin() const
{
    return is_cjk_primary_font() ? min(m_tab_margin, 12) : m_tab_margin;
}

void TilesFramework::load_dungeon(const crawl_view_buffer &vbuf,
                                  const coord_def &gc)
{
    m_active_layer = LAYER_NORMAL;

    if (m_region_tile)
        m_region_tile->load_dungeon(vbuf, gc);

    bool has_map = m_region_map != nullptr;
#ifdef __ANDROID__
    has_map = has_map || m_region_android_map;
#endif
    if (has_map)
    {
        int ox = m_region_tile->mx/2;
        int oy = m_region_tile->my/2;
        coord_def win_start(gc.x - ox, gc.y - oy);
        coord_def win_end(gc.x + ox + 1, gc.y + oy + 1);
        if (m_region_map)
            m_region_map->set_window(win_start, win_end);
#ifdef __ANDROID__
        if (m_region_android_map)
        {
            m_region_android_map->set_android_focus(
                you.on_current_level && in_bounds(you.pos()) ? you.pos() : gc);
            m_region_android_map->set_window(win_start, win_end);
        }
#endif
    }
}

void TilesFramework::load_dungeon(const coord_def &cen)
{
    unwind_var<coord_def> viewp(crawl_view.viewp, cen - crawl_view.viewhalfsz);
    unwind_var<coord_def> vgrdc(crawl_view.vgrdc, cen);
    unwind_var<coord_def> vlos1(crawl_view.vlos1);
    unwind_var<coord_def> vlos2(crawl_view.vlos2);

    crawl_view.calc_vlos();
    viewwindow(false);
    tiles.place_cursor(CURSOR_MAP, cen);
}

bool TilesFramework::update_dpi()
{
    if (crawl_state.tiles_disabled)
        return false;
    if (wm->init_hidpi())
    {
        reconfigure_fonts();
        return true;
    }
    return false;
}

void TilesFramework::resize()
{
    update_dpi();
    calculate_default_options();
    do_layout();
    ui::resize(m_windowsz.x, m_windowsz.y);
    if (wm)
        wm->resize(m_windowsz);
}

void TilesFramework::resize_event(int w, int h)
{
    m_windowsz.x = display_density.apply_game_scale(w);
    m_windowsz.y = display_density.apply_game_scale(h);
    // TODO: does order of this call matter? This is based on a previous
    // version where it was called from outside this function.
    ui::resize(m_windowsz.x, m_windowsz.y);

    update_dpi();
    calculate_default_options();
    do_layout();
    wm->resize(m_windowsz);
}

int TilesFramework::handle_mouse(wm_mouse_event &event)
{
    // The Android quick row is not part of a layer, so dispatch to it first.
    // It occupies the bottom edge alone and never overlaps another region.
    if (const int quick_key = handle_quick_row_mouse(event))
        return quick_key;

#ifdef __ANDROID__
    if (android_layout_env().window_landscape
        && mouse_control::current_mode() != MOUSE_MODE_COMMAND
        && !m_content.contains(event.px, event.py))
    {
        return 0;
    }
    if (const int overlay_key = handle_android_hud_overlay_mouse(event))
        return overlay_key == CK_NO_KEY ? 0 : overlay_key;
#endif

    // Note: the mouse event goes to all regions in the active layer because
    // we want to be able to start some GUI event (e.g. far viewing) and
    // stop if it moves to another region.
    int return_key = 0;
    for (int i = m_layers[m_active_layer].m_regions.size() - 1; i >= 0 ; --i)
    {
        // TODO enne - what if two regions give a key?
        return_key = m_layers[m_active_layer].m_regions[i]->handle_mouse(event);
        // break after first key handled; to (a) prevent UI cues from
        // interfering with one another and (b) make popups work nicely :D
        if (return_key)
            break;
    }
    // more popup botching - i want the top layer to return a key (to prevent
    // other layers from trying to handle mouse event) and then return zero
    // anyway
    if (return_key == CK_NO_KEY)
        return 0;

    // Let regions take priority in any mouse mode.
    if (return_key)
        return return_key;

    // Handle "more" mode globally here, rather than duplicate across regions.
    if ((mouse_control::current_mode() == MOUSE_MODE_MORE
         || mouse_control::current_mode() == MOUSE_MODE_PROMPT
         || mouse_control::current_mode() == MOUSE_MODE_YESNO)
        && event.event == wm_mouse_event::PRESS)
    {
        if (event.button == wm_mouse_event::LEFT)
            return CK_MOUSE_CLICK;
        else if (event.button == wm_mouse_event::RIGHT)
            return CK_MOUSE_CMD;
    }

    return 0;
}

static unsigned int _timer_callback(unsigned int ticks, void *param)
{
    UNUSED(ticks, param);


    return 0;
}

int TilesFramework::getch_ck()
{
    wm_event event;
    cursor_loc last_redraw_loc = m_cur_loc;

    int key = 0;

    // Don't update tool tips etc. in targeting mode.
    const bool mouse_target_mode
                = (mouse_control::current_mode() == MOUSE_MODE_TARGET_PATH
                   || mouse_control::current_mode() == MOUSE_MODE_TARGET_DIR);

    const unsigned int ticks_per_screen_redraw = Options.tile_update_rate;


    m_tooltip.clear();
    m_region_msg->alt_text().clear();
    string prev_msg_alt_text = "";

    // The input pump is the safe point for a pending quick-row relayout: it is
    // never reached from inside viewwindow(), which is what polls the lists.
    apply_quick_row_relayout();

    if (need_redraw())
        redraw();

    while (!key)
    {
        if (crawl_state.seen_hups)
            return ESCAPE;

        unsigned int ticks = 0;

        if (wm->wait_event(&event, INT_MAX))
        {
            ticks = wm->get_ticks();
            if (!mouse_target_mode && event.type != WME_CUSTOMEVENT)
            {
                tiles.clear_text_tags(TAG_CELL_DESC);
                m_region_msg->alt_text().clear();
            }

            // These WME_* events are also handled, at different times, by a
            // similar bit of code in ui.cc. Roughly, this handling is used
            // during the main game display, and the ui.cc loop is used in the
            // main menu and when there are ui elements on top.
            // TODO: consolidate as much as possible

            switch (event.type)
            {
            case WME_ACTIVEEVENT:
                // When game gains focus back then set mod state clean
                // to get rid of stupid Windows/SDL bug with Alt-Tab.
                if (event.active.gain != 0)
                {
                    wm->set_mod_state(TILES_MOD_NONE);
                    set_need_redraw();
                }
                break;
            case WME_KEYDOWN:
                key = event.key.keysym.sym;
#ifdef __ANDROID__
                // The compact keyboard labels F1 as its game-menu key. Route
                // it through the same touch-first drawer as the top HUD, but
                // only for normal dungeon commands so F1 keeps its usual
                // meaning in other input contexts and larger layouts.
                if (key == ui::INPUT_MORE_KEY)
                {
                    const auto *more = ui::input_more_actions();
                    key = more ? show_more_actions_popup(*more) : 0;
                }
                else if (key == CK_F1
                    && is_using_small_layout()
                    && mouse_control::current_mode() == MOUSE_MODE_COMMAND)
                {
                    bool acted = false;
                    const command_type command
                        = show_topbar_command_menu(&acted);
                    key = command != CMD_NO_CMD
                              ? encode_command_as_key(command)
                              : acted ? CK_MOUSE_CMD : 0;
                }
#endif
                m_region_tile->place_cursor(CURSOR_MOUSE, NO_CURSOR);

                // If you hit a key, disable tooltips until the mouse
                // is moved again.
                m_show_tooltip = false;
                wm->remove_timer(m_tooltip_timer_id);
                break;

            case WME_KEYUP:
                m_show_tooltip = false;
                wm->remove_timer(m_tooltip_timer_id);
                break;

            case WME_MOUSEMOTION:
                {
                    // For consecutive mouse events, ignore all but the last,
                    // since these can come in faster than crawl can redraw.
                    if (wm->next_event_is(WME_MOUSEMOTION))
                        continue;

                    // Record mouse pos for tooltip timer
                    m_mouse.x = event.mouse_event.px;
                    m_mouse.y = event.mouse_event.py;

                    // Find the new mouse location
                    m_cur_loc.reg = nullptr;
                    for (Region *reg : m_layers[m_active_layer].m_regions)
                    {
                        // inside() can return false here for DungeonRegion
                        // order is important: either way, cx and cy need to be set
                        if (reg->mouse_pos(m_mouse.x, m_mouse.y, m_cur_loc.cx, m_cur_loc.cy)
                            && reg->inside(m_mouse.x, m_mouse.y)) {
                            m_cur_loc.reg = reg;
                            m_cur_loc.mode = mouse_control::current_mode();
                            break;
                        }
                    }

                    // If the mouse has left a region, clear any cursors left behind
                    // handle_mouse() is called after this, since it might place cursors
                    if (m_cur_loc.reg != last_redraw_loc.reg)
                    {
                        for (int i = 0; i < CURSOR_MAX; i++)
                            tiles.place_cursor((cursor_type)i, NO_CURSOR);
                    }

                    key = handle_mouse(event.mouse_event);

                    // update_alt_text() handlers may depend on data set in handle_mouse() handler
                    m_region_msg->alt_text().clear();
                    if (m_cur_loc.reg)
                        m_cur_loc.reg->update_alt_text(m_region_msg->alt_text());
                    if (prev_msg_alt_text != m_region_msg->alt_text())
                    {
                        prev_msg_alt_text = m_region_msg->alt_text();
                        set_need_redraw();
                    }

                    wm->remove_timer(m_tooltip_timer_id);
                    m_tooltip_timer_id = wm->set_timer(Options.tile_tooltip_ms, &_timer_callback);
                    m_show_tooltip = false;
                }
               break;

            case WME_MOUSEBUTTONUP:
            case WME_MOUSEBUTTONDOWN:
                key = handle_mouse(event.mouse_event);
                break;

            case WME_QUIT:
                crawl_state.seen_hups++;
                return ESCAPE;

            case WME_RESIZE:
                resize_event(event.resize.w, event.resize.h);
                set_need_redraw();
                return CK_REDRAW;

            case WME_MOVE:
                if (update_dpi())
                {
                    resize();
                    set_need_redraw();
                    return CK_REDRAW;
                }
                // intentional fallthrough
            case WME_EXPOSE:
                set_need_redraw();
                // AFAIK no need to return CK_REDRAW, as resize() hasn't been called
                break;

            case WME_CUSTOMEVENT:
            default:
                // This is only used to refresh the tooltip.
                m_show_tooltip = true;
                break;
            }
        }

        if (!mouse_target_mode)
        {
            if (m_show_tooltip)
            {
                tiles.clear_text_tags(TAG_CELL_DESC);
                if (Options.tile_tooltip_ms > 0 && m_tooltip.empty())
                {
                    for (Region *reg : m_layers[m_active_layer].m_regions)
                    {
                        if (!reg->inside(m_mouse.x, m_mouse.y))
                            continue;
                        if (reg->update_tip_text(m_tooltip))
                        {
                            set_need_redraw();
                            break;
                        }
                    }
                }
            }
            else
            {
                if (last_redraw_loc != m_cur_loc)
                    set_need_redraw();

                m_tooltip.clear();
            }

            if (need_redraw()
                || ticks > m_last_tick_redraw
                   && ticks - m_last_tick_redraw > ticks_per_screen_redraw)
            {
                last_redraw_loc = m_cur_loc;
                redraw();
            }
        }
    }

    // We got some input, so we'll probably have to redraw something.
    set_need_redraw();

    return key;
}

static const int map_margin      = 2;
static const int map_stat_margin = 4;
static const int min_stat_height = 13;
static const int min_inv_height  = 4;
static const int max_inv_height  = 8;
static const int max_mon_height  = 3;
static const int min_cjk_sidebar_cols = 14;
/// Minimum/maximum text rows for the top stat bar in Android portrait mode.
static const int min_top_bar_text_rows = 6;
static const int max_top_bar_text_rows = 7;

static int round_up_to_multiple(int a, int b)
{
    int m = a % b;
    return m == 0 ? a : a + b-m;
}

/**
 * Computes the vertical pixel budget for the bottom message overlay in the
 * top-HUD layout. Wide/short surfaces (landscape phones with a soft keyboard
 * or short split-screen windows) keep a compact 1/8-height cap so the dungeon
 * stays visible; portrait and near-square surfaces relax the cap up to 1/3 of
 * the surface height while preserving at least half of the post-HUD budget
 * and ENV_SHOW_DIAMETER pixels for the dungeon.
 */
static int top_bar_message_height_limit(int win_w, int win_h,
                                        int min_top_bar_h,
                                        int preferred_h, int one_row_h)
{
    const int compact_cap = max(0, win_h / 8);
    // Treat surfaces wider than 3:2 as landscape / short split-screen.
    // A 16:9 portrait phone with a full soft keyboard can be slightly wider
    // than tall (e.g. 1080x950, ratio ~1.14) and still needs multi-line logs.
    const bool wide_short = static_cast<int64_t>(win_w) * 2
                            > static_cast<int64_t>(win_h) * 3;
    int cap = compact_cap;
    if (!wide_short && win_h > 0)
    {
        const int post_top = max(0, win_h - max(0, min_top_bar_h));
        const int dungeon_budget = min(post_top / 2,
                                       max(0, post_top - ENV_SHOW_DIAMETER));
        cap = min(win_h / 3, max(compact_cap, dungeon_budget));
    }
    return min(max(0, preferred_h), max(max(0, one_row_h), cap));
}

#ifdef __ANDROID__
static int _android_dp(int dp);

void TilesFramework::update_android_geometry()
{
    const auto &layout = android_layout_env();
    const int w = m_windowsz.x, h = m_windowsz.y;
    const auto logical = [](int px) {
        return display_density.apply_game_scale(px + Options.game_scale - 1);
    };
    int left = 0, right = 0;
    int left_bottom = h, right_bottom = h, bottom = h;
    if (layout.window_landscape && layout.control_mode == AndroidLayoutEnv::SIDE_WINGS)
    {
        left = logical(layout.left_w);
        right = logical(layout.right_w);
        // A Surface resize and the new Java measurements can arrive in
        // either order. Never let an obsolete pair consume the viewport.
        if (w - left - right < max(ENV_SHOW_DIAMETER, w / 3))
            left = right = w / 4;
        const int min_hud = min(h, _android_dp(48));
        left_bottom = max(min_hud, h - logical(layout.left_h));
        right_bottom = max(min_hud, h - logical(layout.right_h));
    }
    else if (layout.window_landscape && layout.control_mode == AndroidLayoutEnv::NONE)
    {
        // Only a manually collapsed keyboard has a zero-width reservation
        // for its restore button. Ignore stale measurements of full wings.
        if (!layout.left_w)
            left_bottom = max(0, h - logical(layout.left_h));
        // Shrink the columns first on a narrow split, leaving at least
        // half the width (and 17 compact cells when space permits).
        const int compact = _android_dp(14) * ENV_SHOW_DIAMETER;
        const int limit = max(w / 6, min(w / 4, (w - compact) / 2));
        left = min(limit, _android_dp(156));
        right = min(limit, _android_dp(184));
        if (h >= _android_dp(540) && w >= _android_dp(1000))
            left = right = min(_android_dp(240), (w - _android_dp(640)) / 2);
    }
    else if (layout.window_landscape && layout.control_mode == AndroidLayoutEnv::OVERLAY_FULL_KB)
        bottom = max(1, h - logical(layout.overlay_bottom_px));
    m_left_hud = {0, 0, left, left_bottom};
    m_right_hud = {w - right, 0, w, right_bottom};
    m_content = {left, 0, w - right, bottom};
    m_android_overlay_captured = false;
    // Character creation and CRT screens can precede a valid player.
    if (m_region_crt && m_content.valid())
    {
        m_region_crt->place(m_content.sx, m_content.sy, 0);
        m_region_crt->resize_to_fit(m_content.width(), m_content.height());
        crawl_view.termsz = coord_def(m_region_crt->mx, m_region_crt->my);
    }
}

void TilesFramework::layout_android_side(int quick_height)
{
    const int width = m_content.width();
    const int height = m_content.height();
    // Count whole font rows at the actual device scale. Reserve the quick
    // row even when empty so learning a spell cannot change the HUD tier.
    const int touch = _android_dp(48);
    const int tablet_cell = _android_dp(24);
    const bool handheld = android_layout_env().control_mode == AndroidLayoutEnv::NONE
                          && (height < _android_dp(540)
                              || width < tablet_cell * ENV_SHOW_DIAMETER);
    // A 320dp handheld has 224dp left after two 48dp strips.
    const int compact_cell = _android_dp(handheld ? 13 : 14);
    const int min_cell = handheld ? compact_cell : tablet_cell;
    int message = min(max(m_region_msg->dy, touch),
                      max(m_region_msg->dy, height - ENV_SHOW_DIAMETER));
    int reading = 0;
    if (!m_map_mode_enabled && m_left_hud.valid() && m_right_hud.valid()
        && width >= min_cell * ENV_SHOW_DIAMETER)
    {
        // A handheld can use both full HUDs without spending tablet
        // heights on the log. Keep the same 48dp minimum for its controls.
        const int fewest = handheld ? 2 : 4;
        for (int lines = handheld ? 3 : 6; lines >= fewest; --lines)
        {
            const int text = m_region_msg->grid_height_to_pixels(lines);
            const int pixels = handheld ? max(touch, text) : text;
            if (pixels >= touch && height - touch - pixels >= min_cell * ENV_SHOW_DIAMETER)
            {
                reading = pixels;
                break;
            }
        }
    }
    m_layout_policy->update_landscape_hud(m_windowsz.x, height, reading > 0);
    const bool wide = m_layout_policy->uses_wide_landscape_hud();
    if (wide)
        message = reading;
    const int minimum = compact_cell * ENV_SHOW_DIAMETER;
    if (min(width, height - message - quick_height) < minimum)
        quick_height = 0;
    m_quick_row_shown = quick_height > 0;
    const int bottom = m_content.ey - quick_height;
    const int available = max(1, bottom - message);
    // The reading pane must leave room for 17 default cells, but a
    // smaller viewport scale selected by the player still takes effect.
    const int preferred = m_region_tile->dx;
    const int cell = max(1, min(preferred, min(width, available) / ENV_SHOW_DIAMETER));
    m_region_tile->dx = m_region_tile->dy = cell;
    // Odd grid dimensions keep the player centred. Clip the partial edge
    // cells to the exact viewport, as DungeonRegion::inside() does for taps.
    const int iw = min(width, min(Options.view_max_width, GXM - 2) * cell);
    const int ih = min(available, (GYM - 2) * cell);
    const int ow = round_up_to_multiple(iw, 2 * cell) + cell;
    const int oh = round_up_to_multiple(ih, 2 * cell) + cell;
    m_region_tile->resize_to_fit(ow, oh);
    m_region_tile->place(m_content.sx + (width - iw) / 2 - (ow - iw) / 2,
                         (available - ih) / 2 - (oh - ih) / 2, 0);
    m_region_tile->tile_iw = iw;
    m_region_tile->tile_ih = ih;

    VColour colour = Options.tile_overlay_col;
    colour.a = 255 * Options.tile_overlay_alpha_percent / 100;
    m_region_msg->set_overlay(m_layout_policy->uses_overlay_messages(), colour);
    m_region_msg->place(m_content.sx, available, 0);
    // Keep both touch controls inside the reading pane, outside its text.
    if (wide)
        m_region_msg->ox = min(width / 4, _android_dp(120));
    m_region_msg->resize_to_fit(width, message);
    m_region_stat->place(m_right_hud.sx, 0, 0);
    m_region_stat->ox = min(_android_dp(4), m_right_hud.width() / 8);
    m_region_stat->resize_to_fit(m_right_hud.width(), m_right_hud.height());
    if (m_quick_row_shown)
        place_quick_row(bottom, m_quick_row_spells, m_quick_row_abilities);
    else if (m_region_quick_spl && m_region_quick_abl)
    {
        m_region_quick_spl->resize(0, 0);
        m_region_quick_abl->resize(0, 0);
    }

    crawl_view.viewsz = coord_def(m_region_tile->mx, m_region_tile->my);
    crawl_view.msgsz = coord_def(m_region_msg->mx, m_region_msg->my);
    crawl_view.hudsz = coord_def(m_region_stat->mx, m_region_stat->my);
    crawl_view.init_view();
}
#endif

/**
 * Calculates and sets the layout of the main game screen, based on the
 * available screen estate (window or screensize) and options.
 */
void TilesFramework::do_layout()
{
#ifdef __ANDROID__
    update_android_geometry();
#endif
    /**
     * XXX: don't layout unless we're in a game / arena
     * this is to prevent layout code from accessing `you` while it's invalid.
     */
    if (in_headless_mode()
        || !species::is_valid(you.species))
    {
        /* HACK: some code called while loading the game calls mprf(), so even
         * if we're not ready to do an actual layout, we should still give the
         * message region a size, to prevent a crash. */
        if (m_region_msg)
        {
            m_region_msg->place(0, 0, 0);
            m_region_msg->resize_to_fit(10000, 10000);
        }
        m_quick_row_spells = false;
        m_quick_row_abilities = false;
        m_quick_row_shown = false;
        return;
    }

    // View size in pixels is ((dx, dy) * crawl_view.viewsz)
    const fixedp<> scale = m_map_mode_enabled ? Options.tile_map_scale
                                              : Options.tile_viewport_scale;
    ASSERT(scale > 0.0);
    m_region_tile->dx = max(1, static_cast<int>(Options.tile_cell_pixels
                                                * scale));
    m_region_tile->dy = max(1, static_cast<int>(Options.tile_cell_pixels
                                                * scale));

    int message_y_divider = 0;
    int sidebar_pw;

    // if the screen estate is very small, or if the option is set, choose
    // a layout that is optimal for very small screens
    if (m_layout_policy)
    {
        m_layout_policy->update(m_windowsz.x, m_windowsz.y,
                                m_stat_font ? m_stat_font->char_width() : 0,
                                m_msg_font ? m_msg_font->char_width() : 0,
                                Options.tile_use_small_layout);
    }
    const bool use_legacy_tabs = m_layout_policy
        && m_layout_policy->uses_legacy_tabbed_sidebar();
    m_region_tab->set_enabled(use_legacy_tabs);
    for (tab_iterator it = m_tabs.begin(); it != m_tabs.end(); ++it)
        it->second->set_enabled(use_legacy_tabs);
    bool use_small_layout = is_using_small_layout();
    bool top_bar_policy = m_layout_policy && m_layout_policy->uses_top_hud();
    bool use_top_bar = use_small_layout && top_bar_policy;

    // The Android quick row is a single icon row along the bottom edge of the
    // SDL surface, which is where the compact keyboard stops. Its height has to
    // leave the vertical budget before any tile-size arithmetic, including the
    // short-surface fallback below.
    quick_row_live_lists(m_quick_row_spells, m_quick_row_abilities);
#ifdef __ANDROID__
    const bool use_side_layout = m_layout_policy
                                 && m_layout_policy->hud() == LayoutPolicy::Hud::AndroidSide;
    if (m_region_quick_spl && m_region_quick_abl)
    {
        const int pixels = (int) ceil(48 * jni_get_display_density());
        int cell = max(Options.tile_sidebar_pixels,
            display_density.apply_game_scale(pixels + Options.game_scale - 1));
        if (use_side_layout)
            cell = _android_dp(48);
        else if (m_windowsz.y > 0)
            cell = min(cell, max(Options.tile_sidebar_pixels, m_windowsz.y / 6));
        m_region_quick_spl->dx = m_region_quick_spl->dy = cell;
        m_region_quick_abl->dx = m_region_quick_abl->dy = cell;
    }
#endif
    int quick_row_h = m_quick_row_spells || m_quick_row_abilities
                      ? m_region_quick_spl->dy : 0;
#ifdef __ANDROID__
    if (use_side_layout)
    {
        layout_android_side(quick_row_h);
        return;
    }
#endif
    // Give the compact horizontal HUD small symmetric padding so CJK fallback
    // glyphs stay clear of the divider and side text never clips on the edge.
    const int top_bar_pad_y = max(2, m_region_stat->dy / 4);
    const int top_bar_pad_x = max(0, min(max(4, m_region_stat->dy / 2),
                                         (m_windowsz.x - m_region_stat->dx) / 2));
    const int min_top_bar_h = 2 * top_bar_pad_y
                              + m_region_stat->dy * min_top_bar_text_rows;
    const auto top_bar_message_height = [this, min_top_bar_h](int reserved_extra)
    {
        const int preferred =
            m_region_msg->grid_height_to_pixels(Options.msg_min_height);
        const int one_row = m_region_msg->grid_height_to_pixels(1);
        return top_bar_message_height_limit(m_windowsz.x, m_windowsz.y,
                                            min_top_bar_h + reserved_extra,
                                            preferred, one_row);
    };

    // Extremely short windows (Android split-screen or a visible soft
    // keyboard) cannot fit the top HUD, messages, and even one pixel per
    // dungeon cell. Fall back before the top-bar path can derive zero or
    // negative tile sizes and pass them to round_up_to_multiple().
    if (use_top_bar)
    {
        int msg_min_h = top_bar_message_height(quick_row_h);
        // Reserve the optional quick row whenever a readable full-LOS dungeon
        // still fits (at least min(configured, 14) game pixels per tile).
        // Yield the row on cramped landscape or split-screen surfaces so the
        // dungeon stays visible; do_layout() restores the configured tile size
        // above on every call, so a taller surface can show the row again.
        const int min_quick_tile_dy = min(m_region_tile->dy, 14);
        if (quick_row_h > 0
            && m_windowsz.y - min_top_bar_h - msg_min_h - quick_row_h
               < ENV_SHOW_DIAMETER * min_quick_tile_dy)
        {
            quick_row_h = 0;
            msg_min_h = top_bar_message_height(0);
        }
        const int min_tile_h = m_windowsz.y - min_top_bar_h - msg_min_h
                               - quick_row_h;
        if (m_region_tile->dx <= 0 || m_region_tile->dy <= 0
            || min_tile_h < ENV_SHOW_DIAMETER)
        {
            use_top_bar = false;
        }
    }

    // A surface too short for the top bar has no quick row either; leave the
    // regions with no cells so they cannot be hit or drawn.
    m_quick_row_shown = use_top_bar && quick_row_h > 0;
    if (!m_quick_row_shown && m_region_quick_spl && m_region_quick_abl)
    {
        m_region_quick_spl->resize(0, 0);
        m_region_quick_abl->resize(0, 0);
    }

    if (use_top_bar)
    {
        // Compact touch layout (top to bottom): dungeon view at top, message
        // overlay directly below it, compact horizontal stat bar, and optional
        // quick spell/ability icon row along the very bottom above the keyboard.
        const int msg_min_h = top_bar_message_height(quick_row_h);
        int top_bar_text_rows = min_top_bar_text_rows;
        const int expanded_top_bar_h = 2 * top_bar_pad_y
                                       + m_region_stat->dy
                                         * max_top_bar_text_rows;
        const int expanded_tile_h = m_windowsz.y - expanded_top_bar_h
                                    - msg_min_h - quick_row_h;
        // Add a seventh row only when it neither forces the dungeon cells to
        // shrink nor lets the HUD consume an excessive share of a short
        // screen. Tall phone displays normally satisfy both constraints.
        if (expanded_top_bar_h * 100 <= m_windowsz.y * 15
            && expanded_tile_h / m_region_tile->dy >= ENV_SHOW_DIAMETER)
        {
            top_bar_text_rows = max_top_bar_text_rows;
        }
        const int top_bar_h = 2 * top_bar_pad_y
                              + m_region_stat->dy * top_bar_text_rows;

#ifdef __ANDROID__
        // A narrow split can be width-limited even with a docked keyboard.
        const int across = max(1, m_windowsz.x / ENV_SHOW_DIAMETER);
        if (m_windowsz.x < _android_dp(360) && m_region_tile->dx > across)
            m_region_tile->dx = m_region_tile->dy = across;
#endif
        // Ensure dungeon view fits ENV_SHOW_DIAMETER.
        int tile_avail_h = m_windowsz.y - top_bar_h - msg_min_h - quick_row_h;
        if (tile_avail_h / m_region_tile->dy < ENV_SHOW_DIAMETER)
        {
            m_region_tile->dy = max(1, tile_avail_h / ENV_SHOW_DIAMETER);
            m_region_tile->dx = m_region_tile->dy;
        }

        const int quick_row_y = m_windowsz.y - quick_row_h;
        const int stat_sy = quick_row_y - top_bar_h;
        const int msg_sy = stat_sy - msg_min_h;

        // Tile (dungeon) region at the very top. In a very short landscape
        // window the cells are scaled down to preserve the full LOS height.
        // Letting that small cell size span the entire wide screen produces a
        // viewport wider than the dungeon grid, so keep the useful viewport
        // centred and leave the remaining width as margins.
        const int max_visible_tile_cols =
            min(Options.view_max_width, GXM - 2);
        const int tile_iw = min(m_windowsz.x,
                                max_visible_tile_cols * m_region_tile->dx);
        const int tile_ih = tile_avail_h;
        const int tile_ow = round_up_to_multiple(tile_iw, m_region_tile->dx*2) + m_region_tile->dx;
        const int tile_oh = round_up_to_multiple(tile_ih, m_region_tile->dy*2) + m_region_tile->dx;
        m_region_tile->resize_to_fit(tile_ow, tile_oh);
        m_region_tile->place((m_windowsz.x - tile_iw) / 2
                             - (tile_ow - tile_iw) / 2,
                             -(tile_oh - tile_ih) / 2, 0);
        m_region_tile->tile_iw = tile_iw;
        m_region_tile->tile_ih = tile_ih;

        // Message overlay directly below the dungeon view, with matching
        // horizontal padding so message text aligns with the stat bar below.
        VColour overlay_col = Options.tile_overlay_col;
        overlay_col.a = (255 * Options.tile_overlay_alpha_percent)/100;
        m_region_msg->set_overlay(true, overlay_col);
        m_region_msg->place(0, msg_sy, 0);
        m_region_msg->ox = max(0, min(top_bar_pad_x,
                                      (m_windowsz.x - m_region_msg->dx) / 2));
        m_region_msg->resize_to_fit(m_windowsz.x, msg_min_h);

        // Compact horizontal stat bar between messages and the quick row.
        m_region_stat->place(0, stat_sy, 0);
        m_region_stat->ox = top_bar_pad_x;
        m_region_stat->oy = top_bar_pad_y;
        m_region_stat->resize_to_fit(m_windowsz.x, top_bar_h);

        // Quick row along the very bottom, directly above the keyboard.
        if (m_quick_row_shown)
        {
            place_quick_row(quick_row_y,
                            m_quick_row_spells, m_quick_row_abilities);
        }

        // Tabs on right (overlay on dungeon)
        m_region_tab->set_small_layout(true, m_windowsz);
        m_region_tab->resize_to_fit(m_windowsz.x, tile_ih);
        m_region_tab->place(m_windowsz.x - m_region_tab->ox, 0);

#ifndef __ANDROID__
        // CRT overlay (full screen for text)
        m_region_crt->place(0, 0, 0);
        m_region_crt->resize_to_fit(m_windowsz.x, m_windowsz.y);
#endif

        // crawl_view geometry
        crawl_view.viewsz.x = m_region_tile->mx;
        crawl_view.viewsz.y = m_region_tile->my;
        crawl_view.msgsz.x = m_region_msg->mx;
        crawl_view.msgsz.y = m_region_msg->my;
        crawl_view.hudsz.x = m_region_stat->mx;
        crawl_view.hudsz.y = m_region_stat->my;
        crawl_view.init_view();
        return;
    }

    bool message_overlay = Options.tile_force_overlay;

    const int min_msg_h =
                m_region_msg->grid_height_to_pixels(Options.msg_min_height);
    const int max_tile_h =
                m_region_tile->grid_height_to_pixels(
                            max(Options.view_max_height, ENV_SHOW_DIAMETER));

    if (use_small_layout)
    {
        //   * dungeon view, on left, is full height of screen and square
        //   * command tabs are scaled to height of screen and put to far right
        //   * command boxes are hidden (appear when tabs pressed, covering screen)
        //   * stats region squeezed between dungeon and command tabs

        // scale dungeon region to fit *height* of window
        int available_height_in_tiles = m_windowsz.y / m_region_tile->dy;
        if (available_height_in_tiles < ENV_SHOW_DIAMETER)
        {
            m_region_tile->dy = max(1, m_windowsz.y / ENV_SHOW_DIAMETER);
            m_region_tile->dx = m_region_tile->dy;

            available_height_in_tiles = ENV_SHOW_DIAMETER;
        }

        // let's make stats region exactly 9 chars wide, so non 4:3 ratio screens look ok
        //  * this sets the tab region width
        m_region_tab->set_small_layout(true, m_windowsz);
        m_region_tab->resize_to_fit(m_windowsz.x, m_windowsz.y);
        //  * ox tells us the width of screen obscured by the tabs
        sidebar_pw = m_region_tab->grid_width_to_pixels(m_region_tab->ox) / 32
                        + m_region_stat->font().max_width(
                            is_cjk_primary_font()
                            ? min_cjk_sidebar_cols - 2 // 12 chars for CJK
                            : 9);
        m_stat_x_divider = m_windowsz.x - sidebar_pw;
    }
    else
    {
        // normal layout code
        m_region_tab->set_small_layout(false, m_windowsz);
        m_region_tab->resize_to_fit(m_windowsz.x, m_windowsz.y);

        const int sidebar_min_pw = m_region_stat->grid_width_to_pixels(
                                                        Options.tile_min_stat_width_characters);
        sidebar_pw = m_region_tab->grid_width_to_pixels(14) - 10;
        if (sidebar_pw > m_windowsz.x / 3)
            sidebar_pw = m_region_tab->grid_width_to_pixels(7) - 10;
        while (sidebar_pw < sidebar_min_pw)
            sidebar_pw += m_region_tab->grid_width_to_pixels(1);
        if (is_cjk_primary_font())
        {
            sidebar_pw = max(sidebar_pw,
                             m_region_tab->grid_width_to_pixels(
                                 min_cjk_sidebar_cols + 1)
                                 + m_region_tab->ox);
        }

        // Locations in pixels. stat_x_divider is the dividing vertical line
        // between dungeon view on the left and status area on the right.
        // message_y_divider is the horizontal line between dungeon view on
        // the top and message window at the bottom.
        m_stat_x_divider = m_windowsz.x - sidebar_pw - map_stat_margin;
    }

    // Then, the optimal situation without the overlay - we can fit both
    // Options.view_max_height and at least Options.msg_min_height in the space.

    if (max_tile_h + min_msg_h <= m_windowsz.y && !message_overlay)
    {
        message_y_divider = max_tile_h;
        message_y_divider = max(message_y_divider, m_windowsz.y -
            m_region_msg->grid_height_to_pixels(Options.msg_max_height));
    }
    else
    {
        int available_height_in_tiles = 0;
        available_height_in_tiles =
            (m_windowsz.y - (message_overlay ? 0 : min_msg_h))
                    / m_region_tile->dy;

        // If we can't fit the full LOS to the available space, try using the
        // message overlay.
        if (available_height_in_tiles < ENV_SHOW_DIAMETER)
        {
            message_y_divider = m_windowsz.y;
            message_overlay = true;

            // If using message_overlay isn't enough, scale the dungeon region
            // tiles to fit full LOS into the available space.
            if (m_windowsz.y / m_region_tile->dy < ENV_SHOW_DIAMETER)
            {
                m_region_tile->dy = max(1,
                                        m_windowsz.y / ENV_SHOW_DIAMETER);
                m_region_tile->dx = m_region_tile->dy;
            }
        }
        else
            message_y_divider = m_windowsz.y - min_msg_h;
    }

    // Calculate message_y_divider. First off, if we have already decided to
    // use the overlay, we can place the divider to the bottom of the screen.
    if (message_overlay)
        message_y_divider = m_windowsz.y;

    // stick message display to the bottom of the window
    int msg_height = m_windowsz.y-message_y_divider;
    // this is very slightly off on high-dpi displays, but it should be taken
    // care of by resize_to_fit later
    msg_height = msg_height / m_region_msg->dy * m_region_msg->dy;
    message_y_divider = m_windowsz.y - msg_height;

    // Expand dungeon region to cover partial tiles, then offset to keep player centred
    int tile_iw = m_stat_x_divider;
    int tile_ih = message_y_divider;
    int tile_ow = round_up_to_multiple(tile_iw, m_region_tile->dx*2) + m_region_tile->dx;
    int tile_oh = round_up_to_multiple(tile_ih, m_region_tile->dy*2) + m_region_tile->dx;
    m_region_tile->resize_to_fit(tile_ow, tile_oh);
    m_region_tile->place(-(tile_ow - tile_iw)/2, -(tile_oh - tile_ih)/2, 0);
    m_region_tile->tile_iw = tile_iw;
    m_region_tile->tile_ih = tile_ih;

    // Resize and place the message window.
    VColour overlay_col = Options.tile_overlay_col;
    overlay_col.a = (255 * Options.tile_overlay_alpha_percent)/100;
    m_region_msg->set_overlay(message_overlay, overlay_col);
    m_region_msg->ox = m_region_msg->oy = 0;
    if (message_overlay)
    {
        m_region_msg->place(0, 0, 0); // TODO: Maybe add an option to place
                                      // overlay at the bottom.
        m_region_msg->resize_to_fit(m_stat_x_divider, min_msg_h);
    }
    else
    {
        m_region_msg->resize_to_fit(m_stat_x_divider, m_windowsz.y
                                    - message_y_divider);
        m_region_msg->place(0, tile_ih, 0);
    }

    if (use_small_layout)
    {
        m_stat_col = m_stat_x_divider;

        // place tabs (covering the map view)
        m_region_tab->set_small_layout(true, m_windowsz);
        m_region_tab->resize_to_fit(m_stat_x_divider + m_region_tab->ox * 2,
                                    message_y_divider - layout_tab_margin());

        // place tabs waay to the right (all offsets will be negative)
        m_region_tab->place(m_windowsz.x-m_region_tab->ox, 0);
    }
    else
        m_stat_col = m_stat_x_divider + map_stat_margin;
    m_region_stat->ox = m_region_stat->oy = 0;
    m_region_stat->resize_to_fit(sidebar_pw, m_windowsz.y);
    m_region_stat->place(m_stat_col, 0, 0);
    m_region_stat->resize(m_region_stat->mx, min_stat_height);

    layout_statcol();

    m_region_crt->place(0, 0, 0);
    m_region_crt->resize_to_fit(m_windowsz.x, m_windowsz.y);

    crawl_view.viewsz.x = m_region_tile->mx;
    crawl_view.viewsz.y = m_region_tile->my;
    crawl_view.msgsz.x = m_region_msg->mx;
    crawl_view.msgsz.y = m_region_msg->my;
    if (crawl_view.viewsz.x == 0 || crawl_view.viewsz.y == 0
        || crawl_view.msgsz.y == 0)
    {
        // TODO: if game_scale is too large, it would be better to drop the
        // bad scale first. Also, it is possible to get an unusable but valid
        // layout -- this only really protects against cases that will crash.
        end(1, false,
            "Failed to find a valid window layout:"
            " screen too small or game_scale too large?");
    }
    crawl_view.hudsz.x = m_region_stat->mx;
    crawl_view.hudsz.y = m_region_stat->my;
    crawl_view.init_view();
}

/**
 * Can the current layout host the Android quick row at all?
 *
 * uses_top_hud() is false for every desktop and webtiles policy, so this is
 * dead on those builds and neither CRT nor startup screens can reach it. The
 * row is also suppressed on the map screen, which relays out on entry and exit.
 */
bool TilesFramework::quick_row_supported() const
{
    return !in_headless_mode()
           && !crawl_state.game_is_arena()
           && species::is_valid(you.species)
           && m_region_quick_spl && m_region_quick_abl
           && m_layout_policy
           && m_layout_policy->uses_top_hud()
           && m_layout_policy->uses_overlay_sidebar()
           && !m_map_mode_enabled;
}

/**
 * Which of the quick row's two lists currently have entries.
 *
 * These are the same lists the regions build: you.spell_no counts exactly the
 * memorised spells SpellRegion::update() walks, and your_talents(true) is what
 * AbilityRegion::update() asks for.
 */
void TilesFramework::quick_row_live_lists(bool &spells, bool &abilities) const
{
    spells = false;
    abilities = false;
    if (!quick_row_supported())
        return;
    spells = you.spell_no > 0;
    abilities = !your_talents(true).empty();
}

/**
 * Place the quick row as a single icon row at row_y, the bottom edge of the
 * surface. Start with a balanced split and donate unused cells to the other
 * list. Each region reserves its last cell for the full list when it overflows;
 * spell entries retain the existing 22-spell quick limit plus an overflow cell.
 */
void TilesFramework::place_quick_row(int row_y, bool spells, bool abilities)
{
    const int cell = m_region_quick_spl->dx;
    int pad_x = 0;
    int width = m_windowsz.x;
#ifdef __ANDROID__
    width = m_content.width();
    if (cell > 0)
        pad_x = max(0, min(max(4, cell / 8), (width - cell) / 2));
#endif
    const int avail_w = max(0, width - 2 * pad_x);
#ifdef __ANDROID__
    pad_x += m_content.sx;
#endif
    const int cells = cell > 0 ? avail_w / cell : 0;
    const int spell_count = spells ? min(23, (int)you.spell_no) : 0;
    const int ability_count = abilities ? (int)your_talents(true).size() : 0;
    int spell_cells = min(spell_count, abilities ? (cells + 1) / 2 : cells);
    const int ability_cells = min(ability_count, cells - spell_cells);
    spell_cells = min(spell_count, cells - ability_cells);

    m_region_quick_spl->place(pad_x, row_y, 0);
    m_region_quick_spl->resize(spell_cells, spell_cells > 0 ? 1 : 0);
    m_region_quick_abl->place(pad_x + spell_cells * cell, row_y, 0);
    m_region_quick_abl->resize(ability_cells, ability_cells > 0 ? 1 : 0);

    m_region_quick_spl->update();
    m_region_quick_abl->update();
}

/**
 * Poll the quick row's lists on the normal redraw cadence.
 *
 * This runs from inside viewwindow(), which refuses to recurse, so a changed
 * reservation is only recorded here; apply_quick_row_relayout() performs it.
 */
void TilesFramework::update_quick_row()
{
    bool spells = false;
    bool abilities = false;
    quick_row_live_lists(spells, abilities);

    if (spells != m_quick_row_spells || abilities != m_quick_row_abilities)
    {
        m_quick_row_relayout = true;
        set_need_redraw();
        return;
    }

    if (!m_quick_row_shown)
        return;

    // Counts can change while both lists remain live. Rebalance in place;
    // only presence/absence needs the deferred whole-screen height relayout.
    place_quick_row(m_region_quick_spl->sy, spells, abilities);
}

/**
 * Perform a deferred quick-row relayout, at the input pump rather than under
 * viewwindow().
 *
 * Reserving or releasing the row changes crawl_view.viewsz, so the dungeon
 * buffer has to be rebuilt before anything renders it; do_layout() followed by
 * redraw_screen() is the pair set_map_display() already uses for the same
 * reason. The pending flag survives an unsafe moment and is retried later.
 */
void TilesFramework::apply_quick_row_relayout()
{
    if (!m_quick_row_relayout || m_in_quick_row_relayout)
        return;

    // Only at an ordinary command prompt on the normal layer: rebuilding the
    // viewport underneath a targeting prompt, a menu, or a startup screen
    // would discard what is on them.
    if (m_active_layer != LAYER_NORMAL
        || !crawl_state.need_save
        || crawl_state.game_is_arena()
        || mouse_control::current_mode() != MOUSE_MODE_COMMAND)
    {
        return;
    }

    m_quick_row_relayout = false;
    // The guard keeps the nested viewwindow() -> update_quick_row() from
    // re-entering here even if do_layout() cannot satisfy the new state.
    unwind_bool no_reentry(m_in_quick_row_relayout, true);
    do_layout();
    redraw_screen(false);
    update_screen();
}

/// Draw the quick row. Hidden outside ordinary command input.
void TilesFramework::render_quick_row()
{
    if (!m_quick_row_shown
        || m_active_layer != LAYER_NORMAL
        || mouse_control::current_mode() != MOUSE_MODE_COMMAND)
    {
        return;
    }

#ifdef __ANDROID__
    if (m_region_quick_spl->mx > 0 || m_region_quick_abl->mx > 0)
    {
        const int row_y = m_region_quick_spl->sy;
        glmanager->reset_transform();
        ShapeBuffer bg;
        bg.add(m_content.sx, row_y, m_content.ex, m_content.ey, VColour(16, 18, 24, 240));
        bg.add(m_content.sx, row_y, m_content.ex, min(m_content.ey, row_y + 1),
               VColour(74, 62, 42, 255));
        bg.draw();
    }
#endif

    if (m_region_quick_spl->mx > 0)
        m_region_quick_spl->render();
    if (m_region_quick_abl->mx > 0)
        m_region_quick_abl->render();
}

/**
 * Offer a mouse event to the quick row.
 *
 * The regions' own handlers decide what happens: a left press casts or
 * activates through the ordinary command call, a right press -- which is what
 * SDLActivity.onTouch() synthesises for a hold of 500 ms or more -- describes
 * without activating, and a release matches neither and falls through as 0.
 * The row is inert whenever it is hidden.
 */
int TilesFramework::handle_quick_row_mouse(wm_mouse_event &event)
{
    if (!m_quick_row_shown
        || m_active_layer != LAYER_NORMAL
        || mouse_control::current_mode() != MOUSE_MODE_COMMAND)
    {
        return 0;
    }

    int key = 0;
    if (m_region_quick_spl->mx > 0)
        key = m_region_quick_spl->handle_mouse(event);
    if (!key && m_region_quick_abl->mx > 0)
        key = m_region_quick_abl->handle_mouse(event);

    // The row is a button strip, not a browsable grid: drop the grid cursor so
    // no selection highlight or description tag is left drawn over the HUD.
    m_region_quick_spl->place_cursor(NO_CURSOR);
    m_region_quick_abl->place_cursor(NO_CURSOR);

    return key;
}

#ifdef __ANDROID__
static int _android_dp(int dp)
{
    const int pixels = static_cast<int>(ceil(dp * jni_get_display_density()));
    return max(1, display_density.apply_game_scale(
                      pixels + Options.game_scale - 1));
}

int TilesFramework::android_popup_width(int width) const
{
    if (!android_layout_env().window_landscape || m_windowsz.y < _android_dp(600))
        return width;
    return min(width, _android_dp(640));
}

static string _android_menu_label(const char *key)
{
    if (!key || !*key)
        return "";
    string translated = getLongDescription(string("android command menu|") + key);
    trim_string_right(translated);
    return translated.empty() ? string(key) : translated;
}

static void _draw_android_card(int x1, int y1, int x2, int y2,
                               const VColour &fill, const VColour &border,
                               int border_w = 1)
{
    if (x2 <= x1 || y2 <= y1)
        return;
    glmanager->reset_transform();
    ShapeBuffer buf;
    const int bw = max(1, min(border_w, min(x2 - x1, y2 - y1) / 2));
    if (x2 - x1 > 2 * bw && y2 - y1 > 2 * bw)
        buf.add(x1 + bw, y1 + bw, x2 - bw, y2 - bw, fill);
    buf.add(x1, y1, x2, y1 + bw, border);
    if (y2 - y1 > bw)
        buf.add(x1, max(y1 + bw, y2 - bw), x2, y2, border);
    if (y2 - y1 > 2 * bw)
    {
        buf.add(x1, y1 + bw, x1 + bw, y2 - bw, border);
        if (x2 - x1 > bw)
            buf.add(max(x1 + bw, x2 - bw), y1 + bw, x2, y2 - bw, border);
    }
    buf.draw();
}

static AndroidInteractAction _android_interact_action_for_tile(
    dungeon_feature_type feat, bool has_visible_item)
{
    if (feat_is_altar(feat))
        return { CMD_GO_DOWNSTAIRS, "Religion" };
    if (feat != DNGN_PURIFIED_MUTATION_CATALYST)
    {
        const command_type stair_cmd = feat_stair_direction(feat);
        if (stair_cmd != CMD_NO_CMD)
        {
            if (feat == DNGN_ENTER_SHOP)
                return { stair_cmd, "Enter Shop" };
            if (feat_is_gate(feat) || feat == DNGN_TRANSPORTER)
                return { stair_cmd, "Enter" };
            if (stair_cmd == CMD_GO_UPSTAIRS)
                return { stair_cmd, "Go Upstairs" };
            return { stair_cmd, "Go Downstairs" };
        }
    }
    if (has_visible_item)
        return { CMD_PICKUP, "Pick Up" };
    return { CMD_NO_CMD, nullptr };
}

static AndroidHudOverlayLayout _compute_android_hud_overlay_layout(
    int win_w, int tab_ox, int dgn_top, int msg_sy,
    int touch, int pad, int tile_dx,
    bool minimap_collapsed, int collapsed_chip_w,
    int collapsed_chip_h, bool collapsed_chip_fits,
    const AndroidOverlayRect &pill_box)
{
    AndroidHudOverlayLayout out;
    out.minimap_collapsed = minimap_collapsed;

    const int dgn_w = win_w - max(0, tab_ox);
    const int dgn_h = msg_sy - dgn_top;
    if (touch <= 0 || dgn_w < 3 * touch || dgn_h < 3 * touch)
        return out;

    out.active = true;
    const int map_x = pad;
    const int map_y = dgn_top + pad;
    const int max_top_h = pill_box.valid()
                          ? max(0, pill_box.sy - dgn_top - 2 * pad)
                          : max(0, dgn_h - 2 * pad);
    if (minimap_collapsed)
    {
        if (collapsed_chip_fits && max_top_h >= touch)
        {
            const int max_chip_w = max(touch, dgn_w / 3);
            const int chip_w = min(max_chip_w, max(touch, collapsed_chip_w));
            const int chip_h = min(max_top_h, max(touch, collapsed_chip_h));
            if (chip_h >= collapsed_chip_h)
                out.minimap_box = { map_x, map_y, map_x + chip_w, map_y + chip_h };
        }
    }
    else if (max_top_h >= touch)
    {
        const int map_w = min(max(touch, dgn_w * 28 / 100), max(touch, dgn_w / 3));
        const int pref_h = min(max(touch, dgn_h * 20 / 100), max(touch, dgn_h / 4));
        const int map_h = min(max_top_h, pref_h);
        if (map_h >= touch)
            out.minimap_box = { map_x, map_y, map_x + map_w, map_y + map_h };
    }

    const int cell = max(32, min(touch, tile_dx > 0 ? tile_dx : touch));
    const int mon_pad = max(3, min(6, touch / 24));
    const int strip_h = cell + 2 * mon_pad;
    int card_x = out.minimap_box.valid() ? out.minimap_box.ex + pad : map_x;
    const int card_y = dgn_top + pad;
    if (pill_box.valid() && card_y + strip_h + pad > pill_box.sy)
        card_x = max(card_x, pill_box.ex + pad);
    const int max_x = dgn_w - pad;
    int max_cells = min(6, max(0, (max_x - card_x - 2 * mon_pad) / cell));
    if (card_y + strip_h > msg_sy)
        max_cells = 0;

    out.mon_cell = cell;
    out.mon_pad = mon_pad;
    out.mon_max_cells = max_cells;
    out.mon_sx = card_x + mon_pad;
    out.mon_sy = card_y + mon_pad;
    return out;
}

bool TilesFramework::android_hud_overlays_data_eligible() const
{
    return !in_headless_mode()
           && !crawl_state.game_is_arena()
           && species::is_valid(you.species)
           && in_bounds(you.pos())
           && m_layout_policy
           && m_layout_policy->uses_top_hud()
           && m_layout_policy->uses_overlay_sidebar()
           && m_region_stat && m_region_msg && m_region_tile;
}

bool TilesFramework::android_hud_overlays_visible() const
{
    return android_hud_overlays_data_eligible()
           && m_active_layer == LAYER_NORMAL
           && !m_map_mode_enabled
           && !(m_region_tab && m_region_tab->is_tab_panel_open());
}

bool TilesFramework::android_hud_overlays_active() const
{
    return android_hud_overlays_visible()
           && mouse_control::current_mode() == MOUSE_MODE_COMMAND;
}

void TilesFramework::place_android_hud_overlays(bool refresh_monsters)
{
    if (!android_hud_overlays_data_eligible())
    {
        m_android_hud_layout = AndroidHudOverlayLayout();
        if (m_region_android_mon && (m_region_android_mon->mx != 0
                                     || m_region_android_mon->my != 0))
        {
            m_region_android_mon->resize(0, 0);
            m_region_android_mon->clear();
        }
        return;
    }

    const int touch = _android_dp(48);
    const int pad = _android_dp(4);
    const bool side = android_layout_env().window_landscape;
    const bool wide = m_layout_policy->uses_wide_landscape_hud();
    const int threshold = _android_dp(108);
    const bool effective_collapsed = side && !m_android_minimap_user_toggled
        ? m_left_hud.height() < threshold : m_android_minimap_collapsed;
    const int tab_ox = m_region_tab ? m_region_tab->ox : 0;
    const int dgn_w = m_windowsz.x - max(0, tab_ox);
    AndroidOverlayRect pill_box;
    if (!side)
    {
        coord_def pill_start, pill_end;
        formatted_string pill_label;
        AndroidInteractAction pill_action;
        if (android_interact_pill_bounds(pill_start, pill_end, pill_label, pill_action))
            pill_box = AndroidOverlayRect(pill_start.x, pill_start.y, pill_end.x, pill_end.y);
    }

    int collapsed_chip_w = touch;
    int collapsed_chip_h = touch;
    bool collapsed_chip_fits = m_msg_font != nullptr;
    if (effective_collapsed && m_msg_font)
    {
        const int text_pad = max(2, static_cast<int>(m_msg_font->char_height()) / 4);
        const int max_chip_w = side ? m_left_hud.width() - 2 * pad
            : min(dgn_w - 2 * pad, max(touch, dgn_w / 3));
        const int max_chip_h = (side ? m_left_hud.height()
            : pill_box.valid() ? pill_box.sy : m_region_msg->sy) - 2 * pad;
        if (max_chip_w <= 2 * text_pad
            || max_chip_h < touch
            || max_chip_h <= 2 * text_pad
            || max_chip_h - 2 * text_pad < static_cast<int>(m_msg_font->char_height()))
        {
            collapsed_chip_fits = false;
        }
        else
        {
            const formatted_string map_fs = m_msg_font->split(
                formatted_string(_android_menu_label("Map"), WHITE),
                max_chip_w - 2 * text_pad,
                max_chip_h - 2 * text_pad);
            // A truncated chip can be just the font wrapper's ellipsis.
            if (map_fs.empty() || map_fs.tostring().find("..") != string::npos)
                collapsed_chip_fits = false;
            else
            {
                const int lw = static_cast<int>(m_msg_font->string_width(map_fs))
                               + 2 * text_pad;
                const int lh = static_cast<int>(m_msg_font->string_height(map_fs))
                               + 2 * text_pad;
                if (lw > max_chip_w || lh > max_chip_h)
                    collapsed_chip_fits = false;
                else
                {
                    collapsed_chip_w = max(touch, lw);
                    collapsed_chip_h = max(touch, lh);
                }
            }
        }
    }

    if (!side)
    {
        m_android_hud_layout = _compute_android_hud_overlay_layout(
            m_windowsz.x, tab_ox, 0, m_region_msg->sy,
            touch, pad, m_region_tile->dx, effective_collapsed,
            collapsed_chip_w, collapsed_chip_h, collapsed_chip_fits, pill_box);
    }
    else
    {
        auto &out = m_android_hud_layout;
        out = AndroidHudOverlayLayout();
        const int w = m_left_hud.width() - 2 * pad;
        const int h = m_left_hud.height() - 2 * pad;
        out.minimap_collapsed = effective_collapsed;
        out.active = w >= touch && h >= touch
                     && (!effective_collapsed || collapsed_chip_fits);
        if (out.active)
        {
            // Reserve a complete monster row only if the map remains legible.
            const int min_map_h = effective_collapsed ? collapsed_chip_h : threshold;
            const bool monsters = h >= min_map_h + touch + 2 * pad;
            const int map_w = effective_collapsed ? collapsed_chip_w : w;
            const int map_h = effective_collapsed ? collapsed_chip_h
                : min(max(threshold, w), h - (monsters ? touch + 2 * pad : 0));
            const int x = m_left_hud.sx + pad + (w - map_w) / 2;
            const int y = m_left_hud.sy + pad;
            out.minimap_box = {x, y, x + map_w, y + map_h};
            if (monsters)
            {
                out.mon_cell = touch;
                out.mon_max_cells = wide ? w / touch : min(6, w / touch);
                out.mon_sx = m_left_hud.sx + pad + (wide ? (w % touch) / 2 : 0);
                out.mon_sy = out.minimap_box.ey + 2 * pad;
                out.mon_pad = pad;
            }
        }
    }

    if (m_android_hud_layout.active && !m_android_hud_layout.minimap_collapsed
        && m_android_hud_layout.minimap_box.valid() && m_region_android_map)
    {
        const AndroidOverlayRect &box = m_android_hud_layout.minimap_box;
        const int inner_w = max(1, box.width() - 2);
        const int inner_h = max(1, box.height() - 2);
        // Round to the nearest pixel on tablets so the card border alone
        // cannot reduce a 240px map from three pixels per cell to two.
        const int map_pix = max(1, min((inner_w + (wide ? GXM / 2 : 0)) / GXM,
                                       (inner_h + (wide ? GYM / 2 : 0)) / GYM));
        m_region_android_map->set_android_bounds(
            box.sx + 1, box.sy + 1, inner_w, inner_h, map_pix);
    }

    if (m_region_android_mon)
    {
        const int target_mx = m_android_hud_layout.active
                              ? m_android_hud_layout.mon_max_cells : 0;
        const int target_cell = max(1, m_android_hud_layout.mon_cell);
        int target_my = target_mx > 0 ? 1 : 0;
        if (target_mx && (wide || (side && m_left_hud.ey == m_windowsz.y)))
            target_my = (m_left_hud.ey - pad - m_android_hud_layout.mon_sy) / target_cell;
        if (m_region_android_mon->dx != target_cell
            || m_region_android_mon->dy != target_cell
            || m_region_android_mon->sx != m_android_hud_layout.mon_sx
            || m_region_android_mon->sy != m_android_hud_layout.mon_sy
            || m_region_android_mon->mx != target_mx
            || m_region_android_mon->my != target_my)
        {
            m_region_android_mon->dx = target_cell;
            m_region_android_mon->dy = target_cell;
            m_region_android_mon->place(m_android_hud_layout.mon_sx,
                                        m_android_hud_layout.mon_sy, 0);
            m_region_android_mon->resize(target_mx, target_my);
            if (refresh_monsters)
            {
                if (target_mx > 0 && you.on_current_level)
                    m_region_android_mon->update();
                else
                    m_region_android_mon->clear();
            }
        }
    }
}

void TilesFramework::update_android_hud_overlays()
{
    if (!android_hud_overlays_data_eligible() || !you.on_current_level)
    {
        if (m_region_android_mon)
            m_region_android_mon->clear();
        return;
    }
    place_android_hud_overlays(false);
    if (m_region_android_mon)
    {
        if (m_region_android_mon->mx > 0 && m_region_android_mon->my > 0)
            m_region_android_mon->update();
        else
            m_region_android_mon->clear();
    }
}

bool TilesFramework::android_interact_pill_bounds(
    coord_def &start, coord_def &end,
    formatted_string &label,
    AndroidInteractAction &action) const
{
    if (!android_hud_overlays_active() || !m_msg_font || !in_bounds(you.pos()))
        return false;

    action = _android_interact_action_for_tile(
        env.grid(you.pos()), you.visible_igrd(you.pos()) != NON_ITEM);
    if (action.cmd == CMD_NO_CMD || !action.label_key)
        return false;

    const int touch = _android_dp(48);
    const int pad = _android_dp(4);
    const int text_pad = max(2, static_cast<int>(m_msg_font->char_height()) / 4);
    const int tab_ox = m_region_tab ? m_region_tab->ox : 0;
    const int dgn_top = 0;
    const int origin = m_content.sx;
    const int dgn_w = android_layout_env().window_landscape
                      ? m_content.width() : m_windowsz.x - tab_ox;
    const int dgn_h = m_region_msg->sy - dgn_top;
    if (dgn_w < 3 * touch || dgn_h < 3 * touch)
        return false;

    const bool wide = m_layout_policy->uses_wide_landscape_hud();
    int max_w = wide ? m_region_msg->ox - 2 * pad : dgn_w - 2 * pad;
    coord_def hist_start, hist_end;
    formatted_string hist_label;
    if (m_region_msg->history_button_bounds(hist_start, hist_end, hist_label))
        max_w = min(max_w, hist_start.x - origin - 2 * pad);
    const int bottom = wide ? m_region_msg->ey : m_region_msg->sy;
    const int max_h = wide ? bottom - m_region_msg->sy : max(0, dgn_h - pad);
    if (max_w < touch || max_w <= 2 * text_pad
        || max_h < touch
        || max_h - 2 * text_pad < static_cast<int>(m_msg_font->char_height()))
    {
        return false;
    }

    const string text = _android_menu_label(action.label_key);
    label = m_msg_font->split(formatted_string(text, YELLOW),
                              max_w - 2 * text_pad, max_h - 2 * text_pad);
    if (label.empty())
        return false;

    const int label_w = static_cast<int>(m_msg_font->string_width(label))
                        + 2 * text_pad;
    const int label_h = static_cast<int>(m_msg_font->string_height(label))
                        + 2 * text_pad;
    if (label_w > max_w || label_h > max_h)
        return false;

    const int width = min(max_w, max(touch, label_w));
    const int height = min(max_h, max(touch, label_h));
    start = coord_def(origin + pad, bottom - height);
    end = coord_def(origin + pad + width, bottom);
    return true;
}

void TilesFramework::render_android_hud_overlays(bool modal_background)
{
    if (!(modal_background ? android_hud_overlays_visible() : android_hud_overlays_active()))
        return;

    place_android_hud_overlays();

    // 1. Minimap (expanded card or collapsed chip).
    if (m_android_hud_layout.active && m_android_hud_layout.minimap_box.valid())
    {
        const AndroidOverlayRect &box = m_android_hud_layout.minimap_box;
        _draw_android_card(box.sx, box.sy, box.ex, box.ey,
                           VColour(10, 12, 18, 195),
                           VColour(125, 98, 60, 185));
        if (!m_android_hud_layout.minimap_collapsed)
        {
            if (m_region_android_map)
                m_region_android_map->render();
        }
        else if (m_msg_font)
        {
            const int text_pad = max(2, static_cast<int>(m_msg_font->char_height()) / 4);
            const formatted_string label = m_msg_font->split(
                formatted_string(_android_menu_label("Map"), WHITE),
                max(1, box.width() - 2 * text_pad),
                max(1, box.height() - 2 * text_pad));
            if (!label.empty())
            {
                glmanager->reset_transform();
                const int tx = box.sx
                    + (box.width() - static_cast<int>(m_msg_font->string_width(label))) / 2;
                const int ty = box.sy
                    + (box.height() - static_cast<int>(m_msg_font->string_height(label))) / 2;
                m_msg_font->render_string(tx, ty, label);
            }
        }
    }

    // 2. Only occupied rows of the visible monster grid have a card.
    const auto cells_box = m_region_android_mon
        ? m_android_hud_layout.monster_cells(m_region_android_mon->num_monsters(),
                                             m_region_android_mon->my)
        : AndroidOverlayRect();
    if (cells_box.valid())
    {
        const int mon_pad = m_android_hud_layout.mon_pad;
        const int border_w = mon_pad >= 4 ? 2 : 1;
        _draw_android_card(cells_box.sx - mon_pad, cells_box.sy - mon_pad,
                           cells_box.ex + mon_pad,
                           cells_box.ey + mon_pad,
                           VColour(14, 16, 24, 228),
                           VColour(196, 108, 86, 235),
                           border_w);
        m_region_android_mon->render();
    }

    if (modal_background)
        return;

    // 3. Contextual ground / tile interact pill.
    coord_def pill_start, pill_end;
    formatted_string pill_label;
    AndroidInteractAction action;
    if (android_interact_pill_bounds(pill_start, pill_end, pill_label, action))
    {
        _draw_android_card(pill_start.x, pill_start.y, pill_end.x, pill_end.y,
                           VColour(57, 50, 38, 232),
                           VColour(148, 121, 72, 235));
        glmanager->reset_transform();
        const int tx = pill_start.x
            + (pill_end.x - pill_start.x
               - static_cast<int>(m_msg_font->string_width(pill_label))) / 2;
        const int ty = pill_start.y
            + (pill_end.y - pill_start.y
               - static_cast<int>(m_msg_font->string_height(pill_label))) / 2;
        m_msg_font->render_string(tx, ty, pill_label);
    }
}

int TilesFramework::handle_android_hud_overlay_mouse(wm_mouse_event &event)
{
    if (!android_hud_overlays_active())
    {
        m_android_overlay_captured = false;
        return 0;
    }

    if (m_android_overlay_captured)
    {
        if (event.event == wm_mouse_event::RELEASE
            || event.event == wm_mouse_event::MOVE)
        {
            if (m_region_android_mon)
                m_region_android_mon->place_cursor(NO_CURSOR);
            place_cursor(CURSOR_MOUSE, NO_CURSOR);
            if (event.event == wm_mouse_event::RELEASE)
                m_android_overlay_captured = false;
            return CK_NO_KEY;
        }
        m_android_overlay_captured = false;
    }

    place_android_hud_overlays();

    // Hit-test in strict reverse render order (topmost drawn overlay wins):
    // 1. Contextual ground / tile interact pill.
    const int mouse_x = static_cast<int>(event.px);
    const int mouse_y = static_cast<int>(event.py);
    coord_def pill_start, pill_end;
    formatted_string pill_label;
    AndroidInteractAction action;
    if (android_interact_pill_bounds(pill_start, pill_end, pill_label, action)
        && AndroidOverlayRect(pill_start.x, pill_start.y,
                              pill_end.x, pill_end.y).contains(mouse_x, mouse_y))
    {
        if (event.event == wm_mouse_event::PRESS)
        {
            m_android_overlay_captured = true;
            if (event.button == wm_mouse_event::LEFT)
                return encode_command_as_key(action.cmd);
        }
        return CK_NO_KEY;
    }

    // 2. Only occupied rows of the visible monster grid have a card.
    const auto cells_box = m_region_android_mon
        ? m_android_hud_layout.monster_cells(m_region_android_mon->num_monsters(),
                                             m_region_android_mon->my)
        : AndroidOverlayRect();
    if (cells_box.valid())
    {
        const int mon_pad = m_android_hud_layout.mon_pad;
        const AndroidOverlayRect strip_box = {
            cells_box.sx - mon_pad,
            cells_box.sy - mon_pad,
            cells_box.ex + mon_pad,
            cells_box.ey + mon_pad
        };
        if (strip_box.contains(mouse_x, mouse_y))
        {
            if (event.event == wm_mouse_event::PRESS)
                m_android_overlay_captured = true;
            const int index = (mouse_y - cells_box.sy) / m_region_android_mon->dy
                              * m_region_android_mon->mx
                              + (mouse_x - cells_box.sx) / m_region_android_mon->dx;
            if (!cells_box.contains(mouse_x, mouse_y)
                || index >= static_cast<int>(m_region_android_mon->num_monsters()))
            {
                m_region_android_mon->place_cursor(NO_CURSOR);
                place_cursor(CURSOR_MOUSE, NO_CURSOR);
                return CK_NO_KEY;
            }
            const int key = m_region_android_mon->handle_mouse(event);
            m_region_android_mon->place_cursor(NO_CURSOR);
            return key ? key : CK_NO_KEY;
        }
    }

    // 3. Minimap (expanded card or collapsed chip).
    if (m_android_hud_layout.active
        && m_android_hud_layout.minimap_box.contains(mouse_x, mouse_y))
    {
        if (event.event == wm_mouse_event::PRESS)
        {
            m_android_overlay_captured = true;
            if (m_left_hud.valid() && event.button == wm_mouse_event::LEFT)
                return encode_command_as_key(CMD_DISPLAY_MAP);
            if (m_left_hud.valid() && event.button == wm_mouse_event::RIGHT)
            {
                m_android_minimap_user_toggled = true;
                m_android_minimap_collapsed = !m_android_hud_layout.minimap_collapsed;
                set_need_redraw();
                return CK_NO_KEY;
            }
            if (!m_android_minimap_collapsed)
            {
                if (event.button == wm_mouse_event::LEFT)
                    return encode_command_as_key(CMD_DISPLAY_MAP);
                if (event.button == wm_mouse_event::RIGHT)
                {
                    m_android_minimap_collapsed = true;
                    set_need_redraw();
                    return CK_NO_KEY;
                }
            }
            else
            {
                if (event.button == wm_mouse_event::LEFT)
                {
                    m_android_minimap_collapsed = false;
                    set_need_redraw();
                    return CK_NO_KEY;
                }
                if (event.button == wm_mouse_event::RIGHT)
                    return encode_command_as_key(CMD_DISPLAY_MAP);
            }
        }
        return CK_NO_KEY;
    }

    return 0;
}
#endif

bool TilesFramework::is_using_small_layout()
{
    // Deprecated: delegates to LayoutPolicy for desktop compatibility.
    // New code should use layout_policy().uses_*() semantic queries instead.
    return m_layout_policy && m_layout_policy->uses_overlay_sidebar();
}

bool TilesFramework::popups_anchor_bottom()
{
    return m_layout_policy && m_layout_policy->uses_bottom_popups();
}

#define ZOOM_INC 0.1

void TilesFramework::zoom_dungeon(bool in)
{
#if defined(USE_TILE_LOCAL)
    fixedp<> &current_scale = m_map_mode_enabled ?  Options.tile_map_scale
                                                 :  Options.tile_viewport_scale;
    fixedp<> orig = current_scale;
    // max zoom relative to to tile size that keeps LOS in view
    fixedp<> max_zoom = fixedp<>(m_windowsz.y) / Options.tile_cell_pixels
                                      / ENV_SHOW_DIAMETER;
#ifdef __ANDROID__
    const bool use_side_layout = m_layout_policy
                                 && m_layout_policy->hud() == LayoutPolicy::Hud::AndroidSide;
    if (use_side_layout)
    {
        const int available = min(m_content.width(), m_region_msg->sy);
        max_zoom = fixedp<>(available) / Options.tile_cell_pixels / ENV_SHOW_DIAMETER;
    }
    max_zoom = max(fixedp<>(0.2), max_zoom);
#endif
    current_scale = min(ceil(max_zoom*10)/10, max(0.2,
                    current_scale + (in ? ZOOM_INC : -ZOOM_INC)));
#ifdef __ANDROID__
    if (use_side_layout)
        current_scale = min(current_scale, max_zoom);
#endif
    do_layout(); // recalculate the viewport setup
    redraw_screen(false);
    if (current_scale != orig)
        mprf(MSGCH_PROMPT, T_("Zooming to %.2f"), (float) current_scale);
    update_screen();
#endif
}

void TilesFramework::deactivate_tab()
{
    if (!m_layout_policy
        || !m_layout_policy->uses_legacy_tabbed_sidebar())
    {
        return;
    }
    m_region_tab->deactivate_tab();
}

void TilesFramework::toggle_tab_icons()
{
    if (!m_layout_policy
        || !m_layout_policy->uses_legacy_tabbed_sidebar())
    {
        return;
    }
    m_region_tab->toggle_tab_icons();
    resize();
    redraw_screen();
    update_screen();
}

void TilesFramework::autosize_minimap()
{
    const int horiz = (m_windowsz.x - m_stat_col - map_margin * 2) / GXM;
    const int vert = (m_statcol_bottom - (m_region_map->sy ? m_region_map->sy
                                                           : m_statcol_top)
                     - map_margin * 2) / GYM;

    int sz = min(horiz, vert);
    if (Options.tile_map_pixels)
        sz = min(sz, Options.tile_map_pixels);
    m_region_map->dx = m_region_map->dy = sz;
}

void TilesFramework::place_minimap()
{
    m_region_map  = new MapRegion(m_map_pixels);

    if (GXM * m_region_map->dx > m_windowsz.x - m_stat_col)
        autosize_minimap();

    m_region_map->resize(GXM, GYM);
    if (m_region_map->dy * GYM > m_statcol_bottom - m_statcol_top)
    {
        delete m_region_map;
        m_region_map = nullptr;
        return;
    }

    m_layers[LAYER_NORMAL].m_regions.push_back(m_region_map);
    m_region_map->place(m_stat_col, m_region_stat->ey, map_margin);

    m_statcol_top = m_region_map->ey;
}

int TilesFramework::calc_tab_lines(const int num_elements) const
{
    // Integer division rounded up
    return (num_elements - 1) / m_region_tab->mx + 1;
}

int TilesFramework::calc_min_tab_lines(int idx) const
{
    if (idx == -1)
        return 0;

    if (idx == TAB_SPELL)
    {
        if (you.spell_no == 0)
            return 0;
        return calc_tab_lines(you.spell_no);
    }
    if (idx == TAB_ABILITY)
    {
        unsigned int talents = your_talents().size();
        if (talents == 0)
            return 0;
        return calc_tab_lines(talents);
    }
    if (idx == TAB_MONSTER)
        return 1; // min_ln is always 1, max_ln is max_mon_height
    if (idx == TAB_COMMAND)
        return calc_tab_lines(m_region_cmd->n_common_commands);
    if (idx == TAB_COMMAND2)
        return calc_tab_lines(m_region_cmd_meta->n_common_commands);
    if (idx == TAB_NAVIGATION)
        return calc_tab_lines(m_region_cmd_map->n_common_commands);
    if (idx == TAB_SKILL)
        return calc_tab_lines(NUM_SKILLS);

    return 1;
}

bool TilesFramework::place_tab(int idx)
{
    if (idx == -1)
        return false;

    int min_ln = 1, max_ln = 1;
    if (idx == TAB_SPELL)
    {
        if (you.spell_no == 0)
        {
            m_region_tab->enable_tab(TAB_SPELL);
            return false;
        }
        max_ln = calc_tab_lines(you.spell_no);
    }
    else if (idx == TAB_ABILITY)
    {
        unsigned int talents = your_talents().size();
        if (talents == 0)
        {
            m_region_tab->enable_tab(TAB_ABILITY);
            return false;
        }
        max_ln = calc_tab_lines(talents);
    }
    else if (idx == TAB_MONSTER)
        max_ln = max_mon_height;
    else if (idx == TAB_COMMAND)
        min_ln = max_ln = calc_tab_lines(m_region_cmd->n_common_commands);
    else if (idx == TAB_COMMAND2)
        min_ln = max_ln = calc_tab_lines(m_region_cmd_meta->n_common_commands);
    else if (idx == TAB_NAVIGATION)
        min_ln = max_ln = calc_tab_lines(m_region_cmd_map->n_common_commands);
    else if (idx == TAB_SKILL)
        min_ln = max_ln = calc_tab_lines(NUM_SKILLS);

    const int tab_margin = layout_tab_margin();
    int lines = min(max_ln, (m_statcol_bottom - m_statcol_top - tab_margin)
                            / m_region_tab->dy);
    if (lines >= min_ln)
    {
        TabbedRegion* region_tab = new TabbedRegion(m_init);
        region_tab->push_tab_region(m_region_tab->get_tab_region(idx),
                                    m_region_tab->get_tab_tile(idx));
        m_tabs[idx] = region_tab;
        region_tab->set_enabled(
            m_layout_policy
            && m_layout_policy->uses_legacy_tabbed_sidebar());
        region_tab->activate_tab(0);
        m_region_tab->disable_tab(idx);
        m_layers[LAYER_NORMAL].m_regions.push_back(region_tab);
        region_tab->place(m_stat_col, m_statcol_bottom
                                     - lines * m_region_tab->dy);
        region_tab->resize(m_region_tab->mx, lines);
        m_statcol_bottom = region_tab->sy - tab_margin;
        return true;
    }
    else
    {
        m_region_tab->enable_tab(idx);
        return false;
    }
}

void TilesFramework::resize_inventory(int max_extra_lines)
{
    int lines = min(max_inv_height - min_inv_height,
                    (m_statcol_bottom - m_statcol_top) / m_region_tab->dy);
    lines = min(lines, max_extra_lines);

    int prev_size = m_region_tab->wy;

    int tabs_height = m_region_tab->min_height_for_items();
    tabs_height = round_up_to_multiple(tabs_height, m_region_tab->dx)/m_region_tab->dx;

    m_region_tab->resize(m_region_tab->mx, max(min_inv_height + lines, tabs_height));
    m_region_tab->place(m_stat_col, m_windowsz.y - m_region_tab->wy);

    int delta_y = m_region_tab->wy - prev_size;
    for (tab_iterator it = m_tabs.begin(); it != m_tabs.end(); ++it)
        it->second->place(it->second->sx, it->second->sy - delta_y);

    m_statcol_bottom -= delta_y;
}

void TilesFramework::layout_statcol()
{
    bool use_small_layout = is_using_small_layout();
    if (in_headless_mode())
        return;

    for (tab_iterator it = m_tabs.begin(); it != m_tabs.end(); ++it)
    {
        delete it->second;
        m_layers[LAYER_NORMAL].m_regions.pop_back();
    }
    m_tabs.clear();

    if (m_region_map)
    {
        delete m_region_map;
        m_region_map = nullptr;
        m_layers[LAYER_NORMAL].m_regions.pop_back();
    }

    if (use_small_layout)
    {
        // * commands will be on right as tabs
        // * stats will be squeezed in gap between dungeon and commands
        m_statcol_top = 0;
        if (m_layout_policy && m_layout_policy->uses_top_hud())
        {
            // Compact HUD: stat region positioned by do_layout().
            // Don't resize — it's a full-width horizontal bar.
            m_statcol_bottom = m_region_stat->ey - m_region_stat->sy;
        }
        else
        {
            m_statcol_bottom = m_windowsz.y;
            // resize stats to be up to beginning of command tabs
            //  ... this works because the margin (ox) on m_region_tab contains the tabs themselves
            m_region_stat->resize_to_fit((m_windowsz.x - m_stat_x_divider) - m_region_tab->ox*m_region_tab->dx/32, m_statcol_bottom-m_statcol_top);
        }
    }
    else
    {
        const int tab_margin = layout_tab_margin();
        m_region_stat->resize(m_region_stat->mx, min_stat_height);

        m_statcol_top = m_region_stat->ey;

        // Set the inventory region to minimal size.
        m_region_tab->set_small_layout(false, m_windowsz);
        m_region_tab->place(m_stat_col, m_statcol_top);
        m_region_tab->resize_to_fit(m_windowsz.x - m_region_tab->sx,
                                    m_windowsz.y - m_region_tab->sy);
        // region extends ~1/2-tile beyond window (rendered area touches right edge)
        m_region_tab->resize(m_region_tab->mx+1, min_inv_height);
        m_region_tab->place(m_stat_col, m_windowsz.y - m_region_tab->wy);
        m_statcol_bottom = m_region_tab->sy - tab_margin;

        m_region_stat->resize(m_region_stat->mx, min_stat_height);
        if (is_cjk_primary_font())
            m_statcol_top += map_stat_margin;
        else
            m_statcol_top += m_region_stat->dy;
        bool resized_inventory = false;

        // For CJK primary fonts, reserve enough vertical space for the tabs
        // listed in tile_layout_priority so that place_tab() does not get
        // squeezed out by an over-expanded inventory region.
        int reserve_tab_lines = 0;
        if (is_cjk_primary_font())
        {
            for (const string &str : Options.tile_layout_priority)
            {
                if (str == "inventory" || str == "minimap" || str == "map"
                    || str == "gold_turn" || str == "gold_turns")
                {
                    continue;
                }
                reserve_tab_lines += calc_min_tab_lines(m_region_tab->find_tab(str));
            }
        }
        for (const string &str : Options.tile_layout_priority)
        {
            if (str == "inventory")
            {
                int available_lines = (m_statcol_bottom - m_statcol_top - tab_margin)
                                      / m_region_tab->dy;
                int max_extra = max(0, available_lines - reserve_tab_lines);
                resize_inventory(max_extra);
                resized_inventory = true;
            }
            else if (str == "minimap" || str == "map")
            {
                if (!resized_inventory)
                {
                    int available_lines = (m_statcol_bottom - m_statcol_top - tab_margin)
                                          / m_region_tab->dy;
                    int max_extra = max(0, available_lines - reserve_tab_lines);
                    resize_inventory(max_extra);
                    resized_inventory = true;
                }
                place_minimap();
            }
            else if (!(str == "gold_turn" || str == "gold_turns")) // gold_turns no longer does anything
                place_tab(m_region_tab->find_tab(str));
        }
        // We stretch the minimap so it is centered in the space left.
        if (m_region_map)
        {
            autosize_minimap();

            m_region_map->place(m_region_stat->sx, m_region_stat->ey,
                                m_region_stat->ex, m_statcol_bottom,
                                map_margin);
            tile_new_level(false, false);
        }
    }
}

void TilesFramework::clrscr()
{
    TextRegion::cursor_region = nullptr;

    if (m_region_stat)
        m_region_stat->clear();
    if (m_region_msg)
        m_region_msg->clear();
    if (m_region_crt)
        m_region_crt->clear();

    cgotoxy(1,1);

    set_need_redraw();
}

int TilesFramework::get_number_of_lines()
{
    return m_region_crt->my;
}

int TilesFramework::get_number_of_cols()
{
    switch (m_active_layer)
    {
    default:
        return 0;
    case LAYER_NORMAL:
        return m_region_msg->mx;
    case LAYER_CRT:
        return m_region_crt->mx;
    }
}

void TilesFramework::cgotoxy(int x, int y, GotoRegion region)
{
    set_cursor_region(region);
    TextRegion::cgotoxy(x, y);
}

GotoRegion TilesFramework::get_cursor_region() const
{
    if (TextRegion::text_mode == m_region_crt)
        return GOTO_CRT;
    if (TextRegion::text_mode == m_region_msg)
        return GOTO_MSG;
    if (TextRegion::text_mode == m_region_stat)
        return GOTO_STAT;

    die("Bogus region");
    return GOTO_CRT;
}

void TilesFramework::set_cursor_region(GotoRegion region)
{
    switch (region)
    {
    case GOTO_CRT:
        m_active_layer = LAYER_CRT;
        TextRegion::text_mode = m_region_crt;
        break;
    case GOTO_MSG:
        m_active_layer = LAYER_NORMAL;
        TextRegion::text_mode = m_region_msg;
        break;
    case GOTO_STAT:
        m_active_layer = LAYER_NORMAL;
        TextRegion::text_mode = m_region_stat;
        break;
    default:
        die("invalid cgotoxy region in tiles: %d", region);
        break;
    }
}

// #define DEBUG_TILES_REDRAW
void TilesFramework::redraw()
{
#ifdef DEBUG_TILES_REDRAW
    cprintf("\nredrawing tiles");
#endif
    m_need_redraw = false;
    if (in_headless_mode())
        return;

    glmanager->reset_view_for_redraw();

    for (Region *region : m_layers[m_active_layer].m_regions)
    {
#ifdef __ANDROID__
        if (m_map_mode_enabled && android_layout_env().window_landscape
            && region == m_region_stat)
        {
            continue;
        }
#endif
        region->render();
    }

    render_quick_row();
#ifdef __ANDROID__
    render_android_hud_overlays();
#endif

    // Draw tooltip
    if (Options.tile_tooltip_ms > 0 && !m_tooltip.empty())
    {
        const int buffer = 5;
        const coord_def min_pos = coord_def() + buffer;
        const coord_def max_pos = m_windowsz - buffer;
        m_tip_font->render_tooltip(m_mouse.x, m_mouse.y,
                formatted_string(m_tooltip), min_pos, max_pos);
    }
    wm->swap_buffers();

    m_last_tick_redraw = wm->get_ticks();
}

void TilesFramework::maybe_redraw_screen()
{
    // need to call with show_updates=false, which is passed to viewwindow
    if (m_active_layer == LAYER_NORMAL && !crawl_state.game_is_arena())
    {
        redraw_screen(false);
        update_screen();
    }
}

void TilesFramework::render_current_regions()
{
    for (Region *region : m_layers[m_active_layer].m_regions)
    {
#ifdef __ANDROID__
        if (m_map_mode_enabled && android_layout_env().window_landscape
            && region == m_region_stat)
        {
            continue;
        }
#endif
        region->render();
    }
}

void TilesFramework::update_minimap(const coord_def& gc)
{
#ifdef __ANDROID__
    if ((!m_region_map && !m_region_android_map) || !map_bounds(gc))
        return;
#else
    if (!m_region_map || !map_bounds(gc))
        return;
#endif

    map_feature mf;

    if (!crawl_state.game_is_arena() && gc == you.pos() && you.on_current_level)
        mf = MF_PLAYER;
    else
        mf = get_cell_map_feature(gc);

    // XXX: map_cell show have exclusion info
    if (mf == MF_FLOOR || mf == MF_MAP_FLOOR || mf == MF_WATER
        || mf == MF_DEEP_WATER || mf == MF_LAVA)
    {
        if (is_exclude_root(gc))
            mf = MF_EXCL_ROOT;
        else if (is_excluded(gc))
            mf = MF_EXCL;
    }

    if (m_region_map)
        m_region_map->set(gc, mf);
#ifdef __ANDROID__
    if (m_region_android_map)
        m_region_android_map->set(gc, mf);
#endif
}

void TilesFramework::clear_minimap()
{
    if (m_region_map)
        m_region_map->clear();
#ifdef __ANDROID__
    if (m_region_android_map)
        m_region_android_map->clear();
    if (m_region_android_mon)
        m_region_android_mon->clear();
#endif
}

void TilesFramework::update_minimap_bounds()
{
    if (m_region_map)
        m_region_map->update_bounds();
#ifdef __ANDROID__
    if (m_region_android_map)
    {
        m_region_android_map->init_colours();
        m_region_android_map->update_bounds();
    }
#endif
}

void TilesFramework::update_tabs()
{
    // Runs before the legacy-sidebar guard: the Android layout has no tabs but
    // still needs the quick row polled on this cadence.
    update_quick_row();
#ifdef __ANDROID__
    update_android_hud_overlays();
#endif

    if (!m_layout_policy
        || !m_layout_policy->uses_legacy_tabbed_sidebar()
        || Options.tile_show_items.empty() || crawl_state.game_is_arena()
        || in_headless_mode())
    {
        return;
    }

    m_region_tab->update();
    for (tab_iterator it = m_tabs.begin(); it != m_tabs.end(); ++it)
        it->second->update();
}

void TilesFramework::toggle_inventory_display()
{
    if (!m_layout_policy
        || !m_layout_policy->uses_legacy_tabbed_sidebar())
    {
        return;
    }
    int idx = m_region_tab->active_tab();
    m_region_tab->activate_tab((idx + 1) % m_region_tab->num_tabs());
}

void TilesFramework::place_cursor(cursor_type type, const coord_def &gc)
{
    if (in_headless_mode())
        return;
    m_region_tile->place_cursor(type, gc);
}

void TilesFramework::grid_to_screen(const coord_def &gc, coord_def *pc) const
{
    m_region_tile->to_screen_coords(gc, pc);
}

void TilesFramework::clear_text_tags(text_tag_type type)
{
    if (in_headless_mode())
        return;
    m_region_tile->clear_text_tags(type);
}

void TilesFramework::add_text_tag(text_tag_type type, const string &tag,
                                  const coord_def &gc)
{
    if (in_headless_mode())
        return;
    m_region_tile->add_text_tag(type, tag, gc);
}

void TilesFramework::add_text_tag(text_tag_type /*type*/, const monster_info& mon)
{
    // HACK. Large-tile monsters don't interact well with name tags.
    if (mons_class_flag(mon.type, M_TALL_TILE)
        || mons_class_flag(mon.base_type, M_TALL_TILE)
        || mon.mb[MB_NO_NAME_TAG])
    {
        return;
    }

    const coord_def &gc = mon.pos;

    if (mons_is_pghost(mon.type))
    {
        // Beautification hack. "Foo's ghost" is a little bit
        // verbose as a tag. "Foo" on its own should be sufficient.
        tiles.add_text_tag(TAG_NAMED_MONSTER, mon.mname, gc);
    }
    else
        tiles.add_text_tag(TAG_NAMED_MONSTER, mon.proper_name(DESC_PLAIN), gc);
}

const coord_def &TilesFramework::get_cursor() const
{
    return m_region_tile->get_cursor();
}

void TilesFramework::set_need_redraw()
{
    if (in_headless_mode())
        return;

    m_need_redraw = true;
}

bool TilesFramework::need_redraw(unsigned int min_tick_delay) const
{
    unsigned int ticks_passed = (wm->get_ticks() - m_last_tick_redraw);
    if (ticks_passed < min_tick_delay)
        return false;

    return m_need_redraw;
}

int TilesFramework::to_lines(int num_tiles, int tile_height)
{
    return num_tiles * tile_height / get_crt_font()->char_height();
}
#endif
