#pragma once
#ifndef __PROFILER_H__
#define __PROFILER_H__

/* ---------- headers */

/* ---------- constants */

enum e_mt_color
{
    _mt_color_visibility = 4,
    _mt_color_render = 10,
};

/* ---------- definitions */

struct s_blocking_instance_report;

class c_profile_instance
{
public:
    c_profile_instance(long definition_index);
    ~c_profile_instance(void);
    void begin(void);
    void end(void);
    void handle_gpu_stall_report(long stall_type, long stall_time);
    void handle_sync_primitive_report(long thread_index, long blocking_type, s_blocking_instance_report const & report);

private:
    unsigned char m_storage[120];
};

class c_mtp_profiler_context
{
public:
    c_mtp_profiler_context(unsigned short index);
    ~c_mtp_profiler_context(void);

private:
    unsigned short m_index;
};

/* ---------- prototypes */

extern long profiler_add_new_definition(char const * name, long flags, char const * file, long line);
extern unsigned short profiler_get_index(char const * group, char const * name, e_mt_color color);
extern void profiler_notify_gpu_stall_time(long stall_type, float stall_time_ms);
extern void profiler_pause_reporting(void);

extern void profiler_render_display(void);
extern void profiler_gather_sampled_performance_data(void);

/* ---------- globals */

extern bool g_profiler_collection_enabled;

/* ---------- public code */


enum e_profiler_pulse_types;
extern float profiler_get_pulse_rate(e_profiler_pulse_types type);
extern float profiler_estimate_pulse_rate(e_profiler_pulse_types type);
namespace mt_profiler_internal
{
    extern void set_vsync_point(void);
}
extern void profiler_notify_game_time_advance(void);

#endif // __PROFILER_H__
