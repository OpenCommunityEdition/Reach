#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\particle_model_definitions.cpp"

/* ---------- headers */

#include <math.h>

#include "omaha\effects\particle_model_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\render_mesh.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

e_vertex_buffer_usage const c_particle_model_definition::x_vertex_buffer_usage = _vertex_buffer_usage_standard;

static s_tag_struct_legacy_vtable const gpu_data_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const gpu_data_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim gpu_data_struct_vtable_shim(&gpu_data_struct_legacy_vtable, &gpu_data_struct_manual_fixup);

static s_tag_struct_legacy_vtable const particle_model_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const particle_model_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim particle_model_struct_definition_vtable_shim(&particle_model_struct_definition_legacy_vtable, &particle_model_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_particle_model_vtable;
s_tag_group_stream_definition legacy_particle_model_stream_definition;
s_tag_group_sync_definition legacy_particle_model_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_particle_model_vtable_shim(&legacy_particle_model_vtable, &legacy_particle_model_stream_definition, &legacy_particle_model_xsync_declaration);

/* ---------- public code */

bool c_particle_model_definition::get_has_mesh(void) const
{
    s_mesh const * mesh = static_cast<s_mesh const *>(
        tag_block_get_element_with_size(&m_render_geometry.meshes, 0, sizeof(s_mesh)));

    if (mesh != 0)
    {
        unsigned short vertex_buffer_index = mesh->vertex_buffer_indices[x_vertex_buffer_usage];
        if (vertex_buffer_index != 0xFFFF)
        {
            return true;
        }
    }

    generate_event(_event_error, "effects:particles:Particle model tag contains no imported mesh!");
    return false;
}

float c_particle_model_definition::get_bounding_radius(void) const
{
    s_compression_info const * compression_info = static_cast<s_compression_info const *>(
        tag_block_get_element_with_size(&m_render_geometry.compression_infos, 0, sizeof(s_compression_info)));
    float bounding_radius = 0.0f;

    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.x0));
    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.x1));
    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.y0));
    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.y1));
    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.z0));
    bounding_radius = MAX(bounding_radius, fabsf(compression_info->position_bounds.z1));

    return bounding_radius;
}

void c_particle_model_definition::set_vertex_stream(void) const
{
    s_mesh const * mesh = static_cast<s_mesh const *>(
        tag_block_get_element_with_size(&m_render_geometry.meshes, 0, sizeof(s_mesh)));
    assert_tag_debug_untracked_jul_11_2011(110, mesh);

    c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(&m_render_geometry, mesh, x_vertex_buffer_usage);
    assert_tag_debug_untracked_jul_11_2011(112, vertex_buffer);

    c_rasterizer_shaders::set_vertex_stream(vertex_buffer);

    s_compression_info const * compression_info = static_cast<s_compression_info const *>(
        tag_block_get_element_with_size(&m_render_geometry.compression_infos, 0, sizeof(s_compression_info)));
    render_mesh_submit_compression(compression_info);
}

/* ---------- private code */
