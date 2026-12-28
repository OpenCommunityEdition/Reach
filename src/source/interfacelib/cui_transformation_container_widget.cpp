/* ---------- headers */

#include "interfacelib\cui_transformation_container_widget.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\animation\cui_animation_manager.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\math\matrix_math.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

enum
{
    k_cui_component_type_transformation_container_widget = 0x00100166,
    k_cui_component_type_flags_transformation_container_widget = 0x0000001E,
    k_cui_property_pivot_x = 0x000E0480,
    k_cui_property_pivot_y = 0x000E0481,
    k_cui_property_pivot_z = 0x000E0482,
    k_cui_property_angle_x_degrees = 0x000E001E,
    k_cui_property_angle_y_degrees = 0x000E001F,
    k_cui_property_angle_z_degrees = 0x000E0020,
    k_cui_property_depth = 0x000E01DA,
    k_cui_property_resolve_texture = 0x000E053F,
    k_cui_property_orthographic = 0x000E0476,
    k_cui_property_blur_background = 0x000E004E,
    k_cui_property_horizontal_blur_size = 0x000E059E,
    k_cui_property_vertical_blur_size = 0x000E059F,
    k_cui_property_flags_default = 0x3,
    k_cui_property_flags_animatable = 0xB,
    k_cui_explicit_shader_resolve_texture = 132,
};

enum e_cui_transformation_container_widget_flags
{
    _cui_transformation_container_widget_flag_resolve_texture = 8,
    _cui_transformation_container_widget_flag_orthographic = 9,
    _cui_transformation_container_widget_flag_blur_background = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
    c_cui_class_component_description<c_cui_transformation_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_cui_component_type_transformation_container_widget,
    k_cui_component_type_flags_transformation_container_widget,
    &cui_component_create<c_cui_transformation_container_widget>,
    &cui_component_clone<c_cui_transformation_container_widget>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_transformation_container_widget_properties[] =
{
    {
        { k_cui_property_pivot_x, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_pivot_x>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_pivot_x>,
    },
    {
        { k_cui_property_pivot_y, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_pivot_y>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_pivot_y>,
    },
    {
        { k_cui_property_pivot_z, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_pivot_z>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_pivot_z>,
    },
    {
        { k_cui_property_angle_x_degrees, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_angle_x_degrees>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_angle_x_degrees>,
    },
    {
        { k_cui_property_angle_y_degrees, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_angle_y_degrees>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_angle_y_degrees>,
    },
    {
        { k_cui_property_angle_z_degrees, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_angle_z_degrees>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_angle_z_degrees>,
    },
    {
        { k_cui_property_depth, _cui_property_type_real, k_cui_property_flags_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_depth>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_depth>,
    },
    {
        { k_cui_property_resolve_texture, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::get_resolve_texture>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::set_resolve_texture>,
    },
    {
        { k_cui_property_orthographic, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::is_orthographic>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::set_orthographic>,
    },
    {
        { k_cui_property_blur_background, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::get_blur_background>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, bool, &c_cui_transformation_container_widget::set_blur_background>,
    },
    {
        { k_cui_property_horizontal_blur_size, _cui_property_type_real, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_horizontal_blur_size>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_horizontal_blur_size>,
    },
    {
        { k_cui_property_vertical_blur_size, _cui_property_type_real, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::get_vertical_blur_size>,
        cui_set_scalar_property_by_value<c_cui_transformation_container_widget, float, &c_cui_transformation_container_widget::set_vertical_blur_size>,
    },
};

c_cui_object_property_table
    c_cui_class_property_table<c_cui_transformation_container_widget>::g_instance(
        c_cui_class_property_table<c_cui_container_widget>::get_instance(),
        g_transformation_container_widget_properties,
        NUMBEROF(g_transformation_container_widget_properties));

/* ---------- public code */

c_cui_transformation_container_widget::c_cui_transformation_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_cui_transformation_container_widget>::get(),
        c_cui_class_property_table<c_cui_transformation_container_widget>::get_instance()),
    m_pivot_x(),
    m_pivot_y(),
    m_pivot_z(),
    m_angle_x_degrees(),
    m_angle_y_degrees(),
    m_angle_z_degrees(),
    m_depth(),
    m_horizontal_blur_size(10.124f, 0.0f),
    m_vertical_blur_size(10.124f, 0.0f)
{
}

c_cui_transformation_container_widget::c_cui_transformation_container_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_container_widget(description, property_table),
    m_pivot_x(),
    m_pivot_y(),
    m_pivot_z(),
    m_angle_x_degrees(),
    m_angle_y_degrees(),
    m_angle_z_degrees(),
    m_depth(),
    m_horizontal_blur_size(10.124f, 0.0f),
    m_vertical_blur_size(10.124f, 0.0f)
{
}

c_cui_transformation_container_widget::c_cui_transformation_container_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_container_widget(description, property_table, flags),
    m_pivot_x(),
    m_pivot_y(),
    m_pivot_z(),
    m_angle_x_degrees(),
    m_angle_y_degrees(),
    m_angle_z_degrees(),
    m_depth(),
    m_horizontal_blur_size(10.124f, 0.0f),
    m_vertical_blur_size(10.124f, 0.0f)
{
}

c_cui_transformation_container_widget::c_cui_transformation_container_widget(
    c_cui_transformation_container_widget const & other) :
    c_cui_container_widget(other),
    m_matrix(other.m_matrix),
    m_pivot_x(other.m_pivot_x),
    m_pivot_y(other.m_pivot_y),
    m_pivot_z(other.m_pivot_z),
    m_angle_x_degrees(other.m_angle_x_degrees),
    m_angle_y_degrees(other.m_angle_y_degrees),
    m_angle_z_degrees(other.m_angle_z_degrees),
    m_depth(other.m_depth),
    m_horizontal_blur_size(other.m_horizontal_blur_size),
    m_vertical_blur_size(other.m_vertical_blur_size)
{
}

float c_cui_transformation_container_widget::get_pivot_x(void) const
{
    return m_pivot_x.get_additive();
}

void c_cui_transformation_container_widget::set_pivot_x(float pivot_x)
{
    m_pivot_x.set(pivot_x);
}

float c_cui_transformation_container_widget::get_pivot_y(void) const
{
    return m_pivot_y.get_additive();
}

void c_cui_transformation_container_widget::set_pivot_y(float pivot_y)
{
    m_pivot_y.set(pivot_y);
}

float c_cui_transformation_container_widget::get_pivot_z(void) const
{
    return m_pivot_z.get_additive();
}

void c_cui_transformation_container_widget::set_pivot_z(float pivot_z)
{
    m_pivot_z.set(pivot_z);
}

float c_cui_transformation_container_widget::get_angle_x_degrees(void) const
{
    return m_angle_x_degrees.get_additive();
}

void c_cui_transformation_container_widget::set_angle_x_degrees(float angle_x_degrees)
{
    m_angle_x_degrees.set(angle_x_degrees);
}

float c_cui_transformation_container_widget::get_angle_y_degrees(void) const
{
    return m_angle_y_degrees.get_additive();
}

void c_cui_transformation_container_widget::set_angle_y_degrees(float angle_y_degrees)
{
    m_angle_y_degrees.set(angle_y_degrees);
}

float c_cui_transformation_container_widget::get_angle_z_degrees(void) const
{
    return m_angle_z_degrees.get_additive();
}

void c_cui_transformation_container_widget::set_angle_z_degrees(float angle_z_degrees)
{
    m_angle_z_degrees.set(angle_z_degrees);
}

float c_cui_transformation_container_widget::get_depth(void) const
{
    return m_depth.get_additive();
}

void c_cui_transformation_container_widget::set_depth(float depth)
{
    m_depth.set(depth);
}

bool c_cui_transformation_container_widget::get_resolve_texture(void) const
{
    return test_flag(_cui_transformation_container_widget_flag_resolve_texture);
}

void c_cui_transformation_container_widget::set_resolve_texture(bool resolve_texture)
{
    set_flag(_cui_transformation_container_widget_flag_resolve_texture, resolve_texture);
}

bool c_cui_transformation_container_widget::is_orthographic(void) const
{
    return test_flag(_cui_transformation_container_widget_flag_orthographic);
}

void c_cui_transformation_container_widget::set_orthographic(bool orthographic)
{
    set_flag(_cui_transformation_container_widget_flag_orthographic, orthographic);
}

bool c_cui_transformation_container_widget::get_blur_background(void) const
{
    return test_flag(_cui_transformation_container_widget_flag_blur_background);
}

void c_cui_transformation_container_widget::set_blur_background(bool blur_background)
{
    set_flag(_cui_transformation_container_widget_flag_blur_background, blur_background);
}

float c_cui_transformation_container_widget::get_horizontal_blur_size(void) const
{
    return m_horizontal_blur_size.get_additive();
}

void c_cui_transformation_container_widget::set_horizontal_blur_size(float horizontal_blur_size)
{
    m_horizontal_blur_size.set(horizontal_blur_size);
}

float c_cui_transformation_container_widget::get_vertical_blur_size(void) const
{
    return m_vertical_blur_size.get_additive();
}

void c_cui_transformation_container_widget::set_vertical_blur_size(float vertical_blur_size)
{
    m_vertical_blur_size.set(vertical_blur_size);
}

/* ---------- private code */

void c_cui_transformation_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    c_cui_animation_manager * animation_manager = get_animation_manager();
    if (animation_manager->any_active())
    {
        c_cui_property_animator pivot_x_animator(
            k_cui_property_pivot_x,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_pivot_x.get_absolute());
        c_cui_property_animator pivot_y_animator(
            k_cui_property_pivot_y,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_pivot_y.get_absolute());
        c_cui_property_animator angle_x_degrees_animator(
            k_cui_property_angle_x_degrees,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_angle_x_degrees.get_absolute());
        c_cui_property_animator angle_y_degrees_animator(
            k_cui_property_angle_y_degrees,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_angle_y_degrees.get_absolute());
        c_cui_property_animator angle_z_degrees_animator(
            k_cui_property_angle_z_degrees,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_angle_z_degrees.get_absolute());
        c_cui_property_animator depth_animator(
            k_cui_property_depth,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_depth.get_absolute());
        c_cui_property_animator horizontal_blur_size_animator(
            k_cui_property_horizontal_blur_size,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_horizontal_blur_size.get_absolute());
        c_cui_property_animator vertical_blur_size_animator(
            k_cui_property_vertical_blur_size,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_vertical_blur_size.get_absolute());

        c_cui_property_animator * property_animators[] =
        {
            &pivot_x_animator,
            &pivot_y_animator,
            &angle_x_degrees_animator,
            &angle_y_degrees_animator,
            &angle_z_degrees_animator,
            &depth_animator,
            &horizontal_blur_size_animator,
            &vertical_blur_size_animator,
        };

        animation_manager->animate(update_context->get_milliseconds(), property_animators, NUMBEROF(property_animators));

        pivot_x_animator.get(&m_pivot_x);
        pivot_y_animator.get(&m_pivot_y);
        angle_x_degrees_animator.get(&m_angle_x_degrees);
        angle_y_degrees_animator.get(&m_angle_y_degrees);
        angle_z_degrees_animator.get(&m_angle_z_degrees);
        depth_animator.get(&m_depth);
        horizontal_blur_size_animator.get(&m_horizontal_blur_size);
        vertical_blur_size_animator.get(&m_vertical_blur_size);
    }

    update_matrix();
}

void c_cui_transformation_container_widget::do_render(c_cui_render_context * render_context) const
{
    bool resolve_texture = get_shader() == 0 && get_resolve_texture();
    if (is_orthographic())
    {
        render_context->push_projection_matrix();
        render_context->load_orthographic_projection_matrix();
        render_context->push_model_view_matrix();
        render_context->load_2d_camera_model_view_matrix();
        if (get_blur_background())
        {
            float left = get_left();
            float top = get_top();
            real_rectangle2d bounds =
            {
                left,
                left + get_width(),
                top,
                top + get_height(),
            };
            render_context->render_background_blur(&bounds, get_horizontal_blur_size(), get_vertical_blur_size());
        }
    }

    render_context->multiply_model_view_matrix(&m_matrix);

    if (resolve_texture)
    {
        real_rectangle2d bounds =
        {
            0.0f,
            get_width(),
            0.0f,
            get_height(),
        };
        c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;
        render_context->begin_explicit_shader(
            &bounds,
            global_real_argb_white,
            k_cui_explicit_shader_resolve_texture,
            c_rasterizer_texture_ref(),
            &constants);
    }

    render_children(render_context);

    if (resolve_texture)
    {
        render_context->end_explicit_shader();
    }

    if (is_orthographic())
    {
        render_context->pop_model_view_matrix();
        render_context->pop_projection_matrix();
    }
}

void c_cui_transformation_container_widget::update_matrix(void)
{
    float rotation_x_radians = get_angle_x_degrees() * k_degrees_to_radians;
    float rotation_y_radians = get_angle_y_degrees() * k_degrees_to_radians;
    float rotation_z_radians = get_angle_z_degrees() * k_degrees_to_radians;

    real_point3d negative_pivot = { -get_pivot_x(), -get_pivot_y(), -get_pivot_z() };
    real_point3d pivot = { get_pivot_x(), get_pivot_y(), get_pivot_z() };

    matrix4x3_translation(&m_matrix, &negative_pivot);

    real_matrix4x3 temp_matrix;
    matrix4x3_rotation_from_axis_and_angle(&temp_matrix, global_up3d, sine(rotation_z_radians), cosine(rotation_z_radians));
    matrix4x3_multiply(&temp_matrix, &m_matrix, &m_matrix);

    matrix4x3_rotation_from_axis_and_angle(&temp_matrix, global_left3d, sine(rotation_y_radians), cosine(rotation_y_radians));
    matrix4x3_multiply(&temp_matrix, &m_matrix, &m_matrix);

    matrix4x3_rotation_from_axis_and_angle(&temp_matrix, global_forward3d, sine(rotation_x_radians), cosine(rotation_x_radians));
    matrix4x3_multiply(&temp_matrix, &m_matrix, &m_matrix);

    matrix4x3_translation(&temp_matrix, &pivot);
    matrix4x3_multiply(&temp_matrix, &m_matrix, &m_matrix);

    real_point3d depth_translation = { 0.0f, 0.0f, get_depth() };
    matrix4x3_translation(&temp_matrix, &depth_translation);
    matrix4x3_multiply(&temp_matrix, &m_matrix, &m_matrix);
}
