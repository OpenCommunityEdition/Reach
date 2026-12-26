#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_action.cpp"

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_action.h"

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\objects.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\location.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\aim_target.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_engine_simulation.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\materials.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\items\equipment.h"
#include "omaha\items\item_definitions.h"
#include "omaha\items\items.h"
#include "omaha\items\projectile_definitions.h"
#include "omaha\items\projectiles.h"
#include "omaha\items\weapons.h"
#include "omaha\main\main_game.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\damage_effect_definitions.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\target_tracking.h"
#include "omaha\physics\breakable_surfaces.h"
#include "omaha\physics\collisions.h"
#include "omaha\render\render_tessellation.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\simulation\game_interface\simulation_game_bipeds.h"
#include "omaha\simulation\game_interface\simulation_game_breakable_surfaces.h"
#include "omaha\simulation\game_interface\simulation_game_damage.h"
#include "omaha\simulation\game_interface\simulation_game_device_machines.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"
#include "omaha\simulation\game_interface\simulation_game_generics.h"
#include "omaha\simulation\game_interface\simulation_game_incidents.h"
#include "omaha\simulation\game_interface\simulation_game_interface.h"
#include "omaha\simulation\game_interface\simulation_game_items.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\game_interface\simulation_game_position_updates.h"
#include "omaha\simulation\game_interface\simulation_game_projectiles.h"
#include "omaha\simulation\game_interface\simulation_game_vehicles.h"
#include "omaha\simulation\game_interface\simulation_game_weapons.h"
#include "omaha\simulation\game_interface\simulation_map_variant.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_actors.h"
#include "omaha\simulation\simulation_debug_globals.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue_global_events.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

#undef object_get
#define object_get(object_index) static_cast<object_datum *>(object_get_and_verify_type((object_index), NONE))
#define object_header_get(object_index) static_cast<object_header_datum *>(datum_get(object_header_data, (object_index)))
#undef unit_get
#define unit_get(unit_index) static_cast<unit_datum const *>(object_get_and_verify_type((unit_index), _object_type_mask_unit))
#undef unit_get_const
#define unit_get_const(unit_index) static_cast<unit_datum const *>(object_get_and_verify_type_const((unit_index), _object_type_mask_unit))
#define unit_get_mutable(unit_index) static_cast<unit_datum *>(object_get_and_verify_type((unit_index), _object_type_mask_unit))
#define item_get(item_index) static_cast<item_datum const *>(object_get_and_verify_type((item_index), _object_type_mask_item))
#define weapon_get(weapon_index) static_cast<weapon_datum const *>(object_get_and_verify_type((weapon_index), _object_type_mask_weapon))
#define equipment_get(equipment_index) static_cast<equipment_datum const *>(object_get_and_verify_type((equipment_index), _object_type_mask_equipment))
#define projectile_get(projectile_index) static_cast<projectile_datum const *>(object_get_and_verify_type((projectile_index), _object_type_mask_projectile))
#define projectile_get_mutable(projectile_index) static_cast<projectile_datum *>(object_get_and_verify_type((projectile_index), _object_type_mask_projectile))
#define player_get(player_index) static_cast<player_datum const *>(datum_get(player_data, (player_index)))

static float const k_damage_aftermath_scale_minimum = 0.0f;
static float const k_damage_aftermath_scale_maximum = 2.0f;
static float const k_damage_aftermath_shield_damage_minimum = 0.0f;
static float const k_damage_aftermath_shield_damage_maximum = 3.0f;
static float const k_damage_aftermath_body_damage_minimum = 0.0f;
static float const k_damage_aftermath_body_damage_maximum = 16.0f;
static float const k_damage_aftermath_epicenter_magnitude_minimum = 0.0f;
static float const k_damage_aftermath_epicenter_magnitude_maximum = 25.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool simulation_query_object_placement(s_object_placement_data const * placement_data)
{
    bool place_object;
    if (placement_data->definition_index == NONE)
    {
        place_object = false;
    }
    else if (game_is_predicted())
    {
        e_simulation_entity_type entity_type = simulation_entity_type_from_object_creation(placement_data->definition_index, NONE, false);
        place_object = entity_type == k_simulation_entity_type_none;
    }
    else
    {
        place_object = true;
    }
    return place_object;
}

bool simulation_object_is_attached_to_distributed_networking(long object_index)
{
    bool attached = false;
    object_datum const * object = object_get(object_index);
    if (object->object.simulation_object_glue_index != NONE)
    {
        attached = true;
    }
    return attached;
}

bool simulation_query_object_is_predicted(long object_index)
{
    bool predicted = game_is_predicted() && simulation_object_is_attached_to_distributed_networking(object_index);
    return predicted;
}

bool simulation_query_local_control(long object_index, long query_type)
{
    bool local_control = false;
    long player_index;
    if (simulation_query_control(object_index, query_type, &player_index))
    {
        local_control = player_is_local(player_index);
    }
    return local_control;
}

bool simulation_query_local_predictive_control(long object_index, long query_type)
{
    bool local_control = false;
    long player_index;
    if (game_is_predicted() && simulation_query_control(object_index, query_type, &player_index))
    {
        local_control = player_is_local(player_index);
    }
    return local_control;
}

bool simulation_query_control(long object_index, long query_type, long * out_player_index)
{
    long player_index = NONE;
    if (game_is_distributed())
    {
        object_datum const * object = object_get(object_index);
        if (TEST_BIT(_object_type_mask_unit, object->object.m_object_identifier.get_type()))
        {
            unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
            player_index = unit->unit.player_index;
            switch (static_cast<e_simulation_query_control>(query_type))
            {
            case _simulation_query_control_motion:
                if (player_index == NONE && unit->unit.motion_control_unit_index != NONE)
                {
                    unit_datum const * motion_control_unit = unit_get(unit->unit.motion_control_unit_index);
                    player_index = motion_control_unit->unit.player_index;
                }
                break;
            case _simulation_query_control_weapon:
                if (player_index == NONE && unit->unit.weapon_control_unit_index != NONE)
                {
                    unit_datum const * weapon_control_unit = unit_get(unit->unit.weapon_control_unit_index);
                    player_index = weapon_control_unit->unit.player_index;
                }
                break;
            }
        }
        else if (TEST_BIT(_object_type_mask_item, object->object.m_object_identifier.get_type()))
        {
            item_datum const * item = reinterpret_cast<item_datum const *>(object);
            if (query_type == _simulation_query_control_weapon && item->item.inventory_unit_index != NONE)
            {
                unit_datum const * inventory_unit = unit_get(item->item.inventory_unit_index);
                player_index = inventory_unit->unit.player_index;
            }
        }

        if (query_type == _simulation_query_control_motion
            && TEST_BIT(_object_type_mask_biped, object->object.m_object_identifier.get_type())
            && biped_is_dead_or_dying(object_index))
        {
            c_data_iterator<player_datum> iterator;
            iterator.begin(player_data);
            while (iterator.next())
            {
                if (player_is_local(iterator.get_index()))
                {
                    player_index = iterator.get_index();
                    break;
                }
            }
        }

        if (query_type == _simulation_query_control_motion)
        {
            long editing_player_index = NONE;
            if (game_engine_is_object_being_edited(object_index, &editing_player_index))
            {
                player_index = editing_player_index;
            }
        }
    }
    if (out_player_index)
    {
        *out_player_index = player_index;
    }
    return player_index != NONE;
}

bool simulation_query_predictive_event(long object_index, long query_type, long * out_exclude_player_index)
{
    assert_tag_debug_untracked_jul_11_2011(291, out_exclude_player_index);
    bool generate_event;
    if (game_is_authoritative())
    {
        generate_event = true;
        simulation_query_control(object_index, query_type, out_exclude_player_index);
    }
    else
    {
        generate_event = simulation_query_local_predictive_control(object_index, query_type);
        *out_exclude_player_index = NONE;
    }
    return generate_event;
}

void simulation_action_game_engine_globals_create(void)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = NONE;
        assert_tag_debug_untracked_jul_11_2011(319, game_engine_globals_get_simulation_object_glue_index()==NONE);
        simulation_object_glue_index = simulation_object_glue_create();
        game_engine_globals_set_simulation_object_glue_index(simulation_object_glue_index);
        simulation_object_glue_set_object_index(simulation_object_glue_index, false, NONE);
        if (!game_is_playback())
        {
            e_simulation_entity_type entity_type = simulation_entity_type_from_game_engine();
            if (entity_type != NONE)
            {
                long entity_index = NONE;
                entity_index = simulation_entity_create(entity_type, NONE, simulation_object_glue_index);
                if (entity_index != NONE)
                {
                    c_simulation_world * world = simulation_get_world();
                    c_simulation_entity_database * entity_database = world->get_entity_database();
                    s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                    assert_tag_debug_untracked_jul_11_2011(344, entity->simulation_object_glue_index != NONE);
                    entity_database->entity_capture_creation_data(entity_index);
                }
            }
        }
    }
}

void simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_server() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = game_engine_globals_get_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_warning, "networking:simulation:action: game engine globals does not have object_glue to update?");
            }
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: game engine globals has invalid entity index (object_glue 0x%8X) can't update", simulation_object_glue_index);
            }
            else
            {
                simulation_entity_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_action_game_engine_globals_force_update(c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_server() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = game_engine_globals_get_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_warning, "networking:simulation:action: game engine globals does not have object_glue to update?");
            }
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: game engine globals has invalid entity index (object_glue 0x%8X) can't update", simulation_object_glue_index);
            }
            else
            {
                simulation_entity_force_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_action_game_engine_globals_delete(void)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = game_engine_globals_get_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:action game engine globals has invalid object_glue index, can't delete", simulation_object_glue_index);
        }
        else
        {
            if (!game_is_playback())
            {
                long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
                if (entity_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:action game engine globals [object_glue index 0x%8X] has no entity to delete", simulation_object_glue_index);
                }
                else
                {
                    simulation_entity_delete(entity_index, NONE, simulation_object_glue_index);
                }
            }
            simulation_object_glue_delete(simulation_object_glue_index);
        }
        game_engine_globals_set_simulation_object_glue_index(NONE);
    }
}

void simulation_action_game_statborg_create(long statborg_index)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = NONE;
        assert_tag_debug_untracked_jul_11_2011(472, game_engine_globals_get_statborg_simulation_object_glue_index(statborg_index) == NONE);
        simulation_object_glue_index = simulation_object_glue_create();
        game_engine_globals_set_statborg_simulation_object_glue_index(statborg_index, simulation_object_glue_index);
        simulation_object_glue_set_object_index(simulation_object_glue_index, false, NONE);
        if (!game_is_playback())
        {
            long entity_index = simulation_entity_create(_simulation_entity_type_game_statborg, NONE, simulation_object_glue_index);
            if (entity_index != NONE)
            {
                c_simulation_world * world = simulation_get_world();
                c_simulation_entity_database * entity_database = world->get_entity_database();
                s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                assert_tag_debug_untracked_jul_11_2011(492, entity->simulation_object_glue_index != NONE);
                entity_database->entity_capture_creation_data(entity_index);
            }
        }
    }
}

void simulation_action_game_statborg_update(long statborg_index, c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_server() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = game_engine_globals_get_statborg_simulation_object_glue_index(statborg_index);
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_error, "networking:simulation:action: statborg does not have valid object_glue index to update");
            }
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: statborg has invalid entity, can't update (object_glue 0x%8X)", simulation_object_glue_index);
            }
            else
            {
                simulation_entity_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_action_game_statborg_delete(long statborg_index)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = game_engine_globals_get_statborg_simulation_object_glue_index(statborg_index);
        if (simulation_object_glue_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:action: statborg has no object_glue index, cannot delete");
        }
        else
        {
            if (!game_is_playback())
            {
                long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
                if (entity_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:action: statborg object_glue index 0x%8X not attached to entity", simulation_object_glue_index);
                }
                else
                {
                    simulation_entity_delete(entity_index, NONE, simulation_object_glue_index);
                }
            }
            simulation_object_glue_delete(simulation_object_glue_index);
        }
        game_engine_globals_set_statborg_simulation_object_glue_index(statborg_index, NONE);
    }
}

void simulation_action_debug_globals_create(void)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = NONE;
        assert_tag_debug_untracked_jul_11_2011(583, simulation_debug_globals_get_simulation_object_glue_index() == NONE);
        simulation_object_glue_index = simulation_object_glue_create();
        simulation_debug_globals_set_simulation_object_glue_index(simulation_object_glue_index);
        simulation_object_glue_set_object_index(simulation_object_glue_index, false, NONE);
        if (!game_is_playback())
        {
            long entity_index = simulation_entity_create(_simulation_entity_type_debug_globals, NONE, simulation_object_glue_index);
            if (entity_index != NONE)
            {
                c_simulation_world * world = simulation_get_world();
                c_simulation_entity_database * entity_database = world->get_entity_database();
                s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                assert_tag_debug_untracked_jul_11_2011(601, entity->simulation_object_glue_index != NONE);
                entity_database->entity_capture_creation_data(entity_index);
            }
        }
    }
}

void simulation_action_debug_globals_update(c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_server() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = simulation_debug_globals_get_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_error, "networking:simulation:action: debug globals does not have valid object_glue index to update");
            }
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: debug globals has invalid entity, can't update (object_glue 0x%8X)", simulation_object_glue_index);
            }
            else
            {
                simulation_entity_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_action_debug_globals_delete(void)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = simulation_debug_globals_get_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:action: debug globals has invalid object_glue index, cannot delete");
        }
        else
        {
            if (!game_is_playback() && simulation_get_world_if_exists())
            {
                long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
                if (entity_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:action: debug globals object_glue index 0x%8X not attached to entity", simulation_object_glue_index);
                }
                else
                {
                    simulation_entity_delete(entity_index, NONE, simulation_object_glue_index);
                }
            }
            simulation_object_glue_delete(simulation_object_glue_index);
        }
        simulation_debug_globals_set_simulation_object_glue_index(NONE);
    }
}

void simulation_action_game_ai_create(void)
{
}

void simulation_action_game_ai_update(c_flags<long, unsigned __int64, 64> update_flags)
{
    if (game_is_server() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = game_engine_globals_get_ai_simulation_object_glue_index();
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_error, "networking:simulation:action: ai not attached to object_glue");
            }
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: ai entity not attached to object_glue 0x%8X", simulation_object_glue_index);
            }
            else
            {
                simulation_entity_update(entity_index, NONE, update_flags);
            }
        }
    }
}

void simulation_action_game_ai_delete(void)
{
}

void simulation_action_game_map_variant_create_for_chunk(long chunk_index)
{
    long simulation_object_glue_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(801, game_engine_get_runtime_map_variant()->get_chunk_simulation_object_glue_index(chunk_index)==NONE);
    simulation_object_glue_index = simulation_object_glue_create();
    game_engine_get_runtime_map_variant()->set_chunk_simulation_object_glue_index(chunk_index, simulation_object_glue_index);
    simulation_object_glue_set_object_index(simulation_object_glue_index, false, chunk_index);
    if (!game_is_playback())
    {
        long entity_index = simulation_entity_create(_simulation_entity_type_map_variant, chunk_index, simulation_object_glue_index);
        if (entity_index != NONE)
        {
            c_simulation_world * world = simulation_get_world();
            c_simulation_entity_database * entity_database = world->get_entity_database();
            s_simulation_entity const * entity = entity_database->entity_get(entity_index);
            assert_tag_debug_untracked_jul_11_2011(818, entity->simulation_object_glue_index != NONE);
            entity_database->entity_capture_creation_data(entity_index);
        }
    }
}

void simulation_action_game_map_variant_create_all(void)
{
    if (game_is_server() && game_is_distributed())
    {
        for (long chunk_index = 0; chunk_index < k_number_of_map_variant_simulation_entities; chunk_index++)
        {
            simulation_action_game_map_variant_create_for_chunk(chunk_index);
        }
    }
}

void simulation_action_game_map_variant_update(long map_variant_index, unsigned __int64 flags)
{
    simulation_action_game_map_variant_update_internal(map_variant_index, flags, false);
}

void simulation_action_game_map_variant_update_internal(long map_variant_index, unsigned __int64 flags, bool force)
{
    if (game_is_server() && game_is_distributed() && game_engine_is_sandbox() && !game_is_playback())
    {
        assert_tag_debug_untracked_jul_11_2011(851, flags<(1<<k_number_of_map_variant_slot_update_flags));
        long chunk_index = map_variant_index / k_number_of_map_variant_slots_per_simulation_entity;
        long chunk_slot_index = map_variant_index % k_number_of_map_variant_slots_per_simulation_entity;
        long simulation_object_glue_index = game_engine_get_runtime_map_variant()->get_chunk_simulation_object_glue_index(chunk_index);
        if (simulation_object_glue_index != NONE)
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: map variant has invalid entity index (object_glue 0x%8X) can't update", simulation_object_glue_index);
            }
            else if (force)
            {
                c_flags<long, unsigned __int64, 64> update_flags;
                update_flags.set_unsafe(flags << (chunk_slot_index * k_number_of_map_variant_slot_update_flags));
                simulation_entity_update(entity_index, chunk_index, update_flags);
            }
            else
            {
                c_flags<long, unsigned __int64, 64> update_flags;
                update_flags.set_unsafe(flags << (chunk_slot_index * k_number_of_map_variant_slot_update_flags));
                simulation_entity_update(entity_index, chunk_index, update_flags);
            }
        }
    }
}

void simulation_action_game_map_variant_update_all_properties(long map_variant_index)
{
    unsigned __int64 update_flags = MASK(k_number_of_map_variant_slot_update_flags);
    assert_tag_debug_untracked_jul_11_2011(901, update_flags == MASK(k_number_of_map_variant_slot_update_flags));
    simulation_action_game_map_variant_update_internal(map_variant_index, update_flags, false);
}

void simulation_action_game_map_variant_force_update(long map_variant_index, unsigned __int64 flags)
{
    simulation_action_game_map_variant_update_internal(map_variant_index, flags, true);
}

void simulation_action_game_map_variant_delete(void)
{
    if (game_is_server() && game_is_distributed())
    {
        for (long chunk_index = 0; chunk_index < k_number_of_map_variant_simulation_entities; chunk_index++)
        {
            long simulation_object_glue_index = game_engine_get_runtime_map_variant()->get_chunk_simulation_object_glue_index(chunk_index);
            if (simulation_object_glue_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action map variant has invalid object_glue index, can't delete", simulation_object_glue_index);
            }
            else
            {
                if (!game_is_playback())
                {
                    long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
                    if (entity_index == NONE)
                    {
                        generate_event(_event_warning, "networking:simulation:action map variant [object_glue index 0x%8X] has no entity to delete", simulation_object_glue_index);
                    }
                    else
                    {
                        simulation_entity_delete(entity_index, chunk_index, simulation_object_glue_index);
                    }
                }
                simulation_object_glue_delete(simulation_object_glue_index);
            }
            game_engine_get_runtime_map_variant()->set_chunk_simulation_object_glue_index(chunk_index, NONE);
        }
    }
}

void simulation_action_game_engine_player_create(short player_absolute_index)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = NONE;
        assert_tag_debug_untracked_jul_11_2011(967, game_engine_globals_get_player_simulation_object_glue_index(player_absolute_index)==NONE);
        simulation_object_glue_index = simulation_object_glue_create();
        game_engine_globals_set_player_simulation_object_glue_index(player_absolute_index, simulation_object_glue_index);
        simulation_object_glue_set_object_index(simulation_object_glue_index, false, NONE);
        if (!game_is_playback())
        {
            long entity_index = NONE;
            entity_index = simulation_entity_create(_simulation_entity_type_game_engine_player, NONE, simulation_object_glue_index);
            if (entity_index != NONE)
            {
                c_simulation_entity_database * entity_database = simulation_get_world()->get_entity_database();
                s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                assert_tag_debug_untracked_jul_11_2011(986, entity->simulation_object_glue_index != NONE);
                entity_database->entity_capture_creation_data(entity_index);
            }
        }
    }
}

long game_engine_player_entity_index_from_player_absolute_index(long player_absolute_index)
{
    long entity_index = NONE;
    if (game_is_authoritative() && game_is_distributed() && !game_is_playback())
    {
        long simulation_object_glue_index = game_engine_globals_get_player_simulation_object_glue_index(static_cast<short>(player_absolute_index));
        if (simulation_object_glue_index == NONE)
        {
            if (game_is_available())
            {
                generate_event(_event_error, "networking:simulation:action: failed to update player %d not attached to object_glue", player_absolute_index);
            }
        }
        else
        {
            entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: failed to update player %d object_glue 0x%8X not attached to entity", player_absolute_index, simulation_object_glue_index);
            }
        }
    }
    return entity_index;
}

void simulation_action_game_engine_player_update(short player_absolute_index, c_flags<long, unsigned __int64, 64> update_flags)
{
    long entity_index = game_engine_player_entity_index_from_player_absolute_index(player_absolute_index);
    if (entity_index != NONE)
    {
        simulation_entity_update(entity_index, NONE, update_flags);
    }
}

void simulation_action_game_engine_player_force_update(short player_absolute_index, c_flags<long, unsigned __int64, 64> update_flags)
{
    long entity_index = game_engine_player_entity_index_from_player_absolute_index(player_absolute_index);
    if (entity_index != NONE)
    {
        simulation_entity_force_update(entity_index, NONE, update_flags);
    }
}

void simulation_action_game_engine_player_delete(short player_absolute_index)
{
    if (game_is_server() && game_is_distributed())
    {
        long simulation_object_glue_index = game_engine_globals_get_player_simulation_object_glue_index(player_absolute_index);
        if (simulation_object_glue_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:action: global player %d has no object_glue representation", player_absolute_index);
        }
        else
        {
            if (!game_is_playback())
            {
                long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
                if (entity_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:action: global player %d object_glue index 0x%8X not attached to entity", player_absolute_index, simulation_object_glue_index);
                }
                else
                {
                    simulation_entity_delete(entity_index, NONE, simulation_object_glue_index);
                }
            }
            simulation_object_glue_delete(simulation_object_glue_index);
        }
        game_engine_globals_set_player_simulation_object_glue_index(player_absolute_index, NONE);
    }
}

void simulation_action_object_create(long object_index)
{
    if (object_get_type(object_index) == _object_type_projectile)
    {
        projectile_datum * projectile = projectile_get_mutable(object_index);
        projectile->projectile.flags.set(_projectile_created_by_simulation_action_bit, true);
    }

    if (game_is_server() && game_is_distributed())
    {
        long entity_object_indices[4];
        long entity_count = 0;
        e_simulation_entity_type entity_types[4];
        simulation_action_object_create_build_entity_types(object_index, NONE, NUMBEROF(entity_object_indices), &entity_count, entity_types, entity_object_indices);
        assert_tag_debug_untracked_jul_11_2011(1157, entity_count<=NUMBEROF(entity_object_indices));
        if (entity_count > 0)
        {
            for (long creation_index = 0; creation_index < entity_count; creation_index++)
            {
                long entity_object_index = entity_object_indices[creation_index];
                long simulation_object_glue_index = NONE;
                assert_tag_debug_untracked_jul_11_2011(1168, entity_object_index != NONE);
                assert_tag_debug_untracked_jul_11_2011(1169, object_get(entity_object_index)->object.simulation_object_glue_index == NONE);
                simulation_object_glue_index = simulation_object_glue_create();
                object_attach_simulation_object_glue(entity_object_index, simulation_object_glue_index);
                simulation_object_glue_set_object_index(simulation_object_glue_index, true, entity_object_index);
                if (!game_is_playback())
                {
                    long entity_index = simulation_entity_create(entity_types[creation_index], entity_object_indices[creation_index], simulation_object_glue_index);
                    if (entity_index == NONE)
                    {
                        generate_event(_event_error, "networking:simulation:action: object entity creation failed! 0x%8X/%d", entity_object_indices[creation_index], entity_types[creation_index]);
                    }
                    else
                    {
                        c_simulation_entity_database * entity_database = simulation_get_world()->get_entity_database();
                        object_datum const * object = object_get(entity_object_index);
                        object_header_datum const * object_header = object_header_get(entity_object_index);
                        s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                        assert_tag_debug_untracked_jul_11_2011(1193, !TEST_BIT(object_header->flags, _object_header_being_deleted_bit));
                        assert_tag_debug_untracked_jul_11_2011(1196, entity->simulation_object_glue_index != NONE);
                        generate_event(_event_status, "networking:simulation:objects: %s '%s' index 0x%08X created entity type %d/%s index 0x%8X",
                            object_type_get_name(object->object.m_object_identifier.get_type()),
                            tag_name_strip_path(tag_get_name(object->object.definition_index)),
                            entity_object_index,
                            entity_types[creation_index],
                            simulation_entity_type_get_name(entity_types[creation_index]),
                            entity_index);
                        entity_database->entity_capture_creation_data(entity_index);
                    }
                }
            }
        }
        {
            c_simulation_object_update_flags update_flags(object_index, _simulation_object_update_parent_state_bit);
            c_dirty_simulation_flags_object_functor dirty_flags_functor(update_flags);
            object_functor_apply_recursive(dirty_flags_functor, object_index);
        }
    }
}

void simulation_action_object_recapture_creation_data(long object_index)
{
    if (game_is_server() && game_is_distributed() && simulation_object_is_attached_to_distributed_networking(object_index))
    {
        object_datum const * object = object_get(object_index);
        long entity_index = simulation_object_glue_get_simulation_entity_index(object->object.simulation_object_glue_index);
        if (entity_index != NONE)
        {
            c_simulation_entity_database * entity_database = simulation_get_world()->get_entity_database();
            s_simulation_entity const * entity = entity_database->entity_get(entity_index);
            if (!entity->flags.test(_simulation_entity_flag_1))
            {
                entity_database->entity_capture_creation_data(entity_index);
                long child_object_index = object->object.first_child_object_index;
                while (child_object_index != NONE)
                {
                    object_datum const * child_object = object_get(child_object_index);
                    if (child_object->object.flags.test(_object_created_with_parent_bit))
                    {
                        simulation_action_object_recapture_creation_data(child_object_index);
                    }
                    child_object_index = child_object->object.next_object_index;
                }
            }
            else
            {
                generate_event(_event_warning, "networking:simulation: recapture creation data on object 0x%x cannot execute because creation is already in-flight to clients.  Should be harmless as long as update bits are set appropriately.");
            }
        }
    }
}

void simulation_action_object_create_build_entity_types(long object_index, long parent_object_index, long maximum_entity_count, long * out_entity_count, e_simulation_entity_type * out_entity_types, long * out_entity_object_indices)
{
    object_datum const * object = object_get(object_index);
    object_header_datum const * object_header = object_header_get(object_index);
    if (!TEST_BIT(object_header->flags, _object_header_being_deleted_bit) && object->object.simulation_object_glue_index == NONE)
    {
        bool is_garbage = object->object.recycling_flags.test(_object_recycling_candidate_bit);
        e_simulation_entity_type entity_type = simulation_entity_type_from_object_creation(object->object.definition_index, parent_object_index, is_garbage);
        if (entity_type != NONE && *out_entity_count < maximum_entity_count)
        {
            assert_tag_debug_untracked_jul_11_2011(1304, VALID_INDEX(*out_entity_count, maximum_entity_count));
            out_entity_types[*out_entity_count] = entity_type;
            out_entity_object_indices[*out_entity_count] = object_index;
            (*out_entity_count)++;
            long child_object_index = object->object.first_child_object_index;
            while (child_object_index != NONE)
            {
                object_datum const * child_object = object_get(child_object_index);
                if (child_object->object.flags.test(_object_created_with_parent_bit))
                {
                    simulation_action_object_create_build_entity_types(child_object_index, object_index, maximum_entity_count, out_entity_count, out_entity_types, out_entity_object_indices);
                }
                child_object_index = child_object->object.next_object_index;
            }
        }
    }
}

void c_simulation_object_update_flags::set_flag(long object_index, e_simulation_object_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(object_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1345, simulation_entity_type_is_object(get_simulation_entity_type(object_index)));
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long biped_index, e_simulation_biped_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(biped_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1356, get_simulation_entity_type(biped_index) == _simulation_entity_type_biped);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long item_index, e_simulation_item_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(item_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1369, get_simulation_entity_type(item_index) == _simulation_entity_type_item || get_simulation_entity_type(item_index) == _simulation_entity_type_weapon);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long projectile_index, e_simulation_projectile_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(projectile_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1380, get_simulation_entity_type(projectile_index) == _simulation_entity_type_projectile);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long weapon_index, e_simulation_weapon_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(weapon_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1391, get_simulation_entity_type(weapon_index) == _simulation_entity_type_weapon);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long generic_index, e_simulation_generic_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(generic_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1403, get_simulation_entity_type(generic_index) == _simulation_entity_type_generic || get_simulation_entity_type(generic_index) == _simulation_entity_type_generic_garbage);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long device_index, e_simulation_device_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(device_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1414, get_simulation_entity_type(device_index) == _simulation_entity_type_device);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long breakable_surface_group_index, e_simulation_breakable_surface_group_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(breakable_surface_group_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1425, get_simulation_entity_type(breakable_surface_group_index) == _simulation_entity_type_breakable_surface_group);
    }
    m_flags.set(update_flag, true);
}

void c_simulation_object_update_flags::set_flag(long vehicle_index, e_simulation_vehicle_update_flag update_flag)
{
    if (simulation_object_is_attached_to_distributed_networking(vehicle_index))
    {
        assert_tag_debug_untracked_jul_11_2011(1436, get_simulation_entity_type(vehicle_index) == _simulation_entity_type_vehicle);
    }
    m_flags.set(update_flag, true);
}

e_simulation_entity_type c_simulation_object_update_flags::get_simulation_entity_type(long object_index)
{
    object_datum const * object = object_get(object_index);
    bool is_garbage = object->object.recycling_flags.test(_object_recycling_candidate_bit);
    e_simulation_entity_type entity_type = simulation_entity_type_from_object_creation(object->object.definition_index, object->object.parent_object_index, is_garbage);
    if (entity_type == k_simulation_entity_type_none)
    {
        switch (object->object.m_object_identifier.get_type())
        {
        case _object_type_weapon:
            {
                item_datum const * item = item_get(object_index);
                assert_tag_debug_untracked_jul_11_2011(1457, item);
                if (item && !item->item.in_unit_inventory)
                {
                    entity_type = _simulation_entity_type_weapon;
                }
            }
            break;
        }
    }
    return entity_type;
}

void simulation_action_object_update(long object_index, c_simulation_object_update_flags update_flags)
{
    if (update_flags.m_flags.test(_simulation_object_update_multiplayer_properties_bit))
    {
        bool force_update = false;
        simulation_action_object_update_multiplayer_properties(object_index, force_update);
        update_flags.m_flags.set(_simulation_object_update_multiplayer_properties_bit, false);
    }
    simulation_action_object_update_internal(object_index, update_flags);
}

void simulation_action_object_update_internal(long object_index, c_simulation_object_update_flags update_flags)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        object_datum const * object = object_get(object_index);
        if (simulation_object_is_attached_to_distributed_networking(object_index))
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(object->object.simulation_object_glue_index);
            if (entity_index != NONE)
            {
                simulation_entity_update(entity_index, object_index, update_flags.m_flags);
            }
        }
    }
}

void simulation_action_object_force_update(long object_index, c_simulation_object_update_flags update_flags)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        object_datum const * object = object_get(object_index);
        if (simulation_object_is_attached_to_distributed_networking(object_index))
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(object->object.simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_error, "networking:simulation:action: failed to get entity index for object_glue 0x%8X (object %s)", object->object.simulation_object_glue_index, object_describe(object_index));
            }
            else
            {
                simulation_entity_force_update(entity_index, object_index, update_flags.m_flags);
            }
        }
    }
}

void simulation_action_object_delete(long object_index)
{
    if (game_is_server() && game_is_distributed())
    {
        object_datum const * object = object_get(object_index);
        if (object->object.simulation_object_glue_index != NONE)
        {
            if (!game_is_playback())
            {
                long entity_index = simulation_object_glue_get_simulation_entity_index(object->object.simulation_object_glue_index);
                if (entity_index == NONE)
                {
                    generate_event(_event_warning, "networking:simulation:action: object 0x%8X object_glue index 0x%8X not attached to entity (can't delete entity)", object_index, object->object.simulation_object_glue_index);
                }
                else
                {
                    simulation_entity_delete(entity_index, object_index, object->object.simulation_object_glue_index);
                }
            }
            simulation_object_glue_delete(object->object.simulation_object_glue_index);
            object_detach_simulation_object_glue(object_index, object->object.simulation_object_glue_index);
            {
                c_simulation_object_update_flags update_flags(object_index, _simulation_object_update_parent_state_bit);
                c_dirty_simulation_flags_object_functor dirty_flags_functor(update_flags);
                object_functor_apply_recursive(dirty_flags_functor, object_index);
            }
        }
    }
}

void simulation_action_object_update_multiplayer_properties(long object_index, bool force_update)
{
    bool properties_updated = false;
    if (force_update)
    {
        properties_updated = true;
    }
    else
    {
        object_multiplayer_properties_updated_for_networking(object_index, &properties_updated);
    }
    if (properties_updated)
    {
        simulation_action_object_update_internal(object_index, _simulation_object_update_multiplayer_properties_bit);
        if (object_get_type(object_index) == _object_type_weapon)
        {
            simulation_action_held_weapon_state_update(object_index);
        }
    }
}

void simulation_action_actor_create(long unit_index)
{
    if (game_is_server() && game_is_distributed())
    {
        unit_datum * unit = unit_get_mutable(unit_index);
        assert_tag_debug_untracked_jul_11_2011(1634, unit->object.simulation_object_glue_index==NONE);
        simulation_action_object_create(unit_index);
        c_simulation_world * active_world = simulation_get_world();
        assert_tag_debug_untracked_jul_11_2011(1642, unit->unit.simulation_actor_index==NONE);
        unit->unit.simulation_actor_index = active_world->create_actor(NONE, unit_index);
        unit_set_actively_controlled(unit_index, true);
        simulation_action_object_update(unit_index, _simulation_biped_update_control_bit);
    }
}

void simulation_action_actor_died(long unit_index)
{
    if (game_is_distributed())
    {
        unit_datum * unit = unit_get_mutable(unit_index);
        if (unit->unit.simulation_actor_index != NONE)
        {
            c_simulation_world * world = simulation_get_world();
            world->delete_actor(unit->unit.simulation_actor_index);
            unit->unit.simulation_actor_index = NONE;
            unit_set_actively_controlled(unit_index, false);
            simulation_action_object_update(unit_index, _simulation_biped_update_control_bit);
        }
    }
}

void simulation_action_breakable_surfaces_create(void)
{
    if (game_is_server() && game_is_distributed())
    {
        for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
            structure_bsp_index != NONE;
            structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
        {
            long group_count = breakable_surface_get_group_count(structure_bsp_index);
            for (long group_index = 0; group_index < group_count; group_index++)
            {
                long simulation_object_glue_index = NONE;
                c_breakable_surface_group_handle group_handle;
                assert_tag_debug_untracked_jul_11_2011(1696, breakable_surface_group_get_simulation_object_glue_index(structure_bsp_index, group_index)==NONE);
                simulation_object_glue_index = simulation_object_glue_create();
                breakable_surface_group_set_simulation_object_glue_index(structure_bsp_index, group_index, simulation_object_glue_index);
                group_handle.set(structure_bsp_index, group_index);
                simulation_object_glue_set_object_index(simulation_object_glue_index, false, group_handle.get_raw_handle());
                if (game_is_distributed() && !game_is_playback())
                {
                    long entity_index = simulation_entity_create(_simulation_entity_type_breakable_surface_group, group_handle.get_raw_handle(), simulation_object_glue_index);
                    if (entity_index != NONE)
                    {
                        c_simulation_world * world = simulation_get_world();
                        c_simulation_entity_database * entity_database = world->get_entity_database();
                        s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                        assert_tag_debug_untracked_jul_11_2011(1718, entity->simulation_object_glue_index != NONE);
                        entity_database->entity_capture_creation_data(entity_index);
                    }
                }
            }
        }
    }
}

void simulation_action_breakable_surface_update(long structure_bsp_index, long group_index)
{
    c_breakable_surface_group_handle group_handle;
    group_handle.set(structure_bsp_index, group_index);
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long simulation_object_glue_index = breakable_surface_group_get_simulation_object_glue_index(group_handle.get_bsp_index(), group_handle.get_group_index());
        if (simulation_object_glue_index == NONE)
        {
            generate_event(_event_error, "networking:simulation:action: breakable surface group 0x%08x not attached to object_glue", group_handle.get_group_index());
        }
        else
        {
            long entity_index = simulation_object_glue_get_simulation_entity_index(simulation_object_glue_index);
            if (entity_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action: breakable surface group 0x%08x invalid entity index", group_handle.get_group_index());
            }
            else
            {
                c_flags<long, unsigned __int64, 64> update_flags;
                update_flags.set(_simulation_breakable_surface_group_update_surfaces_bit, true);
                simulation_entity_update(entity_index, group_handle.get_raw_handle(), update_flags);
            }
        }
    }
}

void simulation_action_breakable_surfaces_delete(void)
{
}

void simulation_action_incident(s_incident_networked const * incident, long * player_indices, long player_count)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        s_simulation_event_incident_data event_data;
        long reference_object_indices[2] = { incident->metadata.cause_object_index, incident->metadata.effect_object_index };
        event_data.incident = *incident;
        event_data.incident.metadata.cause_object_index = 0;
        event_data.incident.metadata.effect_object_index = 0;
        if (event_data.incident.metadata.cause_player_index != NONE)
        {
            event_data.incident.metadata.cause_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(event_data.incident.metadata.cause_player_index);
        }
        if (event_data.incident.metadata.effect_player_index != NONE)
        {
            event_data.incident.metadata.effect_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(event_data.incident.metadata.effect_player_index);
        }
        if (player_count > 0)
        {
            simulation_event_generate_for_client_player_list(_simulation_event_type_incident, NUMBEROF(reference_object_indices), reference_object_indices, player_indices, player_count, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_held_weapon_state_update(long weapon_index)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
        long owner_unit_inventory_index = weapon_get_owner_unit_inventory_index(weapon_index);
        if (owner_unit_index != NONE && VALID_INDEX(owner_unit_inventory_index, k_maximum_weapons_per_unit))
        {
            unit_datum const * owner_unit = unit_get(owner_unit_index);
            if (owner_unit->object.m_object_identifier.get_type() == _object_type_biped)
            {
                unit_inventory_weapon_simulation_update(owner_unit_index, owner_unit_inventory_index);
            }
        }
    }
}

bool construct_weapon_fire_event_data(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count, s_weapon_fire_event_sending_data * sending_data)
{
    bool success = false;
    s_simulation_weapon_fire_event_data * event_data = &sending_data->event_data;
    memset(event_data, 0, sizeof(*event_data));
    if (game_is_distributed() && !game_is_playback())
    {
        weapon_datum const * weapon = weapon_get(weapon_index);
        long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
        long owner_unit_inventory_index = weapon_get_owner_unit_inventory_index(weapon_index);
        long reference_object_index = NONE;
        long gunner_unit_index = NONE;
        event_data->valid = true;
        if (owner_unit_index != NONE && VALID_INDEX(owner_unit_inventory_index, k_maximum_weapons_per_unit))
        {
            reference_object_index = owner_unit_index;
            gunner_unit_index = unit_get_ultimate_weapon_control_unit_index(owner_unit_index);
        }
        else if (owner_unit_index == NONE && owner_unit_inventory_index == NONE)
        {
            reference_object_index = weapon_index;
            generate_event(_event_warning, "networking:simulation:weapons: constructing a weapon fire event without a unit (weapon 0x%8X). This is possible if unit died earlier this tick.", weapon_index);
        }
        else
        {
            generate_event(_event_error, "networking:simulation:weapons: construct_weapon_fire_event_data failed because we have an owner unit, but we're not in his inventory (weapon 0x%8X).", weapon_index);
        }

        if (reference_object_index != NONE)
        {
            long predictive_query_index = reference_object_index;
            long exclude_player_index = NONE;
            if (object_get_type(reference_object_index) == _object_type_vehicle)
            {
                unit_datum const * unit = unit_get(reference_object_index);
                long weapon_control_unit_index = unit->unit.weapon_control_unit_index;
                long controlling_player_index = NONE;
                if (weapon_control_unit_index != NONE)
                {
                    controlling_player_index = unit_get(weapon_control_unit_index)->unit.player_index;
                }
                if (controlling_player_index == NONE)
                {
                    predictive_query_index = vehicle_get_ultimate_parent(reference_object_index);
                }
            }

            if (predictive_query_index != NONE && simulation_query_predictive_event(predictive_query_index, _simulation_query_control_weapon, &exclude_player_index))
            {
                event_data->unit_inventory_index = owner_unit_inventory_index;
                event_data->weapon_definition_index = weapon->definition_index;
                event_data->barrel_index = barrel_index;
                event_data->barrel_should_recover = barrel_should_recover;
                event_data->projectile_error = projectile_error;
                event_data->unit_zoom_level = unit_zoom_level;
                event_data->random_seed = random_seed;
                assert_tag_debug_untracked_jul_11_2011(1964, event_data->random_seed < MAX_COUNT_WITH_BITS(k_weapon_fire_random_seed_bits));
                if (event_data->projectile_error < 0.0f || event_data->projectile_error > 1.0f)
                {
                    generate_event(_event_error, "networking:simulation: weapon-fire forced to clamp barrel error from %f to the [0.0f, 1.0f] range.\r\nThis will make predicted bullets inaccurate!  Did someone put an unusual error angle on %s?", event_data->projectile_error, tag_get_name(event_data->weapon_definition_index));
                    event_data->projectile_error = PIN(event_data->projectile_error, 0.0f, 1.0f);
                }
                event_data->predicted_aim_assist.target.reset();
                event_data->predicted_aim_assist.primary_autoaim_level = 0.0f;
                event_data->predicted_aim_assist.secondary_autoaim_level = 0.0f;
                event_data->aiming_vector = *global_forward3d;
                if (gunner_unit_index != NONE)
                {
                    unit_datum const * unit = unit_get(gunner_unit_index);
                    s_aim_assist_targeting_result aim_assist = *unit->unit.aim_assist_targeting_result.get_const();
                    unit_get_aiming_vector(gunner_unit_index, &event_data->aiming_vector);
                    simulation_game_build_predicted_aim_assist(&aim_assist, &event_data->predicted_aim_assist);
                }
                event_data->aiming_vector_valid = true;
                event_data->predicted_projectile_fire_data_count = 0;
                event_data->predicted_impact_target_count = 0;
                for (long predicted_result_index = 0; predicted_result_index < projectile_result_count; predicted_result_index++)
                {
                    s_simulation_action_projectile_fire_result const * current_projectile_fire_result = &projectile_results[predicted_result_index];
                    s_simulation_projectile_fire_predicted_data * predicted_projectile_fire_data = &event_data->predicted_projectile_fire_data[event_data->predicted_projectile_fire_data_count];
                    assert_tag_debug_untracked_jul_11_2011(2002, predicted_result_index <= NUMBEROF(event_data->predicted_projectile_fire_data));
                    assert_tag_debug_untracked_jul_11_2011(2003, current_projectile_fire_result->valid);
                    if (current_projectile_fire_result->impact_data_valid)
                    {
                        long impact_entity_index = NONE;
                        assert_tag_debug_untracked_jul_11_2011(2008, current_projectile_fire_result->impact_object_index != NONE);
                        assert_tag_debug_untracked_jul_11_2011(2009, current_projectile_fire_result->impact_node_index != NONE);
                        assert_tag_debug_untracked_jul_11_2011(2010, current_projectile_fire_result->projectile_creation_id != NONE);
                        if (game_is_authoritative())
                        {
                            impact_entity_index = simulation_object_get_authoritative_entity(current_projectile_fire_result->impact_object_index);
                        }
                        else
                        {
                            impact_entity_index = simulation_object_get_predictive_entity(current_projectile_fire_result->impact_object_index);
                        }
                        if (impact_entity_index == NONE)
                        {
                            object_datum const * object = object_get(current_projectile_fire_result->impact_object_index);
                            if (object->object.simulation_object_glue_index != NONE)
                            {
                                generate_event(_event_error, "networking:simulation:action: weapon fire hit object %s with object_glue 0x%8X but no entity is attached?", object_describe(current_projectile_fire_result->impact_object_index), object->object.simulation_object_glue_index);
                            }
                        }
                        else
                        {
                            long impact_target_index = NONE;
                            for (long target_index = 0; target_index < event_data->predicted_impact_target_count; target_index++)
                            {
                                if (event_data->predicted_impact_targets[target_index].impact_entity_index == impact_entity_index)
                                {
                                    impact_target_index = target_index;
                                    break;
                                }
                            }
                            if (impact_target_index == NONE)
                            {
                                assert_tag_debug_untracked_jul_11_2011(2054, event_data->predicted_impact_target_count < NUMBEROF(event_data->predicted_impact_targets));
                                event_data->predicted_impact_targets[event_data->predicted_impact_target_count].impact_entity_index = impact_entity_index;
                                event_data->predicted_impact_targets[event_data->predicted_impact_target_count].impact_encoding_type = simulation_get_node_space_encoding_type(current_projectile_fire_result->impact_object_index);
                                impact_target_index = event_data->predicted_impact_target_count;
                                event_data->predicted_impact_target_count++;
                            }
                            predicted_projectile_fire_data->impact_data_valid = true;
                            predicted_projectile_fire_data->target_index = impact_target_index;
                            predicted_projectile_fire_data->impact_node_index = current_projectile_fire_result->impact_node_index;
                            predicted_projectile_fire_data->impact_position = current_projectile_fire_result->impact_position;
                        }
                    }

                    if (current_projectile_fire_result->conical_data_valid)
                    {
                        predicted_projectile_fire_data->conical_random_seed = current_projectile_fire_result->conical_random_seed;
                        predicted_projectile_fire_data->conical_data_valid = true;
                    }

                    if (current_projectile_fire_result->valid)
                    {
                        if (predicted_result_index == 0)
                        {
                            event_data->first_projectile_validation.firing_position = current_projectile_fire_result->first_projectile_validation.firing_position;
                            event_data->first_projectile_validation.firing_direction = current_projectile_fire_result->first_projectile_validation.firing_direction;
                            event_data->first_projectile_validation.aiming_vector = current_projectile_fire_result->first_projectile_validation.aiming_vector;
                            event_data->first_projectile_validation.aim_assisted = current_projectile_fire_result->first_projectile_validation.aim_assisted;
                            event_data->first_projectile_validation.projectile_direction = current_projectile_fire_result->first_projectile_validation.projectile_direction;
                        }
                        predicted_projectile_fire_data->projectile_creation_id = current_projectile_fire_result->projectile_creation_id;
                        event_data->predicted_projectile_fire_data_count++;
                    }
                }

                if (weapon_can_track(weapon_index))
                {
                    c_target_tracking_system const * target_tracking = weapon->weapon.target_tracking.get_const();
                    if (target_tracking->is_locked() && !target_tracking->get_target()->setup(&event_data->tracked_target))
                    {
                        generate_event(_event_error, "networking:simulation:action: weapon fire event with a lock on object (%s) that has no simulation entity!", target_tracking->get_target()->object_describe());
                    }
                }

                success = true;
                sending_data->reference_object_index = reference_object_index;
                sending_data->exclude_player_index = exclude_player_index;
                generate_event(_event_verbose, "networking:simulation:weapon: weapon-fire generate %s %s 0x%08X player 0x%08X p-autoaim %.2f s-autoaim %.2f at entity 0x%08X",
                    game_is_predicted() ? "predicted" : "authority",
                    tag_name_strip_path(tag_get_name(weapon->definition_index)),
                    reference_object_index,
                    exclude_player_index,
                    event_data->predicted_aim_assist.primary_autoaim_level,
                    event_data->predicted_aim_assist.secondary_autoaim_level,
                    event_data->predicted_aim_assist.target.is_object() ? event_data->predicted_aim_assist.target.get_entity_index() : event_data->predicted_aim_assist.target.get_laser_designation());
            }
        }
    }
    return success;
}

void simulation_request_weapon_fire(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count)
{
    s_weapon_fire_event_sending_data sending_data;
    assert_tag_debug_untracked_jul_11_2011(2147, projectile_results);
    assert_tag_debug_untracked_jul_11_2011(2148, game_is_predicted());
    bool event_valid = construct_weapon_fire_event_data(weapon_index, barrel_index, barrel_should_recover, random_seed, projectile_error, unit_zoom_level, projectile_results, projectile_result_count, &sending_data);
    if (event_valid)
    {
        sending_data.event_data.generated_from_host_live_fire = false;
        simulation_event_generate_for_authority(_simulation_event_type_request_weapon_fire, 1, &sending_data.reference_object_index, sizeof(sending_data.event_data), &sending_data.event_data);
    }
}

void simulation_action_weapon_fire(long weapon_index, long barrel_index, bool barrel_should_recover, unsigned long random_seed, float projectile_error, short unit_zoom_level, s_simulation_action_projectile_fire_result const * projectile_results, long projectile_result_count, bool insert_in_simulation_queue)
{
    s_weapon_fire_event_sending_data sending_data;
    assert_tag_debug_untracked_jul_11_2011(2189, projectile_results);
    assert_tag_debug_untracked_jul_11_2011(2190, game_is_authoritative());
    bool event_valid = construct_weapon_fire_event_data(weapon_index, barrel_index, barrel_should_recover, random_seed, projectile_error, unit_zoom_level, projectile_results, projectile_result_count, &sending_data);
    if (event_valid)
    {
        sending_data.event_data.generated_from_host_live_fire = insert_in_simulation_queue;
        if (insert_in_simulation_queue)
        {
            simulation_event_generate_for_simulation_queue(_simulation_event_type_action_weapon_fire, 1, &sending_data.reference_object_index, sizeof(sending_data.event_data), &sending_data.event_data);
        }
        else
        {
            simulation_event_generate_for_clients(_simulation_event_type_action_weapon_fire, 1, &sending_data.reference_object_index, sending_data.exclude_player_index, sizeof(sending_data.event_data), &sending_data.event_data);
        }
    }
}

void simulation_action_weapon_effect(long weapon_index, real_point3d const * position, long effect_type)
{
    assert_tag_debug_untracked_jul_11_2011(2238, weapon_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(2239, position);
    assert_tag_debug_untracked_jul_11_2011(2240, VALID_INDEX(effect_type, k_simulation_weapon_effect_type_count));
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        weapon_datum const * weapon = weapon_get(weapon_index);
        if (weapon->object.simulation_object_glue_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:weapon: attempting to create weapon-effect event with a weapon that has no entity backing 0x%08X (%s)", weapon_index, object_describe(weapon_index));
        }
        else
        {
            s_simulation_weapon_effect_event_data event_data = { 0 };
            event_data.position = *position;
            event_data.effect_type = effect_type;
            simulation_event_generate_for_clients(_simulation_event_type_weapon_effect, 0, NULL, NONE, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_damage_aftermath(long object_index, s_damage_aftermath_result_data const * result_data)
{
    if (should_send_damage_aftermath_event(object_index, result_data))
    {
        s_simulation_damage_aftermath_event_data event_data;
        long reference_object_indices[2];
        build_damage_aftermath_event_data(object_index, result_data, &event_data, reference_object_indices);
        simulation_event_generate_for_clients(_simulation_event_type_damage_aftermath, NUMBEROF(reference_object_indices), reference_object_indices, NONE, sizeof(event_data), &event_data);
    }
}

bool should_send_damage_aftermath_event(long object_index, s_damage_aftermath_result_data const * result_data)
{
    return game_is_distributed()
        && game_is_server()
        && !game_is_playback()
        && simulation_object_get_authoritative_entity(object_index) != NONE
        && damage_aftermath_is_important(object_index, result_data);
}

bool damage_aftermath_is_important(long object_index, s_damage_aftermath_result_data const * result_data)
{
    object_datum const * object = object_get(object_index);
    s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_damage_effect_definition const * damage_effect_definition = static_cast<s_damage_effect_definition const *>(tag_get(DAMAGE_EFFECT_DEFINITION_TAG, result_data->damage_definition_index));
    e_object_type object_type = object_get_type(object_index);
    long target_player_index = NONE;
    bool damage_important = false;
    if (TEST_BIT(_object_type_mask_unit, object_type))
    {
        unit_datum const * unit = reinterpret_cast<unit_datum const *>(object);
        target_player_index = unit->unit.player_index;
    }
    float highest_acceleration_scale = real_max(object_definition->acceleration_scale, real_max(object_definition->acceleration_scale_horizontal, object_definition->acceleration_scale_vertical));
    if (!TEST_BIT(_object_type_mask_unit, object_type) && !TEST_BIT(_object_type_mask_crate, object_type))
    {
        // only units and crates send damage aftermath events
    }
    else
    {
        if (highest_acceleration_scale * damage_effect_definition->instantaneous_acceleration > k_real_epsilon && !TEST_BIT(result_data->flags, _damage_aftermath_outside_area_of_effect_damage_range_bit))
        {
            damage_important = true;
        }
        else if (TEST_BIT(_object_type_mask_unit, object_type)
            && (!object->object.damage_flags.test(_object_dead_bit) || TEST_BIT(result_data->flags, _damage_aftermath_body_depleted_bit))
            && (result_data->body_damage > 0.0f || result_data->shield_damage > 0.0f))
        {
            damage_important = true;
        }
        else if (target_player_index != NONE
            && result_data->damage_owner.owner_player_index != NONE
            && result_data->damage_owner.owner_player_index != target_player_index
            && result_data->scale > 0.0f)
        {
            damage_important = true;
        }
    }
    return damage_important;
}

void build_damage_aftermath_event_data(long object_index, s_damage_aftermath_result_data const * result_data, s_simulation_damage_aftermath_event_data * event_data, long reference_object_indices[])
{
    long entity_index = simulation_object_get_authoritative_entity(object_index);
    if (entity_index != NONE)
    {
        reference_object_indices[0] = object_index;
        if (result_data->damage_owner.owner_object_index != NONE
            && object_try_and_get_and_verify_type(result_data->damage_owner.owner_object_index, NONE))
        {
            reference_object_indices[1] = result_data->damage_owner.owner_object_index;
        }
        else
        {
            reference_object_indices[1] = NONE;
        }

        memset(event_data, 0, sizeof(*event_data));
        event_data->damage_definition_index = result_data->damage_definition_index;
        event_data->damage_owner_player_absolute_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(result_data->damage_owner.owner_player_index));
        event_data->direction = result_data->direction;
        if (normalize3d(&event_data->direction) > k_real_epsilon)
        {
            // the direction is usable as is
        }
        else
        {
            event_data->direction = *global_up3d;
            generate_event(_event_error, "networking:simulation: event damage_aftermath has bad direction vector - who generated this nonsense?");
        }

        if (result_data->epicenter_valid)
        {
            real_point3d object_position;
            event_data->epicenter_valid = true;
            object_get_origin_interpolated(object_index, &object_position);
            vector_from_points3d(&object_position, &result_data->epicenter, &event_data->epicenter_direction);
            event_data->epicenter_magnitude = normalize3d(&event_data->epicenter_direction);
            if (!realcmp(event_data->epicenter_magnitude, 0.0f))
            {
                if (event_data->epicenter_magnitude < k_damage_aftermath_epicenter_magnitude_minimum || event_data->epicenter_magnitude > k_damage_aftermath_epicenter_magnitude_maximum)
                {
                    generate_event(_event_warning, "networking:simulation: simulation_action_damage_aftermath():epicenter magnitude (%f) out of expected range (%f to %f)", event_data->epicenter_magnitude, k_damage_aftermath_epicenter_magnitude_minimum, k_damage_aftermath_epicenter_magnitude_maximum);
                }
                event_data->epicenter_magnitude = PIN(event_data->epicenter_magnitude, k_damage_aftermath_epicenter_magnitude_minimum, k_damage_aftermath_epicenter_magnitude_maximum);
            }
            else
            {
                generate_event(_event_error, "Epicenter represents invalid vector despite a physics impulse occurring on the authority.  What's up?");
                event_data->epicenter_valid = false;
            }
        }

        if (result_data->scale < k_damage_aftermath_scale_minimum || result_data->scale > k_damage_aftermath_scale_maximum)
        {
            generate_event(_event_warning, "networking:simulation: simulation_action_damage_aftermath():scale (%f) out of expected range (%f to %f)", result_data->scale, k_damage_aftermath_scale_minimum, k_damage_aftermath_scale_maximum);
        }
        event_data->scale = PIN(result_data->scale, k_damage_aftermath_scale_minimum, k_damage_aftermath_scale_maximum);

        if (result_data->shake_scale < k_damage_aftermath_scale_minimum || result_data->shake_scale > k_damage_aftermath_scale_maximum)
        {
            generate_event(_event_warning, "networking:simulation: simulation_action_damage_aftermath():shake scale (%f) out of expected range (%f to %f)", result_data->shake_scale, k_damage_aftermath_scale_minimum, k_damage_aftermath_scale_maximum);
        }
        event_data->shake_scale = PIN(result_data->shake_scale, k_damage_aftermath_scale_minimum, k_damage_aftermath_scale_maximum);

        event_data->result_flags = result_data->flags;
        event_data->ping_type = result_data->ping_type;

        if (result_data->body_damage < k_damage_aftermath_body_damage_minimum || result_data->body_damage > k_damage_aftermath_body_damage_maximum)
        {
            generate_event(_event_warning, "networking:simulation: simulation_action_damage_aftermath(): body damage (%f) out of expected range (%f to %f)", result_data->body_damage, k_damage_aftermath_body_damage_minimum, k_damage_aftermath_body_damage_maximum);
        }
        event_data->body_damage = PIN(result_data->body_damage, k_damage_aftermath_body_damage_minimum, k_damage_aftermath_body_damage_maximum);

        if (result_data->shield_damage < k_damage_aftermath_shield_damage_minimum || result_data->shield_damage > k_damage_aftermath_shield_damage_maximum)
        {
            generate_event(_event_warning, "networking:simulation: simulation_action_damage_aftermath(): shield damage (%f) out of expected range (%f to %f)", result_data->shield_damage, k_damage_aftermath_shield_damage_minimum, k_damage_aftermath_shield_damage_maximum);
        }
        event_data->shield_damage = PIN(result_data->shield_damage, k_damage_aftermath_shield_damage_minimum, k_damage_aftermath_shield_damage_maximum);

        event_data->body_part = static_cast<short>(result_data->body_part);
        event_data->node_index = result_data->node_index;
        event_data->damage_reporting_info = result_data->damage_reporting_info;
        event_data->special_death_type = result_data->special_death_type;
    }
}

void simulation_action_damage_aftermath_exclusive_list(long object_index, s_damage_aftermath_result_data const * result_data, long const * player_indices, long player_count)
{
    if (should_send_damage_aftermath_event(object_index, result_data))
    {
        s_simulation_damage_aftermath_event_data event_data;
        long reference_object_indices[2];
        build_damage_aftermath_event_data(object_index, result_data, &event_data, reference_object_indices);
        simulation_event_generate_for_client_player_list(_simulation_event_type_damage_aftermath, NUMBEROF(reference_object_indices), reference_object_indices, player_indices, player_count, sizeof(event_data), &event_data);
    }
}

void simulation_action_damage_section_response(long object_index, long damage_section_index, long response_index, e_damage_section_response_type response_type)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long entity_index = simulation_object_get_authoritative_entity(object_index);
        if (entity_index != NONE)
        {
            s_simulation_damage_section_response_event_data event_data = { 0 };
            long reference_object_index = object_index;
            event_data.damage_section_index = damage_section_index;
            event_data.response_index = response_index;
            event_data.response_type = response_type;
            simulation_event_generate_for_clients(_simulation_event_type_damage_section_response, 1, &reference_object_index, NONE, sizeof(event_data), &event_data);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:event: damage section on [%s] fired without an entity index", object_index == NONE ? "NONE" : object_describe(object_index));
        }
    }
}

void simulation_action_projectile_attached(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location)
{
    if (game_is_distributed() && game_is_authoritative() && !game_is_playback())
    {
        s_projectile_attached_event_sending_data sending_data;
        s_simulation_projectile_attached_event_data event_data;
        memset(&sending_data, 0, sizeof(sending_data));
        memset(&event_data, 0, sizeof(event_data));
        sending_data.event_data = &event_data;
        bool event_valid = construct_projectile_attached_event_data(projectile_index, parent_object_index, parent_node_index, position, location, &sending_data);
        if (event_valid)
        {
            simulation_event_generate_for_clients(_simulation_event_type_projectile_attached, NUMBEROF(sending_data.reference_object_indices), sending_data.reference_object_indices, NONE, sizeof(event_data), sending_data.event_data);
        }
    }
}

bool construct_projectile_attached_event_data(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location, s_projectile_attached_event_sending_data * sending_data)
{
    bool success = false;
    projectile_datum const * projectile = projectile_get(projectile_index);
    s_simulation_projectile_attached_event_data * event_data = sending_data->event_data;
    assert_tag_debug_untracked_jul_11_2011(2538, struct_is_zeroed(sending_data->event_data));
    if (projectile->object.simulation_object_glue_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2542, position);
        if (parent_object_index != NONE)
        {
            object_datum const * parent_object = object_get(parent_object_index);
            if (parent_object->object.simulation_object_glue_index == NONE
                && parent_object->object.parent_object_index != NONE
                && object_get_type(parent_object->object.parent_object_index) == _object_type_biped)
            {
                parent_object_index = parent_object->object.parent_object_index;
                parent_node_index = parent_object->object.parent_node_index;
            }
        }
        sending_data->reference_object_indices[0] = projectile_index;
        sending_data->reference_object_indices[1] = parent_object_index;
        event_data->parent_node_index = parent_node_index;
        event_data->attached_to_object = parent_object_index != NONE;
        if (event_data->attached_to_object)
        {
            real_matrix4x3 inverse_matrix;
            long parent_object_node_matrices_count = 0;
            real_matrix4x3 const * parent_object_node_matrices = object_get_node_matrices(parent_object_index, &parent_object_node_matrices_count);
            real_matrix4x3 const * parent_node_matrix = &parent_object_node_matrices[event_data->parent_node_index];
            assert_tag_debug_untracked_jul_11_2011(2575, VALID_INDEX(event_data->parent_node_index, parent_object_node_matrices_count));
            matrix4x3_inverse(parent_node_matrix, &inverse_matrix);
            matrix4x3_transform_point(&inverse_matrix, position, &event_data->position);
            event_data->position_encoding_type = _simulation_node_space_encoding_type_object;
        }
        else
        {
            event_data->position = *position;
        }
        if (location)
        {
            event_data->location = *location;
        }
        else
        {
            location_invalidate(&event_data->location);
        }
        success = true;
    }
    return success;
}

void simulation_request_projectile_attachment(long projectile_index, long parent_object_index, short parent_node_index, real_point3d const * position, s_location const * location, collision_result const * collision, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, bool detonation_timer_started, bool generated_from_impact)
{
    if (game_is_distributed() && game_is_predicted() && !game_is_playback())
    {
        s_projectile_attached_event_sending_data sending_data;
        s_simulation_request_projectile_attach_event_data event_data;
        memset(&sending_data, 0, sizeof(sending_data));
        memset(&event_data, 0, sizeof(event_data));
        sending_data.event_data = &event_data.attached_event_data;
        bool event_valid = construct_projectile_attached_event_data(projectile_index, parent_object_index, parent_node_index, position, location, &sending_data);
        if (event_valid)
        {
            build_projectile_object_impact_effect_event_from_collision(&event_data.object_impact_effect_event_data, detonation_timer_started, projectile_index, material_effect_scale, material_effect_error, impact_direction_normal, collision, generated_from_impact, parent_object_index);
            simulation_event_generate_for_authority(_simulation_event_type_request_projectile_attach, NUMBEROF(sending_data.reference_object_indices), sending_data.reference_object_indices, sizeof(event_data), &event_data);
        }
    }
}

void build_projectile_object_impact_effect_event_from_collision(s_simulation_projectile_object_impact_effect_event_data * event_data, bool detonation_timer_started, long projectile_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, collision_result const * collision, bool generated_from_impact, long parent_object_index)
{
    projectile_datum const * projectile = projectile_get(projectile_index);
    build_projectile_object_impact_effect_event(event_data, projectile->definition_index, material_effect_scale, material_effect_error, impact_direction_normal, &collision->point, &collision->plane.n, collision->global_material_type, collision_result_is_object(collision), collision->object_index, collision->node_index, detonation_timer_started, generated_from_impact);
}

void build_projectile_object_impact_effect_event(s_simulation_projectile_object_impact_effect_event_data * event_data, long projectile_definition_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, real_point3d const * collision_point, vector3d const * collision_plane_normal, c_global_material_type global_material_type, bool collided_with_object, long collision_object_index, long collision_node_index, bool detonation_timer_started, bool generated_from_impact)
{
    assert_tag_debug_untracked_jul_11_2011(2662, struct_is_zeroed(event_data));
    event_data->impact_effect_event_data.projectile_definition_index = projectile_definition_index;
    event_data->impact_effect_event_data.material_effect_scale = material_effect_scale;
    event_data->impact_effect_event_data.material_effect_error = material_effect_error;
    event_data->impact_effect_event_data.impact_direction_normal = *impact_direction_normal;
    event_data->impact_effect_event_data.collision_plane_normal = *collision_plane_normal;
    event_data->impact_effect_event_data.material_index = global_material_type.get_raw_material_index();
    event_data->impact_effect_event_data.generated_from_impact = generated_from_impact;
    event_data->collision_node_index = collision_node_index;
    event_data->detonation_timer_started = detonation_timer_started;
    event_data->position_encoding_type = simulation_get_node_space_encoding_type(collision_object_index);
    real_matrix4x3 inverse_node_matrix;
    long object_node_matrices_count = 0;
    real_matrix4x3 const * object_node_matrices = object_get_node_matrices(collision_object_index, &object_node_matrices_count);
    real_matrix4x3 const * collision_node_matrix = &object_node_matrices[collision_node_index];
    assert_tag_debug_untracked_jul_11_2011(2683, VALID_INDEX(collision_node_index, object_node_matrices_count));
    matrix4x3_inverse(collision_node_matrix, &inverse_node_matrix);
    matrix4x3_transform_point(&inverse_node_matrix, collision_point, &event_data->impact_effect_event_data.collision_point);
}

bool collision_result_is_object(collision_result const * collision)
{
    bool is_object = false;
    if (collision->type == _collision_result_object && collision->object_index != NONE)
    {
        object_datum const * object = object_get(collision->object_index);
        if (object->object.simulation_object_glue_index != NONE)
        {
            is_object = true;
        }
    }
    return is_object;
}

void simulation_action_projectile_impact_raw(long projectile_definition_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, real_point3d const * collision_point, vector3d const * collision_plane_normal, c_global_material_type global_material_type, bool collided_with_object, long collision_object_index, long collision_node_index, bool detonation_timer_started, bool generated_from_impact)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        if (collided_with_object && collision_object_index != NONE)
        {
            s_simulation_projectile_object_impact_effect_event_data event_data;
            memset(&event_data, 0, sizeof(event_data));
            build_projectile_object_impact_effect_event(&event_data, projectile_definition_index, material_effect_scale, material_effect_error, impact_direction_normal, collision_point, collision_plane_normal, global_material_type, collided_with_object, collision_object_index, collision_node_index, detonation_timer_started, generated_from_impact);
            simulation_event_generate_for_clients(_simulation_event_type_projectile_object_impact_effect, 1, &collision_object_index, NONE, sizeof(event_data), &event_data);
        }
        else
        {
            s_simulation_projectile_impact_effect_event_data event_data = { 0 };
            event_data.projectile_definition_index = projectile_definition_index;
            event_data.material_effect_scale = material_effect_scale;
            event_data.material_effect_error = material_effect_error;
            event_data.impact_direction_normal = *impact_direction_normal;
            event_data.collision_plane_normal = *collision_plane_normal;
            event_data.collision_point = *collision_point;
            event_data.material_index = global_material_type.get_raw_material_index();
            event_data.generated_from_impact = generated_from_impact;
            simulation_event_generate_for_clients(_simulation_event_type_projectile_impact_effect, 0, NULL, NONE, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_projectile_impact(bool detonation_timer_started, long projectile_index, float material_effect_scale, float material_effect_error, vector3d const * impact_direction_normal, collision_result const * collision, bool generated_from_impact)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        projectile_datum const * projectile = NULL;
        assert_tag_debug_untracked_jul_11_2011(2870, projectile_index != NONE);
        assert_tag_debug_untracked_jul_11_2011(2871, impact_direction_normal);
        assert_tag_debug_untracked_jul_11_2011(2872, collision);
        projectile = projectile_get(projectile_index);
        if (projectile->object.simulation_object_glue_index != NONE)
        {
            simulation_action_projectile_impact_raw(projectile->definition_index, material_effect_scale, material_effect_error, impact_direction_normal, &collision->point, &collision->plane.n, collision->global_material_type, collision_result_is_object(collision), collision->object_index, collision->node_index, detonation_timer_started, generated_from_impact);
        }
    }
}

void simulation_action_projectile_detonate(long projectile_definition_index, real_point3d const * position, vector3d const * forward, vector3d const * hit_normal, float damage_scale, c_flags<e_simulation_projectile_effect_flag, unsigned char, k_simulation_projectile_effect_flag_count> projectile_effect_flags, c_global_material_type global_material_type, s_location const * location, long projectile_index, long owner_player_index, bool detonation_visible, bool detonation_audible, bool collided_with_invalid_material)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        if (detonation_visible || detonation_audible)
        {
            s_simulation_projectile_detonate_event_data event_data;
            memset(&event_data, 0, sizeof(event_data));
            event_data.projectile_definition_index = projectile_definition_index;
            event_data.position = *position;
            event_data.forward = *forward;
            event_data.damage_scale = damage_scale;
            event_data.projectile_effect_flags = projectile_effect_flags;
            event_data.collided_with_invalid_material = collided_with_invalid_material;
            event_data.material_index = global_material_type.get_raw_material_index();
            event_data.location_valid = location_valid(*location);
            if (event_data.location_valid)
            {
                event_data.location = *location;
            }
            else
            {
                location_invalidate(&event_data.location);
            }
            assert_tag_debug_untracked_jul_11_2011(2944, hit_normal);
            vassert_tag_debug_untracked_jul_11_2011(2945, valid_real_normal3d(hit_normal), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "hit_normal", hit_normal->i, hit_normal->j, hit_normal->k));
            event_data.hit_normal = *hit_normal;
            event_data.projectile_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(projectile_index);
            event_data.owner_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(owner_player_index);
            simulation_event_generate_for_clients(_simulation_event_type_projectile_detonate, 0, NULL, NONE, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_breakable_surface_break(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_index, long seed_surface_index, real_point3d const * epicenter, s_location const * location, vector3d const * direction)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        s_simulation_breakable_surface_break_event_data event_data = { 0 };
        event_data.structure_bsp_index = structure_bsp_index;
        event_data.instanced_geometry_instance_index = instanced_geometry_instance_index;
        event_data.seed_surface_index = seed_surface_index;
        event_data.epicenter = *epicenter;
        event_data.location = *location;
        event_data.direction = *direction;
        simulation_event_generate_for_clients(_simulation_event_type_breakable_surface_break, 0, NULL, NONE, sizeof(event_data), &event_data);
    }
}

void simulation_action_breakable_surface_damage_aoe(s_location const * location, real_point3d const * epicenter, float radius)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        s_simulation_breakable_surface_damage_aoe_event_data event_data = { 0 };
        event_data.location = *location;
        event_data.epicenter = *epicenter;
        event_data.radius = radius;
        simulation_event_generate_for_clients(_simulation_event_type_breakable_surface_damage_aoe, 0, NULL, NONE, sizeof(event_data), &event_data);
    }
}

void simulation_action_pickup_ammo(long unit_index, long item_definition_index, long weapon_definition_index, long ammo_count)
{
    if (unit_index != NONE && item_definition_index != NONE && weapon_definition_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            s_object_definition const * item_definition = static_cast<s_object_definition const *>(tag_get(ITEM_DEFINITION_TAG, item_definition_index));
            long reference_object_index = unit_index;
            s_simulation_biped_pickup_event_data event_data = { 0 };
            if (TEST_BIT(_object_type_mask_weapon, item_definition->object_type))
            {
                event_data.definition_index = item_definition_index;
            }
            else
            {
                event_data.definition_index = weapon_definition_index;
            }
            event_data.pickup_type = _simulation_biped_pickup_type_ammo;
            event_data.count = static_cast<short>(ammo_count);
            simulation_event_generate_for_client(_simulation_event_type_biped_pickup, 1, &reference_object_index, unit->unit.player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_pickup_equipment(long unit_index, long equipment_definition_index)
{
    if (unit_index != NONE && equipment_definition_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            long reference_object_index = unit_index;
            s_simulation_biped_pickup_event_data event_data = { 0 };
            event_data.definition_index = equipment_definition_index;
            event_data.pickup_type = _simulation_biped_pickup_type_equipment;
            simulation_event_generate_for_client(_simulation_event_type_biped_pickup, 1, &reference_object_index, unit->unit.player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_pickup_powerup(long unit_index, long equipment_definition_index)
{
    if (unit_index != NONE && equipment_definition_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            long reference_object_index = unit_index;
            s_simulation_biped_pickup_event_data event_data = { 0 };
            event_data.definition_index = equipment_definition_index;
            event_data.pickup_type = _simulation_biped_pickup_type_powerup;
            simulation_event_generate_for_client(_simulation_event_type_biped_pickup, 1, &reference_object_index, unit->unit.player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_pickup_weapon(long unit_index, long weapon_definition_index)
{
    if (unit_index != NONE && weapon_definition_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            long reference_object_index = unit_index;
            s_simulation_biped_pickup_event_data event_data = { 0 };
            event_data.definition_index = weapon_definition_index;
            event_data.pickup_type = _simulation_biped_pickup_type_weapon;
            simulation_event_generate_for_client(_simulation_event_type_biped_pickup, 1, &reference_object_index, unit->unit.player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_teleporter_blocked(long unit_index)
{
    if (unit_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.player_index != NONE)
        {
            long reference_object_index = unit_index;
            s_simulation_biped_pickup_event_data event_data = { 0 };
            event_data.definition_index = NONE;
            event_data.pickup_type = _simulation_biped_pickup_type_teleporter_blocked;
            simulation_event_generate_for_client(_simulation_event_type_biped_pickup, 1, &reference_object_index, unit->unit.player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_apply_predicted_object(long player_index, long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up, vector3d const * linear_velocity, vector3d const * angular_velocity)
{
    simulation_evaluate_and_apply_position_update(player_index, object_index, _simulation_game_position_update_context_predicted, position, forward, up, linear_velocity, angular_velocity);
}

void simulation_action_unit_exit_vehicle(long unit_index)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
        {
            long object_reference_indices[2] = { unit_index, unit->object.parent_object_index };
            s_simulation_biped_exit_vehicle_event_data event_data = { unit->unit.parent_seat_index };
            simulation_event_generate_for_clients(_simulation_event_type_biped_exit_vehicle, NUMBEROF(object_reference_indices), object_reference_indices, NONE, sizeof(event_data), &event_data);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:event: attempting to generate an exit-vehicle event for unit not in a vehicle or bad seat index");
        }
    }
}

void simulation_action_unit_debug_teleport(long unit_index, real_point3d const * position)
{
    if (game_is_authoritative() && !game_is_playback())
    {
        if (game_is_distributed())
        {
            if (unit_index != NONE)
            {
                long reference_object_index = unit_index;
                s_simulation_biped_debug_teleport_event_data event_data;
                event_data.position = *position;
                simulation_event_generate_for_simulation_queue(_simulation_event_type_biped_debug_teleport, 1, &reference_object_index, sizeof(event_data), &event_data);
            }
            else
            {
                generate_event(_event_warning, "networking:simulation:event: attempting to generate a debug teleport event for NONE target unit");
            }
        }
        else
        {
            object_debug_teleport(unit_index, position);
        }
    }
}

void simulation_action_unit_board_vehicle(long unit_index)
{
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
        {
            long object_reference_indices[2] = { unit_index, unit->object.parent_object_index };
            s_simulation_biped_board_vehicle_event_data event_data = { unit->unit.parent_seat_index };
            simulation_event_generate_for_clients(_simulation_event_type_biped_board_vehicle, NUMBEROF(object_reference_indices), object_reference_indices, NONE, sizeof(event_data), &event_data);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:event: attempting to generate a board-vehicle event for unit not in a vehicle or bad seat index");
        }
    }
}

void simulation_action_unit_grenade_initiate(long unit_index, short grenade_type)
{
    if (game_is_distributed() && !game_is_playback())
    {
        if (VALID_INDEX(grenade_type, k_unit_grenade_types_count))
        {
            long exclude_player_index;
            if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
            {
                s_simulation_biped_throw_initiate_event_data event_data;
                event_data.throw_type = _simulation_throw_type_grenade;
                event_data.throw_type_index = grenade_type;
                simulation_event_generate_for_remote_peers(_simulation_event_type_biped_throw_initiate, 1, &unit_index, exclude_player_index, sizeof(event_data), &event_data);
            }
        }
        else
        {
            unit_datum const * unit = unit_get(unit_index);
            generate_event(_event_warning, "networking:simulation:event: unit requested to throw invalid grenade (%d)", unit->unit.current_grenade_index);
        }
    }
}

void simulation_action_unit_equipment_initiate(long unit_index, long equipment_definition_index)
{
    if (game_is_distributed() && !game_is_playback())
    {
        if (equipment_definition_index != NONE)
        {
            long exclude_player_index;
            if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
            {
                s_simulation_biped_throw_initiate_event_data event_data;
                event_data.throw_type = _simulation_throw_type_equipment;
                event_data.throw_type_index = equipment_definition_index;
                simulation_event_generate_for_remote_peers(_simulation_event_type_biped_throw_initiate, 1, &unit_index, exclude_player_index, sizeof(event_data), &event_data);
            }
        }
        else
        {
            unit_datum const * unit = unit_get(unit_index);
            generate_event(_event_warning, "networking:simulation:event: unit requested to throw invalid grenade (%d)", unit->unit.current_grenade_index);
        }
    }
}

void simulation_action_unit_melee_initiate(long unit_index, long weapon_definition_index, long target_object_index, long player_melee_type, long melee_prediction_type)
{
    if (game_is_distributed() && !game_is_playback())
    {
        long exclude_player_index;
        if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
        {
            long remote_prediction_type = NONE;
            switch (static_cast<e_unit_melee_prediction_type>(melee_prediction_type))
            {
            case _unit_melee_prediction_local:
                assert_tag_debug_untracked_jul_11_2011(3376, game_is_authoritative());
                remote_prediction_type = _unit_melee_prediction_remote;
                break;
            case _unit_melee_prediction_client:
                assert_tag_debug_untracked_jul_11_2011(3382, game_is_predicted());
                remote_prediction_type = _unit_melee_prediction_remote;
                break;
            case _unit_melee_prediction_remote:
                if (game_is_predicted())
                {
                    remote_prediction_type = _unit_melee_prediction_local;
                }
                else
                {
                    remote_prediction_type = _unit_melee_prediction_remote;
                }
                break;
            }
            if (remote_prediction_type != NONE)
            {
                long reference_object_indices[2] = { unit_index, target_object_index };
                s_simulation_biped_melee_initiate_event_data event_data;
                event_data.player_melee_type = static_cast<short>(player_melee_type);
                event_data.melee_prediction_type = static_cast<short>(remote_prediction_type);
                event_data.weapon_definition_index = weapon_definition_index;
                simulation_event_generate_for_remote_peers(_simulation_event_type_biped_melee_initiate, NUMBEROF(reference_object_indices), reference_object_indices, exclude_player_index, sizeof(event_data), &event_data);
            }
        }
    }
}

void simulation_action_unit_melee_clang(long source_unit_index, long target_unit_index, long clang_effect_index, real_point3d const * position, vector3d const * forward)
{
    assert_tag_debug_untracked_jul_11_2011(3429, source_unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(3430, target_unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(3431, clang_effect_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(3432, position);
    assert_tag_debug_untracked_jul_11_2011(3433, forward);
    if (game_is_distributed() && game_is_server() && !game_is_playback())
    {
        long source_player_index = player_index_from_unit_index(source_unit_index);
        long target_player_index = player_index_from_unit_index(target_unit_index);
        if (source_player_index != NONE && target_player_index != NONE)
        {
            s_simulation_biped_melee_clang_event_data event_data;
            memset(&event_data, 0, sizeof(event_data));
            event_data.source_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index);
            event_data.target_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index);
            event_data.clang_effect_index = clang_effect_index;
            event_data.position = *position;
            event_data.forward = *forward;
            simulation_event_generate_for_clients(_simulation_event_type_biped_melee_clang, 0, NULL, NONE, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_unit_reload(long unit_index, bool reload_primary, bool reload_secondary)
{
    if (game_is_distributed() && !game_is_playback())
    {
        long exclude_player_index;
        if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
        {
            s_simulation_weapon_reload_event_data event_data = { 0 };
            event_data.interrupt = false;
            event_data.reload_primary = reload_primary;
            event_data.reload_secondary = reload_secondary;
            simulation_event_generate_for_remote_peers(_simulation_event_type_weapon_reload, 1, &unit_index, exclude_player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_unit_interrupt_reload(long unit_index, bool interrupt_reload_primary, bool interrupt_reload_secondary, bool rounds_loaded_before_interruption)
{
    if (game_is_distributed() && !game_is_playback())
    {
        long exclude_player_index;
        if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
        {
            s_simulation_weapon_reload_event_data event_data = { 0 };
            event_data.interrupt = true;
            event_data.reload_primary = interrupt_reload_primary;
            event_data.reload_secondary = interrupt_reload_secondary;
            event_data.rounds_loaded_before_interruption = rounds_loaded_before_interruption;
            simulation_event_generate_for_remote_peers(_simulation_event_type_weapon_reload, 1, &unit_index, exclude_player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_weapon_empty_click(long weapon_index, long barrel_index)
{
    assert_tag_debug_untracked_jul_11_2011(3518, weapon_index != NONE);
    if (game_is_distributed() && !game_is_playback())
    {
        long unit_index = weapon_get_owner_unit_index(weapon_index);
        if (unit_index == NONE)
        {
            generate_event(_event_warning, "networking:simulation:action:weapon: failed to get unit index for weapon %s", object_describe(weapon_index));
        }
        else
        {
            long unit_inventory_index = weapon_get_owner_unit_inventory_index(weapon_index);
            if (unit_inventory_index == NONE)
            {
                generate_event(_event_warning, "networking:simulation:action:weapon: failed to get unit inventory index for weapon %s unit 0x%8X", object_describe(weapon_index), unit_index);
            }
            else
            {
                long exclude_player_index;
                if (simulation_query_predictive_event(unit_index, _simulation_query_control_weapon, &exclude_player_index))
                {
                    s_simulation_weapon_empty_click_event_data event_data;
                    event_data.unit_inventory_index = unit_inventory_index;
                    event_data.weapon_definition_index = weapon_get(weapon_index)->definition_index;
                    event_data.barrel_index = barrel_index;
                    simulation_event_generate_for_remote_peers(_simulation_event_type_weapon_empty_click, 1, &unit_index, exclude_player_index, sizeof(event_data), &event_data);
                }
            }
        }
    }
}

void simulation_request_pickup_equipment(long unit_index, long equipment_index)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        s_simulation_biped_pickup_item_request_event_data event_data;
        long reference_object_indices[2] = { unit_index, equipment_index };
        memset(&event_data, 0, sizeof(event_data));
        event_data.item_type = _simulation_biped_pickup_item_request_type_equipment;
        simulation_event_generate_for_authority(_simulation_event_type_biped_pickup_item_request, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_pickup_grenade(long unit_index, long grenade_index)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        unit_datum const * unit = unit_get(unit_index);
        s_simulation_biped_pickup_item_request_event_data event_data;
        long reference_object_indices[2] = { unit_index, grenade_index };
        memset(&event_data, 0, sizeof(event_data));
        event_data.item_type = _simulation_biped_pickup_item_request_type_grenade;
        event_data.grenade_swap_type = unit->unit.current_grenade_index;
        simulation_event_generate_for_authority(_simulation_event_type_biped_pickup_item_request, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_autopickup_equipment(long unit_index, long equipment_index)
{
    simulation_request_object_refresh(equipment_index);
}

void simulation_request_autopickup_powerup(long unit_index, long powerup_index)
{
    simulation_request_object_refresh(powerup_index);
}

void simulation_request_autopickup_grenade(long unit_index, long grenade_index)
{
    simulation_request_object_refresh(grenade_index);
}

void simulation_request_autopickup_ammo(long unit_index, long weapon_index, long ammo_object_index)
{
    simulation_request_object_refresh(ammo_object_index);
}

void simulation_request_pickup_weapon(long unit_index, long weapon_index, e_weapon_addition_method weapon_addition_method)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        unit_datum const * unit = unit_get(unit_index);
        s_simulation_weapon_pickup_event_data event_data;
        long reference_object_indices[2] = { unit_index, weapon_index };
        event_data.current_weapon_set = unit->unit.identified_current_weapon_set;
        event_data.weapon_addition_method = weapon_addition_method;
        simulation_event_generate_for_authority(_simulation_event_type_weapon_pickup, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_put_away_weapon(long unit_index, short weapon_set_index)
{
    assert_tag_debug_untracked_jul_11_2011(3791, weapon_set_index>=0 && weapon_set_index<k_unit_weapon_set_count);
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        unit_datum const * unit = unit_get(unit_index);
        long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
        if (weapon_index != NONE)
        {
            weapon_datum const * weapon = weapon_get(weapon_index);
            s_simulation_weapon_put_away_event_data event_data;
            assert_tag_debug_untracked_jul_11_2011(3803, unit->unit.current_weapon_set.weapon_indices[weapon_set_index]>=0 && unit->unit.current_weapon_set.weapon_indices[weapon_set_index]<k_maximum_weapons_per_unit);
            event_data.unit_weapon_set_index = weapon_set_index;
            event_data.unit_inventory_index = unit->unit.current_weapon_set.weapon_indices[weapon_set_index];
            event_data.weapon_definition_index = weapon->definition_index;
            simulation_event_generate_for_authority(_simulation_event_type_weapon_put_away, 1, &unit_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_request_drop_weapon(long unit_index, short weapon_set_index)
{
    assert_tag_debug_untracked_jul_11_2011(3822, weapon_set_index>=0 && weapon_set_index<k_unit_weapon_set_count);
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        unit_datum const * unit = unit_get(unit_index);
        long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
        if (weapon_index != NONE)
        {
            weapon_datum const * weapon = weapon_get(weapon_index);
            s_simulation_weapon_drop_event_data event_data;
            assert_tag_debug_untracked_jul_11_2011(3834, unit->unit.current_weapon_set.weapon_indices[weapon_set_index]>=0 && unit->unit.current_weapon_set.weapon_indices[weapon_set_index]<k_maximum_weapons_per_unit);
            event_data.unit_weapon_set_index = weapon_set_index;
            event_data.unit_inventory_index = unit->unit.current_weapon_set.weapon_indices[weapon_set_index];
            event_data.weapon_definition_index = weapon->definition_index;
            simulation_event_generate_for_authority(_simulation_event_type_weapon_drop, 1, &unit_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_request_flip_vehicle(long unit_index, long vehicle_index)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { vehicle_index, unit_index };
        simulation_event_generate_for_authority(_simulation_event_type_vehicle_flip, NUMBEROF(reference_object_indices), reference_object_indices, 0, NULL);
    }
}

void simulation_request_vehicle_trick(long vehicle_index, long vehicle_trick_type)
{
    long exclude_player_index = NONE;
    if (simulation_query_predictive_event(vehicle_index, _simulation_query_control_motion, &exclude_player_index))
    {
        s_simulation_vehicle_trick_event_data event_data;
        event_data.vehicle_trick_type = vehicle_trick_type;
        simulation_event_generate_for_remote_peers(_simulation_event_type_vehicle_trick, 1, &vehicle_index, exclude_player_index, sizeof(event_data), &event_data);
    }
}

void simulation_request_touch_device(long unit_index, long device_index)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { device_index, unit_index };
        simulation_event_generate_for_authority(_simulation_event_type_device_touch, NUMBEROF(reference_object_indices), reference_object_indices, 0, NULL);
    }
}

void simulation_action_unit_touch_device(long unit_index, long device_index)
{
    if (game_is_distributed() && game_is_authoritative())
    {
        long reference_object_indices[2] = { device_index, unit_index };
        simulation_event_generate_for_clients(_simulation_event_type_device_touch, NUMBEROF(reference_object_indices), reference_object_indices, NONE, 0, NULL);
    }
}

void simulation_action_biped_dodge(long biped_index, long animation_name, vector3d const * direction)
{
    if (game_is_distributed() && !game_is_playback())
    {
        long exclude_player_index;
        if (simulation_query_predictive_event(biped_index, _simulation_query_control_motion, &exclude_player_index))
        {
            s_simulation_biped_dodge_event_data event_data;
            event_data.animation_name = animation_name;
            event_data.direction = *direction;
            normalize3d(&event_data.direction);
            simulation_event_generate_for_remote_peers(_simulation_event_type_biped_dodge, 1, &biped_index, exclude_player_index, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_unit_update_desired_weapon_set(long unit_index)
{
    if (game_is_authoritative())
    {
        e_object_type object_type = object_get_type(unit_index);
        if (TEST_BIT(_object_type_mask_biped, object_type))
        {
            simulation_action_object_update(unit_index, _simulation_biped_update_desired_weapon_set_bit);
        }
        else if (TEST_BIT(_object_type_mask_vehicle, object_type))
        {
            simulation_action_object_update(unit_index, _simulation_vehicle_update_desired_weapon_set_bit);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:tried to update weapon set on unit 0x%08X (%s) that is not a biped or vehicle!  I don't know how to synchronize this!", unit_index, object_describe(unit_index));
        }
    }
}

void simulation_request_unit_throw_release(long unit_index, short throw_type, long throw_type_index, real_point3d const * aiming_origin, vector3d const * aiming_vector)
{
    assert_tag_debug_untracked_jul_11_2011(3976, (throw_type != _simulation_throw_type_grenade) || VALID_INDEX(throw_type_index, k_unit_grenade_types_count));
    assert_tag_debug_untracked_jul_11_2011(3977, aiming_origin);
    assert_tag_debug_untracked_jul_11_2011(3978, aiming_vector);
    vassert_tag_debug_untracked_jul_11_2011(3979, valid_real_point3d(aiming_origin), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "aiming_origin", aiming_origin->x, aiming_origin->y, aiming_origin->z));
    vassert_tag_debug_untracked_jul_11_2011(3980, valid_real_normal3d(aiming_vector), c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "aiming_vector", aiming_vector->i, aiming_vector->j, aiming_vector->k));
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        bool throw_valid = false;
        switch (static_cast<e_simulation_throw_type>(throw_type))
        {
        case _simulation_throw_type_grenade:
            throw_valid = VALID_INDEX(throw_type_index, k_unit_grenade_types_count);
            break;
        case _simulation_throw_type_equipment:
            throw_valid = throw_type_index != NONE;
            break;
        }
        if (throw_valid)
        {
            unit_datum const * unit = unit_get(unit_index);
            s_aim_assist_targeting_result const * aim_assist = unit->unit.aim_assist_targeting_result.get_const();
            s_simulation_biped_throw_release_event_data event_data;
            memset(&event_data, 0, sizeof(event_data));
            event_data.throw_type = throw_type;
            event_data.throw_type_index = throw_type_index;
            event_data.aiming_origin = *aiming_origin;
            event_data.aiming_vector = *aiming_vector;
            event_data.target.reset();
            if (throw_type == _simulation_throw_type_grenade
                && throw_type_index == _unit_grenade_type_plasma
                && aim_assist->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit)
                && aim_assist->target.is_valid())
            {
                event_data.target_lead_vector = aim_assist->lead_vector;
                if (!aim_assist->target.setup(&event_data.target))
                {
                    generate_event(_event_warning, "networking:simulation:event: unable to create an event target from targeting data");
                }
            }
            simulation_event_generate_for_authority(_simulation_event_type_biped_throw_release, 1, &unit_index, sizeof(event_data), &event_data);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:event: unit requested to release invalid type/index (%d/0x%08X)", throw_type, throw_type_index);
        }
    }
}

void simulation_request_unit_melee_damage(long unit_index, long damage_definition_index, long clang_damage_definition_index, s_unit_player_melee_damage_target const * damage_target)
{
    s_simulation_biped_melee_damage_event_data event_data;
    simulation_action_helper_build_melee_damage_event_data(unit_index, damage_definition_index, clang_damage_definition_index, damage_target, &event_data);
    simulation_request_unit_melee_damage_with_prebuilt_event_data(unit_index, damage_target ? damage_target->object_index : NONE, &event_data);
}

void simulation_request_unit_melee_damage_with_prebuilt_event_data(long unit_index, long target_object_index, s_simulation_biped_melee_damage_event_data * event_data)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_weapon))
    {
        long reference_object_indices[2] = { unit_index, NONE };
        if (target_object_index != NONE)
        {
            object_datum const * target_object = object_get(target_object_index);
            if (target_object->object.simulation_object_glue_index != NONE)
            {
                reference_object_indices[1] = target_object_index;
            }
        }
        simulation_event_generate_for_authority(_simulation_event_type_biped_melee_damage, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(*event_data), event_data);
    }
}

void simulation_action_helper_build_melee_damage_event_data(long unit_index, long damage_definition_index, long clang_damage_definition_index, s_unit_player_melee_damage_target const * damage_target, s_simulation_biped_melee_damage_event_data * event_data)
{
    unit_datum const * unit = unit_get(unit_index);
    memset(event_data, 0, sizeof(*event_data));
    object_get_origin_interpolated(unit_index, &event_data->impact_point);
    negate_vector3d(&unit->unit.aiming_vector, &event_data->impact_normal);
    event_data->damage_definition_index = damage_definition_index;
    event_data->clang_damage_definition_index = clang_damage_definition_index;
    event_data->breakable_surface_index = NONE;
    event_data->breakable_surface_set_index = NONE;
    event_data->instanced_geometry_instance_index = NONE;
    event_data->surface_index = NONE;
    event_data->global_material_index = NONE;
    event_data->object_material_index = NONE;
    damage_reporting_info_build(&event_data->damage_reporting_info, _damage_reporting_type_melee, _damage_reporting_modifier_none);
    if (damage_target)
    {
        event_data->impact_point = damage_target->impact_point;
        event_data->impact_normal = damage_target->impact_normal;
        event_data->attacker_aiming_vector_in_target_space_valid = false;
        event_data->attacker_aiming_vector_in_target_space = *global_forward3d;
        event_data->global_material_index = damage_target->global_material_type.get_raw_material_index();
        event_data->scale = damage_target->scale;
        event_data->damage_reporting_info = damage_target->damage_reporting_info;
        if (damage_target->object_material_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(4123, damage_target->object_index!=NONE);
            assert_tag_debug_untracked_jul_11_2011(4124, VALID_INDEX(damage_target->object_material_index, MAXIMUM_MATERIALS_PER_MODEL));
            if (VALID_INDEX(damage_target->object_material_index, MAXIMUM_MATERIALS_PER_MODEL))
            {
                event_data->object_material_index = damage_target->object_material_index;
            }
        }
        if (damage_target->object_index != NONE)
        {
            object_datum const * target_object = object_get(damage_target->object_index);
            if (target_object->object.simulation_object_glue_index != NONE)
            {
                real_matrix4x3 inverse_matrix;
                real_matrix4x3 target_matrix;
                object_get_world_matrix_interpolated(damage_target->object_index, &target_matrix);
                if (TEST_BIT(_object_type_mask_unit, object_get_type(damage_target->object_index)))
                {
                    unit_datum const * target_unit = unit_get(damage_target->object_index);
                    matrix4x3_from_point_and_nonaxial_vectors(&target_matrix, &target_matrix.position, &target_unit->unit.looking_vector, global_up3d);
                }
                matrix4x3_inverse(&target_matrix, &inverse_matrix);
                matrix4x3_transform_vector(&inverse_matrix, &unit->unit.aiming_vector, &event_data->attacker_aiming_vector_in_target_space);
                event_data->attacker_aiming_vector_in_target_space_valid = true;
            }
        }
        else if (damage_target->breakable_surface_index != NONE)
        {
            event_data->breakable_surface_index = damage_target->breakable_surface_index;
            event_data->breakable_surface_set_index = damage_target->breakable_surface_set_index;
            event_data->instanced_geometry_instance_index = damage_target->instanced_geometry_instance_index;
            event_data->surface_index = damage_target->surface_index;
        }
    }
}

void simulation_request_unit_assassinate(long unit_index, long target_unit_index, long sync_action_name, real_point3d const * sync_action_position, vector3d const * sync_action_forward, vector3d const * sync_action_up, s_simulation_biped_melee_damage_event_data const * melee_damage_event_data)
{
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { unit_index, target_unit_index };
        s_simulation_biped_assassinate_event_data event_data = { sync_action_name, *sync_action_position, *sync_action_forward, *sync_action_up };
        event_data.melee_damage_event_data = *melee_damage_event_data;
        assert_tag_debug_untracked_jul_11_2011(4192, valid_real_normal3d(sync_action_forward));
        assert_tag_debug_untracked_jul_11_2011(4193, valid_real_normal3d(sync_action_up));
        simulation_event_generate_for_authority(_simulation_event_type_biped_assassinate, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_unit_enter_vehicle(long unit_index, long vehicle_index, short parent_seat_index)
{
    unit_datum const * unit = unit_get(unit_index);
    assert_tag_debug_untracked_jul_11_2011(4215, unit->object.parent_object_index==NONE);
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { unit_index, vehicle_index };
        s_simulation_biped_enter_vehicle_event_data event_data;
        event_data.parent_seat_index = parent_seat_index;
        simulation_event_generate_for_authority(_simulation_event_type_biped_enter_vehicle, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_unit_exit_vehicle(long unit_index)
{
    unit_datum const * unit = unit_get(unit_index);
    assert_tag_debug_untracked_jul_11_2011(4241, unit->object.parent_object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(4242, unit->unit.parent_seat_index!=NONE);
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { unit_index, unit->object.parent_object_index };
        s_simulation_biped_exit_vehicle_event_data event_data;
        event_data.parent_seat_index = unit->unit.parent_seat_index;
        event_data.detach_on_exit = false;
        simulation_event_generate_for_authority(_simulation_event_type_biped_exit_vehicle, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_unit_exit_and_detach_vehicle(long unit_index)
{
    unit_datum const * unit = unit_get(unit_index);
    assert_tag_debug_untracked_jul_11_2011(4264, unit->object.parent_object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(4265, unit->unit.parent_seat_index!=NONE);
    if (simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_indices[2] = { unit_index, unit->object.parent_object_index };
        s_simulation_biped_exit_vehicle_event_data event_data;
        event_data.parent_seat_index = unit->unit.parent_seat_index;
        event_data.detach_on_exit = true;
        simulation_event_generate_for_authority(_simulation_event_type_biped_exit_vehicle, NUMBEROF(reference_object_indices), reference_object_indices, sizeof(event_data), &event_data);
    }
}

void simulation_request_player_boot(long booted_player_index, long booting_player_index)
{
    if (game_is_distributed())
    {
        s_simulation_game_engine_request_boot_player_event_data event_data = { 0 };
        assert_tag_debug_untracked_jul_11_2011(4286, booted_player_index != NONE);
        assert_tag_debug_untracked_jul_11_2011(4287, booting_player_index != NONE);
        event_data.booted_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(booted_player_index);
        event_data.booting_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(booting_player_index);
        simulation_event_generate_for_authority(_simulation_event_type_game_engine_request_boot_player, 0, NULL, sizeof(event_data), &event_data);
    }
    else
    {
        s_simulation_queue_player_event_data event_data;
        memset(&event_data, 0, sizeof(event_data));
        event_data.event_type = _simulation_queue_player_event_type_betrayal_boot;
        event_data.absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(booting_player_index);
        event_data.boot_target_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(booted_player_index);
        simulation_queue_player_event_insert_or_send(&event_data);
    }
}

void simulation_request_object_refresh(long object_index)
{
    if (simulation_query_object_is_predicted(object_index))
    {
        object_datum const * object = object_get(object_index);
        if (object->object.simulation_interpolation.size != 0)
        {
            s_simulation_object_interpolation_data * interpolation_data = static_cast<s_simulation_object_interpolation_data *>(object_header_block_get(object_index, &object->object.simulation_interpolation));
            float seconds_since_update = game_ticks_to_seconds(static_cast<float>(game_time_get() - interpolation_data->position_update_time));
            if (interpolation_data->flags.test(_simulation_object_interpolation_position_valid_bit)
                && seconds_since_update >= get_network_configuration().simulation.sub_12C8.m_f32_12C8)
            {
                float refresh_distance = get_network_configuration().simulation.sub_12C8.m_f32_12CC;
                real_point3d current_position;
                object_get_origin(object_index, &current_position);
                float distance_squared = distance_squared3d(&interpolation_data->position, &current_position);
                if (distance_squared > refresh_distance * refresh_distance)
                {
                    generate_event(_event_message, "simulation:objects: requesting refresh of object 0x%08X (%s) after %.1fsec %.1fwu", object_index, object_describe(object_index), seconds_since_update, square_root(distance_squared));
                    s_simulation_object_refresh_event_data event_data;
                    memset(&event_data, 0, sizeof(event_data));
                    simulation_event_generate_for_authority(_simulation_event_type_object_refresh, 1, &object_index, sizeof(event_data), &event_data);
                    interpolation_data->position_update_time = game_time_get();
                }
            }
        }
    }
}

void simulation_request_player_purchase(long player_index, long purchase_item_index, e_weapon_purchase_slot weapon_purchase_slot)
{
    assert_tag_debug_untracked_jul_11_2011(4384, player_index != NONE);
    s_simulation_player_purchase_request_event_data event_data;
    memset(&event_data, 0, sizeof(event_data));
    event_data.player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    event_data.purchase_item_index = purchase_item_index;
    event_data.weapon_purchase_slot = weapon_purchase_slot;
    simulation_event_generate_for_authority(_simulation_event_type_player_purchase_request, 0, NULL, sizeof(event_data), &event_data);
}

void simulation_request_player_loadout(long player_index, long loadout_index)
{
    assert_tag_debug_untracked_jul_11_2011(4403, player_index != NONE);
    s_simulation_player_loadout_request_event_data event_data;
    memset(&event_data, 0, sizeof(event_data));
    event_data.player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    event_data.loadout_index = loadout_index;
    simulation_event_generate_for_authority(_simulation_event_type_player_loadout_request, 0, NULL, sizeof(event_data), &event_data);
}

void simulation_request_unit_debug_teleport(long unit_index, real_point3d const * position)
{
    if (unit_index != NONE && simulation_query_local_predictive_control(unit_index, _simulation_query_control_motion))
    {
        long reference_object_index = unit_index;
        s_simulation_biped_debug_teleport_event_data event_data;
        event_data.position = *position;
        simulation_event_generate_for_authority(_simulation_event_type_biped_debug_teleport, 1, &reference_object_index, sizeof(event_data), &event_data);
    }
}

void simulation_equipment_activation(long unit_index, e_equipment_request_type request_type, bool activation)
{
    if (simulation_query_local_control(unit_index, _simulation_query_control_weapon))
    {
        unit_datum const * unit = unit_get(unit_index);
        if (unit->unit.equipment_object_index != NONE)
        {
            equipment_datum const * equipment = equipment_get(unit->unit.equipment_object_index);
            s_simulation_biped_equipment_activation_event_data event_data;
            event_data.equipment_definition_index = equipment->definition_index;
            event_data.request_type = request_type;
            event_data.equipment_energy = equipment->equipment.energy;
            event_data.activation = activation;
            simulation_event_generate_for_remote_peers(_simulation_event_type_biped_equipment_activation, 1, &unit_index, NONE, sizeof(event_data), &event_data);
        }
    }
}

void simulation_action_unit_zoom(long unit_index, long zoom_level)
{
    if (game_is_authoritative())
    {
        s_simulation_unit_zoom_event_data event_data;
        event_data.zoom_level = zoom_level;
        simulation_event_generate_for_clients(_simulation_event_type_unit_zoom, 1, &unit_index, NONE, sizeof(event_data), &event_data);
    }
}

void simulation_action_player_account_balance_notification(long player_index, long notification_amount)
{
    assert_tag_debug_untracked_jul_11_2011(4578, player_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(4579, notification_amount != 0);
    if (game_is_authoritative())
    {
        s_simulation_player_account_balance_notification_event_data event_data;
        memset(&event_data, 0, sizeof(event_data));
        event_data.player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        event_data.notification_amount = notification_amount;
        simulation_event_generate_for_client_player_list(_simulation_event_type_player_account_balance_notification, 0, NULL, &player_index, 1, sizeof(event_data), &event_data);
    }
}

void simulation_set_player_respawn_target_transform(long player_index, real_point3d const * position, vector3d const * facing)
{
    assert_tag_debug_untracked_jul_11_2011(4603, !game_is_survival());
    if (player_index != NONE && game_is_distributed())
    {
        s_simulation_player_set_respawn_target_transform_event_data event_data;
        event_data.player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        event_data.position = *position;
        event_data.facing = *facing;
        simulation_event_generate_for_authority(_simulation_event_type_player_set_respawn_target_transform, 0, NULL, sizeof(event_data), &event_data);
    }
}

void simulation_set_player_desired_respawn_target_player(long player_index, long target_player_index, bool respawn_on_target)
{
    assert_tag_debug_untracked_jul_11_2011(4626, player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(4627, !game_is_survival());
    if (game_is_multiplayer() && !game_is_playback() && game_is_distributed())
    {
        s_simulation_player_set_orbiting_camera_target_event_data event_data = { 0 };
        event_data.respawn_on_target = respawn_on_target;
        event_data.player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        if (target_player_index != NONE)
        {
            event_data.target_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index);
        }
        else
        {
            event_data.target_player_absolute_index = NONE;
        }
        simulation_event_generate_for_authority(_simulation_event_type_player_set_orbiting_camera_target, 0, NULL, sizeof(event_data), &event_data);
    }
}

void simulation_player_force_base_respawn(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(4655, player_index!=k_player_index_none);
    if (game_is_multiplayer() && !game_is_playback() && game_is_distributed())
    {
        s_simulation_player_force_base_respawn_event_data event_data = { 0 };
        event_data.player_absolute_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
        simulation_event_generate_for_authority(_simulation_event_type_player_force_base_respawn, 0, NULL, sizeof(event_data), &event_data);
    }
}

void simulation_request_projectile_supercombine(long projectile_index)
{
    s_simulation_projectile_supercombine_request_event_data event_data;
    projectile_datum const * projectile = projectile_get(projectile_index);
    object_datum const * object = NULL;
    assert_tag_debug_untracked_jul_11_2011(4677, projectile_definition_can_supercombine_on_object(projectile->definition_index, projectile_get_super_detonation_object_index(projectile_index)));
    assert_tag_debug_untracked_jul_11_2011(4678, projectile->object.parent_object_index != NONE);
    object = object_get(projectile->object.parent_object_index);
    if (object->object.simulation_object_glue_index != NONE)
    {
        event_data.projectile_definition_index = projectile->definition_index;
        simulation_event_generate_for_authority(_simulation_event_type_projectile_supercombine_request, 1, &projectile->object.parent_object_index, sizeof(event_data), &event_data);
    }
}

void simulation_request_weapon_tether_release(long weapon_index)
{
    s_simulation_weapon_tether_request_event_data event_data;
    weapon_datum const * weapon = weapon_get(weapon_index);
    long owner_unit_index = weapon_get_owner_unit_index(weapon_index);
    long owner_unit_inventory_index = weapon_get_owner_unit_inventory_index(weapon_index);
    if (owner_unit_index != NONE && VALID_INDEX(owner_unit_inventory_index, k_maximum_weapons_per_unit))
    {
        event_data.unit_inventory_index = owner_unit_inventory_index;
        event_data.weapon_definition_index = weapon->definition_index;
        simulation_event_generate_for_authority(_simulation_event_type_weapon_tether_request, 1, &owner_unit_index, sizeof(event_data), &event_data);
    }
}

bool simulation_request_player_attach(long unit_index, long player_index)
{
    unit_datum const * unit = unit_get(unit_index);
    player_datum const * player = player_get(player_index);
    bool attached = false;
    assert_tag_debug_untracked_jul_11_2011(4730, game_is_predicted());
    assert_tag_debug_untracked_jul_11_2011(4731, unit->unit.player_index==k_player_index_none);
    if (player->flags.test(_player_left_game_bit))
    {
        generate_event(_event_warning, "networking:simulation:control: unit 0x%08x unable to attach to player 0x%08x (left game)", unit_index, player_index);
    }
    else if (player->unit_index != NONE)
    {
        generate_event(_event_warning, "networking:simulation:control: unit 0x%08x unable to attach to player 0x%08x (already controlling unit 0x%08x)", unit_index, player_index, player->unit_index);
    }
    else
    {
        if (unit->unit.simulation_actor_index != NONE)
        {
            generate_event(_event_warning, "networking:simulation:control: unit 0x%08x must delete actor %d in order to attach to player 0x%08x", unit_index, unit->unit.simulation_actor_index, player_index);
            simulation_request_actor_delete(unit_index);
        }
        player_set_unit_index(player_index, unit_index);
        player_spawn(player_index, NULL, NULL);
        generate_event(_event_status, "networking:simulation:control: unit 0x%08x attached to player 0x%08x and marked as spawned", unit_index, player_index);
        attached = true;
    }
    return attached;
}

void simulation_request_player_detach(long unit_index)
{
    unit_datum const * controlled_unit = unit_get(unit_index);
    player_datum const * player = player_get(controlled_unit->unit.player_index);
    assert_tag_debug_untracked_jul_11_2011(4779, game_is_predicted());
    assert_tag_debug_untracked_jul_11_2011(4780, player->unit_index==unit_index);
    assert_tag_debug_untracked_jul_11_2011(4781, !player->flags.test(_player_left_game_bit));
    generate_event(_event_status, "networking:simulation:control: unit 0x%08x detaching player 0x%08x", unit_index, controlled_unit->unit.player_index);
    player_died(controlled_unit->unit.player_index);
}

bool simulation_request_actor_create(long unit_index, long simulation_actor_index)
{
    c_simulation_world * world = simulation_get_world();
    unit_datum * unit = unit_get_mutable(unit_index);
    bool created = false;
    assert_tag_debug_untracked_jul_11_2011(4805, game_is_predicted());
    assert_tag_debug_untracked_jul_11_2011(4806, unit->unit.simulation_actor_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(4807, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
    if (unit->unit.player_index != NONE)
    {
        generate_event(_event_warning, "networking:simulation:control: unit 0x%08X unable to create actor %d because it has a player 0x%08x", unit_index, simulation_actor_index, unit->unit.player_index);
    }
    else if (world->actor_exists(simulation_actor_index))
    {
        generate_event(_event_warning, "networking:simulation:control: unit 0x%08X unable to create actor %d that already exists", unit_index, simulation_actor_index);
    }
    else
    {
        long new_actor_index = world->create_actor(simulation_actor_index, unit_index);
        assert_tag_debug_untracked_jul_11_2011(4826, new_actor_index==simulation_actor_index);
        unit->unit.simulation_actor_index = new_actor_index;
        unit_set_actively_controlled(unit_index, true);
        generate_event(_event_status, "networking:simulation:control: unit 0x%08x created new actor %d", unit_index, new_actor_index);
        created = true;
    }
    return created;
}

void simulation_request_actor_delete(long unit_index)
{
    unit_datum const * unit = unit_get(unit_index);
    assert_tag_debug_untracked_jul_11_2011(4847, game_is_predicted());
    assert_tag_debug_untracked_jul_11_2011(4848, unit->unit.simulation_actor_index!=NONE);
    simulation_action_actor_died(unit_index);
}

/* ---------- private code */
