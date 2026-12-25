/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_entities.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_simulation.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\models\damage_info_definitions.h"
#include "omaha\models\model_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_type_collection.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_entities.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long simulation_entity_create(
    e_simulation_entity_type entity_type,
    long object_index,
    long simulation_object_glue_index)
{
    long entity_index = NONE;
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed() && world->is_authority())
    {
        c_simulation_entity_database * entity_database = world->get_entity_database();
        entity_index = entity_database->entity_create(entity_type);
        if (entity_index != NONE)
        {
            s_simulation_entity * entity = entity_database->entity_get(entity_index);
            assert_tag_debug_untracked_jul_11_2011(47, simulation_object_glue_index != NONE);
            entity->simulation_object_glue_index = simulation_object_glue_index;
            simulation_object_glue_set_simulation_entity_index(entity->simulation_object_glue_index, entity->entity_index);
        }
        else
        {
            generate_event(
                _event_error,
                "networking:simulation:entities: failed to create entity (type %d/%s object [0x%08x])",
                entity_type,
                simulation_entity_type_get_name(entity_type),
                object_index);
        }
    }
    return entity_index;
}

void simulation_entity_update(
    long entity_index,
    long object_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags)
{
    (void)object_index;
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed() && world->is_authority())
    {
        c_simulation_entity_database * entity_database = world->get_entity_database();
        if (entity_database->entity_is_local(entity_index))
        {
            entity_database->entity_update(entity_index, update_flags, false);
        }
    }
}

void simulation_entity_force_update(
    long entity_index,
    long object_index,
    c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_flags)
{
    (void)object_index;
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed() && world->is_authority())
    {
        c_simulation_entity_database * entity_database = world->get_entity_database();
        if (entity_database->entity_is_local(entity_index))
        {
            entity_database->entity_update(entity_index, update_flags, true);
        }
    }
}

void simulation_entity_delete(
    long entity_index,
    long object_index,
    long simulation_object_glue_index)
{
    c_simulation_world * world = simulation_get_world();
    if (world->is_distributed())
    {
        c_simulation_entity_database * entity_database = world->get_entity_database();
        s_simulation_entity * entity = entity_database->entity_get(entity_index);
        assert_tag_debug_untracked_jul_11_2011(120, simulation_object_glue_index != NONE);
        assert_tag_debug_untracked_jul_11_2011(121, entity->simulation_object_glue_index == simulation_object_glue_index);
        vassert_tag_debug_untracked_jul_11_2011(
            122,
            simulation_object_glue_get_object_index(entity->simulation_object_glue_index) == object_index,
            "simulation_object_glue_get_object_index(entity->simulation_object_glue_index)==object_index");
        assert_tag_debug_untracked_jul_11_2011(123, entity->flags.test(_simulation_entity_exists_in_gameworld));
        if (entity_database->entity_is_local(entity_index))
        {
            entity->simulation_object_glue_index = NONE;
            entity->flags.set(_simulation_entity_exists_in_gameworld, false);
            entity_database->entity_delete(entity_index);
        }
        else
        {
            if (simulation_reset_in_progress() || !game_in_progress())
            {
            }
            else
            {
                if (object_index != NONE)
                {
                    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFF));
                    vassert_tag_debug_untracked_jul_11_2011(
                        150,
                        false,
                        c_string_builder(
                            "networking:simulation:entity: object 0x%08x (%s) deleted with non-local entity 0x%08x type %d",
                            object_index,
                            tag_name_strip_path(tag_get_name(object->object.definition_index)),
                            entity_index,
                            entity->entity_type));
                }
                else
                {
                    vassert_tag_debug_untracked_jul_11_2011(
                        155,
                        false,
                        c_string_builder(
                            "networking:simulation:entity: game engine entity deleted with non-local entity 0x%08x type %d",
                            entity_index,
                            entity->entity_type));
                }
            }
            entity->simulation_object_glue_index = NONE;
            entity->flags.set(_simulation_entity_exists_in_gameworld, false);
        }
    }
}

e_simulation_entity_type simulation_entity_type_from_object_creation(
    long object_definition_index,
    long parent_object_index,
    bool is_garbage)
{
    object_definition const * definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object_definition_index));
    e_simulation_entity_type entity_type = k_simulation_entity_type_none;
    switch (definition->object.type)
    {
    case _object_type_biped:
        entity_type = _simulation_entity_type_biped;
        break;

    case _object_type_weapon:
        if (parent_object_index == NONE)
        {
            entity_type = _simulation_entity_type_weapon;
        }
        else if (!TEST_BIT(FLAG(object_get_type(parent_object_index)), _object_type_biped))
        {
            entity_type = _simulation_entity_type_weapon;
        }
        break;

    case _object_type_vehicle:
        entity_type = _simulation_entity_type_vehicle;
        break;

    case _object_type_equipment:
        entity_type = _simulation_entity_type_item;
        break;

    case _object_type_crate:
        if (definition->object.model.index != NONE)
        {
            bool is_expensive_plant = false;
            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));
            if (model_definition->physics_model.index != NONE)
            {
                s_physics_model_definition const * physics_model = static_cast<s_physics_model_definition const *>(tag_get(k_physics_model_definition_tag, model_definition->physics_model.index));
                for (long rigid_body_index = 0; rigid_body_index < physics_model->rigid_bodies.count; rigid_body_index++)
                {
                    s_physics_model_rigid_body const * rigid_body = static_cast<s_physics_model_rigid_body const *>(
                        tag_block_get_element_with_size(&physics_model->rigid_bodies, rigid_body_index, sizeof(s_physics_model_rigid_body)));
                    is_expensive_plant |= TEST_BIT(rigid_body->flags, _physics_model_rigid_body_is_expensive_plant_bit_18) != 0;
                    is_expensive_plant |= TEST_BIT(rigid_body->flags, _physics_model_rigid_body_is_expensive_plant_bit_19) != 0;
                }
            }
            if (!is_expensive_plant)
            {
                if (is_garbage)
                {
                    entity_type = _simulation_entity_type_generic_garbage;
                }
                else
                {
                    entity_type = _simulation_entity_type_generic;
                }
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:objects: object definition 0x%08X / '%s' has no model tag, and will not be replicated for distributed networking",
                object_definition_index,
                tag_get_name(object_definition_index));
        }
        break;

    case _object_type_projectile:
        entity_type = _simulation_entity_type_projectile;
        break;

    case _object_type_terminal:
    case _object_type_machine:
    case _object_type_control:
        entity_type = _simulation_entity_type_device;
        break;

    case _object_type_scenery:
        if (object_definition_has_multiplayer_properties(definition))
        {
            if (game_engine_is_sandbox())
            {
                entity_type = _simulation_entity_type_generic;
            }
            else
            {
                s_multiplayer_object_properties const * properties = static_cast<s_multiplayer_object_properties const *>(
                    tag_block_get_element_with_size(&definition->object.multiplayer_object, 0, sizeof(s_multiplayer_object_properties)));
                if (properties->type == _multiplayer_object_type_scenery)
                {
                }
                else
                {
                    entity_type = _simulation_entity_type_generic;
                }
            }
        }
        else if (definition->object.model.index != NONE)
        {
            if (model_damage_info_get_damage_section_count(definition->object.model.index) > 0 ||
                model_damage_info_get_constraint_count(definition->object.model.index) > 0)
            {
                entity_type = _simulation_entity_type_generic;
            }
        }
        break;

    case _object_type_giant:
        entity_type = _simulation_entity_type_generic;
        break;

    default:
        break;
    }
    return entity_type;
}

bool object_definition_has_multiplayer_properties(object_definition const * definition)
{
    return definition->object.multiplayer_object.count > 0;
}

e_simulation_entity_type simulation_entity_type_from_game_engine(void)
{
    return game_engine_globals_get_simulation_entity_type();
}

e_simulation_entity_type simulation_entity_get_type(long entity_index)
{
    e_simulation_entity_type entity_type = k_simulation_entity_type_none;
    if (entity_index != NONE)
    {
        c_simulation_world * world = simulation_get_world();
        if (world->is_distributed())
        {
            c_simulation_entity_database * entity_database = world->get_entity_database();
            s_simulation_entity const * entity = entity_database->entity_try_and_get(entity_index);
            if (entity != NULL)
            {
                entity_type = entity->entity_type;
            }
            else
            {
                generate_event(
                    _event_warning,
                    "networking:simulation: simulation_entity_get_type() cannot get type due to failing to get entity.  Are you calling entity_get_type from a strange place in the entity lifecycle?");
            }
        }
    }
    return entity_type;
}

char const * simulation_entity_type_get_name(e_simulation_entity_type entity_type)
{
    char const * entity_type_name = "unknown";
    c_simulation_type_collection * type_collection = simulation_get_type_collection();
    entity_type_name = type_collection->get_entity_type_name(entity_type);
    return entity_type_name;
}

bool simulation_entity_indices_are_equivalent(long entity_index_a, long entity_index_b)
{
    return (entity_index_a & 0x3FF) == (entity_index_b & 0x3FF);
}

long simulation_entity_get_simulation_object_glue_index(long entity_index)
{
    long simulation_object_glue_index = NONE;
    if (entity_index != NONE)
    {
        c_simulation_world * world = simulation_get_world();
        if (world->is_distributed())
        {
            c_simulation_entity_database * entity_database = world->get_entity_database();
            s_simulation_entity const * entity = entity_database->entity_try_and_get(entity_index);
            if (entity != NULL)
            {
                simulation_object_glue_index = entity->simulation_object_glue_index;
            }
        }
    }
    return simulation_object_glue_index;
}

bool simulation_entity_is_object(long entity_index)
{
    bool is_object = false;
    if (entity_index != NONE)
    {
        c_simulation_world * world = simulation_get_world();
        if (world->is_distributed())
        {
            c_simulation_entity_database * entity_database = world->get_entity_database();
            s_simulation_entity const * entity = entity_database->entity_try_and_get(entity_index);
            if (entity != NULL)
            {
                is_object = simulation_entity_type_is_object(entity->entity_type);
            }
        }
    }
    return is_object;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
