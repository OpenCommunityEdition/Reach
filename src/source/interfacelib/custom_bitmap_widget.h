#pragma once
#ifndef __CUSTOM_BITMAP_WIDGET_H__
#define __CUSTOM_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count> class c_static_string;
union real_rectangle2d;

class c_bitmap_widget_base :
    public c_cui_widget
{
public:
    c_bitmap_widget_base(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_bitmap_widget_base(c_bitmap_widget_base const & other);
    virtual ~c_bitmap_widget_base(void);

protected:
    float get_adjustment_scale(void) const;
    void adjust_scale_and_aspect(float natural_width, float natural_height, real_rectangle2d * bounds) const;

    unsigned char m_bitmap_base_data[0x04];
};

class c_custom_bitmap_widget :
    public c_bitmap_widget_base
{
public:
    c_custom_bitmap_widget(c_custom_bitmap_widget const & other);
    virtual ~c_custom_bitmap_widget(void);

    void set_bitmap(c_custom_bitmap_ptr const & bitmap);
    c_custom_bitmap_ptr const & get_bitmap(void) const;
    bool is_valid(void) const;
    float get_old_crossfade_opacity(void) const;
    void set_old_crossfade_opacity(float opacity);
    float get_current_crossfade_opacity(void) const;
    void set_current_crossfade_opacity(float opacity);
    long get_width_override(void) const;
    void set_width_override(long width);
    long get_height_override(void) const;
    void set_height_override(long height);

protected:
    c_custom_bitmap_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_custom_bitmap_key get_key(s_file_reference const & file_reference) const;
    c_custom_bitmap_key get_key(s_content_item_platform_handle const & content_handle) const;
    c_custom_bitmap_key get_key(unsigned __int64 file_id);
    c_custom_bitmap_key get_key(s_static_string<256> const & url);
    c_custom_bitmap_key get_key(c_static_string<256> const & url);

    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

    c_custom_bitmap_ptr m_old_bitmap;
    c_custom_bitmap_ptr m_current_bitmap;
    c_cui_animated_value<float> m_old_crossfade_opacity;
    c_cui_animated_value<float> m_current_crossfade_opacity;
    long m_width_override;
    long m_height_override;

private:
    void adjust_key_size(c_custom_bitmap_key & key) const;
    void render_bitmap(c_cui_render_context * render_context, c_custom_bitmap_ptr const & bitmap, float opacity) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_BITMAP_WIDGET_H__
