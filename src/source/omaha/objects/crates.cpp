/* ---------- headers */

#include "omaha\objects\crates.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\crate_definitions.h"
#include "omaha\objects\crate_scenario_definitions.h"
#include "omaha\objects\object_early_movers.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\render\views\render_texture_camera_view.h"
#include "omaha\tag_files\tag_groups.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\crates.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool crate_new(long crate_index, s_object_placement_data * data, bool * out_of_memory)
{
    crate_datum * crate = static_cast<crate_datum *>(object_get_and_verify_type(crate_index, _object_type_mask_crate));

    crate->crate.flags.clear();
    crate->crate.self_destruction_timer = NONE;

    if (data->definition_index != NONE)
    {
        s_crate_definition const * definition = static_cast<s_crate_definition const *>(tag_get(k_crate_definition_tag, data->definition_index));

        if (TEST_BIT(definition->crate.flags, _crate_definition_does_not_block_aoe_bit))
        {
            crate->crate.flags.set(_crate_does_not_block_aoe_bit, true);
        }

        if (TEST_BIT(definition->crate.flags, _crate_definition_is_a_texture_camera_hack_bit))
        {
            render_texture_camera_on();
            render_texture_camera_render_mode(0);
            render_texture_camera_attach_to_object(crate_index, 0);
            render_texture_camera_align_to_attached_object();
        }

        if (definition->object.model_definition_index != NONE)
        {
            s_model_definition const * model_def = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model_definition_index));
            if (model_def->physics_model.index != NONE)
            {
                s_physics_model_definition const * physics_model_def = static_cast<s_physics_model_definition const *>(tag_get(k_physics_model_definition_tag, model_def->physics_model.index));
                long rigid_body_count = physics_model_def->rigid_bodies.count;
                bool any_rigid_bodies_bigger_than_small = false;

                for (long rigid_body_index = 0; rigid_body_index < rigid_body_count; rigid_body_index++)
                {
                    s_physics_model_rigid_body * rigid_body = static_cast<s_physics_model_rigid_body *>(tag_block_get_element_with_size(&physics_model_def->rigid_bodies, rigid_body_index, sizeof(s_physics_model_rigid_body)));
                    if (rigid_body->rigid_body_size != static_cast<unsigned long>(_rigid_body_size_tiny) && rigid_body->rigid_body_size != static_cast<unsigned long>(_rigid_body_size_small))
                    {
                        any_rigid_bodies_bigger_than_small = true;
                    }
                }

                if (!any_rigid_bodies_bigger_than_small)
                {
                    crate->crate.flags.set(_crate_does_not_block_aoe_bit, true);
                }
            }
        }

        if (definition->crate.self_destruction_timer > 0)
        {
            crate->crate.self_destruction_timer = game_seconds_integer_to_ticks(definition->crate.self_destruction_timer);
        }
    }

    return true;
}

void crate_place(long crate_index, s_scenario_crate * scenario_crate)
{
    crate_datum * crate = static_cast<crate_datum *>(object_get_and_verify_type(crate_index, _object_type_mask_crate));

    crate->object.flags.set(_object_static_pathfinding_bit, false);
    crate->object.flags.set(_object_dynamic_pathfinding_disabled_bit, false);

    short pathfinding_policy = crate_pathfinding_policy(crate->object.definition_index, scenario_crate);
    switch (pathfinding_policy)
    {
    case _pathfinding_policy_dynamic:
        break;
    case _pathfinding_policy_static:
        crate->object.flags.set(_object_static_pathfinding_bit, true);
        object_refresh_reference_frames(crate_index);
    case _pathfinding_policy_none:
    case _pathfinding_policy_cut_out:
        crate->object.flags.set(_object_dynamic_pathfinding_disabled_bit, true);
        break;
    default:
        break;
    }

    object_update_collision_culling(crate_index);
}

bool crate_update(long crate_index)
{
    crate_datum * crate = static_cast<crate_datum *>(object_get_and_verify_type(crate_index, _object_type_mask_crate));
    bool awake = false;
    c_havok_component * havok_component;

    if (crate->object.physics_flags.test(_object_physics_has_havok_shape_phantoms_bit))
    {
        e_none_sentinel no_component = NONE;
        if (crate->object.havok_component_index != no_component)
        {
            havok_component = get_havok_component(crate->object.havok_component_index);
            havok_component->update_phantoms(true);
            awake = true;
        }
    }

    if (!crate->object.physics_flags.test(_object_physics_at_rest_bit))
    {
        crate->object.last_motion_time = game_time_get();
        object_set_requires_motion(crate_index);
        awake = true;
    }

    if (crate->object.flags.test(_object_connected_to_map_bit))
    {
        e_none_sentinel no_parent = NONE;
        vassert_tag_debug_untracked_jul_11_2011(148, crate->object.parent_object_index == no_parent, "crate->object.parent_object_index==NONE");
        vassert_tag_debug_untracked_jul_11_2011(149, !crate->object.flags.test(_object_in_limbo_bit), "!TEST_FLAG(crate->object.flags, _object_in_limbo_bit)");

        object_in_early_mover_physics_update(crate_index);
    }

    if (game_is_authoritative())
    {
        e_none_sentinel no_timer = NONE;
        if (crate->crate.self_destruction_timer != no_timer)
        {
            long const self_destruction_timer = crate->crate.self_destruction_timer - 1;
            crate->crate.self_destruction_timer = self_destruction_timer;
            if (self_destruction_timer <= 0)
            {
                object_delete(crate_index);
            }
            awake = true;
        }
    }

    return awake;
}

void crate_move(long object_index)
{
    object_in_early_mover_physics_move(object_index, false, true, 0);
}

short crate_pathfinding_policy(long definition_index, s_scenario_crate const * crate_placement)
{
    short result = NONE;
    switch (crate_placement->crate.pathfinding_policy)
    {
    case _scenario_crate_pathfinding_policy_default:
    case _scenario_crate_pathfinding_policy_dynamic:
        result = _pathfinding_policy_dynamic;
        break;
    case _scenario_crate_pathfinding_policy_cut_out:
        result = _pathfinding_policy_cut_out;
        break;
    case _scenario_crate_pathfinding_policy_static:
        result = _pathfinding_policy_static;
        break;
    case _scenario_crate_pathfinding_policy_none:
        result = _pathfinding_policy_none;
        break;
    default:
        break;
    }

    return result;
}

bool crate_compute_function_value(long crate_index, long function, long function_owner_definition_index, float * value, bool * active, bool * deterministic)
{
    return false;
}

bool crate_will_self_destruct(long crate_index)
{
    crate_datum * crate = static_cast<crate_datum *>(object_get_and_verify_type(crate_index, _object_type_mask_crate));
    return crate->crate.self_destruction_timer != NONE;
}

/* ---------- private code */
