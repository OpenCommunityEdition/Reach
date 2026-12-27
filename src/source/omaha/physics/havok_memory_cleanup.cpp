/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_memory_cleanup.cpp"

#include <limits.h>

#include "omaha\physics\havok_memory_cleanup.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_activation_regions.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_profile.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_instant_event_duration = 1.0f / 30.0f;
static float const k_real_tiny_epsilon = 0.0001f;
static float const k_longer_than_instant_event_duration = k_instant_event_duration * (1.0f + k_real_tiny_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

bool hkHasMemoryAvailable(int size, int sizeTotal);

/* ---------- globals */

static c_memory_watch_dog g_memory_watch_dog;

/* ---------- public code */

int c_memory_watch_dog::getAmountOfFreeHeapMemoryRequested()
{
    return 0x20000;
}

void c_memory_watch_dog::freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world)
{
    e_havok_reclaim_memory_level reclaim_level = _havok_reclaim_memory_level_garbage;
    bool active_islands = false;

    do
    {
        if (!havok_cull_objects(reclaim_level, active_islands, true, NONE))
        {
            if (reclaim_level < _havok_reclaim_memory_level_critical)
            {
                reclaim_level = static_cast<e_havok_reclaim_memory_level>(reclaim_level + 1);
            }
            else if (!active_islands)
            {
                active_islands = true;
                reclaim_level = _havok_reclaim_memory_level_garbage;
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(98, "failed to remove any objects when trying to free up havok memory!");
            }
        }
    } while (!hkHasMemoryAvailable(0, 0x20000));
}

bool hkHasMemoryAvailable(int size, int sizeTotal)
{
    bool available = hkMemoryRouter::getInstance().heap().canAllocTotal(sizeTotal);
    return available;
}

void c_memory_watch_dog::reduceConstraintsInIsland(hkpSimulationIsland * island, int constraintMemUsage)
{
    long best_object_index = NONE;
    e_havok_reclaim_memory_level reclaim_level = _havok_reclaim_memory_level_garbage;
    bool island_has_players = havok_all_entities_in_island_contain_players(island);

    while (best_object_index == NONE && reclaim_level < k_havok_reclaim_memory_level_count)
    {
        long best_constraint_count = NONE;
        for (long entity_index = 0; entity_index < island->getEntities().getSize(); entity_index++)
        {
            hkpEntity * entity = island->getEntities()[entity_index];
            long constraints = entity->getNumConstraints();
            if (constraints > best_constraint_count)
            {
                long object_index = havok_cull_objects_filter_rigid_body(
                    reclaim_level,
                    static_cast<hkpRigidBody const *>(entity),
                    true,
                    true,
                    island_has_players,
                    NONE);
                if (object_index != NONE)
                {
                    best_constraint_count = constraints;
                    best_object_index = object_index;
                }
            }
        }
        reclaim_level = static_cast<e_havok_reclaim_memory_level>(reclaim_level + 1);
    }

    if (best_object_index != NONE)
    {
        havok_cull_object(best_object_index);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(146, "failed to remove any objects to reduce constraints!");
    }
}

hkWorldMemoryAvailableWatchDog * havok_memory_cleanup_get_watchdog(void)
{
    return &g_memory_watch_dog;
}

void havok_cull_object(long object_index)
{
    s_game_globals_havok_cleanup_resources * cleanup_globals = static_cast<s_game_globals_havok_cleanup_resources *>(
        tag_block_get_element_with_size(&scenario_get_game_globals()->havok_cleanup_resources, 0, sizeof(s_game_globals_havok_cleanup_resources)));

    if (simulation_query_object_is_predicted(object_index))
    {
        s_object_data * object = static_cast<s_object_data *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
        physics_profile_counters_get()->predicted_objects_culled++;
        object->physics_flags.set(_object_physics_culled_bit, true);
        object->physics_flags.set(_object_physics_predicted_culled_bit, true);
        havok_object_rebuild(object_index);
    }
    else
    {
        object_header_datum * object_header = DATUM_GET(object_header_data, object_header_datum, object_index);
        s_object_data * object = &object_header->datum->object;
        if (cleanup_globals->object_cleanup_effect.index != NONE)
        {
        }

        generate_event(
            _event_error,
            "physics: culling (deleting) object %s, at {%f, %f, %f} to help reclaim havok memory in a low memory situation",
            object_describe(object_index),
            object->relative_position.x,
            object->relative_position.y,
            object->relative_position.z);

        physics_profile_counters_get()->objects_culled++;
        object_activation_regions_add_region(object_index, true);
        object_disconnect_from_physics(object_index);
        havok_object_delete(object_index);
        if (!TEST_BIT(object_header->flags, _object_header_being_deleted_bit))
        {
            object_delete(object_index);
        }
    }
}

bool havok_cull_objects(
    e_havok_reclaim_memory_level havok_reclaim_memory_level,
    bool active_islands,
    bool allow_inactive_objects,
    long ignore_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(217, g_havok_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(218, IN_RANGE_INCLUSIVE(havok_reclaim_memory_level, 0, k_havok_reclaim_memory_level_count-1));

    hkArray<hkpSimulationIsland *> const & simulation_islands = active_islands
        ? g_havok_world->getActiveSimulationIslands()
        : g_havok_world->getInactiveSimulationIslands();

    long constraint_count = LONG_MIN;
    long cull_object_index = NONE;
    bool result = false;

    if (!active_islands)
    {
        hkpSimulationIsland const * fixed_island = g_havok_world->getFixedIsland();
        bool fixed_island_only_contains_players = havok_all_entities_in_island_contain_players(fixed_island);
        for (long entity_index = 0; entity_index < fixed_island->getEntities().getSize(); entity_index++)
        {
            hkpEntity * entity = fixed_island->getEntities()[entity_index];
            long constraints = entity->getNumConstraints();
            if (constraints > constraint_count)
            {
                long object_index = havok_cull_objects_filter_rigid_body(
                    havok_reclaim_memory_level,
                    static_cast<hkpRigidBody const *>(entity),
                    false,
                    allow_inactive_objects,
                    fixed_island_only_contains_players,
                    ignore_object_index);
                if (object_index != NONE)
                {
                    constraint_count = constraints;
                    cull_object_index = object_index;
                }
            }
        }
    }

    {
        long memory_usage = 0;
        long best_large_constraints = LONG_MIN;
        long best_large_island_object_index = NONE;

        for (long island_index = 0; island_index < simulation_islands.getSize(); island_index++)
        {
            hkpSimulationIsland * sim_island = simulation_islands[island_index];
            bool players_only = havok_all_entities_in_island_contain_players(sim_island);
            bool large_island = static_cast<float>(sim_island->getMemUsageForIntegration()) > 4096.0f;

            for (long entity_index = 0; entity_index < sim_island->getEntities().getSize(); entity_index++)
            {
                hkpEntity * entity = sim_island->getEntities()[entity_index];
                long constraints = entity->getNumConstraints();

                if (large_island && havok_reclaim_memory_level == _havok_reclaim_memory_level_critical)
                {
                    if (sim_island->getMemUsageForIntegration() >= memory_usage &&
                        constraints > best_large_constraints)
                    {
                        long object_index = havok_cull_objects_filter_rigid_body(
                            havok_reclaim_memory_level,
                            static_cast<hkpRigidBody const *>(entity),
                            large_island,
                            allow_inactive_objects,
                            players_only,
                            ignore_object_index);
                        if (object_index != NONE)
                        {
                            memory_usage = sim_island->getMemUsageForIntegration();
                            best_large_constraints = constraints;
                            best_large_island_object_index = object_index;
                        }
                    }
                }
                else if (constraints > constraint_count)
                {
                    long object_index = havok_cull_objects_filter_rigid_body(
                        havok_reclaim_memory_level,
                        static_cast<hkpRigidBody const *>(entity),
                        false,
                        allow_inactive_objects,
                        players_only,
                        ignore_object_index);
                    if (object_index != NONE)
                    {
                        constraint_count = constraints;
                        cull_object_index = object_index;
                    }
                }
            }
        }

        if (best_large_island_object_index != NONE)
        {
            cull_object_index = best_large_island_object_index;
        }
    }

    if (cull_object_index != NONE)
    {
        havok_cull_object(cull_object_index);
        result = true;
    }
    else
    {
        char const * const k_level_names[k_havok_reclaim_memory_level_count] =
        {
            "critical",
            "garbage",
            "crates",
            "items",
            "creatures",
            "multiplayer objects",
            "units",
        };
        char const * level_name = k_level_names[havok_reclaim_memory_level];
        generate_event(_event_warning, "HAVOK MEM CULL: could not find object to cull at level \"%s\"", level_name);
    }

    return result;
}

long havok_cull_objects_filter_rigid_body(
    e_havok_reclaim_memory_level havok_reclaim_memory_level,
    hkpRigidBody const * rigid_body,
    bool allow_players,
    bool allow_inactive_objects,
    bool island_only_contains_players,
    long ignore_object_index)
{
    long havok_component_index = havok_entity_get_havok_component_index(rigid_body);
    long result = NONE;

    if (havok_component_index != NONE)
    {
        c_havok_component * component = get_havok_component(havok_component_index);
        long object_index = component->get_object_index();
        bool can_cull = (simulation_query_object_is_predicted(object_index) &&
            static_cast<s_object_data *>(object_get_and_verify_type(object_index, 0xFFFFFFFF))->physics_flags.test(_object_physics_predicted_culled_bit)) ? false : true;

        if (can_cull)
        {
            if (havok_reclaim_memory_level == _havok_reclaim_memory_level_critical)
            {
                if (allow_players && (!object_is_or_contains_player(object_index) || island_only_contains_players))
                {
                    result = object_index;
                }
            }
            else if (object_get_ultimate_parent(object_index) != ignore_object_index)
            {
                object_header_datum * object_header = DATUM_GET(object_header_data, object_header_datum, object_index);
                s_object_data * object = &object_header->datum->object;
                bool is_garbage = object->recycling_flags.test(_object_recycling_garbage_bit);
                bool is_multiplayer_object = (game_is_multiplayer() && object_has_multiplayer_properties(object_index)) ? true : false;

                if (allow_inactive_objects || TEST_BIT(object_header->flags, _object_header_active_bit))
                {
                    if (is_garbage)
                    {
                        assert_tag_debug_untracked_jul_11_2011(380, havok_reclaim_memory_level>=_havok_reclaim_memory_level_garbage);
                        result = object_index;
                    }
                    else if (is_multiplayer_object)
                    {
                        if (havok_reclaim_memory_level >= _havok_reclaim_memory_level_multiplayer_objects)
                        {
                            result = object_index;
                        }
                    }
                    else if (TEST_BIT(_object_type_mask_unit, object_header->type))
                    {
                        if (havok_reclaim_memory_level >= _havok_reclaim_memory_level_units &&
                            !object_is_or_contains_player(object_index))
                        {
                            result = object_index;
                        }
                    }
                    else if (TEST_BIT(FLAG(_object_type_crate), object_header->type))
                    {
                        if (havok_reclaim_memory_level >= _havok_reclaim_memory_level_crates)
                        {
                            result = object_index;
                        }
                    }
                    else if (TEST_BIT(_object_type_mask_weapon | _object_type_mask_equipment, object_header->type))
                    {
                        if (havok_reclaim_memory_level >= _havok_reclaim_memory_level_items)
                        {
                            result = object_index;
                        }
                    }
                    else if (TEST_BIT(FLAG(_object_type_creature), object_header->type))
                    {
                        if (havok_reclaim_memory_level >= _havok_reclaim_memory_level_creatures)
                        {
                            result = object_index;
                        }
                    }
                }
            }
        }
    }

    return result;
}

bool havok_all_entities_in_island_contain_players(hkpSimulationIsland const * island)
{
    bool all_contain_players = false;

    for (long entity_index = 0; entity_index < island->getEntities().getSize(); entity_index++)
    {
        hkpEntity * world_entity = island->getEntities()[entity_index];
        long havok_component_index = havok_entity_get_havok_component_index(world_entity);
        bool has_player = false;
        all_contain_players = true;

        if (havok_component_index != NONE)
        {
            c_havok_component * component = get_havok_component(havok_component_index);
            long object_index = component->get_object_index();
            has_player = object_is_or_contains_player(object_index);
        }

        if (!has_player)
        {
            all_contain_players = false;
            break;
        }
    }

    return all_contain_players;
}

/* ---------- private code */
