/* ---------- headers */

#include "omaha\objects\multiplayer_game_objects.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\collisions_simple.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\render\render_debug.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include <string.h>

/* ---------- constants */

#define MULTIPLAYER_GAME_OBJECTS_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\multiplayer_game_objects.cpp"

/* ---------- definitions */

/* ---------- prototypes */

static void multiplayer_object_calculate_sphere_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data);
static void multiplayer_object_calculate_cylinder_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data);
static void multiplayer_object_calculate_box_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data);
static bool point_in_multiplayer_object_sphere_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data);
static bool point_in_multiplayer_object_cylinder_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data);
static bool point_in_multiplayer_object_box_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data);

/* ---------- globals */

static bool g_render_debug_boundary;

/* ---------- public code */

void s_multiplayer_object_properties::set_team_designator(long object_index, e_multiplayer_team_designator new_team_designator)
{
    if (team_designator != new_team_designator)
    {
        e_multiplayer_team_designator old_team_designator = team_designator;
        current_game_engine()->multiplayer_object_before_team_change(object_index, new_team_designator);
        team_designator = new_team_designator;
        current_game_engine()->multiplayer_object_after_team_change(object_index, old_team_designator);
        simulation_action_object_update_multiplayer_properties(object_index, false);
    }
}

void s_multiplayer_object_properties::initialize_from_object_definition_and_scenario_placement(
    long definition_index,
    s_multiplayer_object_properties_definition const * object_definition,
    s_scenario_multiplayer_object_properties const * placement_data)
{
    assert_decomp(object_definition!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 118);

    megalo_label_index = NONE;
    flags = object_definition->flags;
    static_cast<c_enum_no_init<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> &>(type) = object_definition->type;
    boundary = *reinterpret_cast<s_multiplayer_object_boundary const *>(object_definition->boundary_data);
    remapping_policy = _object_remapping_default;
    teleporter_channel = _channel_first;
    teleporter_passability = object_definition->teleporter_passability;
    symmetric_placement = _game_engine_disregard_symmetry_for_placement;
    static_cast<c_flags_no_init<e_game_engine_type, unsigned char, 5, s_game_engine_type_string_resolver> &>(game_engine_flags) = object_definition->game_engine_flags;
    if (game_engine_flags.is_clear())
    {
        game_engine_flags.set_all();
    }
    if (placement_data != 0)
    {
        team_designator = placement_data->team_designator;
    }
    else
    {
        team_designator = _multiplayer_team_designator_none;
    }
    spawn_order = NONE;
    location_name_index = 0;
    quota_minimum = 0;
    quota_maximum = NONE;
    static_cast<c_enum_no_init<e_multiplayer_object_spawn_timer_type, char, 0, k_multiplayer_object_spawn_timer_type_count> &>(spawn_timer_type) = object_definition->default_spawn_timer_type;
    spawn_time = object_definition->default_spawn_time_seconds;
    abandonment_time = object_definition->default_abandoned_time_seconds;
    respawn_weight = object_definition->respawn_weight;
    respawn_weight_randomness = 0.0f;
    boundary_center_marker_name = object_definition->boundary_center_marker_name;
    spawned_object_marker_name = object_definition->spawned_object_marker_name;
    spawned_object_definition_index = object_definition->spawned_object_reference.index;
    boundary_material_name = object_definition->boundary_material_name;

    if (placement_data != 0)
    {
        flags.set(_unique_spawn_bit, placement_data->spawn_flags.test(_placement_unique_spawn_bit));
        flags.set(_not_initially_placed_bit, placement_data->spawn_flags.test(_placement_not_initially_placed_bit));
        flags.set(_multiplayer_object_data_flag_10, placement_data->spawn_flags.test(_placement_spawn_flag_2));
        flags.set(_multiplayer_object_data_flag_9, placement_data->spawn_flags.test(_placement_spawn_flag_3));

        static_cast<c_enum_no_init<e_multiplayer_object_remapping_policy, char, 0, k_multiplayer_object_remapping_policy_count> &>(remapping_policy) = placement_data->remapping_policy;
        teleporter_channel = placement_data->teleporter_channel;
        if (!placement_data->teleporter_passability.is_clear())
        {
            teleporter_passability = placement_data->teleporter_passability;
        }
        symmetric_placement = static_cast<e_game_engine_symmetric_placement>(placement_data->symmetric_placement);
        if (placement_data->game_engine_flags.valid() && !placement_data->game_engine_flags.is_clear())
        {
            static_cast<c_flags_no_init<e_game_engine_type, unsigned char, 5, s_game_engine_type_string_resolver> &>(game_engine_flags) = placement_data->game_engine_flags;
        }
        team_designator = placement_data->team_designator;
        spawn_order = placement_data->spawn_order;
        location_name_index = static_cast<unsigned char>(location_names_get_name_index_from_string_id(placement_data->location_name));
        quota_minimum = placement_data->quota_minimum;
        quota_maximum = placement_data->quota_maximum;
        if (placement_data->spawn_time_seconds > 0)
        {
            spawn_time = placement_data->spawn_time_seconds;
        }
        if (placement_data->abandoned_time_seconds != 0)
        {
            abandonment_time = placement_data->abandoned_time_seconds;
        }
        boundary.apply_override_settings(&placement_data->boundary);
        if (fabs(*reinterpret_cast<float const *>(&placement_data->respawn_weight)) > k_real_epsilon)
        {
            respawn_weight = *reinterpret_cast<float const *>(&placement_data->respawn_weight);
        }
    }

    boundary_shader_definition_index = object_definition->boundary_standard_shader_reference.index;
    opaque_boundary_shader_definition_index = object_definition->boundary_opaque_shader_reference.index;

    switch (boundary.shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
    {
        boundary_shader_definition_index = object_definition->sphere_boundary_standard_shader_reference.index != NONE
            ? object_definition->sphere_boundary_standard_shader_reference.index
            : boundary_shader_definition_index;
        opaque_boundary_shader_definition_index = object_definition->sphere_boundary_opaque_shader_reference.index != NONE
            ? object_definition->sphere_boundary_opaque_shader_reference.index
            : opaque_boundary_shader_definition_index;
    }
    break;
    case _multiplayer_object_boundary_shape_cylinder:
    {
        boundary_shader_definition_index = object_definition->cylinder_boundary_standard_shader_reference.index != NONE
            ? object_definition->cylinder_boundary_standard_shader_reference.index
            : boundary_shader_definition_index;
        opaque_boundary_shader_definition_index = object_definition->cylinder_boundary_opaque_shader_reference.index != NONE
            ? object_definition->cylinder_boundary_opaque_shader_reference.index
            : opaque_boundary_shader_definition_index;
    }
    break;
    case _multiplayer_object_boundary_shape_box:
    {
        boundary_shader_definition_index = object_definition->box_boundary_standard_shader_reference.index != NONE
            ? object_definition->box_boundary_standard_shader_reference.index
            : boundary_shader_definition_index;
        opaque_boundary_shader_definition_index = object_definition->box_boundary_opaque_shader_reference.index != NONE
            ? object_definition->box_boundary_opaque_shader_reference.index
            : opaque_boundary_shader_definition_index;
    }
    break;
    default:
        break;
    }

    validate_and_report(definition_index);
}

void s_multiplayer_object_properties::validate_and_report(long definition_index)
{
    if (!flags.valid())
    {
        generate_event(_event_warning, "objects: invalid multiplayer object flags #%ld object= %s", flags.get_unsafe(), tag_get_name(definition_index));
        flags.clear();
    }
    if (!VALID_INDEX(type, k_multiplayer_object_type_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object type #%ld object= %s", type, tag_get_name(definition_index));
        type = _multiplayer_object_type_ordinary;
    }
    if (!VALID_INDEX(boundary.shape, k_multiplayer_object_boundary_shape_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object shape #%ld object= %s", boundary.shape, tag_get_name(definition_index));
        boundary.initialize();
    }
    if (!VALID_INDEX(remapping_policy, k_multiplayer_object_remapping_policy_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object remapping #%ld object= %s", remapping_policy, tag_get_name(definition_index));
        remapping_policy = _object_remapping_default;
    }
    if (!VALID_INDEX(teleporter_channel, k_teleporter_channel_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object teleporter channel #%ld object= %s", teleporter_channel, tag_get_name(definition_index));
        teleporter_channel = _channel_first;
    }
    if (!teleporter_passability.valid())
    {
        generate_event(_event_warning, "objects: invalid multiplayer object teleporter passability flags #%ld object= %s", teleporter_passability.get_unsafe(), tag_get_name(definition_index));
        teleporter_passability.clear();
    }
    if (!VALID_INDEX(symmetric_placement, k_game_engine_symmetric_placement_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object game engine symmetric placement #%ld object= %s", symmetric_placement, tag_get_name(definition_index));
        symmetric_placement = _game_engine_disregard_symmetry_for_placement;
    }
    if (!game_engine_flags.valid())
    {
        generate_event(_event_warning, "objects: invalid multiplayer object game engine placement flags #%ld object= %s", game_engine_flags.get_unsafe(), tag_get_name(definition_index));
        game_engine_flags.clear();
    }
    if (!VALID_INDEX(team_designator, k_multiplayer_team_designator_count) && team_designator != _multiplayer_team_designator_none)
    {
        generate_event(_event_warning, "objects: invalid multiplayer object team designator #%ld object= %s", team_designator, tag_get_name(definition_index));
        team_designator = _multiplayer_team_designator_0;
    }
    if (!VALID_INDEX(spawn_timer_type, k_multiplayer_object_spawn_timer_type_count))
    {
        generate_event(_event_warning, "objects: invalid multiplayer object spawn timer type #%ld object= %s", spawn_timer_type, tag_get_name(definition_index));
        spawn_timer_type = _timer_starts_on_death;
    }
}

void multiplayer_get_spawn_object_position_and_facing(long object_index, real_point3d * position, float * facing)
{
    assert_decomp(position!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 321);
    assert_decomp(facing!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 322);

    real_matrix4x3 matrix;
    vector3d forward;
    vector3d up;
    euler_angles3d angles;

    multiplayer_get_spawn_object_position_and_facing_vectors(object_index, position, &forward, &up);
    matrix4x3_from_point_and_vectors(&matrix, position, &forward, &up);
    matrix4x3_rotation_to_angles(&matrix, &angles);
    *facing = angles.yaw;
}

void multiplayer_get_spawn_object_position_and_facing_vectors(long object_index, real_point3d * position, vector3d * forward, vector3d * up)
{
    assert_decomp(position!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 342);
    assert_decomp(forward!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 343);
    assert_decomp(up!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 344);

    s_multiplayer_object_properties const * multiplayer_object = static_cast<s_multiplayer_object_properties const *>(
        object_header_block_get(
            object_index,
            &static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF))->object.multiplayer));
    bool use_origin_position_and_facing = true;
    real_matrix4x3 matrix;

    if (multiplayer_object->spawned_object_marker_name != -1 && multiplayer_object->spawned_object_marker_name != 0)
    {
        object_marker marker;
        short marker_count = object_get_local_markers_by_string_id(object_index, multiplayer_object->spawned_object_marker_name, &marker, 1);
        if (marker_count > 0)
        {
            memcpy(&matrix, &marker.matrix, sizeof(matrix));
            use_origin_position_and_facing = false;
        }
    }

    if (use_origin_position_and_facing)
    {
        object_get_world_matrix(object_index, &matrix);
    }

    *position = matrix.origin;
    matrix4x3_transform_vector(&matrix, global_forward3d, forward);
    matrix4x3_transform_vector(&matrix, global_up3d, up);
}

bool point_in_multiplayer_object_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data)
{
    bool point_in_boundary = false;
    switch (geometry_data->shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
    {
        point_in_boundary = point_in_multiplayer_object_sphere_boundary(point, geometry_data);
    }
    break;
    case _multiplayer_object_boundary_shape_cylinder:
    {
        point_in_boundary = point_in_multiplayer_object_cylinder_boundary(point, geometry_data);
    }
    break;
    case _multiplayer_object_boundary_shape_box:
    {
        point_in_boundary = point_in_multiplayer_object_box_boundary(point, geometry_data);
    }
    break;
    default:
        break;
    }
    return point_in_boundary;
}

bool player_in_multiplayer_object_boundary(long player_index, s_multiplayer_object_boundary_geometry_data const * geometry_data)
{
    assert_decomp(geometry_data!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 423);

    bool player_inside_boundary = false;
    player_datum const * player = static_cast<player_datum const *>(datum_get(player_data, player_index));
    if (player->unit_index != NONE)
    {
        real_point3d collision_test_points[2];
        long point_count = 0;

        if (FLAG(object_get_type(player->unit_index)) & _object_type_mask_biped)
        {
            biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(player->unit_index, _object_type_mask_biped));
            real_point3d pill_position;
            float total_height;
            float radius;
            biped_get_physics_pill(player->unit_index, &pill_position, &radius, &total_height, _biped_pill_type_default);
            point_from_line3d(&pill_position, global_down3d, total_height, &collision_test_points[0]);
            point_from_line3d(&pill_position, global_up3d, biped->physics_height - total_height, &collision_test_points[1]);
            point_count = 2;
        }
        else
        {
            object_get_center_of_mass(player->unit_index, &collision_test_points[0]);
            point_count = 1;
        }

        for (long collision_test_point_index = 0; !player_inside_boundary && collision_test_point_index < point_count; collision_test_point_index++)
        {
            player_inside_boundary = point_in_multiplayer_object_boundary(&collision_test_points[collision_test_point_index], geometry_data);
        }
    }
    return player_inside_boundary;
}

void multiplayer_object_render_debug_boundary(s_multiplayer_object_boundary_geometry_data const * geometry_data, argb_color const * color)
{
    assert_decomp(geometry_data!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 516);
    assert_decomp(color!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 517);

    if (g_render_debug_boundary)
    {
        switch (geometry_data->shape)
        {
        case _multiplayer_object_boundary_shape_sphere:
        {
            render_debug_sphere(false, &geometry_data->boundary_transform.origin, geometry_data->width_or_radius, color);
        }
        break;
        case _multiplayer_object_boundary_shape_cylinder:
        {
            float const height_above = fabs(geometry_data->positive_height);
            float const height_below = fabs(geometry_data->negative_height);
            float const cylinder_height = height_above + height_below;

            vector3d height_vector;
            height_vector.i = 0.0f;
            height_vector.j = 0.0f;
            height_vector.k = cylinder_height;

            real_point3d base;
            base.x = 0.0f;
            base.y = 0.0f;
            base.z = -0.5f * cylinder_height;

            matrix4x3_transform_vector(&geometry_data->boundary_transform, &height_vector, &height_vector);
            matrix4x3_transform_point(&geometry_data->boundary_transform, &base, &base);

            render_debug_cylinder(false, &base, &height_vector, geometry_data->width_or_radius, color);
        }
        break;
        case _multiplayer_object_boundary_shape_box:
        {
            float const height_above = fabs(geometry_data->positive_height);
            float const height_below = fabs(geometry_data->negative_height);
            float const cube_height = height_above + height_below;
            float const centroid_vertical_offset = height_above - (cube_height * 0.5f);
            float const cube_width = fabs(geometry_data->width_or_radius);
            float const cube_length = fabs(geometry_data->box_length);

            real_rectangle3d bounds;
            bounds.x0 = cube_width * 0.5f;
            bounds.x1 = (-cube_width) * 0.5f;
            bounds.y0 = cube_length * 0.5f;
            bounds.y1 = (-cube_length) * 0.5f;
            bounds.z0 = height_above - centroid_vertical_offset;
            bounds.z1 = -height_below - centroid_vertical_offset;

            render_debug_box_outline_oriented(false, &bounds, &geometry_data->boundary_transform, color);
        }
        break;
        default:
            break;
        }
    }
}

void multiplayer_object_submit_boundary(s_multiplayer_object_boundary_geometry_data const * geometry_data, argb_color const * color, long object_index, unsigned long flags)
{
    long shader_index = NONE;
    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
        s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));
        if (multiplayer_properties != 0)
        {
            shader_index = multiplayer_properties->boundary_shader_definition_index;
        }
    }

    if (shader_index == NONE)
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        s_multiplayer_globals_definition * multiplayer_globals = static_cast<s_multiplayer_globals_definition *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, game_globals->multiplayer_globals.index));
        s_multiplayer_runtime_globals_definition * runtime = static_cast<s_multiplayer_runtime_globals_definition *>(tag_block_get_element_with_size(&multiplayer_globals->runtime, 0, sizeof(s_multiplayer_runtime_globals_definition)));
        shader_index = runtime->default_boundary_shader.index;
    }

    if (shader_index != NONE)
    {
        switch (geometry_data->shape)
        {
        case _multiplayer_object_boundary_shape_sphere:
        {
            c_rasterizer_dynamic_geometry::submit_implicit_sphere_transparent(
                shader_index,
                color,
                &geometry_data->boundary_transform,
                geometry_data->width_or_radius,
                static_cast<long>(flags));
        }
        break;
        case _multiplayer_object_boundary_shape_cylinder:
        {
            c_rasterizer_dynamic_geometry::submit_implicit_cylinder_transparent(
                shader_index,
                color,
                &geometry_data->boundary_transform,
                geometry_data->width_or_radius,
                geometry_data->positive_height,
                geometry_data->negative_height,
                static_cast<long>(flags));
        }
        break;
        case _multiplayer_object_boundary_shape_box:
        {
            c_rasterizer_dynamic_geometry::submit_implicit_box_transparent(
                shader_index,
                color,
                &geometry_data->boundary_transform,
                geometry_data->width_or_radius,
                geometry_data->box_length,
                geometry_data->positive_height,
                geometry_data->negative_height,
                static_cast<long>(flags));
        }
        break;
        default:
            break;
        }
    }
}

void multiplayer_object_calculate_boundary_geometry(long object_index, s_multiplayer_object_boundary_geometry_data * out_geometry_data, bool use_opaque_shader)
{
    assert_decomp(out_geometry_data!=NULL, MULTIPLAYER_GAME_OBJECTS_FILE, 664);

    memset(out_geometry_data, 0, sizeof(s_multiplayer_object_boundary_geometry_data));

    if (object_has_multiplayer_properties(object_index))
    {
        s_multiplayer_object_properties const * multiplayer_object = static_cast<s_multiplayer_object_properties const *>(
            object_header_block_get(
                object_index,
                &static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF))->object.multiplayer));
        multiplayer_object_calculate_boundary_geometry_from_properties(object_index, multiplayer_object, out_geometry_data, use_opaque_shader);
    }
    else
    {
        generate_event(_event_warning, "multiplayer: tried to calculate boundary geometry for an object with no multiplayer properties");
    }
}

void multiplayer_object_calculate_boundary_geometry_from_properties(long object_index, s_multiplayer_object_properties const * multiplayer_object, s_multiplayer_object_boundary_geometry_data * out_geometry_data, bool use_opaque_shader)
{
    assert_decomp(out_geometry_data, MULTIPLAYER_GAME_OBJECTS_FILE, 707);

    memset(out_geometry_data, 0, sizeof(s_multiplayer_object_boundary_geometry_data));

    out_geometry_data->shader_definition_index = use_opaque_shader
        ? multiplayer_object->opaque_boundary_shader_definition_index
        : multiplayer_object->boundary_shader_definition_index;
    *static_cast<s_multiplayer_object_boundary *>(out_geometry_data) = multiplayer_object->boundary;

    object_get_world_matrix(multiplayer_object_boundary_get_root_object(object_index), &out_geometry_data->boundary_transform);

    if (multiplayer_object->boundary_center_marker_name != -1 && multiplayer_object->boundary_center_marker_name != 0)
    {
        object_marker marker;
        short marker_count = object_get_local_markers_by_string_id(object_index, multiplayer_object->boundary_center_marker_name, &marker, 1);
        if (marker_count > 0)
        {
            out_geometry_data->boundary_transform.origin = marker.matrix.origin;
        }
    }

    out_geometry_data->boundary_transform.scale = 1.0f;

    if (multiplayer_object->flags.test(_multiplayer_object_fixed_boundary_orientation_bit))
    {
        out_geometry_data->boundary_transform.forward = *global_forward3d;
        out_geometry_data->boundary_transform.left = *global_left3d;
        out_geometry_data->boundary_transform.up = *global_up3d;
    }

    if (out_geometry_data->shape == _multiplayer_object_boundary_shape_unused)
    {
        object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
        s_object_definition * definition = static_cast<s_object_definition *>(tag_get('obje', object->object.definition_index));
        if (object_definition_has_multiplayer_properties(reinterpret_cast<object_definition const *>(definition)))
        {
            s_multiplayer_object_properties_definition * mp_def = static_cast<s_multiplayer_object_properties_definition *>(tag_block_get_element_with_size(&definition->multiplayer_object, 0, sizeof(s_multiplayer_object_properties_definition)));
            *static_cast<s_multiplayer_object_boundary *>(out_geometry_data) = *reinterpret_cast<s_multiplayer_object_boundary const *>(mp_def->boundary_data);
        }
    }

    switch (out_geometry_data->shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
    {
        multiplayer_object_calculate_sphere_boundary_geometry(out_geometry_data, out_geometry_data);
    }
    break;
    case _multiplayer_object_boundary_shape_cylinder:
    {
        multiplayer_object_calculate_cylinder_boundary_geometry(out_geometry_data, out_geometry_data);
    }
    break;
    case _multiplayer_object_boundary_shape_box:
    {
        multiplayer_object_calculate_box_boundary_geometry(out_geometry_data, out_geometry_data);
    }
    break;
    default:
        break;
    }
}

long multiplayer_object_boundary_get_root_object(long object_index)
{
    long root_object_index = object_index;
    if (FLAG(object_get_type(object_index)) & (_object_type_mask_weapon | _object_type_mask_equipment))
    {
        s_item_datum_layout * item = static_cast<s_item_datum_layout *>(object_get_and_verify_type(object_index, _object_type_mask_weapon | _object_type_mask_equipment));
        if (item->inventory_unit_index != NONE)
        {
            root_object_index = item->inventory_unit_index;
        }
    }
    return root_object_index;
}

void debug_multiplayer_object_boundary_geometry(bool enable)
{
    g_render_debug_boundary = enable;
}

bool multiplayer_object_can_be_used_by_designator(e_multiplayer_team_designator object_team_designator, e_multiplayer_team_designator team_designator)
{
    bool can_use = object_team_designator == _multiplayer_team_designator_8
        || team_designator == _multiplayer_team_designator_8
        || object_team_designator == team_designator;
    return can_use;
}

bool multiplayer_object_can_be_used_by_team(e_multiplayer_team_designator object_team_designator, char team_override, e_multiplayer_team team, long team_index)
{
    bool can_use = multiplayer_object_can_be_used_by_designator(object_team_designator, game_engine_team_index_to_team_designator(team))
        && (team_override == 0 || (team_override - 1) == team_index);
    return can_use;
}

/* ---------- private code */

static void multiplayer_object_calculate_sphere_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data)
{
    geometry_data->bounding_sphere_radius = boundary->width_or_radius;
}

static void multiplayer_object_calculate_cylinder_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data)
{
    float const height_above = fabs(boundary->positive_height);
    float const height_below = fabs(boundary->negative_height);
    vector3d centroid_vertical_offset_vector;
    float const cylinder_height = height_above + height_below;
    float const centroid_vertical_offset = height_above - (cylinder_height * 0.5f);
    vector2d radial;
    float const radius = boundary->width_or_radius;

    matrix4x3_transform_vector(&geometry_data->boundary_transform, global_up3d, &centroid_vertical_offset_vector);
    point_from_line3d(&geometry_data->boundary_transform.origin, &centroid_vertical_offset_vector, centroid_vertical_offset, &geometry_data->boundary_transform.origin);

    geometry_data->positive_height = cylinder_height * 0.5f;
    geometry_data->negative_height = cylinder_height * 0.5f;

    radial.i = radius;
    radial.j = cylinder_height * 0.5f;
    geometry_data->bounding_sphere_radius = magnitude2d(&radial);
}

static void multiplayer_object_calculate_box_boundary_geometry(s_multiplayer_object_boundary const * boundary, s_multiplayer_object_boundary_geometry_data * geometry_data)
{
    float const height_above = fabs(boundary->positive_height);
    float const height_below = fabs(boundary->negative_height);
    vector3d centroid_vertical_offset_vector;
    float const cube_height = height_above + height_below;
    float const centroid_vertical_offset = height_above - (cube_height * 0.5f);
    float const cube_width = fabs(boundary->width_or_radius);
    vector3d radial;
    float const cube_length = fabs(boundary->box_length);

    matrix4x3_transform_vector(&geometry_data->boundary_transform, global_up3d, &centroid_vertical_offset_vector);
    point_from_line3d(&geometry_data->boundary_transform.origin, &centroid_vertical_offset_vector, centroid_vertical_offset, &geometry_data->boundary_transform.origin);

    geometry_data->positive_height = cube_height * 0.5f;
    geometry_data->negative_height = cube_height * 0.5f;

    radial.i = cube_width * 0.5f;
    radial.j = cube_length * 0.5f;
    radial.k = cube_height * 0.5f;
    geometry_data->bounding_sphere_radius = magnitude3d(&radial);
}

static bool point_in_multiplayer_object_sphere_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data)
{
    return collision_point_in_sphere(point, &geometry_data->boundary_transform.origin, geometry_data->bounding_sphere_radius);
}

static bool point_in_multiplayer_object_cylinder_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data)
{
    bool point_inside_boundary;
    if (collision_point_in_sphere(point, &geometry_data->boundary_transform.origin, geometry_data->bounding_sphere_radius))
    {
        point_inside_boundary = collision_point_in_cylinder(
            point,
            &geometry_data->boundary_transform,
            geometry_data->width_or_radius,
            geometry_data->positive_height + fabs(geometry_data->negative_height),
            0);
    }
    else
    {
        point_inside_boundary = false;
    }
    return point_inside_boundary;
}

static bool point_in_multiplayer_object_box_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data)
{
    bool point_inside_boundary;
    if (collision_point_in_sphere(point, &geometry_data->boundary_transform.origin, geometry_data->bounding_sphere_radius))
    {
        point_inside_boundary = collision_point_in_box(
            point,
            &geometry_data->boundary_transform,
            geometry_data->width_or_radius,
            geometry_data->box_length,
            geometry_data->positive_height + fabs(geometry_data->negative_height));
    }
    else
    {
        point_inside_boundary = false;
    }
    return point_inside_boundary;
}
