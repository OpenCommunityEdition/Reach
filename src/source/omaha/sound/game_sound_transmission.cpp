#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\game_sound_transmission.cpp"

/* ---------- headers */

#include "omaha\sound\game_sound_transmission.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_portals.h"
#include "omaha\game\player_mapping.h"
#include "omaha\main\main_render.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\profiler\profiler.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_audibility_shim.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_acoustics_definitions.h"
#include "omaha\sound\sound_environment_definitions.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\sound\sound_math.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_runtime.h"

#include <math.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);
static float const k_maximum_cluster_distance = 256.0f;

/* ---------- definitions */

/* ---------- prototypes */

void game_sound_transmission_get_door_adjacent_rooms(c_game_audibility const * audibility, long structure_bsp_index, long game_portal_index, s_static_array<long, 2> * out_room_indices);
bool room_distance_affected_by_door(float room_distance, float distance_through_door);
void game_sound_calculate_transmission_internal(c_game_audibility const * audibility, s_sound_transmission_listener const * listener, c_static_stack<s_game_sound_transmission_source, k_maximum_number_of_game_sound_transmission_sources> * transmission_sources);
void compute_structure_obstruction(c_game_audibility const * audibility, s_global_sound_transmission const * global_transmission, s_sound_transmission_listener const * listener, s_game_sound_transmission_source * transmission_source);
float calculate_direct_path_Q(float obstruction, float exclusion, float occlusion, float reference_distance);
float calculate_reverb_path_Q(float obstruction, float exclusion, float occlusion, float reference_distance);
void compute_sound_portal_propagation(c_game_audibility const * audibility, s_global_sound_transmission const * global_transmission, real_point3d const * listener_position, s_cluster_reference listener_cluster_reference, real_point3d const * source_position, s_cluster_reference source_cluster_reference, s_sound_environment_propagation * out_propagation);
float compute_sound_environment_occlusion(real_point3d const * position, s_cluster_reference cluster_reference);

/* ---------- globals */

/* ---------- public code */

void game_sound_calculate_transmission(c_static_stack<s_game_sound_transmission_source, k_maximum_number_of_game_sound_transmission_sources> * transmission_sources)
{
    c_game_audibility audibility(global_scenario_index_get(), scenario_zone_set_index_get());

    if (audibility.valid())
    {
        long tag_resource_lock = tag_resources_lock_game();

        for (e_output_user_index output_user_index = player_mapping_first_active_output_user();
            output_user_index != k_output_user_none;
            output_user_index = player_mapping_next_active_output_user(output_user_index))
        {
            s_sound_listener const * listener = sound_manager_get_listener(output_user_index);

            if (listener != NULL && location_valid(listener->location))
            {
                s_sound_transmission_listener transmission_listener;
                transmission_listener.listener_index = output_user_index;
                transmission_listener.position = listener->matrix.origin;
                transmission_listener.location = listener->location;
                game_sound_calculate_transmission_internal(&audibility, &transmission_listener, transmission_sources);
            }
        }

        tag_resources_unlock_game(tag_resource_lock);
    }
}

void game_sound_transmission_get_door_adjacent_rooms(c_game_audibility const * audibility, long structure_bsp_index, long game_portal_index, s_static_array<long, 2> * out_room_indices)
{
    s_portal_reference portal_reference;
    long machine_door_portal_count = game_get_machine_door_portal_references_count(scenario_zone_set_index_get(), structure_bsp_index);

    if (game_portal_index < machine_door_portal_count)
    {
        portal_reference = game_get_machine_door_portal_reference(scenario_zone_set_index_get(), structure_bsp_index, game_portal_index);
    }
    else
    {
        portal_reference = game_get_occluding_portal_reference(scenario_zone_set_index_get(), structure_bsp_index, game_portal_index - machine_door_portal_count);
    }

    structure_bsp const * structure_bsp = global_structure_bsp_get(portal_reference.bsp_index);
    cluster_portal * cluster_portal = static_cast<struct cluster_portal *>(
        tag_block_get_element_with_size(&structure_bsp->cluster_portals, portal_reference.portal_index, sizeof(struct cluster_portal)));

    s_cluster_reference front_cluster_reference;
    s_cluster_reference back_side_cluster_reference;
    cluster_reference_set(&front_cluster_reference, portal_reference.bsp_index, cluster_portal->cluster_indices[0]);
    cluster_reference_set(&back_side_cluster_reference, portal_reference.bsp_index, cluster_portal->cluster_indices[1]);

    (*out_room_indices)[0] = audibility->get_room_index(front_cluster_reference);
    (*out_room_indices)[1] = audibility->get_room_index(back_side_cluster_reference);
}

bool room_distance_affected_by_door(float room_distance, float distance_through_door)
{
    return room_distance * 2.0f >= distance_through_door;
}

void game_sound_calculate_transmission_internal(c_game_audibility const * audibility, s_sound_transmission_listener const * listener, c_static_stack<s_game_sound_transmission_source, k_maximum_number_of_game_sound_transmission_sources> * transmission_sources)
{
    static long profile_index = profiler_add_new_definition("game_sound_calculate_transmission_internal", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 189);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    assert_tag_debug_untracked_jul_11_2011(190, transmission_sources);
    assert_tag_debug_untracked_jul_11_2011(191, listener);
    assert_tag_debug_untracked_jul_11_2011(193, audibility);

    if (audibility->valid() && location_valid(listener->location))
    {
        s_global_sound_transmission global_transmission;
        global_transmission.room_occlusions.set_all(0.0f);

        c_wrapped_flags potential_door_flags;
        audibility->get_room_potential_door_set(listener->location.cluster_reference, &potential_door_flags);

        for (long door_occluder_index = 0; door_occluder_index < potential_door_flags.bit_count(); door_occluder_index++)
        {
            if (potential_door_flags.test(door_occluder_index))
            {
                long structure_bsp_index = NONE;
                long game_portal_index = NONE;
                audibility->get_game_portal_index(door_occluder_index, &structure_bsp_index, &game_portal_index);

                if (structure_bsp_index != NONE && game_portal_index != NONE)
                {
                    long door_side = NONE;
                    c_wrapped_flags door_room_pas[2];
                    audibility->get_door_room_pas(door_occluder_index, &door_room_pas[0], &door_room_pas[1]);

                    long listener_room_index = audibility->get_room_index(listener->location.cluster_reference);

                    if (door_room_pas[0].test(listener_room_index))
                    {
                        door_side = 1;
                    }
                    else if (door_room_pas[1].test(listener_room_index))
                    {
                        door_side = 0;
                    }

                    if (door_side != NONE)
                    {
                        float door_occlusion = game_sound_get_door_occlusion(structure_bsp_index, game_portal_index);
                        s_static_array<long, 2> adjacent_rooms;
                        game_sound_transmission_get_door_adjacent_rooms(audibility, structure_bsp_index, game_portal_index, &adjacent_rooms);
                        float listener_door_distance = audibility->get_room_distance(listener_room_index, adjacent_rooms[door_side == 0]);

                        for (long room_index = 0; room_index < audibility->get_room_count(); room_index++)
                        {
                            if (room_index != listener_room_index && door_room_pas[door_side].test(room_index))
                            {
                                float listener_room_distance = audibility->get_room_distance(listener_room_index, room_index);
                                float door_room_distance = audibility->get_room_distance(adjacent_rooms[door_side], room_index);

                                if (room_distance_affected_by_door(listener_room_distance, listener_door_distance + door_room_distance))
                                {
                                    float room_occlusion = global_transmission.room_occlusions[room_index];
                                    global_transmission.room_occlusions[room_index] = MAX(room_occlusion, door_occlusion);
                                }
                            }
                        }
                    }
                }
            }
        }

        {
            static long profile_index = profiler_add_new_definition("game_sound_calculate_obstruction_bsp", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 267);
            c_profile_instance profile_instance(profile_index);
            if (g_profiler_collection_enabled)
            {
                profile_instance.begin();
            }

            for (long source_index = 0, source_count = transmission_sources->count(); source_index < source_count; source_index++)
            {
                s_game_sound_transmission_source * transmission_source = transmission_sources->get(source_index);

                if (transmission_source->listener_index == listener->listener_index)
                {
                    compute_structure_obstruction(audibility, &global_transmission, listener, transmission_source);
                }
            }
        }
    }
}

bool sound_occluded_simply(e_output_user_index output_user_index, s_sound_source const * source, float occlusion_multiplier)
{
    bool occluded = output_user_index == k_output_user_none;

    if (!occluded && !source->flags.test(_sound_source_dont_obstruct_bit) && source->spatialization_mode == _sound_spatialization_mode_absolute)
    {
        occluded = true;

        assert_tag_debug_untracked_jul_11_2011(301, output_user_index!=k_output_user_none);

        s_sound_listener const * listener = sound_manager_get_listener(output_user_index);

        if (location_valid(source->location.game_location) && location_valid(listener->location))
        {
            if (!global_structure_bsp_is_active(source->location.game_location.cluster_reference.bsp_index))
            {
                generate_event(_event_error, "sound:transmission: got an inactive location (%d,%u) in sound_occluded_simply",
                    source->location.game_location.cluster_reference.bsp_index,
                    source->location.game_location.cluster_reference.cluster_index);
            }
            else if (cluster_references_equal(listener->location.cluster_reference, source->location.game_location.cluster_reference))
            {
                occluded = false;
            }
            else
            {
                float cluster_distance = game_sound_get_cluster_distance(listener->location.cluster_reference, source->location.game_location.cluster_reference);

                if (cluster_distance * occlusion_multiplier < k_maximum_cluster_distance)
                {
                    occluded = false;
                }
            }
        }
    }

    return occluded;
}

/* ---------- private code */

void compute_structure_obstruction(c_game_audibility const * audibility, s_global_sound_transmission const * global_transmission, s_sound_transmission_listener const * listener, s_game_sound_transmission_source * transmission_source)
{
    static long profile_index = profiler_add_new_definition("compute_structure_obstruction", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 343);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    float structure_obstruction = 0.0f;
    float portal_occlusion = 0.0f;
    float sound_exclusion = 0.0f;
    vector3d direction;
    vector_from_points3d(&listener->position, &transmission_source->position, &direction);
    float total_distance = magnitude3d(&direction);

    if (total_distance > transmission_source->minimum_distance)
    {
        real_point3d source_position;
        float distance_scale = (total_distance - transmission_source->minimum_distance) / total_distance;
        scale_vector3d(&direction, distance_scale, &direction);
        point_from_line3d(&listener->position, &direction, 1.0f, &source_position);

        collision_result enter_collision;
        s_collision_test_flags transmission_flags = sound_enable_expensive_obstruction ?
            _collision_test_for_sound_transmission_flags :
            _collision_test_for_sound_transmission_structure_only_flags;

        static long profile_index = profiler_add_new_definition("compute_structure_obstruction_test_line_of_sight", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 369);
        c_profile_instance profile_instance(profile_index);
        if (g_profiler_collection_enabled)
        {
            profile_instance.begin();
        }

        bool line_of_sight = !collision_test_vector(transmission_flags, &listener->position, &direction, transmission_source->ignore_object_index, NONE, &enter_collision);
        profile_instance.end();

        if (!transmission_source->use_large_sound_calculation)
        {
            if (!line_of_sight)
            {
                static long profile_index = profiler_add_new_definition("compute_structure_obstruction_not_line_of_sight", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 386);
                c_profile_instance profile_instance(profile_index);
                if (g_profiler_collection_enabled)
                {
                    profile_instance.begin();
                }

                collision_result back_collision;
                collision_result exit_structure_collision;
                vector3d inverse_direction;
                negate_vector3d(&direction, &inverse_direction);

                if (!sound_enable_new_obstruction_collision &&
                    collision_test_vector(transmission_flags, &source_position, &inverse_direction, transmission_source->ignore_object_index, NONE, &back_collision))
                {
                    structure_obstruction = (1.0f - back_collision.t) - enter_collision.t;
                }
                else if (sound_enable_new_obstruction_collision &&
                    collision_test_vector_exit(&enter_collision, transmission_flags, &listener->position, &direction, &back_collision))
                {
                    if ((enter_collision.type != _collision_result_structure || enter_collision.type != _collision_result_media) &&
                        collision_test_vector(_collision_test_for_sound_transmission_structure_only_flags, &source_position, &inverse_direction, transmission_source->ignore_object_index, NONE, &exit_structure_collision) &&
                        1.0f - exit_structure_collision.t > back_collision.t)
                    {
                        structure_obstruction = (1.0f - exit_structure_collision.t) - enter_collision.t;
                    }
                    else
                    {
                        structure_obstruction = back_collision.t - enter_collision.t;
                    }
                }
                else
                {
                    structure_obstruction = 1.0f - enter_collision.t;
                }

                structure_obstruction = PIN(structure_obstruction, 0.0f, 1.0f);
            }
        }
        else
        {
            static long profile_index = profiler_add_new_definition("compute_structure_obstruction_large_sound_calculation", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 439);
            c_profile_instance profile_instance(profile_index);
            if (g_profiler_collection_enabled)
            {
                profile_instance.begin();
            }

            if (!transmission_source->ignore_position &&
                !cluster_references_equal(listener->location.cluster_reference, transmission_source->location.cluster_reference) &&
                audibility != NULL)
            {
                float path_distance = audibility->get_cluster_distance(listener->location.cluster_reference, transmission_source->location.cluster_reference);
                float direct_distance = distance3d(&listener->position, &source_position);
                structure_obstruction = 1.0f - direct_distance / MAX(direct_distance + path_distance, k_valid_real_epsilon);

                float const k_material_obstruction = 0.5f;
                if (enter_collision.material_index != NONE)
                {
                    structure_obstruction += k_material_obstruction;
                }

                float const k_sky_obstruction_factor = 0.1f;
                if (structure_obstruction < k_sky_obstruction_factor)
                {
                    structure_obstruction = 0.0f;
                }
                else
                {
                    structure_obstruction -= k_sky_obstruction_factor;
                }
            }
        }
    }

    if (location_valid(listener->location) && location_valid(transmission_source->location))
    {
        if (!global_structure_bsp_is_active(transmission_source->location.cluster_reference.bsp_index))
        {
            generate_event(_event_error, "sound:transmission: got an inactive location (%d,%u) in compute_structure_obstruction",
                transmission_source->location.cluster_reference.bsp_index,
                transmission_source->location.cluster_reference.cluster_index);
        }
        else
        {
            long source_room_index = audibility->get_room_index(transmission_source->location.cluster_reference);

            if (audibility->get_room_index(listener->location.cluster_reference) != audibility->get_room_index(transmission_source->location.cluster_reference))
            {
                if (transmission_source->ignore_position)
                {
                    sound_exclusion = 0.0f;
                    portal_occlusion = global_transmission->room_occlusions[source_room_index];
                }
                else
                {
                    s_sound_environment_propagation sound_propagation;
                    compute_sound_portal_propagation(audibility, global_transmission, &listener->position, listener->location.cluster_reference, &transmission_source->position, transmission_source->location.cluster_reference, &sound_propagation);

                    structure_bsp const * listener_structure_bsp = global_structure_bsp_get(listener->location.cluster_reference.bsp_index);
                    structure_bsp const * source_structure_bsp = global_structure_bsp_get(transmission_source->location.cluster_reference.bsp_index);
                    long listener_acoustics_cluster_index = static_cast<structure_cluster const *>(
                        tag_block_get_element_with_size(&listener_structure_bsp->clusters, listener->location.cluster_reference.cluster_index, sizeof(structure_cluster)))->acoustics_sound_cluster_index;
                    long source_sound_cluster_index = static_cast<structure_cluster const *>(
                        tag_block_get_element_with_size(&source_structure_bsp->clusters, transmission_source->location.cluster_reference.cluster_index, sizeof(structure_cluster)))->acoustics_sound_cluster_index;

                    if (listener->location.cluster_reference.bsp_index != transmission_source->location.cluster_reference.bsp_index ||
                        listener_acoustics_cluster_index != source_sound_cluster_index)
                    {
                        sound_exclusion = sound_propagation.exclusion;
                        portal_occlusion = sound_propagation.portal_occlusion;
                    }
                    else
                    {
                        sound_exclusion = 0.0f;
                        portal_occlusion = sound_propagation.portal_occlusion;
                    }
                }
            }
        }
    }

    transmission_source->direct_path_q = calculate_direct_path_Q(structure_obstruction, sound_exclusion, portal_occlusion, transmission_source->reference_distance);
    transmission_source->reverb_path_q = calculate_reverb_path_Q(structure_obstruction, sound_exclusion, portal_occlusion, transmission_source->reference_distance);
}

float calculate_direct_path_Q(float obstruction, float exclusion, float occlusion, float reference_distance)
{
    float path_loss = 1.0f - (1.0f - obstruction) * (1.0f - occlusion);

    return reference_distance > k_valid_real_epsilon && path_loss > k_valid_real_epsilon ?
        power(PIN(path_loss, 0.0f, 1.0f), 1.0f / reference_distance) :
        0.0f;
}

float calculate_reverb_path_Q(float obstruction, float exclusion, float occlusion, float reference_distance)
{
    float path_loss = 1.0f - (1.0f - exclusion) * (1.0f - occlusion);

    return reference_distance > k_valid_real_epsilon && path_loss > k_valid_real_epsilon ?
        power(PIN(path_loss, 0.0f, 1.0f), 1.0f / reference_distance) :
        0.0f;
}

void compute_sound_portal_propagation(c_game_audibility const * audibility, s_global_sound_transmission const * global_transmission, real_point3d const * listener_position, s_cluster_reference listener_cluster_reference, real_point3d const * source_position, s_cluster_reference source_cluster_reference, s_sound_environment_propagation * out_propagation)
{
    static long profile_index = profiler_add_new_definition("compute_sound_portal_propagation", 10, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 560);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    float closest_portal_distance;
    s_portal_reference closest_listener_portal_reference;
    closest_listener_portal_reference = game_sound_find_closest_portal(listener_position, listener_cluster_reference, &closest_portal_distance);

    if (portal_reference_valid(closest_listener_portal_reference))
    {
        long room_index = audibility->get_room_index(source_cluster_reference);
        structure_bsp const * structure = global_structure_bsp_get(closest_listener_portal_reference.bsp_index);
        cluster_portal const * portal = static_cast<cluster_portal const *>(
            tag_block_get_element_with_size(&structure->cluster_portals, closest_listener_portal_reference.portal_index, sizeof(cluster_portal)));
        float portal_occlusion = global_transmission->room_occlusions[room_index];
        float source_distance = structure_distance_to_portal(structure, portal, source_position);

        out_propagation->exclusion = 1.0 - 1.0f / (1.0f + source_distance / portal->bounding_radius);
        out_propagation->portal_occlusion = portal_occlusion;
    }
    else
    {
        out_propagation->exclusion = 1.0f;
        out_propagation->portal_occlusion = 0.0f;
    }

    float environment_occlusion = compute_sound_environment_occlusion(source_position, source_cluster_reference);
    out_propagation->portal_occlusion = aggregate_wetmix(out_propagation->portal_occlusion, environment_occlusion);
}

float compute_sound_environment_occlusion(real_point3d const * position, s_cluster_reference cluster_reference)
{
    float environment_occlusion = 0.0f;
    structure_bsp const * structure = global_structure_bsp_get(cluster_reference.bsp_index);
    structure_cluster const * cluster = static_cast<structure_cluster const *>(
        tag_block_get_element_with_size(&structure->clusters, cluster_reference.cluster_index, sizeof(structure_cluster)));

    if (cluster->acoustics_palette_index != NONE && !scenario_acoustics_get_palette_disabled(cluster->acoustics_palette_index))
    {
        s_scenario_acoustics_environment const * environment = scenario_get_reverb_palette_entry(global_scenario_get(), cluster->acoustics_palette_index);

        if (environment->sound_environment.index != NONE)
        {
            bool split_screen = main_render_get_player_window_count() > 1;
            s_sound_lowpass_settings const * settings = &static_cast<sound_environment const *>(
                tag_get(SOUND_ENVIRONMENT_TAG, environment->sound_environment.index))->lowpass_settings;

            if (!split_screen && settings->cutoff_frequency > 0.0f)
            {
                environment_occlusion = 1.0f;
            }
        }
    }

    return environment_occlusion;
}
