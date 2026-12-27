/* ---------- headers */

#include "omaha\interface\components\emblem_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\explicit_shader_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_emblem_widget_type_name = 0x00100046,
    k_emblem_widget_type_category = 10,

    k_emblem_widget_property_bitmap_reference = 0x000E004C,
    k_emblem_widget_property_foreground_index = 0x000E024F,
    k_emblem_widget_property_background_index = 0x000E003E,
    k_emblem_widget_property_emblem_flags = 0x000E01FA,
    k_emblem_widget_property_primary_color = 0x000E0511,
    k_emblem_widget_property_secondary_color = 0x000E0583,
    k_emblem_widget_property_background_color = 0x000E0038,
    k_emblem_widget_property_emblem_info = 0x000E01FC,
    k_emblem_widget_property_foreground_visible = 0x000E0250,
    k_emblem_widget_property_background_visible = 0x000E003F,

    k_default_primary_color_index = 27,
    k_default_secondary_color_index = 10,
    k_default_background_color_index = 2,

    k_default_emblem_shader_index = 132,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_emblem_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_widget>::get()),
    k_emblem_widget_type_name,
    k_emblem_widget_type_category,
    cui_component_create<c_emblem_widget>,
    cui_component_clone<c_emblem_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_emblem_widget_properties[] =
{
    {
        { k_emblem_widget_property_bitmap_reference, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<c_emblem_widget, s_tag_reference, &c_emblem_widget::get_bitmap_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_emblem_widget, s_tag_reference, &c_emblem_widget::set_bitmap_reference>,
    },
    {
        { k_emblem_widget_property_foreground_index, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, long, &c_emblem_widget::get_foreground_index>,
        cui_set_scalar_property_by_value<c_emblem_widget, long, &c_emblem_widget::set_foreground_index>,
    },
    {
        { k_emblem_widget_property_background_index, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, long, &c_emblem_widget::get_background_index>,
        cui_set_scalar_property_by_value<c_emblem_widget, long, &c_emblem_widget::set_background_index>,
    },
    {
        { k_emblem_widget_property_emblem_flags, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_emblem_widget,
            c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver>,
            &c_emblem_widget::get_emblem_flags>,
        cui_set_scalar_property_by_value<
            c_emblem_widget,
            c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver>,
            &c_emblem_widget::set_emblem_flags>,
    },
    {
        { k_emblem_widget_property_primary_color, _cui_property_type_argb_color, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, argb_color, &c_emblem_widget::get_primary_color>,
        cui_set_scalar_property_by_value<c_emblem_widget, argb_color, &c_emblem_widget::set_primary_color>,
    },
    {
        { k_emblem_widget_property_secondary_color, _cui_property_type_argb_color, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, argb_color, &c_emblem_widget::get_secondary_color>,
        cui_set_scalar_property_by_value<c_emblem_widget, argb_color, &c_emblem_widget::set_secondary_color>,
    },
    {
        { k_emblem_widget_property_background_color, _cui_property_type_argb_color, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, argb_color, &c_emblem_widget::get_background_color>,
        cui_set_scalar_property_by_value<c_emblem_widget, argb_color, &c_emblem_widget::set_background_color>,
    },
    {
        { k_emblem_widget_property_emblem_info, _cui_property_type_emblem_info, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, s_emblem_info const *, &c_emblem_widget::get_emblem_info>,
        cui_set_scalar_property_by_const_pointer<c_emblem_widget, s_emblem_info, &c_emblem_widget::set_emblem_info>,
    },
    {
        { k_emblem_widget_property_foreground_visible, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, bool, &c_emblem_widget::get_foreground_visible>,
        cui_set_scalar_property_by_value<c_emblem_widget, bool, &c_emblem_widget::set_foreground_visible>,
    },
    {
        { k_emblem_widget_property_background_visible, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_emblem_widget, bool, &c_emblem_widget::get_background_visible>,
        cui_set_scalar_property_by_value<c_emblem_widget, bool, &c_emblem_widget::set_background_visible>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_emblem_widget>::g_instance(
    c_cui_class_property_table<c_cui_widget>::get_instance(),
    g_emblem_widget_properties,
    10);

/* ---------- public code */

c_emblem_widget::c_emblem_widget(void) :
    c_cui_widget(
        c_cui_class_component_description<c_emblem_widget>::get(),
        c_cui_class_property_table<c_emblem_widget>::get_instance(),
        64),
    m_primary_color(player_emblem_get_argb_color(k_default_primary_color_index)),
    m_secondary_color(player_emblem_get_argb_color(k_default_secondary_color_index)),
    m_background_color(player_emblem_get_argb_color(k_default_background_color_index)),
    m_foreground_visible(true),
    m_background_visible(true)
{
    m_emblem_info.foreground_emblem_index = 0;
    m_emblem_info.background_emblem_index = 0;
    m_emblem_info.emblem_info_flags.clear();
    m_emblem_info.primary_color_index = static_cast<e_player_color_index>(k_default_primary_color_index);
    m_emblem_info.secondary_color_index = static_cast<e_player_color_index>(k_default_secondary_color_index);
    m_emblem_info.background_color_index = static_cast<e_player_color_index>(k_default_background_color_index);
    tag_reference_initialize(&m_bitmap_reference);
}

bool c_emblem_widget::set_bitmap_reference(s_tag_reference const * bitmap_reference)
{
    assert_decomp(bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\emblem_widget.cpp", 168);

    bool result = false;
    if (cui_tag_reference_property_valid(get_name(), "c_emblem_widget::set_bitmap_reference", bitmap_reference, 'bitm'))
    {
        m_bitmap_reference = *bitmap_reference;
        result = true;
    }

    return result;
}

void c_emblem_widget::set_emblem_info(s_emblem_info const * emblem_info)
{
    assert_decomp(emblem_info, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\emblem_widget.cpp", 184);

    m_emblem_info = *emblem_info;
    m_primary_color = player_emblem_get_argb_color(emblem_info->primary_color_index);
    m_secondary_color = player_emblem_get_argb_color(emblem_info->secondary_color_index);
    m_background_color = player_emblem_get_argb_color(emblem_info->background_color_index);
}

/* ---------- private code */

void c_emblem_widget::do_render(c_cui_render_context * render_context) const
{
    real_rectangle2d coords;
    coords.x0 = 0.0f;
    coords.x1 = get_width();
    coords.y0 = 0.0f;
    coords.y1 = get_height();

    real_rectangle2d tex_coords;
    tex_coords.x0 = 0.0f;
    tex_coords.x1 = 1.0f;
    tex_coords.y0 = 0.0f;
    tex_coords.y1 = 1.0f;

    if (get_mode() == _cui_component_mode_running)
    {
        argb_color primary_color = m_primary_color;
        argb_color secondary_color = m_secondary_color;
        argb_color background_color = m_background_color;

        c_explicit_shader_component const * explicit_shader_component = cui_dynamic_cast<c_explicit_shader_component const *>(get_shader());
        long shader_id = k_default_emblem_shader_index;
        c_rasterizer_texture_ref additional_texture;
        c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> constants;

        if (!m_background_visible)
        {
            background_color.alpha = 0.0f;
        }
        if (!m_foreground_visible)
        {
            primary_color.alpha = 0.0f;
            secondary_color.alpha = 0.0f;
        }

        if (explicit_shader_component != 0)
        {
            shader_id = explicit_shader_component->get_shader_index();
            additional_texture = explicit_shader_component->get_additional_texture_ref();
            explicit_shader_component->get_outputs(&constants);
        }

        render_context->begin_explicit_shader(&coords, global_real_argb_white, shader_id, additional_texture, &constants);
        render_context->set_opacity(1.0f);
        render_context->set_tint_color(global_real_argb_white);
        render_context->render_emblem(
            &coords,
            m_emblem_info.foreground_emblem_index,
            m_emblem_info.background_emblem_index,
            &primary_color,
            &secondary_color,
            &background_color,
            m_emblem_info.emblem_info_flags,
            &tex_coords);
        render_context->end_explicit_shader();
    }
}
