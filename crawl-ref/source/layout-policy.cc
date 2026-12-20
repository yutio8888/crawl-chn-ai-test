#include "AppHdr.h"

#ifdef USE_TILE_LOCAL

#include "layout-policy.h"
#include "libutil.h"      // for make_unique (C++11 compat)
#include "options.h"
#ifdef __ANDROID__
#include "syscalls.h"
#endif

// -------------------------------------------------------------------
// DesktopLayoutPolicy — preserves the existing width-threshold logic
// for all semantic queries. Height is accepted but unused.
// -------------------------------------------------------------------

DesktopLayoutPolicy::DesktopLayoutPolicy()
    : m_window_width(0), m_window_height(0), m_stat_cw(0), m_msg_cw(0),
      m_override(maybe_bool::maybe)
{
}

void DesktopLayoutPolicy::update(int window_width, int window_height,
                                 int stat_cw, int msg_cw,
                                 maybe_bool override_mode)
{
    m_window_width = window_width;
    m_window_height = window_height;
    m_stat_cw = stat_cw;
    m_msg_cw = msg_cw;
    m_override = override_mode;
}

bool DesktopLayoutPolicy::active() const
{
    if (m_override != maybe_bool::maybe)
        return bool(m_override);
    if (m_stat_cw > 0 && m_msg_cw > 0)
        return m_window_width < m_stat_cw * 45 + m_msg_cw * 55;
    return false;
}

bool DesktopLayoutPolicy::uses_compact_hud() const
{
    return active();
}

bool DesktopLayoutPolicy::uses_overlay_sidebar() const
{
    return active();
}

bool DesktopLayoutPolicy::uses_compact_stats() const
{
    return active();
}

bool DesktopLayoutPolicy::uses_touch_tabs() const
{
    return active();
}

bool DesktopLayoutPolicy::uses_legacy_tabbed_sidebar() const
{
    return true;
}

bool DesktopLayoutPolicy::uses_overlay_messages() const
{
    return active();
}

bool DesktopLayoutPolicy::uses_top_hud() const
{
    return false;
}

bool DesktopLayoutPolicy::uses_bottom_popups() const
{
    return false;
}

// -------------------------------------------------------------------
// AndroidPortraitLayoutPolicy — portrait-aware layout for Android.
// The Activity supplies the window orientation independently of the
// Surface aspect ratio, which can change when a keyboard is docked.
// -------------------------------------------------------------------

AndroidPortraitLayoutPolicy::AndroidPortraitLayoutPolicy()
    : m_window_width(0), m_window_height(0), m_stat_cw(0), m_msg_cw(0),
      m_override(maybe_bool::maybe)
{
}

void AndroidPortraitLayoutPolicy::update(int window_width, int window_height,
                                         int stat_cw, int msg_cw,
                                         maybe_bool override_mode)
{
    m_window_width = window_width;
    m_window_height = window_height;
    m_stat_cw = stat_cw;
    m_msg_cw = msg_cw;
    m_override = override_mode;
}

bool AndroidPortraitLayoutPolicy::is_portrait() const
{
    if (m_override != maybe_bool::maybe)
        return bool(m_override);
    // On Android, treat all small/narrow windows as portrait.
    // The initial m_windowsz is (1024,768) which is not truly portrait
    // but will be overwritten by the actual screen dimensions once
    // the window resize event fires. Return true for any window with
    // width < 1280px (all phones) or portrait aspect ratio.
    return m_window_width <= 0 || m_window_height <= 0
        || m_window_width < 1280
        || m_window_height >= m_window_width;
}

#ifdef __ANDROID__
void LayoutPolicy::update_landscape_hud(int width, int height, bool fits)
{
    const float scale = jni_get_display_density() / Options.game_scale;
    // With no virtual panels the status column has the entire safe
    // height. Its renderer checks the actual number of rows and columns.
    const bool full_height = android_layout_env().control_mode == AndroidLayoutEnv::NONE;
    m_wide_landscape = fits && (full_height || (width >= 760 * scale && height >= 540 * scale));
}

LayoutPolicy::Hud AndroidPortraitLayoutPolicy::hud() const
{
    return android_layout_env().window_landscape ? Hud::AndroidSide
                                                  : Hud::AndroidStacked;
}
#endif

bool AndroidPortraitLayoutPolicy::uses_compact_hud() const
{
    if (m_override != maybe_bool::maybe)
        return bool(m_override);
    // Android uses the touch-first top HUD in both orientations. Falling back
    // to desktop formatting on a wide landscape surface also selects the
    // legacy sidebar layout, leaving no usable dungeon viewport.
    return true;
}

bool AndroidPortraitLayoutPolicy::uses_overlay_sidebar() const
{
    return true;
}

bool AndroidPortraitLayoutPolicy::uses_compact_stats() const
{
    return true;
}

bool AndroidPortraitLayoutPolicy::uses_touch_tabs() const
{
    return true;
}

bool AndroidPortraitLayoutPolicy::uses_legacy_tabbed_sidebar() const
{
    return false;
}

bool AndroidPortraitLayoutPolicy::uses_overlay_messages() const
{
#ifdef __ANDROID__
    return !uses_wide_landscape_hud();
#else
    return true;
#endif
}

bool AndroidPortraitLayoutPolicy::uses_top_hud() const
{
    if (m_override != maybe_bool::maybe)
        return bool(m_override);
    // Android's touch layout has no usable legacy sidebar: in landscape that
    // path can consume the dungeon viewport without drawing the map. Keep the
    // compact HUD above the dungeon in both orientations.
    return true;
}

bool AndroidPortraitLayoutPolicy::uses_bottom_popups() const
{
    // The software keyboard and its context action row are pinned to the
    // bottom of the window, and the SDL surface is cropped to sit above them.
    // Anchoring popups to that shared edge keeps a menu and the buttons that
    // confirm it within the same thumb reach.
    return true;
}

// -------------------------------------------------------------------
// Factory — platform-aware policy creation
// -------------------------------------------------------------------

unique_ptr<LayoutPolicy> make_layout_policy()
{
#ifdef __ANDROID__
    return make_unique<AndroidPortraitLayoutPolicy>();
#else
    return make_unique<DesktopLayoutPolicy>();
#endif
}

#endif // USE_TILE_LOCAL
