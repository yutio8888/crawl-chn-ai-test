#ifdef USE_TILE_LOCAL
#pragma once

#include <vector>

#include "tilereg-grid.h"

using std::vector;

struct monster_info;
class MonsterRegion : public GridRegion
{
public:
    MonsterRegion(const TileRegionInit &init);

    virtual void update() override;
#ifdef __ANDROID__
    virtual void clear() override;
#endif
    virtual int handle_mouse(wm_mouse_event &event) override;
    virtual bool update_tip_text(string &tip) override;
    virtual bool update_tab_tip_text(string &tip, bool active) override;
    virtual bool update_alt_text(string &alt) override;

    virtual const string name() const override { return "Monsters"; }
#ifdef __ANDROID__
    size_t num_monsters() const { return m_mon_info.size(); }
    void set_visible_only(bool visible_only) { m_visible_only = visible_only; }
#endif

protected:
    const monster_info* get_monster(unsigned int idx) const;

    virtual void pack_buffers() override;
    virtual void draw_tag() override;
    virtual void activate() override;

    vector<monster_info> m_mon_info;
#ifdef __ANDROID__
    bool m_visible_only = false;
#endif
};

#endif
