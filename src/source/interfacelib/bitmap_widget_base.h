#pragma once
#ifndef __BITMAP_WIDGET_BASE_H__
#define __BITMAP_WIDGET_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_widget.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

union real_rectangle2d;

class c_bitmap_widget_base :
    public c_cui_widget
{
public:
    enum e_horizontal_alignment
    {
        _horizontal_alignment_left = 0,
        _horizontal_alignment_center,
        _horizontal_alignment_right,
        k_horizontal_alignment_count
    };

    enum e_vertical_alignment
    {
        _vertical_alignment_top = 0,
        _vertical_alignment_center,
        _vertical_alignment_bottom,
        k_vertical_alignment_count
    };

    c_bitmap_widget_base(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table,
        unsigned long flags);
    c_bitmap_widget_base(c_bitmap_widget_base const & other);

    bool get_scale_to_bounds(void) const;
    void set_scale_to_bounds(bool scale_to_bounds);
    bool get_preserve_aspect_ratio(void) const;
    void set_preserve_aspect_ratio(bool preserve_aspect_ratio);
    bool get_adjust_for_display_scaling(void) const;
    void set_adjust_for_display_scaling(bool adjust_for_display_scaling);
    c_enum<e_horizontal_alignment, char, _horizontal_alignment_left, k_horizontal_alignment_count, s_default_enum_string_resolver> get_horizontal_alignment(void) const;
    void set_horizontal_alignment(c_enum<e_horizontal_alignment, char, _horizontal_alignment_left, k_horizontal_alignment_count, s_default_enum_string_resolver> horizontal_alignment);
    c_enum<e_vertical_alignment, char, _vertical_alignment_top, k_vertical_alignment_count, s_default_enum_string_resolver> get_vertical_alignment(void) const;
    void set_vertical_alignment(c_enum<e_vertical_alignment, char, _vertical_alignment_top, k_vertical_alignment_count, s_default_enum_string_resolver> vertical_alignment);

protected:
    float get_adjustment_scale(void) const;
    void adjust_scale_and_aspect(float natural_width, float natural_height, real_rectangle2d * bounds) const;

    c_enum<e_horizontal_alignment, char, _horizontal_alignment_left, k_horizontal_alignment_count, s_default_enum_string_resolver> m_horizontal_alignment;
    c_enum<e_vertical_alignment, char, _vertical_alignment_top, k_vertical_alignment_count, s_default_enum_string_resolver> m_vertical_alignment;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_bitmap_widget_base::c_bitmap_widget_base(c_bitmap_widget_base const & other) :
    c_cui_widget(other),
    m_horizontal_alignment(other.m_horizontal_alignment),
    m_vertical_alignment(other.m_vertical_alignment)
{
}

#endif // __BITMAP_WIDGET_BASE_H__

