/* ---------- headers */

#include "omaha\camera\game_director.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\chud_minimap.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\dead_camera.h"
#include "omaha\camera\director.h"
#include "omaha\camera\first_person_camera.h"
#include "omaha\camera\following_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\camera\orbiting_camera.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_engine_survival.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\target_tracking.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\simulation.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\biped_definitions.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\unit_trick_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\game_director.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_game_director::c_game_director(void) :
    c_director()
{
    m_unknown_184 = NONE;
}

e_director_mode c_game_director::get_type(void) const
{
    return _director_mode_game;
}

c_game_director::c_game_director(e_output_user_index output_user_index) :
    c_director(output_user_index)
{
    set_camera_mode(_camera_mode_first_person, 0.0f);
}

e_camera_mode c_game_director::get_dead_desired_camera_mode(long target_object_index, e_output_user_index output_user_index)
{
    e_camera_mode desired_camera_mode = _camera_mode_dead;
    if (output_user_index != k_output_user_none)
    {
        c_director * director = director_get(output_user_index);
        long target_object_time_of_death = NONE;
        bool target_object_is_biped = false;
        bool target_object_fell_to_death = false;
        bool should_switch = false;
        if (target_object_index != NONE)
        {
            if (TEST_BIT(_object_type_mask_unit, object_get_type(target_object_index)))
            {
                unit_datum const * unit = unit_get(target_object_index);
                target_object_time_of_death = unit->unit.time_of_death;
            }
            if (TEST_BIT(_object_type_mask_biped, object_get_type(target_object_index)))
            {
                target_object_is_biped = true;
                target_object_fell_to_death = biped_fell_to_death(target_object_index);
            }
        }
        if (director->get_camera()->get_type() == _camera_mode_dead)
        {
            if (target_object_is_biped && !target_object_fell_to_death)
            {
                long dead_time = game_time_get() - target_object_time_of_death;
                vector3d velocity;
                object_get_velocities(target_object_index, &velocity, NULL);
                if (!game_is_lost()
                    && !biped_in_airborne_state(target_object_index)
                    && magnitude_squared3d(&velocity) < g_camera_globals.dead_camera_minimum_falling_velocity * g_camera_globals.dead_camera_minimum_falling_velocity)
                {
                    should_switch = static_cast<float>(dead_time) >= game_seconds_to_ticks_real(g_camera_globals.dead_camera_time_in_seconds);
                }
                if (!should_switch && !game_is_campaign())
                {
                    s_game_input_state * input_state;
                    e_controller_index controller = controller_index_from_output_user_index(output_user_index);
                    if (controller != k_no_controller)
                    {
                        input_abstraction_get_input_state(controller, &input_state);
                        should_switch = false;
                        if (static_cast<float>(dead_time) >= game_seconds_to_ticks_real(g_camera_globals.dead_camera_ignore_stick_time))
                        {
                            should_switch = should_switch
                                || input_state->pitch != 0.0f
                                || input_state->yaw != 0.0f
                                || input_state->forward_movement != 0.0f
                                || input_state->strafe != 0.0f;
                        }
                        if (static_cast<float>(dead_time) >= game_seconds_to_ticks_real(g_camera_globals.dead_camera_ignore_button_time))
                        {
                            should_switch = should_switch
                                || input_state->abstract_gamepad_buttons[_button_back].down_amount() != 0.0f
                                || input_state->abstract_gamepad_buttons[_button_lean_left].down_amount() != 0.0f;
                        }
                    }
                }
            }
            if (!should_switch)
            {
                long current_target_object_index = director->get_camera()->get_target();
                if (current_target_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(current_target_object_index)))
                {
                    unit_datum const * unit = unit_get(current_target_object_index);
                    should_switch = unit->unit.time_of_death == NONE;
                }
            }
            if (game_engine_coop_spawning_enabled(player_mapping_get_player_by_output_user(output_user_index)))
            {
                long player_index = player_mapping_get_player_by_output_user(output_user_index);
                if (game_is_survival()
                    && !DATUM_GET(player_data, player_datum, player_index)->flags.test(_player_flag_15)
                    && (!game_survival_allow_respawn(player_index)
                        || !survival_mode_has_lives(DATUM_GET(player_data, player_datum, player_index)->team.get_campaign_team())))
                {
                }
                else if (game_is_multiplayer() && !game_engine_player_is_out_of_lives(player_index))
                {
                }
                else
                {
                    should_switch = false;
                }
            }
            if (should_switch)
            {
                desired_camera_mode = _camera_mode_orbiting;
            }
        }
        else if (director->get_camera()->get_type() == _camera_mode_orbiting
            || director->get_camera()->get_type() == _camera_mode_respawning)
        {
            long player_index = player_mapping_get_player_by_output_user(output_user_index);
            desired_camera_mode = director->get_camera()->get_type();
            if (target_object_fell_to_death)
            {
                desired_camera_mode = _camera_mode_dead;
            }
            else if (desired_camera_mode == _camera_mode_respawning && player_index != NONE)
            {
                if (game_is_survival()
                    && !DATUM_GET(player_data, player_datum, player_index)->flags.test(_player_flag_15)
                    && (!game_survival_allow_respawn(player_index)
                        || !survival_mode_has_lives(DATUM_GET(player_data, player_datum, player_index)->team.get_campaign_team())))
                {
                    desired_camera_mode = _camera_mode_orbiting;
                }
                else if (game_is_multiplayer() && game_engine_player_is_out_of_lives(player_index))
                {
                    desired_camera_mode = _camera_mode_orbiting;
                }
            }
        }
    }
    return desired_camera_mode;
}

void c_game_director::update(float dt)
{
    e_output_user_index user_index = get_output_user_index();
    long owner_player_index = player_mapping_get_player_by_output_user(user_index);
    long owner_unit_index = player_mapping_get_unit_by_output_user(user_index);
    bool player_in_edit_mode = false;
    bool player_switched = false;
    if (owner_player_index != NONE)
    {
        player_in_edit_mode = game_engine_is_player_in_edit_mode(owner_player_index, NULL, NULL);
    }

    if (director_in_scripted_camera() || game_is_ui_shell())
    {
        player_switch_gui_destroy();
    }
    else if (owner_unit_index == NONE)
    {
        player_switched = player_switch_update();
        player_switch_gui_create_or_update();
        long current_target_object_index = get_camera()->get_target();
        bool out_of_world = false;
        if (current_target_object_index != NONE)
        {
            s_location location;
            object_get_location(current_target_object_index, &location);
            if (location.cluster_reference.bsp_index == NONE)
            {
                out_of_world = true;
            }
        }

        if (game_engine_coop_spawning_enabled(owner_player_index) && game_engine_get_primary_respawn_object_index(owner_player_index) == NONE)
        {
            bool is_biped = current_target_object_index != NONE && TEST_BIT(_object_type_mask_biped, object_get_type(current_target_object_index));
            bool fell_to_death = is_biped && biped_fell_to_death(current_target_object_index);
            if (fell_to_death)
            {
                set_camera_mode(_camera_mode_dead, 0.0f);
                generate_event(_event_status, "coop_spawning:forcing dead cam on fell-to-death.");
            }
            else if ((current_target_object_index == NONE || out_of_world) && get_camera()->get_type() != _camera_mode_static)
            {
                real_point3d position;
                bool found_camera = false;
                vector3d camera_forward;
                generate_event(_event_status, "coop_spawning: primary target is none and target is [%s]", out_of_world ? "out of world" : "none");
                found_camera = game_director_get_player_cinematic_camera_position(owner_player_index, &position, &camera_forward);
                if (!found_camera)
                {
                    found_camera = game_director_get_player_multiplayer_start_camera_position(owner_player_index, &position, &camera_forward);
                    if (found_camera)
                    {
                        generate_event(_event_warning, "game_director: unable to find cinematic camera position for co-op spawning, falling back on a player start location.");
                    }
                    else
                    {
                        generate_event(_event_error, "game_director: no valid cinematic camera positions or player starts for co-op spawning view!");
                    }
                }
                if (found_camera)
                {
                    set_camera_mode(_camera_mode_static, 0.0f);
                    get_camera()->set_position(&position);
                    get_camera()->set_forward(&camera_forward);
                }
            }
        }
        else if (current_target_object_index == NONE || out_of_world)
        {
            long next_unit_index;
            player_get_next_player_with_a_unit(owner_player_index, NONE, NONE, 1, true, true, false, &next_unit_index);
            get_camera()->set_target(next_unit_index);
            get_camera()->set_next_move_instantly();
            current_target_object_index = next_unit_index;
        }

        if (game_engine_coop_spawning_enabled(owner_player_index)
            && (game_engine_get_primary_respawn_object_index(owner_player_index) != NONE
                || game_engine_teams_get_number_of_players_alive(director_player_get_team_index(owner_player_index).get_multiplayer_team()) > 0
                || !game_engine_coop_spawning_extermination_synchronizes_location())
            && (!DATUM_GET(player_data, player_datum, owner_player_index)->flags.test(_player_flag_3) || game_is_survival()))
        {
            if (current_target_object_index != NONE && !game_engine_round_condition_test(_game_engine_round_condition_4))
            {
                e_camera_mode desired_camera_mode = _camera_mode_respawning;
                if (TEST_BIT(_object_type_mask_unit, object_get_type(current_target_object_index)))
                {
                    unit_datum const * unit = unit_get(current_target_object_index);
                    long time_of_death = unit->unit.time_of_death;
                    long dead_time = game_time_get() - time_of_death;
                    if (time_of_death != NONE && dead_time > 0)
                    {
                        generate_event(_event_status, "coop_spawning: dead cam time");
                        desired_camera_mode = _camera_mode_dead;
                    }
                }
                if (set_camera_mode(desired_camera_mode, 0.0f))
                {
                    if (desired_camera_mode == _camera_mode_respawning)
                    {
                        c_camera * camera = get_camera();
                        camera->set_forward(&get_last_observer_command()->forward);
                        generate_event(_event_status, "coop_spawning: desired mode is respawning, target is %i", current_target_object_index);
                        camera->set_target(object_get_ultimate_parent(current_target_object_index));
                    }
                    else if (desired_camera_mode == _camera_mode_dead)
                    {
                        c_camera * camera = get_camera();
                        camera->set_forward(&get_last_observer_command()->forward);
                        generate_event(_event_status, "coop_spawning: desired mode is dead, target is %i", current_target_object_index);
                        camera->set_target(current_target_object_index);
                    }
                }
            }
            else if (game_is_survival() && get_camera()->get_type() != _camera_mode_static)
            {
                c_camera * camera = get_camera();
                real_point3d position;
                bool found_position = false;
                vector3d forward;
                found_position = game_director_get_player_cinematic_camera_position(owner_player_index, &position, &forward);
                if (!found_position)
                {
                    found_position = game_director_get_player_firefight_start_camera_position(owner_player_index, &position, &forward);
                    if (found_position)
                    {
                        generate_event(_event_warning, "game_director: unable to find cinematic camera position for initial view, falling back on a player start location.");
                    }
                    else
                    {
                        generate_event(_event_error, "game_director: no valid cinematic camera positions or player starts for initial view!");
                    }
                }
                if (found_position)
                {
                    set_camera_mode(_camera_mode_static, 0.0f);
                    camera->set_position(&position);
                    camera->set_forward(&forward);
                }
            }
        }
        else if (current_target_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(current_target_object_index)))
        {
            unit_datum const * unit = unit_get(current_target_object_index);
            e_camera_mode desired_camera_mode;
            if (unit->unit.time_of_death != NONE)
            {
                desired_camera_mode = get_dead_desired_camera_mode(current_target_object_index, user_index);
            }
            else
            {
                desired_camera_mode = _camera_mode_orbiting;
            }
            if (set_camera_mode(desired_camera_mode, 0.0f))
            {
                switch (desired_camera_mode)
                {
                case _camera_mode_orbiting:
                {
                    c_orbiting_camera * camera = static_cast<c_orbiting_camera *>(get_camera());
                    camera->set_target(current_target_object_index);
                    camera->set_distance(get_last_observer_command()->focus_distance);
                    if (!player_switched)
                    {
                        camera->set_forward(&get_last_observer_command()->forward);
                    }
                    break;
                }
                case _camera_mode_dead:
                {
                    c_dead_camera * camera = static_cast<c_dead_camera *>(get_camera());
                    camera->set_target(current_target_object_index);
                    camera->set_forward(&get_last_observer_command()->forward);
                    break;
                }
                default:
                    halt_tag_debug_untracked_jul_11_2011(487, "unreachable");
                    break;
                }
            }
        }
        else if (!game_engine_round_condition_test(_game_engine_round_condition_4))
        {
            set_camera_mode(_camera_mode_dead, 0.0f);
        }
        else if (get_camera()->get_type() != _camera_mode_static)
        {
            real_point3d position;
            bool found_camera = false;
            vector3d camera_forward;
            found_camera = game_director_get_player_cinematic_camera_position(owner_player_index, &position, &camera_forward);
            if (!found_camera)
            {
                found_camera = game_director_get_player_multiplayer_start_camera_position(owner_player_index, &position, &camera_forward);
                if (found_camera)
                {
                    generate_event(_event_warning, "game_director: unable to find cinematic camera position for initial view, falling back on a player start location.");
                }
                else
                {
                    generate_event(_event_error, "game_director: no valid cinematic camera positions or player starts for initial view!");
                }
            }
            if (found_camera)
            {
                set_camera_mode(_camera_mode_static, 0.0f);
                get_camera()->set_position(&position);
                get_camera()->set_forward(&camera_forward);
            }
        }

        if (game_is_distributed() && game_engine_coop_spawning_enabled(owner_player_index))
        {
            vector3d forward = get_last_observer_command()->forward;
            s_observer_result const * observer_result = observer_get_camera(user_index);
            real_point3d origin = observer_result->position;
            simulation_set_player_respawn_target_transform(owner_player_index, &origin, &forward);
        }
    }
    else
    {
        e_seat_state seat_state;
        e_director_perspective desired_perspective = director_game_desired_perspective(owner_unit_index, &seat_state);
        bool transition_immediate = false;
        set_watched_player(owner_player_index);
        if (get_camera()->get_target() != owner_unit_index)
        {
            get_camera()->set_target(owner_unit_index);
            transition_immediate = true;
        }
        if (desired_perspective == _director_perspective_first_person)
        {
            set_camera_mode(_camera_mode_first_person, transition_immediate ? 0.0f : g_camera_globals.game_director_exit_vehicle_transition_time);
        }
        else
        {
            bool running_trick = false;
            s_unit_camera_info unit_camera_info;
            bool is_banshee = false;
            unit_get_camera_info(owner_unit_index, &unit_camera_info);
            if (object_is_vehicle(unit_camera_info.object_index))
            {
                running_trick = vehicle_is_running_animated_trick(unit_camera_info.object_index);
                if (vehicle_get_type(unit_camera_info.object_index) == _vehicle_type_space_fighter)
                {
                    is_banshee = true;
                }
            }
            if (is_banshee)
            {
                unit_datum const * vehicle = unit_get(unit_camera_info.object_index);
                if (!running_trick
                    && reinterpret_cast<c_opaque_data<c_target_tracking_system, 0x3C, 4> const *>(vehicle->unit.target_tracking_system_storage)->get_const()->is_locked()
                    && vehicle->unit.control_flags.test(_unit_control_bit_0)
                    && false)
                {
                    set_camera_mode(_camera_mode_tracked_target, 0.75f);
                }
                else
                {
                    set_camera_mode(static_cast<e_camera_mode>(12), g_camera_globals.game_director_enter_vehicle_transition_time);
                }
            }
            else if (running_trick)
            {
                s_unit_trick_definition const * trick_definition = vehicle_get_current_trick_definition(unit_camera_info.object_index);
                if (trick_definition->trick_flags.test(_unit_trick_flag_0))
                {
                    set_camera_mode(_camera_mode_following, trick_definition->camera_interpolation_time);
                }
                else
                {
                    set_camera_mode(_camera_mode_animated_trick, trick_definition->camera_interpolation_time);
                }
            }
            else
            {
                e_camera_mode current_mode = get_camera()->get_type();
                float transition_time = g_camera_globals.game_director_enter_vehicle_transition_time;
                if (current_mode != _camera_mode_following)
                {
                    if (current_mode == _camera_mode_animated_trick)
                    {
                        transition_time = 0.0f;
                    }
                    set_camera_mode(_camera_mode_following, transition_time);
                }
            }
        }
        player_switch_gui_destroy();
    }

    c_director::update(dt);
    if (game_engine_coop_spawning_enabled(owner_player_index) && player_switched)
    {
        real_point3d position;
        get_position(&position);
        chud_minimap_ping(user_index, &position, static_cast<e_minimap_ping_cause>(3), 0);
    }
}

bool c_game_director::inhibits_input(void) const
{
    return false;
}

bool c_game_director::inhibits_facing(void) const
{
    bool inhibits = true;
    long player_index = player_mapping_get_player_by_output_user(get_output_user_index());
    if (player_index != NONE)
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
        inhibits = player->map_editor_data.player_locked_for_manipulation;
    }
    return inhibits;
}

bool c_game_director::should_draw_hud_normal(void) const
{
    return true;
}

bool c_game_director::should_draw_hud_saved_film(void) const
{
    return true;
}

e_director_perspective director_game_camera_deterministic(long unit_index, real_point3d * position, vector3d * forward)
{
    return director_game_camera_deterministic_with_type(unit_index, position, forward, _game_camera_type_default);
}

e_director_perspective director_game_camera_deterministic_with_type(long unit_index, real_point3d * position, vector3d * forward, e_game_camera_type camera_type)
{
    e_seat_state seat_state;
    e_director_perspective desired_perspective = director_game_desired_perspective(unit_index, &seat_state);
    unit_datum const * unit = unit_get(unit_index);
    if (unit->unit.flags.test(_unit_flag_31))
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, unit->unit.player_index);
        assert_tag_debug_untracked_jul_11_2011(734, player->last_controlled_unit_data.valid);
        *position = player->last_controlled_unit_data.position;
        *forward = player->last_controlled_unit_data.forward;
    }
    else if (desired_perspective == _director_perspective_first_person)
    {
        e_first_person_camera_type first_person_type = _first_person_camera_default;
        if (camera_type == _game_camera_type_1)
        {
            first_person_type = _first_person_camera_desired_aiming;
        }
        first_person_camera_deterministic(unit_index, position, forward, first_person_type);
    }
    else
    {
        following_camera_deterministic(unit_index, position, forward, _following_camera_deterministic_blending_none);
    }
    return desired_perspective;
}

bool game_director_get_player_cinematic_camera_position(long player_index, real_point3d * position_out, vector3d * forward_out)
{
    bool found_exact = false;
    bool fallback_found = false;
    assert_tag_debug_untracked_jul_11_2011(774, position_out);
    assert_tag_debug_untracked_jul_11_2011(775, forward_out);
    c_multiplayer_object_iterator<object_datum> iterator;
    iterator.begin(FLAG(_object_type_scenery), 0, 16384);
    while (!found_exact && iterator.next())
    {
        vector3d world_up;
        s_multiplayer_object_properties * object_properties = object_get_multiplayer(iterator.get_index());
        if (object_properties)
        {
            if (object_properties->get_team_designator() == game_engine_get_player_team_designator(player_index))
            {
                object_get_origin(iterator.get_index(), position_out);
                object_get_orientation(iterator.get_index(), forward_out, &world_up);
                found_exact = true;
            }
            else if (!fallback_found && object_properties->get_team_designator() == _multiplayer_team_designator_neutral)
            {
                object_get_origin(iterator.get_index(), position_out);
                object_get_orientation(iterator.get_index(), forward_out, &world_up);
                fallback_found = true;
            }
        }
    }
    return found_exact || fallback_found;
}

bool game_director_get_player_firefight_start_camera_position(long player_index, real_point3d * position_out, vector3d * forward_out)
{
    scenario * scenario = global_scenario_get();
    long chosen_index = NONE;
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(811, position_out);
    assert_tag_debug_untracked_jul_11_2011(812, forward_out);
    player_datum * player_info = DATUM_GET(player_data, player_datum, player_index);
    long desired_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    long valid_count = 0;
    for (long start_index = 0; start_index < scenario->firefight_start_cameras.count; start_index++)
    {
        s_scenario_firefight_start_camera * start = static_cast<s_scenario_firefight_start_camera *>(
            tag_block_get_element_with_size(&scenario->firefight_start_cameras, start_index, sizeof(s_scenario_firefight_start_camera)));
        long team_index = game_team_is_friendly(player_info->team, c_game_team().build_from_campaign_team(_campaign_team_covenant_player)) ? 1 : 0;
        if (TEST_BIT(start->campaign_team_mask, team_index))
        {
            chosen_index = start_index;
            if (valid_count == desired_index)
            {
                break;
            }
            valid_count++;
        }
    }
    if (chosen_index != NONE)
    {
        s_scenario_firefight_start_camera * start = static_cast<s_scenario_firefight_start_camera *>(
            tag_block_get_element_with_size(&scenario->firefight_start_cameras, chosen_index, sizeof(s_scenario_firefight_start_camera)));
        long character_definition_index = NONE;
        player_find_player_character_unit_and_variant_info(player_index, &character_definition_index, NULL);
        *position_out = start->position;
        euler_angles2d euler_facing;
        euler_facing.yaw = start->facing.yaw;
        euler_facing.pitch = start->facing.pitch;
        if (character_definition_index != NONE)
        {
            biped_definition * biped = static_cast<biped_definition *>(tag_get(BIPED_DEFINITION_TAG, character_definition_index));
            point_from_line3d(position_out, global_up3d, biped->biped.camera_height, position_out);
        }
        vector3d_from_euler_angles2d(forward_out, &euler_facing);
        success = true;
    }
    return success;
}

bool game_director_get_player_multiplayer_start_camera_position(long player_index, real_point3d * position_out, vector3d * forward_out)
{
    long spawn_object_index = game_engine_find_best_player_respawn_object_index(player_index, true);
    bool found = false;
    assert_tag_debug_untracked_jul_11_2011(880, position_out);
    assert_tag_debug_untracked_jul_11_2011(881, forward_out);
    if (spawn_object_index != NONE)
    {
        long biped_definition_index = NONE;
        player_find_player_character_unit_and_variant_info(player_index, &biped_definition_index, NULL);
        euler_angles2d facing;
        multiplayer_get_spawn_object_position_and_facing(spawn_object_index, position_out, &facing.yaw);
        facing.pitch = 0.0f;
        if (biped_definition_index != NONE)
        {
            biped_definition * biped = static_cast<biped_definition *>(tag_get(BIPED_DEFINITION_TAG, biped_definition_index));
            point_from_line3d(position_out, global_up3d, biped->biped.camera_height, position_out);
        }
        vector3d_from_euler_angles2d(forward_out, &facing);
        found = true;
    }
    return found;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
