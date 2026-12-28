#ifndef __BITMAP_WIDGET_H__
#define __BITMAP_WIDGET_H__
#pragma once

/* ---------- headers */

#include "interfacelib\bitmap_widget_base.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitmap_widget :
    public c_bitmap_widget_base
{
public:
    c_bitmap_widget(void);
    c_bitmap_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_bitmap_widget(c_bitmap_widget const & other);

    void get_bitmap_reference(s_tag_reference * out_reference) const;
    long get_sequence_index(void) const;
    long get_sprite_frame(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;
    void render_bitmap(c_cui_render_context * render_context, real_rectangle2d const * texture_coordinates) const;

    s_tag_reference m_bitmap_reference;
    c_cui_animated_value<long> m_sequence_index;
    c_cui_animated_value<long> m_sprite_frame;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BITMAP_WIDGET_H__

