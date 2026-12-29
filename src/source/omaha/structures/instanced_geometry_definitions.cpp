#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\instanced_geometry_definitions.cpp"
#define __INSTANCED_GEOMETRY_DEFINITIONS_IMPLEMENTATION__

/* ---------- headers */

#include <string.h>
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum
{
    MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO = 16
};
static long const k_maximum_instance_geometry_instances_per_structure_bsp = 8192;
static long const k_maximum_global_instance_count =
    MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO * k_maximum_instance_geometry_instances_per_structure_bsp;
static long const k_minimum_physics_model_shape_reference_count = 128;
static long const k_havok_alignment_bits = 4;

/* ---------- definitions */

extern s_tag_field instanced_geometry_instance_fields_v2[];
extern s_tag_field instanced_geometry_instance_fields_v3[];

/* ---------- prototypes */

/* ---------- globals */

static unsigned short g_single_pass_render_distances[k_maximum_global_instance_count];

static s_tag_struct_legacy_vtable const polyhedron_with_material_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const polyhedron_with_material_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim polyhedron_with_material_block_struct_definition_vtable_shim(
    &polyhedron_with_material_block_struct_definition_legacy_vtable,
    &polyhedron_with_material_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const structure_bsp_instanced_geometry_definition_block_struct_definition_legacy_vtable =
{
    NULL,
    reinterpret_cast<bool (*)(long, void *, bool)>(instanced_geometry_definition_postprocess),
    NULL,
    structure_bsp_instance_geometry_definition_delete,
    NULL,
    NULL,
    NULL
};
static s_tag_struct_manual_fixup_definition const structure_bsp_instanced_geometry_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim structure_bsp_instanced_geometry_definition_block_struct_definition_vtable_shim(
    &structure_bsp_instanced_geometry_definition_block_struct_definition_legacy_vtable,
    &structure_bsp_instanced_geometry_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const decomposed_poop_physics_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const decomposed_poop_physics_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim decomposed_poop_physics_block_struct_definition_vtable_shim(
    &decomposed_poop_physics_block_struct_definition_legacy_vtable,
    &decomposed_poop_physics_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const instanced_geometry_physics_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const instanced_geometry_physics_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim instanced_geometry_physics_block_struct_definition_vtable_shim(
    &instanced_geometry_physics_block_struct_definition_legacy_vtable,
    &instanced_geometry_physics_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cubemap_sample_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cubemap_sample_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cubemap_sample_struct_vtable_shim(
    &cubemap_sample_struct_legacy_vtable,
    &cubemap_sample_struct_manual_fixup);

static s_tag_struct_definition instanced_geometry_block_field_set[] =
{
    declare_legacy_field_set(instanced_geometry_instance_fields_v2, "instanced_geometry_instance_fields_v2", 88, 0, -1, convert_instanced_geometry_instance),
    declare_legacy_field_set(instanced_geometry_instance_fields_v2, "instanced_geometry_instance_fields_v2", 88, 0, -1, convert_instanced_geometry_instance),
    declare_legacy_field_set(instanced_geometry_instance_fields_v3, "instanced_geometry_instance_fields_v3", 160, 0, -1, NULL),
};

static s_tag_struct_legacy_vtable const structure_bsp_instanced_geometry_instances_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const structure_bsp_instanced_geometry_instances_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim structure_bsp_instanced_geometry_instances_block_struct_definition_vtable_shim(
    &structure_bsp_instanced_geometry_instances_block_struct_definition_legacy_vtable,
    &structure_bsp_instanced_geometry_instances_block_struct_definition_manual_fixup);

s_tag_struct_definition structure_bsp_instanced_geometry_instances_block_struct_definition =
{
    "structure_bsp_instanced_geometry_instances_block",
    "structure_bsp_instanced_geometry_instances_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    0x183,
    { 0x1aed06e6, 0xf1ac46b4, 0x8a2af2d2, 0xda51b54a },
    instanced_geometry_block_field_set[NUMBEROF(instanced_geometry_block_field_set) - 1].fields,
    instanced_geometry_block_field_set[NUMBEROF(instanced_geometry_block_field_set) - 1].struct_size,
    instanced_geometry_block_field_set[NUMBEROF(instanced_geometry_block_field_set) - 1].size_string,
    instanced_geometry_block_field_set[NUMBEROF(instanced_geometry_block_field_set) - 1].alignment_bits,
    -1,
    -1,
    NULL,
    NUMBEROF(instanced_geometry_block_field_set) - 1,
    instanced_geometry_block_field_set,
    NUMBEROF(instanced_geometry_block_field_set),
    NUMBEROF(instanced_geometry_block_field_set) > 1 ? &instanced_geometry_block_field_set[NUMBEROF(instanced_geometry_block_field_set) - 2] : NULL,
    false,
    &structure_bsp_instanced_geometry_instances_block_struct_definition_vtable_shim,
};

static s_tag_struct_legacy_vtable const structure_bsp_instanced_geometry_instances_without_names_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const structure_bsp_instanced_geometry_instances_without_names_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim structure_bsp_instanced_geometry_instances_without_names_block_struct_definition_vtable_shim(
    &structure_bsp_instanced_geometry_instances_without_names_block_struct_definition_legacy_vtable,
    &structure_bsp_instanced_geometry_instances_without_names_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const structure_bsp_instanced_geometry_instances_names_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const structure_bsp_instanced_geometry_instances_names_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim structure_bsp_instanced_geometry_instances_names_block_struct_definition_vtable_shim(
    &structure_bsp_instanced_geometry_instances_names_block_struct_definition_legacy_vtable,
    &structure_bsp_instanced_geometry_instances_names_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const global_render_model_instance_placement_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_render_model_instance_placement_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim global_render_model_instance_placement_block_struct_definition_vtable_shim(
    &global_render_model_instance_placement_block_struct_definition_legacy_vtable,
    &global_render_model_instance_placement_block_struct_definition_manual_fixup);

/* ---------- public code */

bool instanced_geometry_definition_postprocess(long tag_index, structure_instanced_geometry_definition * definition, bool new_tag)
{
    bool result = true;
    return result;
}

short instanced_geometry_get_lightmapping_policy(structure_instanced_geometry_instance const * instance, bool updated)
{
    assert_tag_debug_untracked_jul_11_2011(513, instance);
    return lightmapping_policy_get_updated_policy(
        reinterpret_cast<s_instanced_geometry_instance_view const *>(instance)->lightmapping_policy,
        updated);
}

short lightmapping_policy_get_updated_policy(short policy, bool updated)
{
    short result = policy;
    if (updated && result != 1 && result != 2)
    {
        result = 1;
    }
    return result;
}

void structure_bsp_instance_geometry_definition_delete(void * address)
{
}

c_convex_vertices_shape::c_convex_vertices_shape(
    hkFinishLoadedObjectFlag flag,
    long user_data,
    FourVectors * rotated_vertices,
    hkVector4 * plane_equations) :
    hkpConvexVerticesShape(flag)
{
    update_shape_definition_reference_count_and_user_data(this, user_data);
    m_rotatedVertices.m_data = rotated_vertices;
    m_planeEquations.m_data = plane_equations;
}

c_convex_vertices_shape::~c_convex_vertices_shape(void)
{
    if (!assert_handle("unreachable", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\physics_model_definitions.h", 546))
    {
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
        else
        {
            assert_halt();
        }
    }
}

c_convex_vertices_shape_with_material::c_convex_vertices_shape_with_material(
    hkFinishLoadedObjectFlag flag,
    long user_data,
    FourVectors * rotated_vertices,
    hkVector4 * plane_equations) :
    c_convex_vertices_shape(flag, user_data, rotated_vertices, plane_equations)
{
}

c_mopp_bv_tree_shape::c_mopp_bv_tree_shape(
    hkpShapeCollection const * collection,
    hkpMoppCode const * code,
    float scale,
    bool in_tag) :
    hkpMoppBvTreeShape(collection, code)
{
    m_scale = (scale == 1.0f) ? 0.0f : scale;
    if (in_tag)
    {
        update_shape_definition_reference_count_and_user_data(this, 0);
    }
}

c_mopp_bv_tree_shape::c_mopp_bv_tree_shape(
    hkFinishLoadedObjectFlag flag,
    long user_data,
    hkpShapeCollection const * collection,
    hkpMoppCode const * code) :
    hkpMoppBvTreeShape(finish_loaded_object_flag_get(false))
{
    m_code = code;
    new (&m_child) hkpSingleShapeContainer(flag, collection);
    new (this) c_mopp_bv_tree_shape(flag);
    update_shape_definition_reference_count_and_user_data(this, user_data);
}

c_mopp_bv_tree_shape::c_mopp_bv_tree_shape(hkFinishLoadedObjectFlag flag) :
    hkpMoppBvTreeShape(flag)
{
    update_shape_definition_reference_count_and_user_data(this, 0);
}

c_mopp_bv_tree_shape::~c_mopp_bv_tree_shape(void)
{
}

void instanced_geometry_definition_fixup_polyhedra_physics(structure_instanced_geometry_definition * definition)
{
    long four_vector_offset = 0;
    long plane_equation_offset = 0;
    for (long polyhedron_index = 0;
         polyhedron_index < reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedra.count;
         polyhedron_index++)
    {
        c_convex_vertices_shape_with_material * shape =
            static_cast<c_convex_vertices_shape_with_material *>(tag_block_get_element_with_size(
                &reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedra,
                polyhedron_index,
                sizeof(c_convex_vertices_shape_with_material)));
        hkpConvexVerticesShape::FourVectors * rotated_vertices =
            static_cast<hkpConvexVerticesShape::FourVectors *>(tag_block_get_element_with_size(
                &reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedron_four_vectors,
                four_vector_offset,
                sizeof(hkpConvexVerticesShape::FourVectors)));
        hkVector4 * plane_equations =
            static_cast<hkVector4 *>(tag_block_get_element_with_size(
                &reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedron_plane_equations,
                plane_equation_offset,
                sizeof(hkVector4)));
        new (shape) c_convex_vertices_shape_with_material(
            finish_loaded_object_flag_get(true), 'poop', rotated_vertices, plane_equations);
        four_vector_offset += shape->m_rotatedVertices.getSize();
        plane_equation_offset += shape->m_planeEquations.getSize();
    }
}

void instanced_geometry_definition_build_mopp_code(s_structure_bsp_resources const * resources, long definition_index)
{
    structure_instanced_geometry_definition * definition =
        static_cast<structure_instanced_geometry_definition *>(tag_block_get_element_with_size(
            &resources->instanced_geometry_definitions,
            definition_index,
            sizeof(structure_instanced_geometry_definition)));
    c_collision_bsp_reference bsp_reference(
        resources,
        definition_index,
        c_collision_bsp_reference::_collision_bsp_reference_type_collision);
    hkpShapeCollection const * shape_collection = NULL;
    hkpShapeContainer::ShapeBuffer shape_buffer;

    if (reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedra.count > 0)
    {
        shape_collection = new (&shape_buffer) c_decomposed_poop_shape(definition, 1.0f);
    }
    else if (bsp_reference.get_surface_count() > 0)
    {
        shape_collection = new (&shape_buffer) c_collision_geometry_shape(
            c_collision_geometry_shape::_collision_geometry_shape_type_collision_bsp,
            bsp_reference,
            -1,
            -1,
            -1,
            0.0f,
            true,
            NULL,
            NULL);
    }

    if (shape_collection != NULL)
    {
        hkpMoppCompilerInput input;
        input.setAbsoluteFitToleranceOfTriangles(0.0625f);
        {
            havok_prepare_fpu_for_update();
            c_havok_memory_enable_system_allocator system_allocator;
            havok_can_modify_state_allow();
            hkpMoppCode * mopp_code = hkpMoppUtility::buildCode(shape_collection, input, NULL);
            tag_block_resize(&reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->mopp_codes, 0);
            havok_mopp_code_definitions_append_mopp_code(&reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->mopp_codes, mopp_code);
            assert_tag_debug_untracked_jul_11_2011(672, mopp_code->getReferenceCount()==1);
            mopp_code->removeReference();
            mopp_code = NULL;
            havok_can_modify_state_disallow();
            havok_restore_fpu_from_update();
        }
    }
}

bool instanced_geometry_physics_build(
    s_instanced_geometry_physics_definition * physics_definition,
    s_tag_block * mopp_codes,
    structure_bsp const * bsp,
    long instance_index)
{
    s_instanced_geometry_instance_view const * instance =
        static_cast<s_instanced_geometry_instance_view const *>(tag_block_get_element_with_size(
            &bsp->instanced_geometry_instances,
            instance_index,
            sizeof(structure_instanced_geometry_instance)));
    structure_instanced_geometry_definition * definition =
        static_cast<structure_instanced_geometry_definition *>(tag_block_get_element_with_size(
            &bsp->resource_interface.get_resources()->instanced_geometry_definitions,
            instance->definition_index,
            sizeof(structure_instanced_geometry_definition)));
    bool success = false;
    hkpShapeCollection * shape_collection = NULL;
    float instance_scale = (instance->scale == 1.0f) ? 0.0f : instance->scale;

    if (reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->polyhedra.count > 0)
    {
        instanced_geometry_definition_fixup_polyhedra_physics(definition);
        tag_block_resize(&physics_definition->decomposed_poop_shapes, 1);
        shape_collection = static_cast<hkpShapeCollection *>(tag_block_get_element_with_size(
            &physics_definition->decomposed_poop_shapes,
            0,
            sizeof(c_decomposed_poop_shape)));
        new (shape_collection) c_decomposed_poop_shape(definition, instance->scale);
    }
    else if (reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->collision_bsp.count > 0)
    {
        c_collision_bsp_reference bsp_reference(
            bsp,
            instance->definition_index,
            c_collision_bsp_reference::_collision_bsp_reference_type_collision);
        tag_block_resize(&physics_definition->collision_geometry_shapes, 1);
        shape_collection = static_cast<hkpShapeCollection *>(tag_block_get_element_with_size(
            &physics_definition->collision_geometry_shapes,
            0,
            sizeof(c_collision_geometry_shape)));
        new (shape_collection) c_collision_geometry_shape(
            c_collision_geometry_shape::_collision_geometry_shape_type_collision_bsp,
            bsp_reference,
            -1,
            -1,
            -1,
            instance_scale,
            true,
            NULL,
            NULL);
    }

    if (shape_collection != NULL)
    {
        hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(mopp_codes, 0);
        assert_tag_debug_untracked_jul_11_2011(724, mopp_code->getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        new (&physics_definition->mopp_bv_tree_shape) c_mopp_bv_tree_shape(shape_collection, mopp_code, instance_scale, true);
        assert_tag_debug_untracked_jul_11_2011(728, physics_definition->mopp_bv_tree_shape.getReferenceCount()==k_minimum_physics_model_shape_reference_count);
        assert_tag_debug_untracked_jul_11_2011(730, pointer_is_aligned(shape_collection, k_havok_alignment_bits));
        assert_tag_debug_untracked_jul_11_2011(731, pointer_is_aligned(&physics_definition->mopp_bv_tree_shape, k_havok_alignment_bits));
        success = true;
    }

    return success;
}

void instanced_geometry_physics_fixup(
    s_instanced_geometry_physics_definition * physics_definition,
    s_structure_bsp_resources const * resources,
    long definition_index)
{
    structure_instanced_geometry_definition * definition =
        static_cast<structure_instanced_geometry_definition *>(tag_block_get_element_with_size(
            &resources->instanced_geometry_definitions,
            definition_index,
            sizeof(structure_instanced_geometry_definition)));
    hkpShapeCollection * shape_collection = NULL;

    if (physics_definition->decomposed_poop_shapes.count > 0)
    {
        shape_collection = static_cast<hkpShapeCollection *>(tag_block_get_element_with_size(
            &physics_definition->decomposed_poop_shapes,
            0,
            sizeof(c_decomposed_poop_shape)));
        new (shape_collection) c_decomposed_poop_shape(finish_loaded_object_flag_get(true), definition);
    }
    else if (physics_definition->collision_geometry_shapes.count > 0)
    {
        c_collision_bsp_reference bsp_reference(
            resources,
            definition_index,
            c_collision_bsp_reference::_collision_bsp_reference_type_collision);
        shape_collection = static_cast<hkpShapeCollection *>(tag_block_get_element_with_size(
            &physics_definition->collision_geometry_shapes,
            0,
            sizeof(c_collision_geometry_shape)));
        new (shape_collection) c_collision_geometry_shape(finish_loaded_object_flag_get(true), bsp_reference);
    }

    if (shape_collection != NULL && reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->mopp_codes.count != 0)
    {
        hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(
            &reinterpret_cast<s_instanced_geometry_definition_physics_view *>(definition)->mopp_codes, 0);
        new (&physics_definition->mopp_bv_tree_shape) c_mopp_bv_tree_shape(
            finish_loaded_object_flag_get(true), 0, shape_collection, mopp_code);
    }
}

void instanced_geometry_physics_initialize_for_new_bsp(
    s_instanced_geometry_physics_definition * physics_definition,
    long structure_bsp_index,
    long instance_index)
{
    if (physics_definition->decomposed_poop_shapes.count > 0)
    {
    }
    else if (physics_definition->collision_geometry_shapes.count > 0)
    {
        c_collision_geometry_shape * shape = static_cast<c_collision_geometry_shape *>(tag_block_get_element_with_size(
            &physics_definition->collision_geometry_shapes,
            0,
            sizeof(c_collision_geometry_shape)));
        shape->m_type = 2;
        shape->m_bsp_index = static_cast<signed char>(structure_bsp_index);
        shape->m_region_index = static_cast<short>(instance_index);
    }
}

void instanced_geometry_physics_calculate_bounds(
    s_instanced_geometry_physics_definition const * physics_definition,
    real_matrix4x3 const * matrix,
    real_rectangle3d * bounds)
{
    hkAabb aabb;
    hkTransform transform;
    hkTransform_from_matrix4x3(&transform, matrix);
    if (physics_definition->decomposed_poop_shapes.count > 0)
    {
        c_decomposed_poop_shape const * shape = static_cast<c_decomposed_poop_shape const *>(tag_block_get_element_with_size(
            &physics_definition->decomposed_poop_shapes,
            0,
            sizeof(c_decomposed_poop_shape)));
        hkAabbUtil::calcAabb(transform, shape->m_aabb_half_extents, shape->m_aabb_center, 0.0f, aabb);
    }
    else if (physics_definition->collision_geometry_shapes.count > 0)
    {
        c_collision_geometry_shape const * shape = static_cast<c_collision_geometry_shape const *>(tag_block_get_element_with_size(
            &physics_definition->collision_geometry_shapes,
            0,
            sizeof(c_collision_geometry_shape)));
        hkAabbUtil::calcAabb(transform, shape->m_aabb_half_extents, shape->m_aabb_center, 0.0f, aabb);
    }
    real_rectangle3d_from_hkAabb(bounds, &aabb);
}

void push_single_pass_render_distance(float distance, long structure_bsp_index, long instance_index)
{
    long instance_global_index = build_index_of_global_instance_list(structure_bsp_index, instance_index);
    assert_tag_debug_untracked_jul_11_2011(828, VALID_INDEX(instance_global_index, MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO*k_maximum_instance_geometry_instances_per_structure_bsp));
    float render_distance = half_to_real(g_single_pass_render_distances[instance_global_index]);
    render_distance = MAX(render_distance, distance * distance);
    g_single_pass_render_distances[instance_global_index] = real_to_half(render_distance);
}

void structure_instanced_geometry_instance::push_single_pass_render_distance(float distance)
{
    reinterpret_cast<s_instanced_geometry_instance_view *>(this)->single_pass_render_distance_squared =
        MAX(reinterpret_cast<s_instanced_geometry_instance_view *>(this)->single_pass_render_distance_squared, distance * distance);
}

void reset_single_pass_render_distance(void)
{
    memset(g_single_pass_render_distances, 0, sizeof(g_single_pass_render_distances));
}

float get_single_pass_render_distance(long structure_bsp_index, long instance_index)
{
    long instance_global_index = build_index_of_global_instance_list(structure_bsp_index, instance_index);
    assert_tag_debug_untracked_jul_11_2011(850, VALID_INDEX(instance_global_index, MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO*k_maximum_instance_geometry_instances_per_structure_bsp));
    float render_distance = half_to_real(g_single_pass_render_distances[instance_global_index]);
    return render_distance;
}

long instanced_geometry_definition_get_physics_primitive_count(s_instanced_geometry_physics_definition const * physics_definition)
{
    long primitive_count = 0;
    if (physics_definition->collision_geometry_shapes.count > 0)
    {
        c_collision_geometry_shape const * shape = static_cast<c_collision_geometry_shape const *>(tag_block_get_element_with_size(
            &physics_definition->collision_geometry_shapes,
            0,
            sizeof(c_collision_geometry_shape)));
        primitive_count = shape->getNumChildShapes();
    }
    else if (physics_definition->decomposed_poop_shapes.count > 0)
    {
        c_decomposed_poop_shape const * shape = static_cast<c_decomposed_poop_shape const *>(tag_block_get_element_with_size(
            &physics_definition->decomposed_poop_shapes,
            0,
            sizeof(c_decomposed_poop_shape)));
        primitive_count = shape->getNumChildShapes();
    }
    return primitive_count;
}

bool convert_instanced_geometry_instance(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    structure_instanced_geometry_instance_v2 * old_instance = static_cast<structure_instanced_geometry_instance_v2 *>(old_elements);
    s_instanced_geometry_instance_v3_layout * new_instance = static_cast<s_instanced_geometry_instance_v3_layout *>(new_elements);
    assert_tag_debug_untracked_jul_11_2011(569, version==0 || version==1);
    assert_tag_debug_untracked_jul_11_2011(570, old_element_size==sizeof(struct structure_instanced_geometry_instance_v2));
    vassert_tag_debug_untracked_jul_11_2011(571, new_element_size==sizeof(struct s_instanced_geometry_instance_v3_layout), "new_element_size==sizeof(struct structure_instanced_geometry_instance)");
    new_instance->transform = *reinterpret_cast<s_instanced_geometry_transform const *>(old_instance->base_transform);
    new_instance->definition_index = old_instance->definition_index;
    new_instance->lightmap_index = old_instance->lightmap_index;
    destroy_tag_reference(reinterpret_cast<s_tag_reference *>(old_instance->legacy_reference));
    return true;
}
