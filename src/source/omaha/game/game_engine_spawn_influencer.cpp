#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_spawn_influencer.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_spawn_influencer.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\equipment.h"
#include "omaha\items\projectiles.h"
#include "omaha\items\weapons.h"
#include "omaha\main\main_game.h"
#include "omaha\math\collisions_simple.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#include <math.h>
#include <string.h>

/* ---------- constants */

static float const k_default_dead_teammate_influencer_duration_seconds = 15.0f;
static float const k_minimum_ally_time_since_teammate_damage_seconds = 3.0f;
static float const k_minimum_vehicle_velocity_for_influence_casting = 0.05f;
static float const k_maximum_projectile_velocity_for_influence_casting = 100.0f;
static float const k_minimum_object_velocity_for_pill_elongation = 0.01f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_spawn_influencer_globals g_spawn_influencer_globals;

/* ---------- public code */

void game_engine_spawn_influencers_initialize(void)
{
    g_spawn_influencer_globals.debug_flags.clear();
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_active_bit, false);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_respawn_zones_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_proximity_forbid_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_vehicles_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_weapons_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_projectiles_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_equipment_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_enemies_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_teammates_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_dead_teammates_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_random_weight_component_bit, false);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_nominal_weight_bit, true);
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_natural_weight_bit, true);
    g_spawn_influencer_globals.debug_player_index = NONE;
    g_spawn_influencer_globals.debug_respawn_state_index = NONE;
    game_engine_spawn_influencers_initialize_for_new_map();
}

void game_engine_spawn_influencers_dispose(void)
{
}

void game_engine_spawn_influencers_initialize_for_new_map(void)
{
    for (long death_record_index = 0; death_record_index < game_engine_globals->dead_player_records.get_count(); death_record_index++)
    {
        game_engine_globals->dead_player_records[death_record_index].player_index = NONE;
    }

    for (long saved_spawn_state_index = 0; saved_spawn_state_index < NUMBEROF(g_spawn_influencer_globals.saved_respawn_state); saved_spawn_state_index++)
    {
        g_spawn_influencer_globals.saved_respawn_state[saved_spawn_state_index].absolute_player_index = NONE;
        g_spawn_influencer_globals.saved_respawn_state[saved_spawn_state_index].count = 0;
    }

    g_spawn_influencer_globals.current_debug_respawn_state.absolute_player_index = NONE;
    g_spawn_influencer_globals.current_debug_respawn_state.count = 0;
}

void game_engine_spawn_influencers_dispose_from_old_map(void)
{
}

void game_engine_spawn_influencers_initialize_for_new_round(void)
{
    for (long death_record_index = 0; death_record_index < game_engine_globals->dead_player_records.get_count(); death_record_index++)
    {
        game_engine_globals->dead_player_records[death_record_index].player_index = NONE;
    }
}

void game_engine_spawn_influencers_update(void)
{
    if (current_game_engine() != NULL && current_game_engine()->desires_influence_based_spawning())
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();
        c_multiplayer_object_iterator<object_datum> iterator;
        iterator.begin(FLAG(_object_type_scenery), 0, 0);

        while (iterator.next())
        {
            s_multiplayer_object_properties * multiplayer_properties = object_get_multiplayer(iterator.get_index());

            if (multiplayer_properties != NULL)
            {
                multiplayer_properties->respawn_weight_randomness = _real_random_range(
                    get_random_seed_address(),
                    "spawn point",
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    247,
                    0.0f,
                    multiplayer_constants != NULL ? multiplayer_constants->maximum_random_spawn_bias : 10.0f);
            }
        }

        if (game_options_valid() && game_is_multiplayer() && g_spawn_influencer_globals.debug_player_index != NONE)
        {
            game_engine_spawn_influencers_update_tracked_player();
        }
    }
}

void game_engine_spawn_influencers_render(void)
{
    if (game_options_valid() && game_is_multiplayer() && game_in_progress())
    {
        game_engine_spawn_influencer_collection_render_debug(&g_spawn_influencer_globals.current_debug_respawn_state);
        game_engine_spawn_point_weights_render_debug(&g_spawn_influencer_globals.current_debug_respawn_state);
        game_engine_spawn_influencers_tracked_player_render_debug();
    }
}

void game_engine_spawn_influencers_build_collection_for_player(long player_index, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_build_collection_for_player", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 286);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    player_datum const * player = player_get(player_index);
    assert_tag_debug_untracked_jul_11_2011(290, spawn_influencer_collection!=NULL);
    spawn_influencer_collection->absolute_player_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
    spawn_influencer_collection->count = 0;
    game_engine_spawn_influencers_add_user_placed_influence(player_index, spawn_influencer_collection);
    game_engine_spawn_influence_add_netgame_goal_object_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_enemy_forbid_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_enemy_bias_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_ally_bias(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_dead_teammate_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_weapon_influence(player_index, player, spawn_influencer_collection);
    game_engine_spawn_influencers_add_vehicle_influence(player, spawn_influencer_collection);
    game_engine_spawn_influence_add_projectile_influence(player, spawn_influencer_collection);
    game_engine_spawn_influence_add_equipment_influence(player, spawn_influencer_collection);

    profile.end();
}

void game_engine_spawn_influencer_record_player_spawn(long player_index)
{
    if (game_options_valid() && game_is_multiplayer())
    {
        player_datum const * player = player_get(player_index);

        if (!player->flags.test(_player_flag_3))
        {
            s_dynamic_spawn_influencer_collection * spawn_influencer_collection = NULL;

            for (long collection_index = 0; collection_index < NUMBEROF(g_spawn_influencer_globals.saved_respawn_state); collection_index++)
            {
                if (g_spawn_influencer_globals.saved_respawn_state[collection_index].absolute_player_index == NONE)
                {
                    spawn_influencer_collection = &g_spawn_influencer_globals.saved_respawn_state[collection_index];
                    break;
                }
            }

            if (spawn_influencer_collection == NULL)
            {
                spawn_influencer_collection = &g_spawn_influencer_globals.saved_respawn_state[0];
                memmove(
                    &g_spawn_influencer_globals.saved_respawn_state[1],
                    &g_spawn_influencer_globals.saved_respawn_state[0],
                    sizeof(g_spawn_influencer_globals.saved_respawn_state) - sizeof(g_spawn_influencer_globals.saved_respawn_state[0]));
            }

            game_engine_spawn_influencers_build_collection_for_player(player_index, spawn_influencer_collection);
        }
    }
}

void game_engine_spawn_influencer_record_player_death(long player_index)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencer_record_player_death", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 361);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (game_options_valid() && game_is_multiplayer())
    {
        short absolute_player_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));

        if (VALID_INDEX(absolute_player_index, k_network_maximum_players_per_session))
        {
            player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, player_index));

            if (player != NULL && player->unit_index != NONE)
            {
                real_matrix4x3 object_matrix;
                object_get_world_matrix(player->unit_index, &object_matrix);
                memmove(
                    &game_engine_globals->dead_player_records[1],
                    &game_engine_globals->dead_player_records[0],
                    (game_engine_globals->dead_player_records.get_count() - 1) * sizeof(s_dead_player_info));
                game_engine_globals->dead_player_records[0].player_index = player_index;
                game_engine_globals->dead_player_records[0].time_of_death = game_time_get();
                game_engine_globals->dead_player_records[0].location = object_matrix.position;
            }
        }
    }
}

bool game_engine_spawn_influencer_test_point(real_point3d const * point, s_dynamic_spawn_influencer const * influencer, float * out_percentage_of_nominal_weight)
{
    assert_tag_debug_untracked_jul_11_2011(403, point!=NULL);
    assert_tag_debug_untracked_jul_11_2011(404, influencer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(405, out_percentage_of_nominal_weight!=NULL);

    bool collision;
    *out_percentage_of_nominal_weight = 0.0f;

    switch (influencer->shape)
    {
    case _spawn_influencer_shape_cylinder:
        {
            float radial_distance;
            collision = collision_point_in_cylinder(point, &influencer->transform, MAX(influencer->geometry.cylinder.full_weight_radius, influencer->geometry.cylinder.falloff_radius), influencer->geometry.cylinder.height, &radial_distance);

            if (collision)
            {
                if (radial_distance <= influencer->geometry.cylinder.full_weight_radius)
                {
                    *out_percentage_of_nominal_weight = 1.0f;
                }
                else
                {
                    float gradient_distance = influencer->geometry.cylinder.falloff_radius - influencer->geometry.cylinder.full_weight_radius;

                    if (gradient_distance > k_real_epsilon)
                    {
                        c_function_definition const * falloff_function = NULL;

                        if (influencer->geometry.cylinder.falloff_function->count != 0)
                        {
                            falloff_function = static_cast<c_function_definition const *>(tag_block_get_element_with_size(influencer->geometry.cylinder.falloff_function, 0, sizeof(c_function_definition)));
                        }

                        *out_percentage_of_nominal_weight = (influencer->geometry.cylinder.falloff_radius - radial_distance) / gradient_distance;

                        if (falloff_function != NULL)
                        {
                            *out_percentage_of_nominal_weight = falloff_function->evaluate_scalar(1.0f - *out_percentage_of_nominal_weight, 0.0f);
                        }
                    }
                    else
                    {
                        *out_percentage_of_nominal_weight = 1.0f;
                    }
                }
            }
        }
        break;
    case _spawn_influencer_shape_pill:
        collision = collision_point_in_pill(point, &influencer->transform, influencer->geometry.pill.radius, influencer->geometry.pill.height, NULL);

        if (collision)
        {
            *out_percentage_of_nominal_weight = 1.0f;
        }
        break;
    case _spawn_influencer_shape_cone:
        {
            vector3d cone_axis;
            matrix4x3_transform_vector(&influencer->transform, global_forward3d, &cone_axis);
            fast_normalize3d(&cone_axis);
            float axial_distance;
            collision = collision_point_in_cone(point, &influencer->transform, &cone_axis, MAX(influencer->geometry.cone.full_weight_range, influencer->geometry.cone.falloff_range), influencer->geometry.cone.radius, &axial_distance, NULL);

            if (collision)
            {
                if (axial_distance <= influencer->geometry.cone.full_weight_range)
                {
                    *out_percentage_of_nominal_weight = 1.0f;
                }
                else
                {
                    float gradient_distance = influencer->geometry.cone.falloff_range - influencer->geometry.cone.full_weight_range;

                    if (gradient_distance > k_real_epsilon)
                    {
                        *out_percentage_of_nominal_weight = (influencer->geometry.cone.falloff_range - axial_distance) / gradient_distance;
                    }
                    else
                    {
                        *out_percentage_of_nominal_weight = 1.0f;
                    }
                }
            }
        }
        break;
    case _spawn_influencer_shape_box:
        collision = collision_point_in_box(point, &influencer->transform, influencer->geometry.box.width, influencer->geometry.box.length, influencer->geometry.box.height);

        if (collision)
        {
            *out_percentage_of_nominal_weight = 1.0f;
        }
        break;
    case _spawn_influencer_shape_sphere:
        collision = collision_point_in_sphere(point, &influencer->transform.position, influencer->geometry.sphere.radius);

        if (collision)
        {
            *out_percentage_of_nominal_weight = 1.0f;
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(544, "unreachable");
        break;
    }

    *out_percentage_of_nominal_weight = PIN(*out_percentage_of_nominal_weight, 0.0f, 1.0f);
    return collision;
}

float game_engine_calculate_cumulative_spawn_location_weight(real_point3d const * spawn_point, bool spawn_is_initial_player_spawn, bool spawn_point_is_initial_spawn_point_type, float natural_spawn_point_weight, float randomness, s_dynamic_spawn_influencer_collection const * spawn_influencer_collection)
{
    assert_tag_debug_untracked_jul_11_2011(560, spawn_point!=NULL);
    assert_tag_debug_untracked_jul_11_2011(561, spawn_influencer_collection!=NULL);

    float capped_weight = 0.0f;
    float weight = natural_spawn_point_weight + randomness;
    float overall_minimum = 0.0f;
    float overall_maximum = 0.0f;

    for (long influencer_index = 0; influencer_index < spawn_influencer_collection->count; influencer_index++)
    {
        s_dynamic_spawn_influencer const * influencer = &spawn_influencer_collection->influencers[influencer_index];
        bool weight_is_capped = false;
        float weight_minimum = game_engine_spawn_influencer_get_minimum_weight_cap(influencer, 1.0f);
        float weight_maximum = game_engine_spawn_influencer_get_maximum_weight_cap(influencer, 1.0f);
        float weight_percentage;

        if (weight_maximum != k_real_max)
        {
            assert_tag_debug_untracked_jul_11_2011(581, weight_minimum!=k_real_min);

            if (weight_maximum < overall_maximum - 1.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(586, weight_minimum>overall_minimum+1.f);
            }
            else if (weight_maximum > overall_maximum + 1.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(591, weight_minimum<overall_minimum-1.f);
                overall_minimum = weight_minimum;
                overall_maximum = weight_maximum;
                weight += capped_weight;
                capped_weight = 0.0f;
                weight_is_capped = true;
            }
            else
            {
                weight_is_capped = true;
            }
        }

        if (game_engine_spawn_influencer_type_is_active(influencer) && game_engine_spawn_influencer_test_point(spawn_point, influencer, &weight_percentage))
        {
            float nominal_weight = game_engine_spawn_influencer_get_nominal_weight(influencer, weight_percentage);

            if (spawn_is_initial_player_spawn && spawn_point_is_initial_spawn_point_type)
            {
                weight += nominal_weight;
            }
            else if (!weight_is_capped)
            {
                weight += nominal_weight;
            }
            else
            {
                capped_weight += nominal_weight;
            }
        }
    }

    capped_weight = PIN(capped_weight, overall_minimum, overall_maximum);
    weight += capped_weight;
    return weight;
}

bool game_engine_spawn_influencers_projectiles_near_point(real_point3d const * point, bool render_debug)
{
    bool near_projectile = false;
    c_object_iterator<projectile_datum> projectile_iterator;
    projectile_iterator.begin(FLAG(_object_type_projectile), 0);

    while (projectile_iterator.next() && !near_projectile)
    {
        s_dynamic_spawn_influencer influencer;
        bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_projectile, projectile_iterator.get_index(), &influencer, NULL);

        if (influencer_valid)
        {
            float percentage_of_nominal_weight;

            if (game_engine_spawn_influencer_test_point(point, &influencer, &percentage_of_nominal_weight))
            {
                near_projectile = true;
            }

            if (render_debug)
            {
                game_engine_spawn_influencer_render_debug(&influencer);
            }
        }
    }

    return near_projectile;
}

void game_engine_debug_spawn_influencers(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_active_bit, activate);

    if (g_spawn_influencer_globals.debug_player_index == NONE)
    {
        g_spawn_influencer_globals.debug_player_index = player_mapping_get_player_by_input_user(player_mapping_first_active_input_user());
    }
}

void game_engine_debug_respawn_zone_influencers(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_respawn_zones_bit, activate);
}

void game_engine_debug_spawn_influencers_proximity_forbid(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_proximity_forbid_bit, activate);
}

void game_engine_debug_spawn_influencers_vehicles(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_vehicles_bit, activate);
}

void game_engine_debug_spawn_influencers_weapons(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_weapons_bit, activate);
}

void game_engine_debug_spawn_influencers_projectiles(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_projectiles_bit, activate);
}

void game_engine_debug_spawn_influencers_equipment(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_equipment_bit, activate);
}

void game_engine_debug_spawn_influencers_enemies(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_enemies_bit, activate);
}

void game_engine_debug_spawn_influencers_teammates(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_teammates_bit, activate);
}

void game_engine_debug_spawn_influencers_dead_teammates(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_dead_teammates_bit, activate);
}

void game_engine_debug_spawn_influencers_random_weight_component(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_random_weight_component_bit, activate);
}

void game_engine_debug_spawn_influencers_nominal_weight(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_nominal_weight_bit, activate);
}

void game_engine_debug_spawn_influencers_natural_weight(bool activate)
{
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_natural_weight_bit, activate);
}

void game_engine_debug_spawn_influencers_set_target_player(char const * player_name)
{
    bool valid_player = false;

    if (game_options_valid() && game_is_multiplayer() && game_in_progress() && player_name != NULL && player_name[0] != '\0')
    {
        c_player_in_game_iterator iterator;
        wchar_t unicode_player_name[16];
        long characters_converted;
        ascii_string_to_wchar_string(player_name, unicode_player_name, NUMBEROF(unicode_player_name), &characters_converted);
        iterator.begin();

        while (iterator.next())
        {
            player_datum const * player = iterator.get_datum();

            if (ustricmp(unicode_player_name, player->current_configuration.host.name) == 0)
            {
                g_spawn_influencer_globals.debug_player_index = iterator.get_index();
                valid_player = true;
                break;
            }
        }
    }

    if (!valid_player)
    {
        generate_event(_event_warning, "game_engine:spawning: spawn zone influencer debug target player cleared");
        g_spawn_influencer_globals.debug_player_index = NONE;
    }
}

void game_engine_debug_spawn_influencers_rotate_target(void)
{
    bool use_next_player = !g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_active_bit);
    long new_player_index = NONE;
    c_player_in_game_iterator iterator;
    iterator.begin();

    while (iterator.next())
    {
        if (use_next_player)
        {
            new_player_index = iterator.get_index();
            use_next_player = false;
        }

        if (iterator.get_index() == g_spawn_influencer_globals.debug_player_index)
        {
            use_next_player = true;
        }
    }

    g_spawn_influencer_globals.debug_player_index = new_player_index;
    g_spawn_influencer_globals.debug_flags.set(_spawn_influencers_debug_active_bit, new_player_index != NONE);
}

void game_engine_debug_spawn_influencers_use_historic_spawn_state(long previous_respawn_state)
{
    if (VALID_INDEX(previous_respawn_state, NUMBEROF(g_spawn_influencer_globals.saved_respawn_state)) || previous_respawn_state == NONE)
    {
        g_spawn_influencer_globals.debug_respawn_state_index = previous_respawn_state;
    }
    else
    {
        generate_event(_event_warning, "game_engine:spawning: invalid previous saved spawn state index (%d): must be [0-%d] or -1", previous_respawn_state, NUMBEROF(g_spawn_influencer_globals.saved_respawn_state) - 1);
        g_spawn_influencer_globals.debug_respawn_state_index = NONE;
    }
}

bool game_engine_spawn_influencer_build(e_dynamic_spawn_influencer_type type, long object_index, s_dynamic_spawn_influencer * out_influencer, float * out_duration_seconds)
{
    bool success = false;
    real_matrix4x3 matrix;
    memset(out_influencer, 0, sizeof(*out_influencer));
    out_influencer->type = type;
    out_influencer->team_designator = _multiplayer_team_designator_neutral;

    if (object_index != NONE)
    {
        object_get_world_matrix(object_index, &out_influencer->transform);
    }
    else
    {
        memcpy(&out_influencer->transform, global_identity4x3, sizeof(out_influencer->transform));
    }

    switch (type)
    {
    case _spawn_influencer_type_enemy_forbid:
        {
            s_player_spawn_influence const * source_influencer = game_engine_enemy_forbid_influence_try_and_get();

            if (source_influencer != NULL)
            {
                success = game_engine_build_player_spawn_influencer(source_influencer, &matrix, out_influencer);
            }
        }
        break;
    case _spawn_influencer_type_enemy_bias:
        {
            s_player_spawn_influence const * source_influencer = game_engine_enemy_bias_influence_try_and_get();

            if (source_influencer != NULL)
            {
                success = game_engine_build_player_spawn_influencer(source_influencer, &matrix, out_influencer);
            }
        }
        break;
    case _spawn_influencer_type_ally_bias:
        {
            s_player_spawn_influence const * source_influencer = game_engine_ally_bias_influence_try_and_get(object_index);

            if (source_influencer != NULL)
            {
                success = game_engine_build_player_spawn_influencer(source_influencer, &matrix, out_influencer);
            }
        }
        break;
    case _spawn_influencer_type_selected_ally_bias:
        {
            s_player_spawn_influence const * source_influencer = game_engine_selected_ally_bias_influence_try_and_get();

            if (source_influencer != NULL)
            {
                success = game_engine_build_player_spawn_influencer(source_influencer, &matrix, out_influencer);
            }
        }
        break;
    case _spawn_influencer_type_dead_teammate:
        {
            assert_tag_debug_untracked_jul_11_2011(982, out_duration_seconds!=NULL);
            s_player_spawn_influence const * source_influencer = game_engine_dead_teammate_influence_get(out_duration_seconds);

            if (source_influencer != NULL)
            {
                success = game_engine_build_player_spawn_influencer(source_influencer, &matrix, out_influencer);
            }
        }
        break;
    case _spawn_influencer_type_respawn_zone:
        success = game_engine_build_respawn_zone_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_weapon:
        success = game_engine_build_weapon_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_vehicle:
        success = game_engine_build_vehicle_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_projectile:
        success = game_engine_build_projectile_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_equipment:
        success = game_engine_build_equipment_spawn_influencer(object_index, out_influencer);
        break;
    case _spawn_influencer_type_fireteam_1_respawn_zone:
    case _spawn_influencer_type_fireteam_2_respawn_zone:
    case _spawn_influencer_type_fireteam_3_respawn_zone:
    case _spawn_influencer_type_fireteam_4_respawn_zone:
        success = game_engine_build_respawn_zone_influencer(object_index, out_influencer);
        out_influencer->type = type;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1025, "unreachable");
        break;
    }

    return success;
}

bool game_engine_build_respawn_zone_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer)
{
    bool success = false;
    s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(object_index);

    if (multiplayer_properties != NULL)
    {
        s_multiplayer_object_boundary_geometry_data boundary_geometry;
        out_influencer->team_designator = multiplayer_properties->get_team_designator();
        out_influencer->raw_weight = multiplayer_properties->respawn_weight;
        multiplayer_object_calculate_boundary_geometry(object_index, &boundary_geometry, false);

        switch (multiplayer_properties->boundary.shape)
        {
        case _multiplayer_object_boundary_shape_sphere:
            out_influencer->shape = _spawn_influencer_shape_sphere;
            out_influencer->geometry.sphere.radius = boundary_geometry.width_or_radius;
            success = true;
            break;
        case _multiplayer_object_boundary_shape_cylinder:
            out_influencer->shape = _spawn_influencer_shape_cylinder;
            memcpy(&out_influencer->transform, &boundary_geometry.boundary_transform, sizeof(out_influencer->transform));
            out_influencer->geometry.cylinder.full_weight_radius = boundary_geometry.width_or_radius;
            out_influencer->geometry.cylinder.falloff_radius = boundary_geometry.width_or_radius;
            out_influencer->geometry.cylinder.height = boundary_geometry.positive_height + fabs(boundary_geometry.negative_height);
            success = true;
            break;
        case _multiplayer_object_boundary_shape_box:
            out_influencer->shape = _spawn_influencer_shape_box;
            memcpy(&out_influencer->transform, &boundary_geometry.boundary_transform, sizeof(out_influencer->transform));
            out_influencer->geometry.box.width = boundary_geometry.width_or_radius;
            out_influencer->geometry.box.length = boundary_geometry.box_length;
            out_influencer->geometry.box.height = boundary_geometry.positive_height + fabs(boundary_geometry.negative_height);
            success = true;
            break;
        }
    }

    return success;
}

bool game_engine_build_player_spawn_influencer(s_player_spawn_influence const * source_influencer, real_matrix4x3 const * matrix, s_dynamic_spawn_influencer * out_influencer)
{
    float cylinder_height = source_influencer->upper_height + fabs(source_influencer->lower_height);
    float vertical_offset = source_influencer->upper_height - cylinder_height * 0.5f;
    bool success = true;

    if (fabs(vertical_offset) > k_real_epsilon)
    {
        real_point3d centroid;
        centroid.x = 0.0f;
        centroid.y = 0.0f;
        centroid.z = vertical_offset;
        matrix4x3_transform_point(&out_influencer->transform, &centroid, &out_influencer->transform.position);
    }

    out_influencer->transform.forward = *global_forward3d;
    out_influencer->transform.left = *global_left3d;
    out_influencer->transform.up = *global_up3d;
    out_influencer->shape = _spawn_influencer_shape_cylinder;
    out_influencer->geometry.cylinder.full_weight_radius = source_influencer->full_weight_radius;
    out_influencer->geometry.cylinder.falloff_radius = source_influencer->falloff_radius;
    out_influencer->geometry.cylinder.height = cylinder_height;
    out_influencer->geometry.cylinder.falloff_function = &source_influencer->falloff_function;
    out_influencer->raw_weight = source_influencer->weight;
    return success;
}

bool game_engine_build_weapon_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer)
{
    s_weapon_spawn_influence const * weapon_influencer = game_engine_weapon_spawn_influence_try_and_get(object_index);
    bool success = false;

    if (weapon_influencer != NULL)
    {
        long owner_unit_index = game_engine_get_object_owner_biped_index(object_index);

        if (owner_unit_index != NONE)
        {
            long primary_weapon_index = unit_inventory_get_weapon(owner_unit_index, unit_get_const(owner_unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);

            if (primary_weapon_index == object_index)
            {
                real_point3d position;
                vector3d up;
                vector3d aiming_vector;
                vector3d const * forward = &aiming_vector;
                unit_get_aiming_vector(owner_unit_index, &aiming_vector);

                if (!weapon_get_trigger_position(primary_weapon_index, 0, &position))
                {
                    position = out_influencer->transform.position;
                }

                matrix4x3_from_point_and_vectors(&out_influencer->transform, &position, forward, perpendicular3d(forward, &up));
                out_influencer->shape = _spawn_influencer_shape_cone;
                out_influencer->geometry.cone.full_weight_range = weapon_influencer->full_weight_range;
                out_influencer->geometry.cone.falloff_range = weapon_influencer->falloff_range;
                out_influencer->geometry.cone.radius = weapon_influencer->falloff_cone_radius;
                out_influencer->raw_weight = weapon_influencer->weight;
                success = true;
            }
        }
    }

    return success;
}

bool game_engine_build_vehicle_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer)
{
    bool success = false;

    if (!object_is_at_rest(object_index))
    {
        vector3d velocity;
        float collision_model_radius;
        s_vehicle_spawn_influence const * vehicle_influencer = game_engine_vehicle_spawn_influence_try_and_get(object_index, &velocity, &collision_model_radius);

        if (vehicle_influencer != NULL && collision_model_radius > 0.0f)
        {
            float minimum_velocity = MAX(vehicle_influencer->minimum_velocity, k_minimum_vehicle_velocity_for_influence_casting);
            float velocity_magnitude_squared = magnitude_squared3d(&velocity);

            if (velocity_magnitude_squared >= minimum_velocity * minimum_velocity)
            {
                float velocity_magnitude = square_root(velocity_magnitude_squared);
                float pill_length = MAX(k_minimum_object_velocity_for_pill_elongation, vehicle_influencer->lead_time_seconds * velocity_magnitude);

                if (velocity_magnitude > k_minimum_object_velocity_for_pill_elongation)
                {
                    vector3d forward;
                    vector3d const * up = &velocity;
                    real_point3d position = out_influencer->transform.position;
                    matrix4x3_from_point_and_vectors(&out_influencer->transform, &position, perpendicular3d(up, &forward), up);
                    point_from_line3d(&out_influencer->transform.position, up, pill_length * 0.5f, &out_influencer->transform.position);
                }

                out_influencer->shape = _spawn_influencer_shape_pill;
                out_influencer->geometry.pill.radius = collision_model_radius;
                out_influencer->geometry.pill.height = pill_length;
                out_influencer->raw_weight = vehicle_influencer->weight;
                success = true;
            }
        }
    }

    return success;
}

bool game_engine_build_projectile_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer)
{
    vector3d velocity;
    s_projectile_spawn_influence const * projectile_influencer = game_engine_projectile_spawn_influence_try_and_get(object_index, &velocity);
    bool success = false;

    if (projectile_influencer != NULL)
    {
        float velocity_magnitude_squared = magnitude_squared3d(&velocity);

        if (velocity_magnitude_squared <= k_maximum_projectile_velocity_for_influence_casting * k_maximum_projectile_velocity_for_influence_casting)
        {
            float velocity_magnitude = square_root(velocity_magnitude_squared);
            float pill_length = MAX(k_minimum_object_velocity_for_pill_elongation, projectile_influencer->lead_time_seconds * velocity_magnitude);

            if (velocity_magnitude > k_minimum_object_velocity_for_pill_elongation)
            {
                vector3d forward;
                vector3d const * up = &velocity;
                real_point3d position = out_influencer->transform.position;
                matrix4x3_from_point_and_vectors(&out_influencer->transform, &position, perpendicular3d(up, &forward), up);
                point_from_line3d(&out_influencer->transform.position, up, pill_length * 0.5f, &out_influencer->transform.position);
            }

            out_influencer->shape = _spawn_influencer_shape_pill;
            out_influencer->geometry.pill.radius = projectile_influencer->collision_cylinder_radius;
            out_influencer->geometry.pill.height = pill_length;
            out_influencer->raw_weight = projectile_influencer->weight;
            success = true;
        }
    }

    return success;
}

bool game_engine_build_equipment_spawn_influencer(long object_index, s_dynamic_spawn_influencer * out_influencer)
{
    s_equipment_spawn_influence const * equipment_influencer = game_engine_equipment_spawn_influence_try_and_get(object_index);
    bool success = false;

    if (equipment_influencer != NULL)
    {
        s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(object_index);

        if (multiplayer_properties != NULL)
        {
            switch (multiplayer_properties->boundary.shape)
            {
            case _multiplayer_object_boundary_shape_sphere:
                out_influencer->shape = _spawn_influencer_shape_sphere;
                out_influencer->geometry.sphere.radius = multiplayer_properties->boundary.width_or_radius;
                out_influencer->raw_weight = equipment_influencer->weight;
                success = true;
                break;
            case _multiplayer_object_boundary_shape_cylinder:
                out_influencer->shape = _spawn_influencer_shape_cylinder;
                out_influencer->geometry.cylinder.falloff_radius = multiplayer_properties->boundary.width_or_radius;
                out_influencer->geometry.cylinder.full_weight_radius = multiplayer_properties->boundary.width_or_radius;
                out_influencer->geometry.cylinder.height = multiplayer_properties->boundary.positive_height + multiplayer_properties->boundary.negative_height;
                out_influencer->raw_weight = equipment_influencer->weight;
                success = true;
                break;
            case _multiplayer_object_boundary_shape_box:
                out_influencer->shape = _spawn_influencer_shape_box;
                out_influencer->geometry.box.width = multiplayer_properties->boundary.width_or_radius;
                out_influencer->geometry.box.length = multiplayer_properties->boundary.box_length;
                out_influencer->geometry.box.height = multiplayer_properties->boundary.positive_height + multiplayer_properties->boundary.negative_height;
                out_influencer->raw_weight = equipment_influencer->weight;
                success = true;
                break;
            }
        }
    }

    return success;
}

bool game_engine_spawn_influencer_type_is_active(s_dynamic_spawn_influencer const * influencer)
{
    bool active = true;

    if (g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_active_bit))
    {
        switch (influencer->type)
        {
        case _spawn_influencer_type_enemy_forbid:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_proximity_forbid_bit);
            break;
        case _spawn_influencer_type_enemy_bias:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_enemies_bit);
            break;
        case _spawn_influencer_type_ally_bias:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_teammates_bit);
            break;
        case _spawn_influencer_type_selected_ally_bias:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_teammates_bit);
            break;
        case _spawn_influencer_type_dead_teammate:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_dead_teammates_bit);
            break;
        case _spawn_influencer_type_respawn_zone:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_respawn_zones_bit);
            break;
        case _spawn_influencer_type_weapon:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_weapons_bit);
            break;
        case _spawn_influencer_type_vehicle:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_vehicles_bit);
            break;
        case _spawn_influencer_type_projectile:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_projectiles_bit);
            break;
        case _spawn_influencer_type_equipment:
            active = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_equipment_bit);
            break;
        case _spawn_influencer_type_fireteam_1_respawn_zone:
        case _spawn_influencer_type_fireteam_2_respawn_zone:
        case _spawn_influencer_type_fireteam_3_respawn_zone:
        case _spawn_influencer_type_fireteam_4_respawn_zone:
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1400, "unreachable");
            break;
        }
    }

    return active;
}

float game_engine_spawn_influencer_get_minimum_weight_cap(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight)
{
    float minimum = k_real_min;

    switch (influencer->type)
    {
    case _spawn_influencer_type_respawn_zone:
    case _spawn_influencer_type_fireteam_1_respawn_zone:
    case _spawn_influencer_type_fireteam_2_respawn_zone:
    case _spawn_influencer_type_fireteam_3_respawn_zone:
    case _spawn_influencer_type_fireteam_4_respawn_zone:
        minimum = game_engine_spawn_influencer_get_nominal_weight(influencer, percentage_of_nominal_weight);

        if (minimum > 0.0f)
        {
            minimum = -minimum;
        }
        break;
    }

    return minimum;
}

float game_engine_spawn_influencer_get_maximum_weight_cap(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight)
{
    float maximum = k_real_max;

    switch (influencer->type)
    {
    case _spawn_influencer_type_respawn_zone:
    case _spawn_influencer_type_fireteam_1_respawn_zone:
    case _spawn_influencer_type_fireteam_2_respawn_zone:
    case _spawn_influencer_type_fireteam_3_respawn_zone:
    case _spawn_influencer_type_fireteam_4_respawn_zone:
        maximum = game_engine_spawn_influencer_get_nominal_weight(influencer, percentage_of_nominal_weight);

        if (maximum < 0.0f)
        {
            maximum = -maximum;
        }
        break;
    }

    return maximum;
}

float game_engine_spawn_influencer_get_nominal_weight(s_dynamic_spawn_influencer const * influencer, float percentage_of_nominal_weight)
{
    float nominal_weight = influencer->raw_weight * percentage_of_nominal_weight;
    return nominal_weight;
}

void game_engine_spawn_influencers_add_enemy_forbid_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_enemy_forbid_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1480);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_player_in_game_iterator player_iterator;
    player_iterator.begin();

    while (player_iterator.next())
    {
        player_datum const * test_player = player_iterator.get_datum();
        long test_player_index = player_iterator.get_index();

        if (test_player->unit_index != NONE && game_engine_player_is_enemy(player_index, test_player_index))
        {
            s_dynamic_spawn_influencer influencer;
            bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_enemy_forbid, player_iterator.get_datum()->unit_index, &influencer, NULL);

            if (influencer_valid)
            {
                if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                {
                    assert_tag_debug_untracked_jul_11_2011(1503, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                {
                    generate_event(_event_error, "game_engine:spawning: unable to add all available enemy forbid influencers!");
                    break;
                }
            }
        }
    }

    profile.end();
}

void game_engine_spawn_influencers_add_enemy_bias_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_enemy_bias_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1527);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_player_in_game_iterator player_iterator;
    player_iterator.begin();

    while (player_iterator.next())
    {
        player_datum const * test_player = player_iterator.get_datum();
        long test_player_index = player_iterator.get_index();

        if (test_player->unit_index != NONE && game_engine_player_is_enemy(player_index, test_player_index))
        {
            s_dynamic_spawn_influencer influencer;
            bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_enemy_bias, player_iterator.get_datum()->unit_index, &influencer, NULL);

            if (influencer_valid)
            {
                if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                {
                    assert_tag_debug_untracked_jul_11_2011(1550, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                {
                    generate_event(_event_error, "game_engine:spawning: unable to add all available enemy forbid influencers!");
                    break;
                }
            }
        }
    }

    profile.end();
}

void game_engine_spawn_influencers_add_ally_bias(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_ally_bias", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1590);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_player_in_game_iterator player_iterator;
    player_iterator.begin();

    while (player_iterator.next())
    {
        player_datum const * test_player = player_iterator.get_datum();
        long test_player_index = player_iterator.get_index();

        if (test_player_index != player_index && test_player->unit_index != NONE && game_engine_spawn_influencers_should_add_ally_bias(player_index, test_player_index))
        {
            s_dynamic_spawn_influencer influencer;
            e_dynamic_spawn_influencer_type influencer_type = player->respawn_target_player_index == player_iterator.get_index() ? _spawn_influencer_type_selected_ally_bias : _spawn_influencer_type_ally_bias;
            bool influencer_valid = game_engine_spawn_influencer_build(influencer_type, player_iterator.get_datum()->unit_index, &influencer, NULL);

            if (influencer_valid)
            {
                if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                {
                    assert_tag_debug_untracked_jul_11_2011(1618, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                {
                    generate_event(_event_error, "game_engine:spawning: unable to add all available ally bias influencers!");
                    break;
                }
            }
        }
    }

    profile.end();
}

bool game_engine_spawn_influencers_should_add_ally_bias(long player_index, long ally_player_index)
{
    bool should_add = !game_engine_player_is_enemy(player_index, ally_player_index);
    long ally_unit_index = player_get(ally_player_index)->unit_index;
    long damage_time_threshold = game_time_get() - game_seconds_to_ticks_round(k_minimum_ally_time_since_teammate_damage_seconds);
    should_add = should_add && ally_unit_index != NONE && unit_get(ally_unit_index)->unit.last_teammate_damage_time < damage_time_threshold;
    return should_add;
}

void game_engine_spawn_influencers_add_dead_teammate_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_dead_teammate_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1642);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    float duration_seconds;
    s_dynamic_spawn_influencer influencer;
    bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_dead_teammate, NONE, &influencer, &duration_seconds);

    if (influencer_valid)
    {
        float now = game_ticks_to_seconds(static_cast<float>(game_time_get()));

        for (long death_record_index = 0; death_record_index < game_engine_globals->dead_player_records.get_count() && game_engine_globals->dead_player_records[death_record_index].player_index != NONE; death_record_index++)
        {
            float time_of_death_seconds = game_ticks_to_seconds(static_cast<float>(game_engine_globals->dead_player_records[death_record_index].time_of_death));

            if (time_of_death_seconds >= now - duration_seconds)
            {
                long test_player_index = game_engine_globals->dead_player_records[death_record_index].player_index;
                player_datum const * test_player = static_cast<player_datum const *>(datum_try_and_get(player_data, test_player_index));

                if (test_player != NULL && !game_engine_player_is_enemy(player_index, test_player_index))
                {
                    if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                    {
                        assert_tag_debug_untracked_jul_11_2011(1678, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                        influencer.transform.position = game_engine_globals->dead_player_records[death_record_index].location;
                        memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                        spawn_influencer_collection->count++;
                    }
                    else
                    {
                        generate_event(_event_error, "game_engine:spawning: unable to add all available dead ally influencers!");
                        break;
                    }
                }
            }
            else
            {
                game_engine_globals->dead_player_records[death_record_index].player_index = NONE;
                break;
            }
        }
    }

    profile.end();
}

void game_engine_spawn_influencers_add_user_placed_influence(long player_index, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_user_placed_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1711);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_multiplayer_object_iterator<object_datum> iterator;
    long placed_influencer_count = 0;
    iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_player_respawn_zone_bit));

    while (iterator.next() && placed_influencer_count < k_maximum_user_placed_dynamic_spawn_influencers)
    {
        assert_tag_debug_untracked_jul_11_2011(1720, object_has_multiplayer_properties(iterator.get_index()));

        s_dynamic_spawn_influencer influencer;
        s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(iterator.get_index());
        long fireteam_index = multiplayer_properties->type == _multiplayer_object_type_player_respawn_zone ? NONE : multiplayer_properties->type - _multiplayer_object_type_fireteam_1_respawn_zone;
        e_dynamic_spawn_influencer_type influencer_type = fireteam_index == NONE ? _spawn_influencer_type_respawn_zone : static_cast<e_dynamic_spawn_influencer_type>(fireteam_index + _spawn_influencer_type_fireteam_1_respawn_zone);
        bool influencer_valid = fireteam_index == NONE || fireteam_index == player_get_fireteam_index(player_index);
        influencer_valid = influencer_valid && !multiplayer_properties->flags.test(_multiplayer_object_respawn_zone_disabled_bit);
        influencer_valid = influencer_valid && game_engine_spawn_influencer_build(influencer_type, iterator.get_index(), &influencer, NULL);

        if (influencer_valid)
        {
            e_multiplayer_team_designator team_designator = game_engine_get_player_team_designator(player_index);

            if (multiplayer_object_can_be_used_by_designator(influencer.team_designator, team_designator))
            {
                if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                {
                    assert_tag_debug_untracked_jul_11_2011(1745, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                    placed_influencer_count++;
                }
                else
                {
                    break;
                }
            }
        }
    }

    if (spawn_influencer_collection->count == NUMBEROF(spawn_influencer_collection->influencers) || placed_influencer_count == k_maximum_user_placed_dynamic_spawn_influencers)
    {
        generate_event(_event_error, "game_engine:spawning: unable to add all available respawn zone influencers!");
    }

    profile.end();
}

void game_engine_spawn_influencers_add_weapon_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_weapon_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1778);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_player_in_game_iterator player_iterator;
    player_iterator.begin();

    while (player_iterator.next())
    {
        s_dynamic_spawn_influencer influencer;
        player_datum const * test_player = player_iterator.get_datum();
        long test_player_index = player_iterator.get_index();
        bool influencer_valid = false;

        if (game_engine_player_is_enemy(player_index, test_player_index) && test_player->unit_index != NONE)
        {
            bool use_carried_weapon_influencer = true;
            unit_datum const * test_player_unit = unit_get(test_player->unit_index);

            if (test_player_unit->parent_object_index != NONE && test_player_unit->unit.parent_seat_index != NONE)
            {
                unit_datum const * parent_unit = unit_get(test_player_unit->parent_object_index);
                unit_definition const * parent_unit_definition = unit_definition_get(parent_unit->definition_index);
                unit_seat const * seat = static_cast<unit_seat const *>(tag_block_get_element_with_size(&parent_unit_definition->unit.seats, test_player_unit->unit.parent_seat_index, sizeof(unit_seat)));

                if (seat->flags.test(_unit_seat_is_gunner_bit))
                {
                    use_carried_weapon_influencer = false;
                    long primary_weapon_index = unit_inventory_get_weapon(test_player_unit->parent_object_index, unit_get_const(test_player_unit->parent_object_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);

                    if (primary_weapon_index != NONE)
                    {
                        influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_weapon, primary_weapon_index, &influencer, NULL);
                    }
                }
                else if (!seat->flags.test(_unit_seat_allows_weapons_bit))
                {
                    use_carried_weapon_influencer = false;
                }
            }

            if (use_carried_weapon_influencer)
            {
                float maximum_range = 0.0f;

                for (long inventory_index = 0; inventory_index < k_maximum_weapon_objects_per_unit; inventory_index++)
                {
                    long inventory_weapon_index = test_player_unit->unit.weapon_object_indices[inventory_index];

                    if (inventory_weapon_index != NONE)
                    {
                        s_dynamic_spawn_influencer inventory_influencer;
                        bool inventory_influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_weapon, inventory_weapon_index, &inventory_influencer, NULL);

                        if (inventory_influencer_valid && inventory_influencer.geometry.cone.falloff_range > maximum_range)
                        {
                            memcpy(&influencer, &inventory_influencer, sizeof(influencer));
                            maximum_range = inventory_influencer.geometry.cone.falloff_range;
                            influencer_valid = true;
                        }
                    }
                }
            }
        }

        if (influencer_valid)
        {
            if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
            {
                assert_tag_debug_untracked_jul_11_2011(1878, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
            }
            else
            {
                generate_event(_event_error, "game_engine:spawning: unable to add all enemy weapon influencers!");
                break;
            }
        }
    }

    profile.end();
}

void game_engine_spawn_influencers_add_vehicle_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influencers_add_vehicle_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1900);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    long influencer_count = 0;
    c_object_iterator<vehicle_datum> vehicle_iterator;
    vehicle_iterator.begin(FLAG(_object_type_vehicle), 0);

    while (vehicle_iterator.next() && influencer_count < k_vehicle_spawn_influencer_maximum_count)
    {
        s_dynamic_spawn_influencer influencer;
        bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_vehicle, vehicle_iterator.get_index(), &influencer, NULL);

        if (influencer_valid)
        {
            if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
                influencer_count++;
            }
            else
            {
                break;
            }
        }
    }

    if (spawn_influencer_collection->count == NUMBEROF(spawn_influencer_collection->influencers) || influencer_count == k_vehicle_spawn_influencer_maximum_count)
    {
        generate_event(_event_error, "game_engine:spawning: unable to add all moving vehicle influencers!");
    }

    profile.end();
}

void game_engine_spawn_influence_add_projectile_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influence_add_projectile_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1948);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    long influencer_count = 0;
    c_object_iterator<projectile_datum> projectile_iterator;
    projectile_iterator.begin(FLAG(_object_type_projectile), 0);

    while (projectile_iterator.next() && influencer_count < k_projectile_spawn_influencer_maximum_count)
    {
        s_dynamic_spawn_influencer influencer;
        bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_projectile, projectile_iterator.get_index(), &influencer, NULL);

        if (influencer_valid)
        {
            if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
            {
                assert_tag_debug_untracked_jul_11_2011(1968, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
                influencer_count++;
            }
            else
            {
                break;
            }
        }
    }

    if (spawn_influencer_collection->count == NUMBEROF(spawn_influencer_collection->influencers) || influencer_count == k_projectile_spawn_influencer_maximum_count)
    {
        generate_event(_event_error, "game_engine:spawning: unable to add all dangerous projectile influencers!");
    }

    profile.end();
}

void game_engine_spawn_influence_add_equipment_influence(player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influence_add_equipment_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1997);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    long influencer_count = 0;
    c_object_iterator<equipment_datum> equipment_iterator;
    equipment_iterator.begin(FLAG(_object_type_equipment), 0);

    while (equipment_iterator.next() && influencer_count < k_equipment_spawn_influencer_maximum_count)
    {
        s_dynamic_spawn_influencer influencer;
        bool influencer_valid = game_engine_spawn_influencer_build(_spawn_influencer_type_equipment, equipment_iterator.get_index(), &influencer, NULL);

        if (influencer_valid)
        {
            if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
            {
                memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                spawn_influencer_collection->count++;
                influencer_count++;
            }
            else
            {
                break;
            }
        }
    }

    if (spawn_influencer_collection->count == NUMBEROF(spawn_influencer_collection->influencers) || influencer_count == k_equipment_spawn_influencer_maximum_count)
    {
        generate_event(_event_error, "game_engine:spawning: unable to add all equipment influencers!");
    }

    profile.end();
}

void game_engine_spawn_influence_add_netgame_goal_object_influence(long player_index, player_datum const * player, s_dynamic_spawn_influencer_collection * spawn_influencer_collection)
{
    static long x_profile_index = profiler_add_new_definition("game_engine_spawn_influence_add_netgame_goal_object_influence", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2046);
    c_profile_instance profile(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (current_game_engine() != NULL)
    {
        s_netgame_goal_influencer influencers[k_maximum_netgame_goal_object_influencers];
        long count = NUMBEROF(influencers);
        current_game_engine()->assemble_spawn_influencers_for_player(player_index, influencers, &count);
        assert_tag_debug_untracked_jul_11_2011(2054, count<=NUMBEROF(influencers));

        for (long influencer_index = 0; influencer_index < count; influencer_index++)
        {
            s_dynamic_spawn_influencer influencer;
            bool influencer_valid = game_engine_spawn_influencer_build(influencers[influencer_index].type, influencers[influencer_index].object_index, &influencer, NULL);

            if (influencer_valid)
            {
                if (spawn_influencer_collection->count < NUMBEROF(spawn_influencer_collection->influencers))
                {
                    assert_tag_debug_untracked_jul_11_2011(2069, VALID_INDEX(spawn_influencer_collection->count, NUMBEROF(spawn_influencer_collection->influencers)));
                    memcpy(&spawn_influencer_collection->influencers[spawn_influencer_collection->count], &influencer, sizeof(influencer));
                    spawn_influencer_collection->count++;
                }
                else
                {
                    break;
                }
            }
        }
    }

    profile.end();
}

s_multiplayer_constants const * game_engine_multiplayer_constants_try_and_get(void)
{
    s_game_globals const * game_globals = scenario_try_and_get_game_globals();
    s_multiplayer_globals_definition const * multiplayer_globals = game_globals != NULL
        ? (game_globals->multiplayer_globals.index != NONE ? static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, game_globals->multiplayer_globals.index)) : NULL)
        : NULL;
    s_multiplayer_runtime_globals_definition const * runtime_data = multiplayer_globals != NULL && multiplayer_globals->runtime.count > 0
        ? static_cast<s_multiplayer_runtime_globals_definition const *>(tag_block_get_element_with_size(&multiplayer_globals->runtime, 0, sizeof(s_multiplayer_runtime_globals_definition)))
        : NULL;
    s_multiplayer_constants const * multiplayer_constants = runtime_data != NULL
        ? static_cast<s_multiplayer_constants const *>(tag_block_get_element_with_size(&runtime_data->multiplayer_constants, 0, sizeof(s_multiplayer_constants)))
        : NULL;
    return multiplayer_constants;
}

s_player_spawn_influence const * game_engine_enemy_forbid_influence_try_and_get(void)
{
    s_player_spawn_influence const * influencer = NULL;
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL && current_scenario->enemy_forbid_influence.count > 0)
    {
        influencer = static_cast<s_player_spawn_influence const *>(current_scenario->enemy_forbid_influence.address);
    }
    else
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            influencer = &multiplayer_constants->enemy_forbid;
        }
    }

    return influencer;
}

s_player_spawn_influence const * game_engine_enemy_bias_influence_try_and_get(void)
{
    s_player_spawn_influence const * influencer = NULL;
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL && current_scenario->enemy_bias_influence.count > 0)
    {
        influencer = static_cast<s_player_spawn_influence const *>(current_scenario->enemy_bias_influence.address);
    }
    else
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            influencer = &multiplayer_constants->enemy_bias;
        }
    }

    return influencer;
}

s_player_spawn_influence const * game_engine_ally_bias_influence_try_and_get(long player_unit_index)
{
    s_player_spawn_influence const * influencer = NULL;
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL && current_scenario->ally_bias_influence.count > 0)
    {
        influencer = static_cast<s_player_spawn_influence const *>(current_scenario->ally_bias_influence.address);
    }
    else
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            influencer = &multiplayer_constants->ally_bias;
        }
    }

    return influencer;
}

s_player_spawn_influence const * game_engine_selected_ally_bias_influence_try_and_get(void)
{
    s_player_spawn_influence const * influencer = NULL;
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL && current_scenario->selected_ally_bias_influence.count > 0)
    {
        influencer = static_cast<s_player_spawn_influence const *>(current_scenario->selected_ally_bias_influence.address);
    }
    else
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            influencer = &multiplayer_constants->selected_ally_bias;
        }
    }

    return influencer;
}

s_player_spawn_influence const * game_engine_dead_teammate_influence_get(float * duration_seconds)
{
    s_player_spawn_influence const * influencer = NULL;
    scenario const * current_scenario = global_scenario_try_and_get();
    s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

    if (current_scenario != NULL && current_scenario->dead_teammate_influence.count > 0)
    {
        influencer = static_cast<s_player_spawn_influence const *>(current_scenario->dead_teammate_influence.address);
    }
    else if (multiplayer_constants != NULL)
    {
        influencer = &multiplayer_constants->dead_teammate_bias;
    }

    *duration_seconds = multiplayer_constants != NULL ? multiplayer_constants->dead_teammate_influence_duration_seconds : k_default_dead_teammate_influencer_duration_seconds;
    return influencer;
}

s_weapon_spawn_influence const * game_engine_weapon_spawn_influence_try_and_get(long object_index)
{
    s_weapon_spawn_influence const * weapon_influencer = NULL;
    object_datum const * weapon_object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL)
    {
        for (long influencer_index = 0; influencer_index < current_scenario->weapon_spawn_influencers.count; influencer_index++)
        {
            s_weapon_spawn_influence const * test_influencer = &static_cast<s_weapon_spawn_influence const *>(current_scenario->weapon_spawn_influencers.address)[influencer_index];

            if (test_influencer->weapon.index == weapon_object->object.definition_index)
            {
                weapon_influencer = test_influencer;
                break;
            }
        }
    }

    if (weapon_influencer == NULL)
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            for (long influencer_index = 0; influencer_index < multiplayer_constants->weapon_influencers.count; influencer_index++)
            {
                s_weapon_spawn_influence const * test_influencer = &static_cast<s_weapon_spawn_influence const *>(multiplayer_constants->weapon_influencers.address)[influencer_index];

                if (test_influencer->weapon.index == weapon_object->object.definition_index)
                {
                    weapon_influencer = test_influencer;
                    break;
                }
            }
        }
    }

    return weapon_influencer;
}

s_vehicle_spawn_influence const * game_engine_vehicle_spawn_influence_try_and_get(long object_index, vector3d * velocity, float * collision_model_radius)
{
    s_vehicle_spawn_influence const * vehicle_influencer = NULL;
    object_datum const * vehicle_object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL)
    {
        for (long influencer_index = 0; influencer_index < current_scenario->vehicle_spawn_influencers.count; influencer_index++)
        {
            s_vehicle_spawn_influence const * test_influencer = &static_cast<s_vehicle_spawn_influence const *>(current_scenario->vehicle_spawn_influencers.address)[influencer_index];

            if (test_influencer->vehicle.index == vehicle_object->object.definition_index)
            {
                vehicle_influencer = test_influencer;
                object_get_velocities(object_index, velocity, NULL);

                if (test_influencer->pill_radius > k_real_epsilon)
                {
                    *collision_model_radius = test_influencer->pill_radius;
                }
                else
                {
                    real_point3d center;
                    object_get_bounding_sphere(object_index, &center, collision_model_radius);
                }

                break;
            }
        }
    }

    if (vehicle_influencer == NULL)
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            for (long influencer_index = 0; influencer_index < multiplayer_constants->vehicle_influencers.count; influencer_index++)
            {
                s_vehicle_spawn_influence const * test_influencer = &static_cast<s_vehicle_spawn_influence const *>(multiplayer_constants->vehicle_influencers.address)[influencer_index];

                if (test_influencer->vehicle.index == vehicle_object->object.definition_index)
                {
                    vehicle_influencer = test_influencer;
                    object_get_velocities(object_index, velocity, NULL);

                    if (test_influencer->pill_radius > k_real_epsilon)
                    {
                        *collision_model_radius = test_influencer->pill_radius;
                    }
                    else
                    {
                        real_point3d center;
                        object_get_bounding_sphere(object_index, &center, collision_model_radius);
                    }

                    break;
                }
            }
        }
    }

    return vehicle_influencer;
}

s_projectile_spawn_influence const * game_engine_projectile_spawn_influence_try_and_get(long object_index, vector3d * velocity)
{
    s_projectile_spawn_influence const * projectile_influencer = NULL;
    object_datum const * projectile_object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL)
    {
        for (long influencer_index = 0; influencer_index < current_scenario->projectile_spawn_influencers.count; influencer_index++)
        {
            s_projectile_spawn_influence const * test_influencer = &static_cast<s_projectile_spawn_influence const *>(current_scenario->projectile_spawn_influencers.address)[influencer_index];

            if (test_influencer->projectile.index == projectile_object->object.definition_index)
            {
                projectile_influencer = test_influencer;
                object_get_velocities(object_index, velocity, NULL);
                break;
            }
        }
    }

    if (projectile_influencer == NULL)
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            for (long influencer_index = 0; influencer_index < multiplayer_constants->projectile_influencers.count; influencer_index++)
            {
                s_projectile_spawn_influence const * test_influencer = &static_cast<s_projectile_spawn_influence const *>(multiplayer_constants->projectile_influencers.address)[influencer_index];

                if (test_influencer->projectile.index == projectile_object->object.definition_index)
                {
                    projectile_influencer = test_influencer;
                    object_get_velocities(object_index, velocity, NULL);
                    break;
                }
            }
        }
    }

    return projectile_influencer;
}

s_equipment_spawn_influence const * game_engine_equipment_spawn_influence_try_and_get(long object_index)
{
    s_equipment_spawn_influence const * equipment_influencer = NULL;
    object_datum const * equipment_object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    scenario const * current_scenario = global_scenario_try_and_get();

    if (current_scenario != NULL)
    {
        for (long influencer_index = 0; influencer_index < current_scenario->equipment_spawn_influencers.count; influencer_index++)
        {
            s_equipment_spawn_influence const * test_influencer = &static_cast<s_equipment_spawn_influence const *>(current_scenario->equipment_spawn_influencers.address)[influencer_index];

            if (test_influencer->equipment.index == equipment_object->object.definition_index)
            {
                equipment_influencer = test_influencer;
                break;
            }
        }
    }

    if (equipment_influencer == NULL)
    {
        s_multiplayer_constants const * multiplayer_constants = game_engine_multiplayer_constants_try_and_get();

        if (multiplayer_constants != NULL)
        {
            for (long influencer_index = 0; influencer_index < multiplayer_constants->equipment_influencers.count; influencer_index++)
            {
                s_equipment_spawn_influence const * test_influencer = &static_cast<s_equipment_spawn_influence const *>(multiplayer_constants->equipment_influencers.address)[influencer_index];

                if (test_influencer->equipment.index == equipment_object->object.definition_index)
                {
                    equipment_influencer = test_influencer;
                    break;
                }
            }
        }
    }

    return equipment_influencer;
}

long game_engine_get_object_owner_biped_index(long object_index)
{
    long owner_unit_index = NONE;

    switch (object_get_type(object_index))
    {
    case _object_type_weapon:
        owner_unit_index = weapon_get_owner_unit_index(object_index);
        break;
    default:
        while (object_index != NONE)
        {
            if (object_get_type(object_index) == _object_type_biped)
            {
                owner_unit_index = object_index;
                break;
            }
            else
            {
                object_index = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE))->object.parent_object_index;
            }
        }
        break;
    }

    if (owner_unit_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2473, unit_try_and_get(owner_unit_index)!=NULL);
    }

    return owner_unit_index;
}

void game_engine_spawn_influencers_update_tracked_player(void)
{
    if (game_options_valid() && game_is_multiplayer() && game_in_progress() && game_is_authoritative() && g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_active_bit))
    {
        c_game_engine_scope_lock game_engine_scope_lock;

        if (VALID_INDEX(g_spawn_influencer_globals.debug_respawn_state_index, NUMBEROF(g_spawn_influencer_globals.saved_respawn_state)))
        {
            g_spawn_influencer_globals.current_debug_respawn_state.set(&g_spawn_influencer_globals.saved_respawn_state[g_spawn_influencer_globals.debug_respawn_state_index]);
        }
        else if (g_spawn_influencer_globals.debug_player_index != NONE && datum_try_and_get(player_data, g_spawn_influencer_globals.debug_player_index) != NULL)
        {
            s_dynamic_spawn_influencer_collection collection;
            game_engine_spawn_influencers_build_collection_for_player(g_spawn_influencer_globals.debug_player_index, &collection);
            g_spawn_influencer_globals.current_debug_respawn_state.set(&collection);
        }
        else
        {
            g_spawn_influencer_globals.current_debug_respawn_state.absolute_player_index = NONE;
            g_spawn_influencer_globals.current_debug_respawn_state.count = 0;
        }
    }
}

void game_engine_spawn_influencer_render_debug(s_dynamic_spawn_influencer const * influencer)
{
    switch (influencer->shape)
    {
    case _spawn_influencer_shape_cylinder:
        {
            vector3d height_vector;
            real_point3d base;
            height_vector.i = 0.0f;
            height_vector.j = 0.0f;
            height_vector.k = influencer->geometry.cylinder.height;
            base.x = 0.0f;
            base.y = 0.0f;
            base.z = -0.5f * influencer->geometry.cylinder.height;
            matrix4x3_transform_vector(&influencer->transform, &height_vector, &height_vector);
            matrix4x3_transform_point(&influencer->transform, &base, &base);
            render_debug_cylinder(false, &base, &height_vector, influencer->geometry.cylinder.full_weight_radius, global_real_argb_orange);

            if (influencer->geometry.cylinder.falloff_radius > influencer->geometry.cylinder.full_weight_radius)
            {
                render_debug_cylinder(false, &base, &height_vector, influencer->geometry.cylinder.falloff_radius, global_real_argb_yellow);
            }
        }
        break;
    case _spawn_influencer_shape_pill:
        {
            vector3d height_vector = influencer->transform.up;
            real_point3d base;
            fast_normalize3d(&height_vector);
            scale_vector3d(&height_vector, influencer->geometry.pill.height, &height_vector);
            base.x = 0.0f;
            base.y = 0.0f;
            base.z = -0.5f * influencer->geometry.pill.height;
            matrix4x3_transform_point(&influencer->transform, &base, &base);
            render_debug_pill(false, &base, &height_vector, influencer->geometry.pill.radius, global_real_argb_orange);
        }
        break;
    case _spawn_influencer_shape_cone:
        {
            vector3d cone_direction;
            matrix4x3_transform_vector(&influencer->transform, global_forward3d, &cone_direction);
            float cone_angle = 2.0f * arctangent(influencer->geometry.cone.radius, MAX(influencer->geometry.cone.full_weight_range, influencer->geometry.cone.falloff_range));
            render_debug_cone_outline(false, &influencer->transform.position, &cone_direction, influencer->geometry.cone.full_weight_range, cone_angle, global_real_argb_orange);

            if (influencer->geometry.cone.falloff_range > influencer->geometry.cone.full_weight_range)
            {
                render_debug_cone_outline(false, &influencer->transform.position, &cone_direction, influencer->geometry.cone.falloff_range, cone_angle, global_real_argb_yellow);
            }
        }
        break;
    case _spawn_influencer_shape_box:
        {
            real_rectangle3d bounds;
            bounds.x0 = influencer->geometry.box.width * 0.5f;
            bounds.x1 = -influencer->geometry.box.width * 0.5f;
            bounds.y0 = influencer->geometry.box.length * 0.5f;
            bounds.y1 = -influencer->geometry.box.length * 0.5f;
            bounds.z0 = influencer->geometry.box.height * 0.5f;
            bounds.z1 = -influencer->geometry.box.height * 0.5f;
            render_debug_box_outline_oriented(false, &bounds, &influencer->transform, global_real_argb_orange);
        }
        break;
    case _spawn_influencer_shape_sphere:
        render_debug_sphere(false, &influencer->transform.position, influencer->geometry.sphere.radius, global_real_argb_orange);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(2622, "unreachable");
        break;
    }
}

void game_engine_spawn_influencer_collection_render_debug(s_dynamic_spawn_influencer_collection const * collection)
{
    if (g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_active_bit))
    {
        c_game_engine_scope_lock game_engine_scope_lock;

        for (long influencer_index = 0; influencer_index < collection->count; influencer_index++)
        {
            s_dynamic_spawn_influencer const * influencer = &collection->influencers[influencer_index];

            if (game_engine_spawn_influencer_type_is_active(influencer))
            {
                game_engine_spawn_influencer_render_debug(influencer);
                bool display_nominal_weight = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_nominal_weight_bit);

                if (display_nominal_weight)
                {
                    float percentage_of_nominal_weight = 1.0f;
                    char string[24];
                    float nominal_weight = game_engine_spawn_influencer_get_nominal_weight(influencer, percentage_of_nominal_weight);
                    argb_color const * color = game_engine_spawn_influencer_get_debug_color(game_engine_spawn_influencer_get_nominal_weight(influencer, percentage_of_nominal_weight));
                    csnzprintf(string, NUMBEROF(string), "nominal= %g\r\n", nominal_weight);
                    render_debug_string_at_point(&influencer->transform.position, string, color);
                }
            }
        }
    }
}

argb_color const * game_engine_spawn_influencer_get_debug_color(float weight)
{
    return weight == 0.0f
        ? global_real_argb_grey
        : (weight > 0.0f ? global_real_argb_green : global_real_argb_red);
}

void game_engine_spawn_point_weights_render_debug(s_dynamic_spawn_influencer_collection const * collection)
{
    if (g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_active_bit))
    {
        c_game_engine_scope_lock game_engine_scope_lock;
        e_multiplayer_team multiplayer_team = _multiplayer_team_none;
        long fireteam_index = 0;
        c_multiplayer_object_iterator<object_datum> iterator;

        if (g_spawn_influencer_globals.debug_player_index != NONE)
        {
            player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, g_spawn_influencer_globals.debug_player_index));

            if (player != NULL)
            {
                multiplayer_team = player->team.get_multiplayer_team();
                fireteam_index = player_get_fireteam_index(g_spawn_influencer_globals.debug_player_index);
            }
        }

        {
            float lowest_weight = 999999.0f;
            float highest_weight = -999999.0f;
            iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_player_spawn_location_bit));

            while (iterator.next())
            {
                float weight;

                if (game_engine_get_spawn_weight_from_object(iterator.get_index(), multiplayer_team, fireteam_index, collection, &weight))
                {
                    lowest_weight = CEILING(lowest_weight, weight);
                    highest_weight = MAX(highest_weight, weight);
                }
            }

            iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_player_spawn_location_bit));

            while (iterator.next())
            {
                float weight;

                if (game_engine_get_spawn_weight_from_object(iterator.get_index(), multiplayer_team, fireteam_index, collection, &weight))
                {
                    char text[24];
                    argb_color color;
                    real_matrix4x3 object_matrix;
                    game_engine_spawn_influencer_get_debug_color_relative(weight, lowest_weight, highest_weight, &color);
                    object_get_world_matrix(iterator.get_index(), &object_matrix);
                    csnzprintf(text, NUMBEROF(text), "%g", weight);
                    render_debug_string_at_point(&object_matrix.position, text, &color);
                }
            }
        }
    }
}

void game_engine_spawn_influencer_get_debug_color_relative(float weight, float minimum_weight, float maximum_weight, argb_color * out_color)
{
    float red;
    float green;

    if (fabsf(maximum_weight - minimum_weight) > 0.1)
    {
        red = real_map_linear_intervals(minimum_weight, maximum_weight, 1.0f, 0.0f, weight);
        green = real_map_linear_intervals(minimum_weight, maximum_weight, 0.0f, 1.0f, weight);
    }
    else
    {
        red = 0.0f;
        green = 0.0f;
    }

    out_color->red = red;
    out_color->green = green;
    out_color->blue = 0.0f;
    out_color->alpha = 1.0f;
}

bool game_engine_get_spawn_weight_from_object(long object_index, e_multiplayer_team team, long fireteam_index, s_dynamic_spawn_influencer_collection const * collection, float * out_weight)
{
    bool success = false;
    s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(object_index);

    if (multiplayer_properties != NULL && multiplayer_object_can_be_used_by_team(multiplayer_properties->get_team_designator(), multiplayer_properties->spawn_order, team, fireteam_index))
    {
        real_matrix4x3 object_matrix;
        bool include_natural_weight = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_natural_weight_bit);
        bool include_random_weight = g_spawn_influencer_globals.debug_flags.test(_spawn_influencers_debug_random_weight_component_bit);
        bool const spawn_is_initial_player_spawn = false;
        bool spawn_point_is_initial_spawn_point_type = multiplayer_properties->type == _multiplayer_object_type_player_spawn_location && multiplayer_properties->flags.test(_multiplayer_object_valid_initial_player_spawn_bit) ? true : false;
        object_get_world_matrix(object_index, &object_matrix);
        *out_weight = game_engine_calculate_cumulative_spawn_location_weight(
            &object_matrix.position,
            spawn_is_initial_player_spawn,
            spawn_point_is_initial_spawn_point_type,
            include_natural_weight && multiplayer_properties != NULL ? multiplayer_properties->respawn_weight : 0.0f,
            include_random_weight && multiplayer_properties != NULL ? multiplayer_properties->respawn_weight_randomness : 0.0f,
            collection);
        success = true;
    }

    return success;
}

void game_engine_spawn_influencers_tracked_player_render_debug(void)
{
    if (g_spawn_influencer_globals.debug_player_index != NONE && datum_try_and_get(player_data, g_spawn_influencer_globals.debug_player_index) != NULL)
    {
        player_datum const * player = player_get(g_spawn_influencer_globals.debug_player_index);
        long unit_index = player->unit_index != NONE ? player->unit_index : player->dead_unit_index;

        if (unit_index != NONE && unit_try_and_get(unit_index) != NULL)
        {
            char buffer[32];
            real_point3d origin;
            char player_name[16];
            wchar_string_to_ascii_string(player->current_configuration.host.name, player_name, NUMBEROF(player_name), NULL);
            csnzprintf(buffer, NUMBEROF(buffer), "spawner= %s\r\n", player_name);
            object_get_origin(unit_index, &origin);
            render_debug_string_at_point(&origin, buffer, global_real_argb_cyan);
        }
    }
}

/* ---------- private code */
