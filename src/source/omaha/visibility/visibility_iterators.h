#ifndef __VISIBILITY_ITERATORS_H__
#define __VISIBILITY_ITERATORS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection_items.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_iterators.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_handler>
struct s_visible_object_part_iterator
{
    void iterate_all_parts(s_visible_object_render_visibility const * visibility_object, unsigned long part_ignore_flags)
    {
        m_visibility_object = visibility_object;
        assert_tag_debug_untracked_jul_11_2011(312, m_visibility_object->info.geometry.render_model_index != NONE);
        m_render_model = static_cast<render_model_definition const *>(tag_get(RENDER_MODEL_DEFINITION_TAG, visibility_object->info.geometry.render_model_index));
        m_render_geometry = &m_render_model->render_geometry;
        assert_tag_debug_untracked_jul_11_2011(317, m_render_model->materials.count > 0);
        m_materials = static_cast<geometry_material const *>(tag_block_get_element_with_size(&m_render_model->materials, 0, sizeof(geometry_material)));
        assert_tag_debug_untracked_jul_11_2011(320, VALID_COUNT(visibility_object->info.geometry.region_count, NUMBEROF(visibility_object->info.geometry.region_mesh_indices)));

        for (m_region_index = 0; m_region_index < visibility_object->info.geometry.region_count; m_region_index++)
        {
            m_mesh_index = visibility_object->info.geometry.region_mesh_indices[m_region_index];
            if (m_mesh_index != BYTE_MAX)
            {
                m_mesh = static_cast<s_mesh const *>(tag_block_get_element_with_size(&m_render_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
                if (static_cast<t_handler *>(this)->handle_object_mesh(m_mesh))
                {
                    for (m_part_index = 0; m_part_index < m_mesh->parts.count; m_part_index++)
                    {
                        m_part = static_cast<s_part const *>(tag_block_get_element_with_size(&m_mesh->parts, m_part_index, sizeof(s_part)));
                        if ((m_part->flags & part_ignore_flags) == 0)
                        {
                            static_cast<t_handler *>(this)->handle_object_part(m_part);
                        }
                    }
                }
            }
        }
    }

    s_visible_object_render_visibility const * m_visibility_object; // 0x00
    render_model_definition const * m_render_model;                 // 0x04
    s_render_geometry const * m_render_geometry;                    // 0x08
    geometry_material const * m_materials;                          // 0x0C
    long m_region_index;                                            // 0x10
    long m_mesh_index;                                              // 0x14
    s_mesh const * m_mesh;                                          // 0x18
    long m_part_index;                                              // 0x1C
    s_part const * m_part;                                          // 0x20
    long m_reserved_24;                                             // 0x24
    long m_reserved_28;                                             // 0x28
};

template<typename t_handler>
struct s_visible_object_instance_iterator : t_handler
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __VISIBILITY_ITERATORS_H__

