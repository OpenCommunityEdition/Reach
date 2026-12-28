/* ---------- headers */

#include <new>
#include <string.h>

#include "interfacelib\custom_bitmap_widget.h"

#define __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#include "interfacelib\cui_property_animator.h"
#undef __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#include "interfacelib\explicit_shader_component.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_custom_bitmap_widget_type_name = 0x00100034,
    k_custom_bitmap_widget_type_category = 14,

    k_custom_bitmap_widget_flag_default = 0x40,

    k_custom_bitmap_widget_animation_crossfade_in = 0x000A0001,
    k_custom_bitmap_widget_animation_crossfade_out = 0x000A0002,

    k_custom_bitmap_widget_property_is_valid = 0x000E0675,
    k_custom_bitmap_widget_property_old_crossfade_opacity = 0x000E046A,
    k_custom_bitmap_widget_property_current_crossfade_opacity = 0x000E019C,
    k_custom_bitmap_widget_property_width_override = 0x000E06B7,
    k_custom_bitmap_widget_property_height_override = 0x000E02C7,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_custom_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_bitmap_widget_base>::get()),
    k_custom_bitmap_widget_type_name,
    k_custom_bitmap_widget_type_category,
    0,
    0,
    0,
};

static s_cui_object_property_table_entry g_custom_bitmap_widget_properties[] =
{
    {
        {
            k_custom_bitmap_widget_property_is_valid,
            _cui_property_type_bool,
            2,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_bitmap_widget,
            bool,
            &c_custom_bitmap_widget::is_valid>,
        0,
    },
    {
        {
            k_custom_bitmap_widget_property_old_crossfade_opacity,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_bitmap_widget,
            float,
            &c_custom_bitmap_widget::get_old_crossfade_opacity>,
        cui_set_scalar_property_by_value<
            c_custom_bitmap_widget,
            float,
            &c_custom_bitmap_widget::set_old_crossfade_opacity>,
    },
    {
        {
            k_custom_bitmap_widget_property_current_crossfade_opacity,
            _cui_property_type_real,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_bitmap_widget,
            float,
            &c_custom_bitmap_widget::get_current_crossfade_opacity>,
        cui_set_scalar_property_by_value<
            c_custom_bitmap_widget,
            float,
            &c_custom_bitmap_widget::set_current_crossfade_opacity>,
    },
    {
        {
            k_custom_bitmap_widget_property_width_override,
            _cui_property_type_long,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_bitmap_widget,
            long,
            &c_custom_bitmap_widget::get_width_override>,
        cui_set_scalar_property_by_value<
            c_custom_bitmap_widget,
            long,
            &c_custom_bitmap_widget::set_width_override>,
    },
    {
        {
            k_custom_bitmap_widget_property_height_override,
            _cui_property_type_long,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_bitmap_widget,
            long,
            &c_custom_bitmap_widget::get_height_override>,
        cui_set_scalar_property_by_value<
            c_custom_bitmap_widget,
            long,
            &c_custom_bitmap_widget::set_height_override>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_custom_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_bitmap_widget_base>::get_instance(),
    g_custom_bitmap_widget_properties,
    5);

/* ---------- public code */

bool operator!=(c_custom_bitmap_ptr const & lhs, c_custom_bitmap_ptr const & rhs)
{
    return lhs.get() != rhs.get();
}

c_custom_bitmap_source::c_custom_bitmap_source(s_file_reference const & file_reference) :
    m_type(_type_file)
{
    m_file = file_reference;
}

c_custom_bitmap_source::c_custom_bitmap_source(s_content_item_platform_handle const & content_handle) :
    m_type(_type_content)
{
    s_content_item_platform_handle * destination = m_content.get();
    *destination = content_handle;
}

c_custom_bitmap_source::c_custom_bitmap_source(unsigned __int64 file_id) :
    m_type(_type_file_id)
{
    m_file_id = file_id;
}

c_custom_bitmap_source::c_custom_bitmap_source(s_static_string<256> const & url) :
    m_type(_type_url)
{
    m_url = url;
}

c_custom_bitmap_source::c_custom_bitmap_source(c_static_string<256> const & url) :
    m_type(_type_url)
{
    m_url.set(url.get_string());
}

c_custom_bitmap_key::c_custom_bitmap_key(c_custom_bitmap_source const & source) :
    m_source(source),
    m_size()
{
}

void c_custom_bitmap_key::set_size(c_custom_bitmap_size const & size)
{
    m_size = size;
}

c_custom_bitmap_widget::c_custom_bitmap_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_bitmap_widget_base(description, property_table, flags | k_custom_bitmap_widget_flag_default),
    m_old_bitmap(),
    m_current_bitmap(),
    m_old_crossfade_opacity(1.0f),
    m_current_crossfade_opacity(1.0f),
    m_width_override(0),
    m_height_override(0)
{
}

void c_custom_bitmap_widget::set_bitmap(c_custom_bitmap_ptr const & bitmap)
{
    bool fade_out = m_current_bitmap && m_old_bitmap != m_current_bitmap;
    bool fade_in = m_current_bitmap != bitmap;

    if (fade_out)
    {
        m_old_bitmap = m_current_bitmap;
    }
    m_current_bitmap = bitmap;

    if (animation_enabled())
    {
        if (fade_out && m_old_bitmap)
        {
            m_old_crossfade_opacity = m_current_crossfade_opacity;
            cui_component_start_or_restart_animation(
                this,
                k_custom_bitmap_widget_animation_crossfade_out,
                false,
                true,
                false);
        }
        if (fade_in && m_current_bitmap)
        {
            cui_component_start_or_restart_animation(
                this,
                k_custom_bitmap_widget_animation_crossfade_in,
                false,
                true,
                false);
        }
    }
}

bool c_custom_bitmap_widget::is_valid(void) const
{
    return static_cast<bool>(m_current_bitmap);
}

float c_custom_bitmap_widget::get_old_crossfade_opacity(void) const
{
    return m_old_crossfade_opacity.get_multiplicative();
}

void c_custom_bitmap_widget::set_old_crossfade_opacity(float opacity)
{
    m_old_crossfade_opacity.set(opacity, 1.0f);
}

float c_custom_bitmap_widget::get_current_crossfade_opacity(void) const
{
    return m_current_crossfade_opacity.get_multiplicative();
}

void c_custom_bitmap_widget::set_current_crossfade_opacity(float opacity)
{
    m_current_crossfade_opacity.set(opacity, 1.0f);
}

long c_custom_bitmap_widget::get_width_override(void) const
{
    return m_width_override;
}

void c_custom_bitmap_widget::set_width_override(long width)
{
    m_width_override = width;
}

long c_custom_bitmap_widget::get_height_override(void) const
{
    return m_height_override;
}

void c_custom_bitmap_widget::set_height_override(long height)
{
    m_height_override = height;
}

/* ---------- protected code */

c_custom_bitmap_key c_custom_bitmap_widget::get_key(s_file_reference const & file_reference) const
{
    c_custom_bitmap_key key((c_custom_bitmap_source(file_reference)));
    adjust_key_size(key);
    return key;
}

c_custom_bitmap_key c_custom_bitmap_widget::get_key(s_content_item_platform_handle const & content_handle) const
{
    c_custom_bitmap_key key((c_custom_bitmap_source(content_handle)));
    adjust_key_size(key);
    return key;
}

c_custom_bitmap_key c_custom_bitmap_widget::get_key(unsigned __int64 file_id)
{
    c_custom_bitmap_key key((c_custom_bitmap_source(file_id)));
    adjust_key_size(key);
    return key;
}

c_custom_bitmap_key c_custom_bitmap_widget::get_key(s_static_string<256> const & url)
{
    c_custom_bitmap_key key((c_custom_bitmap_source(url)));
    adjust_key_size(key);
    return key;
}

c_custom_bitmap_key c_custom_bitmap_widget::get_key(c_static_string<256> const & url)
{
    c_custom_bitmap_key key((c_custom_bitmap_source(url)));
    adjust_key_size(key);
    return key;
}

void c_custom_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    c_cui_animation_manager * animation_manager = get_animation_manager();

    if (animation_manager->any_active())
    {
        c_cui_property_animator old_crossfade(
            k_custom_bitmap_widget_property_old_crossfade_opacity,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_multiply,
            m_old_crossfade_opacity.get_absolute());
        c_cui_property_animator current_crossfade(
            k_custom_bitmap_widget_property_current_crossfade_opacity,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_multiply,
            m_current_crossfade_opacity.get_absolute());
        c_cui_property_animator * animators[2] =
        {
            &old_crossfade,
            &current_crossfade,
        };
        animation_manager->animate(
            update_context->get_milliseconds(),
            animators,
            NUMBEROF(animators));
        old_crossfade.get(&m_old_crossfade_opacity);
        current_crossfade.get(&m_current_crossfade_opacity);
    }

    if (!animation_manager->is_active(k_custom_bitmap_widget_animation_crossfade_out))
    {
        m_old_bitmap.reset();
    }
}

void c_custom_bitmap_widget::do_render(c_cui_render_context * render_context) const
{
    if (get_mode() == _cui_component_mode_running
        && (m_old_bitmap || m_current_bitmap))
    {
        c_explicit_shader_component const * explicit_shader =
            cui_dynamic_cast<c_explicit_shader_component const *>(get_shader());
        if (explicit_shader != 0)
        {
            real_rectangle2d screen_bounds;
            screen_bounds.x0 = 0.0f;
            screen_bounds.x1 = get_width();
            screen_bounds.y0 = 0.0f;
            screen_bounds.y1 = get_height();

            long shader_idx = explicit_shader->get_shader_index();
            c_rasterizer_texture_ref tex_ref = explicit_shader->get_additional_texture_ref();
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> outputs;
            explicit_shader->get_outputs(&outputs);

            render_context->begin_explicit_shader(
                &screen_bounds,
                global_real_argb_white,
                shader_idx,
                tex_ref,
                &outputs);
            render_context->set_tint_color(global_real_argb_white);

            if (m_old_bitmap)
            {
                render_bitmap(render_context, m_old_bitmap, get_old_crossfade_opacity());
            }
            if (m_current_bitmap)
            {
                render_bitmap(render_context, m_current_bitmap, get_current_crossfade_opacity());
            }

            render_context->end_explicit_shader();
        }
        else
        {
            if (m_old_bitmap)
            {
                render_bitmap(render_context, m_old_bitmap, get_old_crossfade_opacity());
            }
            if (m_current_bitmap)
            {
                render_bitmap(render_context, m_current_bitmap, get_current_crossfade_opacity());
            }
        }
    }
}

/* ---------- private code */

void c_custom_bitmap_widget::adjust_key_size(c_custom_bitmap_key & key) const
{
    float scale = get_adjustment_scale();
    float width = (m_width_override > 0
        ? static_cast<float>(m_width_override)
        : get_width()) * scale;
    float height = (m_height_override > 0
        ? static_cast<float>(m_height_override)
        : get_height());
    key.set_size(c_custom_bitmap_size(
        static_cast<long>(width + real_sgn(width) * 0.5f),
        static_cast<long>(height + real_sgn(height) * 0.5f)));
}

void c_custom_bitmap_widget::render_bitmap(
    c_cui_render_context * render_context,
    c_custom_bitmap_ptr const & bitmap,
    float opacity) const
{
    float bitmap_width = static_cast<float>(bitmap->get_width());
    float bitmap_height = static_cast<float>(bitmap->get_height());

    real_rectangle2d dest_bounds;
    argb_color color;
    real_rectangle2d tex_coords;
    color.alpha = opacity;
    color.red = 1.0f;
    color.green = 1.0f;
    color.blue = 1.0f;

    tex_coords.x0 = 0.0f;
    tex_coords.x1 = 1.0f;
    tex_coords.y0 = 0.0f;
    tex_coords.y1 = 1.0f;

    adjust_scale_and_aspect(bitmap_width, bitmap_height, &dest_bounds);
    render_context->render_custom_bitmap(&dest_bounds, &color, bitmap.get(), &tex_coords);
}
