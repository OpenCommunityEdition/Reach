#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_coop_spawning.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_coop_spawning.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_spawn_influencer.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\game\survival_mode.h"
#include "omaha\math\collisions_simple.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_types.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_render_coop_spawn_safety_status_tests = false;
s_coop_spawning_globals_definition g_coop_spawning_runtime_globals;

/* ---------- public code */

void c_coop_spawning::initialize(void)
{
    memset(&g_coop_spawning_runtime_globals, 0, sizeof(g_coop_spawning_runtime_globals));
}

void c_coop_spawning::dispose(void)
{
}

void c_coop_spawning::initialize_for_new_map(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = try_and_get_coop_spawning_globals();

    if (coop_spawning_globals != NULL)
    {
        g_coop_spawning_runtime_globals = *coop_spawning_globals;
    }
    else
    {
        generate_event(_event_error, "spawning: coop_spawning: no coop_spawning_globals tag exists, using default hard-coded values.");

        memset(&g_coop_spawning_runtime_globals, 0, sizeof(g_coop_spawning_runtime_globals));
        g_coop_spawning_runtime_globals.player_cooldown_time_seconds = 2;
        g_coop_spawning_runtime_globals.backfield_cooldown_time_seconds = 2;
        g_coop_spawning_runtime_globals.unsafe_spawn_time_seconds = 3;
        g_coop_spawning_runtime_globals.teammate_damage_time_seconds = 2;
        g_coop_spawning_runtime_globals.dead_body_switch_time_seconds = 1;
        g_coop_spawning_runtime_globals.flags.set_all();
        g_coop_spawning_runtime_globals.nearby_enemy_cylinder_height = 0.0f;
        g_coop_spawning_runtime_globals.nearby_enemy_cylinder_radius = 0.0f;
    }
}

void c_coop_spawning::dispose_from_old_map(void)
{
}

long c_coop_spawning::get_player_cooldown_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->player_cooldown_time_seconds);
}

s_coop_spawning_globals_definition const * get_runtime_coop_spawning_globals(void)
{
    return &g_coop_spawning_runtime_globals;
}

long c_coop_spawning::get_backfield_cooldown_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->backfield_cooldown_time_seconds);
}

long c_coop_spawning::get_unsafe_spawn_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->unsafe_spawn_time_seconds);
}

long c_coop_spawning::get_teammate_damage_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->teammate_damage_time_seconds);
}

long c_coop_spawning::get_dead_body_switch_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->dead_body_switch_time_seconds);
}

long c_coop_spawning::get_loadout_menu_suppression_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->loadout_menu_suppression_time_seconds);
}

long c_coop_spawning::get_loadout_menu_cooldown_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->loadout_menu_cooldown_time_seconds);
}

long c_coop_spawning::get_loadout_initial_choice_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();

    if (game_is_multiplayer() && current_game_variant() != NULL)
    {
        set_loadout_initial_choice_time_seconds(current_game_variant()->get_active_variant()->get_respawn_options()->get_initial_loadout_selection_time_seconds());
    }

    return game_seconds_integer_to_ticks(coop_spawning_globals->loadout_initial_choice_time_seconds);
}

long c_coop_spawning::get_maximum_spawn_suppression_time_ticks(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return game_seconds_integer_to_ticks(coop_spawning_globals->maximum_spawn_suppression_time_seconds);
}

bool c_coop_spawning::push_to_spawn_enabled(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_push_to_spawn_enabled_bit);
}

bool c_coop_spawning::should_show_marker(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_show_marker_on_respawn_player_bit);
}

bool c_coop_spawning::extermination_synchs_timers(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_extermination_syncs_timers_bit);
}

bool c_coop_spawning::extermination_synchs_location(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_extermination_syncs_location_bit);
}

bool c_coop_spawning::rotation_allowed_on_player(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_rotation_allowed_on_player_bit);
}

bool c_coop_spawning::rotation_allowed_on_object(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->flags.test(_coop_spawning_rotation_allowed_on_object_bit);
}

bool c_coop_spawning::should_display_loadout_menu(e_loadout_palette_type old_palette_type, e_loadout_palette_type new_palette_type)
{
    bool const always_display = !game_is_multiplayer();
    bool const display_if_changed = true;

    return always_display || (display_if_changed && old_palette_type != new_palette_type);
}

bool c_coop_spawning::player_can_respawn_on_players(long player_index)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    e_player_character_type player_character_type = player_get_character_type(player_index);
    bool player_is_spartan = player_character_type_is_spartan(player_character_type);
    bool can_respawn = false;

    if (player_is_spartan)
    {
        can_respawn = !coop_spawning_globals->flags.test(_coop_spawning_disable_spartan_respawn_on_player_bit);
    }
    else
    {
        can_respawn = !coop_spawning_globals->flags.test(_coop_spawning_disable_elite_respawn_on_player_bit);
    }

    return can_respawn;
}

bool c_coop_spawning::player_can_respawn_on_objects(long player_index)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    e_player_character_type player_character_type = player_get_character_type(player_index);
    bool player_is_spartan = player_character_type_is_spartan(player_character_type);
    bool can_respawn = false;

    if (player_is_spartan)
    {
        can_respawn = !coop_spawning_globals->flags.test(_coop_spawning_disable_spartan_respawn_on_backfield_bit);
    }
    else
    {
        can_respawn = !coop_spawning_globals->flags.test(_coop_spawning_disable_elite_respawn_on_backfield_bit);
    }

    return can_respawn;
}

float c_coop_spawning::get_nearby_enemy_cylinder_height(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->nearby_enemy_cylinder_height;
}

float c_coop_spawning::get_nearby_enemy_cylinder_radius(void)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    return coop_spawning_globals->nearby_enemy_cylinder_radius;
}

bool c_coop_spawning::safety_check_in_use(e_player_respawn_failure check)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    assert_tag_debug_untracked_jul_11_2011(305, VALID_INDEX(check, k_multiplayer_respawn_failure_count));
    return coop_spawning_globals->safety_checks[check] != _safety_check_mode_no_effect;
}

bool c_coop_spawning::safety_check_prevents_spawn(e_player_respawn_failure check)
{
    s_coop_spawning_globals_definition const * coop_spawning_globals = get_runtime_coop_spawning_globals();
    assert_tag_debug_untracked_jul_11_2011(314, VALID_INDEX(check, k_multiplayer_respawn_failure_count));
    return check >= _player_respawn_failure_none ? coop_spawning_globals->safety_checks[check] == _safety_check_mode_prevents_spawn : false;
}

void c_coop_spawning::set_loadout_menu_suppression_time_seconds(long seconds)
{
    s_coop_spawning_globals_definition * coop_spawning_globals = get_runtime_coop_spawning_globals_writeable();
    coop_spawning_globals->loadout_menu_suppression_time_seconds = static_cast<short>(seconds);
}

s_coop_spawning_globals_definition * get_runtime_coop_spawning_globals_writeable(void)
{
    return &g_coop_spawning_runtime_globals;
}

void c_coop_spawning::set_loadout_menu_cooldown_time_seconds(long seconds)
{
    s_coop_spawning_globals_definition * coop_spawning_globals = get_runtime_coop_spawning_globals_writeable();
    coop_spawning_globals->loadout_menu_cooldown_time_seconds = static_cast<short>(seconds);
}

void c_coop_spawning::set_loadout_initial_choice_time_seconds(long seconds)
{
    s_coop_spawning_globals_definition * coop_spawning_globals = get_runtime_coop_spawning_globals_writeable();
    coop_spawning_globals->loadout_initial_choice_time_seconds = static_cast<short>(seconds);
}

void c_coop_spawning::set_maximum_spawn_suppression_time_seconds(long seconds)
{
    s_coop_spawning_globals_definition * coop_spawning_globals = get_runtime_coop_spawning_globals_writeable();
    coop_spawning_globals->maximum_spawn_suppression_time_seconds = static_cast<short>(seconds);
}

e_player_respawn_failure c_coop_spawning::get_player_safety_status(long player_index)
{
    e_player_respawn_failure safety_status = _player_respawn_failure_none;

    assert_tag_debug_untracked_jul_11_2011(360, player_get(player_index)->unit_index!=NONE);

    if (safety_check_in_use(_player_respawn_failure_unsafe_area) && (player_is_in_enemy_territory(player_index) || player_is_in_soft_kill_volume(player_index)))
    {
        safety_status = _player_respawn_failure_unsafe_area;
    }

    if (!safety_check_prevents_spawn(safety_status) && safety_check_in_use(_player_respawn_failure_recently_damaged) && player_is_recently_damaged(player_index))
    {
        safety_status = _player_respawn_failure_recently_damaged;
    }

    if (!safety_check_prevents_spawn(safety_status) && safety_check_in_use(_player_respawn_failure_nearby_enemies) && player_is_near_enemy(player_index))
    {
        safety_status = _player_respawn_failure_nearby_enemies;
    }

    if (!safety_check_prevents_spawn(safety_status) && safety_check_in_use(_player_respawn_failure_near_projectiles) && player_is_near_projectiles(player_index))
    {
        safety_status = _player_respawn_failure_near_projectiles;
    }

    return safety_status;
}

bool c_coop_spawning::player_is_in_soft_kill_volume(long player_index)
{
    player_datum const * player = player_get(player_index);
    return player->soft_kill_timer.is_counting_down();
}

bool c_coop_spawning::player_is_in_enemy_territory(long player_index)
{
    bool in_enemy_territory = false;
    c_multiplayer_object_iterator<object_datum> object_iterator;
    object_iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_danger_zone_bit));

    while (object_iterator.next() && !in_enemy_territory)
    {
        s_multiplayer_object_properties const * multiplayer_properties = object_get_multiplayer(object_iterator.get_index());

        if (multiplayer_properties != NULL &&
            (multiplayer_properties->get_team_designator() == game_engine_get_player_team_designator(player_index) ||
            multiplayer_properties->get_team_designator() == _multiplayer_team_designator_neutral))
        {
            s_multiplayer_object_boundary_geometry_data boundary_geometry;
            multiplayer_object_calculate_boundary_geometry(object_iterator.get_index(), &boundary_geometry, false);
            in_enemy_territory = player_in_multiplayer_object_boundary(player_index, &boundary_geometry);

            if (g_render_coop_spawn_safety_status_tests)
            {
                multiplayer_object_submit_boundary(&boundary_geometry, in_enemy_territory ? global_real_argb_red : global_real_argb_orange, object_iterator.get_index(), NONE);
            }
        }
    }

    return in_enemy_territory;
}

bool c_coop_spawning::player_is_recently_damaged(long player_index)
{
    long unit_index = player_get(player_index)->unit_index;
    return static_cast<unit_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit))->unit.last_teammate_damage_time > game_time_get() - get_teammate_damage_time_ticks();
}

bool c_coop_spawning::player_is_near_enemy(long player_index)
{
    float cylinder_height = get_nearby_enemy_cylinder_height();
    float radius = get_nearby_enemy_cylinder_radius();
    bool is_near_enemy = false;
    real_point3d player_position;
    real_matrix4x3 player_matrix;

    object_get_origin(player_get(player_index)->unit_index, &player_position);
    matrix4x3_from_point_and_vectors(&player_matrix, &player_position, global_forward3d, global_up3d);

    if (game_is_multiplayer())
    {
        c_player_with_unit_iterator iterator;
        iterator.begin();

        while (iterator.next() && !is_near_enemy)
        {
            if (game_engine_player_is_enemy(player_index, iterator.get_index()) && player_index != iterator.get_index())
            {
                real_point3d enemy_center;
                object_get_center_of_mass(iterator.get_datum()->unit_index, &enemy_center);

                if (collision_point_in_cylinder(&enemy_center, &player_matrix, radius, cylinder_height, NULL))
                {
                    is_near_enemy = true;
                }

                if (g_render_coop_spawn_safety_status_tests)
                {
                    render_debug_sphere(false, &enemy_center, 0.1f, global_real_argb_red);
                }
            }
        }
    }
    else if (game_is_survival())
    {
        c_game_team player_team = game_get_player_team(player_index);
        c_object_iterator<unit_datum> iterator;
        iterator.begin(_object_type_mask_unit, 0);

        while (iterator.next() && !is_near_enemy)
        {
            if (game_team_is_enemy(unit_get_team_index(iterator.get_index()), player_team))
            {
                real_point3d enemy_center;
                object_get_center_of_mass(iterator.get_index(), &enemy_center);

                if (collision_point_in_cylinder(&enemy_center, &player_matrix, radius, cylinder_height, NULL))
                {
                    is_near_enemy = true;
                }

                if (g_render_coop_spawn_safety_status_tests)
                {
                    render_debug_sphere(false, &enemy_center, 0.1f, global_real_argb_red);
                }
            }
        }
    }

    if (g_render_coop_spawn_safety_status_tests)
    {
        vector3d height_vector;
        scale_vector3d(&player_matrix.up, cylinder_height, &height_vector);
        render_debug_cylinder(false, &player_matrix.position, &height_vector, radius, is_near_enemy ? global_real_argb_red : global_real_argb_orange);
    }

    return is_near_enemy;
}

bool c_coop_spawning::player_is_near_projectiles(long player_index)
{
    real_point3d player_position;
    object_get_origin(player_get(player_index)->unit_index, &player_position);
    return game_engine_spawn_influencers_projectiles_near_point(&player_position, g_render_coop_spawn_safety_status_tests);
}

bool c_coop_spawning::target_is_near_enemy(long player_index, long object_index)
{
    bool near_enemy = false;
    real_point3d enemy_center;
    s_multiplayer_object_boundary_geometry_data boundary_geometry;
    multiplayer_object_calculate_boundary_geometry(object_index, &boundary_geometry, false);

    if (game_is_multiplayer())
    {
        c_player_with_unit_iterator iterator;
        iterator.begin();

        while (iterator.next() && !near_enemy)
        {
            if (game_engine_player_is_enemy(player_index, iterator.get_index()) &&
                player_index != iterator.get_index() &&
                player_in_multiplayer_object_boundary(iterator.get_index(), &boundary_geometry))
            {
                near_enemy = true;
            }
        }
    }
    else if (game_is_survival())
    {
        c_game_team player_team = game_get_player_team(player_index);
        c_object_iterator<unit_datum> iterator;
        iterator.begin(_object_type_mask_unit, 0);

        while (iterator.next() && !near_enemy)
        {
            if (game_team_is_enemy(unit_get_team_index(iterator.get_index()), player_team))
            {
                object_get_center_of_mass(iterator.get_index(), &enemy_center);

                if (point_in_multiplayer_object_boundary(&enemy_center, &boundary_geometry))
                {
                    near_enemy = true;
                }
            }
        }
    }

    return near_enemy;
}

bool c_coop_spawning::player_is_valid_respawn_target(long dead_player_index, long target_player_index)
{
    bool valid = true;

    if (dead_player_index == k_player_index_none || target_player_index == k_player_index_none)
    {
        valid = false;
    }
    else if (!player_can_respawn_on_players(dead_player_index))
    {
        valid = false;
    }
    else
    {
        player_datum const * dead_player = player_get(dead_player_index);
        player_datum const * target_player = player_get(target_player_index);

        if (target_player->unit_index == NONE)
        {
            valid = false;
        }
        else if (game_is_survival() && target_player->team.get_campaign_team() != dead_player->team.get_campaign_team())
        {
            valid = false;
        }
        else if (!game_is_survival())
        {
            if (game_engine_get_player_team_designator(dead_player_index) == _multiplayer_team_designator_none ||
                game_engine_get_player_team_designator(target_player_index) != game_engine_get_player_team_designator(dead_player_index) ||
                player_get_fireteam_index(target_player_index) != player_get_fireteam_index(dead_player_index))
            {
                valid = false;
            }
        }
    }

    return valid;
}

bool c_coop_spawning::object_is_valid_respawn_target(long dead_player_index, long object_index)
{
    bool valid = false;

    if (dead_player_index == k_player_index_none)
    {
        valid = false;
    }
    else if (object_index == NONE)
    {
        valid = player_get(dead_player_index)->primary_respawn_object_index == NONE;

        if (!valid && !player_can_respawn_on_objects(dead_player_index))
        {
            valid = player_get_next_respawn_target_player(dead_player_index, k_player_index_none, 1) == k_player_index_none;
        }
    }
    else if (!player_can_respawn_on_objects(dead_player_index))
    {
        valid = false;
    }
    else if (game_is_survival())
    {
        if (object_has_multiplayer_properties(object_index))
        {
            s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(object_index);

            if (multiplayer_properties->type == _multiplayer_object_type_player_respawn_zone &&
                multiplayer_object_can_be_used_by_team(
                    multiplayer_properties->get_team_designator(),
                    multiplayer_properties->spawn_order,
                    player_get_multiplayer_team(dead_player_index),
                    player_get_fireteam_index(dead_player_index)))
            {
                valid = true;
            }
        }
    }
    else
    {
        s_megalo_object_datum const * megalo_object = megalo_object_datum_get(object_index, false);

        if (megalo_object != NULL)
        {
            e_multiplayer_team_designator designator = get_object_team_designator(object_index);
            long dead_player_fireteam_index = player_get_fireteam_index(dead_player_index);
            bool passes_respawn_filter = megalo_object->m_carrier_filter.player_matches_filter(dead_player_index, designator);
            bool passes_fireteam_filter = dead_player_fireteam_index == NONE || megalo_object->m_carrier_flags.test(static_cast<unsigned char>(dead_player_fireteam_index));
            bool weapon_can_be_used = !TEST_BIT(_object_type_mask_weapon, object_get_type(object_index)) || megalo_object->m_pickup_filter.player_matches_filter(dead_player_index, designator);

            if (passes_respawn_filter && passes_fireteam_filter && weapon_can_be_used)
            {
                valid = true;
            }
        }
    }

    return valid;
}

long c_coop_spawning::player_get_next_respawn_target_player(long dead_player_index, long current_player_index, long search_direction)
{
    assert_tag_debug_untracked_jul_11_2011(694, search_direction==-1 || search_direction==1);
    assert_tag_debug_untracked_jul_11_2011(695, dead_player_index!=k_player_index_none);

    long next_target_player_index = k_player_index_none;
    bool use_next = false;
    c_player_in_game_iterator player_iterator;

    if (search_direction > 0 && current_player_index == k_player_index_none)
    {
        use_next = true;
    }

    player_iterator.begin();

    while (player_iterator.next())
    {
        long player_index = player_iterator.get_index();

        if (player_index == current_player_index)
        {
            use_next = true;

            if (search_direction < 0 && next_target_player_index == k_player_index_none)
            {
                use_next = false;
            }
        }
        else if (player_is_valid_respawn_target(dead_player_index, player_index))
        {
            if (search_direction > 0 && (use_next || next_target_player_index == k_player_index_none))
            {
                next_target_player_index = player_index;
                use_next = false;
            }
            else if (search_direction < 0 && !use_next)
            {
                next_target_player_index = player_index;
            }
        }
    }

    if (next_target_player_index == k_player_index_none && player_is_valid_respawn_target(dead_player_index, current_player_index))
    {
        next_target_player_index = current_player_index;
    }

    return next_target_player_index;
}

long c_coop_spawning::player_get_next_respawn_target_object(long dead_player_index, long current_object_index, long search_direction)
{
    long next_object_index = NONE;
    bool use_next = false;

    if (game_is_survival())
    {
        c_multiplayer_object_iterator<object_datum> iterator;
        iterator.begin(FLAG(_object_type_scenery), 0, 0);

        while (iterator.next())
        {
            long object_index = iterator.get_index();

            if (object_index == current_object_index)
            {
                if (search_direction > 0)
                {
                    use_next = true;
                }
                else if (next_object_index != NONE)
                {
                    use_next = true;
                }
            }
            else if (object_is_valid_respawn_target(dead_player_index, object_index))
            {
                if (search_direction > 0 && (next_object_index == NONE || use_next))
                {
                    next_object_index = object_index;
                    use_next = false;
                }
                else if (search_direction < 0 && !use_next)
                {
                    next_object_index = object_index;
                }
            }
        }
    }
    else
    {
        c_megalo_object_iterator iterator;
        iterator.begin();

        while (iterator.next())
        {
            long object_index = iterator.get_datum()->m_object_index;

            if (object_index == current_object_index)
            {
                if (search_direction > 0)
                {
                    use_next = true;
                }
                else if (next_object_index != NONE)
                {
                    use_next = true;
                }
            }
            else if (object_is_valid_respawn_target(dead_player_index, object_index))
            {
                if (search_direction > 0 && (next_object_index == NONE || use_next))
                {
                    next_object_index = object_index;
                    use_next = false;
                }
                else if (search_direction < 0 && !use_next)
                {
                    next_object_index = object_index;
                }
            }
        }
    }

    if (next_object_index == NONE && object_is_valid_respawn_target(dead_player_index, current_object_index))
    {
        next_object_index = current_object_index;
    }

    return next_object_index;
}

void c_coop_spawning::player_get_next_respawn_target(long dead_player_index, long current_player_index, long current_object_index, long search_direction, long * player_index_out, long * object_index_out)
{
    long next_player_index = k_player_index_none;
    long next_object_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(861, object_index_out);
    assert_tag_debug_untracked_jul_11_2011(862, player_index_out);
    assert_tag_debug_untracked_jul_11_2011(863, search_direction==-1 || search_direction==1);

    next_player_index = player_get_next_respawn_target_player(dead_player_index, current_player_index, search_direction);
    next_object_index = player_get_next_respawn_target_object(dead_player_index, current_object_index, search_direction);

    if (next_player_index != k_player_index_none && next_object_index != NONE)
    {
        if (current_player_index != k_player_index_none)
        {
            if (next_player_index != player_get_next_respawn_target_player(dead_player_index, k_player_index_none, search_direction))
            {
                next_object_index = NONE;
            }
            else
            {
                next_player_index = k_player_index_none;
            }
        }
        else if (current_object_index != NONE)
        {
            if (next_object_index != player_get_next_respawn_target_object(dead_player_index, NONE, search_direction))
            {
                next_player_index = k_player_index_none;
            }
            else
            {
                next_object_index = NONE;
            }
        }
        else
        {
            next_object_index = NONE;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(902, next_object_index==NONE || next_player_index==k_player_index_none);

    *player_index_out = next_player_index;
    *object_index_out = next_object_index;
}

void c_coop_spawning::player_changed_respawn_target(long player_index)
{
    player_datum const * player = player_get(player_index);
    bool no_player_target = player->respawn_target_player_index == k_player_index_none;
    long cooldown_ticks = 0;

    if (no_player_target)
    {
        cooldown_ticks = get_player_cooldown_time_ticks();
    }
    else
    {
        cooldown_ticks = get_backfield_cooldown_time_ticks();
    }

    if (get_maximum_spawn_suppression_time_ticks() != 0)
    {
        cooldown_ticks = int_min<long>(cooldown_ticks, get_maximum_spawn_suppression_time_ticks() - player->dead_timer);
    }

    game_engine_player_set_unsafe_spawn_timer(player_index, int_max<long>(player->m_unknown_2A0, cooldown_ticks));
    game_engine_player_set_button_press_required_to_spawn(player_index, true);

    if (no_player_target && extermination_synchs_timers())
    {
        long shortest_timer = player->m_unknown_28C;
        bool team_exterminated = true;
        bool timers_differ = false;
        c_data_iterator<player_datum> player_iterator;
        player_iterator.begin(player_data);

        while (player_iterator.next() && team_exterminated)
        {
            long teammate_index = player_iterator.get_index();
            player_datum const * teammate = player_iterator.get_datum();

            if (teammate_index != player_index && teammate->team.get_multiplayer_team() == player->team.get_multiplayer_team())
            {
                if (teammate->unit_index == NONE)
                {
                    if (teammate->m_unknown_28C < shortest_timer)
                    {
                        shortest_timer = CEILING(shortest_timer, teammate->m_unknown_28C);
                    }
                    else if (teammate->m_unknown_28C > shortest_timer)
                    {
                        timers_differ = true;
                    }
                }
                else
                {
                    team_exterminated = false;
                }
            }
        }

        if (team_exterminated)
        {
            if (timers_differ)
            {
                player_iterator.begin(player_data);

                while (player_iterator.next())
                {
                    long teammate_index = player_iterator.get_index();
                    player_datum const * teammate = player_iterator.get_datum();

                    if (teammate->team.get_multiplayer_team() == player->team.get_multiplayer_team())
                    {
                        game_engine_player_set_spawn_timer(teammate_index, shortest_timer);
                    }
                }
            }
            else
            {
                game_engine_player_set_spawn_timer(player_index, shortest_timer);
            }
        }
    }
}

s_coop_spawning_globals_definition const * try_and_get_coop_spawning_globals(void)
{
    s_game_globals const * game_globals = static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));
    long coop_spawning_globals_index = NONE;

    if (game_globals != NULL)
    {
        if (game_is_survival())
        {
            s_survival_mode_globals_definition const * survival_globals = game_globals->survival_mode_globals.index != NONE
                ? static_cast<s_survival_mode_globals_definition const *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index))
                : NULL;
            coop_spawning_globals_index = survival_globals != NULL ? survival_globals->coop_spawning_globals.index : NONE;
        }
        else if (game_is_multiplayer())
        {
            s_multiplayer_globals_definition const * multiplayer_globals = game_globals->multiplayer_globals.index != NONE
                ? static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, game_globals->multiplayer_globals.index))
                : NULL;
            s_multiplayer_runtime_globals_definition const * runtime_globals = multiplayer_globals != NULL
                ? multiplayer_globals_try_and_get_runtime_data(multiplayer_globals)
                : NULL;
            coop_spawning_globals_index = runtime_globals != NULL ? runtime_globals->coop_spawning_globals.index : NONE;
        }
    }

    return coop_spawning_globals_index == NONE
        ? NULL
        : static_cast<s_coop_spawning_globals_definition const *>(tag_get(COOP_SPAWNING_GLOBALS_TAG, coop_spawning_globals_index));
}

/* ---------- private code */
