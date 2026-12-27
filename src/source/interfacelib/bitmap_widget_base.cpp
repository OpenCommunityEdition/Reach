/* ---------- headers */

#include "interfacelib\bitmap_widget_base.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_bitmap_widget_base_type_name = 0x00100013,
    k_bitmap_widget_base_type_category = 10,

    k_bitmap_widget_base_flag_scale_to_bounds = 7,
    k_bitmap_widget_base_flag_preserve_aspect_ratio = 8,
    k_bitmap_widget_base_flag_adjust_for_display_scaling = 9,

    k_bitmap_widget_base_property_scale_to_bounds = 0x000E0562,
    k_bitmap_widget_base_property_preserve_aspect_ratio = 0x000E050B,
    k_bitmap_widget_base_property_adjust_for_display_scaling = 0x000E000D,
    k_bitmap_widget_base_property_horizontal_alignment = 0x000E02D7,
    k_bitmap_widget_base_property_vertical_alignment = 0x000E0683,
};

static c_cui_long_property_enum_table::s_entry const k_horizontal_alignment_enum_table_entries[] =
{
    { c_bitmap_widget_base::_horizontal_alignment_left, -1 },
    { c_bitmap_widget_base::_horizontal_alignment_center, -1 },
    { c_bitmap_widget_base::_horizontal_alignment_right, -1 },
};

static c_cui_long_property_enum_table::s_entry const k_vertical_alignment_enum_table_entries[] =
{
    { c_bitmap_widget_base::_vertical_alignment_top, -1 },
    { c_bitmap_widget_base::_vertical_alignment_center, -1 },
    { c_bitmap_widget_base::_vertical_alignment_bottom, -1 },
};

/* ---------- definitions */

/* ---------- prototypes */

float cui_render_get_horizontal_scale(bool adjust_for_display_scaling);
real_rectangle2d * offset_real_rectangle2d(real_rectangle2d * rectangle, float dx, float dy);

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_bitmap_widget_base>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_widget>::get()),
    k_bitmap_widget_base_type_name,
    k_bitmap_widget_base_type_category,
    0,
    0,
    0,
};

static c_cui_long_property_enum_table g_horizontal_alignment_enum_table(
    k_horizontal_alignment_enum_table_entries,
    3);

static c_cui_long_property_enum_table g_vertical_alignment_enum_table(
    k_vertical_alignment_enum_table_entries,
    3);

static s_cui_object_property_table_entry g_bitmap_widget_base_properties[] =
{
    {
        {
            k_bitmap_widget_base_property_scale_to_bounds,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::get_scale_to_bounds>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::set_scale_to_bounds>,
    },
    {
        {
            k_bitmap_widget_base_property_preserve_aspect_ratio,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::get_preserve_aspect_ratio>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::set_preserve_aspect_ratio>,
    },
    {
        {
            k_bitmap_widget_base_property_adjust_for_display_scaling,
            _cui_property_type_bool,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::get_adjust_for_display_scaling>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget_base,
            bool,
            &c_bitmap_widget_base::set_adjust_for_display_scaling>,
    },
    {
        {
            k_bitmap_widget_base_property_horizontal_alignment,
            _cui_property_type_long,
            3,
            &g_horizontal_alignment_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget_base,
            c_enum<
                c_bitmap_widget_base::e_horizontal_alignment,
                char,
                c_bitmap_widget_base::_horizontal_alignment_left,
                c_bitmap_widget_base::k_horizontal_alignment_count,
                s_default_enum_string_resolver>,
            &c_bitmap_widget_base::get_horizontal_alignment>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget_base,
            c_enum<
                c_bitmap_widget_base::e_horizontal_alignment,
                char,
                c_bitmap_widget_base::_horizontal_alignment_left,
                c_bitmap_widget_base::k_horizontal_alignment_count,
                s_default_enum_string_resolver>,
            &c_bitmap_widget_base::set_horizontal_alignment>,
    },
    {
        {
            k_bitmap_widget_base_property_vertical_alignment,
            _cui_property_type_long,
            3,
            &g_vertical_alignment_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget_base,
            c_enum<
                c_bitmap_widget_base::e_vertical_alignment,
                char,
                c_bitmap_widget_base::_vertical_alignment_top,
                c_bitmap_widget_base::k_vertical_alignment_count,
                s_default_enum_string_resolver>,
            &c_bitmap_widget_base::get_vertical_alignment>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget_base,
            c_enum<
                c_bitmap_widget_base::e_vertical_alignment,
                char,
                c_bitmap_widget_base::_vertical_alignment_top,
                c_bitmap_widget_base::k_vertical_alignment_count,
                s_default_enum_string_resolver>,
            &c_bitmap_widget_base::set_vertical_alignment>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_bitmap_widget_base>::g_instance(
    c_cui_class_property_table<c_cui_widget>::get_instance(),
    g_bitmap_widget_base_properties,
    5);

/* ---------- public code */

c_bitmap_widget_base::c_bitmap_widget_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_widget(description, property_table, flags),
    m_horizontal_alignment(_horizontal_alignment_left),
    m_vertical_alignment(_vertical_alignment_top)
{
}

bool c_bitmap_widget_base::get_scale_to_bounds(void) const
{
    return test_flag(k_bitmap_widget_base_flag_scale_to_bounds);
}

void c_bitmap_widget_base::set_scale_to_bounds(bool scale_to_bounds)
{
    set_flag(k_bitmap_widget_base_flag_scale_to_bounds, scale_to_bounds);
}

bool c_bitmap_widget_base::get_preserve_aspect_ratio(void) const
{
    return test_flag(k_bitmap_widget_base_flag_preserve_aspect_ratio);
}

void c_bitmap_widget_base::set_preserve_aspect_ratio(bool preserve_aspect_ratio)
{
    set_flag(k_bitmap_widget_base_flag_preserve_aspect_ratio, preserve_aspect_ratio);
}

bool c_bitmap_widget_base::get_adjust_for_display_scaling(void) const
{
    return test_flag(k_bitmap_widget_base_flag_adjust_for_display_scaling);
}

void c_bitmap_widget_base::set_adjust_for_display_scaling(bool adjust_for_display_scaling)
{
    set_flag(k_bitmap_widget_base_flag_adjust_for_display_scaling, adjust_for_display_scaling);
}

c_enum<
    c_bitmap_widget_base::e_horizontal_alignment,
    char,
    c_bitmap_widget_base::_horizontal_alignment_left,
    c_bitmap_widget_base::k_horizontal_alignment_count,
    s_default_enum_string_resolver>
c_bitmap_widget_base::get_horizontal_alignment(void) const
{
    return m_horizontal_alignment;
}

void c_bitmap_widget_base::set_horizontal_alignment(
    c_enum<
        c_bitmap_widget_base::e_horizontal_alignment,
        char,
        c_bitmap_widget_base::_horizontal_alignment_left,
        c_bitmap_widget_base::k_horizontal_alignment_count,
        s_default_enum_string_resolver> horizontal_alignment)
{
    m_horizontal_alignment = horizontal_alignment;
}

c_enum<
    c_bitmap_widget_base::e_vertical_alignment,
    char,
    c_bitmap_widget_base::_vertical_alignment_top,
    c_bitmap_widget_base::k_vertical_alignment_count,
    s_default_enum_string_resolver>
c_bitmap_widget_base::get_vertical_alignment(void) const
{
    return m_vertical_alignment;
}

void c_bitmap_widget_base::set_vertical_alignment(
    c_enum<
        c_bitmap_widget_base::e_vertical_alignment,
        char,
        c_bitmap_widget_base::_vertical_alignment_top,
        c_bitmap_widget_base::k_vertical_alignment_count,
        s_default_enum_string_resolver> vertical_alignment)
{
    m_vertical_alignment = vertical_alignment;
}

/* ---------- private code */

float c_bitmap_widget_base::get_adjustment_scale(void) const
{
    return cui_render_get_horizontal_scale(get_adjust_for_display_scaling());
}

void c_bitmap_widget_base::adjust_scale_and_aspect(
    float natural_width,
    float natural_height,
    real_rectangle2d * bounds) const
{
    float scale = get_adjustment_scale();
    float width = get_width();
    float height = get_height();

    bounds->x0 = 0.0f;
    bounds->y0 = 0.0f;

    if (get_scale_to_bounds())
    {
        if (get_preserve_aspect_ratio() && height != 0.0f && natural_width != 0.0f && natural_height != 0.0f)
        {
            float display_width = width * scale;
            float display_aspect = display_width / height;
            float bitmap_aspect = natural_width / natural_height;

            if (display_aspect > bitmap_aspect)
            {
                bounds->y1 = height;
                bounds->x1 = (height / natural_height) * natural_width;
            }
            else if (display_aspect < bitmap_aspect)
            {
                bounds->x1 = display_width;
                bounds->y1 = (display_width / natural_width) * natural_height;
            }
            else
            {
                bounds->x1 = display_width;
                bounds->y1 = height;
            }

            bounds->x1 = bounds->x1 / scale;
        }
        else
        {
            bounds->x1 = width;
            bounds->y1 = height;
        }
    }
    else
    {
        bounds->x1 = natural_width / scale;
        bounds->y1 = natural_height;
    }

    float dx = 0.0f;
    float dy = 0.0f;

    switch (m_horizontal_alignment)
    {
    case _horizontal_alignment_center:
        dx = (width - (bounds->x1 - bounds->x0)) / 2.0f;
        break;
    case _horizontal_alignment_right:
        dx = width - (bounds->x1 - bounds->x0);
        break;
    }

    switch (m_vertical_alignment)
    {
    case _vertical_alignment_center:
        dy = (height - (bounds->y1 - bounds->y0)) / 2.0f;
        break;
    case _vertical_alignment_bottom:
        dy = height - (bounds->y1 - bounds->y0);
        break;
    }

    offset_real_rectangle2d(bounds, dx, dy);
}
