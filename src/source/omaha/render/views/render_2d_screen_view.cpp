/* ---------- headers */

#include "omaha\render\views\render_2d_screen_view.h"

#include <xtl.h>
#include <pix.h>
#include <string.h>

#include "omaha\bink\bink_playback.h"
#include "omaha\camera\director.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\game_engine_display.h"
#include "omaha\game\game_time.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\terminal.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\main\console.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\main\main_time.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_game_state.h"
#include "omaha\render\views\render_view.h"
#include "omaha\render\views\render_view_stack.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\render_2d_screen_view.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_view_stack g_2d_view_stack_element;
c_fullscreen_view c_fullscreen_view::g_fullscreen_view;
c_ui_view c_ui_view::g_ui_view;

/* ---------- public code */

c_view_stack * c_ui_view::get_view_stack_element(void)
{
    return &g_2d_view_stack_element;
}

c_view_stack * c_fullscreen_view::get_view_stack_element(void)
{
    return &g_2d_view_stack_element;
}

void c_ui_view::setup_camera(s_observer_result const * observer, e_surface render_surface)
{
    m_render_surface = render_surface;
    render_view_compute_fullscreen_bounds(g_2d_view_stack_element.get_rasterizer_camera_modifiable());
    render_camera_build(g_2d_view_stack_element.get_rasterizer_camera_modifiable(), observer);
    c_surface::set_current_splitscreen_res(_splitscreen_res_default);
    c_rasterizer::begin(
        g_2d_view_stack_element.get_rasterizer_camera()->render_pixel_bounds,
        g_2d_view_stack_element.get_rasterizer_camera()->render_pixel_bounds);

    e_surface current_surface = c_surface::get(0);
    if (current_surface != m_render_surface &&
        current_surface != _surface_window_22 &&
        current_surface != _surface_window_18)
    {
        c_surface::set(0, m_render_surface);
        c_rasterizer::clear(0xF, 0, 0.0f, 0);
    }
}

void c_ui_view::render(void)
{
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "ui_view_render");
    }

    short_rectangle2d window_bounds;
    interface_get_current_display_settings(NULL, NULL, &window_bounds, NULL);
    for (e_window_index window_index = _console_window; window_index < k_number_of_render_windows; window_index++)
    {
        user_interface_render(k_no_controller, k_output_user_none, window_index, &window_bounds, m_render_surface, m_is_screenshot);
    }
    c_rasterizer::end();

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

e_window_index operator++(e_window_index & window_index, int)
{
    e_window_index previous = window_index;
    window_index = static_cast<e_window_index>(window_index + 1);
    return previous;
}

void c_fullscreen_view::setup_camera(s_observer_result const * observer)
{
    render_camera * camera = g_2d_view_stack_element.get_rasterizer_camera_modifiable();
    memset(camera, 0, sizeof(render_camera));
    render_view_compute_fullscreen_bounds(camera);
    render_camera_build(camera, NULL);

    real_rectangle2d frustum_bounds;
    render_camera_build_viewport_frustum_bounds(camera, &frustum_bounds);
    render_camera_build_projection(camera, &frustum_bounds, g_2d_view_stack_element.get_rasterizer_projection_modifiable(), 0.0f);
    *g_2d_view_stack_element.get_render_camera_modifiable() = *g_2d_view_stack_element.get_rasterizer_camera();
    *g_2d_view_stack_element.get_render_projection_modifiable() = *g_2d_view_stack_element.get_rasterizer_projection();
}

void c_fullscreen_view::render_setup(void)
{
    c_rasterizer::begin(
        g_2d_view_stack_element.get_rasterizer_camera()->render_pixel_bounds,
        g_2d_view_stack_element.get_rasterizer_camera()->render_pixel_bounds);
    render_set_camera_into_vertex_constants(
        g_2d_view_stack_element.get_rasterizer_camera(),
        g_2d_view_stack_element.get_rasterizer_projection());
}

void c_fullscreen_view::render_blank_frame(rgb_color const * background_color)
{
    c_surface::set_all(_surface_disable, _surface_display, _surface_disable, _surface_disable, _surface_disable);

    float brightness = 1.0f;
    vector4d clear_color;
    clear_color.i = background_color->red / brightness;
    clear_color.j = background_color->green / brightness;
    clear_color.k = background_color->blue / brightness;
    clear_color.l = 1.0f;

    c_rasterizer::clearf(0xF, &clear_color, 0.0f, 0);
}

void c_fullscreen_view::render(void)
{
    short_rectangle2d window_bounds;
    short_rectangle2d screen_bounds;
    short_rectangle2d frame_bounds;

    interface_get_current_display_settings(&screen_bounds, &frame_bounds, &window_bounds, NULL);
    for (e_window_index window_index = _console_window; window_index < k_number_of_render_windows; window_index++)
    {
        user_interface_render(k_no_controller, k_output_user_none, window_index, &window_bounds, _surface_display, false);
    }
    terminal_draw(&screen_bounds, &frame_bounds);
    status_line_draw();
    main_time_frame_rate_display();
    render_synchronization_stats();
    profiler_render_display();
    game_time_render_debug();
}

void c_fullscreen_view::render_post_player_views(long player_window_count)
{
    static long profile_index = profiler_add_new_definition("fullscreen_view_render", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 189);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "fullscreen_view_render");
    }

    c_ui_view::get()->setup_camera(NULL, _surface_display);
    c_view_stack::begin(c_ui_view::get_view_stack_element(), NULL);

    if (player_window_count > 1)
    {
        for (long window_index = 0; window_index < player_window_count; window_index++)
        {
            c_player_view * player_view = &c_player_view::x_global_player_views[window_index];
            player_view->restore_to_display_surface();
        }
    }

    c_rasterizer_states::begin_high_quality_blend();

    if (bink_playback_in_progress())
    {
        bink_playback_render();
    }

    interface_draw_fullscreen_overlays();
    director_render();
    cinematic_render(true, true);
    c_ui_view::get()->render();
    closed_caption_render();
    render_debug_frame_render();
    profiler_gather_sampled_performance_data();
    game_engine_render_frame_watermarks(false);
    c_view_stack::end();

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }

    if (screenshot_render(
            c_player_view::get_view_stack_element(),
            &c_player_view::x_global_player_views[0],
            &get_render_player_window_game_state(0)->m_game_state.m_camera_fx_values,
            player_window_count))
    {
        screenshot_post_render();
    }

    c_render_globals::set_depth_fade_active(false);
    c_render_globals::set_distortion_active(false);
}

c_ui_view * c_ui_view::get(void)
{
    return &g_ui_view;
}

void c_fullscreen_view::render_debug_stuff_while_loading(void)
{
    short_rectangle2d window_bounds;
    short_rectangle2d screen_bounds;
    short_rectangle2d frame_bounds;

    interface_get_current_display_settings(&screen_bounds, &frame_bounds, &window_bounds, NULL);
    terminal_draw(&screen_bounds, &frame_bounds);
    status_line_draw();
    main_time_frame_rate_display();
    render_synchronization_stats();
    game_time_render_debug();
}

c_ui_view::c_ui_view(void) :
    m_is_screenshot(false)
{
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
