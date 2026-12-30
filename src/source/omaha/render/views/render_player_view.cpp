/* ---------- headers */

#include "omaha\weather\weather_control.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <xtl.h>
#include <pix.h>
#include <string.h>
#include <math.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\big_battle_squad\render_bbsquad.h"
#include "omaha\cseries\location.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\players.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_dynamic_render_targets.h"
#include "omaha\rasterizer\rasterizer_performance_throttles.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\render\camera_fx_settings.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_flags.h"
#include "omaha\render\render_lightmap_shadows.h"
#include "omaha\render\render_lights.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\render_patchy_fog.h"
#include "omaha\render\render_rain_occlusion.h"
#include "omaha\render\render_rain_sheets.h"
#include "omaha\render\render_ssao.h"
#include "omaha\render\render_structure.h"
#include "omaha\render\render_transparents.h"
#include "omaha\render\render_visibility.h"
#include "omaha\render\render_water.h"
#include "omaha\render\screen_postprocess_xenon.h"
#include "omaha\render\views\render_first_person_view.h"
#include "omaha\render\views\render_texture_camera_view.h"
#include "omaha\render\views\render_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\render\views\split_screen_config.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\sky_atm\atmosphere.h"
#include "omaha\sky_atm\atmosphere_control.h"

#include "graphicslib\camera_space_cubemaps.h"
#include "graphicslib\render_low_res_transparency.h"
#include "omaha\main\main.h"
#include "omaha\main\main_render.h"
#include "omaha\camera\observer.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\effects\decals.h"
#include "omaha\models\render_models.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_surface_tiling.h"
#include "omaha\render\depth_of_field.h"
#include "omaha\render\render_blurs.h"
#include "omaha\render\render_game_state.h"
#include "omaha\render\render_tessellation.h"
#include "omaha\render\imposters\render_imposter.h"
#include "omaha\render\views\render_2d_screen_view.h"
#include "omaha\weather\render_wet.h"
#include "omaha\game\game_globals.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\effects\cheap_particle_system.h"
#include "omaha\effects\screen_effect.h"
#include "omaha\render\render_shield.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\render_player_view.cpp"

/* ---------- constants */

/* ---------- definitions */

enum e_effect_pass;
enum e_render_method_extern;
enum e_lens_flare_occlusion_rendering_types;
enum e_transparent_sort_layer;


/* ---------- prototypes */

enum e_occlusion_query_types;
struct scenario;
struct structure_bsp;
struct s_game_globals;
struct scenario_camera_fx_palette_entry;
extern scenario * global_scenario_get(void);
extern structure_bsp const * global_structure_bsp_get(scenario const * scenario_ptr, long bsp_index);
extern s_game_globals * scenario_get_game_globals(void);
extern void screenshot_override_exposure(float * exposure, float * illum_render_scale);
extern float screenshot_get_frame_update_time_delta(void);
extern e_output_user_index first_output_user(void);
extern long rasterizer_occlusion_submit(e_occlusion_query_types type, long query_index, long user_index, long a4, long window_index, void (*callback)(long));
extern bool rasterizer_occlusions_get_result(e_occlusion_query_types type, long user_index, long a3, long window_index, long * out_result_a, long * out_result_b);
extern void update_rain_particles(s_rain_parameters * rain_parameters, s_rain_occlusion_parameter * occlusion_params, float elapsed_time);
extern void render_splash_ripples(s_rain_parameters * rain_parameters, s_rain_occlusion_parameter * occlusion_params, float elapsed_time);
extern bool chud_contain_turbulence;

extern bool game_in_progress(void);
extern bool user_interface_should_render_at_origin(void);
extern void render_view_compute_all_bounds(long player_window_index, long player_window_count, render_camera * camera);
extern void render_camera_build(render_camera * camera, s_observer_result const * observer_result);
extern bool render_camera_build_viewport_frustum_bounds(render_camera const * camera, real_rectangle2d * bounds);
extern void render_camera_build_projection(render_camera const * camera, real_rectangle2d const * frustum_bounds, render_projection * projection, float z_near_override);
extern long player_mapping_get_unit_by_output_user(e_output_user_index output_user_index);
enum e_object_type;
extern e_object_type object_get_type(long object_index);
extern float game_time_get_safe_in_seconds(void);
extern short object_get_markers_by_string_id(long object_index, long marker_name, object_marker * markers, short max_count);
extern e_controller_index controller_index_from_output_user_index(e_output_user_index output_user_index);
extern s_render_game_state::s_player_window * get_render_player_window_game_state(long player_window_index);
extern float rasterizer_get_most_recent_delta(void);
extern bool screenshot_allow_motion_blur(void);
extern float distance3d(real_point3d const * a, real_point3d const * b);
extern real_point3d const * global_origin3d;
extern vector3d const * global_down3d;
extern vector3d const * global_forward3d;
extern bool debug_render_player_freeze;
extern long render_debug_toggle_default_lightmaps_texaccum;
extern long const k_unit_marker_name_aim;
extern long const k_unit_marker_name_head;
extern long const k_unit_marker_name_body;

extern bool debug_render_freeze;
extern s_cinematic_clip_global const * const cinematic_get_clip_planes(long * out_count);
extern long game_time_get(void);
extern plane3d * matrix4x3_transform_plane(real_matrix4x3 const * matrix, plane3d const * plane, plane3d * out_plane);
extern real_point3d * point_from_line3d(real_point3d const * origin, vector3d const * direction, float distance, real_point3d * out_point);
extern void render_debug_line(bool a1, real_point3d const * p0, real_point3d const * p1, union argb_color const * color);
extern vector3d * cross_product3d(vector3d const * a, vector3d const * b, vector3d * out);
extern float normalize3d(vector3d * v);
extern union argb_color const * global_real_argb_color_table;

extern bool render_texture_camera_is_active(void);
extern bool render_texture_camera_bink_is_active(void);
extern bool render_texture_camera_dynamic_lights_active(void);
extern bool frame_texture_get_source(e_render_target_type target_type, s_frame_texture_camera * out_camera, c_player_view const * player_view);
extern void interface_get_current_display_settings(short_rectangle2d * a1, short_rectangle2d * a2, short_rectangle2d * a3, short_rectangle2d * a4);
extern void render_set_camera_into_vertex_constants(render_camera const * camera, render_projection const * projection);
extern void bink_display_frame(short_rectangle2d const * bounds);

extern void get_cinematic_bounds_screen_space(short_rectangle2d * out_bounds, short_rectangle2d * out_a2, short_rectangle2d * out_a3);
extern void render_set_projection_into_global_shader_constants(s_rasterizer_projection * projection, bool a2);
extern void effects_submit_cheap_attachments(e_output_user_index output_user_index);
extern long rasterizer_occlusions_retrieve(long player_window_index, unsigned long flags, bool a3);
extern void lens_flares_render(e_output_user_index output_user_index);
extern void lens_flares_submit_occlusions(e_output_user_index output_user_index, e_lens_flare_occlusion_rendering_types type);
extern void render_rain_particles(s_rain_parameters * rain_parameters, s_rain_occlusion_parameter * occlusion_params, float elapsed_time);
extern bool game_is_ui_shell(void);
extern bool user_interface_should_render_fancy(void);
extern void effects_render(e_output_user_index output_user_index, e_effect_pass pass);
extern void render_method_submit_extern_texture_static(e_render_method_extern extern_texture);
extern bool screenshot_allow_postprocess(void);
extern bool screenshot_allow_ui_render(void);
extern void cinematic_clear_letterbox_bars(bool a1);
extern void render_report_render_debug(e_output_user_index output_user_index, bool a2);
extern s_cluster_reference invalid_cluster_reference_get(void);
extern float real_max(float a, float b);
extern void chud_apply_distortion(e_output_user_index output_user_index, long width, long height);
extern void interface_get_current_window_settings(short_rectangle2d * a1, short_rectangle2d * a2, short_rectangle2d * a3, short_rectangle2d * a4);
extern void chud_draw_screen(e_output_user_index output_user_index);
extern void chud_draw_screen_saved_film(e_output_user_index output_user_index);
extern void user_interface_render(e_controller_index controller_index, e_output_user_index output_user_index, e_window_index window_index, short_rectangle2d const * bounds, long surface, bool is_screenshot);
extern void game_engine_render_fade_to_black(e_output_user_index output_user_index);
extern void game_engine_render_window_watermarks(e_output_user_index output_user_index);
extern void player_training_render_screen(e_output_user_index output_user_index);
extern void overhead_map_render(e_output_user_index output_user_index);
extern void render_screen_shaders(s_screen_effect_shader_sample_result * result, long a2, e_surface a3, e_surface a4, real_rectangle2d const * bounds);

extern __declspec(thread) s_game_tick_time_samples * g_main_render_timing_data;
extern __declspec(thread) s_scripted_exposure * scripted_exposure_game_globals;
extern __declspec(thread) s_rasterizer_game_states * g_rasterizer_game_states;

extern float pow(float x, float y);

extern bool render_lightmap_shadows_enabled;
extern bool render_rain_enabled;
extern bool render_first_person_enabled;
extern bool render_dynamic_lights_enabled;
extern bool render_decals_enabled;
extern bool render_objects_enabled;
extern bool render_rain_occluder_as_normal_object;
extern bool render_debug_enable_imposter_alpha_blend;
extern bool g_force_single_pass_rendering;

extern bool valid_real_point3d(real_point3d const * point);
extern bool valid_real_vector3d_axes2(vector3d const * forward, vector3d const * up);
extern void submit_albedo_and_normal_buffers(void);
extern void render_method_dynamic_cubemap_invalidate(void);
extern short player_control_get_zoom_level(e_output_user_index output_user_index);
extern bool game_is_playback(void);
extern bool game_is_campaign_or_survival(void);
extern c_director * director_get(e_output_user_index output_user_index);
extern long abs(long value);

extern void render_rain_sheet_callback(void const * user_data, long a2, short a3, short a4);
extern void render_patchy_fog_callback(void const * user_data, long a2, short a3, short a4);
extern bool rasterizer_ui_progress_draw(void);
extern bool is_not_in_debug_depth_rendering_mode(void);
extern void generate_single_pass_hi_stencil(void);
extern bool game_engine_suppress_render_scene(e_output_user_index user_index);
extern void render_method_clear_externs(void);
extern void invalidate_all_conditional_indices(void);
extern void rain_sample_and_update(real_point3d const * position, c_player_view const * view, long window_index, s_rain_parameters * parameters);
extern bool screenshot_allow_screen_effects(void);
extern void screen_effect_set_hud_alpha_scale(float scale);
extern void chud_draw_turbulence(e_output_user_index user_index);
extern void rasterizer_stipple_initialize(void);
extern void main_render_work_stop_watch_pause(void);
extern void main_render_work_stop_watch_resume(void);
extern void game_engine_render(e_output_user_index user_index);
extern void chud_draw_screen_LDR(e_output_user_index user_index);
extern void render_debug_window_render(e_output_user_index user_index);

/* ---------- globals */

float render_debug_depth_render_scale_r = 9.0f;
float render_debug_depth_render_scale_g = 10.0f;
float render_debug_depth_render_scale_b = 9.0f;
float render_debug_depth_render_alpha = 1.0f;
bool g_cinematic_restrict_scissor_rect = true;
bool g_own_shader_constants = true;
s_rain_occlusion_parameter occlusion_settings = { 0.0f, 0.0f, 0.0f, 180.0f, 20.0f, 512, 0 };
float g_particle_hack_near_fade_scale = 1.0f;
long g_distortion_occlusion_query = NONE;
static float g_blur_alpha_scale = 300.0f;
static float g_blur_amount_min = 0.35f;
static float g_blur_amount_offset = -0.5f;
static float g_blur_reserved = 0.0f;
static float g_blur_half = 0.5f;

unsigned long c_player_view::last_static_instance_bsp_mask = 0;
s_scenario_instance_bit_vector c_player_view::scenario_instance_bit_vector;
s_rain_parameters c_player_view::g_current_view_rain_parameters;
c_view_stack g_player_view_stack_element;
c_view_stack c_player_view::g_player_view_stack_element;
plane3d g_cinematic_clip_plane_paramters[32];
long render_debug_depth_render = 0;
bool g_transparent_rendering_in_progress = false;
bool viva_la_underground_movement = false;
bool render_debug_cinematic_clip = false;
long g_render_debug_save_surface = 0;
bool g_render_debug_copy_shadow_mask = false;
c_player_view * c_player_view::x_current_player_view = NULL;
c_camera_fx_settings::s_real_exposure_parameter const * g_exposure_params = NULL;
c_player_view c_player_view::x_global_player_views[4];
s_atmosphere_parameters c_player_view::g_current_view_atmosphere_parameters;

/* ---------- public code */

c_view_stack * c_player_view::get_view_stack_element(void)
{
    return &g_player_view_stack_element;
}

void c_player_view::render_setup(void)
{
    c_player_view * current_view = get_current();
    c_view_stack * stack_element = get_view_stack_element();
    short_rectangle2d bounds = stack_element->get_rasterizer_camera()->window_pixel_bounds;
    if (cinematic_in_progress() && g_cinematic_restrict_scissor_rect)
    {
        short_rectangle2d top_bounds;
        short_rectangle2d bottom_bounds;
        get_cinematic_bounds_screen_space(&bounds, &top_bounds, &bottom_bounds);
    }
    c_rasterizer::begin(stack_element->get_rasterizer_camera()->window_pixel_bounds, bounds);
    render_set_projection_into_global_shader_constants(&current_view->m_rasterizer_projection, true);
}

void c_player_view::update_first_person_camera_squish_ratio(float squish_ratio)
{
    m_first_person_camera_squish_ratio = squish_ratio;
}

void c_player_view::setup_camera(
    long player_window_index,
    long player_window_count,
    long player_window_arrangement,
    e_output_user_index output_user_index,
    s_observer_result const * observer_result,
    bool freeze_camera)
{
    s_observer_result const * observer = observer_result;
    render_camera * rasterizer_camera = g_player_view_stack_element.get_rasterizer_camera_modifiable();
    static long const profile_index = profiler_add_new_definition("setup_camera", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 258);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    vassert_tag_debug_untracked_jul_11_2011(260, output_user_index >= 0 && output_user_index < 4, "VALID_INDEX(output_user_index, k_number_of_output_users)");
    s_observer_result override_observer;
    if (game_in_progress() && game_is_ui_shell() && user_interface_should_render_at_origin())
    {
        override_observer = *observer_result;
        override_observer.position = *global_origin3d;
        override_observer.forward = *global_down3d;
        override_observer.up = *global_forward3d;
        observer = &override_observer;
    }
    render_view_compute_all_bounds(player_window_index, player_window_count, rasterizer_camera);
    rasterizer_camera->window_final_location.x = rasterizer_camera->window_pixel_bounds.x0;
    rasterizer_camera->window_final_location.y = rasterizer_camera->window_pixel_bounds.y0;
    rasterizer_camera->window_pixel_bounds.x1 -= rasterizer_camera->window_pixel_bounds.x0;
    rasterizer_camera->window_pixel_bounds.y1 -= rasterizer_camera->window_pixel_bounds.y0;
    rasterizer_camera->window_title_safe_pixel_bounds.x1 -= rasterizer_camera->window_pixel_bounds.x0;
    rasterizer_camera->window_title_safe_pixel_bounds.x0 -= rasterizer_camera->window_pixel_bounds.x0;
    rasterizer_camera->window_title_safe_pixel_bounds.y1 -= rasterizer_camera->window_pixel_bounds.y0;
    rasterizer_camera->window_title_safe_pixel_bounds.y0 -= rasterizer_camera->window_pixel_bounds.y0;
    rasterizer_camera->window_pixel_bounds.x0 = 0;
    rasterizer_camera->window_pixel_bounds.y0 = 0;
    m_splitscreen_res = c_splitscreen_config::get_view_bounds(player_window_index, player_window_count, c_rasterizer::get_is_widescreen())->splitscreen_res;
    m_splitscreen_resolve_surface = static_cast<e_surface>(0);
    switch (player_window_count)
    {
    case 2:
        if (m_splitscreen_res == 3)
        {
            m_splitscreen_resolve_surface = static_cast<e_surface>(69 + player_window_index);
        }
        else
        {
            m_splitscreen_resolve_surface = static_cast<e_surface>(67 + player_window_index);
        }
        break;
    case 3:
        if (player_window_index == 0)
        {
            if (m_splitscreen_res == 3)
            {
                m_splitscreen_resolve_surface = static_cast<e_surface>(69);
            }
            else
            {
                m_splitscreen_resolve_surface = static_cast<e_surface>(67);
            }
        }
        else
        {
            m_splitscreen_resolve_surface = static_cast<e_surface>(71 + player_window_index);
        }
        break;
    case 4:
        m_splitscreen_resolve_surface = static_cast<e_surface>(71 + player_window_index);
        break;
    default:
        break;
    }
    render_camera_build(rasterizer_camera, observer);
    if (observer != NULL)
    {
        *reinterpret_cast<s_observer_depth_of_field *>(reinterpret_cast<unsigned char *>(this) + 0x10) = *reinterpret_cast<s_observer_depth_of_field const *>(&observer->depth_of_field_flags);
    }
    else
    {
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(this) + 0x10) = 0;
    }
    real_rectangle2d frustum_bounds;
    render_camera_build_viewport_frustum_bounds(rasterizer_camera, &frustum_bounds);
    render_camera_build_projection(rasterizer_camera, &frustum_bounds, g_player_view_stack_element.get_rasterizer_projection_modifiable(), 0.0f);
    bool override_render_camera = false;
    if (debug_render_player_freeze)
    {
        long unit_index = player_mapping_get_unit_by_output_user(output_user_index);
        if (unit_index != NONE && ((1 << object_get_type(unit_index)) & 0x1003) != 0 && game_time_get_safe_in_seconds() > 1.0f)
        {
            long marker_names[3];
            marker_names[0] = k_unit_marker_name_aim;
            marker_names[1] = k_unit_marker_name_head;
            marker_names[2] = k_unit_marker_name_body;
            object_marker marker;
            unsigned long i = 0;
            while (i < 3 && object_get_markers_by_string_id(unit_index, marker_names[i], &marker, 1) == 0)
            {
                ++i;
            }
            if (i != 3)
            {
                override_observer = *observer_result;
                override_observer.forward = marker.matrix.forward;
                override_observer.up = marker.matrix.up;
                override_observer.position = marker.matrix.position;
                render_camera_build(g_player_view_stack_element.get_render_camera_modifiable(), &override_observer);
                render_camera_build_viewport_frustum_bounds(g_player_view_stack_element.get_render_camera_modifiable(), &frustum_bounds);
                render_camera_build_projection(g_player_view_stack_element.get_render_camera_modifiable(), &frustum_bounds, g_player_view_stack_element.get_render_projection_modifiable(), 0.0f);
                override_render_camera = true;
            }
        }
    }
    if ((!debug_render_player_freeze || !override_render_camera) && !freeze_camera)
    {
        *g_player_view_stack_element.get_render_camera_modifiable() = *rasterizer_camera;
        *g_player_view_stack_element.get_render_projection_modifiable() = *g_player_view_stack_element.get_rasterizer_projection();
    }
    m_player_window_index = player_window_index;
    m_player_window_count = player_window_count;
    m_player_window_arrangement = player_window_arrangement;
    m_output_user_index = output_user_index;
    m_window_index = static_cast<e_window_index>(controller_index_from_output_user_index(output_user_index));
    m_window_game_state = reinterpret_cast<s_window_game_state *>(get_render_player_window_game_state(player_window_index));
    m_restore_bounds.x0 = static_cast<float>(rasterizer_camera->window_final_location.x) / static_cast<float>(rasterizer_camera->render_pixel_bounds.x1);
    m_restore_bounds.x1 = static_cast<float>(rasterizer_camera->window_final_location.x + rasterizer_camera->window_pixel_bounds.x1) / static_cast<float>(rasterizer_camera->render_pixel_bounds.x1);
    m_restore_bounds.y0 = static_cast<float>(rasterizer_camera->window_final_location.y) / static_cast<float>(rasterizer_camera->render_pixel_bounds.y1);
    m_restore_bounds.y1 = static_cast<float>(rasterizer_camera->window_final_location.y + rasterizer_camera->window_pixel_bounds.y1) / static_cast<float>(rasterizer_camera->render_pixel_bounds.y1);
    {
        render_camera const * camera = g_player_view_stack_element.get_rasterizer_camera();
        c_player_render_camera_iterator view_iterator;
        long viewport_count = view_iterator.get_window_count();
        float frame_delta = rasterizer_get_most_recent_delta();
        float frames_per_second = 60.0f / (frame_delta > 1.0f ? frame_delta : 1.0f);
        bool disable_motion_blur = (!cinematic_in_progress() || g_rasterizer_game_states->unknown_06) && screenshot_allow_motion_blur() && frames_per_second >= c_blur::g_motion_blur_fps_threshold ? 0 : 1;
        bool suppress_antialiasing = render_debug_toggle_default_lightmaps_texaccum == 0 && frames_per_second >= c_blur::g_antialias_fps_threshold ? 0 : 1;
        reinterpret_cast<c_blur *>(m_blur_storage)->setup_for_camera(camera, viewport_count, suppress_antialiasing, disable_motion_blur);
    }
    m_previous_rasterizer_projection = m_rasterizer_projection;
    m_rasterizer_projection.build(
        &g_player_view_stack_element.get_rasterizer_projection()->world_to_view,
        g_player_view_stack_element.get_rasterizer_projection()->projection_matrix,
        &g_player_view_stack_element.get_rasterizer_camera()->render_pixel_bounds,
        &m_projection_offset);
    if (!m_previous_rasterizer_projection.m_valid)
    {
        m_previous_rasterizer_projection = m_rasterizer_projection;
    }
    m_camera_move_distance = distance3d(m_previous_rasterizer_projection.get_camera_position(), m_rasterizer_projection.get_camera_position());
    {
        float const camera_cut_distance = 5.0f;
        m_camera_cut = m_camera_move_distance > camera_cut_distance;
    }
}

void c_player_view::frame_advance(void)
{
    g_render_time.update(g_main_render_timing_data->delta_time);
    c_water_renderer::frame_advance(g_main_render_timing_data->delta_time);
    c_bbsquad_renderer::frame_advance();
    s_performance_throttles * throttles = c_performance_throttles::get_current_performance_throttles();
    if (!static_cast<long>((throttles->flags & (1 << 3)) != 0))
    {
        c_patchy_fog::frame_advance_all(g_main_render_timing_data->delta_time);
    }
    c_rain_sheets::frame_advance_all(g_main_render_timing_data->delta_time);
    c_rain_light_volume::frame_advance_all(g_main_render_timing_data->delta_time);
    c_performance_throttles::update_single_pass_rendering_only(g_force_single_pass_rendering);
    c_lighting_interface::clear_cache_per_frame();
}

void c_player_view::compute_visibility(void)
{
    s_cluster_reference starting_cluster = invalid_cluster_reference_get();
    static long const profile_index = profiler_add_new_definition("player_view_visibility", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 468);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    static unsigned short const mtp_index = profiler_get_index("view", "visib", static_cast<e_mt_color>(0));
    c_mtp_profiler_context profile_instance(mtp_index);
    float visibility_scale = (screenshot_in_progress() ? 0.0f : 1.0f) / real_max(g_player_view_stack_element.get_render_projection()->inverse_scale, 0.0001f);
    reinterpret_cast<c_world_view *>(this)->get_starting_cluster(&g_player_view_stack_element, &starting_cluster);
    render_visibility_camera_collection_compute(
        g_player_view_stack_element.get_render_camera(),
        starting_cluster,
        g_player_view_stack_element.get_render_projection(),
        m_output_user_index,
        m_player_window_index,
        false,
        &g_player_view_stack_element.get_render_camera()->position,
        visibility_scale);
    render_visibility_add_current_visible_clusters_to_frame_visible_clusters();
}

void generate_single_pass_hi_stencil(void)
{
    static unsigned short const mtp_index = profiler_get_index("player", "hiS", static_cast<e_mt_color>(8));
    c_mtp_profiler_context mtp_context(mtp_index);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "generate_single_pass_hi_stencil");
    c_surface::set_all(static_cast<e_surface>(8), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0));
    c_rasterizer_states::set_stencil_mode(static_cast<e_stencil_mode>(27));
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_screen_postprocess::paint_depth_only(118, static_cast<e_surface>(8), NULL);
    c_rasterizer::flush_hi_z_stencil(true);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render(void)
{
    s_performance_throttles * throttles = c_performance_throttles::get_current_performance_throttles();
    s_screen_effect_settings settings;
    s_screen_effect_shader_sample_result shader_result;
    settings.set_defaults();
    shader_result.set_defaults();
    c_structure_renderer::reset_per_view();
    static long const render_index = profiler_add_new_definition("player_view_render", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 530);
    c_profile_instance _unique_profile_instance_player_view_render(render_index);
    if (g_profiler_collection_enabled)
    {
        _unique_profile_instance_player_view_render.begin();
    }
    static unsigned short const mtp_render_index = profiler_get_index("view", "render", static_cast<e_mt_color>(2));
    c_mtp_profiler_context profile_instance(mtp_render_index);
    c_surface::set_current_splitscreen_res(m_splitscreen_res);
    if (!rasterizer_ui_progress_draw() && !game_engine_suppress_render_scene(m_output_user_index))
    {
        static long const initialize_index = profiler_add_new_definition("player_view_render_initialize", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 539);
        c_profile_instance _unique_profile_instance_player_view_render_initialize(initialize_index);
        if (g_profiler_collection_enabled)
        {
            _unique_profile_instance_player_view_render_initialize.begin();
        }
        render_method_clear_externs();
        invalidate_all_conditional_indices();
        s_cheap_particle_system::clear_and_initialize_active_emitter_list(&g_player_view_stack_element.get_render_camera()->position);
        compute_atmosphere_values_from_camera();
        s_observer_result const * camera_result = observer_get_camera(m_output_user_index);
        g_particle_hack_near_fade_scale = 1.0f / (camera_result->field_of_view_scale > 0.0001f ? camera_result->field_of_view_scale : 0.0001f);
        rain_sample_and_update(m_rasterizer_projection.get_camera_position(), this, m_player_window_index, &g_current_view_rain_parameters);
        if (screenshot_allow_screen_effects())
        {
            screen_effect_sample(get_player_view_output_user_index(), &g_player_view_stack_element.get_rasterizer_camera()->position,
                &g_player_view_stack_element.get_rasterizer_camera()->forward, &settings, &shader_result);
        }
        screen_effect_set_hud_alpha_scale(1.0f - ((settings.hud_fade > 0.0f ? settings.hud_fade : 0.0f) < 1.0f
            ? (settings.hud_fade > 0.0f ? settings.hud_fade : 0.0f) : 1.0f));
        setup_camera_fx_parameters(settings.exposure_boost - settings.exposure_deboost, settings.vision_mode > 0.9f ? true : false);
        setup_dynamic_light_list(get_player_view_output_user_index(), m_player_window_index);
        submit_attachments();
        c_water_renderer::setup_for_frame(m_player_window_index, &m_rasterizer_projection, &m_previous_rasterizer_projection);
        if (!(throttles->flags & (1 << 6)))
        {
            chud_draw_turbulence(get_player_view_output_user_index());
        }
        if (settings.tron > 0.0f)
        {
            render_debug_depth_render = -2;
            render_debug_depth_render_alpha = settings.tron;
        }
        else
        {
            render_debug_depth_render = 0;
            render_debug_depth_render_alpha = 1.0f;
        }
        setup_cinematic_clip_planes();
        submit_atmospheric_fog_constants(0);
        c_rasterizer_states::setup_targets_simple();
        c_surface_tiling::begin_tiling();
        c_decal_system::submit_all();
        c_rasterizer_states::end_high_quality_blend();
        _unique_profile_instance_player_view_render_initialize.end();

        static long const setup_prepass_index = profiler_add_new_definition("player_view_render_setup_prepass", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 622);
        c_profile_instance _unique_profile_instance_player_view_render_setup_prepass(setup_prepass_index);
        if (g_profiler_collection_enabled)
        {
            _unique_profile_instance_player_view_render_setup_prepass.begin();
        }
        c_rasterizer_states::setup_and_clear_initial_targets(false, reinterpret_cast<c_blur *>(m_blur_storage)->get_default_alpha_clear_value());
        bool is_free_camera = game_is_playback() && game_is_campaign_or_survival() && director_get(m_output_user_index)->get_type() == 1 && director_get(m_output_user_index)->get_camera()->get_type() == 2;
        if (is_free_camera)
        {
            c_rasterizer::clear(1, 0x707070, 1.0f, 0);
        }
        rasterizer_stipple_initialize();
        if (g_own_shader_constants)
        {
            c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
            c_render_globals::set_skinning_constants_owned(true);
        }
        c_first_person_view * first_person_view = c_first_person_view::get();
        first_person_view->set_camera_squish_ratio(m_first_person_camera_squish_ratio);
        render_first_person_pass(static_cast<e_pass>(11));
        render_z_prepass();
        _unique_profile_instance_player_view_render_setup_prepass.end();

        static long const single_pass_index = profiler_add_new_definition("player_view_render_single_pass", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 662);
        c_profile_instance _unique_profile_instance_player_view_render_single_pass(single_pass_index);
        if (g_profiler_collection_enabled)
        {
            _unique_profile_instance_player_view_render_single_pass.begin();
        }
        c_camera_space_cubemaps::udpate_cubemaps(m_player_window_index);
        render_first_person_single_pass();
        render_single_pass_lighting();
        _unique_profile_instance_player_view_render_single_pass.end();

        static long const albedo_index = profiler_add_new_definition("player_view_render_albedo", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 672);
        c_profile_instance _unique_profile_instance_player_view_render_albedo(albedo_index);
        if (g_profiler_collection_enabled)
        {
            _unique_profile_instance_player_view_render_albedo.begin();
        }
        bool rendered_albedo = false;
        bool render_scene = render_albedo(rendered_albedo);
        if (!screenshot_in_progress() && c_tron_effect::get_z_camera_active())
        {
            c_tron_effect::process_z_camera();
        }
        _unique_profile_instance_player_view_render_albedo.end();

        if (render_scene)
        {
            static unsigned short const mtp_occlusion_lighting_index = profiler_get_index("render", "occlusion_lighting", static_cast<e_mt_color>(2));
            c_mtp_profiler_context mtp_occlusion_lighting(mtp_occlusion_lighting_index);
            static long const occlusion_index = profiler_add_new_definition("player_view_render_occlusion", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 690);
            c_profile_instance _unique_profile_instance_player_view_render_occlusion(occlusion_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_occlusion.begin();
            }
            {
                static unsigned short const mtp_occ_index = profiler_get_index("player", "occ", static_cast<e_mt_color>(0));
                c_mtp_profiler_context mtp_occ(mtp_occ_index);
                submit_occlusion_tests(false, true);
            }
            _unique_profile_instance_player_view_render_occlusion.end();

            static long const sync_stall_index = profiler_add_new_definition("player_view_render_sync_stall", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 698);
            c_profile_instance _unique_profile_instance_player_view_render_sync_stall(sync_stall_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_sync_stall.begin();
            }
            main_render_work_stop_watch_pause();
            if (m_stall_cpu_to_wait_for_gpu)
            {
                static unsigned short const mtp_wait_gpu_index = profiler_get_index("render", "wait_gpu", static_cast<e_mt_color>(24));
                c_mtp_profiler_context mtp_wait_gpu(mtp_wait_gpu_index);
                c_cpu_gpu_synchronizer::wait_for_gpu_to_catch_up();
                m_stall_cpu_to_wait_for_gpu = false;
            }
            main_render_work_stop_watch_resume();
            _unique_profile_instance_player_view_render_sync_stall.end();

            static long const shadows_index = profiler_add_new_definition("player_view_render_shadows", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 709);
            c_profile_instance _unique_profile_instance_player_view_render_shadows(shadows_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_shadows.begin();
            }
            generate_single_pass_hi_stencil();
            render_scene = render_fullscreen_shadow_buffer(rendered_albedo);
            rasterizer_stipple_initialize();
            apply_lightmap_shadows_to_single_pass(rendered_albedo);
            c_lighting_interface::clear_cached_states();
            render_method_dynamic_cubemap_invalidate();
            _unique_profile_instance_player_view_render_shadows.end();

            static long const static_lighting_index = profiler_add_new_definition("player_view_render_static_lighting", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 723);
            c_profile_instance _unique_profile_instance_player_view_render_static_lighting(static_lighting_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_static_lighting.begin();
            }
            {
                static unsigned short const mtp_fps_stat_index = profiler_get_index("player", "fps_stat", static_cast<e_mt_color>(2));
                c_mtp_profiler_context mtp_fps_stat(mtp_fps_stat_index);
                render_first_person_static_lighting(false);
            }
            {
                static unsigned short const mtp_stat_light_index = profiler_get_index("player", "stat_light", static_cast<e_mt_color>(18));
                c_mtp_profiler_context mtp_stat_light(mtp_stat_light_index);
                render_static_lighting();
            }
            _unique_profile_instance_player_view_render_static_lighting.end();

            static long const lights_index = profiler_add_new_definition("player_view_render_lights", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 734);
            c_profile_instance _unique_profile_instance_player_view_render_lights(lights_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_lights.begin();
            }
            render_screen_shaders(&shader_result, 2, static_cast<e_surface>(26), static_cast<e_surface>(26), NULL);
            {
                static unsigned short const mtp_lights_index = profiler_get_index("player", "lights", static_cast<e_mt_color>(4));
                c_mtp_profiler_context mtp_lights(mtp_lights_index);
                c_lights_view::get()->render(get_player_view_output_user_index(), m_player_window_index,
                    c_render_surfaces_interface::get_render_surface(c_surface::get_surface_accum_LDR(true))->get_d3d_surface(),
                    c_render_surfaces_interface::get_render_surface(static_cast<e_surface>(8))->get_d3d_surface(),
                    NULL, NULL, NULL, false);
            }
            _unique_profile_instance_player_view_render_lights.end();
        }
        if (render_scene)
        {
            static long const water_fog_rain_index = profiler_add_new_definition("player_view_render_water_fog_rain", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 752);
            c_profile_instance _unique_profile_instance_player_view_render_water_fog_rain(water_fog_rain_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_water_fog_rain.begin();
            }
            static unsigned short const mtp_FX_index = profiler_get_index("render", "FX", static_cast<e_mt_color>(18));
            c_mtp_profiler_context fx_context(mtp_FX_index);
            c_water_renderer::animate_water_ripples();
            {
                static unsigned short const mtp_part_index = profiler_get_index("player", "part", static_cast<e_mt_color>(0));
                c_mtp_profiler_context mtp_part(mtp_part_index);
                s_cheap_particle_system::update(screenshot_get_frame_update_time_delta());
            }
            {
                static unsigned short const mtp_shld_index = profiler_get_index("player", "shld", static_cast<e_mt_color>(2));
                c_mtp_profiler_context mtp_shld(mtp_shld_index);
                c_render_shield::update_cached_objects(screenshot_get_frame_update_time_delta());
            }
            c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
            {
                static unsigned short const mtp_wtr_index = profiler_get_index("player", "wtr", static_cast<e_mt_color>(4));
                c_mtp_profiler_context mtp_wtr(mtp_wtr_index);
                c_water_renderer::render_water();
            }
            {
                static unsigned short const mtp_fog_index = profiler_get_index("player", "fog", static_cast<e_mt_color>(10));
                c_mtp_profiler_context mtp_fog(mtp_fog_index);
                render_screen_space_fogs();
                if (!static_cast<long>((throttles->flags & (1 << 3)) != 0))
                {
                    queue_patchy_fog();
                }
            }
            queue_rain_sheet();
            _unique_profile_instance_player_view_render_water_fog_rain.end();

            static long const transparents_rain_index = profiler_add_new_definition("player_view_render_transparents_rain", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 792);
            c_profile_instance _unique_profile_instance_player_view_render_transparents_rain(transparents_rain_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_transparents_rain.begin();
            }
            {
                static unsigned short const mtp_trns_index = profiler_get_index("player", "trns", static_cast<e_mt_color>(12));
                c_mtp_profiler_context mtp_trns(mtp_trns_index);
                render_transparents();
            }
            s_cheap_particle_system::render(g_main_render_timing_data->delta_time);
            render_rain();
            _unique_profile_instance_player_view_render_transparents_rain.end();

            static long const game_distortion_index = profiler_add_new_definition("player_view_render_game_distortion", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 809);
            c_profile_instance _unique_profile_instance_player_view_render_game_distortion(game_distortion_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_game_distortion.begin();
            }
            game_engine_render(get_player_view_output_user_index());
            distortion_generate();
            apply_distortions(&settings.motion_suck_direction);
            _unique_profile_instance_player_view_render_game_distortion.end();

            static long const fp_lens_flares_index = profiler_add_new_definition("player_view_render_fp_lens_flares", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 819);
            c_profile_instance _unique_profile_instance_player_view_render_fp_lens_flares(fp_lens_flares_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_fp_lens_flares.begin();
            }
            render_first_person_static_lighting(true);
            render_lens_flares();
            submit_occlusion_tests(true, false);
            _unique_profile_instance_player_view_render_fp_lens_flares.end();

            render_set_projection_into_global_shader_constants(&m_rasterizer_projection, true);
            static long const postprocess_index = profiler_add_new_definition("player_view_render_postprocess", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 832);
            c_profile_instance _unique_profile_instance_player_view_render_postprocess(postprocess_index);
            if (g_profiler_collection_enabled)
            {
                _unique_profile_instance_player_view_render_postprocess.begin();
            }
            postprocess_window(settings);
            if (screenshot_allow_postprocess())
            {
                chud_draw_screen_LDR(get_player_view_output_user_index());
            }
            _unique_profile_instance_player_view_render_postprocess.end();
        }
        reinterpret_cast<c_blur *>(m_blur_storage)->end_view(g_player_view_stack_element.get_rasterizer_projection_modifiable(),
            g_player_view_stack_element.get_rasterizer_camera());
        render_set_projection_into_global_shader_constants(&m_rasterizer_projection, false);
    }

    render_2d_game_elements(settings, shader_result);
    if ((g_render_debug_save_surface & 0x10) != 0)
    {
        c_debug_output_path debug_path;
        c_surface::resolve(static_cast<e_surface>(1), 0);
        c_surface::debug_save_surface_as_format(static_cast<e_surface>(1), 0x18280136, debug_path.get_path("surface_display.dds"));
        g_render_debug_save_surface &= ~0x10;
    }
    if (screenshot_allow_ui_render())
    {
        render_debug_window_render(get_player_view_output_user_index());
    }
    if (m_player_window_count > 1)
    {
        vassert_tag_debug_untracked_jul_11_2011(878, m_splitscreen_resolve_surface != 0, "m_camera_user_data.m_splitscreen_resolve_surface!=_surface_none");
        c_surface::resolve(m_splitscreen_resolve_surface, 0, NULL, 0, 0);
        c_surface::set(0, m_splitscreen_resolve_surface);
    }
    c_rasterizer::end();
    _unique_profile_instance_player_view_render.end();
}

void c_surface::set_current_splitscreen_res(e_splitscreen_res res)
{
    g_current_splitscreen_res = res;
}

bool rasterizer_ui_progress_draw(void)
{
    return false;
}

void c_player_view::compute_atmosphere_values_from_camera(void)
{
    s_cluster_reference cluster;
    {
        reinterpret_cast<c_world_view *>(this)->get_starting_cluster(&g_player_view_stack_element, &cluster);
    }
    render_camera const * camera = g_player_view_stack_element.get_rasterizer_camera();
    c_atmosphere_fog_interface::sample_atmosphere(cluster, &camera->position, &g_current_view_atmosphere_parameters);
    c_atmosphere_fog_interface::set_default_atmosphere(&g_current_view_atmosphere_parameters);
}

void c_player_view::submit_attachments(void)
{
    c_object_renderer::render_attachments(m_output_user_index);
    c_lights_view::get();
    c_lights_view::submit_attachments(m_output_user_index);
    effects_submit_cheap_attachments(m_output_user_index);
}

float c_camera_fx_values::get_render_exposure(void)
{
    if (c_screen_postprocess::x_settings != NULL)
    {
        float exposure = scripted_exposure_game_globals->render_apply_scripted_exposure(reinterpret_cast<float const *>(m_storage)[3]);
        return (pow(2.0f, (exposure + c_camera_fx_values::g_exposure_stops) + reinterpret_cast<float const *>(m_storage)[0x108 / 4]) * *reinterpret_cast<float const *>(c_screen_postprocess::x_settings->m_data + 0x2C)) / 1.0f;
    }
    else
    {
        return 0.67f;
    }
}

void c_player_view::setup_camera_fx_parameters(float elapsed_time, bool allow_vision_mode)
{
    c_camera_fx_settings const * scenario_settings = NULL;
    scenario * scenario_data = global_scenario_get();
    if (scenario_data != NULL && scenario_data->camera_fx_settings.index != NONE)
    {
        scenario_settings = static_cast<c_camera_fx_settings const *>(tag_get(scenario_data->camera_fx_settings.group_tag, scenario_data->camera_fx_settings.index));
    }
    c_camera_fx_settings const * vision_settings = NULL;
    if (allow_vision_mode)
    {
        s_vision_mode_definition const * vision_mode = s_vision_mode_definition::get_active();
        if (vision_mode != NULL && vision_mode->m_camera_fx.index != NONE)
        {
            vision_settings = static_cast<c_camera_fx_settings const *>(tag_get(vision_mode->m_camera_fx.group_tag, vision_mode->m_camera_fx.index));
        }
    }
    s_cluster_reference starting_cluster_reference;
    reinterpret_cast<c_world_view *>(this)->get_starting_cluster(&g_player_view_stack_element, &starting_cluster_reference);
    structure_bsp const * bsp = global_structure_bsp_get(scenario_data, starting_cluster_reference.bsp_index);
    structure_cluster const * view_cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(
        &bsp->clusters, starting_cluster_reference.cluster_index, sizeof(structure_cluster)));
    scenario_camera_fx_palette_entry const * cluster_fx = NULL;
    if (reinterpret_cast<char const &>(view_cluster->camera_fx_index) != NONE)
    {
        cluster_fx = static_cast<scenario_camera_fx_palette_entry const *>(tag_block_get_element_with_size(
            &scenario_data->camera_fx_palette, view_cluster->camera_fx_index, 0x30));
    }
    c_camera_fx_settings const * global_settings = NULL;
    if (scenario_get_game_globals() != NULL && scenario_get_game_globals()->default_camera_fx_settings.index != NONE)
    {
        global_settings = static_cast<c_camera_fx_settings const *>(tag_get(scenario_get_game_globals()->default_camera_fx_settings.group_tag, scenario_get_game_globals()->default_camera_fx_settings.index));
    }
    if (!screenshot_in_progress())
    {
        g_exposure_params = m_window_game_state->m_camera_fx_values.update(
            reinterpret_cast<c_camera_fx_settings const *>(m_window_game_state),
            vision_settings,
            cluster_fx,
            scenario_settings,
            global_settings,
            elapsed_time);
    }
    c_lights_view::get()->set_light_intensity_scale(m_window_game_state->m_camera_fx_values.get_illum_render_scale());
    m_render_exposure = m_window_game_state->m_camera_fx_values.get_render_exposure();
    m_illum_render_scale = m_window_game_state->m_camera_fx_values.get_illum_render_scale();
    screenshot_override_exposure(&m_render_exposure, &m_illum_render_scale);
}

void c_player_view::distortion_generate(void)
{
    static long const profile_index = profiler_add_new_definition("distortions", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1481);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_distortions], "distortion_generate");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_distortions);
    if (chud_contain_turbulence)
    {
        c_render_globals::set_distortion_active(true);
        c_render_globals::set_distortion_visible(true);
    }
    if (c_render_globals::get_distortion_active() && c_screen_postprocess::x_settings->m_data[0] != 0)
    {
        c_visible_items::push_marker();
        {
            c_profile_render_section_scope submit_scope("submit", _rasterizer_profile_element_effects);
            render_effects(static_cast<e_effect_pass>(2));
        }
        if (c_render_globals::get_distortion_visible())
        {
            bool full_res;
            long screen_count;
            c_profile_render_section_scope effects_scope("generate", _rasterizer_profile_element_effects);
            long occlusion_query;
            short_rectangle2d const * window_bounds = &g_player_view_stack_element.get_rasterizer_camera()->window_pixel_bounds;
            short_rectangle2d half_bounds;
            half_bounds.y0 = static_cast<short>(window_bounds->y0 / 2);
            half_bounds.x0 = static_cast<short>(window_bounds->x0 / 2);
            half_bounds.y1 = static_cast<short>(window_bounds->y1 / 2);
            half_bounds.x1 = static_cast<short>(window_bounds->x1 / 2);
            short_rectangle2d const * dst_bounds = &half_bounds;
            render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(3));
            c_player_render_camera_iterator camera_iterator;
            long num_pixels;
            screen_count = camera_iterator.get_window_count();
            full_res = !c_surface_tiling::get_is_tiling_enabled() && screen_count == 1;
            c_rasterizer_states::setup_targets_distortion(dst_bounds, full_res);
            c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_off);
            c_rasterizer_states::begin_high_quality_blend();
            occlusion_query = 6;
            rasterizer_occlusion_submit(static_cast<e_occlusion_query_types>(1), occlusion_query, first_output_user(), 0, m_player_window_index, generate_distortions_callback);
            rasterizer_occlusions_get_result(static_cast<e_occlusion_query_types>(1), first_output_user(), 0, m_player_window_index, &num_pixels, &g_distortion_occlusion_query);
            if (g_distortion_occlusion_query != NONE)
            {
                c_rasterizer::get_device()->BeginConditionalRendering(g_distortion_occlusion_query);
            }
            c_surface::resolve(static_cast<e_surface>(58), 0, NULL, dst_bounds->x0, dst_bounds->y0);
            if (g_distortion_occlusion_query != NONE)
            {
                c_rasterizer::get_device()->EndConditionalRendering();
            }
        }
        c_visible_items::pop_marker();
    }
    c_render_globals::set_distortion_history(
        (c_render_globals::get_distortion_visible() || c_water_renderer::get_water_visible() || c_water_renderer::get_underwater()) ? true : false);
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_distortions);
    RASTERIZER_PIX_END_EVENT();
    profile.end();
    c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
    c_rasterizer_states::end_high_quality_blend();
}

void c_player_view::apply_distortions(vector3d * a1)
{
    static long const profile_index = profiler_add_new_definition("distortions", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1603);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_distortions], "distortion_apply_and/or_motion_blur");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_distortions);
    if (c_render_globals::get_distortion_visible() || m_disable_distortion_occlusion)
    {
        short_rectangle2d const * pixel_bounds = &g_player_view_stack_element.get_rasterizer_camera()->window_pixel_bounds;
        if (g_distortion_occlusion_query != NONE && !m_disable_distortion_occlusion)
        {
            c_rasterizer::get_device()->BeginConditionalRendering(g_distortion_occlusion_query);
        }
        c_surface::set(0, static_cast<e_surface>(31));
        c_surface::resolve(static_cast<e_surface>(31), 0, pixel_bounds, pixel_bounds->x0, pixel_bounds->y0);
        c_profile_render_section_scope apply_scope("apply", _rasterizer_profile_element_effects);
        c_surface::set_depth_stencil(static_cast<e_surface>(0));
        reinterpret_cast<c_blur *>(m_blur_storage)->draw_full_window_displacement_and_motion_blur(get_player_view_output_user_index(), pixel_bounds, a1);
        c_surface::set(0, static_cast<e_surface>(26));
        c_rasterizer_states::restore_last_viewport();
        c_render_globals::set_distortion_visible(false);
        c_render_globals::set_force_smaller_screenshot_tiles(false);
        if (g_distortion_occlusion_query != NONE && !m_disable_distortion_occlusion)
        {
            c_rasterizer::get_device()->EndConditionalRendering();
        }
    }
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_distortions);
    RASTERIZER_PIX_END_EVENT();
    profile.end();
}

bool c_player_view::render_fullscreen_shadow_buffer(bool a1)
{
    bool should_render = true;
    static long const profile_index = profiler_add_new_definition("lightmap_shadows", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1975);
    c_profile_instance _unique_profile_instance_lightmap_shadows(profile_index);
    if (g_profiler_collection_enabled)
    {
        _unique_profile_instance_lightmap_shadows.begin();
    }
    static unsigned short const mtp_index = profiler_get_index("player", "shdw", static_cast<e_mt_color>(14));
    c_mtp_profiler_context mtp_render(mtp_index);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "render_shadow_buffer");
    c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame = true;
    c_rasterizer_states::g_clear_shadow_mask_flag_at_the_first_chance = !a1;
    if (render_lightmap_shadows_enabled)
    {
        c_lightmap_shadows_view::get()->render(m_output_user_index, m_player_window_index);
    }
    scenario * scenario_ptr = global_scenario_get();
    if (scenario_ptr->ssao.index != NONE)
    {
        s_ssao_definition const * ssao_def = s_ssao_definition::get(scenario_ptr->ssao.index);
        c_render_ssao::render_ssao(ssao_def);
    }
    RASTERIZER_PIX_END_EVENT();
    _unique_profile_instance_lightmap_shadows.end();
    if (render_rain_enabled)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "render_rain");
        render_rain_occlusion_map();
        update_rain_particles(&g_current_view_rain_parameters, &occlusion_settings, screenshot_get_frame_update_time_delta());
        c_rasterizer_states::setup_targets_shadow_mask();
        render_splash_ripples(&g_current_view_rain_parameters, &occlusion_settings, g_main_render_timing_data->delta_time);
        RASTERIZER_PIX_END_EVENT();
    }
    if (!c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame)
    {
        c_surface::resolve(static_cast<e_surface>(2), 0);
    }
    c_rasterizer::flush_hi_z_stencil(false);
    if (g_render_debug_copy_shadow_mask)
    {
        c_screen_postprocess::setup_rasterizer_for_postprocess(true);
        vector4d clear_color;
        clear_color.i = clear_color.j = clear_color.k = 0.0f;
        clear_color.l = 1.0f / c_surface::get_alpha_multiplier(0);
        c_rasterizer_shaders::set_pixel_shader_constant(3, 1, &clear_color);
        c_rasterizer_shaders::set_pixel_shader_constant(4, 1, &clear_color);
        c_rasterizer_shaders::set_pixel_shader_constant(5, 1, &clear_color);
        c_rasterizer_shaders::set_pixel_shader_constant(6, 1, &clear_color);
        c_screen_postprocess::copy(50, static_cast<e_surface>(2), static_cast<e_surface>(1), _sampler_filter_point, _sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, NULL);
        should_render = false;
    }
    return should_render;
}

bool c_player_view::render_albedo(bool & out_rendered_albedo)
{
    bool result = false;
    static unsigned short const mtp_albedo = profiler_get_index("player", "submit_albedo", static_cast<e_mt_color>(8));
    c_mtp_profiler_context profile_instance(mtp_albedo);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_texaccum], "albedo");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_texaccum);
    c_rasterizer_states::setup_targets_albedo();
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(2));
    g_command_buffer_cache.force_one_time_state();
    c_rasterizer_states::setup_states_for_pass(_pass_albedo);
    {
        static unsigned short const mtp_fpp = profiler_get_index("player", "fpp", static_cast<e_mt_color>(10));
        c_mtp_profiler_context mtp_fpp_context(mtp_fpp);
        if (!c_tron_effect::get_z_camera_active())
        {
            render_first_person_pass(_pass_albedo);
        }
    }
    if (!cinematic_in_progress())
    {
        c_structure_renderer::render_albedo();
    }
    c_tessellation_renderer::reset();
    c_tessellation_renderer::unlock();
    c_rasterizer_states::setup_states_for_pass(_pass_albedo);
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_point_flags;
    c_object_renderer::render_albedo(entry_point_flags);
    c_object_renderer::submit_and_render_sky(1, m_player_window_index);
    c_tessellation_renderer::lock();
    c_tessellation_renderer::render(6);
    if (cinematic_in_progress())
    {
        c_structure_renderer::render_albedo();
    }
    if (g_own_shader_constants)
    {
        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);
    }
    if (!debug_render_freeze)
    {
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 0);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_surface::set_all(static_cast<e_surface>(10), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_occlusions], "instance occlusion");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_occlusions);
        {
            static unsigned short const mtp_strocc = profiler_get_index("player", "strocc", static_cast<e_mt_color>(0));
            c_mtp_profiler_context mtp_strocc_context(mtp_strocc);
            c_structure_renderer::render_instance_occlusion_boxes(m_player_window_index);
        }
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_occlusions);
        RASTERIZER_PIX_END_EVENT();
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_occlusions], "object occlusion");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_occlusions);
        {
            static unsigned short const mtp_objocc = profiler_get_index("player", "objocc", static_cast<e_mt_color>(2));
            c_mtp_profiler_context mtp_objocc_context(mtp_objocc);
            c_object_renderer::render_object_occlusion_boxes(m_player_window_index);
        }
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_occlusions);
        RASTERIZER_PIX_END_EVENT();
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_occlusions], "water occlusion");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_occlusions);
        {
            static unsigned short const mtp_waterocc = profiler_get_index("player", "waterocc", static_cast<e_mt_color>(4));
            c_mtp_profiler_context mtp_waterocc_context(mtp_waterocc);
            c_water_renderer::render_water_occlusion_boxes(m_rasterizer_projection.get_camera_position());
        }
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_occlusions);
        RASTERIZER_PIX_END_EVENT();
        c_rasterizer_states::setup_targets_albedo();
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        c_rasterizer_states::set_color_write_enable(0, 0xF);
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
    c_tessellation_renderer::reset();
    c_tessellation_renderer::unlock();
    {
        static unsigned short const mtp_decal = profiler_get_index("player", "decal", static_cast<e_mt_color>(4));
        c_mtp_profiler_context mtp_decal_context(mtp_decal);
        render_albedo_decals(true, true);
    }
    c_tessellation_renderer::lock();
    c_tessellation_renderer::render(6);
    if (c_tron_effect::get_z_camera_active())
    {
        c_tron_effect::resolve_z_camera(&g_player_view_stack_element.get_rasterizer_camera()->window_pixel_bounds);
        c_surface::set_all(static_cast<e_surface>(8), static_cast<e_surface>(27), static_cast<e_surface>(28), static_cast<e_surface>(0), static_cast<e_surface>(0));
        c_rasterizer_states::restore_last_viewport();
        c_rasterizer_states::restore_last_scissor_rect();
        c_rasterizer_states::setup_states_for_pass(_pass_albedo);
        c_rasterizer_states::set_color_write_enable(0, 0xF);
        render_first_person_pass(_pass_albedo);
    }
    c_surface::set_all(static_cast<e_surface>(8), static_cast<e_surface>(27), static_cast<e_surface>(28), static_cast<e_surface>(0), static_cast<e_surface>(0));
    c_screen_postprocess::resolve_depth_buffer(NULL);
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_texaccum);
    RASTERIZER_PIX_END_EVENT();
    c_rasterizer_states::begin_high_quality_blend();
    bool render_deferred = !c_performance_throttles::is_single_pass_rendering_only();
    result = c_rasterizer::end_albedo(NULL, render_deferred, out_rendered_albedo);
    return result;
}

void c_player_view::setup_cinematic_clip_planes(void)
{
    long plane_count;
    s_cinematic_clip_global const * global_planes = cinematic_get_clip_planes(&plane_count);
    D3DXMATRIX inv_transpose_proj;
    memcpy(&inv_transpose_proj, g_player_view_stack_element.get_rasterizer_projection()->projection_matrix, sizeof(D3DXMATRIX));
    D3DXMatrixTranspose(&inv_transpose_proj, &inv_transpose_proj);
    D3DXMatrixInverse(&inv_transpose_proj, NULL, &inv_transpose_proj);
    long current_tick = game_time_get();
    for (long i = 0; i < plane_count; ++i)
    {
        s_cinematic_clip_global const * global_clip = &global_planes[i];
        bool active;
        if (current_tick >= global_clip->start_tick && current_tick < global_clip->end_tick)
        {
            plane3d world_plane;
            plane3d_from_point_and_normal(&world_plane, &global_clip->plane_center, &global_clip->plane_forward);
            plane3d view_plane;
            matrix4x3_transform_plane(&g_player_view_stack_element.get_rasterizer_projection()->world_to_view, &world_plane, &view_plane);
            view_plane.d = -view_plane.d;
            plane3d clip_plane;
            D3DXPlaneTransform(reinterpret_cast<D3DXPLANE *>(&clip_plane), reinterpret_cast<D3DXPLANE const *>(&view_plane), &inv_transpose_proj);
            g_cinematic_clip_plane_paramters[i] = clip_plane;
            active = true;
        }
        else
        {
            plane3d empty_plane;
            empty_plane.d = 0.0f;
            empty_plane.n.i = 0.0f;
            empty_plane.n.j = 0.0f;
            empty_plane.n.k = 0.0f;
            g_cinematic_clip_plane_paramters[i] = empty_plane;
            active = false;
        }
        if (render_debug_cinematic_clip)
        {
            long argb_index;
            if (active)
            {
                argb_index = 4;
            }
            else
            {
                argb_index = 14;
            }
            vector3d basis_x = { 1.0f, 0.0f, 0.0f };
            if (dot_product3d(&basis_x, &global_clip->plane_forward) > 0.95f)
            {
                basis_x.i = 0.0f;
                basis_x.j = 1.0f;
                basis_x.k = 0.0f;
            }
            cross_product3d(&basis_x, &global_clip->plane_forward, &basis_x);
            normalize3d(&basis_x);
            vector3d up_axis;
            cross_product3d(&basis_x, &global_clip->plane_forward, &up_axis);
            real_point3d corners[4];
            static float const half_size = 2.0f;
            point_from_line3d(&global_clip->plane_center, &basis_x, half_size, &corners[0]);
            point_from_line3d(&global_clip->plane_center, &up_axis, half_size, &corners[1]);
            point_from_line3d(&global_clip->plane_center, &basis_x, -half_size, &corners[2]);
            point_from_line3d(&global_clip->plane_center, &up_axis, -half_size, &corners[3]);
            render_debug_line(true, &corners[0], &corners[1], &global_real_argb_color_table[argb_index]);
            render_debug_line(true, &corners[1], &corners[2], &global_real_argb_color_table[argb_index]);
            render_debug_line(true, &corners[2], &corners[3], &global_real_argb_color_table[argb_index]);
            render_debug_line(true, &corners[3], &corners[0], &global_real_argb_color_table[argb_index]);
            render_debug_line(true, &corners[0], &corners[2], &global_real_argb_color_table[argb_index]);
            render_debug_line(true, &corners[1], &corners[3], &global_real_argb_color_table[argb_index]);
            real_point3d end_point;
            point_from_line3d(&global_clip->plane_center, &global_clip->plane_forward, half_size, &end_point);
            render_debug_line(true, &global_clip->plane_center, &end_point, &global_real_argb_color_table[argb_index]);
        }
    }
    c_rasterizer_states::enable_clip_planes(0);
}

void c_player_view::create_frame_textures(long player_window_index)
{
    static long const profile_index = profiler_add_new_definition("player_view_create_frame_textures", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2689);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(3));
    if (player_window_index == 0)
    {
        c_dynamic_render_targets::idle();
    }
    for (long i = 1; i <= 3; ++i)
    {
        e_render_target_type target_type = static_cast<e_render_target_type>(i);
        s_frame_texture_camera camera_source;
        if (render_texture_camera_is_active() && render_texture_camera_bink_is_active() && i == 1)
        {
            long target_handle = NONE;
            if (!c_dynamic_render_targets::target_allocated(target_type))
            {
                target_handle = c_dynamic_render_targets::allocate_target(target_type, 384, 384, NONE, c_render_globals::get_frame_index(), "texture camera");
            }
            else
            {
                target_handle = c_dynamic_render_targets::get_target_index_from_type(target_type);
            }
            if (target_handle != NONE)
            {
                s_dynamic_render_target * target = c_dynamic_render_targets::get_target(target_handle);
                short_rectangle2d display_bounds;
                interface_get_current_display_settings(&display_bounds, NULL, NULL, NULL);
                c_view_stack::begin(c_ui_view::get_view_stack_element(), NULL);
                c_rasterizer::begin(display_bounds, display_bounds);
                render_set_camera_into_vertex_constants(g_player_view_stack_element.get_rasterizer_camera(), g_player_view_stack_element.get_rasterizer_projection());
                c_surface::set(0, target->accumulation_surface, true);
                c_surface::set_depth_stencil(target->depth_stencil_surface);
                c_surface::set(1, static_cast<e_surface>(0));
                c_surface::set(2, static_cast<e_surface>(0));
                c_surface::set(3, static_cast<e_surface>(0));
                bink_display_frame(&display_bounds);
                c_surface::resolve(target->accumulation_texture, 0);
                c_view_stack::end();
            }
        }
        else
        {
            if (frame_texture_get_source(target_type, &camera_source, this) && !c_render_flags::test_frame_bit(static_cast<c_render_flags::e_frame_bit>(1)))
            {
                long target_handle = NONE;
                if (!c_dynamic_render_targets::target_allocated(target_type))
                {
                    target_handle = c_dynamic_render_targets::allocate_target(
                        target_type,
                        camera_source.width,
                        camera_source.height,
                        NONE,
                        c_render_globals::get_frame_index(),
                        camera_source.name);
                }
                else
                {
                    target_handle = c_dynamic_render_targets::get_target_index_from_type(target_type);
                }
                if (target_handle != NONE)
                {
                    s_dynamic_render_target * target = c_dynamic_render_targets::get_target(target_handle);
                    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_texaccum], "texture_camera");
                    rasterizer_profile_start_element_timer(_rasterizer_profile_element_texaccum);
                    s_observer_result observer;
                    observer.position = camera_source.position;
                    observer.forward = camera_source.forward;
                    observer.up = camera_source.up;
                    observer.horizontal_field_of_view = camera_source.horizontal_field_of_view;
                    observer.vertical_field_of_view = camera_source.vertical_field_of_view;
                    observer.field_of_view_scale = 1.0f;
                    c_texture_camera_view * texture_view = c_texture_camera_view::get();
                    texture_view->initialize();
                    texture_view->set_render_flags(0xBC | (render_texture_camera_dynamic_lights_active() ? 0x200 : 0));
                    texture_view->set_render_target(
                        target->accumulation_texture,
                        target->albedo_texture,
                        target->normal_texture,
                        NONE,
                        static_cast<e_surface>(8),
                        target->depth_texture);
                    texture_view->set_render_target(
                        target->accumulation_surface,
                        target->albedo_surface,
                        target->normal_surface,
                        NONE,
                        target->depth_stencil_surface);
                    texture_view->setup_camera(&observer, static_cast<e_output_user_index>(NONE));
                    c_player_view * previous_view = get_current();
                    set_current(this);
                    c_view_stack::begin(c_texture_camera_view::get_view_stack_element(), c_texture_camera_view::render_setup);
                    texture_view->render_texture_camera(player_window_index);
                    c_view_stack::end();
                    set_current(previous_view);
                    c_render_flags::set_frame_bit(static_cast<c_render_flags::e_frame_bit>(1), 1);
                    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_texaccum);
                    RASTERIZER_PIX_END_EVENT();
                }
            }
        }
    }
}

float c_camera_fx_values::get_illum_render_scale(void)
{
    float combined = (scripted_exposure_game_globals->render_apply_scripted_exposure(reinterpret_cast<float const *>(m_storage)[3]) + c_camera_fx_values::g_exposure_stops) + reinterpret_cast<float const *>(m_storage)[0x108 / 4];
    return pow(2.0f, reinterpret_cast<float const *>(m_storage)[0x158 / 4] - combined);
}

void c_player_view::setup_dynamic_light_list(e_output_user_index output_user_index, long player_window_index)
{
    c_lights_view::get()->clear_simple_light_draw_list(output_user_index);
    c_lights_view::get()->clear_cheap_screenspace_light_draw_list();
    if (render_dynamic_lights_enabled)
    {
        c_lights_view::get()->build_simple_light_draw_list(player_window_index);
    }
    c_lights_view::get()->add_structure_marker_cheap_screenspace_lights_to_draw_list();
}

void c_player_view::render_screen_space_fogs(void)
{
    if (g_rasterizer_game_states->atmosphere_fog_enabled)
    {
        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "screen atm fog");
        }
        long fog_type = submit_atmospheric_fog_constants(2);
        if (fog_type != 0)
        {
            c_atmosphere_fog_interface::render_screen_atm_fog(static_cast<e_atmosphere_fog_type>(fog_type));
        }
        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_END_EVENT();
        }
    }
    if (g_rasterizer_game_states->planar_fog_enabled && c_planar_fog_render::build_visible_fog_list())
    {
        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "planar fogs");
        }
        render_camera const * active_camera = g_player_view_stack_element.get_rasterizer_camera();
        render_projection const * view_projection = g_player_view_stack_element.get_rasterizer_projection();
        s_patchy_effect_camera_parameters params;
        params.position = active_camera->position;
        params.forward = active_camera->forward;
        params.up = active_camera->up;
        params.viewport_bounds = active_camera->window_pixel_bounds;
        params.screen_bounds = active_camera->window_pixel_bounds;
        params.world_to_view = view_projection->world_to_view;
        params.z_near = active_camera->z_near;
        memcpy(params.projection_matrix, view_projection->projection_matrix, sizeof(params.projection_matrix));
        c_planar_fog_render::render(&params, m_player_window_index);
        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_END_EVENT();
        }
    }
}

long c_player_view::submit_atmospheric_fog_constants(long a1)
{
    return c_atmosphere_fog_interface::submit_default_atmosphere(static_cast<e_atmosphere_constants_type>(a1));
}

void c_player_view::render_z_prepass(void)
{
    static unsigned short const mtp_index = profiler_get_index("view", "z", static_cast<e_mt_color>(6));
    c_mtp_profiler_context mtp_context(mtp_index);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_lightmap_shadow_generate], "z prepass");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_lightmap_shadow_generate);
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
    c_rasterizer_states::setup_targets_single_pass_lighting();
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(3));
    if (cinematic_in_progress())
    {
        c_object_renderer::render_z_prepass(entry_points);
        c_structure_renderer::render_z_prepass();
    }
    else
    {
        c_structure_renderer::render_z_prepass();
        c_object_renderer::render_z_prepass(entry_points);
    }
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_lightmap_shadow_generate);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render_first_person_pass(e_pass pass)
{
    static unsigned short const mtp_index = profiler_get_index("player", "fpsz", static_cast<e_mt_color>(12));
    c_mtp_profiler_context mtp_context(mtp_index);
    {
        static long const profile_index = profiler_add_new_definition("first_person_pass", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1345);
        c_profile_instance profile(profile_index);
        if (g_profiler_collection_enabled)
        {
            profile.begin();
        }
        if (pass != _pass_water || !c_tron_effect::get_z_camera_active())
        {
            RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "first_person_pass");
            switch (pass)
            {
            case _pass_albedo:
                c_rasterizer_states::setup_targets_albedo();
                c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(2));
                break;
            case _pass_water:
                c_rasterizer_states::setup_targets_single_pass_lighting();
                c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(3));
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(1364, false, "pass not supported");
                break;
            }
            c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
            g_command_buffer_cache.force_one_time_state();
            c_rasterizer_states::setup_states_for_pass(pass);
            if (render_objects_enabled && render_first_person_enabled && !(player_control_get_zoom_level(m_output_user_index) != NONE))
            {
                c_first_person_view * fp_view = c_first_person_view::get();
                c_visible_items::push_marker();
                fp_view->m_default_rasterizer_camera = g_player_view_stack_element.get_rasterizer_camera();
                c_first_person_view::get_stack_element()->set_cameras(g_player_view_stack_element.get_render_camera(), g_player_view_stack_element.get_rasterizer_camera());
                fp_view->compute_visibility(m_output_user_index, true);
                c_view_stack::begin(c_first_person_view::get_stack_element(), c_first_person_view::render_setup);
                fp_view->override_projection(true);
                switch (pass)
                {
                case _pass_albedo:
                    fp_view->render_albedo(m_output_user_index);
                    break;
                case _pass_water:
                    fp_view->render_z_prepass(m_output_user_index);
                    break;
                default:
                    vassert_tag_debug_untracked_jul_11_2011(1404, false, "pass not supported");
                    break;
                }
                c_view_stack::end();
                c_visible_items::pop_marker();
            }
            RASTERIZER_PIX_END_EVENT();
        }
    }
}

void c_player_view::render_single_pass_lighting(void)
{
    static unsigned short const mtp_index = profiler_get_index("decal", "spl", static_cast<e_mt_color>(0));
    c_mtp_profiler_context mtp_render(mtp_index);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_single_pass_lighting], "single_pass_lighting");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_single_pass_lighting);
    c_rasterizer_states::setup_targets_single_pass_lighting();
    bool is_free_cam = game_is_playback() && game_is_campaign_or_survival() && director_get(m_output_user_index)->get_type() == 1 && director_get(m_output_user_index)->get_camera()->get_type() == 2;
    if (is_free_cam)
    {
        c_rasterizer::clear(1, 0x00707070, 1.0f, 0);
    }
    c_rasterizer_states::setup_states_for_pass(static_cast<e_pass>(6));
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(5));
    c_rasterizer_states::setup_render_target_globals_with_exposure(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
    c_lights_view::get()->submit_simple_light_draw_list_to_vertex_shader(0, 16);
    c_blur::setup_decorator_constants();
    c_wet_renderer::setup_wetness_constants_special_objects(m_player_window_index, _wet_renderer_special_object_type_1);
    c_structure_renderer::render_decorators();
    c_wet_renderer::setup_wetness_constants_special_objects(m_player_window_index, _wet_renderer_special_object_type_0);
    c_imposter_renderer::render(m_player_window_index, 6);
    c_wet_renderer::setup_wetness_rendering(m_player_window_index);
    c_lights_view::get()->submit_simple_light_draw_list_to_shader();
    reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(1));
    if (g_own_shader_constants)
    {
        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);
    }
    c_tessellation_renderer::reset();
    c_tessellation_renderer::unlock();
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(10));
    c_lighting_interface::clear_cached_states();
    render_method_dynamic_cubemap_invalidate();
    c_rasterizer_states::set_stencil_mode(static_cast<e_stencil_mode>(9));
    c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> object_entry_points;
    c_object_renderer::render_single_pass_lighting(object_entry_points);
    c_object_renderer::submit_and_render_sky(0, m_player_window_index);
    c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_opaque);
    reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
    c_camera_space_cubemaps::prepare_for_structure_shader();
    c_structure_renderer::render_single_pass_lighting();
    c_tessellation_renderer::lock();
    c_tessellation_renderer::render(7);
    if (g_own_shader_constants)
    {
        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);
    }
    c_wet_renderer::disable_wetness_rendering();
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_single_pass_lighting);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render_first_person_single_pass(void)
{
    static long const profile_index = profiler_add_new_definition("first_person_single_pass", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1782);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "first_person_single_pass");
    if (render_objects_enabled && render_first_person_enabled && !(player_control_get_zoom_level(m_output_user_index) != NONE))
    {
        c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
        if (c_tron_effect::get_z_camera_active())
        {
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
        }
        else
        {
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read_equal);
        }
        c_rasterizer_states::set_color_write_enable(0, 0xF);
        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_constant_alpha);
        c_rasterizer_states::set_blend_factor(0);
        c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(2));
        c_first_person_view * fp_view = c_first_person_view::get();
        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_opaque);
        reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
        c_lights_view::get()->submit_simple_light_draw_list_to_shader();
        c_visible_items::push_marker();
        fp_view->m_default_rasterizer_camera = g_player_view_stack_element.get_rasterizer_camera();
        c_first_person_view::get_stack_element()->set_cameras(g_player_view_stack_element.get_render_camera(), g_player_view_stack_element.get_rasterizer_camera());
        c_view_stack::begin(c_first_person_view::get_stack_element(), c_first_person_view::render_setup);
        fp_view->override_projection(true);
        fp_view->compute_visibility(m_output_user_index, false);
        c_wet_renderer::setup_wetness_rendering(m_player_window_index);
        fp_view->render_single_pass(m_output_user_index);
        c_wet_renderer::disable_wetness_rendering();
        c_view_stack::end();
        c_visible_items::pop_marker();
    }
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render_static_lighting(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_static_lighting], "static_lighting");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_static_lighting);
    static_lighting_setup_internals();
    c_wet_renderer::setup_wetness_rendering(m_player_window_index);
    c_lights_view::get()->submit_simple_light_draw_list_to_shader();
    reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(2));
    render_effects(static_cast<e_effect_pass>(0));
    reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
    if (g_own_shader_constants)
    {
        c_rasterizer_shaders::own_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(true);
    }
    if (is_not_in_debug_depth_rendering_mode())
    {
        c_tessellation_renderer::reset();
        c_tessellation_renderer::unlock();
        c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points;
        c_object_renderer::render_static_lighting(entry_points);
        c_camera_space_cubemaps::prepare_for_structure_shader();
        c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_opaque);
        reinterpret_cast<c_blur *>(m_blur_storage)->setup_general_view_constants();
        c_structure_renderer::render_static_lighting();
        c_object_renderer::submit_and_render_sky(2, m_player_window_index);
        c_tessellation_renderer::lock();
        c_tessellation_renderer::render(7);
    }
    if (render_debug_depth_render != 0)
    {
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        if (render_debug_depth_render < 0)
        {
            c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_pre_multiplied_alpha);
        }
        long shader_index = abs(render_debug_depth_render) == 1 ? 54 : 59;
        if (c_rasterizer_shaders::set_explicit_shaders(shader_index, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            c_surface::set_surface_as_texture(0, static_cast<e_surface>(8));
            c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);
            vector4d scale;
            scale.i = pow(2.0f, render_debug_depth_render_scale_r) * render_debug_depth_render_alpha;
            scale.j = pow(2.0f, render_debug_depth_render_scale_g) * render_debug_depth_render_alpha;
            scale.k = pow(2.0f, render_debug_depth_render_scale_b) * render_debug_depth_render_alpha;
            scale.l = render_debug_depth_render_alpha;
            c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);
            c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
                c_surface::get_surface_width(static_cast<e_surface>(8)),
                c_surface::get_surface_height(static_cast<e_surface>(8)));
        }
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    }
    if (g_own_shader_constants)
    {
        c_rasterizer_shaders::disown_vertex_shader_constants(16, 212);
        c_render_globals::set_skinning_constants_owned(false);
    }
    c_decal_system::render_all(static_cast<c_decal_definition::e_pass>(1));
    if (render_debug_enable_imposter_alpha_blend)
    {
        c_wet_renderer::submit_wetness_constants_and_textures();
        c_imposter_renderer::render(m_player_window_index, 2);
    }
    c_rasterizer_states::begin_high_quality_blend();
    c_wet_renderer::disable_wetness_rendering();
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_static_lighting);
    RASTERIZER_PIX_END_EVENT();
    if ((g_render_debug_save_surface & 0x02) != 0)
    {
        c_debug_output_path debug_path;
        c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
        c_surface::debug_save_surface(c_surface::get_surface_accum_LDR(false), debug_path.get_path("surface_static_lighting_02.dds"));
        g_render_debug_save_surface &= ~0x02;
    }
}

c_rain_occlusion_view * c_rain_occlusion_view::get(void)
{
    return &g_rain_occlusion_view;
}

void c_player_view::render_rain_occlusion_map(void)
{
    if (render_rain_enabled && g_current_view_rain_parameters.weight > 0.0f)
    {
        static long const profile_index = profiler_add_new_definition("render_rain", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2100);
        c_profile_instance profile(profile_index);
        if (g_profiler_collection_enabled)
        {
            profile.begin();
        }
        {
            c_view_stack * active_view = c_view_stack::top();
            real_point3d camera_position = active_view->get_render_camera()->position;
            occlusion_settings.occlusion_bias = camera_position.x;
            occlusion_settings.occlusion_scale = camera_position.y;
            occlusion_settings.occlusion_fade_start = camera_position.z + 160.0f;
            occlusion_settings.cluster_index =
                *reinterpret_cast<unsigned short const *>(reinterpret_cast<unsigned char const *>(get_current()) + 0x02);
            c_rain_occlusion_view * rain_view = c_rain_occlusion_view::get();
            rain_view->set_rain_occlusion_setting(&occlusion_settings);
            rain_view->render(get_player_view_output_user_index(), m_player_window_index);
            c_surface::set_all(static_cast<e_surface>(8), static_cast<e_surface>(26), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0));
            c_rasterizer_states::setup_targets_static_lighting_alpha_blend(true);
            if (render_rain_occluder_as_normal_object)
            {
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "rain_occluder_as_normal_geometry");
                c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
                c_surface::set_all(static_cast<e_surface>(8), static_cast<e_surface>(26), static_cast<e_surface>(0), static_cast<e_surface>(0), static_cast<e_surface>(0));
                rain_view->rain_occlusion_from_design_tag(_pass_static_lighting, false, true);
                RASTERIZER_PIX_END_EVENT();
            }
        }
        profile.end();
    }
}

void c_player_view::render_first_person_static_lighting(bool transparent)
{
    bool render_first_person = true;
    {
        static long const profile_index = profiler_add_new_definition("first_person", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2138);
        c_profile_instance profile_instance(profile_index);
        if (g_profiler_collection_enabled)
        {
            profile_instance.begin();
        }
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "first_person");
        if (!transparent)
        {
            c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
            render_first_person = render_debug_depth_render == 0;
        }
        else
        {
            c_rasterizer_states::setup_targets_static_lighting_alpha_blend(true);
            c_rasterizer_states::begin_high_quality_blend();
            c_low_res_transparency::initialize();
        }
        if (render_first_person && render_objects_enabled && render_first_person_enabled && !(player_control_get_zoom_level(m_output_user_index) != NONE))
        {
            c_first_person_view * fp_view = c_first_person_view::get();
            c_surface::set_depth_stencil(static_cast<e_surface>(8));
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_normal);
            c_lights_view::get()->submit_simple_light_draw_list_to_shader();
            c_visible_items::push_marker();
            fp_view->m_default_rasterizer_camera = g_player_view_stack_element.get_rasterizer_camera();
            c_first_person_view::get_stack_element()->set_cameras(g_player_view_stack_element.get_render_camera(), g_player_view_stack_element.get_rasterizer_camera());
            c_view_stack::begin(c_first_person_view::get_stack_element(), c_first_person_view::render_setup);
            if (!transparent)
            {
                submit_albedo_and_normal_buffers();
            }
            fp_view->override_projection(true);
            fp_view->compute_visibility(m_output_user_index, false);
            if (!transparent)
            {
                c_wet_renderer::setup_wetness_rendering(m_player_window_index);
                fp_view->render_static_lighting(m_output_user_index);
                c_wet_renderer::disable_wetness_rendering();
            }
            else
            {
                render_effects(static_cast<e_effect_pass>(3));
                render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(3));
                render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(27));
                render_camera const * cam1 = g_player_view_stack_element.get_rasterizer_camera();
                c_transparency_renderer::set_active_camo_bounds(&cam1->window_pixel_bounds, &cam1->render_pixel_bounds);
                c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, 1);
                c_atmosphere_fog_interface::submit_default_atmosphere(_atmosphere_constants_type_none);
                render_camera const * cam2 = g_player_view_stack_element.get_rasterizer_camera();
                c_transparency_renderer::set_active_camo_bounds(&cam2->window_pixel_bounds, &cam2->render_pixel_bounds);
                c_object_renderer::render_transparents();
                c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, 0);
            }
            render_report_render_debug(m_output_user_index, false);
            c_view_stack::end();
            c_visible_items::pop_marker();
        }
        c_rasterizer_states::end_high_quality_blend();
        RASTERIZER_PIX_END_EVENT();
        profile_instance.end();
    }
}

void c_player_view::set_current(c_player_view * view)
{
    if (view != NULL)
    {
        if (!valid_real_point3d(&g_player_view_stack_element.get_render_camera()->position) &&
            !assert_handle(
                c_string_builder(
                    "%s: assert_valid_real_point3d(%f, %f, %f)",
                    "&g_player_view_stack_element.get_render_camera()->position",
                    g_player_view_stack_element.get_render_camera()->position.x,
                    g_player_view_stack_element.get_render_camera()->position.y,
                    g_player_view_stack_element.get_render_camera()->position.z),
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                2640))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
        if (!valid_real_vector3d_axes2(&g_player_view_stack_element.get_render_camera()->forward, &g_player_view_stack_element.get_render_camera()->up) &&
            !assert_handle(
                c_string_builder(
                    "%s, %s: assert_valid_real_vector3d_axes2(%f, %f, %f / %f, %f, %f)",
                    "&g_player_view_stack_element.get_render_camera()->forward",
                    "&g_player_view_stack_element.get_render_camera()->up",
                    g_player_view_stack_element.get_render_camera()->forward.i,
                    g_player_view_stack_element.get_render_camera()->forward.j,
                    g_player_view_stack_element.get_render_camera()->forward.k,
                    g_player_view_stack_element.get_render_camera()->up.i,
                    g_player_view_stack_element.get_render_camera()->up.j,
                    g_player_view_stack_element.get_render_camera()->up.k),
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                2641))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
        if (!valid_real_point3d(&g_player_view_stack_element.get_rasterizer_camera()->position) &&
            !assert_handle(
                c_string_builder(
                    "%s: assert_valid_real_point3d(%f, %f, %f)",
                    "&g_player_view_stack_element.get_rasterizer_camera()->position",
                    g_player_view_stack_element.get_rasterizer_camera()->position.x,
                    g_player_view_stack_element.get_rasterizer_camera()->position.y,
                    g_player_view_stack_element.get_rasterizer_camera()->position.z),
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                2643))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
        if (!valid_real_vector3d_axes2(&g_player_view_stack_element.get_rasterizer_camera()->forward, &g_player_view_stack_element.get_rasterizer_camera()->up) &&
            !assert_handle(
                c_string_builder(
                    "%s, %s: assert_valid_real_vector3d_axes2(%f, %f, %f / %f, %f, %f)",
                    "&g_player_view_stack_element.get_rasterizer_camera()->forward",
                    "&g_player_view_stack_element.get_rasterizer_camera()->up",
                    g_player_view_stack_element.get_rasterizer_camera()->forward.i,
                    g_player_view_stack_element.get_rasterizer_camera()->forward.j,
                    g_player_view_stack_element.get_rasterizer_camera()->forward.k,
                    g_player_view_stack_element.get_rasterizer_camera()->up.i,
                    g_player_view_stack_element.get_rasterizer_camera()->up.j,
                    g_player_view_stack_element.get_rasterizer_camera()->up.k),
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                2644))
        {
            if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
        }
    }
    x_current_player_view = view;
}

void c_player_view::render_albedo_decals(bool render_objects, bool render_decals)
{
    if (!c_performance_throttles::is_single_pass_rendering_only() && render_decals_enabled)
    {
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::begin_high_quality_blend();
        if (render_objects)
        {
            int const decal_bool = 1;
            c_rasterizer_shaders::set_vertex_shader_constant_bool(2, 1, &decal_bool);
            vector4d ps_const = { 1.0f, 1.0f, 1.0f, 1.0f };
            c_rasterizer_shaders::set_pixel_shader_constant(220, 1, &ps_const);
            vector4d vs_const = { 0.0f, 0.0f, 1.0f, 1.0f };
            c_rasterizer_shaders::set_vertex_shader_constant(228, 1, &vs_const);
            c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> flags;
            c_object_renderer::render_albedo_decals(flags);
        }
        if (render_decals)
        {
            c_decal_system::render_all(c_decal_definition::_pass_albedo);
        }
    }
}

void c_player_view::generate_distortions_callback(long a1)
{
    get_current()->generate_distortions();
}

void c_player_view::generate_distortions(void)
{
    c_player_render_camera_iterator camera_iterator;
    {
        long window_count = camera_iterator.get_window_count();
        bool single_window_no_tiling = !c_surface_tiling::get_is_tiling_enabled() && window_count == 1;
        c_transparency_renderer::render(single_window_no_tiling);
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "chud distortion");
        e_output_user_index user_index = get_player_view_output_user_index();
        chud_apply_distortion(user_index, c_surface::get_surface_width(static_cast<e_surface>(58)), c_surface::get_surface_height(static_cast<e_surface>(58)));
        RASTERIZER_PIX_END_EVENT();
    }
}

void c_player_view::submit_occlusion_tests(bool submit_objects, bool submit_first_person)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_occlusions], "occlusion_tests");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_occlusions);
    if (!screenshot_in_progress())
    {
        c_rasterizer_states::setup_occlusion_state();
        if (submit_objects)
        {
            lens_flares_submit_occlusions(m_output_user_index, static_cast<e_lens_flare_occlusion_rendering_types>(0));
        }
        if (submit_first_person)
        {
            lens_flares_submit_occlusions(m_output_user_index, static_cast<e_lens_flare_occlusion_rendering_types>(1));
        }
    }
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_occlusions);
    RASTERIZER_PIX_END_EVENT();
}

bool is_not_in_debug_depth_rendering_mode(void)
{
    return render_debug_depth_render <= 0;
}

void c_player_view::apply_lightmap_shadows_to_single_pass(bool a1)
{
    c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "apply_lightmap_shadows_to_single_pass");
    if ((a1 || !c_rasterizer_states::g_use_white_texture_as_shadow_mask_for_this_frame) &&
        c_rasterizer_shaders::set_explicit_shaders(144, static_cast<e_vertex_type>(7), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
    {
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer_states::set_stencil_mode(static_cast<e_stencil_mode>(26));
        c_rasterizer_states::set_scissor_rect(NULL);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_color_write_enable(0, 0xF);
        c_rasterizer_states::begin_high_quality_blend();

        c_surface::set_possibly_stale_surface_as_texture(0, static_cast<e_surface>(2));
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_point);

        c_surface::set_possibly_stale_surface_as_texture(1, static_cast<e_surface>(30));
        c_rasterizer_samplers::set_sampler_address_mode(1, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(1, _sampler_filter_point);

        c_rasterizer_dynamic_geometry::draw_fullscreen_quad(
            c_surface::get_surface_width(static_cast<e_surface>(16)),
            c_surface::get_surface_height(static_cast<e_surface>(16)));

        c_rasterizer_samplers::set_sampler_texture(0, c_rasterizer_texture_ref(-1));
        c_rasterizer_states::set_color_write_enable(0, 0xF);
        c_rasterizer_states::end_high_quality_blend();
        c_rasterizer_states::set_stencil_mode(_stencil_mode_off);
    }
    RASTERIZER_PIX_END_EVENT();
}

void c_low_res_transparency::initialize(void)
{
    g_edram_overdraw_initialized = false;
}

void c_player_view::static_lighting_setup_internals(void)
{
    real_matrix4x3 camera_matrix;
    g_player_view_stack_element.get_matrix(&camera_matrix);
    c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, true);
    c_rasterizer_states::setup_states_for_pass(_pass_static_lighting);
    if (cinematic_in_progress())
    {
        cinematic_clear_letterbox_bars(false);
    }
}

void c_player_view::render_transparents(void)
{
    c_low_res_transparency::initialize();
    render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(3));
    render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(27));
    c_rasterizer_states::begin_high_quality_blend();
    c_lights_view::get()->submit_simple_light_draw_list_to_shader();
    static long const profile_index = profiler_add_new_definition("transparents", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2272);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_transparents], "transparents");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_transparents);
    g_transparent_rendering_in_progress = true;
    c_rasterizer_states::setup_targets_static_lighting_alpha_blend(true);
    c_atmosphere_fog_interface::submit_default_atmosphere(_atmosphere_constants_type_none);
    c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, 1);
    render_camera const * camera = g_player_view_stack_element.get_rasterizer_camera();
    c_transparency_renderer::set_active_camo_bounds(&camera->window_pixel_bounds, &camera->render_pixel_bounds);
    c_object_renderer::submit_and_render_sky(3, m_player_window_index);
    render_misc_transparents();
    render_effects(static_cast<e_effect_pass>(1));
    c_transparency_renderer::sort();
    c_lighting_interface::clear_cached_states();
    c_transparency_renderer::render();
    g_transparent_rendering_in_progress = false;
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_transparents);
    RASTERIZER_PIX_END_EVENT();
    profile.end();
    if ((g_render_debug_save_surface & 0x08) != 0)
    {
        c_debug_output_path debug_path;
        c_surface::resolve(c_surface::get_surface_accum_LDR(false), 0);
        c_surface::debug_save_surface(c_surface::get_surface_accum_LDR(false), debug_path.get_path("surface_static_lighting_08.dds"));
        g_render_debug_save_surface &= ~0x08;
    }
}

void c_player_view::render_lens_flares(void)
{
    rasterizer_occlusions_retrieve(m_player_window_index, 1, true);
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_transparents], "lens flares");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_transparents);
    lens_flares_render(m_output_user_index);
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_transparents);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render_rain(void)
{
    if (render_rain_enabled)
    {
        static long const profile_index = profiler_add_new_definition("render_rain", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2330);
        c_profile_instance profile(profile_index);
        if (g_profiler_collection_enabled)
        {
            profile.begin();
        }
        render_rain_particles(&g_current_view_rain_parameters, &occlusion_settings, g_main_render_timing_data->delta_time);
    }
}

void c_player_view::queue_rain_sheet(void)
{
    if (render_rain_enabled)
    {
        render_camera const * render_camera_ptr = g_player_view_stack_element.get_render_camera();
        s_rain_parameters * rain_parameters = &g_current_view_rain_parameters;
        if (rain_parameters->weight > 0.0f)
        {
            long layer_index;
            float distance = *reinterpret_cast<float const *>(reinterpret_cast<unsigned char const *>(rain_parameters) + 0xE4);
            {
                vector3d offset;
                plane3d sort_plane;
                real_point3d sort_center;
                scale_vector3d(&render_camera_ptr->forward, distance, &offset);
                add_vectors3d(reinterpret_cast<vector3d const *>(&render_camera_ptr->position), &offset, reinterpret_cast<vector3d *>(&sort_center));
                scale_vector3d(&render_camera_ptr->forward, -1.0f, &sort_plane.n);
                sort_plane.d = dot_product3d(&sort_plane.n, reinterpret_cast<vector3d const *>(&sort_center));
                layer_index = reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(rain_parameters) + 0xE8)[0];
                if (layer_index == 0)
                {
                    layer_index = 2;
                }
                c_transparency_renderer::add_element(
                    &sort_center,
                    &sort_plane,
                    0.0f,
                    static_cast<e_transparent_sort_layer>(layer_index),
                    render_rain_sheet_callback,
                    this,
                    -1,
                    -1,
                    -1,
                    distance,
                    false);
            }
        }
    }
}

void render_rain_sheet_callback(void const * user_data, long a2, short a3, short a4)
{
    c_player_view * player_view = const_cast<c_player_view *>(static_cast<c_player_view const *>(user_data));
    player_view->render_rain_sheet();
}

void c_player_view::render_rain_sheet(void)
{
    render_camera const * camera = g_player_view_stack_element.get_rasterizer_camera();
    render_projection const * projection = g_player_view_stack_element.get_rasterizer_projection();
    reinterpret_cast<c_rain_sheets *>(m_rain_sheets_storage)->render_rain_sheets(
        &camera->position,
        &camera->forward,
        &camera->up,
        &camera->window_pixel_bounds,
        &camera->window_pixel_bounds,
        &projection->world_to_view,
        camera->z_near,
        projection->projection_matrix);
    c_lights_view::get()->submit_simple_light_draw_list_to_shader();
}

void c_player_view::render_weather_occlusion(void)
{
    static long const profile_index = profiler_add_new_definition("weather_occlusion", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2403);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "weather_occlusion");
    c_render_globals::set_weather_occlusion_available(false);
    RASTERIZER_PIX_END_EVENT();
    profile.end();
}

void c_player_view::queue_patchy_fog(void)
{
    if (g_rasterizer_game_states->patchy_fog_enabled)
    {
        render_camera const * render_camera_ptr = g_player_view_stack_element.get_render_camera();
        s_atmosphere_globals const * globals = s_atmosphere_globals::get();
        if (render_camera_ptr != NULL && globals != NULL)
        {
            long layer_index;
            float distance = globals->sort_distance;
            {
                vector3d offset;
                plane3d sort_plane;
                real_point3d sort_center;
                scale_vector3d(&render_camera_ptr->forward, distance, &offset);
                add_vectors3d(reinterpret_cast<vector3d const *>(&render_camera_ptr->position), &offset, reinterpret_cast<vector3d *>(&sort_center));
                scale_vector3d(&render_camera_ptr->forward, -1.0f, &sort_plane.n);
                sort_plane.d = dot_product3d(&sort_plane.n, reinterpret_cast<vector3d const *>(&sort_center));
                layer_index = globals->layer;
                if (layer_index == 0)
                {
                    layer_index = 2;
                }
                c_transparency_renderer::add_element(
                    &sort_center,
                    &sort_plane,
                    0.0f,
                    static_cast<e_transparent_sort_layer>(layer_index),
                    render_patchy_fog_callback,
                    this,
                    -1,
                    -1,
                    -1,
                    distance,
                    false);
            }
        }
    }
}

void render_patchy_fog_callback(void const * user_data, long a2, short a3, short a4)
{
    c_player_view * player_view = const_cast<c_player_view *>(static_cast<c_player_view const *>(user_data));
    player_view->render_patchy_fog();
}

void c_player_view::render_patchy_fog(void)
{
    render_camera const * camera = g_player_view_stack_element.get_rasterizer_camera();
    render_projection const * projection = g_player_view_stack_element.get_rasterizer_projection();
    reinterpret_cast<c_patchy_fog *>(m_patchy_fog_storage)->render_patchy_fog(
        &camera->position,
        &camera->forward,
        &camera->up,
        &camera->window_pixel_bounds,
        &camera->window_pixel_bounds,
        &projection->world_to_view,
        camera->z_near,
        projection->projection_matrix,
        static_cast<e_surface>(26));
    c_lights_view::get()->submit_simple_light_draw_list_to_shader();
}

void c_player_view::render_misc_transparents(void)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_widgets], "render_misc_transparents");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_widgets);
    c_rasterizer_dynamic_geometry::implicit_geometry_submit(m_output_user_index);
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_widgets);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::render_effects(e_effect_pass pass)
{
    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_effects], "render_effects");
    rasterizer_profile_start_element_timer(_rasterizer_profile_element_effects);
    if (!game_is_ui_shell() || user_interface_should_render_fancy())
    {
        effects_render(get_player_view_output_user_index(), pass);
    }
    rasterizer_profile_stop_element_timer(_rasterizer_profile_element_effects);
    RASTERIZER_PIX_END_EVENT();
}

void c_player_view::postprocess_window(s_screen_effect_settings & settings)
{
    c_rasterizer_states::setup_targets_static_lighting(m_render_exposure, m_illum_render_scale, c_camera_fx_values::g_HDR_target_stops, false);
    c_screen_postprocess::resolve_frame_buffers(NULL);
    render_method_submit_extern_texture_static(static_cast<e_render_method_extern>(27));
    if (screenshot_allow_postprocess())
    {
        c_screen_postprocess::postprocess_player_view(
            m_window_game_state->m_camera_fx_values,
            g_player_view_stack_element.get_rasterizer_camera(),
            settings,
            m_splitscreen_res,
            reinterpret_cast<s_observer_depth_of_field const *>(reinterpret_cast<unsigned char const *>(this) + 0x10),
            get_player_view_output_user_index(),
            static_cast<e_surface>(1));
    }
}

void c_player_view::render_postprocess_blur(s_screen_effect_settings & settings)
{
    if (settings.horizontal_blur > 0.0f || settings.vertical_blur > 0.0f)
    {
        float blur_intensity = MAX(settings.horizontal_blur, settings.vertical_blur);
        float horizontal_blur = (settings.horizontal_blur + g_blur_amount_offset) > g_blur_amount_min
            ? (settings.horizontal_blur + g_blur_amount_offset) : g_blur_amount_min;
        float blur_y = (settings.vertical_blur + g_blur_amount_offset) > g_blur_amount_min
            ? (settings.vertical_blur + g_blur_amount_offset) : g_blur_amount_min;
        c_screen_postprocess::setup_rasterizer_for_postprocess(false);
        e_surface surface = c_screen_postprocess::blur_display(horizontal_blur, blur_y, static_cast<e_surface>(56));
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_alpha_blend_constant);
        long alpha_value = static_cast<long>((blur_intensity * g_blur_alpha_scale > 0.0f ? blur_intensity * g_blur_alpha_scale : 0.0f) < 255.0f
            ? (blur_intensity * g_blur_alpha_scale > 0.0f ? blur_intensity * g_blur_alpha_scale : 0.0f) : 255.0f);
        c_rasterizer_states::set_blend_factor(((alpha_value & 0xFF) << 24) | ((alpha_value & 0xFF) << 16) | ((alpha_value & 0xFF) << 8) | (alpha_value & 0xFF));
        c_screen_postprocess::copy(2, surface, static_cast<e_surface>(1), _sampler_filter_bilinear, _sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, NULL);
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    }
}

void c_player_view::render_2d_game_elements(s_screen_effect_settings & settings, s_screen_effect_shader_sample_result & sample_result)
{
    if (screenshot_allow_ui_render())
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_interface_and_hud], "interface_and_hud");
        rasterizer_profile_start_element_timer(_rasterizer_profile_element_interface_and_hud);
        e_output_user_index user_index = get_player_view_output_user_index();
        c_rasterizer_states::setup_render_targets_post_postprocess();
        c_rasterizer_states::setup_render_target_globals_with_exposure(1.0f, 1.0f, 1.0f, true);
        render_screen_shaders(&sample_result, 0, static_cast<e_surface>(1), static_cast<e_surface>(34), NULL);
        short_rectangle2d window_bounds;
        interface_get_current_window_settings(NULL, NULL, &window_bounds, NULL);
        chud_draw_screen(user_index);
        user_interface_render(static_cast<e_controller_index>(m_window_index), user_index, static_cast<e_window_index>(m_player_window_index), &window_bounds, 1, false);
        game_engine_render_fade_to_black(user_index);
        render_postprocess_blur(settings);
        game_engine_render_window_watermarks(user_index);
        chud_draw_screen_saved_film(user_index);
        player_training_render_screen(user_index);
        m_window_game_state->m_camera_fx_values.display_exposure(g_exposure_params);
        overhead_map_render(user_index);
        render_screen_shaders(&sample_result, 1, static_cast<e_surface>(1), static_cast<e_surface>(34), NULL);
        rasterizer_profile_stop_element_timer(_rasterizer_profile_element_interface_and_hud);
        RASTERIZER_PIX_END_EVENT();
    }
}

void c_player_view::restore_to_display_surface(void)
{
    e_surface resolve_surface = m_splitscreen_resolve_surface;
    vassert_tag_debug_untracked_jul_11_2011(2653, resolve_surface != static_cast<e_surface>(0), "resolve_surface!=_surface_none");
    real_rectangle2d source_bounds;
    source_bounds.x0 = source_bounds.y0 = 0.0f;
    source_bounds.x1 = source_bounds.y1 = 1.0f;
    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(resolve_surface);
    render_surface->set_debug_state_resolved();
    c_rasterizer_states::end_high_quality_blend();
    c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_scissor_rect(NULL);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer_samplers::clear_sampler_textures(0xFFFF);
    c_screen_postprocess::blit(2, resolve_surface, static_cast<e_surface>(1), _sampler_filter_point, _sampler_address_clamp, 1.0f, 1.0f, 1.0f, 1.0f, &source_bounds, &m_restore_bounds);
}

vector3d * add_vectors3d(vector3d const * a, vector3d const * b, vector3d * result)
{
    result->i = a->i + b->i;
    result->j = a->j + b->j;
    result->k = a->k + b->k;
    return result;
}

plane3d * plane3d_from_point_and_normal(plane3d * plane, real_point3d const * point, vector3d const * normal)
{
    plane->n = *normal;
    plane->d = dot_product3d(reinterpret_cast<vector3d const *>(point), &plane->n);
    return plane;
}

/* ---------- private code */

/* ---------- reverse engineering */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
