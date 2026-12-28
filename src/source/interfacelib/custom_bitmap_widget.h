#pragma once
#ifndef __CUSTOM_BITMAP_WIDGET_H__
#define __CUSTOM_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count> class c_static_string;

class c_bitmap_widget_base :
    public c_cui_widget
{
public:
    c_bitmap_widget_base(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_bitmap_widget_base(c_bitmap_widget_base const & other);
    virtual ~c_bitmap_widget_base(void);

protected:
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

protected:
    c_custom_bitmap_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_custom_bitmap_key get_key(c_static_string<256> const & url);

    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

    c_custom_bitmap_ptr m_old_bitmap;
    c_custom_bitmap_ptr m_current_bitmap;
    c_cui_animated_value<float> m_old_crossfade_opacity;
    c_cui_animated_value<float> m_current_crossfade_opacity;
    long m_width_override;
    long m_height_override;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_BITMAP_WIDGET_H__
