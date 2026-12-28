#pragma once
#ifndef __WRAPPING_BITMAP_WIDGET_H__
#define __WRAPPING_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\components\bitmap_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_wrapping_bitmap_widget :
    public c_bitmap_widget
{
public:
    c_wrapping_bitmap_widget(void);
    c_wrapping_bitmap_widget(c_wrapping_bitmap_widget const & other);

    float get_uv_left(void) const;
    void set_uv_left(float uv_left);
    float get_uv_top(void) const;
    void set_uv_top(float uv_top);
    float get_uv_right(void) const;
    void set_uv_right(float uv_right);
    float get_uv_bottom(void) const;
    void set_uv_bottom(float uv_bottom);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

private:
    void get_tex_coords(real_rectangle2d * out_tex_coords) const;

    c_cui_animated_value<float> m_uv_left;   // +0xF0
    c_cui_animated_value<float> m_uv_top;    // +0xF8
    c_cui_animated_value<float> m_uv_right;  // +0x100
    c_cui_animated_value<float> m_uv_bottom; // +0x108
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WRAPPING_BITMAP_WIDGET_H__

