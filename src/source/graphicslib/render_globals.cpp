/* ---------- headers */

#include "graphicslib\render_globals.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned long c_render_globals::m_frame_index = 8100;
bool render_lens_flares_enabled = true;
bool render_sky_enabled = true;
bool render_fog_enabled = true;
bool render_decals_enabled = true;

float c_render_globals::m_frame_time;
bool c_render_globals::m_distortion_active;
bool c_render_globals::m_distortion_visible;
bool c_render_globals::m_distortion_history;
bool c_render_globals::m_depth_fade_active;
bool c_render_globals::m_skinning_constants_owned;
bool c_render_globals::m_weather_occlusion_available;
bool c_render_globals::m_force_smaller_screenshot_tiles;
bool render_disable_screen_effects_not_first_person;
bool shader_submit_record_globals_active;
bool shader_submit_record_globals_active_verbose;
bool render_debug_show_4x3_bounds;
bool render_weather_bounds;

/* ---------- public code */

long c_render_globals::get_frame_index(void)
{
    return m_frame_index;
}

void c_render_globals::set_frame_index(long frame_index)
{
    m_frame_index = frame_index;
}

float c_render_globals::get_frame_time(void)
{
    return m_frame_time;
}

void c_render_globals::increment_frame_index(void)
{
    ++m_frame_index;
}

void c_render_globals::advance_frame_time(float elapsed_time)
{
    m_frame_time += elapsed_time;
}

void c_render_globals::set_frame_time(float frame_time)
{
    m_frame_time = frame_time;
}

bool c_render_globals::get_distortion_active(void)
{
    return m_distortion_active;
}

void c_render_globals::set_distortion_active(bool active)
{
    m_distortion_active = active;
}

bool c_render_globals::get_distortion_visible(void)
{
    return m_distortion_visible;
}

void c_render_globals::set_distortion_visible(bool visible)
{
    m_distortion_visible = visible;
}

void c_render_globals::set_distortion_history(bool history)
{
    m_distortion_history = history;
}

bool c_render_globals::get_distortion_history(void)
{
    return m_distortion_history;
}

bool c_render_globals::get_depth_fade_active(void)
{
    return m_depth_fade_active;
}

void c_render_globals::set_depth_fade_active(bool active)
{
    m_depth_fade_active = active;
}

bool c_render_globals::get_force_smaller_screenshot_tiles(void)
{
    return m_force_smaller_screenshot_tiles;
}

void c_render_globals::set_force_smaller_screenshot_tiles(bool force_smaller_tiles)
{
    m_force_smaller_screenshot_tiles = force_smaller_tiles;
}
