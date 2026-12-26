#include "omaha\ai\ai_atom_scripting.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\actor_moving.h"
#include "omaha\ai\ai_script.h"
#include "omaha\ai\cl_engine.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\motor\action_system.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\ai\ai_mission_dialogue.h"
#include "omaha\ai\ai_atoms.h"
#include "omaha\ai\ai_actions.h"
#include "omaha\ai\actor_combat.h"
#include "omaha\units\unit_scripting.h"
#include "omaha\game\game_time.h"
#include "omaha\objects\object_scripting.h"
#include "omaha\game\players.h"
#include "omaha\objects\objects.h"
#include "omaha\ai\props.h"
#include "omaha\ai\clump.h"
#include "omaha\motor\motor_programs.h"
#include "omaha\motor\mover.h"
#include "omaha\ai\ai_hint_definitions.h"
#include "omaha\ai\cs_scenario_definitions.h"
#include "omaha\tag_files\string_ids.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_atom_scripting.cpp"

static long const k_cs_action_animation_names[] =
{
    54, 47, 48, 56, 57, 18, 19, 20, 21, 788, 782,
    789, 786, 785, 104, 802, 61, 60, 783, 62, 787
};

bool cs_moving(long actor_index, long cs_index)
{
    bool result = false;
    if (actor_index != NONE)
        result = actor_path_executing(actor_index);
    return result;
}

bool cs_running_atom(long ai_index)
{
    return cs_running_atom_internal(ai_index, 15);
}

bool cs_running_atom_internal(long ai_index, short channel_mask)
{
    bool result = false;
    ai_index_actor_iterator iterator;
    ai_index_actor_iterator_new(ai_index, &iterator);
    actor_datum * actor;
    while ((actor = ai_index_actor_iterator_next(&iterator)) != 0)
    {
        if (actor->command_script_index != NONE && cs_atom_executing(iterator.actor_index, actor->command_script_index, channel_mask))
        {
            result = true;
            break;
        }
    }
    return result;
}

bool cs_running_atom_movement(long ai_index)
{
    return cs_running_atom_internal(ai_index, 1);
}

bool cs_running_atom_action(long ai_index)
{
    return cs_running_atom_internal(ai_index, 2);
}

bool cs_running_atom_dialogue(long ai_index)
{
    return cs_running_atom_internal(ai_index, 4);
}

bool cs_running_atom_type(long actor_index, short atom_type)
{
    assert_tag_debug_untracked_jul_11_2011(109, VALID_INDEX(atom_type, k_ai_atom_count));
    bool result = false;
    if (actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        long cs_index = actor->command_script_index;
        if (cs_index != NONE)
        {
            s_atom_info const * atom_info = &g_atom_info[atom_type];
            if (cs_atom_executing(actor_index, cs_index, static_cast<short>(1 << atom_info->channel)))
            {
                command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
                cs_command const * command = &cs->commands[atom_info->channel];
                if (command->atom_type == atom_type)
                    result = true;
            }
        }
    }
    return result;
}

void cs_fly_to(long actor_index, long cs_index, bool queued, long point_ref)
{
    cs_fly_to2(actor_index, cs_index, queued, point_ref, 0.0f);
}

void cs_fly_to2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 18, queued);
        command->reference = point_ref;
        command->value = tolerance;
    }
}

void cs_fly_to_and_face(long actor_index, long cs_index, bool queued, long point_ref, long face_ref)
{
    cs_fly_to_and_face2(actor_index, cs_index, queued, point_ref, face_ref, 0.0f);
}

void cs_fly_to_and_face2(long actor_index, long cs_index, bool queued, long point_ref, long face_ref, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 20, queued);
        command->reference = point_ref;
        command->secondary_reference = face_ref;
        command->value = tolerance;
    }
}

void cs_fly_by(long actor_index, long cs_index, bool queued, long point_ref)
{
    cs_fly_by2(actor_index, cs_index, queued, point_ref, 0.0f);
}

void cs_fly_by2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 19, queued);
        command->reference = point_ref;
        command->value = tolerance;
    }
}

void cs_go_to(long actor_index, long cs_index, bool queued, long point_ref)
{
    cs_go_to2(actor_index, cs_index, queued, point_ref, 0.0f);
}

void cs_go_to2(long actor_index, long cs_index, bool queued, long point_ref, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 1, queued);
        command->reference = point_ref;
        command->value = tolerance;
    }
}

void cs_go_to_position(long actor_index, long cs_index, bool queued, real_point3d const * position)
{
    cs_go_to_position2(actor_index, cs_index, queued, position, 0.0f);
}

void cs_go_to_position2(long actor_index, long cs_index, bool queued, real_point3d const * position, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 1, queued);
        command->reference = NONE;
        command->position = *position;
        command->value = tolerance;
    }
}

void cs_go_by(long actor_index, long cs_index, bool queued, long point_ref, long next_ref)
{
    cs_go_by2(actor_index, cs_index, queued, point_ref, next_ref, 0.0f);
}

void cs_go_by2(long actor_index, long cs_index, bool queued, long point_ref, long next_ref, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 2, queued);
        command->reference = point_ref;
        command->secondary_reference = next_ref;
        command->value = tolerance;
    }
}

void cs_go_by_position(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * next_position)
{
    cs_go_by_position2(actor_index, cs_index, queued, position, next_position, 0.0f);
}

void cs_go_by_position2(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * next_position, float tolerance)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 2, queued);
        command->reference = NONE;
        command->secondary_reference = NONE;
        command->position = *position;
        command->secondary_position = *next_position;
        command->value = tolerance;
    }
}

void cs_go_to_and_face(long actor_index, long cs_index, bool queued, long point_ref, long face_ref)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 3, queued);
        command->reference = point_ref;
        command->secondary_reference = face_ref;
    }
}

void cs_go_to_position_and_face_position(long actor_index, long cs_index, bool queued, real_point3d const * position, real_point3d const * face_position)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 3, queued);
        command->reference = NONE;
        command->position = *position;
        command->secondary_reference = NONE;
        command->secondary_position = *face_position;
    }
}

void cs_go_to_and_posture(long actor_index, long cs_index, bool queued, long point_ref, long posture)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 4, queued);
        command->reference = point_ref;
        command->secondary_reference = posture;
    }
}

void cs_go_to_nearest(long actor_index, long cs_index, bool queued, long point_ref)
{
    if (actor_index != NONE)
    {
        scenario const * scenario_data = global_scenario_get();
        if (scenario_data->cs_script_data.count > 0)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            short point_set_index = static_cast<short>((point_ref >> 16) & 0xFFFF);
            if (VALID_INDEX(point_set_index, cs_scenario_get_script_data(scenario_data)->point_sets.count))
            {
                cs_point_set const * point_set = cs_get_point_set(point_set_index);
                float best_distance = k_real_max;
                short best_index = NONE;
                for (short point_index = 0; point_index < point_set->points.count; ++point_index)
                {
                    cs_point const * point = static_cast<cs_point const *>(tag_block_get_element_with_size(&point_set->points, point_index, sizeof(cs_point)));
                    float distance = ai_distance_squared3d(&point->position, &actor->position);
                    if (distance < best_distance)
                    {
                        best_distance = distance;
                        best_index = point_index;
                    }
                }
                if (best_index != NONE)
                {
                    long nearest_ref = ((point_set_index & 0xFFFF) << 16) | (best_index & 0xFFFF);
                    cs_go_to(actor_index, cs_index, queued, nearest_ref);
                }
            }
        }
    }
}

void cs_approach(long actor_index, long cs_index, bool queued, long object_index, float distance, float tolerance, float repath_distance)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs_initialize_command(cs_index, 22, queued);
        cs_approach_reset(cs_index);
        cs->approach = true;
        cs->approach_object_index = object_index;
        cs->approach_distance_squared = distance * distance;
        cs->approach_tolerance_squared = tolerance * tolerance;
        cs->approach_repath_distance_squared = repath_distance * repath_distance;
        if (object_index != NONE)
            cs_face_object(actor_index, cs_index, true, object_index);
    }
}

void cs_approach_player(long actor_index, long cs_index, bool queued, float distance, float tolerance, float repath_distance)
{
    cs_approach(actor_index, cs_index, queued, NONE, distance, tolerance, repath_distance);
}

void cs_move_in_direction(long actor_index, long cs_index, bool queued, float angle, float distance, float facing)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 5, queued);
        command->reference = NONE;
        command->value = distance;
        command->secondary_value = angle;
        if (abs(facing) <= 45.0f)
            command->modifier = 0;
        else if (facing > 0.0f && facing < 135.0f)
            command->modifier = 1;
        else if (facing < 0.0f && facing > -135.0f)
            command->modifier = 2;
        else if (abs(facing) >= 135.0f)
            command->modifier = 3;
    }
}

void cs_move_towards(long actor_index, long cs_index, bool queued, long object_index)
{
    cs_move_towards2(actor_index, cs_index, queued, object_index, false);
}

void cs_move_towards2(long actor_index, long cs_index, bool queued, long object_index, bool stop_at_object)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 6, queued);
        command->reference = object_index;
        command->stop_at_object = stop_at_object;
    }
}

void cs_move_towards_point(long actor_index, long cs_index, bool queued, long point_ref, float distance)
{
    if (cs_index != NONE && valid_point_set(point_ref))
    {
        cs_command * command = cs_initialize_command(cs_index, 7, queued);
        command->reference = point_ref;
        command->value = distance;
    }
}

void cs_swarm_to(long actor_index, long cs_index, bool queued, long point_ref, float distance)
{
    if (cs_index != NONE && valid_point_set(point_ref))
    {
        cs_command * command = cs_initialize_command(cs_index, 28, queued);
        command->reference = point_ref;
        command->value = distance;
    }
}

void cs_swarm_from(long actor_index, long cs_index, bool queued, long point_ref, float distance)
{
    if (cs_index != NONE && valid_point_ref(point_ref))
    {
        cs_command * command = cs_initialize_command(cs_index, 29, queued);
        command->reference = point_ref;
        command->value = distance;
    }
}

void cs_pause(long actor_index, long cs_index, bool queued, float seconds)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 0, queued);
        command->value = static_cast<float>(game_seconds_to_ticks_round(seconds));
    }
}

void cs_grenade(long actor_index, long cs_index, bool queued, long point_ref, short grenade_type)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 8, queued);
        command->reference = point_ref;
        command->modifier = grenade_type;
    }
}

void cs_use_equipment(long actor_index, long cs_index, bool queued, float seconds)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE && unit_scripting_has_any_equipment(actor->unit_index))
        {
            cs_command * command = cs_initialize_command(cs_index, 9, queued);
            command->ticks = game_seconds_to_ticks_round(seconds);
        }
    }
}

void cs_jump(long actor_index, long cs_index, bool queued, float velocity, float height)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 11, queued);
        command->value = velocity;
        command->secondary_value = height;
    }
}

void cs_jump_to_point(long actor_index, long cs_index, bool queued, float velocity, float height)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 12, queued);
        command->value = velocity;
        command->secondary_value = height;
    }
}

void cs_action(long actor_index, long cs_index, bool queued, long point_ref, short action_index)
{
    if (actor_index != NONE && cs_index != NONE)
    {
        if (valid_point_ref(point_ref))
        {
            cs_point const * point = static_cast<cs_point const *>(tag_block_get_element_with_size(&cs_get_point_set((point_ref >> 16) & 0xFFFF)->points, point_ref & 0xFFFF, sizeof(cs_point)));
            c_ai_direction direction;
            direction.to_ai_point(&point->position);
            cs_action_internal(actor_index, cs_index, queued, &direction, action_index);
        }
        else
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: invalid point-ref passed to cs_action in command script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: invalid point-ref passed to cs_action in vignette script");
            }
        }
    }
}

void cs_action_internal(long actor_index, long cs_index, bool queued, c_ai_direction * direction, short action_index)
{
    if (actor_index != NONE && direction->valid())
    {
        if (VALID_INDEX(action_index, 21))
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            long animation_name = k_cs_action_animation_names[action_index];
            actor->action.clear();
            actor->action.setup_animation(actor_index, direction, animation_name);
            cs_initialize_command(cs_index, 14, queued);
        }
        else
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: invalid action index passed to cs_action in command script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: invalid action index passed to cs_action in vignette script");
            }
        }
    }
}

void cs_action_at_object(long actor_index, long cs_index, bool queued, long object_index, short action_index)
{
    if (actor_index != NONE && cs_index != NONE)
    {
        if (object_index != NONE)
        {
            c_ai_direction direction;
            direction.to_object(object_index);
            cs_action_internal(actor_index, cs_index, queued, &direction, action_index);
        }
        else
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: invalid object passed to cs_action_at_object in command script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: invalid object passed to cs_action_at_object in vignette script");
            }
        }
    }
}

void cs_action_at_player(long actor_index, long cs_index, bool queued, short action_index)
{
    if (actor_index != NONE && cs_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        long nearest_unit_index = NONE;
        float nearest_distance_squared = k_real_max;
        c_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);
        while (player_iterator.next())
        {
            player_datum * player = player_iterator.get_datum();
            if (player->unit_index != NONE)
            {
                real_point3d origin;
                object_get_origin(player->unit_index, &origin);
                float distance = distance_squared3d(&actor->position, &origin);
                if (distance < nearest_distance_squared)
                {
                    nearest_distance_squared = distance;
                    nearest_unit_index = player->unit_index;
                }
            }
        }
        if (nearest_unit_index != NONE)
        {
            c_ai_direction direction;
            direction.to_object(nearest_unit_index);
            cs_action_internal(actor_index, cs_index, queued, &direction, action_index);
        }
    }
}

void cs_vocalize(long actor_index, long cs_index, bool queued, short vocalization)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 15, queued);
        command->modifier = vocalization;
    }
}

void cs_die(long actor_index, long cs_index, bool queued, short death_type)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 16, queued);
        command->modifier = death_type;
    }
}

void cs_deploy_turret(long actor_index, long cs_index, bool queued, long point_ref)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 23, queued);
        command->reference = point_ref;
    }
}

void cs_go_to_vehicle(long actor_index, long cs_index, bool queued, long vehicle_index)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 10, queued);
        command->reference = vehicle_index;
        command->secondary_reference = NONE;
    }
}

void cs_go_to_vehicle2(long actor_index, long cs_index, bool queued, long vehicle_index, long seat)
{
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 10, queued);
        command->reference = vehicle_index;
        command->secondary_reference = seat;
    }
}

float ai_scripting_play_sound_internal(long actor_index, long cs_index, bool queued, long sound_index, long effect_id, float duration_scale, float volume)
{
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    float sound_duration = 0.0f;
    float result = 0.0f;
    scripted_sound_new_with_effect_id(sound_index, actor->unit_index, volume, effect_id, &sound_duration);
    sound_duration *= duration_scale;
    long sound_ticks = game_seconds_to_ticks_round(sound_duration);
    result = sound_duration;
    if (cs_index != NONE)
    {
        cs_command * command = cs_initialize_command(cs_index, 25, queued);
        command->value = static_cast<float>(sound_ticks);
    }
    else
    {
        actor_suppress_shooting(actor_index, static_cast<short>(sound_ticks));
    }
    return result;
}

void cs_play_sound(long actor_index, long cs_index, bool queued, long sound_index)
{
    cs_play_sound3(actor_index, cs_index, queued, sound_index, 1.0f, 1.0f);
}

void cs_play_sound2(long actor_index, long cs_index, bool queued, long sound_index, float duration_scale)
{
    cs_play_sound3(actor_index, cs_index, queued, sound_index, duration_scale, 1.0f);
}

void cs_play_sound3(long actor_index, long cs_index, bool queued, long sound_index, float duration_scale, float volume)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        ai_scripting_play_sound_internal(actor_index, cs_index, queued, sound_index, 0, duration_scale, volume);
    }
}

void cs_flying_attach_to_spline(long actor_index, long cs_index, bool queued, long spline_name)
{
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    long spline_index = NONE;
    if (actor->flying && actor->attached_vehicle_index != NONE)
    {
        scenario const * scenario_data = global_scenario_get();
        if (scenario_data)
        {
            user_hint_data const * pathfinding_data = global_scenario_get()->ai_user_hints.count > 0
                ? static_cast<user_hint_data const *>(tag_block_get_element_with_size(&global_scenario_get()->ai_user_hints, 0, sizeof(user_hint_data)))
                : 0;
            if (pathfinding_data)
            {
                for (long index = 0; index < pathfinding_data->splines.count; ++index)
                {
                    s_user_hint_spline const * spline = static_cast<s_user_hint_spline const *>(tag_block_get_element_with_size(&pathfinding_data->splines, index, sizeof(s_user_hint_spline)));
                    if (spline->name == spline_name)
                    {
                        spline_index = index;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        generate_event(_event_error, "design:hs: You can only use cs_attach_to_spline for a flying actor");
    }
    if (spline_index == NONE && spline_name != 0 && spline_name != -1)
    {
        generate_event(_event_error, "design:hs: Could not find spline %s to attach to actor.", string_id_get(spline_name));
    }
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->spline_index = spline_index;
    }
}

void cs_start_custom_animation(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate)
{
    cs_start_custom_animation_internal(actor_index, cs_index, queued, false, animation_graph_index, animation_name, interpolate, NONE, false, -1.0f, 0.0f);
}

void cs_start_custom_animation_internal(long actor_index, long cs_index, bool queued, bool loop, long animation_graph_index, long animation_name, bool interpolate, long point_ref, bool death, float playback_rate, float blend_time)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE)
        {
            action_request request;
            request.type = _action_custom_animation;
            request.custom_animation.animation_graph_index = animation_graph_index;
            request.custom_animation.animation_name = animation_name;
            request.custom_animation.interpolate = interpolate;
            request.custom_animation.object_index = NONE;
            request.custom_animation.loop = loop;
            request.custom_animation.use_point = false;
            request.custom_animation.scripted = true;
            request.custom_animation.death = death;
            request.custom_animation.playback_rate = playback_rate;
            request.custom_animation.blend_time = blend_time;
            if (valid_point_ref(point_ref))
            {
                cs_point const * point = static_cast<cs_point const *>(tag_block_get_element_with_size(&cs_get_point_set((point_ref >> 16) & 0xFFFF)->points, point_ref & 0xFFFF, sizeof(cs_point)));
                ai_point_get_position(&point->position, &request.custom_animation.position);
                vector3d_from_euler_angles2d(&request.custom_animation.forward, &point->facing);
                request.custom_animation.forward.k = 0.0f;
                if (normalize3d(&request.custom_animation.forward) > 0.0f)
                    request.custom_animation.use_point = true;
            }
            if (action_submit(actor->unit_index, &request))
            {
                command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
                if (!loop)
                    cs_initialize_command(cs_index, 24, queued);
                cs->custom_animation = true;
            }
            else
            {
                command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
                if (cs->script_index != NONE)
                {
                    hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                    generate_event(_event_warning, "ai: Unable to run custom animation in command script %s", script_get_name(script));
                }
                else
                {
                    generate_event(_event_warning, "ai: Unable to run custom animation in vignette script");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ai: Unable to run custom animation atom on non-unit actor");
        }
    }
}

void cs_start_custom_animation_death(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate)
{
    cs_start_custom_animation_internal(actor_index, cs_index, queued, false, animation_graph_index, animation_name, interpolate, NONE, true, -1.0f, 0.0f);
}

void cs_start_custom_animation2(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate, long point_ref)
{
    cs_start_custom_animation_internal(actor_index, cs_index, queued, false, animation_graph_index, animation_name, interpolate, point_ref, false, -1.0f, 0.0f);
}

void cs_start_custom_animation_death2(long actor_index, long cs_index, bool queued, long animation_graph_index, long animation_name, bool interpolate, long point_ref)
{
    cs_start_custom_animation_internal(actor_index, cs_index, queued, false, animation_graph_index, animation_name, interpolate, point_ref, true, -1.0f, 0.0f);
}

void cs_start_looping_custom_animation(long actor_index, long cs_index, long animation_graph_index, long animation_name, bool interpolate)
{
    cs_start_custom_animation_internal(actor_index, cs_index, false, true, animation_graph_index, animation_name, interpolate, NONE, false, -1.0f, 0.0f);
}

void cs_start_looping_custom_animation2(long actor_index, long cs_index, long animation_graph_index, long animation_name, bool interpolate, long point_ref)
{
    cs_start_custom_animation_internal(actor_index, cs_index, false, true, animation_graph_index, animation_name, interpolate, point_ref, false, -1.0f, 0.0f);
}

void cs_play_line(long actor_index, long cs_index, bool queued, long line)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        mission_dialogue_play_line(actor_index, cs_index, queued, line, 0);
    }
}

void cs_set_style(long actor_index, long cs_index, long style_index)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->style_index = style_index;
        cs->override_style = true;
    }
}

void cs_force_combat_status(long actor_index, long cs_index, short status)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (status >= 0 && status <= 3)
            cs->combat_status = status;
        else
            generate_event(_event_error, "ai:cs: cs_force_combat_status takes an integer between 0 (no override) and %i (active)", 4);
    }
}

void cs_enable_targeting(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->enable_targeting = enable;
        if (enable)
            cs->enable_looking = enable;
    }
}

void cs_enable_looking(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->enable_looking = enable;
    }
}

void cs_enable_moving(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->enable_moving = enable;
    }
}

void cs_enable_dialogue(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->enable_dialogue = enable;
    }
}

void cs_suppress_activity_termination(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->suppress_activity_termination = enable;
    }
}

void cs_suppress_dialogue_global(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->suppress_dialogue_global = enable;
    }
}

void cs_look(long actor_index, long cs_index, bool enable, long point_ref)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->look = enable;
        if (enable)
        {
            cs->look_type = 2;
            cs->look_reference = point_ref;
        }
    }
}

void cs_look_position(long actor_index, long cs_index, bool enable, real_point3d const * position)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->look = enable;
        if (enable)
        {
            cs->look_type = 3;
            cs->look_position = *position;
        }
    }
}

void cs_look_player(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (enable)
        {
            long unit_index = cs_find_player_unit(actor_index);
            if (unit_index != NONE)
            {
                cs->look = true;
                cs->look_type = 1;
                cs->look_reference = unit_index;
            }
            else
                cs->look = false;
        }
        else
            cs->look = false;
    }
}

long cs_find_player_unit(long actor_index)
{
    float nearest_distance = k_real_max;
    long unit_index = NONE;
    actor_prop_ref_iterator iterator;
    prop_ref_datum * ref;
    actor_prop_ref_iterator_new(&iterator, actor_index);
    while ((ref = actor_prop_ref_iterator_next(&iterator)) != 0)
    {
        if (pref_acknowledged(ref) && DATUM_GET(prop_data, prop_datum, ref->prop_index)->player && ref->distance < nearest_distance)
        {
            unit_index = ref->get_object_index();
            nearest_distance = ref->distance;
        }
    }
    if (unit_index == NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        float best_distance_squared = k_real_max;
        c_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);
        while (player_iterator.next())
        {
            player_datum * player = player_iterator.get_datum();
            if (player->unit_index != NONE)
            {
                real_point3d position;
                unit_get_head_position(player->unit_index, &position);
                float distance_squared = distance_squared3d(&position, &actor->head_position);
                if (distance_squared < best_distance_squared)
                {
                    unit_index = player->unit_index;
                    best_distance_squared = distance_squared;
                }
            }
        }
    }
    return unit_index;
}

void cs_look_object(long actor_index, long cs_index, bool enable, long object_index)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->look = enable;
        if (enable)
        {
            cs->look_type = 1;
            cs->look_reference = object_index;
        }
    }
}

void cs_aim(long actor_index, long cs_index, bool enable, long point_ref)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->aim = enable;
        if (enable)
        {
            cs->face = false;
            cs->face_only = false;
            cs->aim_type = 2;
            cs->aim_reference = point_ref;
            cs->lower_weapon = false;
        }
        cs_look(actor_index, cs_index, enable, point_ref);
    }
}

void cs_aim_position(long actor_index, long cs_index, bool enable, real_point3d const * position)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->aim = enable;
        if (enable)
        {
            cs->face = false;
            cs->face_only = false;
            cs->aim_type = 3;
            cs->aim_position = *position;
            cs->lower_weapon = false;
        }
        cs_look_position(actor_index, cs_index, enable, position);
    }
}

void cs_aim_player(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (enable)
        {
            long unit_index = cs_find_player_unit(actor_index);
            if (unit_index != NONE)
            {
                cs->aim = true;
                cs->face = false;
                cs->face_only = false;
                cs->aim_type = 1;
                cs->aim_reference = unit_index;
                cs_look_object(actor_index, cs_index, true, unit_index);
                cs->lower_weapon = false;
            }
            else
            {
                cs->aim = false;
                cs_look_object(actor_index, cs_index, false, NONE);
            }
        }
        else
        {
            cs->aim = false;
            cs_look_object(actor_index, cs_index, false, NONE);
        }
    }
}

void cs_aim_object(long actor_index, long cs_index, bool enable, long object_index)
{
    if (cs_index != NONE)
    {
        if (object_index != NONE)
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            cs->aim = enable;
            if (enable)
            {
                cs->look = false;
                cs->face = false;
                cs->face_only = false;
                cs->aim_type = 1;
                cs->aim_reference = object_index;
                cs->lower_weapon = false;
            }
            cs_look_object(actor_index, cs_index, enable, object_index);
        }
        else
        {
            generate_event(_event_warning, "design:script: NONE object passed to cs_aim_object");
        }
    }
}

void cs_face(long actor_index, long cs_index, bool enable, long point_ref)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs_aim(actor_index, cs_index, enable, point_ref);
        if (enable)
        {
            cs->face = true;
            cs->aim = false;
            cs->look = false;
            cs->face_only = true;
            cs->lower_weapon = true;
        }
        else
            cs->face = false;
    }
}

void cs_face_position(long actor_index, long cs_index, bool enable, real_point3d const * position)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs_aim_position(actor_index, cs_index, enable, position);
        if (enable)
        {
            cs->face = true;
            cs->aim = false;
            cs->look = false;
            cs->face_only = true;
            cs->lower_weapon = true;
        }
        else
            cs->face = false;
    }
}

void cs_face_object(long actor_index, long cs_index, bool enable, long object_index)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs_aim_object(actor_index, cs_index, enable, object_index);
        if (enable)
        {
            cs->face = true;
            cs->face_only = true;
            cs->lower_weapon = true;
        }
        else
            cs->face = false;
    }
}

void cs_face_player(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs_aim_player(actor_index, cs_index, enable);
        if (enable)
        {
            cs->face = true;
            cs->face_only = true;
            cs->lower_weapon = true;
        }
        else
            cs->face = false;
    }
}

void cs_stationary_face(long actor_index, long cs_index, bool queued, bool enable, long point_ref)
{
    if (cs_index != NONE)
    {
        cs_face(actor_index, cs_index, enable, point_ref);
        cs_initialize_command(cs_index, 30, queued);
    }
}

void cs_stationary_face_position(long actor_index, long cs_index, bool queued, bool enable, real_point3d const * position)
{
    if (cs_index != NONE)
    {
        cs_face_position(actor_index, cs_index, enable, position);
        cs_initialize_command(cs_index, 30, queued);
    }
}

void cs_stationary_face_object(long actor_index, long cs_index, bool queued, bool enable, long object_index)
{
    if (cs_index != NONE)
    {
        cs_face_object(actor_index, cs_index, enable, object_index);
        cs_initialize_command(cs_index, 30, queued);
    }
}

void cs_stationary_face_player(long actor_index, long cs_index, bool queued, bool enable)
{
    if (cs_index != NONE)
    {
        cs_face_player(actor_index, cs_index, enable);
        cs_initialize_command(cs_index, 30, queued);
    }
}

void cs_shoot_at_target(long actor_index, long cs_index, bool shoot)
{
    cs_shoot_at_target2(actor_index, cs_index, shoot, NONE);
}

void cs_shoot_at_target2(long actor_index, long cs_index, bool shoot, long object_index)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->shoot = shoot;
        if (shoot && object_index != NONE)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            cs->aim = true;
            cs->aim_type = 1;
            cs->aim_reference = object_index;
            cs->look = false;
            if (actor->combat_status < 3)
                cs_force_combat_status(actor_index, cs_index, 3);
        }
    }
}

void cs_shoot_at_point(long actor_index, long cs_index, bool shoot, long point_ref)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->shoot = shoot;
        if (shoot && point_ref != NONE)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            cs->aim = true;
            cs->aim_type = 2;
            cs->aim_reference = point_ref;
            cs->look = false;
            if (actor->combat_status < 3)
                cs_force_combat_status(actor_index, cs_index, 3);
        }
    }
}

void cs_shoot_at_position(long actor_index, long cs_index, bool shoot, real_point3d const * position)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->shoot = shoot;
        if (shoot && position)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            cs->aim = true;
            cs->aim_type = 3;
            cs->aim_position = *position;
            cs->look = false;
            if (actor->combat_status < 3)
                cs_force_combat_status(actor_index, cs_index, 3);
        }
    }
}

void cs_shoot_secondary_trigger(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->secondary_trigger = enable;
    }
}

void cs_lower_weapon(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->lower_weapon = enable;
    }
}

void cs_vehicle_speed(long actor_index, long cs_index, float speed)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (speed > 0.0f)
        {
            cs->override_speed = true;
            cs->vehicle_speed = speed;
        }
        else
            cs->override_speed = false;
    }
}

void cs_vehicle_speed_instantaneous(long actor_index, long cs_index, float speed)
{
    if (actor_index != NONE && cs_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (actor->vehicle_driver)
        {
            object_scripting_set_velocity(actor->attached_vehicle_index, speed);
            cs->override_speed = true;
            cs->vehicle_speed = speed;
            float throttle;
            if (fabs(speed) < 1.5f)
                throttle = 0.0f;
            else
                throttle = static_cast<float>(speed > 0.0f ? 1.0 : -1.0);
            switch (actor->vehicle_type)
            {
            case 3:
                actor->ground_vehicle_throttle = throttle;
                break;
            case 5:
                actor->flying_vehicle_throttle = throttle;
                break;
            }
        }
        else if (cs->script_index != NONE)
        {
            hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
            generate_event(_event_warning, "ai:cs: cs_vehicle_speed_instantaneous called on non-driver in script %s", script_get_name(script));
        }
    }
}

void cs_boost(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->boost = enable;
    }
}

void cs_turn_sharpness(long actor_index, long cs_index, bool enable, float sharpness)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (actor_index != NONE)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            if (actor->vehicle_type != 2U && cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai:cs: cs_set_turn_sharpness only applicable to nondirectional flying vehicles (e.g. dropships) in script %s", script_get_name(script));
            }
        }
        cs->override_sharpness = enable;
        if (enable)
            cs->turn_sharpness = sharpness;
    }
}

void cs_enable_pathfinding_failsafe(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->enable_pathfinding_failsafe = enable;
    }
}

void cs_set_pathfinding_radius(long actor_index, long cs_index, float radius)
{
    generate_event(_event_warning, "ai:cs: cs_set_pathfinding_radius is DEPRECATED");
}

void cs_ignore_obstacles(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->ignore_obstacles = enable;
    }
}

void cs_approach_stop(long actor_index, long cs_index)
{
    if (cs_index != NONE)
        cs_approach_reset(cs_index);
}

void cs_push_stance(long actor_index, long cs_index, long stance)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->stance = stance;
    }
}

void cs_crouch(long actor_index, long cs_index, bool crouch)
{
    cs_crouch2(actor_index, cs_index, crouch, 0.0f);
}

void cs_crouch2(long actor_index, long cs_index, bool crouch, float duration)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->crouch = crouch;
        if (duration > k_real_epsilon)
            cs->crouch_rate = 1.0f / duration;
    }
}

void cs_walk(long actor_index, long cs_index, bool enable)
{
    if (cs_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        cs->walk = enable;
    }
}

void cs_posture_set(long actor_index, long cs_index, long posture, bool immediate)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE)
        {
            s_posture_info const * info = posture_info_get_by_name(posture);
            if (info)
            {
                action_request request;
                request.type = _action_posture;
                request.posture.point_and_alignment_valid = false;
                request.posture.mode_name = posture;
                request.posture.immediate = immediate;
                request.posture.use_posture_physics = info->use_posture_physics;
                if (action_submit(actor->unit_index, &request))
                {
                    command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
                    cs->posture = true;
                }
            }
        }
    }
}

void cs_posture_exit(long actor_index, long cs_index)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE && mover_get_motor_program(actor->unit_index) == _motor_program_biped_posture)
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            actor_exit_posture(actor_index);
            cs->posture = false;
        }
    }
}

void cs_stow(long actor_index, long cs_index, bool stow)
{
    if (actor_index != NONE)
        actor_stow_weapon(actor_index, stow, true);
}

void cs_teleport_position(long actor_index, long cs_index, real_point3d const * position, real_point3d const * face_position)
{
    if (actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE)
        {
            vector3d direction;
            vector3d up;
            vector_from_points3d(position, face_position, &direction);
            if (actor->flying)
            {
                if (normalize3d(&direction) == 0.0f)
                    unit_get_facing_vector(actor->unit_index, &direction);
                generate_up_vector3d(&direction, &up);
            }
            else
            {
                direction.k = 0.0f;
                if (normalize2d(reinterpret_cast<vector2d *>(&direction)) == 0.0f)
                {
                    unit_get_facing_vector(actor->unit_index, &direction);
                    direction.k = 0.0f;
                    if (normalize2d(reinterpret_cast<vector2d *>(&direction)) == 0.0f)
                        direction = *global_forward3d;
                }
                up = *global_up3d;
            }
            long parent_index = object_get_ultimate_parent(actor->unit_index);
            object_set_position(parent_index, position, &direction, &up, 0);
            object_reset(parent_index);
            actor_path_clear(actor_index);
        }
        else
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: cannot run cs_teleport_position on swarm actor in command script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: cannot run vs_teleport_position on swarm actor in vignette");
            }
        }
    }
}

void cs_teleport(long actor_index, long cs_index, long point_ref, long face_ref)
{
    if (actor_index != NONE)
    {
        if (valid_point_ref(point_ref) && valid_point_ref(face_ref))
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            if (actor->unit_index != NONE)
            {
                cs_point const * point = static_cast<cs_point const *>(tag_block_get_element_with_size(&cs_get_point_set((point_ref >> 16) & 0xFFFF)->points, point_ref & 0xFFFF, sizeof(cs_point)));
                cs_point const * face_point = static_cast<cs_point const *>(tag_block_get_element_with_size(&cs_get_point_set((face_ref >> 16) & 0xFFFF)->points, face_ref & 0xFFFF, sizeof(cs_point)));
                real_point3d destination;
                real_point3d look_position;
                vector3d forward_vector;
                vector3d world_up;
                ai_point_get_position(&point->position, &destination);
                ai_point_get_position(&face_point->position, &look_position);
                vector_from_points3d(&destination, &look_position, &forward_vector);
                if (point_ref == face_ref)
                    vector3d_from_euler_angles2d(&forward_vector, &point->facing);
                if (actor->flying)
                {
                    if (normalize3d(&forward_vector) == 0.0f)
                        unit_get_facing_vector(actor->unit_index, &forward_vector);
                    generate_up_vector3d(&forward_vector, &world_up);
                }
                else
                {
                    forward_vector.k = 0.0f;
                    if (normalize2d(reinterpret_cast<vector2d *>(&forward_vector)) == 0.0f)
                    {
                        unit_get_facing_vector(actor->unit_index, &forward_vector);
                        forward_vector.k = 0.0f;
                        if (normalize2d(reinterpret_cast<vector2d *>(&forward_vector)) == 0.0f)
                            forward_vector = *global_forward3d;
                    }
                    world_up = *global_up3d;
                }
                long ultimate_parent_object_index = object_get_ultimate_parent(actor->unit_index);
                object_set_position(ultimate_parent_object_index, &destination, &forward_vector, &world_up, 0);
                object_reset(ultimate_parent_object_index);
                actor_path_clear(actor_index);
            }
            else
            {
                command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
                if (cs->script_index != NONE)
                {
                    hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                    generate_event(_event_warning, "ai: cannot run cs_teleport on swarm actor in command script %s", script_get_name(script));
                }
                else
                {
                    generate_event(_event_warning, "ai: cannot run vs_teleport on swarm actor in vignette");
                }
            }
        }
        else
        {
            command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
            if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: invalid point(s) in cs_teleport in command script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: invalid point(s) in vs_teleport in vignette");
            }
        }
    }
}

void cs_stop_custom_animation(long actor_index, long cs_index)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE)
        {
            if (mover_get_motor_program(actor->unit_index) == _motor_program_unit_custom_animation)
                action_submit(actor->unit_index, _action_stop_custom_animation);
            else if (cs->script_index != NONE)
            {
                hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                generate_event(_event_warning, "ai: cs_stop_custom_animation called on actor not running a custom animation in script %s", script_get_name(script));
            }
            else
            {
                generate_event(_event_warning, "ai: cs_stop_custom_animation called on actor not running a custom animation in vignette script");
            }
        }
    }
}

void cs_stop_sound(long actor_index, long cs_index, long sound_index)
{
    scripted_sound_stop(sound_index);
}

void cs_melee_direction(long actor_index, long cs_index, bool queued, long direction)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (VALID_INDEX(direction, 6))
        {
            cs_initialize_command(cs_index, 26, queued);
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            if (actor->unit_index != NONE)
            {
                action_request request;
                memset(&request, 0, sizeof(request));
                request.type = _action_melee;
                request.melee_direction = static_cast<short>(direction);
                if (!action_submit(actor->unit_index, &request))
                {
                    if (cs->script_index != NONE)
                    {
                        hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
                        generate_event(_event_warning, "ai: vs: vs_melee_direction failed in script %s: this is probably due to missing animations", script_get_name(script));
                    }
                    else
                    {
                        generate_event(_event_warning, "ai: vs: vs_melee_direction failed: this is probably due to missing animations");
                    }
                }
            }
        }
        else if (cs->script_index != NONE)
        {
            hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
            generate_event(_event_warning, "ai: vs: vs_melee_direction passed in invalid argument in script %s: must be between 0 and %i", script_get_name(script), 5);
        }
        else
        {
            generate_event(_event_warning, "ai: vs: vs_melee_direction passed in invalid argument: must be between 0 and %i", 5);
        }
    }
}

void cs_player_melee(long actor_index, long cs_index, bool queued, long melee_type)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        command_script_datum * cs = DATUM_GET(command_script_data, command_script_datum, cs_index);
        if (melee_type > 0 && melee_type < k_unit_melee_player_type_count)
        {
            actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
            if (actor->unit_index != NONE)
            {
                action_request request;
                memset(&request, 0, sizeof(request));
                request.type = _action_player_melee;
                t_unit_melee_player_type type;
                type.set_raw_value(static_cast<char>(PIN(melee_type, 0, k_unit_melee_player_type_count - 1)));
                request.player_melee.type = type;
                request.player_melee.object_index = NONE;
                action_submit(actor->unit_index, &request);
            }
        }
        else if (cs->script_index != NONE)
        {
            hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, cs->script_index, sizeof(hs_script)));
            generate_event(_event_warning, "ai: invalid player melee type passed to cs_player_melee in script %s", script_get_name(script));
        }
        else
        {
            generate_event(_event_warning, "ai: invalid player melee type passed to cs_player_melee in vignette script");
        }
    }
}

void cs_smash_direction(long actor_index, long cs_index, bool queued, long direction)
{
    if (cs_index != NONE && actor_index != NONE)
    {
        actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
        if (actor->unit_index != NONE)
        {
            cs_initialize_command(cs_index, 27, queued);
            action_request request;
            memset(&request, 0, sizeof(request));
            request.type = _action_smash;
            request.smash.direction = static_cast<short>(PIN(direction, 0, 2));
            request.smash.object_index = NONE;
            request.smash.flags = 1;
            action_submit(actor->unit_index, &request);
        }
    }
}
