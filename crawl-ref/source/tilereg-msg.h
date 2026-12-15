#ifdef USE_TILE_LOCAL
#pragma once

#include "tilereg-text.h"

class formatted_string;

class MessageRegion : public TextRegion
{
public:
    MessageRegion(FontWrapper *font_arg);

    void set_overlay(bool is_overlay, const VColour &col);

    virtual int handle_mouse(wm_mouse_event &event) override;
    virtual void render() override;
    virtual bool update_tip_text(string &tip) override;

    string &alt_text() { return m_alt_text; }
#ifdef __ANDROID__
    bool history_button_bounds(coord_def &start, coord_def &end,
                               formatted_string &label) const;
#endif
protected:
#ifndef __ANDROID__
    bool history_button_bounds(coord_def &start, coord_def &end,
                               formatted_string &label) const;
#endif
    string m_alt_text;
    bool m_overlay;
    VColour m_overlay_col;
};

#endif
