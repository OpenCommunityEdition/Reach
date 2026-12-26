/* ---------- headers */

#include <string.h>

#include "omaha\units\vehicle_engine.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\physics\havok_vehicle_physics_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\vehicle_engine_definitions.h"
#include "omaha\units\vehicle_utilities.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_engine.cpp"

/* ---------- constants */

static float const k_vehicle_engine_shift_duration = 0.45f;
static float const k_vehicle_engine_clutch_duration = 0.05f;
static float const k_vehicle_engine_load_transition_time = 0.022f;

/* ---------- definitions */

/* ---------- prototypes */

static float vehicle_get_torque_from_angular_velocity(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, short gear, float angular_velocity, float throttle);
static float vehicle_get_torque_from_torque_curve_definition(s_vehicle_engine_definition const * engine_definition, float angular_velocity, s_toruqe_curve_definition const * torque_definition);
static void load_and_cruise_update(long object_index, s_vehicle_engine_definition const * engine_definition);

/* ---------- globals */

/* ---------- public code */

void vehicle_engine_reset(s_vehicle_engine * engine)
{
    assert_tag_debug_untracked_jul_11_2011(40, engine!=NULL);
    memset(engine, 0, sizeof(*engine));
    engine->gear = _vehicle_gear_parking;
    engine->desired_gear = _vehicle_gear_none;
}

void vehicle_engine_deplete_function_variables(s_vehicle_engine * engine)
{
    engine->gear = NONE;
    vehicle_degrade_variable(&engine->engine_angular_velocity);
}

float vehicle_get_gear_ratio(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, short gear)
{
    float gear_ratio = 0.0f;

    switch (gear)
    {
    case _vehicle_gear_parking:
        gear_ratio = 0.0f;
        break;

    default:
        if (VALID_INDEX(gear, engine_definition->gears.count))
        {
            s_vehicle_gear_definition const * gear_definition = static_cast<s_vehicle_gear_definition const *>(
                tag_block_get_element_with_size(&engine_definition->gears, gear, sizeof(s_vehicle_gear_definition)));
            gear_ratio = gear_definition->gear_ratio;
        }
        break;
    }

    return gear_ratio;
}

float vehicle_engine_get_rpm_function_scale(s_vehicle_engine const * engine)
{
    float scale = 1.0f;
    if (game_ticks_to_seconds(static_cast<float>(engine->shift_counter)) < k_vehicle_engine_shift_duration)
    {
        scale = game_ticks_to_seconds(static_cast<float>(engine->shift_counter)) / k_vehicle_engine_shift_duration;
        scale = (scale < 0.5f) ? (1.0f - scale * 2.0f) : ((scale - 0.5f) * 2.0f);
        scale = 0.5f + 0.5f * scale;
    }
    return scale;
}

short vehicle_engine_get_desired_gear(
    s_vehicle_engine const * engine,
    s_vehicle_engine_definition const * engine_definition,
    float input_throttle,
    bool is_braking,
    bool has_driver,
    bool only_consider_parking_brake)
{
    short desired_gear = engine->gear;
    if (engine_definition->engine_max_angular_velocity >= k_valid_real_epsilon)
    {
        float const throttle = is_braking ? 0.0f : input_throttle;
        float const angular_velocity = engine->engine_angular_velocity;
        float const angular_velocity_scale = PIN(angular_velocity / engine_definition->engine_max_angular_velocity, 0.0f, 1.0f);
        if (throttle == 0.0f)
        {
            float const k_ghost_ride_time = 1.0f;
            if (angular_velocity < 0.25f * engine_definition->engine_max_angular_velocity ||
                (!has_driver && game_ticks_to_seconds(static_cast<float>(engine->ticks_in_gear)) > k_ghost_ride_time))
            {
                desired_gear = _vehicle_gear_parking;
            }
        }
        else if (!only_consider_parking_brake)
        {
            if (throttle < 0.0f)
            {
                if (!is_braking)
                {
                    desired_gear = _vehicle_gear_reverse;
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(179, throttle>0.0f);
                if (engine->gear < _vehicle_gear_1st)
                {
                    if (!is_braking)
                    {
                        desired_gear = _vehicle_gear_1st;
                    }
                }
                else if (VALID_INDEX(engine->gear, engine_definition->gears.count))
                {
                    s_vehicle_gear_definition const * vehicle_gear = static_cast<s_vehicle_gear_definition const *>(
                        tag_block_get_element_with_size(&engine_definition->gears, engine->gear, sizeof(s_vehicle_gear_definition)));
                    if (game_ticks_to_seconds(static_cast<float>(engine->ticks_above_shift_threshold)) > vehicle_gear->minimum_time_above_theshold_to_upshift &&
                        throttle >= angular_velocity_scale &&
                        angular_velocity_scale > vehicle_gear->up_shift_engine_scale)
                    {
                        assert_tag_debug_untracked_jul_11_2011(196, engine->gear>=_vehicle_gear_1st);
                        desired_gear = static_cast<short>(PIN(engine->gear + 1, _vehicle_gear_1st, engine_definition->gears.count - 1));
                    }
                    if (game_ticks_to_seconds(static_cast<float>(engine->ticks_below_shift_threshold)) > vehicle_gear->minimum_time_below_theshold_to_downshift &&
                        angular_velocity_scale < vehicle_gear->down_shift_engine_scale)
                    {
                        assert_tag_debug_untracked_jul_11_2011(205, engine->gear>=_vehicle_gear_1st);
                        desired_gear = static_cast<short>(desired_gear <= 0 ? _vehicle_gear_1st : PIN(engine->gear - 1, _vehicle_gear_1st, engine_definition->gears.count - 1));
                    }
                }
                else
                {
                    desired_gear = _vehicle_gear_parking;
                }
            }
        }
    }
    return desired_gear;
}

void vehicle_engine_update(
    long object_index,
    s_vehicle_engine * engine,
    s_vehicle_engine_definition const * engine_definition,
    float input_throttle,
    short desired_gear,
    bool is_braking)
{
    if (engine_definition->engine_max_angular_velocity > k_valid_real_epsilon)
    {
        bool const clutching = engine->clutch_in_ticks != 0;
        float const throttle = (clutching || is_braking) ? 0.0f : input_throttle;
        float const gear_ratio = vehicle_get_gear_ratio(engine, engine_definition, engine->gear);
        float const angular_velocity = PIN(engine->engine_angular_velocity, -0.5f * engine_definition->engine_max_angular_velocity, 1.5f * engine_definition->engine_max_angular_velocity);
        float const angular_velocity_scale = angular_velocity / engine_definition->engine_max_angular_velocity;
        bool const switching_transmission_direction = desired_gear != _vehicle_gear_none && (desired_gear >= _vehicle_gear_1st) != (engine->gear >= _vehicle_gear_1st);
        bool shifted = false;

        engine->cruising_to_loaded_transition += (throttle - angular_velocity_scale) * (game_tick_length() / k_vehicle_engine_load_transition_time);
        engine->cruising_to_loaded_transition = PIN(engine->cruising_to_loaded_transition, 0.0f, 1.0f);
        engine->shift_counter = static_cast<unsigned char>(MIN(engine->shift_counter + 1, BYTE_MAX - 1));

        if (switching_transmission_direction || (engine->gear == _vehicle_gear_parking && desired_gear != engine->gear))
        {
            shifted = engine->gear != desired_gear;
            engine->gear = static_cast<char>(desired_gear);
            engine->desired_gear = _vehicle_gear_none;
            engine->ticks_in_gear = 0;
            engine->ticks_above_shift_threshold = 0;
            engine->ticks_below_shift_threshold = 0;
            engine->clutch_in_ticks = 0;
        }
        else if (engine->desired_gear != _vehicle_gear_none || desired_gear != engine->gear)
        {
            long clutch_shift_ticks = static_cast<long>(k_vehicle_engine_clutch_duration * game_tick_rate());
            clutch_shift_ticks = MAX(clutch_shift_ticks, 1);
            if (engine->clutch_in_ticks == 0)
            {
                engine->desired_gear = static_cast<char>(desired_gear);
                engine->clutch_in_ticks = 1;
            }
            else if (engine->clutch_in_ticks == clutch_shift_ticks)
            {
                assert_tag_debug_untracked_jul_11_2011(310, engine->desired_gear != _vehicle_gear_none);
                shifted = engine->gear != desired_gear;
                engine->gear = engine->desired_gear;
                engine->desired_gear = _vehicle_gear_none;
                engine->ticks_in_gear = 0;
                engine->ticks_above_shift_threshold = 0;
                engine->ticks_below_shift_threshold = 0;
                engine->clutch_in_ticks = 0;
                if (game_ticks_to_seconds(static_cast<float>(engine->shift_counter)) > k_vehicle_engine_shift_duration)
                {
                    engine->shift_counter = 0;
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(326, IN_RANGE_INCLUSIVE(engine->clutch_in_ticks, 0, clutch_shift_ticks-1));
                engine->clutch_in_ticks++;
            }
        }
        else
        {
            engine->clutch_in_ticks = 0;
            engine->ticks_in_gear = static_cast<unsigned char>(MIN(engine->ticks_in_gear + 1, BYTE_MAX));
            if (engine->gear >= 0 && VALID_INDEX(engine->gear, engine_definition->gears.count))
            {
                s_vehicle_gear_definition const * vehicle_gear = static_cast<s_vehicle_gear_definition const *>(
                    tag_block_get_element_with_size(&engine_definition->gears, engine->gear, sizeof(s_vehicle_gear_definition)));
                if (angular_velocity_scale > vehicle_gear->up_shift_engine_scale)
                {
                    engine->ticks_above_shift_threshold = static_cast<unsigned char>(MIN(engine->ticks_above_shift_threshold + 1, BYTE_MAX));
                }
                else
                {
                    engine->ticks_above_shift_threshold = 0;
                }
                if (angular_velocity_scale < vehicle_gear->down_shift_engine_scale)
                {
                    engine->ticks_below_shift_threshold = static_cast<unsigned char>(MIN(engine->ticks_below_shift_threshold + 1, BYTE_MAX));
                }
                else
                {
                    engine->ticks_below_shift_threshold = 0;
                }
            }
        }

        load_and_cruise_update(object_index, engine_definition);
        vehicle_engine_debug(object_index, engine, engine_definition, throttle, angular_velocity);

        if (engine->gear >= 0)
        {
            assert_tag_debug_untracked_jul_11_2011(367, engine_definition->engine_moment > k_real_epsilon);
            float const engine_torque = vehicle_get_torque_from_angular_velocity(engine, engine_definition, engine->gear, engine->engine_angular_velocity, throttle);
            float const ground_torque = gear_ratio * engine->torque_from_wheels;
            float const delta_angular_velocity = (engine_torque + ground_torque) / engine_definition->engine_moment * game_tick_length();
            engine->engine_angular_velocity += delta_angular_velocity;
            engine->engine_angular_velocity = PIN(engine->engine_angular_velocity, 0.05f * engine_definition->engine_max_angular_velocity, 1.3f * engine_definition->engine_max_angular_velocity);
        }
        else
        {
            engine->engine_angular_velocity = engine->engine_angular_velocity * 0.95f;
        }

        if (shifted && engine_definition->gear_shift_sound.index != NONE)
        {
            object_impulse_sound_new(object_index, engine_definition->gear_shift_sound.index, NONE, global_origin3d, global_forward3d, 1.0f);
        }
    }

    if (engine->gear == _vehicle_gear_reverse)
    {
        engine->in_reverse = true;
    }
    else if (engine->gear >= _vehicle_gear_1st)
    {
        engine->in_reverse = false;
    }
}

void vehicle_engine_post_physics_update(s_vehicle_engine * engine, s_vehicle_engine_definition const * engine_definition, s_havok_vehicle_physics_instance const * instance)
{
    bool on_ground = false;

    engine->torque_from_wheels = instance->wheel_total_frictional_torque;

    for (long friction_point_index = 0; friction_point_index < instance->physics->friction_points.count; friction_point_index++)
    {
        if (instance->friction_points[friction_point_index].on_ground)
        {
            on_ground = true;
            break;
        }
    }

    if (!on_ground)
    {
        engine->ticks_above_shift_threshold = 0;
    }
}

float vehicle_engine_get_wheel_ground_speed(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition)
{
    float speed = engine->engine_angular_velocity * vehicle_get_gear_ratio(engine, engine_definition, engine->gear);
    return speed;
}

void vehicle_engine_debug(long object_index, s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, float throttle, float angular_velocity)
{
    if (debug_objects && debug_objects_vehicle_engines && object_is_or_contains_player(object_index) && engine->gear >= 0)
    {
        float const gear_ratio = vehicle_get_gear_ratio(engine, engine_definition, engine->gear);
        output_message_block_begin();
        assert_tag_debug_untracked_jul_11_2011(454, engine_definition->engine_moment > k_real_epsilon);
        float const engine_torque = vehicle_get_torque_from_angular_velocity(engine, engine_definition, engine->gear, engine->engine_angular_velocity, throttle);
        float const ground_torque = gear_ratio * engine->torque_from_wheels;
        output_message("gear %d, engine torque %.2f, ground torque %.2f", engine->gear, engine_torque, ground_torque);
        output_message("engine angular velocity %.2f", engine->engine_angular_velocity);

        for (long index = 0; index < engine_definition->load_and_cruise_sound.count; index++)
        {
            object_datum * object;
            s_load_and_cruise_block const * load_and_cruise;
            s_object_looping_sound * sound_block;
            long count;
            s_object_looping_sound * looping_sound;

            object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
            sound_block = static_cast<s_object_looping_sound *>(
                object_header_block_get_with_count(object_index, &object->object.looping_sounds, sizeof(s_object_looping_sound), &count));
            load_and_cruise = static_cast<s_load_and_cruise_block const *>(
                tag_block_get_element_with_size(&engine_definition->load_and_cruise_sound, index, sizeof(s_load_and_cruise_block)));
            looping_sound = NULL;
            if (load_and_cruise->attachment_index >= 0 && load_and_cruise->attachment_index < count)
            {
                looping_sound = &sound_block[load_and_cruise->attachment_index];
            }
            if (looping_sound && looping_sound->state == 1u && looping_sound->index != NONE)
            {
                bool alternate = game_looping_sound_get_alternate(looping_sound->index);
                output_message("engine load: %s", alternate ? "loaded" : "cruise");
            }
        }
        output_message_block_end();
    }
}

/* ---------- private code */

static float vehicle_get_torque_from_angular_velocity(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, short gear, float angular_velocity, float throttle)
{
    float torque = 0.0f;
    if (VALID_INDEX(gear, engine_definition->gears.count))
    {
        s_vehicle_gear_definition const * vehicle_gear = static_cast<s_vehicle_gear_definition const *>(
            tag_block_get_element_with_size(&engine_definition->gears, gear, sizeof(s_vehicle_gear_definition)));
        float const loading_torque = vehicle_get_torque_from_torque_curve_definition(engine_definition, angular_velocity, &vehicle_gear->loaded);
        float const cruising_torque = vehicle_get_torque_from_torque_curve_definition(engine_definition, angular_velocity, &vehicle_gear->cruising);
        assert_tag_debug_untracked_jul_11_2011(115, IN_RANGE_INCLUSIVE(engine->cruising_to_loaded_transition, 0.0f, 1.0f));
        torque = (1.0f - engine->cruising_to_loaded_transition) * cruising_torque + engine->cruising_to_loaded_transition * loading_torque;
    }
    return torque;
}

static float vehicle_get_torque_from_torque_curve_definition(s_vehicle_engine_definition const * engine_definition, float angular_velocity, s_toruqe_curve_definition const * torque_definition)
{
    float torque = 0.0f;
    if (!realcmp(engine_definition->engine_max_angular_velocity, 0.0f))
    {
        float normalized_velocity = angular_velocity / engine_definition->engine_max_angular_velocity;
        normalized_velocity = PIN(normalized_velocity, 0.0f, 1.0f);
        // Runtime torque curves store an opaque function in the 20-byte tag field.
        typedef c_opaque_data<c_function_definition, 20, 4> t_torque_function;
        torque = reinterpret_cast<t_torque_function const *>(torque_definition)->get_const()->evaluate_scalar(normalized_velocity, 0.0f);
    }
    return torque;
}

static void load_and_cruise_update(long object_index, s_vehicle_engine_definition const * engine_definition)
{
    for (long index = 0; index < engine_definition->load_and_cruise_sound.count; index++)
    {
        object_datum * object;
        s_load_and_cruise_block const * load_and_cruise;
        s_object_looping_sound * sound_block;
        long count;

        object = static_cast<object_datum *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
        sound_block = static_cast<s_object_looping_sound *>(
            object_header_block_get_with_count(object_index, &object->object.looping_sounds, sizeof(s_object_looping_sound), &count));
        load_and_cruise = static_cast<s_load_and_cruise_block const *>(
            tag_block_get_element_with_size(&engine_definition->load_and_cruise_sound, index, sizeof(s_load_and_cruise_block)));
        if (load_and_cruise->attachment_index >= 0 && load_and_cruise->attachment_index < count)
        {
            s_object_looping_sound * sound = &sound_block[load_and_cruise->attachment_index];
            if (sound->state == 1u)
            {
                long sound_index = sound->index;
                if (sound_index != NONE)
                {
                    float function_value = 0.0f;
                    object_get_function_value(object_index, load_and_cruise->load_cruise_function, object->object.definition_index, &function_value);
                    bool alternate = function_value > 0.5f;
                    game_looping_sound_set_alternate(sound_index, alternate);
                }
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
