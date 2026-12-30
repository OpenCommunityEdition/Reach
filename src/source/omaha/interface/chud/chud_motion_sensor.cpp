#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_motion_sensor.cpp"

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

#include "omaha\ai\ai_creatures.h"
#include "omaha\creatures\creature_definitions.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_time.h"
#include "omaha\game\game_player_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\chud\chud_equipment_effects.h"
#include "omaha\interface\chud\chud_globals_definitions.h"
#include "omaha\interface\chud\chud_megalo.h"
#include "omaha\interface\chud\chud_motion_sensor.h"
#include "omaha\interface\chud\chud_navpoints.h"
#include "omaha\items\equipment.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\action_system_internal.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_marking.inl"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

enum
{
    _object_type_mask_all = 0xFFFFFFFF,
    _object_type_mask_creature = FLAG(_object_type_creature)
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_chud_motion_sensor::c_chud_motion_sensor(void)
{
}

c_chud_motion_sensor::s_motion_sensor_history::s_motion_sensor_history(void)
{
}

c_chud_motion_sensor::s_motion_sensor_blip::s_motion_sensor_blip(void)
{
}

c_chud_motion_sensor::s_motion_sensor_scripted_ping::s_motion_sensor_scripted_ping(void)
{
}

void c_chud_motion_sensor::initialize(e_output_user_index user_index)
{
    m_user_index = user_index;
    invalidate();
    m_multiplayer_tracking_flags.clear();
}

void c_chud_motion_sensor::reset(void)
{
    if (chud_globals != NULL)
    {
        set_radar_distance(chud_globals->default_max_distance);
    }
    invalidate();
}

bool c_chud_motion_sensor::enemies_nearby(void)
{
    bool enemies_nearby = false;
    long player_index = player_mapping_get_player_by_output_user(m_user_index);
    if (player_index != NONE)
    {
        player_datum const * player = player_get(player_index);
        if (player->unit_index != NONE)
        {
            for (long tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
            {
                s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
                if (tracked_entity->tracked_object_index != NONE)
                {
                    object_datum const * object = static_cast<object_datum const *>(object_try_and_get_and_verify_type(tracked_entity->tracked_object_index, _object_type_mask_all));
                    if (object != NULL && TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()))
                    {
                        e_blip_type blip_type = object_get_blip_type(tracked_entity->tracked_object_index);
                        if (blip_type == _blip_type_enemy && tracked_entity->squared_distance < (this->m_radar_distance) * (this->m_radar_distance))
                        {
                            enemies_nearby = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    return enemies_nearby;
}

bool c_chud_motion_sensor::slow_moving_boardable_enemy_vehicles_nearby(void)
{
    bool result = false;
    if (m_player_index != NONE)
    {
        player_datum const * player = player_get(m_player_index);
        if (player->unit_index != NONE)
        {
            long tracked_entity_index;
            unit_datum const * player_unit = unit_get(player->unit_index);
            for (tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
            {
                s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
                if (tracked_entity->tracked_object_index != NONE)
                {
                    object_datum * object = static_cast<object_datum *>(object_try_and_get_and_verify_type(tracked_entity->tracked_object_index, _object_type_mask_all));
                    if (object != NULL && TEST_BIT(_object_type_mask_vehicle, object->object.m_object_identifier.get_type()))
                    {
                        unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
                        e_blip_type blip_type = object_get_blip_type(tracked_entity->tracked_object_index);
                        float const k_close_enough = 16.0f;
                        if (blip_type == _blip_type_enemy && tracked_entity->squared_distance < k_close_enough)
                        {
                            float const k_slow_enough = 1.5f;
                            vector3d velocity;
                            object_get_velocities(tracked_entity->tracked_object_index, &velocity, NULL);
                            float speed = magnitude3d(&velocity);
                            if (speed < k_slow_enough)
                            {
                                float cos_threshold = cos(k_degrees_to_radians * 30.0f);
                                vector3d player_to_unit;
                                vector_from_points3d(&player_unit->object.position, &unit->object.position, &player_to_unit);
                                normalize3d(&player_to_unit);
                                if (dot_product3d(&player_to_unit, &player_unit->object.forward) < cos_threshold)
                                {
                                    unit_definition const * unit_def = unit_definition_get(unit->definition_index);
                                    long seat_index;
                                    long seat_count = unit_def->unit.seats.count;
                                    for (seat_index = 0; seat_index < seat_count; seat_index++)
                                    {
                                        unit_seat * seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&unit_def->unit.seats, seat_index, sizeof(unit_seat)));
                                        if (seat->flags.test(_unit_seat_boarding_bit))
                                        {
                                            result = true;
                                            break;
                                        }
                                    }
                                    if (result)
                                    {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

bool c_chud_motion_sensor::should_use_3d_motion_tracker(e_output_user_index user_index)
{
    return chud_globals->motion_sensor_flags.test(s_chud_globals_definition::_motion_sensor_3d_bit);
}

bool c_chud_motion_sensor::relative_to_player_camera_space(e_output_user_index user_index)
{
    bool result = false;
    if (VALID_INDEX(user_index, k_number_of_output_users))
    {
        long unit_index = player_mapping_get_unit_by_output_user(user_index);
        if (unit_index != NONE)
        {
            result = !unit_is_in_specific_vehicle(unit_index, _vehicle_type_space_fighter);
        }
    }
    return result;
}

bool c_chud_motion_sensor::get_sensor_origin(real_point3d * sensor_origin)
{
    long unit_index = player_mapping_get_unit_by_output_user(m_user_index);
    bool result = false;
    if (unit_index != NONE)
    {
        object_get_position(unit_index, &m_sensor_origin);
        result = true;
    }
    return result;
}

void c_chud_motion_sensor::invalidate_tracked_entity(long tracked_entity_index)
{
    m_tracked_entities[tracked_entity_index].tracked_object_index = NONE;
}

void c_chud_motion_sensor::invalidate(void)
{
    for (long tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
    {
        invalidate_tracked_entity(tracked_entity_index);
    }
    for (long history_index = 0; history_index < k_history_count; history_index++)
    {
        m_histories[history_index].blip_count = 0;
    }
    for (long ping_index = 0; ping_index < k_max_scripted_pings_count; ping_index++)
    {
        m_scripted_pings[ping_index].duration = 0;
        m_scripted_pings[ping_index].start_time = 0;
    }
    m_recent_history_index = 0;
    m_player_index = NONE;
    m_radar_distance = 1.0f;
}

void c_chud_motion_sensor::object_get_position(long object_index, real_point3d * position)
{
    *position = object_get_node_matrix(object_index, 0)->position;
}

float c_chud_motion_sensor::get_gutter_distance_squared(long object_index)
{
    return (object_index != NONE && TEST_BIT(_object_type_mask_vehicle, object_get_type(object_index)))
        ? (this->m_vehicle_gutter_distance) * (this->m_vehicle_gutter_distance)
        : (this->m_gutter_distance) * (this->m_gutter_distance);
}

bool c_chud_motion_sensor::object_should_be_tracked(long object_index)
{
    bool result = false;
    object_datum const * tracked_object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_all));
    real_point3d object_origin;
    vector3d player_to_object;
    object_get_position(object_index, &object_origin);
    vector_from_points3d(&m_sensor_origin, &object_origin, &player_to_object);
    if (magnitude_squared3d(&player_to_object) < get_gutter_distance_squared(object_index))
    {
        if (TEST_BIT(_object_type_mask_equipment, tracked_object->object.m_object_identifier.get_type()))
        {
            if (equipment_is_active_noise_maker(object_index))
            {
                result = true;
            }
        }
        else if (TEST_BIT(_object_type_mask_creature, tracked_object->object.m_object_identifier.get_type()))
        {
            creature_definition const * creature_def = static_cast<creature_definition const *>(tag_get(CREATURE_DEFINITION_TAG, tracked_object->object.definition_index));
            result = !creature_def->creature.flags.test(_creature_definition_hide_on_motion_sensor_bit);
        }
        else
        {
            e_blip_type blip_type = object_get_blip_type(object_index);
            if (blip_type != _blip_type_none)
            {
                if (!game_is_campaign())
                {
                    switch (blip_type)
                    {
                    case _blip_type_self:
                    case _blip_type_friend:
                        result = m_multiplayer_tracking_flags.test(_track_moving_friendlies_bit) || m_multiplayer_tracking_flags.test(_track_stationary_friendlies_bit);
                        break;
                    case _blip_type_enemy:
                        result = m_multiplayer_tracking_flags.test(_track_moving_enemies_bit) || m_multiplayer_tracking_flags.test(_track_stationary_enemies_bit);
                        break;
                    case _blip_type_neutral:
                        result = m_multiplayer_tracking_flags.test(_track_moving_neutral_vehicles_bit);
                        break;
                    case _blip_type_fireteam:
                        result = true;
                        break;
                    case _blip_type_custom_onscreen:
                        result = false;
                        break;
                    case _blip_type_custom_offscreen:
                        result = false;
                        break;
                    case _blip_type_ping:
                        result = false;
                        break;
                    }
                }
                else
                {
                    result = true;
                }
            }
        }
    }
    if (tracked_object->object.flags.test(_object_hidden_bit))
    {
        result = false;
    }
    return result;
}

long c_chud_motion_sensor::new_tracked_entity(long object_index)
{
    long tracked_entity_index;
    float best_distance = 0.0f;
    long best_index = NONE;
    for (tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
    {
        s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
        if (tracked_entity->tracked_object_index != NONE)
        {
            if (tracked_entity->squared_distance > best_distance)
            {
                best_distance = tracked_entity->squared_distance;
                best_index = tracked_entity_index;
            }
        }
        else
        {
            best_index = tracked_entity_index;
            break;
        }
    }
    if (best_index == NONE)
    {
        generate_event(_event_warning, "CHUD sensor couldn't add new tracked entity");
        best_index = 0;
    }
    if (best_index != NONE)
    {
        object_datum const * object;
        s_motion_sensor_tracked_entity * entity = &m_tracked_entities[best_index];
        entity->tracked_object_index = object_index;
        entity->ping_timer = 0;
        entity->squared_distance = 0.0f;
        object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_all));
        if (game_is_multiplayer() && game_engine_has_teams() && TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()))
        {
            unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
            if (unit->unit.player_index != NONE && m_player_index != NONE)
            {
                player_datum const * player = player_get(unit->unit.player_index);
                if (player->recently_spawned_timer > 0 && !game_player_is_enemy(m_player_index, unit->unit.player_index))
                {
                    entity->ping_timer = game_tick_rate();
                }
            }
        }
    }
    return best_index;
}

void c_chud_motion_sensor::update_tracked_entity(long tracked_entity_index)
{
    s_motion_sensor_tracked_entity * tracked_entity = &m_tracked_entities[tracked_entity_index];
    real_point3d object_origin;
    object_get_origin_interpolated(tracked_entity->tracked_object_index, &object_origin);
    tracked_entity->squared_distance = distance_squared3d(&m_sensor_origin, &object_origin);
    if (tracked_entity->ping_timer > 0)
    {
        tracked_entity->ping_timer--;
    }
}

void c_chud_motion_sensor::update_user_properties(void)
{
    if (VALID_INDEX(m_user_index, k_number_of_output_users) && m_player_index != NONE)
    {
        player_datum const * player = player_get(m_player_index);
        float range_world_units;
        float range_meters = player->player_traits.get_const()->get_sensor_traits()->get_motion_tracker_range_meters();
        if (should_use_vehicle_3d_motion_tracker())
        {
            range_meters = chud_globals->vehicle_3d_motion_tracker_range;
        }
        range_world_units = range_meters * 0.328084f;
        set_radar_distance(range_world_units);
        e_motion_tracker_setting tracker_setting = player->player_traits.get_const()->get_sensor_traits()->get_motion_tracker_setting();
        bool can_track_moving_friendlies = false;
        bool track_enemies = false;
        bool show_stationary_friends = false;
        bool track_stationary_enemies = false;
        bool track_moving_vehicles = false;
        if (tracker_setting == _motion_tracker_unchanged)
        {
            tracker_setting = k_default_motion_tracker_setting;
        }
        m_multiplayer_tracking_flags.clear();
        switch (tracker_setting)
        {
        case _motion_tracker_moving_friendly_bipeds_moving_neutral_vehicles:
            can_track_moving_friendlies = true;
            track_moving_vehicles = true;
            break;
        case _motion_tracker_moving_bipeds_moving_vehicles:
            can_track_moving_friendlies = true;
            track_enemies = true;
            track_moving_vehicles = true;
            break;
        case _motion_tracker_all_bipeds_moving_vehicles:
            can_track_moving_friendlies = true;
            track_enemies = true;
            show_stationary_friends = true;
            track_stationary_enemies = true;
            track_moving_vehicles = true;
            break;
        default:
            break;
        }
        m_multiplayer_tracking_flags.set(_track_moving_friendlies_bit, can_track_moving_friendlies);
        m_multiplayer_tracking_flags.set(_track_moving_enemies_bit, track_enemies);
        m_multiplayer_tracking_flags.set(_track_stationary_friendlies_bit, show_stationary_friends);
        m_multiplayer_tracking_flags.set(_track_stationary_enemies_bit, track_stationary_enemies);
        m_multiplayer_tracking_flags.set(_track_moving_neutral_vehicles_bit, track_moving_vehicles);
    }
}

bool c_chud_motion_sensor::should_use_vehicle_3d_motion_tracker(void)
{
    return m_should_use_vehicle_3d_motion_tracker;
}

void c_chud_motion_sensor::update_scripted_pings(void)
{
    for (long ping_index = 0; ping_index < k_max_scripted_pings_count; ping_index++)
    {
        if (scripted_ping_valid(ping_index))
        {
            vector3d player_to_object;
            real_point3d object_world_position;
            s_motion_sensor_scripted_ping * scripted_ping = &m_scripted_pings[ping_index];
            euler_angles2d object_angles;
            float user_yaw_sine;
            float user_yaw_cosine;
            float target_yaw;
            vector3d object_facing;
            float user_yaw;
            object_get_position(scripted_ping->object_index, &object_world_position);
            unit_get_facing_vector(scripted_ping->object_index, &object_facing);
            euler_angles2d_from_vector3d(&object_angles, &object_facing);
            target_yaw = -(object_angles.yaw + k_half_pi);
            vector_from_points3d(&m_sensor_origin, &object_world_position, &player_to_object);
            user_yaw = -m_user_yaw;
            user_yaw_cosine = cosine(user_yaw);
            user_yaw_sine = sine(user_yaw);
            bool in_gutter = magnitude_squared2d(reinterpret_cast<vector2d const *>(&player_to_object)) < get_gutter_distance_squared(scripted_ping->object_index);
            bool within_radar = magnitude_squared2d(reinterpret_cast<vector2d const *>(&player_to_object)) < (this->m_radar_distance) * (this->m_radar_distance);
            if (!within_radar)
            {
                normalize2d(reinterpret_cast<vector2d *>(&player_to_object));
                scale_vector2d(reinterpret_cast<vector2d const *>(&player_to_object), m_radar_distance, reinterpret_cast<vector2d *>(&player_to_object));
            }
            set_real_point3d(
                &scripted_ping->position,
                (-player_to_object.i * user_yaw_cosine + player_to_object.j * user_yaw_sine) * m_oo_radar_distance,
                (player_to_object.i * user_yaw_sine + player_to_object.j * user_yaw_cosine) * m_oo_radar_distance,
                player_to_object.k * m_oo_radar_distance);
            scripted_ping->yaw = user_yaw - target_yaw;
            if (within_radar)
            {
                scripted_ping->blip_type = object_get_blip_type(scripted_ping->object_index);
                scripted_ping->blip_shape = _blip_shape_normal;
            }
            else if (in_gutter || chud_globals->motion_sensor_flags.test(s_chud_globals_definition::_motion_sensor_show_offscreen_blips_bit))
            {
                scripted_ping->blip_type = object_get_blip_type(scripted_ping->object_index);
                scripted_ping->blip_shape = _blip_shape_waypoint_offscreen;
            }
            else
            {
                scripted_ping->blip_type = _blip_type_none;
                scripted_ping->blip_shape = _blip_shape_none;
            }
        }
    }
}

void c_chud_motion_sensor::update_tracked_entities(bool find_new_objects)
{
    long tracked_entity_index;
    c_object_iterator<object_datum> iterator;
    s_object_marking_data * marking_handle = NULL;
    s_object_marking_data object_marking_state;
    if (find_new_objects)
    {
        marking_handle = object_marker_begin(&object_marking_state);
    }
    for (tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
    {
        s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
        if (tracked_entity->tracked_object_index != NONE)
        {
            object_datum const * object = static_cast<object_datum const *>(object_try_and_get_and_verify_type(tracked_entity->tracked_object_index, _object_type_mask_all));
            if (object != NULL && object_should_be_tracked(tracked_entity->tracked_object_index))
            {
                if (find_new_objects)
                {
                    object_mark(tracked_entity->tracked_object_index, marking_handle);
                }
                update_tracked_entity(tracked_entity_index);
            }
            else
            {
                invalidate_tracked_entity(tracked_entity_index);
            }
        }
    }
    if (find_new_objects)
    {

        iterator.begin(_object_type_mask_unit | _object_type_mask_equipment | _object_type_mask_creature, FLAG(_object_header_active_bit));
        while (iterator.next())
        {
            long object_index = iterator.get_index();
            if (object_unmarked(object_index, marking_handle) && object_should_be_tracked(object_index))
            {
                long new_tracked_entity_index = new_tracked_entity(object_index);
                if (new_tracked_entity_index != NONE)
                {
                    update_tracked_entity(new_tracked_entity_index);
                }
            }
        }
    }
    if (find_new_objects)
    {
        object_marker_end(marking_handle);
    }
}

bool c_chud_motion_sensor::entity_is_equipment(long tracked_entity_index)
{
    s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
    bool result = false;
    if (tracked_entity->tracked_object_index != NONE)
    {
        object_datum const * tracked_object = static_cast<object_datum const *>(object_get_and_verify_type(tracked_entity->tracked_object_index, _object_type_mask_all));
        if (TEST_BIT(_object_type_mask_equipment, tracked_object->object.m_object_identifier.get_type()))
        {
            result = true;
        }
    }
    return result;
}

long c_chud_motion_sensor::object_get_scripted_ping_time(long object_index)
{
    long result = 0;
    for (long ping_index = 0; ping_index < k_max_scripted_pings_count; ping_index++)
    {
        if (object_index == m_scripted_pings[ping_index].object_index)
        {
            result = result > m_scripted_pings[ping_index].start_time ? result : m_scripted_pings[ping_index].start_time;
        }
    }
    return result;
}

c_chud_motion_sensor::s_motion_sensor_blip * c_chud_motion_sensor::s_motion_sensor_history::create_new_blip(real_point3d const & position)
{
    s_motion_sensor_blip * result = NULL;
    if (blip_count < k_max_blips_per_history)
    {
        result = &blips[blip_count];
        blip_count++;
        result->position = position;
        result->squared_distance = magnitude_squared3d(reinterpret_cast<vector3d const *>(&position));
    }
    else
    {
        long best_blip_index = NONE;
        float best_distance_squared = 0.0f;
#line 733
        assert_tag_debug_untracked_jul_11_2011(733, blip_count==k_max_blips_per_history);
        for (long blip_index = 0; blip_index < k_max_blips_per_history; blip_index++)
        {
            if (best_distance_squared < blips[blip_index].squared_distance)
            {
                best_blip_index = blip_index;
                best_distance_squared = blips[blip_index].squared_distance;
            }
        }
        float new_distance_squared = magnitude_squared3d(reinterpret_cast<vector3d const *>(&position));
        if (best_distance_squared < new_distance_squared)
        {
            result = &blips[best_blip_index];
            result->position = position;
            result->squared_distance = new_distance_squared;
        }
    }
    return result;
}

bool c_chud_motion_sensor::entity_create_blip(long history_index, real_point3d const * position, float yaw)
{
    bool in_gutter;
    bool inside_radar;
    float unit_yaw;
    vector3d unit_vector;
    bool result = false;

    unit_vector = *global_zero_vector3d;
    unit_yaw = 0.0f;
    if (position != NULL)
    {
        vector_from_points3d(&m_sensor_origin, position, &unit_vector);
    }
    in_gutter = magnitude_squared2d(reinterpret_cast<vector2d const *>(&unit_vector)) < get_gutter_distance_squared(NONE);
    inside_radar = magnitude_squared2d(reinterpret_cast<vector2d const *>(&unit_vector)) < (this->m_radar_distance) * (this->m_radar_distance);
    {
        bool moving_enough = true;
        bool firing = false;
        bool is_pinging = false;
        bool throwing_grenades = false;
        if (firing || is_pinging || moving_enough || throwing_grenades)
        {
            float user_yaw_cosine = cosine(yaw);
            float user_yaw_sine = sine(yaw);
            if (!inside_radar)
            {
                normalize2d(reinterpret_cast<vector2d *>(&unit_vector));
                scale_vector2d(reinterpret_cast<vector2d const *>(&unit_vector), m_radar_distance, reinterpret_cast<vector2d *>(&unit_vector));
            }
            s_motion_sensor_blip * dest_blip = NULL;
            real_point3d blip_position;
            blip_position.x = (-unit_vector.i * user_yaw_cosine + unit_vector.j * user_yaw_sine) * m_oo_radar_distance;
            blip_position.y = (unit_vector.i * user_yaw_sine + unit_vector.j * user_yaw_cosine) * m_oo_radar_distance;
            blip_position.z = unit_vector.k * m_oo_radar_distance;
            dest_blip = m_histories[history_index].create_new_blip(blip_position);
            if (dest_blip != NULL)
            {
                dest_blip->yaw = yaw - unit_yaw;
                if (inside_radar)
                {
                    dest_blip->blip_type = _blip_type_enemy;
                    dest_blip->blip_size = _blip_size_normal;
                    dest_blip->blip_shape = _blip_shape_normal;
                    result = true;
                }
                else if (in_gutter)
                {
                    dest_blip->blip_type = _blip_type_enemy;
                    dest_blip->blip_size = _blip_size_normal;
                    dest_blip->blip_shape = _blip_shape_waypoint_offscreen;
                    result = true;
                }
            }
        }
    }
    return result;
}

bool c_chud_motion_sensor::entity_create_blip(long tracked_entity_index, long history_index, float yaw)
{
    bool result = false;
#line 836
    assert_tag_debug_untracked_jul_11_2011(836, tracked_entity_index!=NONE);
    s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
    if (tracked_entity->tracked_object_index != NONE)
    {
        bool in_gutter;
        bool within_radar;
        object_datum const * tracked_object = static_cast<object_datum const *>(object_get_and_verify_type(tracked_entity->tracked_object_index, _object_type_mask_all));
        float unit_yaw;
        vector3d unit_vector;
        bool unit_alive;
        real_point3d world_position;
        vector3d unit_forward;
        euler_angles2d facing_orientation;
        unit_vector = *global_zero_vector3d;
        // The tracked-entity path stores both the initial and computed yaw at stack offset 96
        // (0x84A08870 and 0x84A088CC) without reading either value.
        unit_yaw = 0.0f;
        object_get_position(tracked_entity->tracked_object_index, &world_position);
        vector_from_points3d(&m_sensor_origin, &world_position, &unit_vector);
        unit_get_facing_vector(tracked_entity->tracked_object_index, &unit_forward);
        euler_angles2d_from_vector3d(&facing_orientation, &unit_forward);
        unit_yaw = -(facing_orientation.yaw + k_half_pi);
        in_gutter = magnitude_squared2d(reinterpret_cast<vector2d const *>(&unit_vector)) < get_gutter_distance_squared(tracked_entity->tracked_object_index);
        within_radar = magnitude_squared2d(reinterpret_cast<vector2d const *>(&unit_vector)) < (this->m_radar_distance) * (this->m_radar_distance);
        unit_alive = !tracked_object->object.damage_flags.test(_object_dead_bit);
        if (unit_alive)
        {
            bool moving_enough = object_should_show_on_sensor(tracked_entity->tracked_object_index);
            bool pinging = tracked_entity->ping_timer > 0;
            bool firing = false;
            bool throwing_grenades = false;
            if (TEST_BIT(_object_type_mask_unit, tracked_object->object.m_object_identifier.get_type()))
            {
                unit_datum const * tracked_unit = reinterpret_cast<unit_datum const *>(tracked_object);
                if (tracked_unit->unit.primary_fire_timer > 0 || tracked_unit->unit.secondary_fire_timer > 0)
                {
                    firing = true;
                }
                long grenade_throw_state = unit_action_get_grenade_throw_state(tracked_entity->tracked_object_index);
                if (grenade_throw_state != 0 && grenade_throw_state != 3)
                {
                    throwing_grenades = true;
                }
            }
            if (pinging || firing || moving_enough || throwing_grenades)
            {
                float user_yaw_cosine = cosine(yaw);
                float user_yaw_sine = sine(yaw);
                if (!within_radar)
                {
                    normalize2d(reinterpret_cast<vector2d *>(&unit_vector));
                    scale_vector2d(reinterpret_cast<vector2d const *>(&unit_vector), m_radar_distance, reinterpret_cast<vector2d *>(&unit_vector));
                }
                s_motion_sensor_blip * dest_blip = NULL;
                real_point3d blip_position;
                blip_position.x = (-unit_vector.i * user_yaw_cosine + unit_vector.j * user_yaw_sine) * m_oo_radar_distance;
                blip_position.y = (unit_vector.i * user_yaw_sine + unit_vector.j * user_yaw_cosine) * m_oo_radar_distance;
                blip_position.z = unit_vector.k * m_oo_radar_distance;
                dest_blip = m_histories[history_index].create_new_blip(blip_position);
                if (dest_blip != NULL)
                {
                    if (within_radar)
                    {
                        dest_blip->blip_type = object_get_blip_type(tracked_entity->tracked_object_index);
                        dest_blip->blip_size = object_get_blip_size(tracked_entity->tracked_object_index);
                        dest_blip->blip_shape = _blip_shape_normal;
                        result = true;
                    }
                    else if (in_gutter)
                    {
                        dest_blip->blip_type = object_get_blip_type(tracked_entity->tracked_object_index);
                        dest_blip->blip_size = object_get_blip_size(tracked_entity->tracked_object_index);
                        dest_blip->blip_shape = _blip_shape_waypoint_offscreen;
                        result = true;
                    }
                    if (entity_should_ping(tracked_entity_index))
                    {
                        entity_create_ping_blip(history_index, dest_blip);
                    }
                }
            }
        }
    }
    return result;
}

bool c_chud_motion_sensor::create_custom_blip(real_point3d const * custom_point, s_motion_sensor_blip * dest_blip, float yaw)
{
    bool result = true;
    vector3d player_to_custom_point;
    vector_from_points3d(&m_sensor_origin, custom_point, &player_to_custom_point);
    bool inside = magnitude_squared2d(reinterpret_cast<vector2d const *>(&player_to_custom_point)) < (this->m_radar_distance) * (this->m_radar_distance);
    if (!inside)
    {
        normalize2d(reinterpret_cast<vector2d *>(&player_to_custom_point));
        scale_vector2d(reinterpret_cast<vector2d const *>(&player_to_custom_point), m_radar_distance, reinterpret_cast<vector2d *>(&player_to_custom_point));
    }
    float user_yaw_cosine = cosine(yaw);
    float user_yaw_sine = sine(yaw);
    dest_blip->position.x = (-player_to_custom_point.i * user_yaw_cosine + player_to_custom_point.j * user_yaw_sine) * m_oo_radar_distance;
    dest_blip->position.y = (player_to_custom_point.i * user_yaw_sine + player_to_custom_point.j * user_yaw_cosine) * m_oo_radar_distance;
    dest_blip->position.z = player_to_custom_point.k * m_oo_radar_distance;
    dest_blip->yaw = 0.0f;
    dest_blip->blip_type = inside ? _blip_type_custom_onscreen : _blip_type_custom_offscreen;
    dest_blip->blip_size = _blip_size_normal;
    dest_blip->blip_shape = inside ? _blip_shape_waypoint_onscreen : _blip_shape_waypoint_offscreen;
    return result;
}

bool c_chud_motion_sensor::entity_should_ping(long tracked_entity_index) const
{
    s_motion_sensor_tracked_entity const * tracked_entity = &m_tracked_entities[tracked_entity_index];
    return tracked_entity->ping_timer > 0 && tracked_entity->ping_timer % 6 == 0;
}

void c_chud_motion_sensor::entity_create_ping_blip(long history_index, s_motion_sensor_blip const * source_blip)
{
    s_motion_sensor_blip * dest_blip = m_histories[history_index].create_new_blip(*reinterpret_cast<real_point3d const *>(source_blip));
    if (dest_blip != NULL)
    {
        dest_blip->yaw = source_blip->yaw;
        dest_blip->blip_type = _blip_type_ping;
        dest_blip->blip_size = source_blip->blip_size;
        dest_blip->blip_shape = _blip_shape_ping;
    }
}

void c_chud_motion_sensor::build_new_history(c_chud_navpoint_manager const * navpoint_manager)
{
    long tracked_entity_index;
    long this_history_index = (m_recent_history_index + 1) % k_history_count;
    s_motion_sensor_history * this_history;
    c_chud_equipment_effect_manager * equip_effect_manager;
    float const camera_yaw = m_user_yaw;
    long navpoint_number;
    c_chud_navpoint_manager::s_managed_navpoint const * navpoint_info;
#line 1011
    assert_tag_debug_untracked_jul_11_2011(1011, VALID_INDEX(this_history_index, NUMBEROF(m_histories)));
    this_history = &m_histories[this_history_index];
    this_history->blip_count = 0;
    m_custom_blip_count = 0;
    for (navpoint_number = 0; navpoint_number < c_chud_navpoint_manager::k_managed_navpoint_count; navpoint_number++)
    {
        navpoint_info = &navpoint_manager->m_managed_navpoints[navpoint_number];
        if (navpoint_manager->m_managed_navpoint_states[navpoint_number].valid &&
            navpoint_info->navpoint.flags.test(_chud_navpoint_custom_blip_bit) &&
            VALID_INDEX(m_custom_blip_count, k_max_custom_blips_count))
        {
            if (create_custom_blip(&navpoint_info->navpoint.position_worldspace, &m_custom_blips[m_custom_blip_count], -camera_yaw))
            {
                m_custom_blip_alphas[m_custom_blip_count] = navpoint_info->navpoint.alpha;
                m_custom_blip_count++;
            }
        }
    }
    for (tracked_entity_index = 0; tracked_entity_index < k_max_tracked_entities_per_motion_sensor; tracked_entity_index++)
    {
        if (!entity_is_equipment(tracked_entity_index))
        {
            entity_create_blip(tracked_entity_index, this_history_index, -camera_yaw);
        }
    }
    equip_effect_manager = c_chud_equipment_effect_manager::get();
    for (long zone_index = 0; zone_index < c_chud_equipment_effect_manager::k_max_noisemaker_zones; zone_index++)
    {
        if (equip_effect_manager->noisemaker_zone_is_active(zone_index, &m_sensor_origin, false) &&
            equip_effect_manager->noisemaker_zone_should_affect_player(zone_index, m_player_index))
        {
            long blip_count = equip_effect_manager->noisemaker_zone_get_blip_count(zone_index);
            for (long blip_index = 0; blip_index < blip_count; blip_index++)
            {
                real_point3d blip_position;
                equip_effect_manager->noisemaker_zone_calculate_blip(zone_index, blip_index, &blip_position);
                entity_create_blip(this_history_index, &blip_position, -camera_yaw);
            }
        }
    }
    m_recent_history_index = this_history_index;
}

void c_chud_motion_sensor::update(bool find_new_objects, c_chud_navpoint_manager const * navpoint_manager)
{
    m_player_index = player_mapping_get_player_by_output_user(m_user_index);
    if (get_sensor_origin(&m_sensor_origin))
    {
        m_user_yaw = player_control_get_facing_angles(m_user_index)->yaw + k_half_pi;
        update_scripted_pings();
        update_tracked_entities(find_new_objects);
        build_new_history(navpoint_manager);
        long unit_index = player_get(m_player_index)->unit_index;
        if (unit_index != NONE)
        {
            m_should_use_vehicle_3d_motion_tracker =
                unit_is_in_specific_vehicle(unit_index, _vehicle_type_space_fighter) ||
                unit_is_in_specific_vehicle(unit_index, _vehicle_type_vtol);
        }
    }
    update_user_properties();
}

c_chud_motion_sensor::e_blip_type c_chud_motion_sensor::object_get_blip_type(long object_index)
{
    e_blip_type type = _blip_type_none;
    if (m_player_index != NONE && object_index != NONE)
    {
        player_datum const * player = player_get(m_player_index);
        c_game_team team_index = player->team;
        if (object_index == player->unit_index)
        {
            type = _blip_type_self;
        }
        else
        {
            object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_all));
            if (TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()))
            {
                unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
                c_game_team object_team;
                if (TEST_BIT(_object_type_mask_vehicle, unit->object.m_object_identifier.get_type()))
                {
                    if (unit->unit.actor_index != NONE)
                    {
                        object_team = unit->unit.team;
                    }
                    else if (unit->unit.weapon_control_unit_index != NONE)
                    {
                        unit_datum const * gunner = unit_get(unit->unit.weapon_control_unit_index);
                        object_team = gunner->unit.team;
                    }
                    else if (unit->unit.motion_control_unit_index != NONE)
                    {
                        unit_datum const * driver = unit_get(unit->unit.motion_control_unit_index);
                        object_team = driver->unit.team;
                    }
                }
                else
                {
                    object_team = unit->unit.team;
                }
                if (!object_team.is_valid())
                {
                    type = _blip_type_neutral;
                }
                else if (game_team_is_enemy(object_team, team_index))
                {
                    type = _blip_type_enemy;
                }
                else if (unit->unit.player_index != NONE && player->fireteam_index == player_get(unit->unit.player_index)->fireteam_index)
                {
                    type = _blip_type_fireteam;
                }
                else
                {
                    type = _blip_type_friend;
                }
            }
            else if (TEST_BIT(_object_type_mask_creature, object->object.m_object_identifier.get_type()))
            {
                creature_datum const * creature = reinterpret_cast<creature_datum const *>(object);
                if (!game_is_multiplayer())
                {
                    type = game_campaign_team_is_enemy(creature->campaign_team, team_index.get_campaign_team()) ? _blip_type_enemy : _blip_type_friend;
                }
                else
                {
                    type = _blip_type_none;
                }
            }
            else if (TEST_BIT(_object_type_mask_equipment, object->object.m_object_identifier.get_type()))
            {
                type = _blip_type_enemy;
            }
        }
    }
    return type;
}

c_chud_motion_sensor::e_blip_size c_chud_motion_sensor::object_get_blip_size(long object_index)
{
    e_blip_size result = _blip_size_normal;
    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_try_and_get_and_verify_type(object_index, _object_type_mask_all));
        if (object != NULL)
        {
            if (TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()))
            {
                unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
                unit_definition const * unit_def = unit_definition_get(unit->definition_index);
                result = static_cast<e_blip_size>(unit_def->unit.blip_type);
            }
            else if (TEST_BIT(_object_type_mask_creature, object->object.m_object_identifier.get_type()))
            {
                creature_datum const * creature = reinterpret_cast<creature_datum const *>(object);
                creature_definition const * creature_def = static_cast<creature_definition const *>(tag_get(CREATURE_DEFINITION_TAG, *reinterpret_cast<long const *>(creature)));
                result = static_cast<e_blip_size>(creature_def->creature.blip_type);
            }
        }
    }
    return result;
}

bool c_chud_motion_sensor::object_should_show_on_sensor(long object_index)
{
    bool const campaign = game_is_campaign();
    e_blip_type blip_type = object_get_blip_type(object_index);
    bool const show_even_if_stationary =
        !campaign &&
        ((blip_type == _blip_type_self && m_multiplayer_tracking_flags.test(_track_stationary_friendlies_bit)) ||
         (blip_type == _blip_type_friend && m_multiplayer_tracking_flags.test(_track_stationary_friendlies_bit)) ||
         (blip_type == _blip_type_enemy && m_multiplayer_tracking_flags.test(_track_stationary_enemies_bit)) ||
         (blip_type == _blip_type_fireteam));
    bool result;
    if (show_even_if_stationary)
    {
        result = true;
    }
    else
    {
        result = object_velocity_exceeds_threshold(object_index);
    }
    return result;
}

bool c_chud_motion_sensor::object_velocity_exceeds_threshold(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_all));
    float object_speed = 0.0f;
    bool moving_fast_enough = false;
    if (!object->object.physics_flags.test(_object_physics_at_rest_bit))
    {
        vector3d velocity;
        object_get_velocities(object_index, &velocity, NULL);
        if (velocity.k > 0.0f)
        {
            velocity.k *= chud_globals->up_movement_registration_percentage;
        }
        else if (velocity.k < 0.0f)
        {
            velocity.k *= chud_globals->down_movement_registration_percentage;
        }
        if (TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()) &&
            reinterpret_cast<unit_datum const *>(object)->unit.player_index != NONE &&
            reinterpret_cast<unit_datum const *>(object)->unit.flags.test(_unit_crouching_bit))
        {
            velocity.i *= 0.5f;
            velocity.j *= 0.5f;
        }
        object_speed = magnitude3d(&velocity);
    }
    if (TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()) &&
        reinterpret_cast<unit_datum const *>(object)->unit.player_index != NONE)
    {
        unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
        s_game_globals_player_information const * player_information = player_get_global_player_information(unit->unit.player_index);
        float const k_sneak_padding = 1.05f;
        if (object_speed >= k_sneak_padding * player_information->sneak_forward_speed)
        {
            moving_fast_enough = true;
        }
    }
    else
    {
        if (object_speed >= chud_globals->motion_sensor_velocity_threshold_non_players)
        {
            moving_fast_enough = true;
        }
    }
    return moving_fast_enough;
}

void c_chud_motion_sensor::set_radar_distance(float radar_distance)
{
    m_radar_distance = radar_distance;
    m_oo_radar_distance = radar_distance > 0.0f ? 1.0f / radar_distance : 0.0f;
    if (chud_globals != NULL)
    {
        m_gutter_distance = (1.0f + chud_globals->gutter_range) * radar_distance;
        m_vehicle_gutter_distance = (1.0f + chud_globals->vehicle_gutter_range) * radar_distance;
    }
    else
    {
        m_gutter_distance = radar_distance;
        m_vehicle_gutter_distance = radar_distance;
    }
}

bool c_chud_motion_sensor::scripted_ping_valid(long scripted_ping_index)
{
    return (game_time_get() - m_scripted_pings[scripted_ping_index].start_time) < m_scripted_pings[scripted_ping_index].duration;
}

void c_chud_motion_sensor::submit_scripted_ping(long object_index, long duration, float scale)
{
    long oldest_timestamp;
    long oldest_index = NONE;
    oldest_timestamp = 0x7FFFFFFF;
    for (long ping_index = 0; ping_index < k_max_scripted_pings_count; ping_index++)
    {
        if (!scripted_ping_valid(ping_index))
        {
            oldest_index = ping_index;
            oldest_timestamp = 0;
        }
        else if (m_scripted_pings[ping_index].start_time < oldest_timestamp)
        {
            oldest_index = ping_index;
            oldest_timestamp = m_scripted_pings[ping_index].start_time;
        }
    }
    if (oldest_index != NONE)
    {
        s_motion_sensor_scripted_ping * ping = &m_scripted_pings[oldest_index];
        ping->object_index = object_index;
        ping->start_time = game_time_get();
        ping->duration = duration;
        ping->scale = scale;
        ping->blip_size = object_get_blip_size(ping->object_index);
    }
}

/* ---------- private code */
