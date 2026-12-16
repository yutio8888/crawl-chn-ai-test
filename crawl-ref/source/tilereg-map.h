#ifdef USE_TILE_LOCAL
#pragma once

#include <array>

#include "map-feature.h"
#include "tilebuf.h"
#include "tilereg.h"

class MapRegion : public Region
{
public:
    MapRegion(int pixsz);

    virtual void render() override;
    virtual void clear() override;
    virtual int handle_mouse(wm_mouse_event &event) override;
    virtual bool update_tip_text(string &tip) override;

    void init_colours();
    void set(const coord_def &gc, map_feature f);
    void set_window(const coord_def &start, const coord_def &end);
    void update_bounds();
#ifdef __ANDROID__
    void set_android_overlay(bool overlay);
    void set_android_bounds(int _sx, int _sy, int _wx, int _wy, int pixsz);
    void set_android_focus(const coord_def &focus);
#endif

protected:
    virtual void on_resize() override;
    void recenter();
    void pack_buffers();

    VColour m_colours[MF_MAX];
    int m_min_gx, m_max_gx, m_min_gy, m_max_gy;
    coord_def m_win_start;
    coord_def m_win_end;
    array<unsigned char, GXM*GYM> m_buf;

    ShapeBuffer m_buf_map;
    LineBuffer m_buf_lines;
    bool m_dirty;
#ifdef __ANDROID__
    bool m_android_overlay = false;
    coord_def m_android_focus = coord_def(-1, -1);
#endif
};

#endif
