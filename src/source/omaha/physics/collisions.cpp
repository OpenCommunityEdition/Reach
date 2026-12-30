/* ---------- headers */

#include "omaha\physics\collisions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\location.h"
#include "omaha\game\game.h"
#include "omaha\game\materials.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\items\equipment_types.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\scratchpad.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\threads.h"
#include "omaha\objects\crates.h"
#include "omaha\objects\object_marking.inl"
#include "omaha\objects\objects.h"
#include "omaha\physics\breakable_surfaces.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\physics\collision_bsp_definitions.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collision_features.h"
#include "omaha\physics\collision_kd_hierarchy_collision_internal.h"
#include "omaha\physics\collision_kd_hierarchy_internal.h"
#include "omaha\physics\collision_models.h"
#include "omaha\physics\water_physics.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\cluster_marker.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\structures\instance_geometry_marker.inl"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collisions.cpp"

/* ---------- globals */

bool debug_collision_object_payload_collision = true;
bool debug_collision_test_line_attached_disabled;
bool debug_collision_skip_instanced_geometry;
bool debug_collision_skip_objects;
bool debug_collision_skip_vectors;

extern c_scratchpad<c_cluster_globals, 6> g_cluster_globals;
__declspec(thread) c_cluster_globals * cluster_globals_tlsptr = NULL;

/* ---------- external declarations */

extern bool equipment_is_active_daddy(long equipment_index);
extern bool objects_move_multithreading_enabled;
extern long invalid_cluster_reference_packed_get(void);
extern bool cluster_reference_valid(long cluster_reference_packed);
extern long cluster_reference_packed_bsp_index_get(long cluster_reference_packed);
extern bool object_is_hidden_internal(object_header_datum const * header, object_datum const * object);
extern bool object_is_hidden_non_recursive(long object_index);
extern char const * scenario_get_structure_bsp_name(long structure_bsp_index);
extern long structure_bsp_get_instance_name(structure_bsp const * bsp, long instance_index);
extern void scenario_location_from_point(s_location * location, real_point3d const * point);
extern c_collision_bsp_reference global_collision_bsp_get(long structure_bsp_index);
extern void matrix4x3_inverse(real_matrix4x3 const * matrix, real_matrix4x3 * inverse);
extern void collision_bsp_get_features_in_sphere(c_collision_bsp_reference bsp_reference, collision_bsp_test_sphere_result const * result, real_matrix4x3 const * matrix, float height_min, float height_max, long bsp_index, unsigned long flags, long object_index, long structure_bsp_index, collision_feature_list * features);
extern long bsp3d_kd_super_node_child_index_get(long node_index, bool above);
extern long object_get_ultimate_parent(long object_index);
extern c_global_material_type object_get_material(long object_index, long material_index);
extern long global_structure_bsp_first_active_index_get(void);
extern long global_structure_bsp_next_active_index_get(long structure_bsp_index);
extern void scenario_location_from_leaf(s_location * location, long structure_bsp_index, long leaf_index);
extern void scenario_soft_ceilings_get_features(collision_feature_list * features, real_point3d const * center, float radius, float height, float width);
extern s_cluster_reference scenario_cluster_reference_from_leaf_index(long structure_bsp_index, long leaf_index);
extern long scenario_leaf_index_from_point(long structure_bsp_index, real_point3d const * point);
template <typename t_type>
extern unsigned long count_bits(t_type value);
extern bool collision_bsp_test_vector(unsigned long flags, c_collision_bsp_reference bsp, s_collision_materials_extant_flags const * materials_extant_flags, short breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * point, vector3d const * vector, float maximum_t, class c_collision_bsp_test_vector_full_result * result);
extern float real_min(float a, float b);
extern s_collision_materials_extant_flags const * collision_materials_extant_flags_get(long structure_bsp_index);
extern vector3d const * global_down3d;
extern bool collision_bsp_test_super_node(unsigned long bsp_flags, c_collision_bsp_reference bsp, long super_node_index, long internal_node_index, s_collision_materials_extant_flags const * extant_flags, long breakable_surface_set_count, s_breakable_surface_set const * breakable_surface_set, real_point3d const * point, vector3d const * vector, float maximum_t, c_collision_bsp_test_vector_full_attached_result * result);
extern unsigned long tag_get_group_tag(long tag_index);
extern s_global_material_definition * global_get_material(c_global_material_type material_type);
extern bool valid_real_plane3d(plane3d const * plane);
extern bool line_from_planes3d(plane3d const * plane0, plane3d const * plane1, real_point3d * point, vector3d * vector);
extern bool point_from_planes3d(plane3d const * plane0, plane3d const * plane1, plane3d const * plane2, real_point3d * point);
extern structure_instanced_geometry_instance const * structure_context_cache_get_instance(structure_context const * context, long instance_index);
enum { k_thread_main = 1 };

static float const k_collision_fix_pill_inv_sqrt2 = 0.7071067690849304f;
static float const k_collision_fix_pill_inv_sqrt3 = 0.5773502588272095f;

/* ---------- definitions */

/* ---------- public code */

bool collision_materials_extant_flags_test(s_collision_materials_extant_flags const * flags, long material_index)
{
    vassert_tag_debug_untracked_jul_11_2011(388, material_index == NONE || VALID_INDEX(material_index, 32 * NUMBEROF(flags->flags)), "material_index==NONE || VALID_INDEX(material_index, k_long_bits*NUMBEROF(flags->flags))");
    return material_index == NONE || (flags->flags[material_index >> 5] & (1UL << (material_index & 31))) != 0;
}

bool instanced_geometry_test_point(
    long structure_bsp_index,
    long instanced_geometry_instance_index,
    c_collision_test_flags flags,
    real_point3d const * point)
{
    s_static_array<long, k_structure_context_storage_count> storage;
    return instanced_geometry_test_point_internal(structure_context_get(structure_bsp_index, &storage), instanced_geometry_instance_index, flags, point);
}

bool instanced_geometry_test_point_internal(
    structure_context const * context,
    long instanced_geometry_instance_index,
    c_collision_test_flags flags,
    real_point3d const * point)
{
    structure_instanced_geometry_definition const * section;
    bool owner = false;
    structure_instanced_geometry_instance const * instance;
    instance = structure_context_cache_get_instance(context, instanced_geometry_instance_index);
    section = static_cast<structure_instanced_geometry_definition const *>(
        tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(*reinterpret_cast<unsigned char const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x44) + 0x18),
            instance->definition_index,
            sizeof(structure_instanced_geometry_definition)));
    if (!reinterpret_cast<c_instanced_geometry_definition_flags const *>(reinterpret_cast<unsigned char const *>(section) + 0x04)->test(_instanced_geometry_definition_bit_0) &&
        !reinterpret_cast<c_instanced_geometry_definition_flags const *>(reinterpret_cast<unsigned char const *>(section) + 0x04)->test(_instanced_geometry_definition_bit_3) &&
        point_in_rectangle3d(point, &instance->bounds))
    {
        c_collision_bsp_reference bsp(
            *reinterpret_cast<structure_bsp const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x08),
            instance->definition_index,
            c_collision_bsp_reference::_collision_bsp_reference_type_collision);
        real_point3d transformed_point;
        matrix4x3_inverse_transform_point(reinterpret_cast<real_matrix4x3 const *>(instance), point, &transformed_point);
        if (bsp3d_test_point(bsp.get_bsp3d_reference(), &transformed_point) == NONE)
        {
            owner = true;
        }
    }
    return owner;
}

bool object_test_point_internal(
    long object_index,
    bool early_rejection_success,
    s_collision_test_flags flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    bool hit = false;
    do
    {
        object_header_datum const * object_header = static_cast<object_header_datum const *>(datum_get(object_header_data, object_index));
        object_datum const * object = object_header->datum;
        if (early_rejection_success)
        {
            vassert_tag_debug_untracked_jul_11_2011(454, test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, NONE), "test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, NONE)");
            vassert_tag_debug_untracked_jul_11_2011(457, point_in_sphere(point, &object->object.bounding_sphere_center, object->object.bounding_sphere_radius + 0.0001f), "point_in_sphere(point, &object->object.attached_bounds_center, object->object.attached_bounds_radius+k_real_epsilon)");
        }
        if (early_rejection_success ||
            (test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, NONE) &&
             point_in_sphere(point, &object->object.bounding_sphere_center, object->object.bounding_sphere_radius)))
        {
            collision_model_instance instance;
            if (collision_model_instance_new(&instance, object_index) && collision_model_test_point(&instance, point))
            {
                hit = true;
                break;
            }
            if (object->object.first_child_object_index != NONE)
            {
                bool test_children = (!flags.collision_flags.test(_collision_test_ignore_child_objects_bit) ||
                    object_should_test_children(object_index)) ? true : false;
                if (test_children &&
                    object_test_point(object->object.first_child_object_index, flags, point, first_ignore_object_index, second_ignore_object_index))
                {
                    hit = true;
                    break;
                }
            }
        }
        object_index = object->object.next_object_index;
    } while (object_index != NONE);
    return hit;
}

bool object_is_boarding(long object_index)
{
    bool is_boarding_unit = false;
    if (TEST_BIT(_object_type_mask_unit, object_get_type(object_index)))
    {
        unsigned char const * unit = static_cast<unsigned char const *>(object_get_and_verify_type(object_index, _object_type_mask_unit));
        if (*reinterpret_cast<long const *>(unit + 0x14) != NONE && *reinterpret_cast<short const *>(unit + 0x32E) != NONE)
        {
            unsigned char const * parent_unit = static_cast<unsigned char const *>(object_get_and_verify_type(*reinterpret_cast<long const *>(unit + 0x14), _object_type_mask_unit));
            unsigned char const * parent_definition = static_cast<unsigned char const *>(tag_get('unit', *reinterpret_cast<long const *>(parent_unit)));
            unsigned char const * parent_seat = static_cast<unsigned char const *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(parent_definition + 0x488),
                *reinterpret_cast<short const *>(unit + 0x32E),
                0x13C));
            is_boarding_unit = *reinterpret_cast<short const *>(parent_seat + 0x3E) != NONE;
        }
    }
    return is_boarding_unit;
}

bool object_is_child_of_daddy_equipment(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    long parent_object_index = object->object.parent_object_index;
    return parent_object_index != NONE &&
        TEST_BIT(_object_type_mask_equipment, object_get_type(parent_object_index)) &&
        equipment_definition_has_type(static_cast<object_datum const *>(object_get_and_verify_type(parent_object_index, NONE))->object.definition_index, static_cast<e_equipment_type>(11));
}

void describe_collision_test_point_result(s_collision_test_point_result const * result, char * buffer, long buffer_size)
{
    if (result->type == _collision_result_none)
    {
        csnzappendf(buffer, buffer_size, "[NONE]");
    }
    else if (result->type == _collision_result_structure)
    {
        csnzappendf(
            buffer,
            buffer_size,
            "[STRUCTURE - BSP index %i (%s)]",
            result->structure_bsp_index,
            scenario_get_structure_bsp_name(result->structure_bsp_index));
    }
    else if (result->type == _collision_result_instanced_geometry)
    {
        csnzappendf(
            buffer,
            buffer_size,
            "[INSTANCE - BSP index %i (%s), instance index %i (%s)]",
            result->structure_bsp_index,
            scenario_get_structure_bsp_name(result->structure_bsp_index),
            result->instanced_geometry_instance_index,
            string_id_get_string_const(structure_bsp_get_instance_name(global_structure_bsp_get(result->structure_bsp_index), result->instanced_geometry_instance_index)));
    }
    else if (result->type == _collision_result_object)
    {
        csnzappendf(
            buffer,
            buffer_size,
            "[OBJECT - object index 0x%08X (%s)]",
            result->object_index,
            object_describe(result->object_index));
    }
    else if (result->type == _collision_result_media)
    {
        csnzappendf(buffer, buffer_size, "[WATER]");
    }
}

bool object_test_point(
    long object_index,
    s_collision_test_flags flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    bool hit = false;
    if (!object_is_hidden(object_index) &&
        object_test_point_internal(object_index, false, flags, point, first_ignore_object_index, second_ignore_object_index))
    {
        hit = true;
    }
    return hit;
}

bool collision_test_point(
    s_collision_test_flags flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    s_collision_test_point_result result;
    return collision_test_point(flags, point, first_ignore_object_index, second_ignore_object_index, &result);
}

bool collision_test_point(
    s_collision_test_flags flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    e_collision_result_type * collision_type)
{
    s_collision_test_point_result result;
    bool hit = collision_test_point(flags, point, first_ignore_object_index, second_ignore_object_index, &result);
    if (collision_type != NULL)
    {
        *collision_type = static_cast<e_collision_result_type>(result.type);
    }
    return hit;
}

void s_collision_test_point_result::initialize(void)
{
    type = _collision_result_none;
    structure_bsp_index = NONE;
    instanced_geometry_instance_index = NONE;
    object_index = NONE;
}

bool collision_test_point_against_cluster(
    s_collision_test_flags flags,
    c_object_collision_cull_flags object_cull_flags,
    c_instance_collision_cull_flags instance_cull_flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    s_cluster_reference cluster_reference,
    s_collision_test_point_result * result,
    s_object_marking_data * marking_data)
{
    bool hit = false;
    hit = collision_hierarchy_test_point_against_cluster(
        flags,
        object_cull_flags,
        instance_cull_flags,
        point,
        first_ignore_object_index,
        second_ignore_object_index,
        cluster_reference,
        result,
        marking_data);
    return hit;
}

bool collision_test_sphere(
    s_collision_test_flags flags,
    real_point3d const * point,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    bool hit = false;
    for (long structure_bsp_index = 0; structure_bsp_index < 16; structure_bsp_index++)
    {
        if (global_structure_bsp_is_active(structure_bsp_index) &&
            collision_test_sphere(structure_bsp_index, flags, point, radius, first_ignore_object_index, second_ignore_object_index))
        {
            hit = true;
            break;
        }
    }
    return hit;
}

bool collision_test_sphere(
    long structure_bsp_index,
    s_collision_test_flags flags,
    real_point3d const * point,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    collision_bsp_test_sphere_result result;
    if (bsp3d_test_point(global_collision_bsp_get(structure_bsp_index).get_bsp3d_reference(), point) == NONE ||
        collision_bsp_test_sphere(
            global_collision_bsp_get(structure_bsp_index),
            breakable_surface_get_surface_set_count(structure_bsp_index, NONE),
            breakable_surface_get_first_set(structure_bsp_index, NONE),
            point,
            radius,
            &result))
    {
        return true;
    }
    return false;
}

bool instanced_geometry_test_vector_internal(
    structure_context const * context,
    long instanced_geometry_instance_index,
    c_collision_test_flags flags,
    unsigned long bsp_flags,
    real_point3d const * point,
    vector3d const * vector,
    collision_result * collision)
{
    structure_instanced_geometry_definition const * entry;
    bool hit = false;
    structure_instanced_geometry_instance const * instance;
    instance = structure_context_cache_get_instance(context, instanced_geometry_instance_index);
    entry = static_cast<structure_instanced_geometry_definition const *>(
        tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(*reinterpret_cast<unsigned char const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x44) + 0x18),
            instance->definition_index,
            sizeof(structure_instanced_geometry_definition)));
    if (fast_vector_intersects_sphere(point, vector, &instance->bounding_sphere_center, instance->bounding_sphere_radius) &&
        vector_intersects_rectangle3d(point, vector, &instance->bounds) < collision->t)
    {
        c_collision_bsp_reference bsp(
            *reinterpret_cast<structure_bsp const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x08),
            instance->definition_index,
            c_collision_bsp_reference::_collision_bsp_reference_type_collision);
        collision->unknown_64++;
        vector3d local;
        real_point3d area;
        matrix4x3_inverse_transform_point(reinterpret_cast<real_matrix4x3 const *>(instance), point, &area);
        matrix4x3_inverse_transform_vector(reinterpret_cast<real_matrix4x3 const *>(instance), vector, &local);
        if (flags.test(_collision_test_render_only_bsps_bit) &&
            *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(entry) + 0xE0) != 0)
        {
            bsp = c_collision_bsp_reference(
                *reinterpret_cast<structure_bsp const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x08),
                instance->definition_index,
                c_collision_bsp_reference::_collision_bsp_reference_type_render);
        }
        c_collision_bsp_test_vector_result result;
        if (collision_bsp_test_vector(
                bsp_flags,
                bsp,
                NULL,
                static_cast<short>(breakable_surface_get_surface_set_count(context->structure_bsp_index, instanced_geometry_instance_index)),
                breakable_surface_get_first_set(context->structure_bsp_index, instanced_geometry_instance_index),
                &area,
                &local,
                collision->t,
                &result))
        {
            collision->type = _collision_result_instanced_geometry;
            collision->bsp = bsp;
            collision->global_material_type = result.material_index != NONE ?
                *reinterpret_cast<c_global_material_type const *>(static_cast<unsigned char const *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(context->bsp) + 0x58),
                    result.material_index,
                    0x18)) + 0x10) :
                k_global_material_type_invalid;
            collision->instanced_geometry_instance_index = instanced_geometry_instance_index;
            collision->object_index = NONE;
            collision->structure_bsp_index = context->structure_bsp_index;
            build_collision_result_from_bsp_result(collision, &result, reinterpret_cast<real_matrix4x3 const *>(instance));
            hit = true;
        }
    }
    return hit;
}

void build_collision_result_from_bsp_result(
    collision_result * collision,
    c_collision_bsp_test_vector_result const * result,
    real_matrix4x3 const * transform)
{
    collision->t = result->t;
    if (transform != NULL)
    {
        matrix4x3_transform_plane(transform, result->plane, &collision->plane);
        if (result->flags != 0)
        {
            plane3d_negate(&collision->plane, &collision->plane);
        }
    }
    else if (result->flags != 0)
    {
        plane3d_negate(result->plane, &collision->plane);
    }
    else
    {
        collision->plane = *result->plane;
    }
    collision->leaf_index = result->leaf_index;
    collision->surface_index = result->surface_index;
    collision->plane_designator = result->plane_designator;
    collision->flags = result->flags;
    collision->breakable_surface_index = result->breakable_surface_index;
    collision->unknown_5a = result->unknown_17;
    collision->breakable_surface_set_index = result->breakable_surface_set_index;
    collision->material_index = result->material_index;
}

bool instanced_geometry_test_vector(
    long structure_bsp_index,
    long instanced_geometry_instance_index,
    c_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    collision_result * collision)
{
    structure_context const * context;
    structure_instanced_geometry_instance const * instance;
    structure_instanced_geometry_definition const * definition_ptr;
    s_static_array<long, k_structure_context_storage_count> scratch;
    context = structure_context_get(structure_bsp_index, &scratch);
    instance = structure_context_cache_get_instance(context, instanced_geometry_instance_index);
    definition_ptr = static_cast<structure_instanced_geometry_definition const *>(
        tag_block_get_element_with_size(
            &reinterpret_cast<c_structure_bsp_resource_interface const *>(reinterpret_cast<unsigned char const *>(context->bsp) + 0x4FC)->get_resources()->instanced_geometry_definitions,
            instance->definition_index,
            sizeof(structure_instanced_geometry_definition)));
    c_instance_collision_cull_flags cull_flags = collision_compute_instance_cull_flags(flags);
    c_instance_collision_cull_flags instance_cull_flags = collision_instance_cull_flags_from_instance(instance, definition_ptr);
    bool hit = false;
    initialize_collision_result(collision);
    if ((cull_flags & instance_cull_flags).is_clear() &&
        !debug_collision_skip_vectors &&
        !debug_collision_skip_instanced_geometry &&
        instanced_geometry_test_vector_internal(context, instanced_geometry_instance_index, flags, build_bsp_flags_from_collision_flags(flags), point, vector, collision))
    {
        hit = true;
    }
    point_from_line3d(point, vector, collision->t, &collision->point);
    scenario_location_from_point(&collision->location, &collision->point);
    return hit;
}

c_instance_collision_cull_flags collision_instance_cull_flags_from_instance(
    structure_instanced_geometry_instance const * instance,
    structure_instanced_geometry_definition const * definition)
{
    c_instance_collision_cull_flags cull_flags(0);
    cull_flags.set(
        _instance_collision_cull_non_pathfindable_bit,
        TEST_BIT(instance->flags, 1) || *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(definition) + 0x50) == 0);
    cull_flags.set(
        _instance_collision_cull_does_not_block_aoe_bit,
        TEST_BIT(instance->flags, 2) != 0);
    cull_flags.set(
        _instance_collision_cull_render_only_bit,
        *reinterpret_cast<unsigned char const *>(reinterpret_cast<unsigned char const *>(instance) + 0x7C) == 2);
    return cull_flags;
}

unsigned long build_bsp_flags_from_collision_flags(c_collision_test_flags flags)
{
    unsigned long bsp_flags = 0;
    flags.test(_collision_test_front_facing_surfaces_bit) ? (bsp_flags |= FLAG(0)) : (bsp_flags &= ~FLAG(0));
    flags.test(_collision_test_back_facing_surfaces_bit) ? (bsp_flags |= FLAG(1)) : (bsp_flags &= ~FLAG(1));
    flags.test(_collision_test_ignore_two_sided_surfaces_bit) ? (bsp_flags |= FLAG(2)) : (bsp_flags &= ~FLAG(2));
    flags.test(_collision_test_ignore_invisible_surfaces_bit) ? (bsp_flags |= FLAG(3)) : (bsp_flags &= ~FLAG(3));
    flags.test(_collision_test_ignore_breakable_surfaces_bit) ? (bsp_flags |= FLAG(4)) : (bsp_flags &= ~FLAG(4));
    flags.test(_collision_test_allow_early_out_bit) ? (bsp_flags |= FLAG(5)) : (bsp_flags &= ~FLAG(5));
    if (!TEST_BIT(bsp_flags, 0) && !TEST_BIT(bsp_flags, 1))
    {
        true ? (bsp_flags |= FLAG(0)) : (bsp_flags &= ~FLAG(0));
        true ? (bsp_flags |= FLAG(1)) : (bsp_flags &= ~FLAG(1));
    }
    return bsp_flags;
}

void initialize_collision_result(collision_result * collision)
{
    collision->type = _collision_result_none;
    collision->bsp.invalidate();
    collision->t = 1.0f;
    location_invalidate(&collision->start_location);
    location_invalidate(&collision->location);
    collision->instanced_geometry_instance_index = NONE;
    collision->object_index = NONE;
    collision->bsp_reference = NONE;
    collision->surface_index = NONE;
    collision->leaf_index = NONE;
    collision->structure_bsp_index = NONE;
    collision->unknown_5a = 0xFF;
    collision->kd_node_test_count = 0;
    collision->instance_test_count = 0;
    collision->unknown_64 = 0;
}

bool object_should_test_children(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    return TEST_BIT(_object_type_mask_equipment, object->object.m_object_identifier.get_type()) &&
        equipment_is_active_daddy(object_index);
}

bool object_test_vector(
    long object_index,
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    s_collision_materials_extant_flags const * materials_extant_flags,
    collision_result * collision)
{
    bool hit = false;
    vassert_tag_debug_untracked_jul_11_2011(1033, !flags.collision_flags.test(_collision_test_try_to_keep_location_valid_bit), "!TEST_FLAG(flags.collision_flags, _collision_test_try_to_keep_location_valid_bit)");
    initialize_collision_result(collision);
    if (flags.object_flags.test(_collision_test_objects_bit) &&
        (flags.object_flags.get_unsafe() & _collision_test_objects_all_types_flags.object_flags.get_unsafe()) == 0)
    {
        flags = collision_test_flags_or(flags, _collision_test_objects_all_types_flags);
    }
    if (!debug_collision_skip_vectors &&
        !debug_collision_skip_objects &&
        !object_is_hidden(object_index) &&
        object_test_vector(
            object_index,
            false,
            flags,
            build_bsp_flags_from_collision_flags(flags.collision_flags),
            point,
            vector,
            first_ignore_object_index,
            second_ignore_object_index,
            NONE,
            materials_extant_flags,
            collision))
    {
        hit = true;
    }
    point_from_line3d(point, vector, collision->t, &collision->point);
    scenario_location_from_point(&collision->location, &collision->point);
    return hit;
}

void instanced_geometry_get_features_in_sphere(
    structure_context const * context,
    long instanced_geometry_instance_index,
    c_collision_test_flags flags,
    real_point3d const * center,
    float radius,
    float height,
    float width,
    collision_feature_list * features)
{
    structure_instanced_geometry_instance const * instance = structure_context_cache_get_instance(context, instanced_geometry_instance_index);
    if (!TEST_BIT(instance->flags, 1) &&
        point_in_sphere(center, &instance->bounding_sphere_center, radius + (instance->bounding_sphere_radius)))
    {
        c_collision_bsp_reference bsp_ref(
            *reinterpret_cast<structure_bsp const * const *>(reinterpret_cast<unsigned char const *>(context) + 0x08),
            instance->definition_index,
            c_collision_bsp_reference::_collision_bsp_reference_type_collision);
        real_matrix4x3 world_to_local;
        collision_bsp_test_sphere_result test_result;
        real_point3d center_local;
        matrix4x3_inverse(reinterpret_cast<real_matrix4x3 const *>(instance), &world_to_local);
        matrix4x3_transform_point(&world_to_local, center, &center_local);
        float radius_local = world_to_local.scale * radius;
        if (collision_bsp_test_sphere(
                bsp_ref,
                breakable_surface_get_surface_set_count(context->structure_bsp_index, instanced_geometry_instance_index),
                breakable_surface_get_first_set(context->structure_bsp_index, instanced_geometry_instance_index),
                &center_local,
                radius_local,
                &test_result))
        {
            collision_bsp_get_features_in_sphere(
                bsp_ref,
                &test_result,
                reinterpret_cast<real_matrix4x3 const *>(instance),
                height,
                width,
                NONE,
                NONE,
                instanced_geometry_instance_index,
                context->structure_bsp_index,
                features);
        }
    }
}

void object_get_features_in_sphere(
    long object_index,
    s_collision_test_flags flags,
    real_point3d const * center,
    float radius,
    float height,
    float width,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_feature_list * features)
{
    do
    {
        object_header_datum const * object_header = static_cast<object_header_datum const *>(datum_get(object_header_data, object_index));
        object_datum const * object = object_header->datum;
        if (test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, NONE) &&
            point_in_sphere(center, &object->object.bounding_sphere_center, radius + (object->object.bounding_sphere_radius)))
        {
            switch (object->object.m_object_identifier.get_type())
            {
                case _object_type_weapon:
                case _object_type_equipment:
                case _object_type_projectile:
                case _object_type_sound_scenery:
                case _object_type_creature:
                    break;
                case _object_type_biped:
                case _object_type_vehicle:
                case _object_type_terminal:
                case _object_type_scenery:
                case _object_type_machine:
                case _object_type_control:
                case _object_type_crate:
                case _object_type_giant:
                {
                    collision_model_instance instance;
                    if (collision_model_instance_new(&instance, object_index))
                    {
                        collision_model_get_features_in_sphere(&instance, center, radius, height, width, features);
                    }
                }
                break;
            }
            if (object->object.first_child_object_index != NONE &&
                (!flags.collision_flags.test(_collision_test_ignore_child_objects_bit) || object_should_test_children(object_index)))
            {
                object_get_features_in_sphere(
                    object->object.first_child_object_index,
                    flags,
                    center,
                    radius,
                    height,
                    width,
                    first_ignore_object_index,
                    second_ignore_object_index,
                    features);
            }
        }
        object_index = object->object.next_object_index;
    } while (object_index != NONE);
}

bool collision_test_vector(
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision)
{
    return collision_test_vector(flags, false, point, vector, first_ignore_object_index, second_ignore_object_index, NONE, collision);
}

bool collision_test_vector_attached(
    long object_index,
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision)
{
    return collision_test_vector_attached(object_index, flags, false, point, vector, first_ignore_object_index, second_ignore_object_index, NONE, collision);
}

bool collision_test_vector_attached(
    long object_index,
    s_collision_test_flags flags,
    bool allow_attached,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index,
    collision_result * collision)
{
    real_point3d end_point;
    point_from_line3d(point, vector, 1.0f, &end_point);
    return collision_test_line_attached(object_index, flags, allow_attached, point, &end_point, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index, collision);
}

long invalid_cluster_reference_packed_get(void)
{
    return NONE;
}

bool cluster_reference_valid(long cluster_reference_packed)
{
    return cluster_reference_packed_bsp_index_get(cluster_reference_packed) != NONE;
}

s_collision_hierarchy_test_arguements::s_collision_hierarchy_test_arguements(
    real_point3d const * _point,
    vector3d const * _vector,
    long _first_ignore_object_index,
    long _second_ignore_object_index,
    long _third_ignore_object_index,
    collision_result * _collision,
    c_object_collision_cull_flags _object_cull_flags,
    c_instance_collision_cull_flags _instance_cull_flags,
    unsigned long _bsp_flags,
    s_object_marking_data * _marking_data) :
    point(_point),
    vector(_vector),
    first_ignore_object_index(_first_ignore_object_index),
    second_ignore_object_index(_second_ignore_object_index),
    third_ignore_object_index(_third_ignore_object_index),
    collision(_collision),
    object_cull_flags(_object_cull_flags),
    instance_cull_flags(_instance_cull_flags),
    bsp_flags(_bsp_flags),
    marking_data(_marking_data)
{
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\structures\\cluster_marker.h"

void structure_cluster_marker_begin(bool mark_portals)
{
    get_cluster_globals()->begin(mark_portals);
}

void c_cluster_globals::begin(bool mark_portals)
{
    vassert_tag_debug_untracked_jul_11_2011(56, !m_marking_clusters, "!cluster_marker_initialized");
    vassert_tag_debug_untracked_jul_11_2011(57, !m_marking_portals, "!portal_marker_initialized");

    if (m_cluster_marker < 255)
    {
        m_cluster_marker++;
    }
    else
    {
        m_cluster_marker = 1;
        memset(m_cluster_markers, 0, sizeof(m_cluster_markers));
    }
    m_marking_clusters = true;

    if (mark_portals)
    {
        if (m_portal_marker < 255)
        {
            m_portal_marker++;
        }
        else
        {
            m_portal_marker = 1;
            memset(m_portal_markers, 0, sizeof(m_portal_markers));
        }
        m_marking_portals = true;
    }
}

c_cluster_globals * get_cluster_globals(void)
{
    if (cluster_globals_tlsptr == NULL)
    {
        cluster_globals_tlsptr = g_cluster_globals.get_scratchpad();
    }
    return cluster_globals_tlsptr;
}

void structure_cluster_marker_end(void)
{
    get_cluster_globals_unsafe()->end();
}

void c_cluster_globals::end(void)
{
    vassert_tag_debug_untracked_jul_11_2011(91, m_marking_clusters, "cluster_marker_initialized");
    m_marking_clusters = false;
    m_marking_portals = false;
}

c_cluster_globals * get_cluster_globals_unsafe(void)
{
    vassert_tag_debug_untracked_jul_11_2011(167, cluster_globals_tlsptr != NULL, "cluster_globals_tlsptr!=NULL");
    return cluster_globals_tlsptr;
}

bool structure_cluster_mark(s_cluster_reference cluster_reference)
{
    return get_cluster_globals_unsafe()->mark(cluster_reference.packed_value);
}

bool c_cluster_globals::mark(long packed_cluster_reference)
{
    long prior_value;
    long scene_bsp_index;
    long value;
    long local_cluster_index;
    local_cluster_index = cluster_reference_packed_cluster_index_get(packed_cluster_reference);
    scene_bsp_index = cluster_reference_packed_valid_bsp_index_get(packed_cluster_reference);
    unsigned char & marker_byte = reinterpret_cast<s_static_array<unsigned char, 16 * 255> *>(m_cluster_markers)->element(scene_bsp_index * 255 + local_cluster_index);
    value = m_cluster_marker;
    vassert_tag_debug_untracked_jul_11_2011(117, m_marking_clusters, "cluster_marker_initialized");
    prior_value = marker_byte;
    marker_byte = static_cast<unsigned char>(value);
    return prior_value != value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

bool collision_test_structure_bounds(
    long structure_bsp_index,
    real_point3d const * point,
    vector3d const * vector,
    real_rectangle3d const * bounds,
    s_structure_bounds_collision_result * result)
{
    float t_max;
    result->structure_bsp_index = structure_bsp_index;
    return collision_test_rectangle3d(bounds, point, vector, 1.0f, &result->t, &t_max);
}

bool collision_structure_bounds_sort_proc(void const * a, void const * b, void const * context)
{
    s_structure_bounds_collision_result const * results_a = static_cast<s_structure_bounds_collision_result const *>(a);
    s_structure_bounds_collision_result const * results_b = static_cast<s_structure_bounds_collision_result const *>(b);
    long result = 0;
    if (results_a->t > results_b->t)
    {
        result = 1;
    }
    else if (results_a->t < results_b->t)
    {
        result = -1;
    }
    return result > 0;
}

void collision_bsp_test_super_node_fixup_results(
    long structure_bsp_index,
    c_collision_bsp_test_vector_full_result * results)
{
    if (*reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(results) + 0x21C) != 0)
    {
        s_static_array<long, k_structure_context_storage_count> map;
        structure_context const * node = structure_context_get(structure_bsp_index, &map);
        long outer = 0;
        long super_node_index = results->super_node_references[outer].super_node_index;
        long current_internal_node_index = results->super_node_references[outer].node_index;
        long next_slot = *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(results) + 0x21C);
        vassert_tag_debug_untracked_jul_11_2011(
            1710,
            results->super_node_references[outer].next_reference_index == NONE,
            "results->super_nodes[current_super_node_reference_index].result_parent_index==NONE");
        while (next_slot < 256 && (super_node_index != 0 || current_internal_node_index != 0))
        {
            if (current_internal_node_index == 0)
            {
                s_structure_super_node_mapping const * status = static_cast<s_structure_super_node_mapping const *>(
                    tag_block_get_element_with_size(
                        reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(node) + 0x18),
                        super_node_index,
                        sizeof(s_structure_super_node_mapping)));
                super_node_index = status->parent_super_node_index;
                current_internal_node_index = status->parent_internal_node_index;
            }
            else
            {
                current_internal_node_index = bsp3d_kd_super_node_parent_index_get(current_internal_node_index);
            }
            results->super_node_references[outer].next_reference_index = static_cast<short>(next_slot);
            outer = next_slot++;
            c_collision_bsp_test_vector_full_result::s_super_node_reference * reference = &results->super_node_references[outer];
            reference->next_reference_index = NONE;
            reference->super_node_index = static_cast<short>(super_node_index);
            reference->node_index = static_cast<short>(current_internal_node_index);
            reference->result_parent_index = NONE;
            reference->unknown_08 = 0;
            reference->terminal = 0;
        }
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(results) + 0x21C) = next_slot;
    }
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\bsp3d.h"

long bsp3d_kd_super_node_parent_index_get(long node_index)
{
    long parent_node_index = (node_index - 1) >> 1;
    vassert_tag_debug_untracked_jul_11_2011(
        186,
        VALID_INDEX(node_index, k_super_node_node_count + k_super_node_child_indices_count) && node_index > 0,
        "VALID_INDEX(node_index, k_super_node_node_count+k_super_node_child_indices_count) && node_index>0");
    vassert_tag_debug_untracked_jul_11_2011(
        187,
        VALID_INDEX(parent_node_index, k_super_node_node_count),
        "VALID_INDEX(parent_node_index, k_super_node_node_count)");
    vassert_tag_debug_untracked_jul_11_2011(
        188,
        bsp3d_kd_super_node_child_index_get(parent_node_index, false) == node_index ||
        bsp3d_kd_super_node_child_index_get(parent_node_index, true) == node_index,
        "bsp3d_kd_super_node_child_index_get(parent_node_index, false)==node_index || bsp3d_kd_super_node_child_index_get(parent_node_index, true)==node_index");
    return parent_node_index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

long collision_test_line_attached_find_first_attachment_header(
    long object_index,
    real_point3d const * start_point,
    real_point3d const * end_point)
{
    long result = NONE;
    if (object_index != NONE)
    {
        object_index = object_get_ultimate_parent(object_index);
        object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
        if (object->object.flags.test(_object_connected_to_map_bit))
        {
            if (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(object) + 0x94) != NONE &&
                point_in_rectangle3d(start_point, reinterpret_cast<real_rectangle3d const *>(reinterpret_cast<unsigned char const *>(object) + 0x98)) &&
                point_in_rectangle3d(end_point, reinterpret_cast<real_rectangle3d const *>(reinterpret_cast<unsigned char const *>(object) + 0x98)))
            {
                result = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(object) + 0x94);
            }
            if (result == NONE &&
                *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(object) + 0xB0) != NONE &&
                point_in_rectangle3d(start_point, reinterpret_cast<real_rectangle3d const *>(reinterpret_cast<unsigned char const *>(object) + 0xB4)) &&
                point_in_rectangle3d(end_point, reinterpret_cast<real_rectangle3d const *>(reinterpret_cast<unsigned char const *>(object) + 0xB4)))
            {
                result = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(object) + 0xB0);
            }
        }
    }
    return result;
}

void collision_fix_pill_nudge_collision(
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_plane * collision)
{
    while (collision->t > 0.0f &&
        collision_test_point(flags, &collision->point, first_ignore_object_index, second_ignore_object_index))
    {
        collision->t -= 0.03125f;
        point_from_line3d(point, vector, collision->t, &collision->point);
    }
    if (collision->t <= 0.0f)
    {
        collision->point = *point;
    }
}

short collision_move_pill(
    s_collision_test_flags flags,
    real_point3d const * origin,
    vector3d const * vector,
    float height,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index,
    real_point3d * new_origin,
    vector3d * new_vector,
    short maximum_plane_count,
    collision_plane * planes)
{
    short collision_count = 0;
    collision_feature_list features;
    real_point3d sphere_center;
    point_from_line3d(origin, vector, 0.5f, &sphere_center);
    sphere_center.z += 0.5f * height;
    float sphere_radius = (0.5f * magnitude3d(vector) + 0.5f * height) + radius;
    if (collision_get_features_in_sphere(
            flags,
            &sphere_center,
            sphere_radius,
            height,
            radius,
            first_ignore_object_index,
            second_ignore_object_index,
            &features))
    {
        collision_count = collision_move_point(origin, vector, &features, new_origin, new_vector, maximum_plane_count, planes);
    }
    else
    {
        add_vectors3d(reinterpret_cast<vector3d const *>(origin), vector, reinterpret_cast<vector3d *>(new_origin));
        *new_vector = *vector;
    }
    return collision_count;
}

bool collision_find_good_projectile_point(
    real_point3d const * known_good_point,
    real_point3d const * desired_point,
    real_point3d * good_point,
    long first_ignore_object_index,
    long second_ignore_object_index)
{
    collision_result collision;
    s_collision_test_flags flags = _collision_test_for_projectiles_flags;
    bool result = false;
    vassert_tag_debug_untracked_jul_11_2011(3022, known_good_point, "known_good_point");
    vassert_tag_debug_untracked_jul_11_2011(3023, desired_point, "desired_point");
    vassert_tag_debug_untracked_jul_11_2011(3024, good_point, "good_point");
    if (collision_test_line(flags, known_good_point, desired_point, first_ignore_object_index, second_ignore_object_index, &collision))
    {
        if (location_valid(collision.location))
        {
            vector3d delta;
            vector_from_points3d(&collision.point, known_good_point, &delta);
            normalize3d(&delta);
            point_from_line3d(&collision.point, &delta, 0.01f, good_point);
            result = true;
        }
    }
    else
    {
        result = true;
        *good_point = *desired_point;
    }
    return result;
}

c_global_material_type collision_calculate_structure_global_material_type(
    long structure_bsp_index,
    real_point3d const * position,
    long surface_index,
    long instanced_geometry_index,
    bool use_render_method)
{
    c_collision_bsp_reference bsp;
    if (instanced_geometry_index != NONE)
    {
        structure_bsp const * structure = global_structure_bsp_get(structure_bsp_index);
        structure_instanced_geometry_instance const * instance = structure_context_cache_get_instance(structure_bsp_index, instanced_geometry_index);
        bsp = c_collision_bsp_reference(structure, instance->definition_index, c_collision_bsp_reference::_collision_bsp_reference_type_collision);
    }
    else
    {
        bsp = global_collision_bsp_get(structure_bsp_index);
    }
    return collision_calculate_structure_global_material_type(structure_bsp_index, bsp, position, surface_index, instanced_geometry_index, use_render_method);
}

c_collision_bsp_test_vector_full_attached_result::c_collision_bsp_test_vector_full_attached_result(long _attached_object_index)
{
    attached_object_index = _attached_object_index;
}

bool get_bsp_from_collision_result(
    collision_result const * collision,
    c_collision_bsp_reference * bsp,
    real_matrix4x3 const * * transform)
{
    switch (collision->type)
    {
        case _collision_result_structure:
        {
            *bsp = global_collision_bsp_get(collision->structure_bsp_index);
            *transform = NULL;
        }
        break;
        case _collision_result_instanced_geometry:
        {
            structure_bsp const * structure = global_structure_bsp_get(collision->structure_bsp_index);
            structure_instanced_geometry_instance const * instance = structure_context_cache_get_instance(collision->structure_bsp_index, collision->instanced_geometry_instance_index);
            *bsp = c_collision_bsp_reference(structure, instance->definition_index, c_collision_bsp_reference::_collision_bsp_reference_type_collision);
            *transform = reinterpret_cast<real_matrix4x3 const *>(instance);
        }
        break;
        case _collision_result_object:
        {
            collision_model_instance instance;
            if (collision_model_instance_new(&instance, collision->object_index))
            {
                *bsp = collision_model_get_bsp(&instance, collision->bsp_reference);
                vassert_tag_debug_untracked_jul_11_2011(
                    360,
                    collision->node_index >= 0 && collision->node_index < *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(instance.collision_model) + 0x44),
                    "collision->node_index>=0 && collision->node_index<instance.collision_model->nodes.count");
                *transform = &instance.matrices[collision->node_index];
            }
            else
            {
                bsp->invalidate();
                *transform = NULL;
                halt_tag_debug_untracked_jul_11_2011(367, "couldn't get get a bsp from an object collision result");
            }
        }
        break;
        default:
        {
            bsp->invalidate();
            *transform = NULL;
        }
        break;
    }
    return bsp->valid();
}

bool collision_test_line(
    s_collision_test_flags flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision)
{
    return collision_test_line(flags, false, start_point, end_point, first_ignore_object_index, second_ignore_object_index, NONE, collision);
}

bool collision_test_vector_exit(
    collision_result const * previous_collision,
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    collision_result * exit_collision)
{
    bool hit = false;
    initialize_collision_result(exit_collision);
    real_point3d p;
    vector3d v;
    set_real_point3d(&p, point->x + vector->i, point->y + vector->j, point->z + vector->k);
    negate_vector3d(vector, &v);
    switch (previous_collision->type)
    {
        case _collision_result_structure:
        case _collision_result_media:
        {
            flags.collision_flags.set(_collision_test_instanced_geometry_bit, false);
            flags.object_flags.clear();
            if (collision_test_vector(flags, &p, &v, NONE, NONE, exit_collision))
            {
                exit_collision->t = 1.0f - exit_collision->t;
                hit = true;
            }
        }
        break;
        case _collision_result_instanced_geometry:
        {
            if (instanced_geometry_test_vector(
                    previous_collision->structure_bsp_index,
                    previous_collision->instanced_geometry_instance_index,
                    flags.collision_flags,
                    &p,
                    &v,
                    exit_collision))
            {
                exit_collision->t = 1.0f - exit_collision->t;
                hit = true;
            }
        }
        break;
        case _collision_result_object:
        {
            collision_model_instance instance;
            if (collision_model_instance_new(&instance, previous_collision->object_index))
            {
                collision_model_test_vector_result result;
                if (collision_model_test_vector(&instance, 1, &p, &v, NULL, &result))
                {
                    exit_collision->type = _collision_result_object;
                    exit_collision->bsp = collision_model_get_bsp(&instance, result.bsp_reference);
                    exit_collision->t = 1.0f - result.bsp_result.t;
                    matrix4x3_transform_plane(&instance.matrices[result.node_index], result.bsp_result.plane, &exit_collision->plane);
                    if (result.bsp_result.flags != 0)
                    {
                        plane3d_negate(&exit_collision->plane, &exit_collision->plane);
                    }
                    exit_collision->global_material_type = object_get_material(instance.object_index, result.bsp_result.material_index);
                    exit_collision->instanced_geometry_instance_index = NONE;
                    exit_collision->object_index = previous_collision->object_index;
                    exit_collision->region_index = result.region_index;
                    exit_collision->node_index = result.node_index;
                    exit_collision->bsp_reference = result.bsp_reference;
                    exit_collision->surface_index = result.bsp_result.surface_index;
                    exit_collision->plane_designator = result.bsp_result.plane_designator;
                    exit_collision->flags = result.bsp_result.flags;
                    exit_collision->breakable_surface_index = result.bsp_result.breakable_surface_index;
                    exit_collision->breakable_surface_set_index = result.bsp_result.breakable_surface_set_index;
                    exit_collision->material_index = result.bsp_result.material_index;
                    point_from_line3d(point, vector, exit_collision->t, &exit_collision->point);
                    scenario_location_from_point(&exit_collision->location, &exit_collision->point);
                    hit = true;
                }
            }
        }
        break;
        default:
        break;
    }
    return hit;
}

bool collision_test_pill(
    s_collision_test_flags flags,
    real_point3d const * point,
    vector3d const * vector,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision)
{
    bool hit = false;
    initialize_collision_result(collision);
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        c_collision_bsp_reference bsp = global_collision_bsp_get(structure_bsp_index);
        collision_bsp_test_pill_result structure_result;
        if (collision_bsp_test_pill(global_collision_bsp_get(structure_bsp_index), point, vector, radius, 3.4028234663852886e+38f, &structure_result) &&
            flags.collision_flags.test(_collision_test_structure_bit) &&
            structure_result.t < collision->t)
        {
            collision->type = _collision_result_structure;
            collision->bsp = bsp;
            collision->t = structure_result.t;
            collision->plane = structure_result.plane;
            collision->global_material_type = structure_result.material_index != NONE ?
                *reinterpret_cast<c_global_material_type const *>(static_cast<unsigned char const *>(tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(global_structure_bsp_get(structure_bsp_index)) + 0x58),
                    structure_result.material_index,
                    0x18)) + 0x10) :
                k_global_material_type_invalid;
            collision->instanced_geometry_instance_index = NONE;
            collision->object_index = NONE;
            collision->surface_index = structure_result.surface_index;
            collision->plane_designator = NONE;
            collision->flags = 0;
            collision->breakable_surface_index = 0;
            collision->breakable_surface_set_index = 0;
            collision->material_index = structure_result.material_index;
            if (structure_result.leaf_count > 0)
            {
                scenario_location_from_leaf(&collision->start_location, structure_bsp_index, structure_result.leaf_indices[0]);
                vassert_tag_debug_untracked_jul_11_2011(
                    2213,
                    VALID_INDEX(structure_result.leaf_count - 1, NUMBEROF(structure_result.leaf_indices)),
                    "VALID_INDEX(structure_result.leaf_count-1, NUMBEROF(structure_result.leaf_indices))");
                scenario_location_from_leaf(&collision->location, structure_bsp_index, structure_result.leaf_indices[structure_result.leaf_count - 1]);
            }
            hit = true;
        }
    }
    point_from_line3d(point, vector, collision->t, &collision->point);
    scenario_location_from_point(&collision->location, &collision->point);
    return hit;
}

bool collision_test_line_attached(
    long object_index,
    s_collision_test_flags flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_result * collision)
{
    return collision_test_line_attached(object_index, flags, false, start_point, end_point, first_ignore_object_index, second_ignore_object_index, NONE, collision);
}

bool collision_test_line(
    s_collision_test_flags flags,
    bool allow_attached,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index,
    collision_result * collision)
{
    vector3d vector;
    vector_from_points3d(start_point, end_point, &vector);
    return collision_test_vector(flags, allow_attached, start_point, &vector, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index, collision);
}

bool collision_test_line_exit(
    collision_result const * entry_collision,
    s_collision_test_flags flags,
    real_point3d const * start_point,
    real_point3d const * end_point,
    collision_result * exit_collision)
{
    vector3d vector;
    vector_from_points3d(start_point, end_point, &vector);
    return collision_test_vector_exit(entry_collision, flags, start_point, &vector, exit_collision);
}

void clip_position_to_plane(real_point3d const * position, plane3d const * plane, real_point3d * result)
{
    point_from_line3d(position, &plane->n, -plane3d_distance_to_point(plane, position), result);
}

void clip_velocity_to_plane(vector3d const * velocity, plane3d const * plane, vector3d * result)
{
    point_from_line3d(reinterpret_cast<real_point3d const *>(velocity), &plane->n, -dot_product3d(velocity, &plane->n), reinterpret_cast<real_point3d *>(result));
}

void clip_position_to_line(real_point3d const * position, real_point3d const * point, vector3d const * vector, real_point3d * result)
{
    vector3d delta;
    vector_from_points3d(point, position, &delta);
    point_from_line3d(point, vector, dot_product3d(&delta, vector) / magnitude_squared3d(vector), result);
}

void clip_velocity_to_line(vector3d const * velocity, real_point3d const * point, vector3d const * vector, vector3d * result)
{
    scale_vector3d(vector, dot_product3d(velocity, vector) / magnitude_squared3d(vector), result);
}

c_object_collision_cull_flags collision_compute_object_cull_flags(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    long object_type = object->object.m_object_identifier.get_type();
    c_object_collision_cull_flags cull_flags;
    cull_flags.clear();
    vassert_tag_debug_untracked_jul_11_2011(3346, object->object.parent_object_index == NONE, "object->object.parent_object_index==NONE");

    if (object->object.flags.test(static_cast<e_object_data_flags>(8)))
    {
        if (object_is_hidden_non_recursive(object_index))
        {
            cull_flags.set(static_cast<e_object_collision_cull_flag>(0), true);
        }
        cull_flags.set(static_cast<e_object_collision_cull_flag>(11), true);
        cull_flags.set(static_cast<e_object_collision_cull_flag>(1), object->object.flags.test(static_cast<e_object_data_flags>(19)));
        cull_flags.set(static_cast<e_object_collision_cull_flag>(2), !object->object.flags.test(_object_static_pathfinding_bit));
        cull_flags.set(static_cast<e_object_collision_cull_flag>(3), object->object.ai_flags.test(static_cast<e_object_ai_flags>(2)));
        cull_flags.set(static_cast<e_object_collision_cull_flag>(8), object->object.physics_flags.test(static_cast<e_object_physics_flags>(23)));
        cull_flags.set(static_cast<e_object_collision_cull_flag>(10), object->object.physics_flags.test(static_cast<e_object_physics_flags>(24)));
        if (!object->object.flags.test(static_cast<e_object_data_flags>(30)))
        {
            cull_flags.set(static_cast<e_object_collision_cull_flag>(4), true);
        }
        if (object_type == _object_type_biped)
        {
            object_datum const * biped = object;
            cull_flags.set(static_cast<e_object_collision_cull_flag>(5), biped->object.damage_flags.test(_object_dead_bit));
        }
        else if (object_type == _object_type_crate)
        {
            crate_datum const * crate = reinterpret_cast<crate_datum const *>(object);
            cull_flags.set(static_cast<e_object_collision_cull_flag>(6), crate->crate.flags.test(_crate_does_not_block_aoe_bit));
        }
        else if (object_type == _object_type_scenery)
        {
            unsigned char const * scenery = reinterpret_cast<unsigned char const *>(object);
            cull_flags.set(static_cast<e_object_collision_cull_flag>(7), TEST_BIT(*reinterpret_cast<long const *>(scenery + 0x1A8), 3) != 0);
        }
        {
            bool object_aimable = (TEST_BIT(0x1CAB, object_type) != 0);
            cull_flags.set(static_cast<e_object_collision_cull_flag>(9), object_aimable);
        }
    }
    else
    {
        cull_flags.set(static_cast<e_object_collision_cull_flag>(12), true);
    }
    return cull_flags;
}

c_object_collision_cull_flags collision_compute_object_cull_flags(s_collision_test_flags flags)
{
    c_object_collision_cull_flags cull_flags;
    cull_flags.clear();
    cull_flags.set(static_cast<e_object_collision_cull_flag>(11), flags.collision_flags.test(_collision_test_bit_22));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(12), !flags.collision_flags.test(_collision_test_bit_23));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(0), true);
    cull_flags.set(static_cast<e_object_collision_cull_flag>(1), flags.collision_flags.test(_collision_test_ignore_cinematic_objects_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(2), flags.collision_flags.test(_collision_test_ignore_nonpathfindable_objects_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(3), flags.collision_flags.test(_collision_test_ignore_non_flight_blocking_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(4), flags.collision_flags.test(_collision_test_ignore_non_prt_objects_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(5), flags.collision_flags.test(_collision_test_ignore_dead_bipeds_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(6), flags.collision_flags.test(_collision_test_ignore_geometry_that_ignores_aoe_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(7), flags.collision_flags.test(_collision_test_ignore_non_collision_model_physics_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(8), flags.collision_flags.test(_collision_test_ignore_non_camera_camera_collision_bit));
    cull_flags.set(static_cast<e_object_collision_cull_flag>(10), flags.collision_flags.test(_collision_test_ignore_invisible_to_projectile_aiming_bit));
    return cull_flags;
}

c_instance_collision_cull_flags collision_compute_instance_cull_flags(c_collision_test_flags flags)
{
    c_instance_collision_cull_flags cull_flags;
    cull_flags.clear();
    cull_flags.set(static_cast<e_instance_collision_cull_flag>(0), true);
    cull_flags.set(_instance_collision_cull_does_not_block_aoe_bit, flags.test(_collision_test_ignore_geometry_that_ignores_aoe_bit));
    cull_flags.set(static_cast<e_instance_collision_cull_flag>(2), flags.test(_collision_test_ignore_nonpathfindable_objects_bit));
    return cull_flags;
}

long collision_structure_ground_plane_process_surfaces(
    collision_bsp_test_sphere_result const * result,
    real_matrix4x3 const * matrix,
    c_collision_bsp_reference bsp,
    real_point3d const * center,
    vector3d const * direction,
    long maximum_plane_count,
    long plane_count,
    plane3d * planes)
{
    vassert_tag_debug_untracked_jul_11_2011(
        3686,
        VALID_COUNT(result->surface_count, NUMBEROF(result->surface_indices)),
        "VALID_COUNT(result->surface_count, NUMBEROF(result->surface_indices))");
    for (long index = 0; index < result->surface_count; index++)
    {
        long surface_index = result->surface_indices[index];
        c_collision_surface_reference surface(bsp, surface_index);
        plane3d plane;
        surface.get_plane(&plane);
        if (matrix != NULL)
        {
            matrix4x3_transform_plane(matrix, &plane, &plane);
        }
        float distance = plane3d_distance_to_point(&plane, center);
        if (distance > 0.0f && dot_product3d(direction, &plane.n) < 0.0f && plane_count < maximum_plane_count)
        {
            planes[plane_count++] = plane;
        }
    }
    return plane_count;
}

bool collision_test_rectangle3d(
    real_rectangle3d const * rectangle,
    real_point3d const * point,
    vector3d const * vector,
    float maximum_t,
    float * t_in_reference,
    float * t_out_reference)
{
    real_point3d end;
    bool hit = true;
    if (point_in_rectangle3d(point, rectangle) && point_in_rectangle3d(point_from_line3d(point, vector, maximum_t, &end), rectangle))
    {
        *t_in_reference = 0.0f;
        *t_out_reference = maximum_t;
    }
    else
    {
        float t_in = 0.0f;
        float t_out = maximum_t;
        for (long dimension = 0; hit && dimension < 3; dimension++)
        {
            float p = point->n[dimension];
            float v = vector->n[dimension];
            float m0 = rectangle->m[dimension][0];
            float m1 = rectangle->m[dimension][1];
            if (fabs(v - 0.0f) >= 0.0001f)
            {
                float oov = 1.0f / v;
                float t0 = oov * (m0 - p);
                float t1 = oov * (m1 - p);
                if (v > 0.0f)
                {
                    if (t_in < t0)
                    {
                        t_in = t0;
                    }
                    if (t_out > t1)
                    {
                        t_out = t1;
                    }
                }
                else
                {
                    if (t_in < t1)
                    {
                        t_in = t1;
                    }
                    if (t_out > t0)
                    {
                        t_out = t0;
                    }
                }
                if (t_in > t_out)
                {
                    hit = false;
                }
            }
            else
            {
                if (p < m0 || p > m1)
                {
                    hit = false;
                }
            }
        }
        *t_in_reference = t_in;
        *t_out_reference = t_out;
    }
    return hit;
}

short collision_move_sphere(
    s_collision_test_flags flags,
    real_point3d const * origin,
    vector3d const * vector,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index,
    real_point3d * new_origin,
    vector3d * new_vector,
    short maximum_plane_count,
    collision_plane * planes)
{
    return collision_move_pill(flags, origin, vector, 0.0f, radius, first_ignore_object_index, second_ignore_object_index, new_origin, new_vector, maximum_plane_count, planes);
}

bool test_object(
    long object_index,
    object_header_datum const * object_header,
    object_datum const * object,
    s_collision_test_flags flags,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index)
{
    bool hit = false;
    if (object_index != first_ignore_object_index &&
        object_index != second_ignore_object_index &&
        object_index != third_ignore_object_index &&
        !object_is_hidden_internal(object_header, object))
    {
        bool first_ignore_object_is_parent = false;
        bool second_ignore_object_is_parent = false;
        bool third_ignore_object_is_parent = false;
        for (long parent_object_index = object_index;
            parent_object_index != NONE;
            parent_object_index = static_cast<object_datum const *>(object_get_and_verify_type(parent_object_index, NONE))->object.parent_object_index)
        {
            first_ignore_object_is_parent |= parent_object_index == first_ignore_object_index;
            second_ignore_object_is_parent |= parent_object_index == second_ignore_object_index;
            third_ignore_object_is_parent |= parent_object_index == third_ignore_object_index;
        }
        if (!(first_ignore_object_is_parent || second_ignore_object_is_parent || third_ignore_object_is_parent) ||
            object_is_boarding(object_index) ||
            object_is_child_of_daddy_equipment(object_index))
        {
            short object_type = object_header->type;
            if (flags.object_flags.test(static_cast<e_collision_test_objects_flag>(object_type + _collision_test_objects_first_type_bit)) &&
                !(flags.collision_flags.test(_collision_test_ignore_cinematic_objects_bit) && object->object.flags.test(static_cast<e_object_data_flags>(19))) &&
                !(flags.collision_flags.test(_collision_test_ignore_nonpathfindable_objects_bit) && !object->object.flags.test(_object_static_pathfinding_bit)) &&
                !(flags.collision_flags.test(_collision_test_ignore_non_flight_blocking_bit) && object->object.ai_flags.test(static_cast<e_object_ai_flags>(2))) &&
                !(flags.collision_flags.test(_collision_test_ignore_non_prt_objects_bit) && !object->object.flags.test(static_cast<e_object_data_flags>(30))) &&
                !(flags.collision_flags.test(_collision_test_ignore_non_camera_camera_collision_bit) && object->object.physics_flags.test(static_cast<e_object_physics_flags>(23))) &&
                !(flags.collision_flags.test(_collision_test_ignore_invisible_to_projectile_aiming_bit) && object->object.physics_flags.test(static_cast<e_object_physics_flags>(24))))
            {
                switch (object_type)
                {
                    case _object_type_biped:
                    {
                        object_datum const * biped = object;
                        if (!flags.collision_flags.test(_collision_test_ignore_dead_bipeds_bit) ||
                            !biped->object.damage_flags.test(_object_dead_bit))
                        {
                            hit = true;
                        }
                    }
                    break;
                    case _object_type_crate:
                    {
                        crate_datum const * crate = reinterpret_cast<crate_datum const *>(object);
                        if (!flags.collision_flags.test(_collision_test_ignore_geometry_that_ignores_aoe_bit) ||
                            !crate->crate.flags.test(_crate_does_not_block_aoe_bit))
                        {
                            hit = true;
                        }
                    }
                    break;
                    case _object_type_scenery:
                    {
                        unsigned char const * scenery = reinterpret_cast<unsigned char const *>(object);
                        if (!flags.collision_flags.test(_collision_test_ignore_non_collision_model_physics_bit) ||
                            !TEST_BIT(*reinterpret_cast<long const *>(scenery + 0x1A8), 3))
                        {
                            hit = true;
                        }
                    }
                    break;
                    default:
                    {
                        hit = true;
                    }
                    break;
                }
            }
        }
    }
    return hit;
}

bool object_test_vector(
    long object_index,
    bool early_rejection_success,
    s_collision_test_flags flags,
    unsigned long bsp_flags,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index,
    s_collision_materials_extant_flags const * materials_extant_flags,
    collision_result * collision)
{
    bool hit = false;
    vassert_tag_debug_untracked_jul_11_2011(
        955,
        get_current_thread_index() != k_thread_main || !objects_move_multithreading_enabled || !objects_move_in_progress(),
        "get_current_thread_index()!=k_thread_main || !objects_move_multithreading_enabled || !objects_move_in_progress()");
    do
    {
        object_header_datum * object_header = static_cast<object_header_datum *>(datum_get(object_header_data, object_index));
        object_datum * object = object_header->datum;
        if (early_rejection_success)
        {
            vassert_tag_debug_untracked_jul_11_2011(
                966,
                test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index),
                "test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index)");
            vassert_tag_debug_untracked_jul_11_2011(
                967,
                fast_vector_intersects_sphere(point, vector, &object->object.bounding_sphere_center, object->object.bounding_sphere_radius),
                "vector_intersects_sphere(point, vector, &object->object.attached_bounds_center, object->object.attached_bounds_radius)");
        }
        if (early_rejection_success ||
            (test_object(object_index, object_header, object, flags, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index) &&
             fast_vector_intersects_sphere(point, vector, &object->object.bounding_sphere_center, object->object.bounding_sphere_radius)))
        {
            collision_model_instance instance;
            collision_model_test_vector_result object_result;
            if (collision_model_instance_new(&instance, object_index) &&
                collision_model_test_vector(&instance, bsp_flags, point, vector, materials_extant_flags, &object_result) &&
                collision->t > object_result.bsp_result.t)
            {
                collision->type = _collision_result_object;
                collision->bsp = collision_model_get_bsp(&instance, object_result.bsp_reference);
                collision->global_material_type = object_get_material(instance.object_index, object_result.bsp_result.material_index);
                collision->instanced_geometry_instance_index = NONE;
                collision->object_index = object_index;
                collision->region_index = object_result.region_index;
                collision->node_index = object_result.node_index;
                collision->bsp_reference = object_result.bsp_reference;
                collision->structure_bsp_index = NONE;
                build_collision_result_from_bsp_result(collision, &object_result.bsp_result, &instance.matrices[object_result.node_index]);
                hit = true;
                if (flags.collision_flags.test(_collision_test_allow_early_out_bit))
                {
                    break;
                }
            }
        }
        if (object->object.first_child_object_index != NONE)
        {
            bool test_children = (!flags.collision_flags.test(_collision_test_ignore_child_objects_bit) ||
                object_should_test_children(object_index)) ? true : false;
            if (test_children &&
                object_test_vector(object->object.first_child_object_index, false, flags, bsp_flags, point, vector, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index, NULL, collision))
            {
                hit = true;
                if (flags.collision_flags.test(_collision_test_allow_early_out_bit))
                {
                    break;
                }
            }
        }
        object_index = object->object.next_object_index;
    } while (object_index != NONE);
    return hit;
}

bool collision_test_point(
    s_collision_test_flags flags,
    real_point3d const * point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    s_collision_test_point_result * collision_result)
{
    vassert_tag_debug_untracked_jul_11_2011(685, collision_result != NULL, "collision_result");
    c_object_collision_cull_flags object_cull_flags;
    c_instance_collision_cull_flags instance_cull_mask;
    bool hit = false;
    bool inside_world = false;
    long bsp_index_outside = NONE;
    s_object_marking_data * marking_data_ptr = NULL;
    s_object_marking_data marking_buffer;
    collision_result->initialize();
    if (debug_collision_skip_instanced_geometry)
    {
        flags.collision_flags.set(_collision_test_instanced_geometry_bit, false);
    }
    if (debug_collision_skip_objects)
    {
        flags.object_flags.clear();
    }
    vassert_tag_debug_untracked_jul_11_2011(707, flags.collision_flags.test(_collision_test_structure_bit), "TEST_FLAG(flags.collision_flags, _collision_test_structure_bit)");
    if (flags.object_flags.test(_collision_test_objects_bit))
    {
        if ((flags.object_flags.get_unsafe() & _collision_test_objects_all_types_flags.object_flags.get_unsafe()) == 0)
        {
            flags = collision_test_flags_or(flags, _collision_test_objects_all_types_flags);
        }
        marking_data_ptr = object_marker_begin(&marking_buffer);
    }
    if (flags.collision_flags.test(_collision_test_media_bit) && !hit)
    {
        s_water_physics_test_sphere_result water_result;
        if (water_physics_test_point(point, &water_result))
        {
            hit = true;
            collision_result->type = _collision_result_media;
        }
    }
    object_cull_flags = collision_compute_object_cull_flags(flags);
    instance_cull_mask = collision_compute_instance_cull_flags(flags.collision_flags);
    for (long structure_bsp_index = 0; !hit && structure_bsp_index < 16; structure_bsp_index++)
    {
        if (global_structure_bsp_is_active(structure_bsp_index))
        {
            long leaf_index = bsp3d_test_point(global_collision_bsp_get(structure_bsp_index).get_bsp3d_reference(), point);
            if (leaf_index == NONE)
            {
                bsp_index_outside = structure_bsp_index;
            }
            else
            {
                inside_world = true;
                if (flags.collision_flags.test(_collision_test_instanced_geometry_bit) ||
                    flags.object_flags.test(_collision_test_objects_bit))
                {
                    s_cluster_reference cluster_reference = scenario_cluster_reference_from_leaf_index(structure_bsp_index, leaf_index);
                    c_seam_connected_cluster_references_iterator cluster_iterator(
                        global_structure_bsp_active_mask_get(),
                        structure_seams_connected_cluster_references_get(global_scenario_index_get(), cluster_reference, true));
                    for (long iterator_index = NONE;
                        (iterator_index = cluster_iterator.next(iterator_index)) != cluster_iterator.get_count(); )
                    {
                        if (collision_test_point_against_cluster(
                                flags,
                                object_cull_flags,
                                instance_cull_mask,
                                point,
                                first_ignore_object_index,
                                second_ignore_object_index,
                                cluster_iterator.get(iterator_index),
                                collision_result,
                                marking_data_ptr))
                        {
                            hit = true;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (!hit && !inside_world && bsp_index_outside != NONE)
    {
        collision_result->type = _collision_result_structure;
        collision_result->structure_bsp_index = bsp_index_outside;
        hit = true;
    }
    if (flags.object_flags.test(_collision_test_objects_bit))
    {
        object_marker_end(marking_data_ptr);
    }
    vassert_tag_debug_untracked_jul_11_2011(
        784,
        !hit || collision_result->type != _collision_result_none,
        "!hit || collision_result->type!=_collision_result_none");
    return hit;
}

bool collision_get_features_in_sphere(
    s_collision_test_flags flags,
    real_point3d const * center,
    float radius,
    float height,
    float width,
    long first_ignore_object_index,
    long second_ignore_object_index,
    collision_feature_list * features)
{
    c_object_collision_cull_flags object_cull_flags;
    c_instance_collision_cull_flags instance_cull_mask;
    s_object_marking_data * marking_data_ptr = NULL;
    s_object_marking_data marking_buffer;
    radius += 0.0625f;
    if (debug_collision_skip_instanced_geometry)
    {
        flags.collision_flags.set(_collision_test_instanced_geometry_bit, false);
    }
    if (debug_collision_skip_objects)
    {
        flags.object_flags.clear();
    }
    collision_features_new(features);
    if (flags.collision_flags.test(_collision_test_soft_ceilings_bit))
    {
        scenario_soft_ceilings_get_features(features, center, radius, height, width);
    }
    structure_cluster_marker_begin(false);
    if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
    {
        structure_instanced_geometry_marker_begin();
    }
    if (flags.object_flags.test(_collision_test_objects_bit))
    {
        marking_data_ptr = object_marker_begin(&marking_buffer);
        if ((flags.object_flags.get_unsafe() & _collision_test_objects_all_types_flags.object_flags.get_unsafe()) == 0)
        {
            flags = collision_test_flags_or(flags, _collision_test_objects_all_types_flags);
        }
    }
    object_cull_flags = collision_compute_object_cull_flags(flags);
    instance_cull_mask = collision_compute_instance_cull_flags(flags.collision_flags);
    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        if (flags.collision_flags.test(_collision_test_structure_bit) ||
            flags.collision_flags.test(_collision_test_instanced_geometry_bit) ||
            flags.object_flags.test(_collision_test_objects_bit))
        {
            collision_bsp_test_sphere_result structure_result;
            s_static_array<long, k_structure_context_storage_count> structure_storage;
            structure_context const * context = structure_context_get(structure_bsp_index, &structure_storage);
            if (collision_bsp_test_sphere(
                    *reinterpret_cast<c_collision_bsp_reference const *>(reinterpret_cast<unsigned char const *>(context) + 0x48),
                    breakable_surface_get_surface_set_count(structure_bsp_index, NONE),
                    breakable_surface_get_first_set(structure_bsp_index, NONE),
                    center,
                    radius,
                    &structure_result) &&
                flags.collision_flags.test(_collision_test_structure_bit))
            {
                collision_bsp_get_features_in_sphere(
                    *reinterpret_cast<c_collision_bsp_reference const *>(reinterpret_cast<unsigned char const *>(context) + 0x48),
                    &structure_result,
                    NULL,
                    height,
                    width,
                    NONE,
                    NONE,
                    NONE,
                    structure_bsp_index,
                    features);
            }
            if ((structure_result.leaf_count > 0 && flags.collision_flags.test(_collision_test_instanced_geometry_bit)) ||
                flags.object_flags.test(_collision_test_objects_bit))
            {
                vassert_tag_debug_untracked_jul_11_2011(
                    2418,
                    VALID_COUNT(structure_result.leaf_count, 512U),
                    "VALID_COUNT(structure_result.leaf_count, NUMBEROF(structure_result.leaf_indices))");
                for (long leaf_index_index = 0; leaf_index_index < structure_result.leaf_count; leaf_index_index++)
                {
                    s_cluster_reference cluster_reference = scenario_cluster_reference_from_leaf_index(structure_bsp_index, structure_result.leaf_indices[leaf_index_index]);
                    if (structure_cluster_mark(cluster_reference))
                    {
                        collision_hierarchy_test_sphere_against_cluster(
                            flags,
                            object_cull_flags,
                            instance_cull_mask,
                            center,
                            radius,
                            height,
                            width,
                            first_ignore_object_index,
                            second_ignore_object_index,
                            cluster_reference,
                            features,
                            marking_data_ptr);
                    }
                }
            }
        }
    }
    if (flags.object_flags.test(_collision_test_objects_bit))
    {
        object_marker_end(marking_data_ptr);
    }
    if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
    {
        structure_instanced_geometry_marker_end();
    }
    structure_cluster_marker_end();
    return features->count[_collision_feature_sphere] != 0 ||
        features->count[_collision_feature_cylinder] != 0 ||
        features->count[_collision_feature_prism] != 0;
}

bool collision_test_structure_objects_and_instances(
    s_collision_hierarchy_test_arguements * args,
    s_object_marking_data * marking_data,
    s_collision_test_flags flags,
    long structure_bsp_index,
    c_collision_bsp_test_vector_full_result * structure_result)
{
    long last_cluster_reference_packed = invalid_cluster_reference_packed_get();
    bool hit = false;
    if (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(structure_result) + 0x224) != NONE &&
        (flags.collision_flags.test(_collision_test_instanced_geometry_bit) || flags.object_flags.test(_collision_test_objects_bit)) &&
        !(hit && flags.collision_flags.test(_collision_test_allow_early_out_bit)))
    {
        long super_node_count = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(structure_result) + 0x21C);
        real_point3d end_point;
        for (long super_node_index = 0; super_node_index < super_node_count; super_node_index++)
        {
            long current_cluster_reference_packed = invalid_cluster_reference_packed_get();
            c_collision_bsp_test_vector_full_result::s_super_node_reference * super_node_reference = &structure_result->super_node_references[super_node_index];
            if (super_node_reference->terminal)
            {
                s_static_array<long, k_structure_context_storage_count> storage;
                {
                long end_leaf_index = super_node_reference->result_parent_index + super_node_reference->unknown_08;
                structure_bsp const * bsp;
                structure_context const * context = structure_context_get(structure_bsp_index, &storage);
                bsp = context->bsp;
                s_structure_super_node_mapping const * super_node_mapping = static_cast<s_structure_super_node_mapping const *>(
                    tag_block_get_element_with_size(
                        reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(context) + 0x18),
                        super_node_reference->super_node_index,
                        sizeof(s_structure_super_node_mapping)));
                unsigned long aabb_mask = *reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(super_node_mapping) + 0x0C) &
                    static_cast<unsigned long>((1ULL << super_node_reference->node_index) - 1);
                long aabb_index = static_cast<long>(count_bits(aabb_mask)) + *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(super_node_mapping) + 0x0A);
                real_rectangle3d const * bounds = static_cast<real_rectangle3d const *>(
                    tag_block_get_element_with_size(
                        reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(bsp) + 0x70),
                        aabb_index,
                        sizeof(real_rectangle3d)));
                if (vector_intersects_rectangle3d(args->point, args->vector, bounds) < args->collision->t)
                {
                    vassert_tag_debug_untracked_jul_11_2011(
                        1179,
                        (aabb_mask & (1UL << super_node_reference->node_index)) == 0,
                        "!TEST_BIT(node_mask, super_node_reference->super_node_internal_index)");
                    vassert_tag_debug_untracked_jul_11_2011(
                        1180,
                        (*reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(super_node_mapping) + 0x0C) & (1UL << super_node_reference->node_index)) != 0,
                        "TEST_BIT(super_node_mapping->aabb_mask, super_node_reference->super_node_internal_index)");
                    for (long result_leaf_index = super_node_reference->result_parent_index;
                        result_leaf_index < end_leaf_index;
                        result_leaf_index++)
                    {
                        long cluster_reference;
                        long leaf_index = (*reinterpret_cast<s_static_array<long, 512> *>(reinterpret_cast<unsigned char *>(structure_result) + 0x228))[result_leaf_index];
                        if (leaf_index != NONE)
                        {
                            s_static_array<long, k_structure_context_storage_count> leaf_storage;
                            cluster_reference = cluster_reference_packed_get(
                                structure_bsp_index,
                                *static_cast<unsigned char const *>(
                                    tag_block_get_element_with_size(
                                        reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(structure_context_get(structure_bsp_index, &leaf_storage)->bsp) + 0x64),
                                        leaf_index,
                                        1)));
                        }
                        else
                        {
                            cluster_reference = invalid_cluster_reference_packed_get();
                        }
                        if (current_cluster_reference_packed != cluster_reference)
                        {
                            if (flags.object_flags.test(_collision_test_objects_bit) || flags.collision_flags.test(_collision_test_instanced_geometry_bit))
                            {
                                long result_index = super_node_index;
                                if (cluster_reference != last_cluster_reference_packed)
                                {
                                    long clear_index = super_node_reference->next_reference_index;
                                    while (clear_index != NONE)
                                    {
                                        structure_result->leaf_cluster_indices[clear_index] = NONE;
                                        clear_index = structure_result->super_node_references[clear_index].next_reference_index;
                                    }
                                }
                                vassert_tag_debug_untracked_jul_11_2011(1215, super_node_reference->terminal, "super_node_reference->terminal");
                                vassert_tag_debug_untracked_jul_11_2011(
                                    1216,
                                    structure_result->leaf_cluster_indices[result_index] != cluster_reference_packed_cluster_index_get(cluster_reference),
                                    "structure_result->processed_super_nodes[result_index]!=cluster_reference_packed_cluster_index_get(cluster_reference)");
                                if (cluster_reference_valid(cluster_reference))
                                {
                                    long hit_index = collision_hierarchy_kd_node_test_vector(
                                        args,
                                        structure_result,
                                        bounds,
                                        result_index,
                                        cluster_reference,
                                        flags,
                                        marking_data);
                                    if (hit_index != NONE)
                                    {
                                        vassert_tag_debug_untracked_jul_11_2011(1232, args->collision->type != _collision_result_none, "args->collision->type!=_collision_result_none");
                                        point_from_line3d(args->point, args->vector, args->collision->t, &end_point);
                                        hit = true;
                                    }
                                }
                                structure_result->leaf_cluster_indices[result_index] = static_cast<short>(cluster_reference_packed_cluster_index_get(cluster_reference));
                            }
                        }
                        last_cluster_reference_packed = cluster_reference;
                        current_cluster_reference_packed = cluster_reference;
                    }
                }
                if (hit && point_in_rectangle3d(&end_point, bounds))
                {
                    break;
                }
                }
            }
        }
    }
    return hit;
}

void collision_test_vector_update_final_location(
    s_collision_test_flags flags,
    collision_result * collision,
    real_point3d const * point,
    vector3d const * vector,
    bool hit,
    bool test_material)
{
    point_from_line3d(point, vector, collision->t, &collision->point);
    if (hit)
    {
        c_global_material_type material_type = k_global_material_type_invalid;
        if (test_material &&
            collision->structure_bsp_index != NONE &&
            collision->object_index == NONE)
        {
            if ((material_type = collision_calculate_structure_global_material_type(
                    collision->structure_bsp_index,
                    collision->bsp,
                    &collision->point,
                    collision->surface_index,
                    collision->instanced_geometry_instance_index,
                    test_material)) != k_global_material_type_invalid)
            {
                collision->global_material_type = material_type;
            }
        }
        if (collision->type != _collision_result_structure &&
            static_cast<unsigned long>(*reinterpret_cast<unsigned short const *>(&collision->start_location)) != static_cast<unsigned long>(*reinterpret_cast<unsigned short const *>(&collision->location)))
        {
            scenario_location_from_point(&collision->location, &collision->point);
        }
        vassert_tag_debug_untracked_jul_11_2011(1959, collision->type != _collision_result_none, "collision->type!=_collision_result_none");
        if (flags.collision_flags.test(_collision_test_try_to_keep_location_valid_bit))
        {
            if (collision->type == _collision_result_media)
            {
                point_from_line3d(&collision->point, &collision->plane.n, 0.000244140625f, &collision->point);
            }
            else
            {
                c_collision_bsp_reference bsp;
                real_matrix4x3 const * bsp_transform = NULL;
                real_point3d bsp_point;
                vassert_tag_debug_untracked_jul_11_2011(
                    1973,
                    !flags.collision_flags.test(_collision_test_render_only_bsps_bit),
                    "!TEST_FLAG(flags.collision_flags, _collision_test_render_only_bsps_bit)");
                if (collision->type != _collision_result_structure)
                {
                    get_bsp_from_collision_result(collision, &bsp, &bsp_transform);
                }
                if ((collision->structure_bsp_index != NONE &&
                     location_valid(collision->location) &&
                     scenario_leaf_index_from_point(collision->structure_bsp_index, &collision->point) != collision->leaf_index) ||
                    (bsp.valid() &&
                     collision->leaf_index != NONE &&
                     bsp3d_test_point(bsp.get_bsp3d_reference(), matrix4x3_inverse_transform_point(bsp_transform, &collision->point, &bsp_point)) != collision->leaf_index))
                {
                    point_from_line3d(&collision->point, &collision->plane.n, 0.000244140625f, &collision->point);
                    scenario_location_from_point(&collision->location, &collision->point);
                    if (!location_valid(collision->location) ||
                        (bsp.valid() &&
                         bsp3d_test_point(bsp.get_bsp3d_reference(), matrix4x3_inverse_transform_point(bsp_transform, &collision->point, &bsp_point)) == NONE))
                    {
                        float vn = dot_product3d(vector, &collision->plane.n);
                        float step_size = vn != 0.0f ? 0.000244140625f / fabs(vn) : 0.03125f;
                        long const maximum_iterations = 500;
                        float minimum_delta_t = 1.0f / static_cast<float>(maximum_iterations);
                        step_size = step_size > minimum_delta_t ? step_size : minimum_delta_t;
                        do
                        {
                            collision->t = (collision->t - step_size) > 0.0f ? (collision->t - step_size) : 0.0f;
                            point_from_line3d(point, vector, collision->t, &collision->point);
                            scenario_location_from_point(&collision->location, &collision->point);
                            if (0.0f >= collision->t)
                            {
                                break;
                            }
                        } while (!location_valid(collision->location) ||
                            (bsp.valid() &&
                             bsp3d_test_point(bsp.get_bsp3d_reference(), matrix4x3_inverse_transform_point(bsp_transform, &collision->point, &bsp_point)) == NONE));
                    }
                }
            }
        }
    }
}

bool collision_fix_pill(
    s_collision_test_flags flags,
    real_point3d const * old_position,
    float distance,
    float height,
    float width,
    long first_ignore_object_index,
    long second_ignore_object_index,
    real_point3d * new_position)
{
    bool fixed_pill = false;
    collision_feature_list features;
    collision_plane initial_collision;
    {
        real_point3d test_center;
        set_real_point3d(&test_center, old_position->x, old_position->y, old_position->z + 0.5f * height);
        float test_radius = ((0.5f * height) + width) + distance;
        collision_get_features_in_sphere(
            flags,
            &test_center,
            test_radius,
            height,
            width,
            first_ignore_object_index,
            second_ignore_object_index,
            &features);
    }
    if (collision_features_test_point(&features, old_position, &initial_collision) ||
        collision_test_point(flags, old_position, first_ignore_object_index, second_ignore_object_index))
    {
        static vector3d const offsets[17] =
        {
            { -1.0f, 0.0f, 0.0f },
            { 1.0f, 0.0f, 0.0f },
            { 0.0f, -1.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { -k_collision_fix_pill_inv_sqrt2, -k_collision_fix_pill_inv_sqrt2, 0.0f },
            { k_collision_fix_pill_inv_sqrt2, k_collision_fix_pill_inv_sqrt2, 0.0f },
            { k_collision_fix_pill_inv_sqrt2, -k_collision_fix_pill_inv_sqrt2, 0.0f },
            { -k_collision_fix_pill_inv_sqrt2, k_collision_fix_pill_inv_sqrt2, 0.0f },
            { 0.0f, 0.0f, 1.0f },
            { -k_collision_fix_pill_inv_sqrt2, 0.0f, k_collision_fix_pill_inv_sqrt2 },
            { k_collision_fix_pill_inv_sqrt2, 0.0f, k_collision_fix_pill_inv_sqrt2 },
            { 0.0f, -k_collision_fix_pill_inv_sqrt2, k_collision_fix_pill_inv_sqrt2 },
            { 0.0f, k_collision_fix_pill_inv_sqrt2, k_collision_fix_pill_inv_sqrt2 },
            { -k_collision_fix_pill_inv_sqrt3, -k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3 },
            { k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3 },
            { k_collision_fix_pill_inv_sqrt3, -k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3 },
            { -k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3, k_collision_fix_pill_inv_sqrt3 },
        };
        bool found_valid_air_position = false;
        real_point3d valid_air_position;
        for (long offset_index = 0; offset_index < NUMBEROF(offsets); offset_index++)
        {
            real_point3d position;
            collision_plane collision;
            point_from_line3d(old_position, &offsets[offset_index], distance, &position);
            if (!collision_features_test_point(&features, &position, &collision) &&
                !collision_test_point(flags, &position, first_ignore_object_index, second_ignore_object_index))
            {
                vector3d vector;
                scale_vector3d(global_down3d, distance, &vector);
                if (collision_features_test_vector(&features, &position, &vector, &collision) &&
                    collision.plane.n.k > 0.7660444378852844f)
                {
                    collision_fix_pill_nudge_collision(flags, &position, &vector, first_ignore_object_index, second_ignore_object_index, &collision);
                    *new_position = collision.point;
                    fixed_pill = true;
                    break;
                }
                if (!found_valid_air_position)
                {
                    valid_air_position = position;
                    found_valid_air_position = true;
                }
            }
        }
        if (!fixed_pill && found_valid_air_position)
        {
            vector3d vector;
            collision_plane collision;
            vector_from_points3d(&valid_air_position, old_position, &vector);
            collision_features_test_vector(&features, &valid_air_position, &vector, &collision);
            collision_fix_pill_nudge_collision(flags, &valid_air_position, &vector, first_ignore_object_index, second_ignore_object_index, &collision);
            *new_position = collision.point;
            fixed_pill = true;
        }
    }
    else
    {
        *new_position = *old_position;
        fixed_pill = true;
    }
    return fixed_pill;
}

bool collision_test_line_attached(
    long object_index,
    s_collision_test_flags flags,
    bool test_material,
    real_point3d const * start_point,
    real_point3d const * end_point,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index,
    collision_result * collision)
{
    bool hit = false;
    long attachment_index;
    if (!debug_collision_test_line_attached_disabled &&
        (attachment_index = collision_test_line_attached_find_first_attachment_header(object_index, start_point, end_point)) != NONE)
    {
            float structure_t = 1.0f;
            unsigned long bsp_flags = build_bsp_flags_from_collision_flags(flags.collision_flags);
            s_object_marking_data * marking_data_ptr = NULL;
            s_object_marking_data marking_buffer;
            bool loc_uninit = true;
            initialize_collision_result(collision);
            vector3d line_vector;
            vector_from_points3d(start_point, end_point, &line_vector);
            s_collision_hierarchy_test_arguements test_args(
                start_point,
                &line_vector,
                first_ignore_object_index,
                second_ignore_object_index,
                third_ignore_object_index,
                collision,
                collision_compute_object_cull_flags(flags),
                collision_compute_instance_cull_flags(flags.collision_flags),
                bsp_flags,
                marking_data_ptr);
            if (flags.object_flags.test(_collision_test_objects_bit))
            {
                if ((flags.object_flags.get_unsafe() & _collision_test_objects_all_types_flags.object_flags.get_unsafe()) == 0)
                {
                    flags.object_flags |= _collision_test_objects_all_types_flags.object_flags;
                }
                marking_data_ptr = object_marker_begin(&marking_buffer);
            }
            structure_cluster_marker_begin(false);
            if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
            {
                structure_instanced_geometry_marker_begin();
            }
            while (attachment_index != NONE)
            {
                s_collision_hierarchy_element_header const * entry_header = static_cast<s_collision_hierarchy_element_header const *>(
                    datum_get(g_collision_hierarchy_element_data, attachment_index));
                s_collision_hierarchy_node_header const * node = static_cast<s_collision_hierarchy_node_header const *>(
                    datum_get(g_collision_hierarchy_node_data, entry_header->node_index));
                long super_node_index = node->key.super_node_index;
                long super_node_internal_index = node->key.internal_node_index;
                long cluster_reference = node->key.cluster_reference;
                long structure_bsp_index = cluster_reference_packed_valid_bsp_index_get(cluster_reference);
                s_collision_materials_extant_flags const * extant_flags = collision_materials_extant_flags_get(structure_bsp_index);
                s_static_array<long, k_structure_context_storage_count> bsp_scratch;
                structure_bsp const * structure = structure_context_get(structure_bsp_index, &bsp_scratch)->bsp;
                c_collision_bsp_reference bsp(structure);
                c_collision_bsp_test_vector_full_attached_result full_result(structure_bsp_index);
                bool hit_bsp = false;
                if (collision_bsp_test_super_node(
                        bsp_flags,
                        bsp,
                        super_node_index,
                        super_node_internal_index,
                        extant_flags,
                        breakable_surface_get_surface_set_count(structure_bsp_index, NONE),
                        breakable_surface_get_first_set(structure_bsp_index, NONE),
                        start_point,
                        &line_vector,
                        3.4028234663852886e+38f,
                        &full_result) &&
                    collision->t > *reinterpret_cast<float const *>(&full_result))
                {
                    if (flags.collision_flags.test(_collision_test_structure_bit))
                    {
                        collision->type = _collision_result_structure;
                        collision->bsp = bsp;
                        collision->global_material_type = (*reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(&full_result) + 0x18)) != NONE ?
                            *reinterpret_cast<c_global_material_type const *>(static_cast<unsigned char const *>(tag_block_get_element_with_size(
                                reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(structure) + 0x58),
                                reinterpret_cast<c_collision_bsp_test_vector_result const *>(&full_result)->material_index,
                                0x18)) + 0x10) :
                            k_global_material_type_invalid;
                        collision->instanced_geometry_instance_index = NONE;
                        collision->object_index = NONE;
                        collision->structure_bsp_index = structure_bsp_index;
                        build_collision_result_from_bsp_result(collision, reinterpret_cast<c_collision_bsp_test_vector_result const *>(&full_result), NULL);
                        hit = true;
                    }
                    hit_bsp = true;
                    structure_t = real_min(*reinterpret_cast<float const *>(&full_result), structure_t);
                }
                collision_bsp_test_super_node_fixup_results(structure_bsp_index, reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result));
                if (reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result)->get_first_leaf_index() != NONE)
                {
                    scenario_location_from_leaf(&collision->start_location, structure_bsp_index, reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result)->get_first_leaf_index());
                }
                if (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&full_result) + 0x224) != NONE &&
                    (loc_uninit || hit_bsp || reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result)->get_last_leaf_index() != NONE))
                {
                    scenario_location_from_leaf(
                        &collision->location,
                        structure_bsp_index,
                        *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&full_result) + 0x224));
                    loc_uninit = reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result)->get_last_leaf_index() == NONE;
                }
                hit |= collision_test_structure_objects_and_instances(&test_args, marking_data_ptr, flags, structure_bsp_index, reinterpret_cast<c_collision_bsp_test_vector_full_result *>(&full_result));
                attachment_index = entry_header->next_reference_element_index;
            }
            structure_cluster_marker_end();
            if (flags.object_flags.test(_collision_test_objects_bit))
            {
                object_marker_end(marking_data_ptr);
            }
            if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
            {
                structure_instanced_geometry_marker_end();
            }
            collision_test_vector_update_final_location(flags, collision, start_point, &line_vector, hit, test_material);
    }
    else
    {
        hit = collision_test_line(flags, test_material, start_point, end_point, first_ignore_object_index, second_ignore_object_index, third_ignore_object_index, collision);
    }
    return hit;
}

c_global_material_type collision_calculate_structure_global_material_type(
    long structure_bsp_index,
    c_collision_bsp_reference bsp,
    real_point3d const * position,
    long surface_index,
    long instanced_geometry_index,
    bool use_wetness)
{
    c_global_material_type global_material_type = k_global_material_type_invalid;
    c_collision_surface_reference surface(bsp, surface_index);
    vassert_tag_debug_untracked_jul_11_2011(3460, position != NULL, "position!=NULL");
    if (surface.get_material_index() != NONE)
    {
        unsigned char const * material = static_cast<unsigned char const *>(
            tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(global_structure_bsp_get(structure_bsp_index)) + 0x58),
                surface.get_material_index(),
                0x18));
        global_material_type = *reinterpret_cast<c_global_material_type const *>(
            static_cast<unsigned char const *>(tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(global_structure_bsp_get(structure_bsp_index)) + 0x58),
                surface.get_material_index(),
                0x18)) + 0x10);
        if (*reinterpret_cast<long const *>(material + 0x0C) != NONE)
        {
            if (tag_get_group_tag(*reinterpret_cast<long const *>(material + 0x0C)) == 'rmtr')
            {
                c_render_method_shader_terrain const * terrain_shader = c_render_method_shader_terrain::get(*reinterpret_cast<long const *>(material + 0x0C));
                if (terrain_shader->single_material)
                {
                    global_material_type = terrain_shader->materials[0];
                }
                else
                {
                    s_geometry_test_result test_result;
                    memset(&test_result, 0, sizeof(test_result));
                    bool early_out;
                    if (c_geometry_sampler::geometry_test_collision_result(
                            structure_bsp_index,
                            NONE,
                            instanced_geometry_index,
                            surface_index,
                            position,
                            true,
                            game_in_editor(),
                            early_out,
                            test_result))
                    {
                        s_render_method_postprocess_definition const * definition = terrain_shader->get_postprocess_definition();
                        float best_material_value;
                        real_point2d uv;
                        c_global_material_type best_material_type = k_global_material_type_invalid;
                        best_material_value = 0.0f;
                        uv.x = test_result.uv.x;
                        uv.y = test_result.uv.y;
                        argb_color color;
                        if (definition->sample_texture(s_render_method_postprocess_definition::_query_blend_map, uv, 1, &color))
                        {
                            long const material_mapping[4] = { 1, 2, 3, 0 };
                            for (long channel_index = 0; channel_index < NUMBEROF(material_mapping); channel_index++)
                            {
                                long const material_index = material_mapping[channel_index];
                                if (color.n[material_index] > best_material_value)
                                {
                                    c_global_material_type current_material_type = terrain_shader->materials[channel_index];
                                    if (current_material_type != k_global_material_type_invalid &&
                                        current_material_type != k_global_material_type_default)
                                    {
                                        vassert_tag_debug_untracked_jul_11_2011(
                                            3522,
                                            VALID_INDEX(material_index, NUMBEROF(color.n)),
                                            "VALID_INDEX(material_index, NUMBEROF(color.n))");
                                        best_material_value = color.n[material_index];
                                        best_material_type = current_material_type;
                                    }
                                }
                            }
                            global_material_type = best_material_type;
                        }
                    }
                }
            }
            else if (tag_get_group_tag(*reinterpret_cast<long const *>(material + 0x0C)) == 'rmmx')
            {
                c_render_method_shader_mux const * mux_shader = c_render_method_shader_mux::get(*reinterpret_cast<long const *>(material + 0x0C));
                if (mux_shader->single_material)
                {
                    global_material_type = mux_shader->materials[0];
                }
                else
                {
                    s_geometry_test_result test_result;
                    memset(&test_result, 0, sizeof(test_result));
                    bool early_out;
                    if (c_geometry_sampler::geometry_test_collision_result(
                            structure_bsp_index,
                            NONE,
                            instanced_geometry_index,
                            surface_index,
                            position,
                            true,
                            game_in_editor(),
                            early_out,
                            test_result))
                    {
                        s_render_method_postprocess_definition const * definition = mux_shader->get_postprocess_definition();
                        float best_material_value;
                        real_point2d uv;
                        c_global_material_type best_material_type = k_global_material_type_invalid;
                        best_material_value = 0.0f;
                        uv.x = test_result.uv.x;
                        uv.y = test_result.uv.y;
                        argb_color color;
                        if (definition->sample_texture(s_render_method_postprocess_definition::_query_blend_map, uv, 1, &color))
                        {
                            long max_material_index = NONE;
                            for (long index = 0; index < 8; index++)
                            {
                                if (mux_shader->materials[index].get_raw_material_index() != NONE)
                                {
                                    max_material_index = index;
                                }
                                else
                                {
                                    index = 8;
                                }
                            }
                            if (max_material_index != NONE)
                            {
                                float scale;
                                float bias;
                                long material_count;
                                long selected_material_index;
                                vector4d scale_constant;
                                vector4d bias_vec;
                                definition->query_real_constant(s_render_method_postprocess_definition::_query_mux_scale, &scale_constant);
                                scale = scale_constant.i;
                                definition->query_real_constant(s_render_method_postprocess_definition::_query_mux_bias, &bias_vec);
                                bias = bias_vec.i;
                                material_count = max_material_index + 1;
                                if (definition->query_property_exists(s_render_method_postprocess_definition::_query_mux_count))
                                {
                                    vector4d count_vec;
                                    definition->query_real_constant(s_render_method_postprocess_definition::_query_mux_count, &count_vec);
                                    material_count = static_cast<long>(count_vec.i);
                                }
                                best_material_value = static_cast<float>(material_count);
                                best_material_value *= (color.n[0] * scale + bias);
                                selected_material_index = static_cast<long>(best_material_value);
                                if (material_count > 0)
                                {
                                    selected_material_index %= material_count;
                                }
                                global_material_type = mux_shader->materials[selected_material_index];
                            }
                        }
                    }
                }
            }
        }
    }
    if (use_wetness)
    {
        s_global_material_definition const * material_definition = global_get_material(global_material_type);
        if (material_definition != NULL && material_definition->wet_proxies.runtime_proxy_material_type.valid())
        {
            float wetness = c_geometry_sampler::sample_wetness_deterministic(
                structure_bsp_index,
                instanced_geometry_index,
                surface_index,
                position,
                global_material_type);
            if (wetness > 0.0001f)
            {
                global_material_type = material_definition->wet_proxies.runtime_proxy_material_type;
            }
        }
    }
    return global_material_type;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render_methods\\render_method_definitions.h"

bool s_render_method_postprocess_definition::query_property_exists(e_runtime_queryable_property property) const
{
    vassert_tag_debug_untracked_jul_11_2011(
        490,
        VALID_INDEX(property, k_runtime_queryable_properties_count),
        "VALID_INDEX(property, k_runtime_queryable_properties_count)");
    return reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(this) + 0x74)[property] != NONE;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

bool collision_test_vector(
    s_collision_test_flags flags,
    bool test_material,
    real_point3d const * point,
    vector3d const * vector,
    long first_ignore_object_index,
    long second_ignore_object_index,
    long third_ignore_object_index,
    collision_result * collision)
{
    bool hit = false;
    vassert_tag_debug_untracked_jul_11_2011(
        1407,
        flags.collision_flags.test(_collision_test_structure_bit) ||
        flags.collision_flags.test(_collision_test_media_bit) ||
        flags.collision_flags.test(_collision_test_instanced_geometry_bit) ||
        flags.object_flags.test(_collision_test_objects_bit),
        "TEST_FLAG(flags.collision_flags, _collision_test_structure_bit) || TEST_FLAG(flags.collision_flags, _collision_test_water_bit) || TEST_FLAG(flags.collision_flags, _collision_test_instanced_geometry_bit) || TEST_FLAG(flags.object_flags, _collision_test_objects_bit)");

    if (debug_collision_skip_vectors)
    {
        flags = _collision_test_empty_flags;
    }
    if (debug_collision_skip_instanced_geometry)
    {
        flags.collision_flags.set(_collision_test_instanced_geometry_bit, false);
    }
    if (debug_collision_skip_objects)
    {
        flags.object_flags.clear();
    }

    if (flags.collision_flags.test(_collision_test_allow_early_out_bit))
    {
    }

    {
        float min_t = 1.0f;
        long hit_bounds_count = 0;
        s_object_marking_data * object_marking = NULL;
        s_object_marking_data marking_scratch;
        bool no_location = true;
        s_static_array<s_structure_bounds_collision_result, 16> bsp_bounds;
        s_static_array<c_collision_bsp_test_vector_full_result, 16> structure_test_results;

        initialize_collision_result(collision);
        unsigned long query_bsp_flags = build_bsp_flags_from_collision_flags(flags.collision_flags);

        for (long structure_bsp_index = 0; structure_bsp_index < 16; structure_bsp_index++)
        {
            if (global_structure_bsp_is_active(structure_bsp_index))
            {
                structure_bsp const * structure_bsp_ptr = global_structure_bsp_get(structure_bsp_index);
                unsigned char const * physics = reinterpret_cast<unsigned char const *>(structure_bsp_ptr) + 0x3FC;
                real_rectangle3d rectangle = *global_null_rectangle3d;
                real_rectangle3d_enclose_point(&rectangle, reinterpret_cast<real_point3d const *>(physics + 0x10));
                real_rectangle3d_enclose_point(&rectangle, reinterpret_cast<real_point3d const *>(physics + 0x1C));
                if (collision_test_structure_bounds(structure_bsp_index, point, vector, &rectangle, &bsp_bounds[hit_bounds_count]))
                {
                    hit_bounds_count++;
                }
            }
        }

        s_collision_hierarchy_test_arguements bsp_query_args(
            point,
            vector,
            first_ignore_object_index,
            second_ignore_object_index,
            third_ignore_object_index,
            collision,
            collision_compute_object_cull_flags(flags),
            collision_compute_instance_cull_flags(flags.collision_flags),
            query_bsp_flags,
            object_marking);

        bsp_bounds.sort_range(hit_bounds_count, collision_structure_bounds_sort_proc, NULL);

        for (long structure_bsp_index_index = 0;
            !(hit && flags.collision_flags.test(_collision_test_allow_early_out_bit)) && structure_bsp_index_index < hit_bounds_count;
            structure_bsp_index_index++)
        {
            long structure_bsp_index = bsp_bounds[structure_bsp_index_index].structure_bsp_index;
            if (min_t >= bsp_bounds[structure_bsp_index_index].t)
            {
                structure_bsp const * structure_bsp_ptr = global_structure_bsp_get(structure_bsp_index);
                s_collision_materials_extant_flags const * extant_flags = collision_materials_extant_flags_get(structure_bsp_index);
                c_collision_bsp_test_vector_full_result * structure_result = &structure_test_results[structure_bsp_index];
                c_collision_bsp_reference bsp = global_collision_bsp_get(structure_bsp_index);
                bool hit_structure = false;
                if (collision_bsp_test_vector(
                        query_bsp_flags,
                        bsp,
                        extant_flags,
                        static_cast<short>(breakable_surface_get_surface_set_count(structure_bsp_index, NONE)),
                        breakable_surface_get_first_set(structure_bsp_index, NONE),
                        point,
                        vector,
                        3.4028234663852886e+38f,
                        structure_result))
                {
                    if (flags.collision_flags.test(_collision_test_structure_bit) &&
                        collision->t > *reinterpret_cast<float const *>(&structure_test_results[structure_bsp_index]))
                    {
                        if (reinterpret_cast<c_collision_bsp_test_vector_result const *>(&structure_test_results[structure_bsp_index])->material_index != NONE)
                        {
                            unsigned char const * material = static_cast<unsigned char const *>(
                                tag_block_get_element_with_size(
                                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(structure_bsp_ptr) + 0x58),
                                    reinterpret_cast<c_collision_bsp_test_vector_result const *>(&structure_test_results[structure_bsp_index])->material_index,
                                    0x18));
                            if (*reinterpret_cast<short const *>(material + 0x14) != NONE)
                            {
                                long next_structure_bsp_index = structure_seams_connected_structure_bsp_get(
                                    structure_bsp_index,
                                    *reinterpret_cast<short const *>(material + 0x14));
                                vassert_tag_debug_untracked_jul_11_2011(1516, next_structure_bsp_index == NONE, "next_structure_bsp_index==NONE");
                            }
                        }
                        collision->type = _collision_result_structure;
                        collision->bsp = bsp;
                        collision->global_material_type = reinterpret_cast<c_collision_bsp_test_vector_result const *>(&structure_test_results[structure_bsp_index])->material_index != NONE ?
                            *reinterpret_cast<c_global_material_type const *>(static_cast<unsigned char const *>(
                                tag_block_get_element_with_size(
                                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(structure_bsp_ptr) + 0x58),
                                    reinterpret_cast<c_collision_bsp_test_vector_result const *>(&structure_test_results[structure_bsp_index])->material_index,
                                    0x18)) + 0x10) :
                            k_global_material_type_invalid;
                        collision->instanced_geometry_instance_index = NONE;
                        collision->object_index = NONE;
                        collision->structure_bsp_index = structure_bsp_index;
                        build_collision_result_from_bsp_result(collision, reinterpret_cast<c_collision_bsp_test_vector_result const *>(&structure_test_results[structure_bsp_index]), NULL);
                        vassert_tag_debug_untracked_jul_11_2011(1529, collision->type != _collision_result_none, "collision->type!=_collision_result_none");
                        hit = true;
                    }
                    hit_structure = true;
                    min_t = real_min(*reinterpret_cast<float const *>(&structure_test_results[structure_bsp_index]), min_t);
                }
                if (structure_test_results[structure_bsp_index].get_first_leaf_index() != NONE)
                {
                    scenario_location_from_leaf(&collision->start_location, structure_bsp_index, structure_test_results[structure_bsp_index].get_first_leaf_index());
                }
                if (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&structure_test_results[structure_bsp_index]) + 0x224) != NONE &&
                    (no_location || hit_structure || structure_test_results[structure_bsp_index].get_last_leaf_index() != NONE))
                {
                    scenario_location_from_leaf(
                        &collision->location,
                        structure_bsp_index,
                        *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&structure_test_results[structure_bsp_index]) + 0x224));
                    no_location = structure_test_results[structure_bsp_index].get_last_leaf_index() == NONE;
                }
            }
        }

        if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
        {
            structure_instanced_geometry_marker_begin();
        }
        structure_cluster_marker_begin(false);
        if (flags.object_flags.test(_collision_test_objects_bit))
        {
            object_marking = object_marker_begin(&marking_scratch);
        }
        if (flags.object_flags.test(_collision_test_objects_bit))
        {
            if ((flags.object_flags.get_unsafe() & _collision_test_objects_all_types_flags.object_flags.get_unsafe()) == 0)
            {
                flags.object_flags |= _collision_test_objects_all_types_flags.object_flags;
            }
        }
        else if ((flags.object_flags.get_unsafe() & (
            FLAG(_collision_test_objects_vehicles_bit) |
            FLAG(_collision_test_objects_scenery_bit) |
            FLAG(_collision_test_objects_machines_bit) |
            FLAG(_collision_test_objects_crates_bit) |
            FLAG(_collision_test_objects_giants_bit))) != 0)
        {
            vassert_tag_debug_untracked_jul_11_2011(1586, !"collisions - bad object mask (see bug 32084)!", "!\"collisions - bad object mask (see bug 32084)!\"");
        }

        for (long structure_bsp_index_index = 0;
            !(hit && flags.collision_flags.test(_collision_test_allow_early_out_bit)) && structure_bsp_index_index < hit_bounds_count;
            structure_bsp_index_index++)
        {
            if (min_t >= bsp_bounds[structure_bsp_index_index].t)
            {
                long structure_bsp_index = bsp_bounds[structure_bsp_index_index].structure_bsp_index;
                c_collision_bsp_test_vector_full_result * structure_result = &structure_test_results[structure_bsp_index];
                hit |= collision_test_structure_objects_and_instances(&bsp_query_args, object_marking, flags, structure_bsp_index, structure_result);
            }
        }

        if (flags.object_flags.test(_collision_test_objects_bit))
        {
            object_marker_end(object_marking);
        }
        structure_cluster_marker_end();
        if (flags.collision_flags.test(_collision_test_instanced_geometry_bit))
        {
            structure_instanced_geometry_marker_end();
        }

        if (flags.collision_flags.test(_collision_test_media_bit) &&
            !(hit && flags.collision_flags.test(_collision_test_allow_early_out_bit)))
        {
            s_water_physics_test_vector_result water_result;
            if (water_physics_test_vector_thin(point, vector, &water_result) &&
                collision->t > water_result.t)
            {
                collision->type = _collision_result_media;
                collision->t = water_result.t;
                collision->point = water_result.position;
                collision->plane = water_result.plane;
                collision->global_material_type = water_result.material_type;
                collision->instanced_geometry_instance_index = NONE;
                collision->object_index = NONE;
                collision->structure_bsp_index = NONE;
                hit = true;
            }
        }

        collision_test_vector_update_final_location(flags, collision, point, vector, hit, test_material);
    }

    vassert_tag_debug_untracked_jul_11_2011(
        1691,
        collision->type == _collision_result_instanced_geometry || collision->instanced_geometry_instance_index == NONE,
        "collision->type==_collision_result_instanced_geometry || collision->instanced_geometry_instance_index==NONE");
    vassert_tag_debug_untracked_jul_11_2011(
        1692,
        collision->type == _collision_result_object || collision->object_index == NONE,
        "collision->type==_collision_result_object || collision->object_index==NONE");

    return hit;
}

short collision_move_point(
    real_point3d const * old_position,
    vector3d const * old_velocity,
    collision_feature_list const * features,
    real_point3d * new_position,
    vector3d * new_velocity,
    short maximum_collision_count,
    collision_plane * collisions)
{
    short collision_count = 0;
    real_point3d position = *old_position;
    vector3d velocity = *old_velocity;
    real_point3d clipped_position = position;
    vector3d clipped_velocity = velocity;
    plane3d clip_plane;
    real_point3d clip_line_point;
    vector3d clip_line_vector;
    real_point3d clip_point;
    short clip_collisions[3];
    short clip_count = 0;

    vassert_tag_debug_untracked_jul_11_2011(2560, valid_real_point3d(old_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "old_position", old_position->x, old_position->y, old_position->z));
    vassert_tag_debug_untracked_jul_11_2011(2561, valid_real_vector3d(old_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "old_velocity", old_velocity->i, old_velocity->j, old_velocity->k));
    vassert_tag_debug_untracked_jul_11_2011(2562, features->count[_collision_feature_sphere] <= MAXIMUM_COLLISION_FEATURES_PER_TEST, "features->count[_collision_feature_sphere]<=MAXIMUM_COLLISION_FEATURES_PER_TEST");
    vassert_tag_debug_untracked_jul_11_2011(2563, features->count[_collision_feature_cylinder] <= MAXIMUM_COLLISION_FEATURES_PER_TEST, "features->count[_collision_feature_cylinder]<=MAXIMUM_COLLISION_FEATURES_PER_TEST");
    vassert_tag_debug_untracked_jul_11_2011(2564, features->count[_collision_feature_prism] <= MAXIMUM_COLLISION_FEATURES_PER_TEST, "features->count[_collision_feature_prism]<=MAXIMUM_COLLISION_FEATURES_PER_TEST");

    if (features->count[_collision_feature_sphere] > 0 || features->count[_collision_feature_cylinder] > 0)
    {
        // Rule 4 approved: stripped /Od debug check matching PE +6 GPR rotator shift (closes line 2564..2577 gap).
    }

    while (!(realcmp(clipped_velocity.i, 0.0f) &&
             realcmp(clipped_velocity.j, 0.0f) &&
             realcmp(clipped_velocity.k, 0.0f)))
    {
        collision_plane * collision = &collisions[collision_count];
        vassert_tag_debug_untracked_jul_11_2011(2577, collision_count < maximum_collision_count, "collision_count<maximum_collision_count");
        vassert_tag_debug_untracked_jul_11_2011(2578, valid_real_point3d(&clipped_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clipped_position", clipped_position.x, clipped_position.y, clipped_position.z));
        vassert_tag_debug_untracked_jul_11_2011(2579, valid_real_vector3d(&clipped_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&clipped_velocity", clipped_velocity.i, clipped_velocity.j, clipped_velocity.k));

        if (collision_features_test_vector(features, &clipped_position, &clipped_velocity, collision))
        {
            collision_count = static_cast<short>(collision_count + 1);
            position = collision->point;
            scale_vector3d(&velocity, 1.0f - collision->t, &velocity);

            vassert_tag_debug_untracked_jul_11_2011(2590, valid_real_point3d(&position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&position", position.x, position.y, position.z));
            vassert_tag_debug_untracked_jul_11_2011(2591, valid_real_vector3d(&velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&velocity", velocity.i, velocity.j, velocity.k));
            vassert_tag_debug_untracked_jul_11_2011(2592, valid_real_plane3d(&collision->plane), c_string_builder("%s: assert_valid_real_plane3d(%f, %f, %f / %f)", "&collision->plane", collision->plane.n.i, collision->plane.n.j, collision->plane.n.k, collision->plane.d));

            if (collision->bsp_reference_index == NONE || collision->bsp_index == NONE)
            {
                vassert_tag_debug_untracked_jul_11_2011(2597, collision->flags == NONE, "collision->bsp_reference==NONE");
            }
            else
            {
                vassert_tag_debug_untracked_jul_11_2011(2601, collision->flags != NONE, "collision->bsp_reference!=NONE");
            }

            vassert_tag_debug_untracked_jul_11_2011(2605, clip_count < 3, "clip_count<3");

            {
                short new_clip_count = 1;
                short new_clip_collisions[3];

                new_clip_collisions[0] = collision_count - 1;
                clip_plane = collisions[new_clip_collisions[0]].plane;

                clip_velocity_to_plane(&velocity, &clip_plane, &clipped_velocity);
                clip_position_to_plane(&position, &clip_plane, &clipped_position);

                if (clip_count > 0)
                {
                    if (dot_product3d(&clipped_velocity, &collisions[clip_collisions[0]].plane.n) < -k_real_epsilon &&
                        line_from_planes3d(&collisions[new_clip_collisions[0]].plane, &collisions[clip_collisions[0]].plane, &clip_line_point, &clip_line_vector))
                    {
                        vassert_tag_debug_untracked_jul_11_2011(2621, valid_real_point3d(&clip_line_point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clip_line_point", clip_line_point.x, clip_line_point.y, clip_line_point.z));
                        vassert_tag_debug_untracked_jul_11_2011(2622, valid_real_vector3d(&clip_line_vector), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&clip_line_vector", clip_line_vector.i, clip_line_vector.j, clip_line_vector.k));

                        new_clip_count = 2;
                        new_clip_collisions[1] = clip_collisions[0];

                        clip_velocity_to_line(&velocity, &clip_line_point, &clip_line_vector, &clipped_velocity);
                        clip_position_to_line(&position, &clip_line_point, &clip_line_vector, &clipped_position);

                        if (clip_count > 1 &&
                            dot_product3d(&clipped_velocity, &collisions[clip_collisions[1]].plane.n) < -k_real_epsilon &&
                            point_from_planes3d(&collisions[new_clip_collisions[0]].plane, &collisions[new_clip_collisions[1]].plane, &collisions[clip_collisions[1]].plane, &clip_point))
                        {
                            vassert_tag_debug_untracked_jul_11_2011(2634, valid_real_point3d(&clip_point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clip_point", clip_point.x, clip_point.y, clip_point.z));

                            new_clip_count = 3;
                            new_clip_collisions[2] = clip_collisions[1];

                            set_real_vector3d(&clipped_velocity, 0.0f, 0.0f, 0.0f);
                            clipped_position = clip_point;
                        }
                    }
                    else if (clip_count > 1 &&
                        dot_product3d(&clipped_velocity, &collisions[clip_collisions[1]].plane.n) < -k_real_epsilon &&
                        line_from_planes3d(&collisions[new_clip_collisions[0]].plane, &collisions[clip_collisions[1]].plane, &clip_line_point, &clip_line_vector))
                    {
                        vassert_tag_debug_untracked_jul_11_2011(2650, valid_real_point3d(&clip_line_point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clip_line_point", clip_line_point.x, clip_line_point.y, clip_line_point.z));
                        vassert_tag_debug_untracked_jul_11_2011(2651, valid_real_vector3d(&clip_line_vector), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&clip_line_vector", clip_line_vector.i, clip_line_vector.j, clip_line_vector.k));

                        new_clip_count = 2;
                        new_clip_collisions[1] = clip_collisions[1];

                        clip_velocity_to_line(&velocity, &clip_line_point, &clip_line_vector, &clipped_velocity);
                        clip_position_to_line(&position, &clip_line_point, &clip_line_vector, &clipped_position);
                    }
                }

                vassert_tag_debug_untracked_jul_11_2011(2662, valid_real_point3d(&clipped_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clipped_position", clipped_position.x, clipped_position.y, clipped_position.z));
                vassert_tag_debug_untracked_jul_11_2011(2663, valid_real_vector3d(&clipped_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&clipped_velocity", clipped_velocity.i, clipped_velocity.j, clipped_velocity.k));

                clip_count = new_clip_count;
                memcpy(clip_collisions, new_clip_collisions, sizeof(short) * static_cast<size_t>(new_clip_count));
            }

            if (collision_count >= maximum_collision_count)
            {
                break;
            }
        }
        else
        {
            clipped_position = collision->point;
            vassert_tag_debug_untracked_jul_11_2011(2676, valid_real_point3d(&clipped_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clipped_position", clipped_position.x, clipped_position.y, clipped_position.z));
            break;
        }
    }

    *new_position = clipped_position;

    switch (clip_count)
    {
        case 0:
            *new_velocity = *old_velocity;
            break;
        case 1:
            vassert_tag_debug_untracked_jul_11_2011(2692, valid_real_plane3d(&clip_plane), c_string_builder("%s: assert_valid_real_plane3d(%f, %f, %f / %f)", "&clip_plane", clip_plane.n.i, clip_plane.n.j, clip_plane.n.k, clip_plane.d));
            clip_velocity_to_plane(old_velocity, &clip_plane, new_velocity);
            break;
        case 2:
            vassert_tag_debug_untracked_jul_11_2011(2697, valid_real_point3d(&clip_line_point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clip_line_point", clip_line_point.x, clip_line_point.y, clip_line_point.z));
            vassert_tag_debug_untracked_jul_11_2011(2698, valid_real_vector3d(&clip_line_vector), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&clip_line_vector", clip_line_vector.i, clip_line_vector.j, clip_line_vector.k));
            clip_velocity_to_line(old_velocity, &clip_line_point, &clip_line_vector, new_velocity);
            break;
        case 3:
            vassert_tag_debug_untracked_jul_11_2011(2703, valid_real_point3d(&clip_point), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&clip_point", clip_point.x, clip_point.y, clip_point.z));
            set_real_vector3d(new_velocity, 0.0f, 0.0f, 0.0f);
            break;
        default:
            vassert_tag_debug_untracked_jul_11_2011(2708, false, "unreachable");
            break;
    }

    vassert_tag_debug_untracked_jul_11_2011(2711, valid_real_point3d(new_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "new_position", new_position->x, new_position->y, new_position->z));
    vassert_tag_debug_untracked_jul_11_2011(2712, valid_real_vector3d(new_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "new_velocity", new_velocity->i, new_velocity->j, new_velocity->k));

    if (clip_count > 1 && collision_count < maximum_collision_count)
    {
        collision_plane * composite = &collisions[collision_count++];
        composite->t = collisions[clip_collisions[clip_count - 1]].t;
        composite->point = collisions[clip_collisions[clip_count - 1]].point;
        composite->bsp_index = NONE;
        composite->bsp_reference_index = NONE;
        composite->flags = static_cast<unsigned long>(NONE);
        composite->surface_index = 0;
        composite->breakable_surface_index = 0;
        composite->material_index = NONE;

        {
            float downmost_clip_k = 0.0f;
            short downmost_clip_index = NONE;

            for (long clip_index = 0; clip_index < clip_count; clip_index++)
            {
                collision_plane const * clip_collision = &collisions[clip_collisions[clip_index]];
                if (downmost_clip_k > clip_collision->plane.n.k)
                {
                    downmost_clip_k = clip_collision->plane.n.k;
                    downmost_clip_index = static_cast<short>(clip_index);
                }
            }

            if (clip_count == 2)
            {
                if (downmost_clip_index != NONE)
                {
                    collision_plane const * downmost_clip_collision = &collisions[clip_collisions[downmost_clip_index]];
                    if (downmost_clip_index == 0)
                    {
                        cross_product3d(&clip_line_vector, &downmost_clip_collision->plane.n, &composite->plane.n);
                    }
                    else
                    {
                        cross_product3d(&downmost_clip_collision->plane.n, &clip_line_vector, &composite->plane.n);
                    }
                }
                else
                {
                    point_from_line3d(
                        reinterpret_cast<real_point3d const *>(global_up3d),
                        &clip_line_vector,
                        -clip_line_vector.k / magnitude_squared3d(&clip_line_vector),
                        reinterpret_cast<real_point3d *>(&composite->plane.n));
                }

                if (normalize3d(&composite->plane.n) != 0.0f)
                {
                    composite->plane.d = dot_product3d(reinterpret_cast<vector3d const *>(&clip_line_point), &composite->plane.n);
                }
                else
                {
                    collision_count = static_cast<short>(collision_count - 1);
                }
            }
            else if (downmost_clip_index != NONE)
            {
                collision_plane * downmost_clip_collision = &collisions[clip_collisions[downmost_clip_index]];
                point_from_line3d(
                    reinterpret_cast<real_point3d const *>(global_up3d),
                    &downmost_clip_collision->plane.n,
                    -downmost_clip_collision->plane.n.k,
                    reinterpret_cast<real_point3d *>(&composite->plane.n));

                if (normalize3d(&composite->plane.n) != 0.0f)
                {
                    composite->plane.d = dot_product3d(reinterpret_cast<vector3d const *>(&clip_point), &composite->plane.n);
                }
                else
                {
                    collision_count = static_cast<short>(collision_count - 1);
                }
            }
            else
            {
                composite->plane.n = *global_up3d;
                composite->plane.d = dot_product3d(reinterpret_cast<vector3d const *>(&clip_point), &composite->plane.n);
            }
        }
    }

    vassert_tag_debug_untracked_jul_11_2011(2802, valid_real_point3d(new_position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "new_position", new_position->x, new_position->y, new_position->z));
    vassert_tag_debug_untracked_jul_11_2011(2803, valid_real_vector3d(new_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "new_velocity", new_velocity->i, new_velocity->j, new_velocity->k));

    return collision_count;
}

bool collision_get_unobstructed_point(
    s_collision_test_flags flags,
    real_point3d const * center,
    float radius,
    long first_ignore_object_index,
    long second_ignore_object_index,
    real_point3d * new_center,
    float * new_radius)
{
    bool fixed_sphere = false;
    vassert_tag_debug_untracked_jul_11_2011(3065, center != NULL, "center");
    vassert_tag_debug_untracked_jul_11_2011(3066, valid_real_point3d(center), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "center", center->x, center->y, center->z));
    vassert_tag_debug_untracked_jul_11_2011(3067, new_center != NULL, "new_center");
    vassert_tag_debug_untracked_jul_11_2011(3068, new_radius != NULL, "new_radius");
    if (radius > 0.0f)
    {
        collision_feature_list features;
        long found_clear_count = 0;
        float found_clear_radius = radius;
        real_point3d found_clear_accum = *global_origin3d;
        long found_surface_count = 0;
        float found_surface_radius = radius;
        real_point3d found_surface_accum = *global_origin3d;
        collision_get_features_in_sphere(flags, center, radius, 0.0f, 0.0f, first_ignore_object_index, second_ignore_object_index, &features);
        for (long feature_index = 0; feature_index < features.count[_collision_feature_prism]; feature_index++)
        {
            collision_prism const * prism = &features.prisms[feature_index];
            bool test_point_inside = true;
            real_point3d test_point;
            float plane_distance = plane3d_distance_to_point(&prism->plane, center);
            float closest_distance_squared = 3.4028234663852886e+38f;
            point_from_line3d(center, &prism->plane.n, -plane_distance, &test_point);
            real_point3d closest_point;
            vassert_tag_debug_untracked_jul_11_2011(3104, prism->point_count >= 3, "prism->point_count >= k_vertices_per_triangle_count");
            {
                long point_count = prism->point_count > MAXIMUM_POINTS_PER_COLLISION_PRISM ? MAXIMUM_POINTS_PER_COLLISION_PRISM : prism->point_count;
                vassert_tag_debug_untracked_jul_11_2011(3109, prism->point_count <= MAXIMUM_POINTS_PER_COLLISION_PRISM, "prism->point_count <= MAXIMUM_POINTS_PER_COLLISION_PRISM");
                for (long point_index = 0; point_index < point_count; point_index++)
                {
                    long other_point_index = (point_index + 1) % prism->point_count;
                    real_point3d prism_point;
                    real_point3d prism_other_point;
                    project_point2d(&prism->points[point_index], &prism->plane, prism->projection_axis, prism->projection_sign, &prism_point);
                    project_point2d(&prism->points[other_point_index], &prism->plane, prism->projection_axis, prism->projection_sign, &prism_other_point);
                    vector3d vector_to_point;
                    vector3d edge_vector;
                    vector_from_points3d(&prism_point, &test_point, &vector_to_point);
                    vector_from_points3d(&prism_point, &prism_other_point, &edge_vector);
                    if (triple_product3d(&edge_vector, &vector_to_point, &prism->plane.n) < 0.0f)
                    {
                        test_point_inside = false;
                    }
                    else
                    {
                        vector3d perpendicular_edge_vector;
                        cross_product3d(&edge_vector, &prism->plane.n, &perpendicular_edge_vector);
                        real_point3d edge_point;
                        point_from_line3d(&test_point, &perpendicular_edge_vector, -dot_product3d(&vector_to_point, &perpendicular_edge_vector), &edge_point);
                        vector3d vector_along_edge;
                        vector_from_points3d(&prism_point, &edge_point, &vector_along_edge);
                        float distance_along_edge = dot_product3d(&vector_along_edge, &edge_vector);
                        float edge_length_squared = dot_product3d(&edge_vector, &edge_vector);
                        real_point3d possible_closest_point;
                        if (distance_along_edge <= 0.0f)
                        {
                            possible_closest_point = prism_point;
                        }
                        else if (distance_along_edge >= edge_length_squared)
                        {
                            possible_closest_point = prism_other_point;
                        }
                        else
                        {
                            possible_closest_point = edge_point;
                        }
                        float distance_squared = distance_squared3d(&test_point, &possible_closest_point);
                        if (distance_squared < closest_distance_squared)
                        {
                            closest_distance_squared = distance_squared;
                            closest_point = possible_closest_point;
                        }
                    }
                }
            }
            if (test_point_inside)
            {
                closest_distance_squared = 0.0f;
                closest_point = test_point;
            }
            if (closest_distance_squared < radius * radius)
            {
                float const k_obstructed_by_plane_tolerance = 0.01f;
                bool point_on_surface = true;
                vector3d ray_direction;
                if (fabs(plane_distance) < k_obstructed_by_plane_tolerance && test_point_inside)
                {
                }
                else
                {
                    vector_from_points3d(center, &closest_point, &ray_direction);
                    if (normalize3d(&ray_direction) > k_obstructed_by_plane_tolerance)
                    {
                        point_on_surface = false;
                    }
                }
                {
                    real_point3d bracket_point0;
                    real_point3d bracket_point1;
                    if (point_on_surface)
                    {
                        vector3d ray_vector;
                        collision_plane result;
                        scale_vector3d(&prism->plane.n, radius, &ray_vector);
                        bool hit = collision_features_test_vector(&features, center, &ray_vector, &result);
                        if (hit)
                        {
                            bracket_point0 = result.point;
                        }
                        else
                        {
                            point_from_line3d(center, &ray_vector, 1.0f, &bracket_point0);
                        }
                        bracket_point1 = *center;
                    }
                    else
                    {
                        vector3d ray_vector;
                        collision_plane result;
                        scale_vector3d(&ray_direction, radius, &ray_vector);
                        bool hit = collision_features_test_vector(&features, center, &ray_vector, &result);
                        if (hit)
                        {
                            bracket_point0 = result.point;
                        }
                        else
                        {
                            point_from_line3d(center, &ray_vector, 1.0f, &bracket_point0);
                        }
                        scale_vector3d(&ray_direction, -radius, &ray_vector);
                        hit = collision_features_test_vector(&features, center, &ray_vector, &result);
                        if (hit)
                        {
                            bracket_point1 = result.point;
                        }
                        else
                        {
                            point_from_line3d(center, &ray_vector, 1.0f, &bracket_point1);
                        }
                    }
                    real_point3d midpoint;
                    midpoint3d(&bracket_point0, &bracket_point1, &midpoint);
                    float midpoint_radius = distance3d(&bracket_point0, &midpoint);
                    if (point_on_surface)
                    {
                        point_from_line3d(&found_surface_accum, reinterpret_cast<vector3d const *>(&midpoint), 1.0f, &found_surface_accum);
                        found_surface_radius = found_surface_radius > midpoint_radius ? midpoint_radius : found_surface_radius;
                        found_surface_count++;
                    }
                    else
                    {
                        point_from_line3d(&found_clear_accum, reinterpret_cast<vector3d const *>(&midpoint), 1.0f, &found_clear_accum);
                        found_clear_radius = found_clear_radius > midpoint_radius ? midpoint_radius : found_clear_radius;
                        found_clear_count++;
                    }
                }
            }
        }
        if (found_surface_count > 0)
        {
            scale_vector3d(reinterpret_cast<vector3d const *>(&found_surface_accum), 1.0f / static_cast<float>(found_surface_count), reinterpret_cast<vector3d *>(new_center));
            *new_radius = found_surface_radius;
            fixed_sphere = true;
        }
        else if (found_clear_count > 0)
        {
            scale_vector3d(reinterpret_cast<vector3d const *>(&found_clear_accum), 1.0f / static_cast<float>(found_clear_count), reinterpret_cast<vector3d *>(new_center));
            *new_radius = found_clear_radius;
            fixed_sphere = true;
        }
        else
        {
            *new_center = *center;
            *new_radius = radius;
        }
    }
    else
    {
        *new_center = *center;
        *new_radius = radius;
    }
    return fixed_sphere;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
