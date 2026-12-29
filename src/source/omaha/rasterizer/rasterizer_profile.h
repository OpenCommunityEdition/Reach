#pragma once
#ifndef __RASTERIZER_PROFILE_H__
#define __RASTERIZER_PROFILE_H__

/* ---------- headers */

#include <xtl.h>
#include <pix.h>
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\render\views\render_view.h"

/* ---------- constants */

enum e_rasterizer_profile_modes
{
    _rasterizer_profile_mode_none = 0,
    _rasterizer_profile_mode_total_only,
    _rasterizer_profile_mode_overview,
    _rasterizer_profile_mode_3,
    _rasterizer_profile_mode_4,
    _rasterizer_profile_mode_5,
    _rasterizer_profile_mode_d3d_stalls,
    k_rasterizer_profile_mode_count,
};

enum e_rasterizer_profile_elements
{
    _rasterizer_profile_element_total = 0,
    _rasterizer_profile_element_texaccum,
    _rasterizer_profile_element_static_lighting,
    _rasterizer_profile_element_transparents,
    _rasterizer_profile_element_lightmap_shadow_generate,
    _rasterizer_profile_element_lightmap_shadow_apply,
    _rasterizer_profile_element_dynamic_light,
    _rasterizer_profile_element_dynamic_light_shadow_generate,
    _rasterizer_profile_element_rain_occlusion,
    _rasterizer_profile_element_effects,
    _rasterizer_profile_element_widgets,
    _rasterizer_profile_element_game_engine,
    _rasterizer_profile_element_interface_and_hud,
    _rasterizer_profile_element_occlusions,
    _rasterizer_profile_element_debug,
    _rasterizer_profile_element_distortions,
    _rasterizer_profile_element_antialias,
    _rasterizer_profile_element_patchy_fog,
    _rasterizer_profile_element_water,
    _rasterizer_profile_element_single_pass_lighting,
    k_rasterizer_profile_element_count,
};

enum e_rasterizer_profile_stall_elements
{
    _rasterizer_profile_stall_none = 0,
    _rasterizer_profile_stall_primary_overrun,
    _rasterizer_profile_stall_secondary_overrun,
    _rasterizer_profile_stall_swap_throttle,
    _rasterizer_profile_stall_block_until_idle,
    _rasterizer_profile_stall_block_until_not_busy,
    _rasterizer_profile_stall_block_on_fence,
    _rasterizer_profile_stall_vertex_shader_release,
    _rasterizer_profile_stall_pixel_shader_release,
    _rasterizer_profile_stall_vertex_buffer_release,
    _rasterizer_profile_stall_vertex_buffer_lock,
    _rasterizer_profile_stall_index_buffer_release,
    _rasterizer_profile_stall_index_buffer_lock,
    _rasterizer_profile_stall_texture_release,
    _rasterizer_profile_stall_texture_lock,
    _rasterizer_profile_stall_command_buffer_release,
    _rasterizer_profile_stall_command_buffer_lock,
    _rasterizer_profile_stall_constant_buffer_release,
    _rasterizer_profile_stall_constant_buffer_lock,
    k_rasterizer_profile_stall_count,
};

enum
{
    _block_time_working_buffer_index = 0,
    _block_time_stored_results_buffer_index,
    k_maximum_number_of_block_time_buffers,
};

long const k_max_cpu_frames_ahead_of_gpu = 4;

/* ---------- definitions */

struct s_gpu_time_profile
{
    c_stop_watch stop_watch;
    __int64 stop_time_cycles;
};

class c_rasterizer_profile_globals
{
public:
    static void frame_time_callback(unsigned long context);
    void toggle_element_timer(e_rasterizer_profile_elements profile_element_index, unsigned char frame_reference, bool start_timer);
    static s_gpu_time_profile * get_element_profile(e_rasterizer_profile_elements profile_element_index, long frame_reference);
    static double * get_element_block_time(e_rasterizer_profile_stall_elements profile_element_index, long block_buffer_index);
    double * get_block_time_total(long block_buffer_index);
    e_rasterizer_profile_modes get_mode(void) const;
    void set_mode(e_rasterizer_profile_modes mode);
    long get_current_frame_reference(void) const;
    long get_last_frame_reference(void);
    void increment_frame_reference(void);
    void update_auto_deactivation(void);
    __inline bool * get_frame_valid(long index);
    void initialize(void);

private:
    s_gpu_time_profile time_profiles[k_rasterizer_profile_element_count][k_max_cpu_frames_ahead_of_gpu]; // 0x000
    double block_times[k_rasterizer_profile_stall_count][k_maximum_number_of_block_time_buffers];        // 0xA00
    double block_time_totals[k_maximum_number_of_block_time_buffers];                                    // 0xB30
    bool valid_frames[k_max_cpu_frames_ahead_of_gpu];                                                    // 0xB40
    long deactivation_countdown;                                                                         // 0xB44
    long current_frame_index;                                                                            // 0xB48
    e_rasterizer_profile_modes profile_mode;                                                             // 0xB4C
};

/* ---------- prototypes */

extern void rasterizer_profile_initialize(void);
extern void rasterizer_profile_dispose(void);
extern void rasterizer_profile_initialize_for_new_map(void);
extern void rasterizer_profile_dispose_from_old_map(void);
extern void rasterizer_profile_frame_begin(void);
extern void rasterizer_profile_frame_end(void);
extern void rasterizer_profile_update(void);
extern void rasterizer_profile_start_element_timer(e_rasterizer_profile_elements profile_element_index);
extern void rasterizer_profile_stop_element_timer(e_rasterizer_profile_elements profile_element_index);
extern void rasterizer_profile_set_mode(e_rasterizer_profile_modes mode);
extern float rasterizer_profile_get_element_elapsed_milliseconds(e_rasterizer_profile_elements profile_element_index);
extern float rasterizer_profile_get_element_elapsed_block_milliseconds(e_rasterizer_profile_stall_elements profile_element_index);
extern float rasterizer_profile_get_block_total_time(void);
extern char const * rasterizer_profile_get_stall_name(long profile_stall_index);
extern char const * rasterizer_profile_get_element_name(e_rasterizer_profile_elements profile_element_index);

/* ---------- globals */

extern bool g_rasterizer_profiler_single_callback_enabled;
extern c_rasterizer_profile_globals g_rasterizer_profile_globals;
extern unsigned long g_rasterizer_profile_pix_colors[k_rasterizer_profile_element_count];

/* ---------- public code */

#define RASTERIZER_PIX_BEGIN_EVENT(color, name) \
    if (render_debug_pix_events) \
    { \
        PIXBeginNamedEvent(color, name); \
    }

#define RASTERIZER_PIX_END_EVENT() \
    if (render_debug_pix_events) \
    { \
        PIXEndNamedEvent(); \
    }


class c_profile_render_section_scope
{
public:
    c_profile_render_section_scope(char const * name, e_rasterizer_profile_elements element)
        : m_element(element)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[m_element], name);
        rasterizer_profile_start_element_timer(m_element);
    }
    ~c_profile_render_section_scope(void)
    {
        rasterizer_profile_stop_element_timer(m_element);
        RASTERIZER_PIX_END_EVENT();
    }
private:
    e_rasterizer_profile_elements m_element;
};

template<typename t_owner>
class c_render_section_scope
{
public:
    c_render_section_scope(t_owner const * owner)
    {
        if (render_debug_pix_events)
        {
            PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], owner->get_profile_name());
        }
    }
    ~c_render_section_scope(void)
    {
        if (render_debug_pix_events)
        {
            PIXEndNamedEvent();
        }
    }
};

#endif // __RASTERIZER_PROFILE_H__
