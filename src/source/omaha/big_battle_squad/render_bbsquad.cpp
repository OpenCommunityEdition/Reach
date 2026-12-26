/* ---------- headers */

#include "omaha\big_battle_squad\render_bbsquad.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\render\imposters\render_imposter.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\lightmap_sample.h"
#include "omaha\render\render_information.h"
#include "omaha\render\render_mesh.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\big_battle_squad\\render_bbsquad.cpp"

/* ---------- constants */

enum
{
    k_bbsquad_vertex_constant_register = 232,
    k_bbsquad_default_constant_register = 248,
    k_bbsquad_explicit_shader_index = 116,
    k_bbsquad_explicit_vertex_type = 27,
    k_bbsquad_explicit_entry_point = 12,
    k_bbsquad_explicit_vertex_decl = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_render_debug_big_battle_squads = true;

static unsigned long const k_bbsquad_default_shader_constant_bits[4] = { 0x7FC00000, 0x00000000, 0x00000000, 0x7FC00000 };
static vector4d const * g_bbsquad_default_shader_constant = reinterpret_cast<vector4d const *>(k_bbsquad_default_shader_constant_bits);

static bool _squad_visibility[k_maximum_bbsquad_count];
static s_lightmap_sample _squad_lightmap_samples[k_maximum_bbsquad_count];
static s_bbsquad_render_buffer _squad_buffers[k_swap_squad_unit_buffer_count];
static long _writable_squad_buffer_index;
static bool _has_squad_buffers_been_initialized;

/* ---------- public code */

void c_bbsquad_renderer::clear(void)
{
    for (long buffer_index = 0; buffer_index < k_swap_squad_unit_buffer_count; ++buffer_index)
    {
        s_bbsquad_render_buffer * buffer = &_squad_buffers[buffer_index];
        buffer->valid = false;
        buffer->squad_count = 0;
        buffer->unit_count = 0;
    }

    _writable_squad_buffer_index = 0;
}

void c_bbsquad_renderer::initialize(void)
{
    clear();
    assert_tag_debug_untracked_jul_11_2011(103, _has_squad_buffers_been_initialized == false);

    for (long buffer_index = 0; buffer_index < k_swap_squad_unit_buffer_count; ++buffer_index)
    {
        s_bbsquad_render_buffer * buffer = &_squad_buffers[buffer_index];
        buffer->vertex_buffer.create(static_cast<e_vertex_buffer_declaration>(35), k_maximum_bbsquad_unit_count);
    }

    _has_squad_buffers_been_initialized = true;
}

void c_bbsquad_renderer::dispose(void)
{
    clear();

    if (_has_squad_buffers_been_initialized)
    {
        for (long buffer_index = 0; buffer_index < k_swap_squad_unit_buffer_count; ++buffer_index)
        {
            s_bbsquad_render_buffer * buffer = &_squad_buffers[buffer_index];
            buffer->vertex_buffer.release();
        }
    }

    _has_squad_buffers_been_initialized = false;
}

void c_bbsquad_renderer::initialize_for_new_map(void)
{
    clear();
}

void c_bbsquad_renderer::dispose_from_old_map(void)
{
    clear();
}

bool c_bbsquad_renderer::render_one_squad_for_xenon(
    s_bbsquad const * squad,
    s_lightmap_sample * lightmap_sample)
{
    assert_tag_debug_untracked_jul_11_2011(146, squad);

    bool succeeded = true;
    s_imposter_model_definition * model_imposter = static_cast<s_imposter_model_definition *>(tag_get(IMPOSTER_MODEL_DEFINITION_TAG, squad->imposter_tag_index));
    s_render_geometry * imposter_geometry = &model_imposter->render_geometry;
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&imposter_geometry->meshes, 0, sizeof(s_mesh)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, 0, sizeof(s_part)));

    if (!(TEST_BIT(mesh->flags, _mesh_flag_unindexed_bit) ? 1 : 0) || mesh->index_buffer_type != _primitive_type_triangle_strip)
    {
        generate_event(_event_warning, "a model hasn't been set big_battle_object flag!");
        succeeded = false;
        goto done;
    }

    long unit_triangle_count = part->index_count - 2;
    assert_tag_debug_untracked_jul_11_2011(164, unit_triangle_count > 0);

    long total_index_count = part->index_count;
    {
        float now = game_time_get_safe_in_seconds();
        vector4d constants;
        constants.i = static_cast<float>(total_index_count + 2);
        constants.j = static_cast<float>(total_index_count - 1);
        constants.k = static_cast<float>(squad->animation_parameter);
        constants.l = (now - squad->start_time > 0.0f) ? (now - squad->start_time) : 0.0f;

        c_rasterizer_shaders::set_vertex_shader_constant(k_bbsquad_vertex_constant_register, 1, &constants);
        c_rasterizer_shaders::set_vertex_shader_constant(k_bbsquad_default_constant_register, 1, g_bbsquad_default_shader_constant);

        s_compression_info * compression_info = static_cast<s_compression_info *>(tag_block_get_element_with_size(&imposter_geometry->compression_infos, 0, sizeof(s_compression_info)));
        render_mesh_submit_compression(compression_info);
    }

    if (lightmap_sample != NULL)
    {
        c_lighting_interface::set_lightmap_sample_constants(lightmap_sample, 1.0f, false);
    }

    c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(imposter_geometry, mesh, _vertex_buffer_usage_standard);
    succeeded &= c_rasterizer_shaders::set_vertex_stream(vertex_buffer);

    c_rasterizer_vertex_buffer const * prt_stream = mesh_get_vertex_buffer(imposter_geometry, mesh, _vertex_buffer_usage_prt);
    succeeded &= c_rasterizer_shaders::set_vertex_stream(prt_stream);

    if (succeeded)
    {
        c_render_information::add_index_count(part->index_count);
        c_render_information::add_vertex_count(part->budget_vertex_count);
        c_rasterizer::draw_vertices(_primitive_type_triangle_strip, 0, (total_index_count + 2) * squad->unit_count);
    }

done:
    return succeeded;
}

bool c_bbsquad_renderer::render_for_xenon(
    long render_mode,
    long squad_count,
    s_bbsquad const * squads,
    c_rasterizer_vertex_buffer const * vertex_buffer)
{
    assert_tag_debug_untracked_jul_11_2011(223, _has_squad_buffers_been_initialized);

    c_rasterizer_shaders::set_vertex_stream(vertex_buffer);
    c_imposter_renderer::render_object_imposters_begin(render_mode, 0);
    c_rasterizer_shaders::set_explicit_shaders(
        k_bbsquad_explicit_shader_index,
        static_cast<e_vertex_type>(k_bbsquad_explicit_vertex_type),
        _transfer_vertex_none,
        static_cast<e_entry_point>(k_bbsquad_explicit_entry_point));
    c_vertex_declaration_table::set_explicit(static_cast<e_explicit_vertex_type>(k_bbsquad_explicit_vertex_decl));

    short active_bsp_mask = static_cast<short>(global_structure_bsp_active_mask_get());
    for (long squad_index = 0; squad_index < squad_count; ++squad_index)
    {
        s_bbsquad const * squad = &squads[squad_index];
        if (squad->unit_count > 0 && (active_bsp_mask & (1 << squad->bsp_index)) != 0 && _squad_visibility[squad_index])
        {
            render_one_squad_for_xenon(squad, &_squad_lightmap_samples[squad_index]);
        }
    }

    c_imposter_renderer::render_object_imposters_end();
    return true;
}

bool c_bbsquad_renderer::frame_advance(void)
{
    // Retail tracks completion separately and returns true even when rendering is disabled.
    bool result = false;
    if (!g_render_debug_big_battle_squads)
    {
        goto exit_frame_advance;
    }

    assert_tag_debug_untracked_jul_11_2011(396, _has_squad_buffers_been_initialized);

    _writable_squad_buffer_index = (_writable_squad_buffer_index + 1) % k_swap_squad_unit_buffer_count;
    assert_tag_debug_untracked_jul_11_2011(409, VALID_INDEX(_writable_squad_buffer_index, k_swap_squad_unit_buffer_count));

    s_bbsquad_render_buffer * buffer = &_squad_buffers[_writable_squad_buffer_index];
    s_bbsquad const * squads = NULL;
    s_bbsquad_unit const * squad_units = NULL;

    c_bbsquad_manager::get_squad_data(&squads, buffer->squad_count, &squad_units, buffer->unit_count);
    assert_tag_debug_untracked_jul_11_2011(421, squads && squad_units);

    if (buffer->squad_count > 0)
    {
        buffer->valid = true;
        assert_tag_debug_untracked_jul_11_2011(426, squad_units);

        memcpy(buffer->squads, squads, buffer->squad_count * sizeof(s_bbsquad));

        c_rasterizer_vertex_buffer * squad_vb = &buffer->vertex_buffer;
        s_bbsquad_vertex * vertices = static_cast<s_bbsquad_vertex *>(squad_vb->write_lock());
        if (vertices != NULL)
        {
            for (long unit_index = 0; unit_index < buffer->unit_count; ++unit_index)
            {
                s_bbsquad_vertex * vertex = &vertices[unit_index];
                s_bbsquad_unit const * unit = &squad_units[unit_index];

                vertex->velocity[0] = real_to_half(unit->velocity.i);
                vertex->velocity[1] = real_to_half(unit->velocity.j);
                vertex->velocity[2] = real_to_half(unit->velocity.k);
                vertex->velocity[3] = real_to_half(0.0f);

                vertex->position.x = unit->position.x;
                vertex->position.y = unit->position.y;
                vertex->position.z = unit->position.z;
                vertex->animation_phase = unit->animation_phase;

                vertex->forward[0] = real_to_half(unit->forward.i);
                vertex->forward[1] = real_to_half(unit->forward.j);
                vertex->forward[2] = real_to_half(unit->forward.k);
                vertex->forward[3] = real_to_half(0.0f);

                vertex->up[0] = real_to_half(unit->up.i);
                vertex->up[1] = real_to_half(unit->up.j);
                vertex->up[2] = real_to_half(unit->up.k);
                vertex->up[3] = real_to_half(0.0f);
            }
        }
        else
        {
            generate_event(_event_error, "fail to lock vertex buffer of big battle squads!");
        }

        squad_vb->unlock();

        for (long squad_index = 0; squad_index < buffer->squad_count; ++squad_index)
        {
            s_bbsquad const * squad = &squads[squad_index];
            if (squad->unit_count > 0)
            {
                bool fully_contained;
                bool visible = c_visibility_collection::sphere_visible_no_portals(
                    &squad->bounding_sphere_center,
                    squad->bounding_sphere_radius,
                    &fully_contained);
                _squad_visibility[squad_index] = visible;
                if (visible)
                {
                    s_geometry_sample sample;
                    lights_sky_lighting_at_point_new(&squad->bounding_sphere_center, &sample, NULL);
                    _squad_lightmap_samples[squad_index] = sample.lightmap_sample;
                }
            }
        }
    }

    result = true;
exit_frame_advance:
    return true;
}

bool c_bbsquad_renderer::render(long render_mode)
{
    bool success = false;
    if (!g_render_debug_big_battle_squads)
    {
        goto exit_render;
    }

    long readable_squad_buffer_index = (_writable_squad_buffer_index + (k_swap_squad_unit_buffer_count - 1)) % k_swap_squad_unit_buffer_count;
    assert_tag_debug_untracked_jul_11_2011(511, VALID_INDEX(readable_squad_buffer_index, k_swap_squad_unit_buffer_count));

    s_bbsquad_render_buffer const * buffer = &_squad_buffers[readable_squad_buffer_index];
    if (buffer->valid && buffer->squad_count > 0)
    {
        success = render_for_xenon(render_mode, buffer->squad_count, buffer->squads, &buffer->vertex_buffer);
    }

exit_render:
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
