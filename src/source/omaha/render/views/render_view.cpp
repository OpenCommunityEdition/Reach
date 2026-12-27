/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\render_view.cpp"

#include "omaha\render\views\render_view.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\location.h"
#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
// Live object_types.h/objects.h currently hit C2620 (c_object_identifier(void) added mid-session inside object_datum union)
#include "omaha\physics\collision_features.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"

#include <math.h>

/* ---------- constants */

enum e_render_target_type
{
    _render_target_type_texture_camera = 1,
};

#define PIXHasVarArgs(szString, ...) ("" #__VA_ARGS__[0] != 0)
#define PIXBeginNamedEvent(Color, pFormat, ...) \
    (PIXHasVarArgs(pFormat, __VA_ARGS__) ? \
        (PIXBeginNamedEvent_Copy_VarArgs(Color, pFormat, __VA_ARGS__), 0) : \
        (PIXBeginNamedEvent_Copy_NoVarArgs(Color, pFormat), 0))

/* ---------- definitions */

/* ---------- prototypes */

extern void * object_get_and_verify_type(long object_index, unsigned long type_mask);

extern "C" void PIXBeginNamedEvent_Copy_VarArgs(unsigned long color, char const * name, ...);
extern "C" void PIXBeginNamedEvent_Copy_NoVarArgs(unsigned long color, char const * name);
extern "C" void PIXEndNamedEvent(void);

extern void render_debug_begin(void);
extern void render_debug_structure_draw(void);
extern void render_debug_clients(e_output_user_index output_user_index);
extern void render_debug_end(bool render_to_screen);

extern void terminal_draw(short_rectangle2d * screen_bounds, short_rectangle2d * safe_bounds);
extern void status_line_draw(void);
extern void cinematic_status_draw(void);
extern void render_debug_campaign_metagame(void);
extern void main_time_frame_rate_display(void);
extern void render_debug_scripting(void);
extern void render_debug_cluster_blend_info(void);
extern void profile_render(short_rectangle2d const * screen_bounds, short_rectangle2d const * safe_bounds);
extern void render_synchronization_stats(void);
extern void profiler_render_display(void);
extern void animation_debug_render_post(void);
extern void player_control_debug_render(void);
extern void weapons_debug_render(void);
extern void render_debug_debug_menu(void);
extern void player_latency_test_render_debug(void);
extern void game_time_render_debug(void);
extern void overlapped_render(void);
extern void controllers_render(void);
extern void font_cache_debug_render(void);
extern void megalogamengine_render_debug_profiling_info(void);

extern bool frame_texture_get_source(e_render_target_type render_target_type, s_frame_texture_camera * texture_camera, c_player_view const * view);

/* ---------- globals */

bool render_debug_pix_events = false;

/* ---------- inline helpers owned by this TU */

template<typename t_type>
inline t_type int_max(t_type const & a, t_type const & b)
{
    return a > b ? a : b;
}

template<typename t_type, typename t_max>
inline t_type int_ceiling(t_type const & value, t_max const & max_value)
{
    return int_min(value, static_cast<t_type>(max_value));
}

template<>
inline long int_pin<long, int, long>(long const & value, int const & min_value, long const & max_value)
{
    return int_ceiling(int_floor(value, static_cast<long>(min_value)), static_cast<long>(max_value));
}

inline s_cluster_reference * cluster_reference_invalidate(s_cluster_reference * cluster_reference)
{
    cluster_reference->packed_value = NONE;
    return cluster_reference;
}

inline s_cluster_reference invalid_cluster_reference_get(void)
{
    s_cluster_reference result;
    return *cluster_reference_invalidate(&result);
}

inline bool cluster_reference_valid(s_cluster_reference cluster_reference)
{
    return cluster_reference.bsp_index != NONE;
}

inline e_output_user_index first_output_user(void)
{
    return _output_user_0;
}

inline e_output_user_index next_output_user(e_output_user_index output_user)
{
    e_output_user_index result = k_output_user_none;
    if (output_user + 1 >= 0 && output_user + 1 < k_number_of_output_users)
    {
        result = static_cast<e_output_user_index>(output_user + 1);
    }
    return result;
}

inline vector3d * vector_from_points3d(real_point3d const * a, real_point3d const * b, vector3d * result)
{
    result->i = b->x - a->x;
    result->j = b->y - a->y;
    result->k = b->z - a->z;
    return result;
}

inline float distance_squared3d(real_point3d const * a, real_point3d const * b)
{
    vector3d vector;
    return magnitude_squared3d(vector_from_points3d(a, b, &vector));
}

inline bool valid_real_vector3d_axes2(vector3d const * forward, vector3d const * up)
{
    return valid_real_normal3d(forward) && valid_real_normal3d(up) && valid_realcmp(dot_product3d(forward, up), 0.0f);
}

/* ---------- public code */

render_camera const * c_view_stack::get_render_camera(void) const
{
    return &m_render_camera;
}

render_camera const * c_view_stack::get_rasterizer_camera(void) const
{
    return &m_rasterizer_camera;
}

c_world_view::c_world_view(void)
{
    m_using_stored_cluster = false;
    *reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1]) = invalid_cluster_reference_get();
}

void c_world_view::get_starting_cluster(c_view_stack * view, s_cluster_reference * cluster_reference)
{
    *cluster_reference = scenario_cluster_reference_from_point(&view->get_render_camera()->position);
    if (cluster_reference_valid(*cluster_reference))
    {
        m_using_stored_cluster = false;
        *reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1]) = *cluster_reference;
    }
    else
    {
        m_using_stored_cluster = true;
        cluster_reference->bsp_index = static_cast<char>(
            (reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1])->bsp_index != NONE && (global_structure_bsp_active_mask_get() & (1UL << reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1])->bsp_index)))
            ? static_cast<long>(reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1])->bsp_index)
            : global_structure_bsp_first_active_index_get());

        cluster_reference->cluster_index = static_cast<unsigned char>(int_pin<long, int, long>(
            reinterpret_cast<s_cluster_reference *>(&m_stored_cluster[1])->cluster_index,
            0,
            global_structure_bsp_get(cluster_reference->bsp_index)->clusters.count - 1));
    }
}

void render_debug_window_render(e_output_user_index output_user_index)
{
    static long profile_index = profiler_add_new_definition("render_debug_window", 5, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 110);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_debug], "window_debug");
    }

    rasterizer_profile_start_element_timer(_rasterizer_profile_element_debug);
    c_rasterizer_states::restore_last_viewport();
    c_surface::set_depth_stencil(static_cast<e_surface>(15));

    c_view_stack * view = c_view_stack::bottom();
    if (view != 0)
    {
        vassert_tag_debug_untracked_jul_11_2011(128, valid_real_point3d(&view->get_rasterizer_camera()->position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&view->get_rasterizer_camera()->position", view->get_rasterizer_camera()->position.x, view->get_rasterizer_camera()->position.y, view->get_rasterizer_camera()->position.z));
        vassert_tag_debug_untracked_jul_11_2011(129, valid_real_vector3d_axes2(&view->get_rasterizer_camera()->forward, &view->get_rasterizer_camera()->up), c_string_builder("%s, %s: assert_valid_real_vector3d_axes2(%f, %f, %f / %f, %f, %f)", "&view->get_rasterizer_camera()->forward", "&view->get_rasterizer_camera()->up", view->get_rasterizer_camera()->forward.i, view->get_rasterizer_camera()->forward.j, view->get_rasterizer_camera()->forward.k, view->get_rasterizer_camera()->up.i, view->get_rasterizer_camera()->up.j, view->get_rasterizer_camera()->up.k));

        render_debug_begin();
        render_debug_structure_draw();
        render_debug_clients(output_user_index);
        render_debug_end(false);
    }

    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_debug);
    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void render_debug_frame_render(void)
{
    static long profile_index = profiler_add_new_definition("render_debug_frame", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 149);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_debug], "frame_debug");
    }

    rasterizer_profile_start_element_timer(_rasterizer_profile_element_debug);

    short_rectangle2d screen_pixel_bounds;
    short_rectangle2d safe_frame_pixel_bounds;
    c_rasterizer::get_fullscreen_render_pixel_bounds(&screen_pixel_bounds);
    c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&safe_frame_pixel_bounds);

    render_debug_begin();
    terminal_draw(&screen_pixel_bounds, &safe_frame_pixel_bounds);
    status_line_draw();
    cinematic_status_draw();
    render_debug_campaign_metagame();
    main_time_frame_rate_display();
    render_debug_scripting();
    render_debug_cluster_blend_info();
    profile_render(&screen_pixel_bounds, &safe_frame_pixel_bounds);
    render_synchronization_stats();
    profiler_render_display();
    animation_debug_render_post();
    player_control_debug_render();
    weapons_debug_render();
    render_debug_debug_menu();
    player_latency_test_render_debug();
    game_time_render_debug();
    overlapped_render();
    controllers_render();
    font_cache_debug_render();
    megalogamengine_render_debug_profiling_info();
    render_debug_end(true);

    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_debug);
    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

float rasterizer_camera_get_fov_scale(void)
{
    c_view_stack * view = c_view_stack::bottom();
    render_camera const * camera = view->get_rasterizer_camera();
    float fov_scale = camera->field_of_view_scale;
    fov_scale *= static_cast<float>(
        c_rasterizer::render_globals.k_render_resolution_x / (camera->window_pixel_bounds.x1 - camera->window_pixel_bounds.x0) +
        c_rasterizer::render_globals.k_render_resolution_y / (camera->window_pixel_bounds.y1 - camera->window_pixel_bounds.y0)) / 2.0f;

    if (camera->enlarge_view)
    {
        fov_scale *= (camera->enlarge_size_x + camera->enlarge_size_y) / 2.0f;
    }

    return fov_scale > k_valid_real_epsilon ? fov_scale : k_valid_real_epsilon;
}

float rasterizer_camera_get_fov_pixel_linear_scale(void)
{
    c_view_stack * view = c_view_stack::bottom();
    render_camera const * camera = view->get_rasterizer_camera();
    float half_field_of_view = camera->vertical_field_of_view / 2.0f;
    float fov_scale = (tan(half_field_of_view) * static_cast<float>(
        c_rasterizer::render_globals.k_render_resolution_x / (camera->window_pixel_bounds.x1 - camera->window_pixel_bounds.x0) +
        c_rasterizer::render_globals.k_render_resolution_y / (camera->window_pixel_bounds.y1 - camera->window_pixel_bounds.y0))) / 2.0f;

    if (camera->enlarge_view)
    {
        fov_scale *= (camera->enlarge_size_x + camera->enlarge_size_y) / 2.0f;
    }

    return fov_scale > k_valid_real_epsilon ? fov_scale : k_valid_real_epsilon;
}

bool object_within_visibility_distance_of_any_camera(long object_index, float min_view_distance, float max_view_distance, float * estimated_visibility_scale)
{
    assert_tag_debug_untracked_jul_11_2011(242, restricted_region_locked_for_current_thread(k_game_state_render_region));
    assert_tag_debug_untracked_jul_11_2011(243, min_view_distance <= max_view_distance);

    bool visible = false;
    s_render_visibility_object_datum const * object = static_cast<s_render_visibility_object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));

    min_view_distance += object->object.object_bounding_radius;
    max_view_distance += object->object.object_bounding_radius;

    float min_view_distance_squared = min_view_distance * min_view_distance;
    float max_view_distance_squared = max_view_distance * max_view_distance;
    float distance_to_target_squared = k_real_max;

    for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
    {
        if (player_mapping_output_user_is_active(user_index))
        {
            s_observer_result const * observer = observer_get_camera(user_index);
            float fov_scale_squared = observer->field_of_view_scale;
            float test_distance_squared = distance_squared3d(&observer->position, &object->object.position) * fov_scale_squared;

            if (test_distance_squared < distance_to_target_squared)
            {
                distance_to_target_squared = test_distance_squared;
            }
        }
    }

    s_frame_texture_camera texture_camera;
    if (frame_texture_get_source(_render_target_type_texture_camera, &texture_camera, 0))
    {
        float texture_camera_distance = distance_squared3d(&texture_camera.position, &object->object.position);
        distance_to_target_squared = distance_to_target_squared > texture_camera_distance ? texture_camera_distance : distance_to_target_squared;
    }

    visible = distance_to_target_squared <= max_view_distance_squared;
    if (estimated_visibility_scale != 0)
    {
        *estimated_visibility_scale = visible ? 1.0f : 0.0f;
        if (distance_to_target_squared >= min_view_distance_squared)
        {
            float distance_above_min = distance_to_target_squared - min_view_distance_squared;
            float visibility_scale_delta = max_view_distance_squared - min_view_distance_squared;
            if (visibility_scale_delta > k_real_epsilon)
            {
                *estimated_visibility_scale = distance_above_min / visibility_scale_delta;
                *estimated_visibility_scale =
                    ((1.0f - *estimated_visibility_scale) > 0.0f ? (1.0f - *estimated_visibility_scale) : 0.0f) < 1.0f
                    ? ((1.0f - *estimated_visibility_scale) > 0.0f ? (1.0f - *estimated_visibility_scale) : 0.0f)
                    : 1.0f;
            }
        }
    }

    return visible;
}
