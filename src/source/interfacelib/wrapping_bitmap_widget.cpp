/* ---------- headers */

#include "interfacelib\wrapping_bitmap_widget.h"

#include "omaha\interface\cui\animation\cui_animation_manager.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_wrapping_bitmap_widget_type_name = 0x0010016E,
    k_wrapping_bitmap_widget_type_category = 10,

    k_wrapping_bitmap_widget_property_uv_left = 0x000E0671,
    k_wrapping_bitmap_widget_property_uv_top = 0x000E0672,
    k_wrapping_bitmap_widget_property_uv_right = 0x000E0673,
    k_wrapping_bitmap_widget_property_uv_bottom = 0x000E0674,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_wrapping_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_bitmap_widget>::get()),
    k_wrapping_bitmap_widget_type_name,
    k_wrapping_bitmap_widget_type_category,
    cui_component_create<c_wrapping_bitmap_widget>,
    cui_component_clone<c_wrapping_bitmap_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_wrapping_bitmap_widget_properties[] =
{
    {
        {
            k_wrapping_bitmap_widget_property_uv_left,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::get_uv_left>,
        cui_set_scalar_property_by_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::set_uv_left>,
    },
    {
        {
            k_wrapping_bitmap_widget_property_uv_top,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::get_uv_top>,
        cui_set_scalar_property_by_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::set_uv_top>,
    },
    {
        {
            k_wrapping_bitmap_widget_property_uv_right,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::get_uv_right>,
        cui_set_scalar_property_by_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::set_uv_right>,
    },
    {
        {
            k_wrapping_bitmap_widget_property_uv_bottom,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::get_uv_bottom>,
        cui_set_scalar_property_by_value<
            c_wrapping_bitmap_widget,
            float,
            &c_wrapping_bitmap_widget::set_uv_bottom>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_wrapping_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_bitmap_widget>::get_instance(),
    g_wrapping_bitmap_widget_properties,
    4);

/* ---------- public code */

c_wrapping_bitmap_widget::c_wrapping_bitmap_widget(void) :
    c_bitmap_widget(
        c_cui_class_component_description<c_wrapping_bitmap_widget>::get(),
        c_cui_class_property_table<c_wrapping_bitmap_widget>::get_instance(),
        0),
    m_uv_left(0.0f),
    m_uv_top(0.0f),
    m_uv_right(1.0f, 0.0f),
    m_uv_bottom(1.0f, 0.0f)
{
}

c_wrapping_bitmap_widget::c_wrapping_bitmap_widget(c_wrapping_bitmap_widget const & other) :
    c_bitmap_widget(other),
    m_uv_left(other.m_uv_left),
    m_uv_top(other.m_uv_top),
    m_uv_right(other.m_uv_right),
    m_uv_bottom(other.m_uv_bottom)
{
}

float c_wrapping_bitmap_widget::get_uv_left(void) const
{
    return m_uv_left.get_additive();
}

void c_wrapping_bitmap_widget::set_uv_left(float uv_left)
{
    m_uv_left.set(uv_left);
}

float c_wrapping_bitmap_widget::get_uv_top(void) const
{
    return m_uv_top.get_additive();
}

void c_wrapping_bitmap_widget::set_uv_top(float uv_top)
{
    m_uv_top.set(uv_top);
}

float c_wrapping_bitmap_widget::get_uv_right(void) const
{
    return m_uv_right.get_additive();
}

void c_wrapping_bitmap_widget::set_uv_right(float uv_right)
{
    m_uv_right.set(uv_right);
}

float c_wrapping_bitmap_widget::get_uv_bottom(void) const
{
    return m_uv_bottom.get_additive();
}

void c_wrapping_bitmap_widget::set_uv_bottom(float uv_bottom)
{
    m_uv_bottom.set(uv_bottom);
}

/* ---------- private code */

void c_wrapping_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    c_bitmap_widget::do_update(update_context);

    c_cui_animation_manager * animation_manager = get_animation_manager();
    if (animation_manager->any_active())
    {
        c_cui_property_animator uv_left_animator(
            k_wrapping_bitmap_widget_property_uv_left,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_uv_left.get_absolute());
        c_cui_property_animator uv_top_animator(
            k_wrapping_bitmap_widget_property_uv_top,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_uv_top.get_absolute());
        c_cui_property_animator uv_right_animator(
            k_wrapping_bitmap_widget_property_uv_right,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_uv_right.get_absolute());
        c_cui_property_animator uv_bottom_animator(
            k_wrapping_bitmap_widget_property_uv_bottom,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_uv_bottom.get_absolute());

        c_cui_property_animator * property_animators[] =
        {
            &uv_left_animator,
            &uv_top_animator,
            &uv_right_animator,
            &uv_bottom_animator,
        };
        animation_manager->animate(update_context->get_milliseconds(), property_animators, 4);

        uv_left_animator.get(&m_uv_left);
        uv_top_animator.get(&m_uv_top);
        uv_right_animator.get(&m_uv_right);
        uv_bottom_animator.get(&m_uv_bottom);
    }
}

void c_wrapping_bitmap_widget::do_render(c_cui_render_context * render_context) const
{
    real_rectangle2d tex_coords;
    get_tex_coords(&tex_coords);
    render_bitmap(render_context, &tex_coords);
}

void c_wrapping_bitmap_widget::get_tex_coords(real_rectangle2d * out_tex_coords) const
{
    out_tex_coords->x0 = get_uv_left();
    out_tex_coords->y0 = get_uv_top();
    out_tex_coords->x1 = get_uv_right();
    out_tex_coords->y1 = get_uv_bottom();
}
