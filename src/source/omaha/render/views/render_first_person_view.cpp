/* ---------- headers */

#include "omaha\render\views\render_first_person_view.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_mapping.h"
#include "omaha\items\equipment_types.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\render_visibility.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\render_first_person_view.cpp"

/* ---------- constants */

static float const k_magic_halo3_shipped_ratio = 0.6908f;
static float const k_widescreen_aspect_threshold = 1.8f;
static float const k_widescreen_split_screen_fov_scale = 0.7f;
static float const k_widescreen_full_screen_fov_scale = 0.73f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float c_first_person_view::m_fov_scale = 0.88f;
bool g_enable_first_person_squish = true;
static float g_first_person_squish_z_near_scale = 3.2f;
static float g_first_person_squish_z_far_scale = 1.0f;

c_view_stack g_first_person_view_stack_element;
c_first_person_view c_first_person_view::g_first_person_view;

/* ---------- public code */

c_view_stack * c_first_person_view::get_stack_element(void)
{
    return &g_first_person_view_stack_element;
}

void c_first_person_view::set_camera_squish_ratio(float squish_ratio)
{
    m_camera_squish_ratio = squish_ratio;
}

void c_first_person_view::override_projection(bool apply_squish)
{
    render_camera * rasterizer_camera = g_first_person_view_stack_element.get_rasterizer_camera_modifiable();
#line 61
    assert_tag_debug_untracked_jul_11_2011(61, m_default_rasterizer_camera);
#line 62
    assert_tag_debug_untracked_jul_11_2011(62, rasterizer_camera);

    *rasterizer_camera = *m_default_rasterizer_camera;

#line 66
    assert_tag_debug_untracked_jul_11_2011(66, k_magic_halo3_shipped_ratio>k_real_epsilon);

    m_fov_scale = k_magic_halo3_shipped_ratio / (rasterizer_camera->field_of_view_scale > k_real_epsilon
        ? rasterizer_camera->field_of_view_scale
        : k_real_epsilon);

    float window_height;
    {
        float window_width = static_cast<float>(rasterizer_camera->window_pixel_bounds.x1 - rasterizer_camera->window_pixel_bounds.x0);
        window_height = static_cast<float>(rasterizer_camera->window_pixel_bounds.y1 - rasterizer_camera->window_pixel_bounds.y0);
        if (window_height > k_real_epsilon)
        {
            float aspect_ratio = window_width / window_height;
            if (aspect_ratio > k_widescreen_aspect_threshold)
            {
                if (rasterizer_camera->window_pixel_bounds.y0 > 0)
                {
                    rasterizer_camera->vertical_field_of_view *= k_widescreen_split_screen_fov_scale;
                }
                else
                {
                    rasterizer_camera->vertical_field_of_view *= k_widescreen_full_screen_fov_scale;
                }
            }
            else
            {
                rasterizer_camera->vertical_field_of_view *= m_fov_scale;
            }
        }
        else
        {
            rasterizer_camera->vertical_field_of_view *= m_fov_scale;
        }
    }

    if (g_enable_first_person_squish && apply_squish)
    {
        rasterizer_camera->z_far *= g_first_person_squish_z_far_scale;
        rasterizer_camera->z_near *= 1.0f + g_first_person_squish_z_near_scale * m_camera_squish_ratio;
    }

    render_projection * current_projection = c_view_stack::top()->get_render_projection_modifiable();
    real_rectangle2d frustum_bounds;
    render_camera_build_viewport_frustum_bounds(rasterizer_camera, &frustum_bounds);
    render_camera_build_projection(rasterizer_camera, &frustum_bounds, current_projection, 0.0f);
    c_blur::shift_projection_matrix_for_antialiasing(current_projection);
    render_set_camera_into_vertex_constants(rasterizer_camera, c_view_stack::top()->get_render_projection());
}

void c_first_person_view::compute_visibility(e_output_user_index user_index, bool include_first_person_attachments)
{
    if (user_index >= _output_user_0 && user_index < k_number_of_output_users &&
        director_get_perspective(user_index) == _director_perspective_first_person)
    {
        long unit_index = player_mapping_get_unit_by_output_user(user_index);
        if (unit_index != NONE)
        {
            render_visibility_add_first_person_object_to_items(user_index, unit_index, include_first_person_attachments);

            long equipment_index = unit_get_current_equipment(unit_index);
            if (equipment_index != NONE)
            {
                s_object_data * equipment = static_cast<s_object_data *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
                if (equipment_definition_has_type(equipment->definition_index, _equipment_type_daddy))
                {
                    if (equipment->first_child_object_index != NONE)
                    {
                        render_visibility_add_object_to_items(equipment->first_child_object_index, true, 0.0f);
                    }
                }
            }
        }
    }
}

void c_first_person_view::render_setup(void)
{
}

void c_first_person_view::render_single_pass(e_output_user_index user_index)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
    bool previous_use_white_texture = c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame;
    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = true;

    if (g_enable_first_person_squish)
    {
        entry_points.set(_object_entry_point_flag_bit_2, true);
        entry_points.set(_object_entry_point_flag_bit_3, true);
        c_object_renderer::render_single_pass_lighting(entry_points);
    }

    override_projection(false);

    entry_points.clear();
    entry_points.set(_object_entry_point_flag_bit_2, true);
    entry_points.set(_object_entry_point_flag_bit_4, true);
    c_object_renderer::render_single_pass_lighting(entry_points);

    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = previous_use_white_texture;
}

void c_first_person_view::render_static_lighting(e_output_user_index user_index)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
    bool previous_use_white_texture = c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame;
    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = true;

    if (g_enable_first_person_squish)
    {
        entry_points.set(_object_entry_point_flag_bit_2, true);
        entry_points.set(_object_entry_point_flag_bit_3, true);
        c_object_renderer::render_static_lighting(entry_points);
    }

    override_projection(false);

    entry_points.clear();
    entry_points.set(_object_entry_point_flag_bit_2, true);
    entry_points.set(_object_entry_point_flag_bit_4, true);
    c_object_renderer::render_static_lighting(entry_points);

    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = previous_use_white_texture;
}

void c_first_person_view::render_albedo(e_output_user_index user_index)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;

    if (g_enable_first_person_squish)
    {
        entry_points.set(_object_entry_point_flag_bit_2, true);
        entry_points.set(_object_entry_point_flag_bit_3, true);
        entry_points.set(_object_entry_point_flag_bit_5, true);
        c_object_renderer::render_albedo(entry_points);
    }

    override_projection(false);

    entry_points.clear();
    entry_points.set(_object_entry_point_flag_bit_2, true);
    entry_points.set(_object_entry_point_flag_bit_4, true);
    entry_points.set(_object_entry_point_flag_bit_5, true);
    c_object_renderer::render_albedo(entry_points);
}

void c_first_person_view::render_z_prepass(e_output_user_index user_index)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;

    if (g_enable_first_person_squish)
    {
        entry_points.set(_object_entry_point_flag_bit_2, true);
        entry_points.set(_object_entry_point_flag_bit_3, true);
        c_object_renderer::render_z_prepass(entry_points);
    }

    override_projection(false);

    entry_points.clear();
    entry_points.set(_object_entry_point_flag_bit_2, true);
    entry_points.set(_object_entry_point_flag_bit_4, true);
    c_object_renderer::render_z_prepass(entry_points);
}

void c_first_person_view::render_lights(e_output_user_index user_index)
{
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;

    if (g_enable_first_person_squish)
    {
        entry_points.set(_object_entry_point_flag_bit_2, true);
        entry_points.set(_object_entry_point_flag_bit_3, true);
        c_object_renderer::render_lights(_pass_first_person_lights, entry_points);
    }

    override_projection(false);

    entry_points.clear();
    entry_points.set(_object_entry_point_flag_bit_2, true);
    entry_points.set(_object_entry_point_flag_bit_4, true);
    c_object_renderer::render_lights(_pass_first_person_lights, entry_points);
}

c_first_person_view::c_first_person_view(void) :
    c_world_view()
{
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
