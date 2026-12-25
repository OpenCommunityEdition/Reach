#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_vehicle_physics_definitions.cpp"

/* ---------- headers */

#include "omaha\physics\havok_vehicle_physics_definitions.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_definitions.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\models\render_models.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\vehicle_definitions.h"

/* ---------- constants */

enum
{
    k_string_id_empty_string = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable anti_gravity_point_definition_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition anti_gravity_point_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim anti_gravity_point_definition_block_struct_definition_vtable_shim(&anti_gravity_point_definition_block_struct_definition_legacy_vtable, &anti_gravity_point_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable friction_point_definition_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition friction_point_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim friction_point_definition_block_struct_definition_vtable_shim(&friction_point_definition_block_struct_definition_legacy_vtable, &friction_point_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable havok_vehicle_physics_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition havok_vehicle_physics_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim havok_vehicle_physics_struct_vtable_shim(&havok_vehicle_physics_struct_legacy_vtable, &havok_vehicle_physics_struct_manual_fixup);

/* ---------- public code */

void havok_vehicle_physics_postprocess(long vehicle_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, vehicle_index));
    s_havok_vehicle_physics_definition * physics = &vehicle->havok_vehicle_physics;

    physics->iteration_count = MAX(physics->iteration_count, 1);
    if (vehicle->object.model.index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, vehicle->object.model.index));
        if (model->physics_model.index != NONE &&
            model->render_model.index != NONE &&
            static_cast<s_physics_model_definition const *>(tag_get(k_physics_model_definition_tag, model->physics_model.index))->rigid_bodies.count > 0)
        {
            bool valid = true;

            physics->ground_maximum_slope_0 = cosine(k_degrees_to_radians * physics->ground_maximum_slope_0);
            physics->ground_maximum_slope_1 = cosine(k_degrees_to_radians * physics->ground_maximum_slope_1);
            physics->ground_maximum_slope_1 = CEILING(physics->ground_maximum_slope_1, physics->ground_maximum_slope_0);
            if (physics->maximum_update_period_ticks == 0u)
            {
                physics->maximum_update_period_ticks = 2;
            }
            if (physics->maximum_remote_update_period_ticks == 0u)
            {
                physics->maximum_remote_update_period_ticks = 4;
            }
            if (physics->ground_maximum_slope_1 > physics->ground_maximum_slope_0 - k_valid_real_epsilon)
            {
                physics->ground_maximum_slope_1 = physics->ground_maximum_slope_0 - k_valid_real_epsilon;
            }
            if (physics->gravity_scale <= 0.0f)
            {
                physics->gravity_scale = 1.0f;
            }
            else if (physics->gravity_scale <= k_valid_real_epsilon)
            {
                physics->gravity_scale = 0.0f;
            }
            if (physics->maximum_normal_force_contribution <= 0.0f)
            {
                physics->maximum_normal_force_contribution = 3.0f;
            }

            for (long anti_gravity_point_index = 0; anti_gravity_point_index < physics->anti_gravity_points.count; anti_gravity_point_index++)
            {
                s_anti_gravity_point_definition * anti_gravity_point_definition = static_cast<s_anti_gravity_point_definition *>(
                    tag_block_get_element_with_size(&physics->anti_gravity_points, anti_gravity_point_index, sizeof(s_anti_gravity_point_definition)));
                long marker_group_index = render_model_find_marker_group_by_name(model->render_model.index, anti_gravity_point_definition->marker_name);
                if (marker_group_index == NONE)
                {
                    generate_event(_event_error, "objects:vehicle_physics: marker %s not found for vehicle (%s.vehicle) anti gravity point",
                        string_id_get_string_const(anti_gravity_point_definition->marker_name),
                        tag_get_name(vehicle_index));
                }

                anti_gravity_point_definition->runtime_global_material_type = global_material_name_resolve(anti_gravity_point_definition->collision_global_material_name, _material_usage_type_collision);
                if (!anti_gravity_point_definition->runtime_global_material_type.valid())
                {
                    anti_gravity_point_definition->runtime_global_material_type = k_global_material_type_default;
                    generate_event(_event_warning, "objects: vehicle '%s' has no valid collision global material name set for anti gravity point index %d.  Using default material",
                        tag_get_name(vehicle_index),
                        anti_gravity_point_index);
                }
            }

            for (long friction_point_index = 0; friction_point_index < physics->friction_points.count; friction_point_index++)
            {
                s_friction_point_definition * friction_point_definition = static_cast<s_friction_point_definition *>(
                    tag_block_get_element_with_size(&physics->friction_points, friction_point_index, sizeof(s_friction_point_definition)));
                long marker_group_index = render_model_find_marker_group_by_name(model->render_model.index, friction_point_definition->marker_name);
                if (marker_group_index == NONE)
                {
                    generate_event(_event_error, "objects:vehicle_physics: marker %s not found for vehicle (%s.vehicle) friction point",
                        string_id_get_string_const(friction_point_definition->marker_name),
                        tag_get_name(vehicle_index));
                }

                friction_point_definition->runtime_global_material_type = global_material_name_resolve(friction_point_definition->collision_global_material_name, _material_usage_type_collision);
                if (!friction_point_definition->runtime_global_material_type.valid())
                {
                    friction_point_definition->runtime_global_material_type = k_global_material_type_default;
                    generate_event(_event_warning, "objects: vehicle '%s' has no valid collision global material name set for friction point index %d.  Using default material",
                        tag_get_name(vehicle_index),
                        friction_point_index);
                }

                friction_point_definition->runtime_region_index = NONE;
                for (long region_index = 0; region_index < model->runtime_regions.count; region_index++)
                {
                    s_model_region const * region = static_cast<s_model_region const *>(
                        tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));
                    if (region->name == friction_point_definition->region_name)
                    {
                        friction_point_definition->runtime_region_index = region_index;
                        break;
                    }
                }
            }

            model_postprocess_vehicle_anti_gravity_points(physics, vehicle->object.model.index);
            if (valid)
            {
                havok_vehicle_shape_phantom_postprocess(vehicle_index);
            }
        }
    }
}

void havok_vehicle_shape_phantom_postprocess(long vehicle_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, vehicle_index));
    s_havok_vehicle_physics_definition * physics = &vehicle->havok_vehicle_physics;

    physics->suspension_count = 0;
    if (vehicle->object.model.index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, vehicle->object.model.index));
        if (model->render_model.index != NONE)
        {
            s_model_definition const * animation_model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, vehicle->object.model.index));
            if (animation_model->animation.index != NONE && animation_model->runtime_nodes.count > 0)
            {
                c_model_animation_graph const * graph = c_model_animation_graph::get(animation_model->animation.index);
                suspension_animation_iterator iterator;
                while (graph->find_next_vehicle_suspension(&iterator))
                {
                    physics->suspension_count++;
                    SET_FLAG(physics->flags, _havok_vehicle_physics_definition_has_suspension_bit, true);
                }
            }
        }
    }
    havok_vehicle_physics_definition_fixup(physics);
}

void model_postprocess_vehicle_anti_gravity_points(s_havok_vehicle_physics_definition * physics, long model_index)
{
    s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, model_index));
    for (long anti_gravity_point_index = 0; anti_gravity_point_index < physics->anti_gravity_points.count; anti_gravity_point_index++)
    {
        s_anti_gravity_point_definition * anti_gravity_point_definition = static_cast<s_anti_gravity_point_definition *>(
            tag_block_get_element_with_size(&physics->anti_gravity_points, anti_gravity_point_index, sizeof(s_anti_gravity_point_definition)));
        anti_gravity_point_definition->runtime_damage_source_region_index = NONE;
        if (anti_gravity_point_definition->damage_source_region_name != k_string_id_invalid &&
            anti_gravity_point_definition->damage_source_region_name != k_string_id_empty_string)
        {
            short damage_source_region_index = NONE;
            for (long region_index = 0; region_index < model->runtime_regions.count; region_index++)
            {
                s_model_region const * region = static_cast<s_model_region const *>(
                    tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));
                if (region->name == anti_gravity_point_definition->damage_source_region_name)
                {
                    damage_source_region_index = static_cast<short>(region_index);
                    break;
                }
            }
            if (damage_source_region_index != NONE)
            {
                anti_gravity_point_definition->runtime_damage_source_region_index = damage_source_region_index;
            }
        }
    }
}

bool havok_vehicle_physics_has_suspension(s_havok_vehicle_physics_definition const * physics)
{
    return TEST_BIT(physics->flags, _havok_vehicle_physics_definition_has_suspension_bit) != 0;
}

void havok_vehicle_physics_definition_fixup(s_havok_vehicle_physics_definition * physics)
{
}

void havok_vehicle_physics_definition_teardown(s_havok_vehicle_physics_definition * physics)
{
}

/* ---------- private code */
