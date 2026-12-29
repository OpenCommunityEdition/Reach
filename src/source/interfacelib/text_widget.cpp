#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\text_widget.cpp"

/* ---------- headers */

#include "interfacelib\text_widget.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_text_widget_type_name = 0x00100161,
    k_text_widget_type_category = 10,

    k_string_id_white = 0x0008009E,

    k_property_text_id = 0x000E0636,
    k_property_text = 0x000E0634,
    k_property_ascii_text = 0x000E0029,
    k_property_text_case = 0x000E0635,
    k_property_font_id = 0x000E0248,
    k_property_color_preset = 0x000E00F6,
    k_property_justification = 0x000E03A5,
    k_property_drop_shadow_style = 0x000E01F2,
    k_property_drop_shadow_color = 0x000E01F1,
    k_property_wrap_horizontally = 0x000E06BB,
    k_property_align_bottom_vertically = 0x000E0015,
    k_property_allow_markup = 0x000E0017,
    k_property_pivot_x = 0x000E0480,
    k_property_pivot_y = 0x000E0481,
    k_property_angle_z_degrees = 0x000E0020,
    k_property_scale = 0x000E0561,
};

static float const k_radians_per_degree = 0.01745329238474369f;

e_text_justification const c_text_widget::k_default_justification = static_cast<e_text_justification>(0);
e_text_drop_shadow_style const c_text_widget::k_default_drop_shadow_style = static_cast<e_text_drop_shadow_style>(0);
bool const c_text_widget::k_default_wrap_horizontally = true;
bool const c_text_widget::k_default_align_bottom_vertically = false;

/* ---------- definitions */

/* ---------- prototypes */

extern bool g_render_text_as_font_index;

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_text_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_widget>::get()),
    k_text_widget_type_name,
    k_text_widget_type_category,
    cui_component_create<c_text_widget>,
    cui_component_clone<c_text_widget>,
    cui_component_destroy,
};

static c_cui_long_property_enum_table::s_entry const g_text_case_enum_entries[c_text_widget::k_text_case_count] =
{
    { c_text_widget::_text_case_default, k_string_id_invalid },
    { c_text_widget::_text_case_upper, k_string_id_invalid },
    { c_text_widget::_text_case_lower, k_string_id_invalid },
};

static c_cui_long_property_enum_table g_text_case_enum_table(
    g_text_case_enum_entries,
    c_text_widget::k_text_case_count);

static s_cui_object_property_table_entry g_text_widget_properties[] =
{
    {
        { k_property_text_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_cui_string_id,
            &c_text_widget::get_text_id>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_cui_string_id,
            &c_text_widget::set_text_id>,
    },
    {
        { k_property_text, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            wchar_t const *,
            &c_text_widget::get_text>,
        cui_try_set_scalar_property_by_value<
            c_text_widget,
            wchar_t const *,
            &c_text_widget::set_text>,
    },
    {
        { k_property_ascii_text, _cui_property_type_const_char_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            char const *,
            &c_text_widget::get_ascii_text>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            char const *,
            &c_text_widget::set_ascii_text>,
    },
    {
        { k_property_text_case, _cui_property_type_long, 3, &g_text_case_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_text_widget::t_text_case_enum,
            &c_text_widget::get_text_case>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_text_widget::t_text_case_enum,
            &c_text_widget::set_text_case>,
    },
    {
        { k_property_font_id, _cui_property_type_long, 3, &g_font_id_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_text_widget::t_font_id_enum,
            &c_text_widget::get_font_id>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_text_widget::t_font_id_enum,
            &c_text_widget::set_font_id>,
    },
    {
        { k_property_color_preset, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_cui_string_id,
            &c_text_widget::get_color_preset>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_cui_string_id,
            &c_text_widget::set_color_preset>,
    },
    {
        { k_property_justification, _cui_property_type_long, 3, &g_text_justification_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_text_widget::t_text_justification_enum,
            &c_text_widget::get_justification>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_text_widget::t_text_justification_enum,
            &c_text_widget::set_justification>,
    },
    {
        { k_property_drop_shadow_style, _cui_property_type_long, 3, &g_text_drop_shadow_style_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            c_text_widget::t_text_drop_shadow_style_enum,
            &c_text_widget::get_drop_shadow_style>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            c_text_widget::t_text_drop_shadow_style_enum,
            &c_text_widget::set_drop_shadow_style>,
    },
    {
        { k_property_drop_shadow_color, _cui_property_type_argb_color, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<
            c_text_widget,
            argb_color,
            &c_text_widget::get_drop_shadow_color>,
        cui_set_scalar_property_by_const_pointer<
            c_text_widget,
            argb_color,
            &c_text_widget::set_drop_shadow_color>,
    },
    {
        { k_property_wrap_horizontally, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            bool,
            &c_text_widget::get_wrap_horizontally>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            bool,
            &c_text_widget::set_wrap_horizontally>,
    },
    {
        { k_property_align_bottom_vertically, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            bool,
            &c_text_widget::get_align_bottom_vertically>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            bool,
            &c_text_widget::set_align_bottom_vertically>,
    },
    {
        { k_property_allow_markup, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            bool,
            &c_text_widget::get_allow_markup>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            bool,
            &c_text_widget::set_allow_markup>,
    },
    {
        { k_property_pivot_x, _cui_property_type_real, 11, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            float,
            &c_text_widget::get_pivot_x>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            float,
            &c_text_widget::set_pivot_x>,
    },
    {
        { k_property_pivot_y, _cui_property_type_real, 11, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            float,
            &c_text_widget::get_pivot_y>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            float,
            &c_text_widget::set_pivot_y>,
    },
    {
        { k_property_angle_z_degrees, _cui_property_type_real, 11, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            float,
            &c_text_widget::get_angle_z_degrees>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            float,
            &c_text_widget::set_angle_z_degrees>,
    },
    {
        { k_property_scale, _cui_property_type_real, 11, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_text_widget,
            float,
            &c_text_widget::get_scale>,
        cui_set_scalar_property_by_value<
            c_text_widget,
            float,
            &c_text_widget::set_scale>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_text_widget>::g_instance(
    c_cui_class_property_table<c_cui_widget>::get_instance(),
    g_text_widget_properties,
    NUMBEROF(g_text_widget_properties));

/* ---------- public code */

bool cui_color_preset_get_named_preset(long preset_name, argb_color * out_color)
{
    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
    return cui_color_preset_get_named_preset(ui_shared_globals, preset_name, out_color);
}

c_text_widget::c_text_widget(void) :
    c_cui_widget(
        c_cui_class_component_description<c_text_widget>::get(),
        c_cui_class_property_table<c_text_widget>::get_instance(),
        128),
    m_text_id(k_string_id_invalid),
    m_text(NULL),
    m_ascii_text(NULL),
    m_text_case(_text_case_default),
    m_font_id(static_cast<e_font_id>(1)),
    m_font_size(9.0f),
    m_color_preset(k_string_id_white),
    m_justification(k_default_justification),
    m_drop_shadow_style(k_default_drop_shadow_style),
    m_drop_shadow_color(*global_real_argb_black),
    m_pivot_x(),
    m_pivot_y(),
    m_angle_z_degrees(),
    m_scale(1.0f)
{
}

void c_text_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    c_cui_animation_manager * animation_manager = get_animation_manager();
    if (animation_manager->any_active())
    {
        c_cui_property_animator pivot_x_animator(
            k_property_pivot_x,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_pivot_x.get_absolute());
        c_cui_property_animator pivot_y_animator(
            k_property_pivot_y,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_pivot_y.get_absolute());
        c_cui_property_animator angle_z_degrees_animator(
            k_property_angle_z_degrees,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_angle_z_degrees.get_absolute());
        c_cui_property_animator scale_animator(
            k_property_scale,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_multiply,
            m_scale.get_absolute());
        c_cui_property_animator * property_animators[4] =
        {
            &pivot_x_animator,
            &pivot_y_animator,
            &angle_z_degrees_animator,
            &scale_animator,
        };
        animation_manager->animate(update_context->get_milliseconds(), property_animators, NUMBEROF(property_animators));
        pivot_x_animator.get(&m_pivot_x);
        pivot_y_animator.get(&m_pivot_y);
        angle_z_degrees_animator.get(&m_angle_z_degrees);
        scale_animator.get(&m_scale);
    }
}

void c_text_widget::do_render(c_cui_render_context * render_context) const
{
    argb_color tint_color;
    tint_color = *global_real_argb_white;
    c_static_wchar_string<1024> text;
    bool has_text = false;
    real_rectangle2d bounds;
    bounds.x0 = 0.0f;
    bounds.y0 = 0.0f;
    bounds.x1 = get_width();
    bounds.y1 = get_height();
    cui_color_preset_get_named_preset(m_color_preset, &tint_color);
    if (m_text_id != k_string_id_invalid &&
        m_text_id != 0 &&
        render_context->evaluate_string(this, m_text_id, text.get_buffer(), NUMBEROF(text.get_buffer())))
    {
        has_text = true;
    }
    else if (m_text != NULL)
    {
        text.set(m_text);
        has_text = true;
    }
    else if (m_ascii_text != NULL)
    {
        utf8_string_to_wchar_string(
            reinterpret_cast<utf8 const *>(m_ascii_text),
            text.get_buffer(),
            NUMBEROF(text.get_buffer()),
            NULL);
        has_text = true;
    }
    if (g_gui_debug_text_bounds)
    {
        render_context->render_debug_rect(&bounds, &tint_color);
    }
    if (has_text)
    {
        switch (m_text_case)
        {
        case _text_case_upper:
            ustrnupr(text.get_buffer(), NUMBEROF(text.get_buffer()));
            break;
        case _text_case_lower:
            ustrnlwr(text.get_buffer(), NUMBEROF(text.get_buffer()));
            break;
        }
        if (g_render_text_as_font_index)
        {
            c_static_wchar_string<1024> font_debug_text;
            font_debug_text.print(L"[FNT %d] %s", m_font_id, text.get_string());
            text = font_debug_text;
        }
        long open_tag = text.index_of(L"<");
        long close_tag = text.index_of(L">");
        if (get_allow_markup() && open_tag != -1 && close_tag != -1 && close_tag > open_tag)
        {
            c_static_wchar_string<2048> parsed_text;
            user_interface_text_parse_xml(
                text.get_string(),
                parsed_text.get_buffer(),
                NUMBEROF(parsed_text.get_buffer()),
                NULL,
                -1);
            text.set(parsed_text.get_string());
        }
        bool use_complex_render =
            m_justification != k_default_justification ||
            m_drop_shadow_style != k_default_drop_shadow_style ||
            get_wrap_horizontally() != k_default_wrap_horizontally ||
            get_align_bottom_vertically() != k_default_align_bottom_vertically ||
            get_angle_z_degrees() != 0.0f ||
            get_scale() != 1.0f;
        if (use_complex_render && get_mode() == _cui_component_mode_running)
        {
            real_point2d pivot;
            pivot.x = get_pivot_x();
            pivot.y = get_pivot_y();
            render_context->render_complex_text(
                &bounds,
                &tint_color,
                m_font_id,
                m_justification,
                m_drop_shadow_style,
                &m_drop_shadow_color,
                get_wrap_horizontally(),
                get_align_bottom_vertically(),
                &pivot,
                get_angle_z_degrees() * k_radians_per_degree,
                get_scale(),
                text.get_string());
        }
        else
        {
            render_context->render_simple_text(
                &bounds,
                &tint_color,
                m_font_id,
                text);
        }
    }
}

bool c_text_widget::get_wrap_horizontally(void) const
{
    return test_flag(_flag_wrap_horizontally);
}

bool c_text_widget::get_align_bottom_vertically(void) const
{
    return test_flag(_flag_align_bottom_vertically);
}

bool c_text_widget::get_allow_markup(void) const
{
    return test_flag(_flag_allow_markup);
}

float c_text_widget::get_pivot_x(void) const
{
    return m_pivot_x.get_additive();
}

float c_text_widget::get_pivot_y(void) const
{
    return m_pivot_y.get_additive();
}

float c_text_widget::get_angle_z_degrees(void) const
{
    return m_angle_z_degrees.get_additive();
}

float c_text_widget::get_scale(void) const
{
    return m_scale.get_multiplicative();
}

/* ---------- private code */
