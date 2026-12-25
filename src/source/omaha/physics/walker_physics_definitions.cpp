#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\walker_physics_definitions.cpp"

/* ---------- headers */

#include "omaha\physics\walker_physics_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\vehicle_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable walker_physics_leg_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition walker_physics_leg_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim walker_physics_leg_block_struct_definition_vtable_shim(&walker_physics_leg_block_struct_definition_legacy_vtable, &walker_physics_leg_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable walker_physics_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition walker_physics_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim walker_physics_struct_vtable_shim(&walker_physics_struct_legacy_vtable, &walker_physics_struct_manual_fixup);

/* ---------- public code */

void walker_physics_definition_struct_postprocess(s_walker_physics_definition * walker_physics, bool for_editor, long tag_index)
{
    if (!for_editor)
    {
        walker_physics->maximum_turn = walker_physics->maximum_turn >= 0.0f ? walker_physics->maximum_turn : -walker_physics->maximum_turn;
        walker_physics->maximum_turn *= k_degrees_to_radians;
        walker_physics->maximum_leg_motion.i = walker_physics->maximum_leg_motion.i >= 0.0f ? walker_physics->maximum_leg_motion.i : -walker_physics->maximum_leg_motion.i;
        walker_physics->maximum_leg_motion.j = walker_physics->maximum_leg_motion.j >= 0.0f ? walker_physics->maximum_leg_motion.j : -walker_physics->maximum_leg_motion.j;
        walker_physics->maximum_leg_motion.k = walker_physics->maximum_leg_motion.k >= 0.0f ? walker_physics->maximum_leg_motion.k : -walker_physics->maximum_leg_motion.k;
        walker_physics->leg_apex_fraction = PIN(walker_physics->leg_apex_fraction, k_valid_real_epsilon, 1.0f - k_valid_real_epsilon);
    }

    for (long leg_index = 0; leg_index < walker_physics->legs.count; leg_index++)
    {
        s_walker_physics_leg * leg = static_cast<s_walker_physics_leg *>(tag_block_get_element_with_size(&walker_physics->legs, leg_index, sizeof(s_walker_physics_leg)));
        walker_physics_definition_leg_block_postprocess(leg, tag_index, for_editor);
    }
}

void walker_physics_definition_leg_block_postprocess(s_walker_physics_leg * leg, long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        object_definition const * vehicle_definition = static_cast<object_definition const *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));

        leg->valid = false;
        leg->runtime_hip_node_a_index = NONE;
        leg->runtime_hip_node_b_index = NONE;
        leg->runtime_knee_node_a_index = NONE;
        leg->runtime_knee_node_b_index = NONE;
        leg->runtime_foot_marker_group_index = NONE;

        if (vehicle_definition->object.model.index != NONE)
        {
            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, vehicle_definition->object.model.index));

            if (model_definition->render_model.index != NONE)
            {
                render_model_definition const * render_definition = static_cast<render_model_definition const *>(tag_get(RENDER_MODEL_DEFINITION_TAG, model_definition->render_model.index));

                if (model_definition->physics_model.index != NONE)
                {
                    s_physics_model_definition * physics_definition = static_cast<s_physics_model_definition *>(tag_get(k_physics_model_definition_tag, model_definition->physics_model.index));

                    leg->valid = true;

                    for (long node_index = 0; node_index < model_definition->runtime_nodes.count; node_index++)
                    {
                        s_model_node const * node = static_cast<s_model_node const *>(tag_block_get_element_with_size(&model_definition->runtime_nodes, node_index, sizeof(s_model_node)));

                        if (node->name == leg->hip_node_a_name)
                        {
                            leg->runtime_hip_node_a_index = static_cast<short>(node_index);
                        }
                        if (node->name == leg->hip_node_b_name)
                        {
                            leg->runtime_hip_node_b_index = static_cast<short>(node_index);
                        }
                        if (node->name == leg->knee_node_a_name)
                        {
                            leg->runtime_knee_node_a_index = static_cast<short>(node_index);
                        }
                        if (node->name == leg->knee_node_b_name)
                        {
                            leg->runtime_knee_node_b_index = static_cast<short>(node_index);
                        }
                    }

                    long marker_group_index = render_model_find_marker_group_by_name(model_definition->render_model.index, leg->foot_marker_group_name);
                    if (marker_group_index != NONE)
                    {
                        if (leg->runtime_knee_node_b_index != NONE && leg->runtime_knee_node_a_index != NONE)
                        {
                            render_model_marker_group const * marker_group = static_cast<render_model_marker_group const *>(tag_block_get_element_with_size(&render_definition->marker_groups, marker_group_index, sizeof(render_model_marker_group)));
                            long foot_node_index = MAX(leg->runtime_knee_node_a_index, leg->runtime_knee_node_b_index);

                            for (long marker_index = 0; marker_index < marker_group->markers.count; marker_index++)
                            {
                                render_model_marker const * marker = static_cast<render_model_marker const *>(tag_block_get_element_with_size(&marker_group->markers, marker_index, sizeof(render_model_marker)));
                                if (marker->node_index == foot_node_index)
                                {
                                    leg->runtime_foot_marker_group_index = static_cast<short>(marker_index);
                                    break;
                                }
                            }

                            if (leg->runtime_foot_marker_group_index == NONE)
                            {
                                leg->valid = false;
                                generate_event(
                                    _event_error,
                                    "objects:walker_physics: %s.vehicle walker physics leg could not find maker in foot marker group (%s) attached to lower leg in model",
                                    tag_get_name(tag_index),
                                    string_id_get_string_const(leg->foot_marker_group_name));
                            }
                        }
                    }
                    else
                    {
                        leg->valid = false;
                        generate_event(
                            _event_error,
                            "objects:walker_physics: %s.vehicle walker physics leg, could not find foot marker group (%s) in model",
                            tag_get_name(tag_index),
                            string_id_get_string_const(leg->foot_marker_group_name));
                    }

                    if (leg->valid)
                    {
                        long foot_node_index = MAX(leg->runtime_knee_node_a_index, leg->runtime_knee_node_b_index);
                        long knee_node_index = MAX(leg->runtime_knee_node_a_index, leg->runtime_knee_node_b_index);
                        long hip_node_index = MAX(leg->runtime_hip_node_a_index, leg->runtime_hip_node_b_index);
                        long marker_group_index = render_model_find_marker_group_by_name(model_definition->render_model.index, leg->foot_marker_group_name);

                        if (foot_node_index != NONE && knee_node_index != NONE && hip_node_index != NONE && marker_group_index != NONE)
                        {
                            render_model_node const * knee_node = static_cast<render_model_node const *>(tag_block_get_element_with_size(&render_definition->nodes, knee_node_index, sizeof(render_model_node)));
                            render_model_node const * foot_node = static_cast<render_model_node const *>(tag_block_get_element_with_size(&render_definition->nodes, foot_node_index, sizeof(render_model_node)));
                            render_model_marker_group const * marker_group = static_cast<render_model_marker_group const *>(tag_block_get_element_with_size(&render_definition->marker_groups, marker_group_index, sizeof(render_model_marker_group)));
                            render_model_marker const * foot_marker = static_cast<render_model_marker const *>(tag_block_get_element_with_size(&marker_group->markers, leg->runtime_foot_marker_group_index, sizeof(render_model_marker)));
                            s_defalt_node_transforms default_transforms[MAXIMUM_NODES_PER_MODEL];
                            real_orientation foot_orientation;
                            real_matrix4x3 foot_marker_matrix;
                            real_matrix4x3 foot_world_matrix;

                            foot_orientation.rotation = foot_marker->rotation;
                            foot_orientation.scale = foot_marker->scale;
                            foot_orientation.translation = foot_marker->translation;

                            walker_physics_build_default_matrices(model_definition->render_model.index, MAXIMUM_NODES_PER_MODEL, default_transforms, 0);
                            matrix4x3_from_orientation(&foot_marker_matrix, &foot_orientation);
                            matrix4x3_multiply(&default_transforms[foot_node_index].world_matrix, &foot_marker_matrix, &foot_world_matrix);

                            leg->runtime_foot_node_index = static_cast<short>(foot_node_index);
                            leg->runtime_hip_node_index = static_cast<short>(hip_node_index);
                            leg->runtime_knee_node_index = static_cast<short>(knee_node_index);
                            leg->lower_leg_length = distance3d(global_origin3d, &foot_marker->translation);
                            leg->upper_leg_length = distance3d(global_origin3d, &knee_node->default_translation);
                            vector_from_points3d(&default_transforms[hip_node_index].world_matrix.position, &foot_world_matrix.position, &leg->initial_hip_to_foot_offset);
                            set_real_vector3d(
                                &leg->initial_hip_position,
                                default_transforms[hip_node_index].world_matrix.position.x,
                                default_transforms[hip_node_index].world_matrix.position.y,
                                default_transforms[hip_node_index].world_matrix.position.z);

                            if (TEST_BIT(leg->flags, s_walker_physics_leg::_physically_constrained_plant_bit))
                            {
                                bool found_plant_constraint = false;

                                for (long edge_index = 0; edge_index < physics_definition->node_edges.count; edge_index++)
                                {
                                    s_physics_model_node_edge const * edge = static_cast<s_physics_model_node_edge const *>(tag_block_get_element_with_size(&physics_definition->node_edges, edge_index, sizeof(s_physics_model_node_edge)));

                                    if (edge->node_a == leg->runtime_foot_node_index && edge->node_b == NONE)
                                    {
                                        for (long constraint_index = 0; constraint_index < edge->constraints.count; constraint_index++)
                                        {
                                            s_physics_model_node_edge_constraint const * constraint = static_cast<s_physics_model_node_edge_constraint const *>(tag_block_get_element_with_size(&edge->constraints, constraint_index, sizeof(s_physics_model_node_edge_constraint)));

                                            if (TEST_BIT(constraint->flags, _physics_model_constraint_not_created_automatically_bit))
                                            {
                                                s_physics_model_constraint_bodies const * constraint_bodies = physics_model_constraint_reference_get_constraint_bodies(physics_definition, &constraint->reference);
                                                leg->plant_constraint_position = constraint_bodies->transform_a.position;
                                                found_plant_constraint = true;
                                            }
                                        }
                                    }
                                }

                                if (!found_plant_constraint)
                                {
                                    leg->valid = false;
                                    generate_event(
                                        _event_error,
                                        "objects:walker_physics: %s.vehicle walker physics leg could not find manually created foot plant constraint for foot node %s",
                                        tag_get_name(tag_index),
                                        string_id_get_string_const(foot_node->name));
                                }
                            }
                        }
                    }

                    if (leg->runtime_hip_node_a_index == NONE)
                    {
                        leg->valid = false;
                        generate_event(
                            _event_error,
                            "objects:walker_physics: %s.vehicle walker physics leg, could not find hip_node_a (%s) in model",
                            tag_get_name(tag_index),
                            string_id_get_string_const(leg->hip_node_a_name));
                    }

                    if (leg->runtime_hip_node_b_index == NONE)
                    {
                        leg->valid = false;
                        generate_event(
                            _event_error,
                            "objects:walker_physics: %s.vehicle walker physics leg, could not find hip_node_b (%s) in model",
                            tag_get_name(tag_index),
                            string_id_get_string_const(leg->hip_node_b_name));
                    }

                    if (leg->runtime_knee_node_a_index == NONE)
                    {
                        leg->valid = false;
                        generate_event(
                            _event_error,
                            "objects:walker_physics: %s.vehicle walker physics leg, could not find knee_node_a (%s) in model",
                            tag_get_name(tag_index),
                            string_id_get_string_const(leg->knee_node_a_name));
                    }

                    if (leg->runtime_knee_node_b_index == NONE)
                    {
                        leg->valid = false;
                        generate_event(
                            _event_error,
                            "objects:walker_physics: %s.vehicle walker physics leg, could not find knee_node_b (%s) in model",
                            tag_get_name(tag_index),
                            string_id_get_string_const(leg->knee_node_b_name));
                    }
                }
                else
                {
                    generate_event(
                        _event_error,
                        "objects:walker_physics: vehicle (%s.model) has no physics_model tag",
                        tag_get_name(vehicle_definition->object.model.index));
                }
            }
            else
            {
                generate_event(
                    _event_error,
                    "objects:walker_physics: vehicle (%s.model) has no render_model tag",
                    tag_get_name(vehicle_definition->object.model.index));
            }
        }
        else
        {
            generate_event(
                _event_error,
                "objects:walker physics: vehicle (%s.vehicle) has no model tag",
                tag_get_name(tag_index));
        }
    }
}

/* ---------- private code */

void walker_physics_build_default_matrices(long render_model_index, long maximum_transform_count, s_defalt_node_transforms * transforms, long node_index)
{
    assert_tag_debug_untracked_jul_11_2011(151, VALID_INDEX(node_index, maximum_transform_count));

    render_model_definition const * render_model_definition = static_cast<struct render_model_definition const *>(tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));
    render_model_node const * node = static_cast<render_model_node const *>(tag_block_get_element_with_size(&render_model_definition->nodes, node_index, sizeof(render_model_node)));
    s_defalt_node_transforms * node_transform = &transforms[node_index];

    render_model_definition_get_node_orientation(render_model_definition, static_cast<short>(node_index), &node_transform->orientation);
    matrix4x3_from_orientation(&node_transform->local_matrix, &node_transform->orientation);

    if (node->parent_node_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(162, VALID_INDEX(node->parent_node_index, maximum_transform_count));
        s_defalt_node_transforms const * parent_transform = &transforms[node->parent_node_index];
        matrix4x3_multiply(&parent_transform->world_matrix, &node_transform->local_matrix, &node_transform->world_matrix);
    }
    else
    {
        node_transform->world_matrix = node_transform->local_matrix;
    }

    for (long child_node_index = node->first_child_node_index;
        child_node_index != NONE;
        child_node_index = static_cast<render_model_node const *>(tag_block_get_element_with_size(&render_model_definition->nodes, child_node_index, sizeof(render_model_node)))->next_sibling_node_index)
    {
        walker_physics_build_default_matrices(render_model_index, maximum_transform_count, transforms, child_node_index);
    }
}
