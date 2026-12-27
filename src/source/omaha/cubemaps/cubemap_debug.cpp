/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cubemaps\\cubemap_debug.cpp"

#include "omaha\cubemaps\cubemap_debug.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\objects\objects.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_objects_static_lighting.h"
#include "omaha\scenario\scenario_cubemap_definitions.h"

/* ---------- constants */

/* ---------- definitions */

bool c_cubemap_debug::g_render = false; // "?g_render@c_cubemap_debug@@2_NA"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_cubemap_debug::render(void)
{
    mangled_ppc("?render@c_cubemap_debug@@SAXXZ");

    if (c_cubemap_debug::g_render)
    {
        render_user_cubemap_samples(_output_user_0);
    }
};

void c_cubemap_debug::render_user_cubemap_samples(e_output_user_index user_index)
{
    mangled_ppc("?render_user_cubemap_samples@c_cubemap_debug@@SAXW4e_output_user_index@@@Z");

    if (c_cubemap_debug::g_render && user_index != k_output_user_none)
    {
        long user_object_index = player_mapping_get_unit_by_output_user(user_index);
        c_cubemap_debug::render_object_cubemap_samples(user_object_index);
    }
};

void c_cubemap_debug::render_object_cubemap_samples(long object_index)
{
    mangled_ppc("?render_object_cubemap_samples@c_cubemap_debug@@SAXJ@Z");

    render_lighting const * lighting;
    if (!c_cubemap_debug::g_render || object_index == NONE)
    {
        goto done;
    }

    lighting = object_get_cached_render_lighting(object_index);
    if (!lighting)
    {
        goto done;
    }

    c_dynamic_cubemap_sample::s_sample const * current = &lighting->cubemap_state.m_current;
    c_dynamic_cubemap_sample::s_sample const * last = &lighting->cubemap_state.m_previous;

    s_structure_cluster_cubemap_info * current_cubemap = structure_cluster_try_and_get_cubemap_info(
        current->cluster_reference,
        current->cluster_cubemap_index);
    s_structure_cluster_cubemap_info * last_cubemap = structure_cluster_try_and_get_cubemap_info(
        last->cluster_reference,
        last->cluster_cubemap_index);

    s_cubemap_reference_point * current_ref_position = current_cubemap
        ? current_cubemap->get_reference(current->reference_index)
        : NULL;
    s_cubemap_reference_point * last_ref_position = last_cubemap
        ? last_cubemap->get_reference(last->reference_index)
        : NULL;

    argb_color color;
    color.red = 1.0f;
    color.green = 1.0f;
    color.blue = 0.2f;
    color.alpha = 1.0f;

    if (current_cubemap)
    {
        assert_tag_debug_untracked_jul_11_2011(77, current_ref_position);

        render_debug_sphere(false, &current_ref_position->reference_point, 0.5f, &color);
        char text_buffer[256];
        csnzprintf(
            text_buffer,
            sizeof(text_buffer),
            "%d_ref%d : bsp%d_%d : weight %0.2f",
            current_cubemap->scenario_cubemap_index,
            current_ref_position->point_index - 1,
            current->cluster_reference.bsp_index,
            current->cluster_cubemap_index,
            lighting->cubemap_state.m_blend);
        render_debug_string_at_point(&current_ref_position->reference_point, text_buffer, &color);
    }

    if (last_cubemap)
    {
        assert_tag_debug_untracked_jul_11_2011(92, last_ref_position);

        color.green = 0.0f;
        render_debug_sphere(false, &last_ref_position->reference_point, 0.5f, &color);
        char text_buffer[256];
        csnzprintf(
            text_buffer,
            sizeof(text_buffer),
            "%d_ref%d : bsp%d_%d : weight %0.2f",
            last_cubemap->scenario_cubemap_index,
            last_ref_position->point_index - 1,
            last->cluster_reference.bsp_index,
            last->cluster_cubemap_index,
            1.0f - lighting->cubemap_state.m_blend);
        render_debug_string_at_point(&last_ref_position->reference_point, text_buffer, &color);
    }

    object_datum * object = static_cast<object_datum *>(object_get(object_index));
    if (object)
    {
        color.green = lighting->cubemap_state.m_blend;
        if (current_cubemap && color.green > 0.0f)
        {
            render_debug_line(false, &current_ref_position->reference_point, &object->object.position, &color);
        }
        if (last_cubemap && color.green < 1.0f)
        {
            render_debug_line(false, &object->object.position, &last_ref_position->reference_point, &color);
        }
    }

done:
    return;
};

/* ---------- private code */

/* ---------- reverse engineering */
