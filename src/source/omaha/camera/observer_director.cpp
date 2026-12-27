/* ---------- headers */

#include "omaha\camera\observer_director.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\director.h"
#include "omaha\camera\flying_camera.h"
#include "omaha\camera\game_director.h"
#include "omaha\camera\observer.h"
#include "omaha\camera\orbiting_camera.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\items\weapons.h"
#include "omaha\main\console.h"
#include "omaha\main\main_game.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\saved_games\saved_film.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_soft_ceilings.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\visibility\visibility_collection.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\observer_director.cpp"

/* ---------- constants */

enum
{
    _observer_director_show_hud_state_both_on = 0,
    _observer_director_show_hud_state_saved_film_off,
    _observer_director_show_hud_state_both_off,
    k_observer_director_show_hud_state_count,
};

/* ---------- definitions */

/* ---------- prototypes */

bool can_switch_to_following(long target_object_index);
bool can_switch_to_first_person(long target_object_index);
bool saved_film_manager_authored_camera_locked_for_snippet(void);
void get_good_near_object_camera_position(long best_unit_index, real_point3d * out_position, vector3d * out_forward);
bool fix_flying_camera_position(real_point3d * position);

/* ---------- globals */

/* ---------- private variables */

static e_camera_mode observer_camera_modes[] = { _camera_mode_following, _camera_mode_flying };

/* ---------- public code */

c_observer_director::c_observer_director(void) :
    c_director()
{
}

e_director_mode c_observer_director::get_type(void) const
{
    return _director_mode_observer;
}

c_observer_director::c_observer_director(e_output_user_index output_user_index) :
    c_director(output_user_index)
{
    long player_index = player_mapping_get_player_by_output_user(output_user_index);
    long unit_index = NONE;

    if (player_index != NONE)
    {
        unit_index = dead_or_alive_unit_from_output_user(output_user_index);
    }
    else
    {
        player_index = player_get_next_player_with_a_unit(NONE, NONE, NONE, 1, false, true, true, &unit_index);
    }

    if (unit_index != NONE)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        if (unit->object.damage_flags.test(_object_dead_bit))
        {
            set_camera_mode(_camera_mode_dead, 0.0f);
            get_camera()->set_target(unit_index);
        }
        else
        {
            set_camera_mode(_camera_mode_following, 0.0f);
            get_camera()->set_target(unit_index);
        }
        m_current_camera_mode_index = 0;
        m_desired_camera_mode = get_camera()->get_type();
        m_ever_had_target = true;
    }
    else
    {
        set_camera_mode(_camera_mode_flying, 0.0f);
        m_current_camera_mode_index = 1;
        m_desired_camera_mode = _camera_mode_first_person;
        m_ever_had_target = false;
    }
    m_show_hud_state = _observer_director_show_hud_state_both_on;
}

void c_observer_director::update(float dt)
{
    e_controller_index controller_index = get_controller_index();
    bool rotate_hud_state = false;

    update_game_changing_cameras();
    if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
    {
        s_game_input_state * input_state = NULL;
        c_abstract_button * trigger;
        input_abstraction_get_input_state(controller_index, &input_state);
        trigger = &input_state->abstract_gamepad_buttons[_button_jump];
        if (trigger->locked())
        {
            trigger->unlock();
        }

        {
            bool gui_visible = true;
            if (in_free_camera_mode())
            {
                gui_visible = false;
            }
            else
            {
                if (player_switch_update())
                {
                    m_desired_camera_mode = _camera_mode_following;
                    set_camera_mode(m_desired_camera_mode, 0.0f);
                }

                gui_visible = gui_visible && m_show_hud_state == _observer_director_show_hud_state_both_on;
            }
            gui_visible = gui_visible && !cinematic_in_progress();
            if (gui_visible)
            {
                player_switch_gui_create_or_update();
            }
            else
            {
                player_switch_gui_destroy();
            }
        }
        update_user_changing_cameras(input_state);

        {
            bool start_menu_active = cui_screen_manager_get()->category_active(static_cast<e_window_index>(4), _cui_screen_category_start_menu);
            if (!start_menu_active && input_state->abstract_gamepad_buttons[_button_start].down_frames() == 1)
            {
                rotate_hud_state = true;
            }
        }
    }
    if (rotate_hud_state)
    {
        e_camera_mode current_camera_mode = get_camera()->get_type();
        if (in_free_camera_mode() || current_camera_mode == _camera_mode_dead)
        {
            m_show_hud_state = (m_show_hud_state != _observer_director_show_hud_state_both_on)
                ? _observer_director_show_hud_state_both_on
                : _observer_director_show_hud_state_both_off;
        }
        else
        {
            m_show_hud_state = (m_show_hud_state + 1) % k_observer_director_show_hud_state_count;
        }
    }
    if (get_camera()->get_type() == _camera_mode_dead || get_camera()->get_type() == _camera_mode_respawning)
    {
        long target_object_index = get_camera()->get_target();
        if (target_object_index != NONE
            && c_game_director::get_dead_desired_camera_mode(target_object_index, get_output_user_index()) == _camera_mode_orbiting)
        {
            if (set_camera_mode(_camera_mode_orbiting, 0.0f))
            {
                c_orbiting_camera * camera = static_cast<c_orbiting_camera *>(get_camera());
                camera->set_target(target_object_index);
                camera->set_forward(&get_last_observer_command()->forward);
                camera->set_distance(g_camera_globals.orbiting_camera_maximum_distance);
            }
        }
    }
    if (get_camera()->get_type() != _camera_mode_scripted
        && get_camera()->get_type() != _camera_mode_flying
        && get_camera()->get_type() != _camera_mode_authored
        && get_watched_player() != NONE)
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, get_watched_player());
        if (player->unit_index != NONE)
        {
            if (get_camera()->get_target() != player->unit_index)
            {
                set_camera_mode(m_desired_camera_mode, 0.0f);
                get_camera()->set_target(player->unit_index);
            }
        }
        else if (player->dead_unit_index != NONE)
        {
            e_camera_mode current_camera_mode = get_camera()->get_type();
            if (current_camera_mode == _camera_mode_first_person || current_camera_mode == _camera_mode_following)
            {
                set_camera_mode(_camera_mode_dead, 0.0f);
                get_camera()->set_target(player->dead_unit_index);
            }
            else if (current_camera_mode == _camera_mode_orbiting)
            {
                bool unit_is_valid = object_try_and_get_and_verify_type(player->dead_unit_index, _object_type_mask_unit) != NULL;
                bool unit_is_biped = unit_is_valid && TEST_BIT(_object_type_mask_biped, object_get_type(player->dead_unit_index));
                if (unit_is_valid && unit_is_biped && biped_fell_to_death(player->dead_unit_index))
                {
                    set_camera_mode(_camera_mode_dead, 0.0f);
                    get_camera()->set_target(player->dead_unit_index);
                }
            }
        }
    }
    if (get_camera()->get_target() != NONE)
    {
        s_location location;
        m_ever_had_target = true;
        object_get_location(get_camera()->get_target(), &location);
        if (location.cluster_reference.bsp_index == NONE)
        {
            select_fallback_target();
        }
    }
    else if (!in_free_camera_mode())
    {
        long player_index = get_watched_player();
        bool need_fallback = true;
        if (player_index != NONE)
        {
            player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
            if (player->unit_index == NONE && player->dead_unit_index == NONE
                && game_is_predicted() && game_is_playback()
                && !player->flags.test(_player_initial_spawn_bit))
            {
                if (game_engine_is_sandbox())
                {
                    need_fallback = false;
                }
            }
        }
        if (need_fallback)
        {
            select_fallback_target();
        }
    }
    if (get_camera()->get_type() == _camera_mode_flying)
    {
        c_flying_camera * camera = static_cast<c_flying_camera *>(get_camera());
        camera->set_collision(true);
        check_for_teleport();
    }
    c_director::update(dt);
}

bool c_observer_director::should_draw_hud_normal(void) const
{
    return m_show_hud_state != _observer_director_show_hud_state_both_off
        && (!in_free_camera_mode() || !game_is_playback());
}

bool c_observer_director::should_draw_hud_saved_film(void) const
{
    bool show_hud = false;
    if (saved_film_manager_film_is_ended(NULL))
    {
    }
    else
    {
        show_hud = m_show_hud_state == _observer_director_show_hud_state_both_on;
    }
    return show_hud;
}

bool c_observer_director::inhibits_input(void) const
{
    return true;
}

void c_observer_director::select_fallback_target(void)
{
    long next_unit_index = NONE;
    long next_player_index = player_get_next_player_with_a_unit(NONE, NONE, NONE, 1, false, true, false, &next_unit_index);
    if (next_player_index != NONE)
    {
        set_watched_player(next_player_index);

        assert_tag_debug_untracked_jul_11_2011(376, next_unit_index!=NONE);

        get_camera()->set_target(next_unit_index);
    }
}

bool c_observer_director::inhibits_facing(void) const
{
    return true;
}

void c_observer_director::update_game_changing_cameras(void)
{
    e_camera_mode camera_mode = get_camera()->get_type();
    long target_object_index = get_camera()->get_target();
    long camera_target_player_index = player_index_from_unit_index(target_object_index);
    if (camera_target_player_index != NONE && camera_mode != _camera_mode_authored && camera_mode != _camera_mode_scripted)
    {
        long camera_target_unit_index = player_get_unit_index_even_if_dead(camera_target_player_index);
        e_seat_state seat_state;
        e_director_perspective desired_perspective = director_game_desired_perspective(camera_target_unit_index, &seat_state);
        if (m_desired_camera_mode == _camera_mode_first_person && desired_perspective == _director_perspective_third_person)
        {
            if (can_switch_to_following(camera_target_unit_index))
            {
                set_camera_mode(_camera_mode_following, g_camera_globals.game_director_enter_vehicle_transition_time);
            }
        }
        else if (m_desired_camera_mode == _camera_mode_first_person && desired_perspective == _director_perspective_first_person && can_switch_to_first_person(camera_target_unit_index))
        {
            set_camera_mode(_camera_mode_first_person, g_camera_globals.game_director_enter_vehicle_transition_time);
        }
    }
}

bool can_switch_to_following(long target_object_index)
{
    bool can_switch = false;
    if (target_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(target_object_index)))
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(target_object_index, _object_type_mask_unit));
        can_switch = !unit->object.damage_flags.test(_object_dead_bit);
    }
    return can_switch;
}

bool can_switch_to_first_person(long target_object_index)
{
    bool can_switch = false;
    if (target_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(target_object_index)))
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(target_object_index, _object_type_mask_unit));
        long weapon_index = unit_inventory_get_weapon(
            target_object_index,
            static_cast<object_datum const *>(object_get_and_verify_type_const(target_object_index, _object_type_mask_unit))->unit.current_weapon_index);
        can_switch = true;
        if (can_switch && weapon_index != NONE)
        {
            can_switch = !weapon_is_support_weapon(weapon_index);
        }
        if (can_switch)
        {
            e_seat_state seat_state;
            e_director_perspective desired_perspective = director_game_desired_perspective(target_object_index, &seat_state);
            if (desired_perspective == _director_perspective_third_person)
            {
                can_switch = false;
            }
        }
        if (can_switch)
        {
            if (unit->object.damage_flags.test(_object_dead_bit))
            {
                can_switch = false;
            }
        }
        if (can_switch && game_is_playback())
        {
            can_switch = c_saved_film_director::unit_is_film_recorder(target_object_index);
        }
    }
    return can_switch;
}

void c_observer_director::update_user_changing_cameras(s_game_input_state * input_state)
{
    e_camera_mode camera_mode = get_camera()->get_type();
    long target_object_index = get_camera()->get_target();
    bool user_changed_camera_modes = false;
    bool camera_is_locked_authored_camera = camera_mode == _camera_mode_authored && saved_film_manager_authored_camera_locked_for_snippet();

    assert_tag_debug_untracked_jul_11_2011(508, input_state);

    if (!camera_is_locked_authored_camera
        && camera_mode != _camera_mode_scripted
        && input_state->abstract_gamepad_buttons[_button_crouch].down_frames() == 1)
    {
        long const old_camera_mode_index = m_current_camera_mode_index;
        real_point3d new_flying_camera_position;
        bool suppress_change;

        m_current_camera_mode_index = static_cast<unsigned char>((m_current_camera_mode_index + 1) % NUMBEROF(observer_camera_modes));
        suppress_change = false;
        new_flying_camera_position = observer_get_camera(get_output_user_index())->position;
        if (get_camera()->get_type() == _camera_mode_first_person)
        {
            new_flying_camera_position.z += 0.15f;
        }
        if (observer_camera_modes[m_current_camera_mode_index] == camera_mode)
        {
            m_current_camera_mode_index = static_cast<unsigned char>((m_current_camera_mode_index + 1) % NUMBEROF(observer_camera_modes));
        }
        if (observer_camera_modes[m_current_camera_mode_index] == _camera_mode_flying
            && !fix_flying_camera_position(&new_flying_camera_position))
        {
            user_interface_play_sound(_ui_global_sound_effect_failure, NONE);
            m_current_camera_mode_index = static_cast<unsigned char>(old_camera_mode_index);
            suppress_change = true;
        }
        if (!suppress_change)
        {
            user_changed_camera_modes = set_camera_mode(observer_camera_modes[m_current_camera_mode_index], 0.0f);
            switch (observer_camera_modes[m_current_camera_mode_index])
            {
            case _camera_mode_flying:
            {
                c_flying_camera * camera = static_cast<c_flying_camera *>(get_camera());

                camera->set_target(NONE);
                camera->set_position(&new_flying_camera_position);
                camera->set_forward(&observer_get_camera(get_output_user_index())->forward);
                camera->set_next_move_instantly();
                output_message("flying camera");
            }
            break;
            case _camera_mode_following:
            {
                bool found = false;

                if (!found)
                {
                    collision_result collision;
                    float const k_distance = 100.0f;
                    vector3d ray;
                    bool hit;

                    scale_vector3d(&observer_get_camera(get_output_user_index())->forward, k_distance, &ray);
                    hit = collision_test_vector(
                        collision_test_flags_or(_collision_test_for_vehicles_flags, collision_test_flags_build(0, FLAG(_collision_test_objects_bipeds_bit))),
                        &observer_get_camera(get_output_user_index())->position,
                        &ray,
                        NONE,
                        NONE,
                        &collision);

                    if (hit && collision.object_index != NONE && object_get_type(collision.object_index) == _object_type_biped)
                    {
                        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(collision.object_index, _object_type_mask_unit));

                        if (unit->unit.m_unknown_1CC != NONE)
                        {
                            set_watched_player(unit->unit.m_unknown_1CC);
                            get_camera()->set_target(collision.object_index);
                            found = true;
                        }
                    }
                }
                if (!found)
                {
                    long unit_index = NONE;
                    long player_index = player_get_next_player_with_a_unit(NONE, get_watched_player(), NONE, 0, true, true, true, &unit_index);
                    if (player_index != NONE)
                    {
                        assert_tag_debug_untracked_jul_11_2011(611, unit_index!=NONE);

                        set_watched_player(player_index);
                        get_camera()->set_target(unit_index);
                        found = true;
                    }
                }
                if (!found)
                {
                    get_camera()->set_target(NONE);
                }
                if (get_watched_player() != NONE)
                {
                    char name_buffer[16];

                    wchar_string_to_ascii_string(DATUM_GET(player_data, player_datum, get_watched_player())->current_configuration.host.name, name_buffer, NUMBEROF(name_buffer), NULL);
                    output_message("following %s", name_buffer);
                }
                m_desired_camera_mode = _camera_mode_following;
            }
            break;
            default:
                halt_tag_debug_untracked_jul_11_2011(640, "unreachable");
                break;
            }
        }
    }
    if (camera_mode != _camera_mode_authored && camera_mode != _camera_mode_scripted && !user_changed_camera_modes)
    {
        if (input_state->abstract_gamepad_buttons[_button_fire_primary].down_frames() == 1)
        {
            if (get_camera()->get_type() == _camera_mode_orbiting)
            {
                if (can_switch_to_following(target_object_index))
                {
                    set_camera_mode(_camera_mode_following, 0.5f);
                    get_camera()->set_target(target_object_index);
                    m_desired_camera_mode = _camera_mode_following;
                }
            }
            else if (get_camera()->get_type() == _camera_mode_following)
            {
                set_camera_mode(_camera_mode_orbiting, 0.5f);
                get_camera()->set_target(target_object_index);
                m_desired_camera_mode = _camera_mode_orbiting;
            }
        }
        else if (input_state->abstract_gamepad_buttons[_button_fire_secondary].down_frames() == 1)
        {
            if (get_camera()->get_type() == _camera_mode_first_person)
            {
                set_camera_mode(_camera_mode_following, 0.0f);
                get_camera()->set_target(target_object_index);
                m_desired_camera_mode = _camera_mode_following;
            }
            else if (get_camera()->get_type() == _camera_mode_following || get_camera()->get_type() == _camera_mode_orbiting)
            {
                if (can_switch_to_first_person(target_object_index))
                {
                    set_camera_mode(_camera_mode_first_person, 0.0f);
                    get_camera()->set_target(target_object_index);
                    m_desired_camera_mode = _camera_mode_first_person;
                }
            }
        }
        else if (get_camera()->get_type() == _camera_mode_following)
        {
            if (input_state->pitch != 0.0f
                || input_state->yaw != 0.0f
                || input_state->forward_movement != 0.0f
                || input_state->strafe != 0.0f
                || input_state->abstract_gamepad_buttons[_button_scope_zoom].down_amount() != 0.0f
                || input_state->abstract_gamepad_buttons[_button_lean_left].down_amount() != 0.0f)
            {
                set_camera_mode(_camera_mode_orbiting, 0.5f);
                get_camera()->set_target(target_object_index);
                static_cast<c_orbiting_camera *>(get_camera())->set_distance(get_last_observer_command()->focus_distance);
                m_desired_camera_mode = _camera_mode_orbiting;
            }
        }
    }
}

bool saved_film_manager_authored_camera_locked_for_snippet(void)
{
    return false;
}

void c_observer_director::check_for_teleport(void)
{
    if (game_is_playback() && observer_result_valid(get_output_user_index()))
    {
        bool outside_of_world = false;
        bool in_active_pvs = true;
        bool in_zone_set_switch_volume = false;
        bool outside_safe_zone = false;
        real_point3d position;
        s_location location;

        position = observer_get_camera(get_output_user_index())->position;
        scenario_location_from_point(&location, &position);
        outside_of_world = !scenario_location_valid(location);
        if (!player_control_get_machinima_camera_enabled())
        {
            outside_safe_zone = !scenario_position_inside_safe_zone(&position, true)
                || scenario_kill_trigger_volume_test_camera(&position);
        }

        if (game_is_campaign() && !outside_of_world)
        {
            s_game_cluster_bit_vectors pvs;
            long current_zone_set_index;

            players_compute_combined_pvs(&pvs, false, NULL);
            if (game_clusters_test(&pvs, location.cluster_reference))
            {
                in_active_pvs = true;
            }
            current_zone_set_index = scenario_zone_set_index_get();
            if (current_zone_set_index != NONE)
            {
                scenario const * current_scenario = global_scenario_get();

                for (long zone_set_switch_trigger_volume_index = 0; zone_set_switch_trigger_volume_index < current_scenario->zone_set_switch_trigger_volumes.count; zone_set_switch_trigger_volume_index++)
                {
                    if (zone_set_switch_trigger_volume_is_enabled(zone_set_switch_trigger_volume_index))
                    {
                        s_scenario_zone_set_switch_trigger_volume const * trigger_volume = static_cast<s_scenario_zone_set_switch_trigger_volume const *>(
                            tag_block_get_element_with_size(&current_scenario->zone_set_switch_trigger_volumes, zone_set_switch_trigger_volume_index, sizeof(s_scenario_zone_set_switch_trigger_volume)));
                        if (trigger_volume->commit_zone_set_index != NONE
                            && trigger_volume->commit_zone_set_index != current_zone_set_index
                            && scenario_trigger_volume_test_point(trigger_volume->trigger_volume_index, &position))
                        {
                            in_zone_set_switch_volume = true;
                            break;
                        }
                    }
                }
            }
        }

        if (outside_of_world || !in_active_pvs || in_zone_set_switch_volume || outside_safe_zone)
        {
            long best_unit_index = NONE;
            float best_unit_distance_sqr = k_real_max;
            c_data_iterator<player_datum> player_iterator;

            player_iterator.begin(player_data);
            while (player_iterator.next())
            {
                long unit_index = player_get_unit_index_even_if_dead(player_iterator.get_index());
                if (unit_index != NONE)
                {
                    bool consider_teleport_to = true;

                    if (TEST_BIT(_object_type_mask_biped, object_get_type(unit_index)))
                    {
                        consider_teleport_to = !biped_fell_to_death(unit_index);
                    }
                    if (consider_teleport_to)
                    {
                        real_point3d center;
                        float radius;
                        float distance_sqr;

                        object_get_bounding_sphere(unit_index, &center, &radius);
                        distance_sqr = distance_squared3d(&center, &position);
                        if (best_unit_index == NONE || distance_sqr < best_unit_distance_sqr)
                        {
                            best_unit_index = unit_index;
                            best_unit_distance_sqr = distance_sqr;
                        }
                    }
                }
            }

            if (best_unit_index != NONE)
            {
                c_flying_camera * camera;
                vector3d forward;
                real_point3d position;

                get_good_near_object_camera_position(best_unit_index, &position, &forward);

                assert_tag_debug_untracked_jul_11_2011(819, get_camera()->get_type()==_camera_mode_flying);

                camera = static_cast<c_flying_camera *>(get_camera());
                camera->set_position(&position);
                camera->set_forward(&forward);
                camera->set_roll(0.0f);
                camera->set_next_move_instantly();
            }
        }
    }
}

void get_good_near_object_camera_position(long best_unit_index, real_point3d * out_position, vector3d * out_forward)
{
    long parent_object_index = object_get_ultimate_parent(best_unit_index);
    real_point3d center;
    float radius;
    object_get_bounding_sphere(parent_object_index, &center, &radius);
    real_matrix4x3 const * world_matrix = object_get_node_matrix(parent_object_index, 0);
    long object_type = object_get_type(parent_object_index);
    vector3d forward = world_matrix->forward;
    if (object_type == _object_type_biped)
    {
        unit_get_looking_vector(parent_object_index, &forward);
    }
    forward.k *= 0.3f;
    normalize3d(&forward);
    vector3d offset_from_parent;
    subtract_vectors3d(global_up3d, &forward, &offset_from_parent);
    float magnitude = magnitude3d(&offset_from_parent);
    if (magnitude > k_real_epsilon)
    {
        scale_vector3d(&offset_from_parent, radius / magnitude, &offset_from_parent);
    }
    else
    {
        offset_from_parent = *global_up3d;
    }
    real_point3d new_camera_position;
    point_from_line3d(&world_matrix->position, &offset_from_parent, 1.0f, &new_camera_position);
    scenario_soft_ceilings_pin_camera_position(&new_camera_position, g_camera_globals.flying_camera_bounding_sphere_radius, 10.0f);
    s_location camera_pos_location;
    scenario_location_from_point(&camera_pos_location, &new_camera_position);
    if (!scenario_location_valid(camera_pos_location))
    {
        new_camera_position = world_matrix->position;
    }
    *out_position = new_camera_position;
    *out_forward = forward;
}

bool fix_flying_camera_position(real_point3d * position)
{
    assert_tag_debug_untracked_jul_11_2011(897, position!=NULL);

    s_collision_test_flags flying_camera_collision_test_flags = collision_test_flags_or(
        _collision_test_environment_flags,
        collision_test_flags_build(
            FLAG(_collision_test_soft_ceilings_bit) | FLAG(_collision_test_ignore_non_camera_camera_collision_bit),
            FLAG(_collision_test_objects_bit)));
    bool result = true;

    if (scenario_soft_ceilings_pin_camera_position(position, g_camera_globals.flying_camera_bounding_sphere_radius, 10.0f))
    {
        if (scenario_soft_ceilings_pin_camera_position(position, g_camera_globals.flying_camera_bounding_sphere_radius, 10.0f))
        {
            result = false;
        }
        else if (collision_test_point(flying_camera_collision_test_flags, position, NONE, NONE))
        {
            result = false;
        }
        else if (collision_test_sphere(flying_camera_collision_test_flags, position, g_camera_globals.flying_camera_bounding_sphere_radius, NONE, NONE))
        {
            result = false;
        }
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
