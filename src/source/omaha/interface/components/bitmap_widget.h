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
    bool set_bitmap_reference(s_tag_reference const * bitmap_reference);
    long get_sequence_index(void) const;
    long get_sprite_frame(void) const;
    void set_sequence_index(long sequence_index);
    void set_sprite_frame(long sprite_frame);
    bool get_flip_x(void) const;
    void set_flip_x(bool flip_x);
    bool get_flip_y(void) const;
    void set_flip_y(bool flip_y);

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

inline void c_bitmap_widget::get_bitmap_reference(s_tag_reference * out_bitmap_reference) const
{
    assert_decomp(out_bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/bitmap_widget.h", 63);
    *out_bitmap_reference = m_bitmap_reference;
}

#endif // __BITMAP_WIDGET_H__

