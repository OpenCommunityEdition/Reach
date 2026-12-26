/* ---------- headers */

#include "omaha\units\vehicle_type_turret.h"

#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_vehicle_physics.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_definitions.h"
#include "omaha\units\vehicle_type_component.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

static float const k_keyframe_angle_epsilon = 0.02f;

enum
{
    _physics_model_constraint_type_limited_hinge = 1
};

/* ---------- prototypes */

extern real signed_angle_between_normals3d(vector3d const * a, vector3d const * b, vector3d const * reference);

/* ---------- public code */

void c_vehicle_type_turret::reset(long vehicle_index)
{
    m_auto_turret.reset();
}

void c_vehicle_type_turret::adjust_gravity(long vehicle_index, float * gravity_acceleration)
{
}

void c_vehicle_type_turret::handle_deleted_object(long vehicle_index, long deleted_object_index)
{
    m_auto_turret.handle_deleted_object(vehicle_index, deleted_object_index);
}

void c_vehicle_type_turret::update_control(long vehicle_index)
{
}

bool c_vehicle_type_turret::should_override_deactivation(long vehicle_index)
{
    return false;
}

void c_vehicle_type_turret::deplete_function_variables(long vehicle_index)
{
}

void c_vehicle_type_turret::update_physics(long vehicle_index, s_havok_vehicle_physics_instance * physics)
{
    unit_datum * vehicle = static_cast<unit_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    s_vehicle_turret_definition const * definition = vehicle_get_turret_definition(vehicle->object.definition_index);

    if ((definition->yaw_node_name != 0 || definition->pitch_node_name != 0) &&
        vehicle->object.havok_component_index != NONE &&
        vehicle->object.physics_flags.test(_object_connected_to_physics_bit))
    {
        float power_fraction;
        s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get('obje', vehicle->object.definition_index));
        float elevation_angle = definition->operating_elevation_angle;
        power_fraction = 1.0f;

        if (vehicle->object.parent_object_index != NONE &&
            TEST_BIT(FLAG(object_get_type(vehicle->object.parent_object_index)), _object_type_vehicle))
        {
            power_fraction = vehicle_get(vehicle->object.parent_object_index)->type_component.get_turret_power_fraction(vehicle->object.parent_object_index);
            elevation_angle *= power_fraction;
        }

        if (object_definition->model_definition_index != NONE)
        {
            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get('hlmt', object_definition->model_definition_index));
            if (model_definition->physics_model.index != NONE)
            {
                s_physics_model_definition * physics_model = static_cast<s_physics_model_definition *>(tag_get('phmo', model_definition->physics_model.index));
                c_havok_component * havok_component = get_havok_component(vehicle->object.havok_component_index);
                long pitch_node_index = NONE;
                long yaw_node_index = NONE;
                long elevate_node_index = NONE;

                for (long node_index = 0; node_index < model_definition->runtime_nodes.count; node_index++)
                {
                    s_model_node const * node = static_cast<s_model_node const *>(tag_block_get_element_with_size(&model_definition->runtime_nodes, node_index, sizeof(s_model_node)));
                    if (node->name == definition->yaw_node_name)
                    {
                        yaw_node_index = node_index;
                    }
                    else if (node->name == definition->pitch_node_name)
                    {
                        pitch_node_index = node_index;
                    }
                    else if (node->name == definition->elevate_node_name)
                    {
                        elevate_node_index = node_index;
                    }
                }

                for (long constraint_index = 0; constraint_index < havok_component->get_constraint_count(); constraint_index++)
                {
                    s_physics_model_constraint_reference constraint_reference = havok_component->get_physics_model_constraint_reference(constraint_index);
                    s_physics_model_constraint_bodies const * bodies = physics_model_constraint_reference_get_constraint_bodies(physics_model, &constraint_reference);

                    if (havok_component->is_constraint_powered(constraint_index) &&
                        elevate_node_index != NONE &&
                        (bodies->node_index_a == elevate_node_index || bodies->node_index_b == elevate_node_index) &&
                        havok_component->get_physics_model_constraint_reference(constraint_index).type == _physics_model_constraint_type_limited_hinge)
                    {
                        if (vehicle->unit.weapon_control_unit_index != NONE)
                        {
                            float current_angle = havok_component->get_limited_hinge_constraint_angle(constraint_index);
                            float direction = definition->flags.test(s_vehicle_turret_definition::_invert_elevate_bit) ? -1.0f : 1.0f;
                            float target_angle = direction * elevation_angle;
                            if (fabs(target_angle - current_angle) > k_keyframe_angle_epsilon || havok_component->is_active())
                            {
                                object_set_at_rest(vehicle_index, false);
                                havok_component->keyframe_limited_hinge_constraint(constraint_index, target_angle, false);
                                havok_component->scale_constraint_motor_power(constraint_index, 1.0f);
                            }
                        }
                        else if (havok_component->is_active() && !definition->flags.test(s_vehicle_turret_definition::_idles_in_default_position_bit))
                        {
                            havok_component->scale_constraint_motor_power(constraint_index, 0.0f);
                        }
                    }
                    else if (havok_component->is_constraint_powered(constraint_index) &&
                        pitch_node_index != NONE &&
                        (bodies->node_index_a == pitch_node_index || bodies->node_index_b == pitch_node_index) &&
                        havok_component->get_physics_model_constraint_reference(constraint_index).type == _physics_model_constraint_type_limited_hinge)
                    {
                        if (vehicle->unit.weapon_control_unit_index != NONE)
                        {
                            unit_datum const * gunner = static_cast<unit_datum const *>(object_get_and_verify_type(vehicle->unit.weapon_control_unit_index, _object_type_mask_unit));
                            real_matrix4x3 world_matrix;
                            object_get_world_matrix(vehicle->unit.weapon_control_unit_index, &world_matrix);
                            vector3d projected_vector = gunner->unit.aiming_vector;
                            vector3d up_projection;
                            scale_vector3d(&world_matrix.up, dot_product3d(&projected_vector, &world_matrix.up), &up_projection);
                            subtract_vectors3d(&projected_vector, &up_projection, &projected_vector);
                            if (normalize3d(&projected_vector) != 0.0f)
                            {
                                float polarity = definition->flags.test(s_vehicle_turret_definition::_invert_pitch_bit) ? -1.0f : 1.0f;
                                vector3d cross_product;
                                cross_product3d(&world_matrix.up, &projected_vector, &cross_product);
                                float current_angle = havok_component->get_limited_hinge_constraint_angle(constraint_index);
                                float target_angle = signed_angle_between_normals3d(&projected_vector, &gunner->unit.aiming_vector, &cross_product);
                                target_angle *= power_fraction;
                                target_angle += elevation_angle;
                                target_angle *= polarity;
                                if (fabs(target_angle - current_angle) > k_keyframe_angle_epsilon || havok_component->is_active())
                                {
                                    object_set_at_rest(vehicle_index, false);
                                    havok_component->keyframe_limited_hinge_constraint(constraint_index, target_angle, false);
                                    havok_component->scale_constraint_motor_power(constraint_index, 1.0f);
                                }
                            }
                        }
                        else if (havok_component->is_active() && !definition->flags.test(s_vehicle_turret_definition::_idles_in_default_position_bit))
                        {
                            havok_component->scale_constraint_motor_power(constraint_index, 0.0f);
                        }
                    }
                    else if (havok_component->is_constraint_powered(constraint_index) &&
                        yaw_node_index != NONE &&
                        __max(bodies->node_index_a, bodies->node_index_b) == yaw_node_index &&
                        constraint_reference.type == _physics_model_constraint_type_limited_hinge)
                    {
                        if (vehicle->unit.weapon_control_unit_index != NONE)
                        {
                            long parent_object_index = object_get_ultimate_parent(vehicle_index);
                            object_datum const * root_parent = static_cast<object_datum const *>(object_get_and_verify_type(parent_object_index, 0xFFFFFFFFUL));
                            unit_datum const * occupant = static_cast<unit_datum const *>(object_get_and_verify_type(vehicle->unit.weapon_control_unit_index, _object_type_mask_unit));
                            vector3d up_projection;
                            vector3d aim_vector;
                            scale_vector3d(&root_parent->object.up, dot_product3d(&occupant->unit.aiming_vector, &root_parent->object.up), &up_projection);
                            subtract_vectors3d(&occupant->unit.aiming_vector, &up_projection, &aim_vector);
                            if (normalize3d(&aim_vector) != 0.0f)
                            {
                                float direction = definition->flags.test(s_vehicle_turret_definition::_invert_yaw_bit) ? -1.0f : 1.0f;
                                float current_angle = havok_component->get_limited_hinge_constraint_angle(constraint_index);
                                float target_angle = signed_angle_between_normals3d(&root_parent->object.forward, &aim_vector, &root_parent->object.up);
                                target_angle *= power_fraction;
                                target_angle *= direction;
                                if (fabs(target_angle - current_angle) > k_keyframe_angle_epsilon || havok_component->is_active())
                                {
                                    object_set_at_rest(vehicle_index, false);
                                    havok_component->keyframe_limited_hinge_constraint(constraint_index, target_angle, true);
                                    havok_component->scale_constraint_motor_power(constraint_index, 1.0f);
                                }
                            }
                        }
                        else if (havok_component->is_active() && !definition->flags.test(s_vehicle_turret_definition::_idles_in_default_position_bit))
                        {
                            havok_component->scale_constraint_motor_power(constraint_index, 0.0f);
                            havok_component->disable_limited_hinge_constraint_limits(constraint_index);
                        }
                    }
                }
            }
        }
    }
}

bool c_vehicle_type_turret::physics_disabled(long vehicle_index)
{
    object_datum const * vehicle = static_cast<object_datum const *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    return vehicle->object.damage_flags.test(_object_dead_bit);
}

bool c_vehicle_type_turret::compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active)
{
    return false;
}
