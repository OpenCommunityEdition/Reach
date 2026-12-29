/* ---------- headers */

#include <string.h>

#include "interfacelib\user_image_widget.h"

#include "core\corelib\cseries\cseries_memory.h"
#include "interfacelib\user_interface_player_model_camera.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\interface\widgets\player_model_widget.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_user_image_widget_type_name = 0x0010016B,
    k_user_image_widget_type_category = 10,

    k_user_image_widget_property_spartan_biped_name_override = 0x000E05D6,
    k_user_image_widget_property_initial_view_name = 0x000E02F5,
    k_user_image_widget_property_player_configuration = 0x000E049D,

    k_user_image_width = 320,
    k_user_image_height = 704,
};

enum e_object_change_color_index
{
    _object_change_color_primary = 0,
    _object_change_color_secondary = 1,
    _object_change_color_tertiary = 2,
    _object_change_color_quaternary = 3,
    k_object_change_color_count = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool object_set_base_change_color_by_index(
    long object_index,
    e_object_change_color_index change_color_index,
    rgb_color const * color);

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_user_image_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_widget>::get()),
    k_user_image_widget_type_name,
    k_user_image_widget_type_category,
    cui_component_create<c_user_image_widget>,
    cui_component_clone<c_user_image_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_user_image_widget_properties[] =
{
    {
        {
            k_user_image_widget_property_spartan_biped_name_override,
            _cui_property_type_string_id,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_user_image_widget,
            c_cui_string_id,
            &c_user_image_widget::get_spartan_biped_name_override>,
        cui_set_scalar_property_by_value<
            c_user_image_widget,
            c_cui_string_id,
            &c_user_image_widget::set_spartan_biped_name_override>,
    },
    {
        {
            k_user_image_widget_property_initial_view_name,
            _cui_property_type_string_id,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_user_image_widget,
            c_cui_string_id,
            &c_user_image_widget::get_initial_view_name>,
        cui_set_scalar_property_by_value<
            c_user_image_widget,
            c_cui_string_id,
            &c_user_image_widget::set_initial_view_name>,
    },
    {
        {
            k_user_image_widget_property_player_configuration,
            _cui_property_type_player_configuration_ptr,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_user_image_widget,
            s_player_configuration const *,
            &c_user_image_widget::get_player_configuration>,
        cui_set_scalar_property_by_value<
            c_user_image_widget,
            s_player_configuration const *,
            &c_user_image_widget::set_player_configuration>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_user_image_widget>::g_instance(
    c_cui_class_property_table<c_cui_widget>::get_instance(),
    g_user_image_widget_properties,
    3);

/* ---------- public code */

c_user_image_widget::c_user_image_widget(void) :
    c_cui_widget(
        c_cui_class_component_description<c_user_image_widget>::get(),
        c_cui_class_property_table<c_user_image_widget>::get_instance()),
    m_spartan_biped_name_override(k_string_id_invalid),
    m_initial_view_name(1),
    m_player_configuration(),
    m_bitmap()
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_user_image_widget::c_user_image_widget(c_user_image_widget const & other) :
    c_cui_widget(other),
    m_spartan_biped_name_override(other.m_spartan_biped_name_override),
    m_initial_view_name(other.m_initial_view_name),
    m_player_configuration(other.m_player_configuration),
    m_bitmap(other.m_bitmap)
{
}

bool c_user_image_widget::allocate_image(void)
{
    bool result = false;
    if (game_is_ui_shell())
    {
        c_custom_bitmap_key key(
            c_custom_bitmap_source(c_custom_bitmap_source::_type_user_image),
            c_custom_bitmap_size(k_user_image_width, k_user_image_height));
        c_custom_bitmap_ptr(custom_bitmap_allocate(key)).swap(m_bitmap);
        result = m_bitmap;
    }
    return result;
}

c_cui_string_id c_user_image_widget::get_spartan_biped_name_override(void) const
{
    return m_spartan_biped_name_override;
}

void c_user_image_widget::set_spartan_biped_name_override(c_cui_string_id spartan_biped_name_override)
{
    m_spartan_biped_name_override = spartan_biped_name_override;
}

c_cui_string_id c_user_image_widget::get_initial_view_name(void) const
{
    return m_initial_view_name;
}

void c_user_image_widget::set_initial_view_name(c_cui_string_id initial_view_name)
{
    m_initial_view_name = initial_view_name;
}

s_player_configuration const * c_user_image_widget::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_user_image_widget::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != 0 && memcmp(&m_player_configuration, player_configuration, sizeof(m_player_configuration)) != 0)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
    }
}

/* ---------- private code */

void c_user_image_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    m_player_configuration.client.appearance.player_model_choice = _player_model_choice_spartan;

    long biped_index = NONE;
    if (get_mode() == _cui_component_mode_running)
    {
        biped_index = user_interface_get_player_appearance_biped(
            _player_model_choice_spartan,
            m_spartan_biped_name_override,
            NONE);
    }

    if (biped_index != NONE)
    {
        user_interface_update_main_menu_character_model(biped_index, &m_player_configuration.client.appearance);

        rgb_color colors[k_object_change_color_count];
        game_engine_variant_get_player_and_team_colors(
            0,
            m_player_configuration.client.appearance.player_model_choice,
            _multiplayer_team_none,
            false,
            m_player_configuration.client.appearance.change_color_index,
            colors);

        object_set_base_change_color_by_index(biped_index, _object_change_color_primary, &colors[0]);
        object_set_base_change_color_by_index(biped_index, _object_change_color_secondary, &colors[1]);
        object_set_base_change_color_by_index(biped_index, _object_change_color_tertiary, &colors[2]);
        object_set_base_change_color_by_index(biped_index, _object_change_color_quaternary, &colors[3]);
    }
}

void c_user_image_widget::do_render(c_cui_render_context * render_context) const
{
    if (m_bitmap && !m_bitmap->is_ready())
    {
        s_cui_player_model_camera_settings_definition const * camera_settings = 0;
        s_cui_player_model_control_settings_definition const * control_settings = 0;
        long biped_index = user_interface_get_player_appearance_biped(
            _player_model_choice_spartan,
            m_spartan_biped_name_override,
            NONE);
        c_player_model_widget::get_settings(
            &camera_settings,
            &control_settings,
            m_initial_view_name,
            NONE,
            NONE,
            NONE,
            NONE);

        if (camera_settings != 0 && control_settings != 0 && biped_index != NONE)
        {
            real_point3d camera_position;
            s_player_model_camera_state camera_state;
            real_rectangle2d rectangle = { 0.0f };
            float camera_yaw = 0.0f;
            rectangle.x1 = static_cast<float>(k_user_image_width);
            rectangle.y1 = static_cast<float>(k_user_image_height);
            if (camera_settings->m_field_5C != NONE)
            {
                camera_yaw = camera_settings->m_field_5C;
            }

            c_player_model_widget::calculate_camera_orientation(
                camera_settings,
                control_settings,
                camera_yaw,
                0.0f,
                biped_index,
                &camera_state);

            point_from_line3d(&camera_state.target, &camera_state.forward, -camera_state.distance, &camera_position);
            add_vectors3d(
                reinterpret_cast<vector3d *>(&camera_position),
                reinterpret_cast<vector3d *>(&camera_state.model_position),
                reinterpret_cast<vector3d *>(&camera_position));

            render_context->render_texture_camera_snapshot(
                &rectangle,
                global_real_argb_white,
                &camera_position,
                &camera_state.forward,
                &camera_state.up,
                camera_state.field_of_view,
                1.0f,
                c_cui_render_context::k_default_texture_camera_exposure,
                c_cui_render_context::k_default_texture_camera_illum_scale,
                c_cui_render_context::k_default_texture_camera_near_plane,
                c_cui_render_context::k_default_texture_camera_far_plane,
                c_cui_render_context::k_default_texture_camera_alpha_matte_distance,
                c_cui_render_context::k_default_texture_camera_render_flags,
                &m_player_configuration.client.appearance.emblem_info,
                m_bitmap.get());
        }
    }
}
