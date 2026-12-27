/* ---------- headers */

#include "omaha\physics\collision_bsp_references.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\physics\collision_bsp_definitions.h"
#include "omaha\physics\collision_model_definitions.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\structures\structure_bsp_definitions.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_bsp_references.cpp"

/* ---------- definitions */

struct s_tag_resource;

/* ---------- prototypes */

extern bool tag_resource_not_empty(s_tag_resource const * resource);

/* ---------- globals */

/* ---------- public code */

c_collision_bsp_reference::c_collision_bsp_reference(void)
{
    invalidate();
}

c_collision_bsp_reference::c_collision_bsp_reference(structure_bsp const * structure)
{
    if (structure->resource_interface.are_resources_valid())
    {
        initialize(structure->resource_interface.get_resources());
    }
    else
    {
        invalidate();
    }
}

bool c_structure_bsp_resource_interface::are_resources_valid(void) const
{
    return m_use_tag_resources != 0
        ? tag_resource_not_empty(reinterpret_cast<s_tag_resource const *>(m_tag_resources))
        : static_cast<bool>(static_cast<long>(m_raw_resources.count != 0));
}

c_collision_bsp_reference::c_collision_bsp_reference(
    structure_bsp const * structure,
    long instance_definition_index,
    e_collision_bsp_reference_type reference_type)
{
    if (reference_type == _collision_bsp_reference_type_cookie_cutter)
    {
        invalidate();
        vassert_tag_debug_untracked_jul_11_2011(
            46,
            VALID_INDEX(instance_definition_index, reinterpret_cast<s_tag_block const *>(structure->unknown_140 + 0x48)->count),
            "VALID_INDEX(instance_definition_index, structure->cookie_cutters.count)");
        collision_bsp const * cookie_cutter_bsp = static_cast<collision_bsp const *>(
            tag_block_get_element_with_size(
                reinterpret_cast<s_tag_block const *>(structure->unknown_140 + 0x48),
                instance_definition_index,
                sizeof(collision_bsp)));
        m_bsp = cookie_cutter_bsp;
    }
    else if (structure->resource_interface.are_resources_valid())
    {
        initialize(structure->resource_interface.get_resources(), instance_definition_index, reference_type);
    }
    else
    {
        invalidate();
    }
}

c_collision_bsp_reference::c_collision_bsp_reference(s_structure_bsp_resources const * resources)
{
    initialize(resources);
}

c_collision_bsp_reference::c_collision_bsp_reference(
    s_structure_bsp_resources const * resources,
    long instance_definition_index,
    e_collision_bsp_reference_type reference_type)
{
    initialize(resources, instance_definition_index, reference_type);
}

c_collision_bsp_reference::c_collision_bsp_reference(collision_model_bsp const * collision_model_bsp_definition)
{
    invalidate();
    m_bsp = reinterpret_cast<collision_bsp const *>(
        reinterpret_cast<unsigned char const *>(collision_model_bsp_definition) + sizeof(long));
}

long c_collision_bsp_reference::get_leaf_count(void) const
{
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->leaves.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->leaves.count;
}

long c_collision_bsp_reference::get_bsp2d_reference_count(void) const
{
    assert_tag_debug_untracked_jul_11_2011(101, valid());
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->bsp2d_references.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->bsp2d_references.count;
}

long c_collision_bsp_reference::get_bsp2d_node_count(void) const
{
    assert_tag_debug_untracked_jul_11_2011(109, valid());
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->bsp2d_nodes.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->bsp2d_nodes.count;
}

c_bsp3d_reference c_collision_bsp_reference::get_bsp3d_reference(void) const
{
    assert_tag_debug_untracked_jul_11_2011(117, valid());
    return c_bsp3d_reference(
        m_bsp != NULL ? static_cast<bsp3d const *>(static_cast<collision_bsp const *>(m_bsp)) : NULL,
        reinterpret_cast<void const *>(m_reference_type) != NULL ? static_cast<large_bsp3d const *>(reinterpret_cast<large_collision_bsp const *>(m_reference_type)) : NULL);
}

long c_collision_bsp_reference::get_surface_count(void) const
{
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->surfaces.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->surfaces.count;
}

long c_collision_bsp_reference::get_vertex_count(void) const
{
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->vertices.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->vertices.count;
}

long c_collision_bsp_reference::get_edge_count(void) const
{
    return is_small()
        ? static_cast<collision_bsp const *>(m_bsp)->edges.count
        : reinterpret_cast<large_collision_bsp const *>(m_reference_type)->edges.count;
}

void c_collision_bsp_reference::invalidate(void)
{
    m_bsp = NULL;
    m_reference_type = NULL;
}

bool c_collision_bsp_reference::valid(void) const
{
    vassert_tag_debug_untracked_jul_11_2011(152, !(m_bsp != NULL && reinterpret_cast<void const *>(m_reference_type) != NULL), "!(m_bsp!=NULL && m_large_bsp!=NULL)");
    return m_bsp != NULL || reinterpret_cast<void const *>(m_reference_type) != NULL;
}

collision_bsp const * c_collision_bsp_reference::get_small_bsp(void) const
{
    assert_tag_debug_untracked_jul_11_2011(160, valid());
    return static_cast<collision_bsp const *>(m_bsp);
}

large_collision_bsp const * c_collision_bsp_reference::get_large_bsp(void) const
{
    assert_tag_debug_untracked_jul_11_2011(168, valid());
    return reinterpret_cast<large_collision_bsp const *>(m_reference_type);
}

bool c_collision_bsp_reference::is_small(void) const
{
    assert_tag_debug_untracked_jul_11_2011(176, valid());
    return m_bsp != NULL;
}

void c_collision_bsp_reference::initialize(s_structure_bsp_resources const * resources)
{
    invalidate();
    if (reinterpret_cast<s_tag_block const *>(resources->unknown_00)->count == 1)
    {
        m_bsp = static_cast<collision_bsp const *>(
            tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(resources->unknown_00), 0, sizeof(collision_bsp)));
    }
    else if (reinterpret_cast<s_tag_block const *>(resources->unknown_00 + sizeof(s_tag_block))->count == 1)
    {
        m_reference_type = reinterpret_cast<long>(
            static_cast<large_collision_bsp const *>(
                tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(resources->unknown_00 + sizeof(s_tag_block)), 0, sizeof(large_collision_bsp))));
    }
}

void c_collision_bsp_reference::initialize(
    s_structure_bsp_resources const * resources,
    long instance_definition_index,
    e_collision_bsp_reference_type reference_type)
{
    structure_instanced_geometry_definition const * definition = static_cast<structure_instanced_geometry_definition const *>(
        tag_block_get_element_with_size(
            &resources->instanced_geometry_definitions,
            instance_definition_index,
            sizeof(structure_instanced_geometry_definition)));
    invalidate();
    switch (reference_type)
    {
    case _collision_bsp_reference_type_collision_render:
        m_bsp = reinterpret_cast<collision_bsp const *>(definition->unknown_00 + 116);
        break;
    case _collision_bsp_reference_type_collision:
        m_bsp = reinterpret_cast<collision_bsp const *>(definition->unknown_00 + 8);
        break;
    case _collision_bsp_reference_type_render:
        m_bsp = static_cast<collision_bsp const *>(
            tag_block_get_element_with_size(&definition->render_bsp, 0, sizeof(collision_bsp)));
        break;
    case _collision_bsp_reference_type_cookie_cutter:
        break;
    }
}

c_bsp3d_reference::c_bsp3d_reference(void)
{
    invalidate();
}

c_bsp3d_reference::c_bsp3d_reference(bsp3d const * small_bsp, large_bsp3d const * large_bsp)
{
    m_bsp = small_bsp;
    m_reference_type = reinterpret_cast<long>(large_bsp);
    assert_tag_debug_untracked_jul_11_2011(238, valid());
}

long c_bsp3d_reference::get_plane_count(void) const
{
    return is_small()
        ? static_cast<bsp3d const *>(m_bsp)->planes.count
        : reinterpret_cast<large_bsp3d const *>(m_reference_type)->planes.count;
}

plane3d const * c_bsp3d_reference::get_plane(long plane_index) const
{
    return is_small()
        ? static_cast<plane3d const *>(
            tag_block_get_element_with_size(&static_cast<bsp3d const *>(m_bsp)->planes, plane_index, sizeof(plane3d)))
        : static_cast<plane3d const *>(
            tag_block_get_element_with_size(&reinterpret_cast<large_bsp3d const *>(m_reference_type)->planes, plane_index, sizeof(plane3d)));
}

plane3d const * c_bsp3d_reference::get_plane_range(long first_plane_index, long plane_count) const
{
    return is_small()
        ? static_cast<plane3d const *>(
            tag_block_get_range_with_size(&static_cast<bsp3d const *>(m_bsp)->planes, first_plane_index, plane_count, sizeof(plane3d)))
        : static_cast<plane3d const *>(
            tag_block_get_range_with_size(&reinterpret_cast<large_bsp3d const *>(m_reference_type)->planes, first_plane_index, plane_count, sizeof(plane3d)));
}

long c_bsp3d_reference::get_node_count(void) const
{
    return is_small()
        ? static_cast<bsp3d const *>(m_bsp)->nodes.count
        : reinterpret_cast<large_bsp3d const *>(m_reference_type)->nodes.count;
}

void c_bsp3d_reference::get_node(long node_index, large_bsp3d_node * node) const
{
    if (is_small())
    {
        bsp3d_node const * small_node = static_cast<bsp3d_node const *>(
            tag_block_get_element_with_size(&static_cast<bsp3d const *>(m_bsp)->nodes, node_index, sizeof(bsp3d_node)));
        node->plane_index = small_node->plane_index;
        for (long side_index = 0; side_index < 2; ++side_index)
        {
            bool side = static_cast<bool>(side_index);
            if (small_node->get_child_index(side) == NONE)
            {
                node->child_indices[side_index] = NONE;
            }
            else if (s_small_bsp3d_types::bsp3d_child_index_is_leaf(small_node->get_child_index(side)))
            {
                node->child_indices[side_index] = s_large_bsp3d_types::bsp3d_child_index_from_leaf_index(
                    s_small_bsp3d_types::bsp3d_leaf_index_from_child_index(small_node->get_child_index(side)));
            }
            else
            {
                vassert_tag_debug_untracked_jul_11_2011(297, s_small_bsp3d_types::bsp3d_child_index_is_node(small_node->get_child_index(side)), "s_small_bsp3d_types::bsp3d_child_index_is_node(small_node->get_child_index(side))");
                node->child_indices[side_index] = s_large_bsp3d_types::bsp3d_child_index_from_node_index(
                    s_small_bsp3d_types::bsp3d_node_index_from_child_index(small_node->get_child_index(side)));
            }
        }
    }
    else
    {
        large_bsp3d_node const * large_node = static_cast<large_bsp3d_node const *>(
            tag_block_get_element_with_size(&reinterpret_cast<large_bsp3d const *>(m_reference_type)->nodes, node_index, sizeof(large_bsp3d_node)));
        *node = *large_node;
    }
}

long bsp3d_node::get_child_index(bool above) const
{
    return static_cast<long>(above ? front_child : back_child);
}

long s_large_bsp3d_types::bsp3d_child_index_from_node_index(long node_index)
{
    return node_index;
}

long s_large_bsp3d_types::bsp3d_child_index_from_leaf_index(long leaf_index)
{
    return leaf_index | 0x80000000;
}

bool s_small_bsp3d_types::bsp3d_child_index_is_leaf(long child_index)
{
    return (child_index & 0x800000) != 0;
}

long s_small_bsp3d_types::bsp3d_child_index_is_node(long child_index)
{
    return (child_index & 0x800000) == 0;
}

long s_small_bsp3d_types::bsp3d_leaf_index_from_child_index(long child_index)
{
    return child_index & 0x7FFFFF;
}

long s_small_bsp3d_types::bsp3d_node_index_from_child_index(long child_index)
{
    return child_index & 0x7FFFFF;
}

long c_bsp3d_reference::get_super_node_count(void) const
{
    return is_small()
        ? static_cast<bsp3d const *>(m_bsp)->super_nodes.count
        : reinterpret_cast<large_bsp3d const *>(m_reference_type)->super_nodes.count;
}

s_bsp3d_kd_super_node const * c_bsp3d_reference::get_super_node(long super_node_index) const
{
    return is_small()
        ? s_small_bsp3d_types::collision_bsp_get_bsp3d_super_node(static_cast<bsp3d const *>(m_bsp), super_node_index)
        : s_large_bsp3d_types::collision_bsp_get_bsp3d_super_node(reinterpret_cast<large_bsp3d const *>(m_reference_type), super_node_index);
}

s_bsp3d_kd_super_node const * s_large_bsp3d_types::collision_bsp_get_bsp3d_super_node(large_bsp3d const * bsp, long super_node_index)
{
    return static_cast<s_bsp3d_kd_super_node const *>(
        tag_block_get_element_with_size(&bsp->super_nodes, super_node_index, sizeof(s_bsp3d_kd_super_node)));
}

s_bsp3d_kd_super_node const * s_small_bsp3d_types::collision_bsp_get_bsp3d_super_node(bsp3d const * bsp, long super_node_index)
{
    return static_cast<s_bsp3d_kd_super_node const *>(
        tag_block_get_element_with_size(&bsp->super_nodes, super_node_index, sizeof(s_bsp3d_kd_super_node)));
}

void c_bsp3d_reference::invalidate(void)
{
    m_bsp = NULL;
    m_reference_type = NULL;
}

bool c_bsp3d_reference::valid(void) const
{
    vassert_tag_debug_untracked_jul_11_2011(338, !(m_bsp != NULL && reinterpret_cast<void const *>(m_reference_type) != NULL), "!(m_bsp!=NULL && m_large_bsp!=NULL)");
    return m_bsp != NULL || reinterpret_cast<void const *>(m_reference_type) != NULL;
}

bsp3d const * c_bsp3d_reference::get_small_bsp(void) const
{
    assert_tag_debug_untracked_jul_11_2011(346, valid());
    return static_cast<bsp3d const *>(m_bsp);
}

large_bsp3d const * c_bsp3d_reference::get_large_bsp(void) const
{
    assert_tag_debug_untracked_jul_11_2011(354, valid());
    return reinterpret_cast<large_bsp3d const *>(m_reference_type);
}

bool c_bsp3d_reference::is_small(void) const
{
    assert_tag_debug_untracked_jul_11_2011(362, valid());
    return m_bsp != NULL;
}

/* ---------- private code */
