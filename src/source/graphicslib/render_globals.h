#pragma once
#ifndef __RENDER_GLOBALS_H__
#define __RENDER_GLOBALS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_render_globals
{
public:
    static long get_frame_index(void);
    static void set_frame_index(long frame_index);
    static float get_frame_time(void);
    static void increment_frame_index(void);
    static void advance_frame_time(float elapsed_time);
    static void set_frame_time(float frame_time);
    static bool get_distortion_active(void);
    static void set_distortion_active(bool active);
    static bool get_distortion_visible(void);
    static void set_distortion_visible(bool visible);
    static void set_distortion_history(bool history);
    static bool get_distortion_history(void);
    static bool get_depth_fade_active(void);
    static void set_depth_fade_active(bool active);
    static bool get_force_smaller_screenshot_tiles(void);
    static void set_force_smaller_screenshot_tiles(bool force_smaller_tiles);
    static bool get_skinning_constants_owned(void) { return m_skinning_constants_owned; }
    static void set_skinning_constants_owned(bool owned);
    static void set_weather_occlusion_available(bool available);

private:
    static unsigned long m_frame_index;
    static float m_frame_time;
    static bool m_distortion_active;
    static bool m_distortion_visible;
    static bool m_distortion_history;
    static bool m_depth_fade_active;
    static bool m_skinning_constants_owned;
    static bool m_weather_occlusion_available;
    static bool m_force_smaller_screenshot_tiles;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool render_sky_enabled;

/* ---------- public code */


inline void c_render_globals::set_skinning_constants_owned(bool owned)
{
    m_skinning_constants_owned = owned;
}

inline void c_render_globals::set_weather_occlusion_available(bool available)
{
    m_weather_occlusion_available = available;
}

#endif // __RENDER_GLOBALS_H__
