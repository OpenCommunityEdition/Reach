/* ---------- headers */

#include "omaha\interface\widgets\player_model_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\explicit_shader_component.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\math\matrix_math.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_model_widget_type_name = 0x00100100,
    k_player_model_widget_type_category = 10,

    k_player_model_widget_property_driving_controller_index = 0x000E01F0,
    k_player_model_widget_property_player_configuration = 0x000E049D,
    k_player_model_widget_property_spartan_biped_name_override = 0x000E05D6,
    k_player_model_widget_property_elite_biped_name_override = 0x000E01F6,
    k_player_model_widget_property_initial_view_name = 0x000E02F5,
    k_player_model_widget_property_default_view_name = 0x000E01D8,
    k_player_model_widget_property_current_purchase_category = 0x000E01B1,
    k_player_model_widget_property_current_base = 0x000E019A,
    k_player_model_widget_property_current_piece = 0x000E01AC,
    k_player_model_widget_property_alpha_matte_enabled = 0x000E0019,
    k_player_model_widget_property_use_player_tint_colors = 0x000E066E,
    k_player_model_widget_property_player_primary_model_tint_color = 0x000E04D6,
    k_player_model_widget_property_player_secondary_model_tint_color = 0x000E04E3,
    k_player_model_widget_property_player_tertiary_model_tint_color = 0x000E04F9,
    k_player_model_widget_property_player_quaternary_model_tint_color = 0x000E04D7,

    k_player_model_widget_flag_alpha_matte_enabled = 0x4000,
    k_player_model_widget_default_flags = 0x62BD,

    k_string_id_default_view = 1,
    k_string_id_spartan_view = 0x0000015E,
    k_string_id_elite_view = 0x000000F9,
};

/* ---------- definitions */

/* ---------- prototypes */

static void set_model_colors(
    long object_index,
    rgb_color const * primary,
    rgb_color const * secondary,
    rgb_color const * tertiary,
    rgb_color const * quaternary);
static void set_object_base_change_color_by_index(
    long object_index,
    e_object_change_color_index color_index,
    rgb_color const * color);
static void set_model_colors(
    long object_index,
    s_player_appearance const * appearance,
    e_multiplayer_team team_index);

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_player_model_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_bitmap_widget_base>::get()),
    k_player_model_widget_type_name,
    k_player_model_widget_type_category,
    cui_component_create<c_player_model_widget>,
    cui_component_clone<c_player_model_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_player_model_widget_properties[] =
{
    {
        { k_player_model_widget_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>, &c_player_model_widget::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>, &c_player_model_widget::set_driving_controller_index>,
    },
    {
        { k_player_model_widget_property_player_configuration, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, s_player_configuration const *, &c_player_model_widget::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_model_widget, s_player_configuration const *, &c_player_model_widget::set_player_configuration>,
    },
    {
        { k_player_model_widget_property_spartan_biped_name_override, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::get_spartan_biped_name_override>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::set_spartan_biped_name_override>,
    },
    {
        { k_player_model_widget_property_elite_biped_name_override, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::get_elite_biped_name_override>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::set_elite_biped_name_override>,
    },
    {
        { k_player_model_widget_property_initial_view_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::get_initial_view_name>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::set_initial_view_name>,
    },
    {
        { k_player_model_widget_property_default_view_name, _cui_property_type_string_id, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::get_default_view_name>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_cui_string_id, &c_player_model_widget::set_default_view_name>,
    },
    {
        { k_player_model_widget_property_current_purchase_category, _cui_property_type_long, 1, &g_purchase_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver>, &c_player_model_widget::get_current_purchase_category>,
        cui_set_scalar_property_by_value<c_player_model_widget, c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver>, &c_player_model_widget::set_current_purchase_category>,
    },
    {
        { k_player_model_widget_property_current_base, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, long, &c_player_model_widget::get_current_base>,
        cui_set_scalar_property_by_value<c_player_model_widget, long, &c_player_model_widget::set_current_base>,
    },
    {
        { k_player_model_widget_property_current_piece, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, long, &c_player_model_widget::get_current_piece>,
        cui_set_scalar_property_by_value<c_player_model_widget, long, &c_player_model_widget::set_current_piece>,
    },
    {
        { k_player_model_widget_property_alpha_matte_enabled, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, bool, &c_player_model_widget::is_alpha_matte_enabled>,
        cui_set_scalar_property_by_value<c_player_model_widget, bool, &c_player_model_widget::set_alpha_matte_enabled>,
    },
    {
        { k_player_model_widget_property_use_player_tint_colors, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_widget, bool, &c_player_model_widget::get_use_player_tint_colors>,
        cui_set_scalar_property_by_value<c_player_model_widget, bool, &c_player_model_widget::set_use_player_tint_colors>,
    },
    {
        { k_player_model_widget_property_player_primary_model_tint_color, _cui_property_type_argb_color, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_model_widget, argb_color, &c_player_model_widget::get_player_primary_model_tint_color>,
        cui_set_scalar_property_by_value<c_player_model_widget, argb_color, &c_player_model_widget::set_player_primary_model_tint_color>,
    },
    {
        { k_player_model_widget_property_player_secondary_model_tint_color, _cui_property_type_argb_color, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_model_widget, argb_color, &c_player_model_widget::get_player_secondary_model_tint_color>,
        cui_set_scalar_property_by_value<c_player_model_widget, argb_color, &c_player_model_widget::set_player_secondary_model_tint_color>,
    },
    {
        { k_player_model_widget_property_player_tertiary_model_tint_color, _cui_property_type_argb_color, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_model_widget, argb_color, &c_player_model_widget::get_player_tertiary_model_tint_color>,
        cui_set_scalar_property_by_value<c_player_model_widget, argb_color, &c_player_model_widget::set_player_tertiary_model_tint_color>,
    },
    {
        { k_player_model_widget_property_player_quaternary_model_tint_color, _cui_property_type_argb_color, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_player_model_widget, argb_color, &c_player_model_widget::get_player_quaternary_model_tint_color>,
        cui_set_scalar_property_by_value<c_player_model_widget, argb_color, &c_player_model_widget::set_player_quaternary_model_tint_color>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_player_model_widget>::g_instance(
    c_cui_class_property_table<c_bitmap_widget_base>::get_instance(),
    g_player_model_widget_properties,
    NUMBEROF(g_player_model_widget_properties));

/* ---------- public code */

c_player_model_widget::c_player_model_widget(void) :
    c_bitmap_widget_base(
        c_cui_class_component_description<c_player_model_widget>::get(),
        c_cui_class_property_table<c_player_model_widget>::get_instance(),
        0x40),
    m_use_player_tint_colors(false),
    m_driving_controller_index(k_no_controller),
    m_spartan_biped_name_override(NONE),
    m_elite_biped_name_override(NONE),
    m_initial_view_name(NONE),
    m_default_view_name(k_string_id_default_view),
    m_yaw(0.0f),
    m_zoom(0.0f),
    m_last_update_time(0),
    m_current_camera_settings(NULL),
    m_has_player_configuration(false),
    m_flags(c_cui_render_context::k_default_texture_camera_render_flags),
    m_render_active(false),
    m_current_purchase_category(_purchase_category_none),
    m_current_base(NONE),
    m_current_piece(NONE)
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
    memset(&m_camera_state, 0, sizeof(m_camera_state));
    m_camera_state.distance = 1.0f;
    m_camera_state.forward = *global_forward3d;
    m_camera_state.up = *global_up3d;
    m_camera_state.field_of_view = 45.0f;
    m_camera_state.yaw = 0.0f;
    memset(&m_player_primary_model_tint_color, 0, sizeof(m_player_primary_model_tint_color));
    memset(&m_player_secondary_model_tint_color, 0, sizeof(m_player_secondary_model_tint_color));
    memset(&m_player_tertiary_model_tint_color, 0, sizeof(m_player_tertiary_model_tint_color));
    memset(&m_player_quaternary_model_tint_color, 0, sizeof(m_player_quaternary_model_tint_color));
}

c_player_model_widget::c_player_model_widget(c_player_model_widget const & other) :
    c_bitmap_widget_base(other),
    m_player_configuration(other.m_player_configuration),
    m_player_primary_model_tint_color(other.m_player_primary_model_tint_color),
    m_player_secondary_model_tint_color(other.m_player_secondary_model_tint_color),
    m_player_tertiary_model_tint_color(other.m_player_tertiary_model_tint_color),
    m_player_quaternary_model_tint_color(other.m_player_quaternary_model_tint_color),
    m_use_player_tint_colors(other.m_use_player_tint_colors),
    m_driving_controller_index(other.m_driving_controller_index),
    m_spartan_biped_name_override(other.m_spartan_biped_name_override),
    m_elite_biped_name_override(other.m_elite_biped_name_override),
    m_initial_view_name(other.m_initial_view_name),
    m_default_view_name(other.m_default_view_name),
    m_yaw(other.m_yaw),
    m_zoom(other.m_zoom),
    m_last_update_time(other.m_last_update_time),
    m_current_camera_settings(other.m_current_camera_settings),
    m_camera_changed(other.m_camera_changed),
    m_has_player_configuration(other.m_has_player_configuration),
    m_flags(other.m_flags),
    m_camera_state(other.m_camera_state),
    m_render_active(other.m_render_active),
    m_current_purchase_category(other.m_current_purchase_category),
    m_current_base(other.m_current_base),
    m_current_piece(other.m_current_piece)
{
}

c_player_model_widget::~c_player_model_widget(void)
{
}

void c_player_model_widget::set_alpha_matte_enabled(bool enabled)
{
    unsigned long result;
    unsigned long updated_flags;
    if (enabled)
    {
        updated_flags = m_flags | k_player_model_widget_flag_alpha_matte_enabled;
        m_flags = updated_flags;
        result = updated_flags;
    }
    else
    {
        unsigned long cleared_flags = m_flags & ~k_player_model_widget_flag_alpha_matte_enabled;
        m_flags = cleared_flags;
        result = cleared_flags;
    }
}

bool c_player_model_widget::is_alpha_matte_enabled(void) const
{
    return (m_flags & k_player_model_widget_flag_alpha_matte_enabled) != 0;
}

c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> c_player_model_widget::get_driving_controller_index(void) const
{
    return c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>(m_driving_controller_index);
}

void c_player_model_widget::set_driving_controller_index(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index)
{
    m_driving_controller_index = controller_index;
}

s_player_configuration const * c_player_model_widget::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_model_widget::set_player_configuration(s_player_configuration const * configuration)
{
    if (configuration != NULL)
    {
        if (memcmp(&m_player_configuration, configuration, sizeof(m_player_configuration)) != 0)
        {
            if (static_cast<e_player_model_choice>(m_player_configuration.client.appearance.player_model_choice) !=
                    static_cast<e_player_model_choice>(configuration->client.appearance.player_model_choice) ||
                !m_has_player_configuration)
            {
                m_last_update_time = 0;
            }
            memcpy(&m_player_configuration, configuration, sizeof(m_player_configuration));
            user_interface_update_main_menu_character_model(
                user_interface_get_player_appearance_biped(
                    m_player_configuration.client.appearance.player_model_choice,
                    m_spartan_biped_name_override,
                    m_elite_biped_name_override),
                &m_player_configuration.client.appearance);
            m_has_player_configuration = true;
        }
    }
}

c_cui_string_id c_player_model_widget::get_spartan_biped_name_override(void) const
{
    return c_cui_string_id(m_spartan_biped_name_override);
}

void c_player_model_widget::set_spartan_biped_name_override(c_cui_string_id name)
{
    m_spartan_biped_name_override = name;
}

c_cui_string_id c_player_model_widget::get_elite_biped_name_override(void) const
{
    return c_cui_string_id(m_elite_biped_name_override);
}

void c_player_model_widget::set_elite_biped_name_override(c_cui_string_id name)
{
    m_elite_biped_name_override = name;
}

c_cui_string_id c_player_model_widget::get_initial_view_name(void) const
{
    return c_cui_string_id(m_initial_view_name);
}

void c_player_model_widget::set_initial_view_name(c_cui_string_id name)
{
    m_initial_view_name = name;
}

c_cui_string_id c_player_model_widget::get_default_view_name(void) const
{
    return c_cui_string_id(m_default_view_name);
}

void c_player_model_widget::set_default_view_name(c_cui_string_id name)
{
    m_default_view_name = name;
}

c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver> c_player_model_widget::get_current_purchase_category(void) const
{
    return c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver>(m_current_purchase_category);
}

void c_player_model_widget::set_current_purchase_category(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver> category)
{
    m_current_purchase_category = category;
}

long c_player_model_widget::get_current_base(void) const
{
    return m_current_base;
}

void c_player_model_widget::set_current_base(long base)
{
    m_current_base = base;
}

long c_player_model_widget::get_current_piece(void) const
{
    return m_current_piece;
}

void c_player_model_widget::set_current_piece(long piece)
{
    m_current_piece = piece;
}

bool c_player_model_widget::get_use_player_tint_colors(void) const
{
    return m_use_player_tint_colors;
}

void c_player_model_widget::set_use_player_tint_colors(bool use_tint_colors)
{
    m_use_player_tint_colors = use_tint_colors;
}

void c_player_model_widget::get_player_primary_model_tint_color(argb_color * out_color) const
{
    *out_color = m_player_primary_model_tint_color;
}

void c_player_model_widget::set_player_primary_model_tint_color(argb_color color)
{
    m_player_primary_model_tint_color = color;
}

void c_player_model_widget::get_player_secondary_model_tint_color(argb_color * out_color) const
{
    *out_color = m_player_secondary_model_tint_color;
}

void c_player_model_widget::set_player_secondary_model_tint_color(argb_color color)
{
    m_player_secondary_model_tint_color = color;
}

void c_player_model_widget::get_player_tertiary_model_tint_color(argb_color * out_color) const
{
    *out_color = m_player_tertiary_model_tint_color;
}

void c_player_model_widget::set_player_tertiary_model_tint_color(argb_color color)
{
    m_player_tertiary_model_tint_color = color;
}

void c_player_model_widget::get_player_quaternary_model_tint_color(argb_color * out_color) const
{
    *out_color = m_player_quaternary_model_tint_color;
}

void c_player_model_widget::set_player_quaternary_model_tint_color(argb_color color)
{
    m_player_quaternary_model_tint_color = color;
}

void c_player_model_widget::calculate_camera_orientation(
    s_cui_player_model_camera_settings_definition const * camera_settings,
    s_cui_player_model_control_settings_definition const * control_settings,
    real zoom,
    real yaw,
    long biped_index,
    s_player_model_camera_state * player_model_camera_state)
{
    assert_decomp(camera_settings, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\player_model_widget.cpp", 721);
    assert_decomp(control_settings, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\player_model_widget.cpp", 722);
    assert_decomp(player_model_camera_state, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\player_model_widget.cpp", 723);

    real final_yaw = control_settings->initial_rotation.yaw +
        PIN(yaw * k_degrees_to_radians, control_settings->minimum_rotation.yaw, control_settings->maximum_rotation.yaw);

    real zoom_factor = control_settings->zoom_transition_function.evaluate_scalar(zoom, 0.0f);

    real_point3d focal_position;
    focal_position.x = interpolate_linear(camera_settings->minimum_camera_focal_offset.x, camera_settings->maximum_camera_focal_offset.x, zoom_factor);
    focal_position.y = interpolate_linear(camera_settings->minimum_camera_focal_offset.y, camera_settings->maximum_camera_focal_offset.y, zoom_factor);
    focal_position.z = interpolate_linear(camera_settings->minimum_camera_focal_offset.z, camera_settings->maximum_camera_focal_offset.z, zoom_factor);

    real_point3d camera_position;
    camera_position.x = interpolate_linear(camera_settings->minimum_camera_offset.x, camera_settings->maximum_camera_offset.x, zoom_factor);
    camera_position.y = interpolate_linear(camera_settings->minimum_camera_offset.y, camera_settings->maximum_camera_offset.y, zoom_factor);
    camera_position.z = interpolate_linear(camera_settings->minimum_camera_offset.z, camera_settings->maximum_camera_offset.z, zoom_factor);

    if (fabs(camera_position.x - focal_position.x) < k_real_epsilon &&
        fabs(camera_position.y - focal_position.y) < k_real_epsilon &&
        fabs(camera_position.z - focal_position.z) < k_real_epsilon)
    {
        generate_event(_event_error, "gui model widget camera settings result in identical camera position and focal position.  Please fix the model widget tag!");
        point_from_line3d(&focal_position, global_forward3d, 1.0f, &focal_position);
    }

    real_point3d base_position;
    if (biped_index != NONE)
    {
        object_datum * object = NULL;
        object = static_cast<object_datum *>(object_try_and_get_and_verify_type(biped_index, NONE));
        object_marker marker;
        real object_radius;
        if (object != NULL)
        {
            if (object_get_markers_by_string_id(biped_index, camera_settings->viewed_model_marker_name, &marker, 1) != 0)
            {
                base_position = marker.matrix.position;
            }
            else
            {
                base_position = object->object.position;
            }
        }
        else
        {
            object_get_bounding_sphere(biped_index, &base_position, &object_radius);
        }
    }
    else
    {
        base_position = *global_origin3d;
    }

    vector_from_points3d(&camera_position, &focal_position, &player_model_camera_state->forward);
    fast_normalize3d(&player_model_camera_state->forward);
    if (magnitude_squared3d(&player_model_camera_state->forward) < k_real_epsilon)
    {
        player_model_camera_state->forward.j = 1.0f;
        camera_position.y += 1.0f;
    }

    {
        vector3d axis_left;
        axis_left.i = player_model_camera_state->forward.j;
        axis_left.j = -player_model_camera_state->forward.i;
        axis_left.k = 0.0f;
        fast_normalize3d(&axis_left);
        cross_product3d(&axis_left, &player_model_camera_state->forward, &player_model_camera_state->up);
    }

    player_model_camera_state->yaw = final_yaw;
    player_model_camera_state->model_position = base_position;
    player_model_camera_state->target = focal_position;
    player_model_camera_state->distance = distance3d(&focal_position, &camera_position);
    player_model_camera_state->field_of_view = camera_settings->fov;
}

void c_player_model_widget::get_settings(
    s_cui_player_model_camera_settings_definition const ** out_camera_settings,
    s_cui_player_model_control_settings_definition const ** out_control_settings,
    long camera_name,
    long controls_name,
    long arg5,
    long arg6,
    long arg7)
{
    s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
    if (ui_globals != NULL)
    {
        if (out_camera_settings != NULL)
        {
            s_cui_player_model_camera_settings_definition const * candidate;
            s_cui_player_model_camera_settings_definition const * first_match = NULL;
            s_cui_player_model_camera_settings_definition const * second_match = NULL;
            s_cui_player_model_camera_settings_definition const * default_match = NULL;
            s_cui_player_model_camera_settings_definition const * primary_match = NULL;
            s_cui_player_model_camera_settings_definition const * third_match = NULL;
            *out_camera_settings = NULL;

            for (long index = 0; index < ui_globals->player_model_camera_settings.count; ++index)
            {
                candidate =
                    static_cast<s_cui_player_model_camera_settings_definition const *>(
                        tag_block_get_element_with_size(&ui_globals->player_model_camera_settings, index, sizeof(*candidate)));
                if (candidate->name == camera_name)
                {
                    first_match = candidate;
                }
                if (candidate->name == controls_name)
                {
                    second_match = candidate;
                }
                if (candidate->name == arg5)
                {
                    default_match = candidate;
                }
                if (candidate->name == arg6)
                {
                    primary_match = candidate;
                }
                if (candidate->name == arg7)
                {
                    third_match = candidate;
                }
            }

            if (first_match != NULL)
            {
                *out_camera_settings = first_match;
            }
            else if (second_match != NULL)
            {
                *out_camera_settings = second_match;
            }
            else if (default_match != NULL)
            {
                *out_camera_settings = default_match;
            }
            else if (primary_match != NULL)
            {
                *out_camera_settings = primary_match;
            }
            else if (third_match != NULL)
            {
                *out_camera_settings = third_match;
            }
        }

        if (out_control_settings != NULL)
        {
            s_cui_player_model_control_settings_definition const * target_match = NULL;
            s_cui_player_model_control_settings_definition const * first_match = NULL;
            s_cui_player_model_control_settings_definition const * fallback_match = NULL;
            s_cui_player_model_control_settings_definition const * fourth_settings = NULL;
            s_cui_player_model_control_settings_definition const * quinary_match = NULL;
            s_cui_player_model_control_settings_definition const * control_settings;
            *out_control_settings = NULL;

            for (long index = 0; index < ui_globals->player_model_input_settings.count; ++index)
            {
                control_settings =
                    static_cast<s_cui_player_model_control_settings_definition const *>(
                        tag_block_get_element_with_size(&ui_globals->player_model_input_settings, index, sizeof(*control_settings)));
                if (control_settings->name == camera_name)
                {
                    target_match = control_settings;
                }
                if (control_settings->name == controls_name)
                {
                    first_match = control_settings;
                }
                if (control_settings->name == arg5)
                {
                    fallback_match = control_settings;
                }
                if (control_settings->name == arg6)
                {
                    fourth_settings = control_settings;
                }
                if (control_settings->name == arg7)
                {
                    quinary_match = control_settings;
                }
            }

            if (target_match != NULL)
            {
                *out_control_settings = target_match;
            }
            else if (first_match != NULL)
            {
                *out_control_settings = first_match;
            }
            else if (fallback_match != NULL)
            {
                *out_control_settings = fallback_match;
            }
            else if (fourth_settings != NULL)
            {
                *out_control_settings = fourth_settings;
            }
            else if (quinary_match != NULL)
            {
                *out_control_settings = quinary_match;
            }
        }
    }
}

/* ---------- private code */

void c_player_model_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
        long biped_index = user_interface_get_player_appearance_biped(
            m_player_configuration.client.appearance.player_model_choice,
            m_spartan_biped_name_override,
            m_elite_biped_name_override);

        m_render_active = (!update_context->is_screen_closing() && is_enabled());

        if (m_last_update_time == 0)
        {
            m_last_update_time = update_context->get_milliseconds();
            if (!m_render_active || (m_initial_view_name != -1 && m_initial_view_name != 0))
            {
                long view_name = m_default_view_name;
                if (m_initial_view_name != -1 && m_initial_view_name != 0)
                {
                    view_name = m_initial_view_name;
                }
                if (view_name == k_string_id_default_view && m_has_player_configuration)
                {
                    switch (static_cast<e_player_model_choice>(m_player_configuration.client.appearance.player_model_choice))
                    {
                    case _player_model_choice_spartan:
                        view_name = k_string_id_spartan_view;
                        break;
                    case _player_model_choice_elite:
                        view_name = k_string_id_elite_view;
                        break;
                    }
                }

                s_cui_player_model_camera_settings_definition const * camera_settings;
                s_cui_player_model_control_settings_definition const * control_settings;
                get_settings(&camera_settings, &control_settings, view_name, m_initial_view_name, m_default_view_name, NONE, NONE);
                if (camera_settings != NULL && control_settings != NULL)
                {
                    real zoom = 0.0f;
                    if (camera_settings->m_field_5C != NONE)
                    {
                        zoom = camera_settings->m_field_5C;
                    }
                    calculate_camera_orientation(
                        camera_settings,
                        control_settings,
                        zoom,
                        m_yaw,
                        biped_index,
                        &m_camera_state);
                    if (m_render_active)
                    {
                        user_interface_player_model_camera_get()->set_desired_camera_state(&m_camera_state, -1.0f);
                    }
                }
            }
        }

        if (ui_globals != NULL && biped_index != NONE && m_render_active)
        {
            s_cui_player_model_camera_settings_definition const * camera_settings;
            s_cui_player_model_control_settings_definition const * control_settings;
            get_settings(&camera_settings, &control_settings);

            if (m_current_camera_settings != camera_settings)
            {
                if (camera_settings->m_field_5C != NONE)
                {
                    m_zoom = camera_settings->m_field_5C;
                }
                m_current_camera_settings = camera_settings;
                m_camera_changed = true;
            }
            else
            {
                m_camera_changed = false;
            }

            if (camera_settings != NULL && control_settings != NULL)
            {
                real transition_time = 0.0f;
                calculate_camera_orientation(
                    camera_settings,
                    control_settings,
                    m_zoom,
                    m_yaw,
                    biped_index,
                    &m_camera_state);
                if (m_camera_changed)
                {
                    transition_time = 0.5f;
                }
                user_interface_player_model_camera_get()->set_desired_camera_state(&m_camera_state, transition_time);
            }
            else
            {
                if (camera_settings == NULL)
                {
                    static long x_camera_warning_count = 0;
                    if (x_camera_warning_count++ < 1)
                    {
                        generate_event(_event_warning, "UI:c_player_model_widget: could not find camera settings for hte current selection");
                    }
                }
                if (control_settings == NULL)
                {
                    static long x_control_warning_count = 0;
                    if (x_control_warning_count++ < 1)
                    {
                        generate_event(_event_warning, "UI:c_player_model_widget: could not find control settings for the current selection");
                    }
                }
            }
        }

        if (m_render_active)
        {
            s_player_model_camera_state const * current_state = user_interface_player_model_camera_get()->get_current_camera_state();
            if (current_state != NULL)
            {
                memcpy(&m_camera_state, current_state, sizeof(m_camera_state));
            }
        }

        m_last_update_time = update_context->get_milliseconds();
    }
}

void c_player_model_widget::do_render(c_cui_render_context * render_context) const
{
    if (get_mode() == _cui_component_mode_running)
    {
        s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
        long biped_index = user_interface_get_player_appearance_biped(
            m_player_configuration.client.appearance.player_model_choice,
            m_spartan_biped_name_override,
            m_elite_biped_name_override);

        if (ui_globals != NULL && biped_index != NONE)
        {
            c_explicit_shader_component const * explicit_shader_component;
            real_point3d camera_origin;
            real_rectangle2d bounds;
            bounds.x0 = 0.0f;
            bounds.x1 = get_width();
            bounds.y0 = 0.0f;
            bounds.y1 = get_height();

            explicit_shader_component = cui_dynamic_cast<c_explicit_shader_component const *>(get_shader());

            if (m_use_player_tint_colors)
            {
                set_model_colors(
                    biped_index,
                    &m_player_primary_model_tint_color.rgb,
                    &m_player_secondary_model_tint_color.rgb,
                    &m_player_tertiary_model_tint_color.rgb,
                    &m_player_quaternary_model_tint_color.rgb);
            }
            else
            {
                set_model_colors(biped_index, &m_player_configuration.client.appearance, _multiplayer_team_none);
            }

            s_player_model_camera_state const * camera_state;
            if (m_render_active)
            {
                camera_state = user_interface_player_model_camera_get()->get_current_camera_state();
            }
            else
            {
                camera_state = &m_camera_state;
            }

            matrix3x3 matrix;
            matrix3x3_from_angles(&matrix, camera_state->yaw, 0.0f, 0.0f);

            havok_can_modify_state_allow();
            object_set_position(biped_index, NULL, &matrix.forward, &matrix.up, NULL);
            havok_can_modify_state_disallow();

            point_from_line3d(&camera_state->target, &camera_state->forward, -camera_state->distance, &camera_origin);
            add_vectors3d(reinterpret_cast<vector3d const *>(&camera_origin), reinterpret_cast<vector3d const *>(&camera_state->model_position), reinterpret_cast<vector3d *>(&camera_origin));

            if (explicit_shader_component == NULL)
            {
                render_context->render_texture_camera(
                    &bounds,
                    global_real_argb_white,
                    &camera_origin,
                    &camera_state->forward,
                    &camera_state->up,
                    camera_state->field_of_view,
                    1.0f,
                    1.0f,
                    1.0f,
                    0.001f,
                    10000.0f,
                    10.0f,
                    m_flags,
                    &m_player_configuration.client.appearance.emblem_info);
            }
            else
            {
                c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> outputs;
                explicit_shader_component->get_outputs(&outputs);
                render_context->render_explicitly_shaded_texture_camera(
                    &bounds,
                    global_real_argb_white,
                    &camera_origin,
                    &camera_state->forward,
                    &camera_state->up,
                    camera_state->field_of_view,
                    1.0f,
                    1.0f,
                    1.0f,
                    0.001f,
                    10000.0f,
                    10.0f,
                    m_flags,
                    &m_player_configuration.client.appearance.emblem_info,
                    explicit_shader_component->get_shader_index(),
                    explicit_shader_component->get_additional_texture_ref(),
                    &outputs);
            }
        }
    }
}

bool c_player_model_widget::do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    e_event_type event_type = input_event->get_event_type();
    s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
    real yaw = 0.0f;
    real zoom_delta = 0.0f;
    bool handled = false;
    if (is_enabled() && ui_globals != NULL)
    {
        s_cui_player_model_control_settings_definition const * control_settings;
        get_settings(NULL, &control_settings);

        if (event_type == static_cast<e_event_type>(5))
        {
            zoom_delta -= 1.0f;
            handled = true;
        }
        if (event_type == static_cast<e_event_type>(7))
        {
            zoom_delta += 1.0f;
            handled = true;
        }
        if (event_type == static_cast<e_event_type>(6))
        {
            yaw -= 1.0f;
            handled = true;
        }
        if (event_type == static_cast<e_event_type>(8))
        {
            yaw += 1.0f;
            handled = true;
        }

        change_yaw(control_settings, m_yaw, yaw, (update_context->get_milliseconds() - m_last_update_time) * 0.001f);
        change_zoom(control_settings, m_zoom, zoom_delta, (update_context->get_milliseconds() - m_last_update_time) * 0.001f);
    }
    return handled;
}

void c_player_model_widget::change_yaw(
    s_cui_player_model_control_settings_definition const * control_settings,
    real start_yaw,
    real input_value,
    real delta_time)
{
    s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
    if (ui_globals != NULL && control_settings != NULL)
    {
        m_yaw = start_yaw;
        m_yaw += (input_value * control_settings->rotation_speed) * delta_time;
        if ((control_settings->maximum_rotation.yaw - control_settings->minimum_rotation.yaw) < k_2pi)
        {
            while (m_yaw > 180.0f)
            {
                m_yaw -= 360.0f;
            }
            while (m_yaw < -180.0f)
            {
                m_yaw += 360.0f;
            }

            m_yaw = PIN(
                m_yaw,
                control_settings->minimum_rotation.yaw * k_radians_to_degrees,
                control_settings->maximum_rotation.yaw * k_radians_to_degrees);
        }
    }
}

void c_player_model_widget::change_zoom(
    s_cui_player_model_control_settings_definition const * control_settings,
    real start_zoom,
    real input_value,
    real delta_time)
{
    s_user_interface_tag_globals const * ui_globals = user_interface_tag_globals_try_and_get();
    if (ui_globals != NULL && control_settings != NULL)
    {
        m_zoom = start_zoom;
        m_zoom += (input_value * control_settings->zoom_speed) * delta_time;
        m_zoom = PIN(m_zoom, 0.0f, 1.0f);
    }
}

void c_player_model_widget::get_settings(
    s_cui_player_model_camera_settings_definition const ** out_camera_settings,
    s_cui_player_model_control_settings_definition const ** out_control_settings) const
{
    long item_name = NONE;
    long group_name = NONE;
    long purchase_category_name = NONE;
    long default_name = m_default_view_name;
    long model_name = NONE;

    if (m_current_purchase_category != _purchase_category_none && m_current_piece != NONE)
    {
        s_purchasable_item_handle item_handle;
        if (m_current_base == NONE)
        {
            item_handle = cookie_purchase_get_top_level_item_handle(m_current_purchase_category, m_current_piece);
        }
        else
        {
            s_purchasable_family_handle family;
            family = cookie_purchase_get_family_handle(m_current_purchase_category, m_current_base);
            item_handle = cookie_purchase_get_family_item_handle(family, m_current_piece);
            s_cookie_purchase_family_definition const * family_def = cookie_purchase_family_get_definition(family);
            if (family_def != NULL)
            {
                group_name = family_def->display_name;
            }
        }
        s_cookie_purchase_definition const * item_definition = cookie_purchase_item_get_definition(item_handle);
        if (item_definition != NULL)
        {
            item_name = item_definition->display_name;
        }
    }

    if (m_current_purchase_category != _purchase_category_none)
    {
        purchase_category_name = cookie_purchase_get_string_id_for_purchase_category(m_current_purchase_category);
    }

    if (m_has_player_configuration)
    {
        switch (static_cast<e_player_model_choice>(m_player_configuration.client.appearance.player_model_choice))
        {
        case _player_model_choice_spartan:
            model_name = k_string_id_spartan_view;
            break;
        case _player_model_choice_elite:
            model_name = k_string_id_elite_view;
            break;
        }
    }

    get_settings(out_camera_settings, out_control_settings, item_name, group_name, purchase_category_name, default_name, model_name);
}

static void set_model_colors(
    long object_index,
    rgb_color const * primary,
    rgb_color const * secondary,
    rgb_color const * tertiary,
    rgb_color const * quaternary)
{
    if (object_index != NONE)
    {
        set_object_base_change_color_by_index(object_index, _object_change_color_primary, primary);
        set_object_base_change_color_by_index(object_index, _object_change_color_secondary, secondary);
        set_object_base_change_color_by_index(object_index, _object_change_color_tertiary, tertiary);
        set_object_base_change_color_by_index(object_index, _object_change_color_quaternary, quaternary);
    }
}

static void set_object_base_change_color_by_index(
    long object_index,
    e_object_change_color_index color_index,
    rgb_color const * color)
{
    assert_decomp(color!=NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\player_model_widget.cpp", 301);

    if (object_index != NONE)
    {
        e_object_type object_type = object_get_type(object_index);
        if (object_type == _object_type_biped)
        {
            bool changed = object_set_base_change_color_by_index(object_index, color_index, color);
        }
    }
}

static void set_model_colors(
    long object_index,
    s_player_appearance const * appearance,
    e_multiplayer_team team_index)
{
    assert_decomp(appearance!=NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\player_model_widget.cpp", 340);

    if (object_index != NONE)
    {
        rgb_color colors[4];
        game_engine_variant_get_player_and_team_colors(
            user_interface_squad_get_game_variant(),
            appearance->player_model_choice,
            team_index,
            false,
            appearance->change_color_index,
            colors);
        set_model_colors(object_index, &colors[0], &colors[1], &colors[2], &colors[3]);
    }
}
