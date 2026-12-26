/* ---------- headers */

#include "omaha\render\render_fur.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_states.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_fur.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_render_fur::render_object(
    s_visible_object_render_visibility const * visibility_object,
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count, s_default_enum_string_resolver> entry_point_flags,
    e_pass pass,
    unsigned long part_ignore_flags)
{
    s_render_fur_parts parts;

    switch (pass)
    {
    case _pass_albedo:
    {
        e_stencil_mode previous_stencil_mode;
        unsigned char previous_stencil_value;
        previous_stencil_mode = c_rasterizer_states::g_current_stencil_mode;
        previous_stencil_value = c_rasterizer_states::g_current_stencil_value;
        c_rasterizer_states::set_stencil_mode(_stencil_mode_fur_mask);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        parts.setup(_pass_z_only, _specialized_render_fur_mask);
        parts.iterate_all_parts(visibility_object, part_ignore_flags);

        c_rasterizer_states::set_stencil_mode(_stencil_mode_fur_apply);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        parts.setup(pass, _specialized_render_fur_base);
        parts.iterate_all_parts(visibility_object, part_ignore_flags);

        c_rasterizer_states::set_stencil_mode_with_value(
            VALID_INDEX(previous_stencil_mode, k_stencil_mode_count) ? previous_stencil_mode : _stencil_mode_invalid,
            previous_stencil_value);
        break;
    }
    case _pass_static_lighting:
    case _pass_first_person_lights:
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_fur);
        parts.setup(pass, _specialized_render_fur_base);
        parts.iterate_all_parts(visibility_object, part_ignore_flags);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        break;
    case _pass_z_only:
        parts.setup(_pass_z_only, _specialized_render_fur_mask);
        parts.iterate_all_parts(visibility_object, part_ignore_flags);
        break;
    default:
        break;
    }
}

void s_render_fur_parts::setup(e_pass pass, e_specialized_render specialized_render)
{
    m_pass = pass;
    m_specialized_render = specialized_render;
}

bool s_render_fur_parts::handle_object_mesh(s_mesh const * mesh) const
{
    return TEST_BIT(mesh->flags, _mesh_flag_has_fur_bit) != 0;
}

void s_render_fur_parts::handle_object_part(s_part const * part) const
{
    if (part->specialized_render == m_specialized_render)
    {
        assert_tag_debug_untracked_jul_11_2011(48, VALID_INDEX(part->render_method_index, m_render_model->materials.count) && (m_materials[part->render_method_index].render_method.index != NONE));
        c_object_renderer::setup_shared_state_for_mesh_part(
            m_visibility_object,
            m_render_geometry,
            m_mesh,
            m_region_index,
            false,
            false);
        {
            static long _unique_profile_definition_render_object_mesh_part = profiler_add_new_definition("render_object_mesh_part", 5, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 53);
            c_profile_instance profile_instance(_unique_profile_definition_render_object_mesh_part);
            if (g_profiler_collection_enabled)
            {
                profile_instance.begin();
            }
            render_mesh_part(
                m_render_geometry,
                m_mesh,
                m_part,
                m_pass,
                0,
                &m_materials[part->render_method_index].render_method,
                _lightmap_availability_default,
                _lighting_policy_modifier_default,
                false,
                false,
                NONE);
        }
        c_object_renderer::setup_shared_state_after_mesh_part(m_render_geometry, m_mesh);
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
