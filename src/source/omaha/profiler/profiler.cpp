/* ---------- headers */

#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_definitions.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\shell\shell.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include <ppcintrinsics.h>
#include <string.h>
#include <xtl.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler.cpp"

/* ---------- constants */

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif

#ifndef VALID_COUNT
#define VALID_COUNT(count, max_count) ((count) >= 0 && (count) <= (max_count))
#endif

enum e_output_user_index
{
    k_output_user_none = -1,
};

enum e_campaign_difficulty_level
{
    _campaign_difficulty_easy = 0,
};

/* ---------- templates */

template<typename t_type>
extern bool operator==(t_type const & value, e_none_sentinel const & none);

template<typename t_type>
extern bool operator!=(t_type const & value, e_none_sentinel const & none);

template<typename t_type>
extern t_type int_max(t_type const & a, t_type const & b);

/* ---------- prototypes */

extern long saved_film_manager_get_current_tick_estimate(void);
extern void session_budget_spike_callback(s_spike_report_data & data);
extern void session_budget_format_callback(s_spike_report_data const & data, char const ** out_title, char * buffer, long buffer_size);
extern void animation_budget_spike_callback(s_spike_report_data & data);
extern void animation_budget_format_callback(s_spike_report_data const & data, char const ** out_title, char * buffer, long buffer_size);
extern void ai_budget_spike_callback(s_spike_report_data & data);
extern void ai_budget_format_callback(s_spike_report_data const & data, char const ** out_title, char * buffer, long buffer_size);
extern void physics_budget_spike_callback(s_spike_report_data & data);
extern void physics_budget_format_callback(s_spike_report_data const & data, char const ** out_title, char * buffer, long buffer_size);

extern void profiler_monitor_pulse_and_session_data(void);
extern void profiler_export_initialize(void);
extern void profiler_export_io_initialize(void);
extern void profiler_export_update(void);
extern void profiler_export_debug_pulse_summary(unsigned long start_tick, unsigned long end_tick);
extern void profiler_export_current_map_and_section(unsigned long tick);
extern void profiler_export_debug_pulse_stats(void);
extern void profiler_export_debug_input_lag_stats(void);
extern void profiler_export_sampled_performance_data(s_profiler_sampled_performance_data const * data);
extern void profiler_display_render(void);
extern void profiler_export_dump_recent_history(void);

extern float saved_film_manager_get_playback_game_speed(void);
extern bool saved_film_manager_set_playback_game_speed(float speed);
extern long game_time_get(void);
extern short get_current_game_engine_index(void);
extern e_campaign_difficulty_level game_difficulty_level_get(void);
extern long get_map_minor_version(void);
extern bool game_options_valid(void);
extern bool game_is_server(void);
extern bool user_interface_squad_exists(void);
extern long user_interface_squad_get_machine_count(void);
extern long players_get_local_machine_index(void);
extern long players_get_total_players_in_game(void);
extern long player_mapping_output_user_active_count(void);
extern char const * get_sync_primitive_name(long thread_index, long blocking_type);
extern char const * rasterizer_profile_get_stall_name(long stall_type);
extern void profile_summary_objects_fetch(s_profiler_summary_object_data * data);
extern void profile_summary_effects_fetch(s_profiler_summary_effect_data * data);
extern void ai_profile_fetch(long * a, long * b);
extern bool collision_log_fetch(s_collision_log_data * data);
extern void visibility_profile_fetch(s_visibility_profile_display_information * data);
extern void profile_environment_artist_fetch(s_profile_environment_artist_data * data);
extern e_output_user_index first_output_user(void);
extern e_output_user_index next_output_user(e_output_user_index user_index);
extern s_observer_result const * observer_try_and_get_camera(e_output_user_index user_index);
extern bool synchronization_objects_ready_for_use(void);
extern void profile_definitions_change_activation(char const * pattern, bool activate);
extern bool string_has_prefix(char const * __restrict str, char const * __restrict prefix);
extern bool sortable_display_data_comparison_function(void const * a, void const * b, void const * context);
extern bool session_timing_comparison_function(void const * a, void const * b, void const * context);

extern void sleep(unsigned long milliseconds);
extern char const * version_get_build_identifier_string(void);
extern char const * get_game_difficulty_name(short difficulty);
extern char const * get_game_engine_name(short game_engine_index);
extern char const * netdebug_get_sessionid(void);
extern void profiler_export_io_message(char const * format, ...);
extern bool saved_film_manager_get_current_film_name(c_static_string<256> * out_name);
extern void budget_string_from_timing_report(c_profiler_timing_report const & report, c_static_string<1024> & out_string);
extern float profiler_estimate_pulse_rate(e_profiler_pulse_types pulse_type);

/* ---------- globals */

extern float debug_game_speed;

long g_profiler_collection_interval = 1;
long g_profiler_reporting_interval = 5;

char const * k_profile_session_names[k_total_profile_sessions] =
{
    "main_loop",
    "render_loop",
    "game_tick",
    "game_frame",
    "game_render",
    "async_thread 0",
    "async_thread 1",
    "async_thread 2",
    "audio_thread",
    "network_receive_thread",
    "timeline cpu",
    "timeline L2 Cache misses",
    "timeline Load Hit Stores",
    "timeline instructions per clock",
};

char const * k_pulse_names[k_profiler_pulse_type_count] =
{
    "update_thread",
    "game_update",
    "render_thread",
    "game_render",
};

s_profiling_vtable g_profile_budget_definitions[k_total_profile_budgets] =
{
    {
        "default",
        {
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.0f), false, NULL, NULL },
        }
    },
    {
        "session",
        {
            { real_to_fixed(33.0f), true, session_budget_spike_callback, session_budget_format_callback },
            { real_to_fixed(33.0f), true, session_budget_spike_callback, session_budget_format_callback },
            { real_to_fixed(28.0f), true, session_budget_spike_callback, session_budget_format_callback },
            { real_to_fixed(5.0f), true, session_budget_spike_callback, session_budget_format_callback },
            { real_to_fixed(33.0f), true, session_budget_spike_callback, session_budget_format_callback },
        }
    },
    {
        "animation",
        {
            { real_to_fixed(2.0f), false, NULL, NULL },
            { real_to_fixed(2.0f), false, NULL, NULL },
            { real_to_fixed(2.0f), false, animation_budget_spike_callback, animation_budget_format_callback },
            { real_to_fixed(2.0f), false, NULL, NULL },
            { real_to_fixed(2.0f), false, NULL, NULL },
        }
    },
    {
        "ai",
        {
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(6.0f), false, ai_budget_spike_callback, ai_budget_format_callback },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
        }
    },
    {
        "ui",
        {
            { real_to_fixed(0.3f), false, NULL, NULL },
            { real_to_fixed(0.3f), false, NULL, NULL },
            { real_to_fixed(0.3f), false, NULL, NULL },
            { real_to_fixed(0.3f), false, NULL, NULL },
            { real_to_fixed(0.3f), false, NULL, NULL },
        }
    },
    {
        "render",
        {
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
        }
    },
    {
        "game",
        {
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
            { real_to_fixed(33.0f), false, NULL, NULL },
        }
    },
    {
        "networking",
        {
            { real_to_fixed(3.0f), false, NULL, NULL },
            { real_to_fixed(3.0f), false, NULL, NULL },
            { real_to_fixed(3.0f), false, NULL, NULL },
            { real_to_fixed(3.0f), false, NULL, NULL },
            { real_to_fixed(3.0f), false, NULL, NULL },
        }
    },
    {
        "visibility",
        {
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(0.0f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(4.0f), false, NULL, NULL },
        }
    },
    {
        "physics",
        {
            { real_to_fixed(9.0f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(9.0f), false, physics_budget_spike_callback, physics_budget_format_callback },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
        }
    },
    {
        "sound",
        {
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(0.1f), false, NULL, NULL },
        }
    },
    {
        "effects",
        {
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(4.0f), false, NULL, NULL },
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(1.5f), false, NULL, NULL },
            { real_to_fixed(4.0f), false, NULL, NULL },
        }
    },
};

static bool g_profiler_initialized;
bool g_profiler_collection_enabled;
bool g_profiler_export_enabled;
bool g_display_profiler_pulse_rates;
long g_profile_display_type;

static c_interlocked_int32 g_ignore_deadlock_reference_count(0);
static s_profiler_globals g_profiler_globals;
c_profiler_performance_monitor g_profiler_performance_monitor;

/* ---------- static layout checks */

typedef char check_timing_report_size[(sizeof(c_profiler_timing_report) == 0x40) ? 1 : -1];
typedef char check_budget_report_size[(sizeof(c_profiler_budget_report) == 0xC0) ? 1 : -1];
typedef char check_session_timing_size[(sizeof(c_profile_session_timing) == 0xABC0) ? 1 : -1];
typedef char check_event_queue_size[(sizeof(t_event_queue<c_profile_session_timing, k_maximum_profile_session_buffers>) == 0x20360) ? 1 : -1];
typedef char check_collector_size[(sizeof(c_profile_session_collector) == 0x203C0) ? 1 : -1];
typedef char check_section_display_size[(sizeof(s_profile_section_display_data) == 0x48) ? 1 : -1];
typedef char check_display_data_size[(sizeof(c_profiler_performance_display_data) == 0xB790) ? 1 : -1];
typedef char check_session_collection_size[(sizeof(c_profiler_performance_monitor::s_profile_session_collection) == 0x20380) ? 1 : -1];
typedef char check_history_line_size[(sizeof(c_profiler_performance_monitor::s_profile_history_grid_line) == 0x90) ? 1 : -1];
typedef char check_globals_size[(sizeof(s_profiler_globals) == 0x1C6720) ? 1 : -1];
typedef char check_instance_data_size[(sizeof(s_profile_instance_data) == 120) ? 1 : -1];
typedef char check_map_data_size[(sizeof(s_profiler_map_data) == 0x13C) ? 1 : -1];
typedef char check_sampled_size[(sizeof(s_profiler_sampled_performance_data) == 0x660) ? 1 : -1];

/* ---------- public code */

long c_profiler_timing_report::total_exclusive_time(void) const
{
    return m_inclusive_time - m_child_time;
}

void c_profiler_timing_report::clear(void)
{
    unsigned __int64 * words = reinterpret_cast<unsigned __int64 *>(this);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    words[7] = 0;
}

void c_profile_session_timing::clear(void)
{
    m_active = 0;
    m_start_time = 0;
    m_end_time = 0;
    m_sample_count = 0;
    m_duration = 0;
    m_child_duration = 0;
    m_child_overhead = 0;
    m_self_overhead = 0;
    m_profiler_overhead = 0;
    m_event_count = 0;
    m_active_budget = NULL;
    m_game_tick = 0;
    XMemSet(m_section_timings.m_elements, 0, sizeof(m_section_timings.m_elements));
    XMemSet(m_budget_timing.m_elements, 0, sizeof(m_budget_timing.m_elements));
}

void c_profile_session_timing::begin_session(long session_index, long budget_index)
{
    assert_tag_debug_untracked_jul_11_2011(368, !m_active);
    m_active = 1;
    m_session_index = session_index;
    m_start_time = __mftb();
    m_sample_count = 0;
    m_duration = 0;
    m_child_duration = 0;
    m_child_overhead = 0;
    m_self_overhead = 0;
    m_active_budget = &m_budget_timing[budget_index];
    m_game_tick = saved_film_manager_get_current_tick_estimate();
}

void c_profile_session_timing::end_session(void)
{
    if (m_active)
    {
        m_active = 0;
        m_end_time = __mftb();
        m_duration = static_cast<long>(((m_end_time - m_start_time) << 16) / 49875);

        for (long i = 0; i < k_total_profile_budgets; i++)
        {
            long threshold = g_profile_budget_definitions[i].sessions[m_session_index].peak_spike_threshold;
            if (threshold > 0)
            {
                long time_value = g_profile_budget_definitions[i].sessions[m_session_index].is_inclusive ?
                    m_budget_timing[i].m_total_inclusive_time :
                    m_budget_timing[i].m_total_exclusive_time;

                if (time_value > threshold)
                {
                    m_budget_timing[i].m_spike_count = 1;
                    m_budget_timing[i].m_peak_spike_time = time_value;
                    m_budget_timing[i].m_peak_time = time_value;
                    m_budget_timing[i].m_peak_spike_tick = static_cast<short>(saved_film_manager_get_current_tick_estimate());
                    m_budget_timing[i].m_peak_spike_thread = static_cast<short>(get_current_thread_index());
                    vassert_tag_debug_untracked_jul_11_2011(409, m_budget_timing[i].m_peak_spike_thread != k_thread_unknown, "m_budget_timing[i].peak_spike_thread != k_thread_unknown");
                    if (g_profile_budget_definitions[i].sessions[m_session_index].spike_callback != NULL)
                    {
                        g_profile_budget_definitions[i].sessions[m_session_index].spike_callback(m_budget_timing[i].m_spike_data);
                    }
                }
            }
        }
    }
}

void profile_session_handle_child_session_report(c_profile_session_timing * __restrict dest, c_profile_session_timing const * __restrict src)
{
    dest->m_profiler_overhead += src->m_profiler_overhead;
    long count = s_static_array<c_profiler_budget_report, k_total_profile_budgets>::get_count();
    for (long i = 0; i < count; i++)
    {
        profiler_budget_append_report(&dest->m_budget_timing.element(i), &src->m_budget_timing.element(i));
    }
}

void profiler_budget_append_report(c_profiler_budget_report * __restrict dest, c_profiler_budget_report const * __restrict src)
{
    if (src->m_peak_spike_time > dest->m_peak_spike_time)
    {
        dest->m_inclusive_timing = src->m_inclusive_timing;
        dest->m_exclusive_timing = src->m_exclusive_timing;
        dest->m_peak_spike_tick = src->m_peak_spike_tick;
        dest->m_peak_spike_thread = src->m_peak_spike_thread;
        dest->m_spike_data = src->m_spike_data;
        dest->m_peak_spike_time = src->m_peak_spike_time;
    }

    dest->m_total_inclusive_time += src->m_total_inclusive_time;
    dest->m_total_exclusive_time += src->m_total_exclusive_time;
    dest->m_peak_time += src->m_peak_time;
    dest->m_frame_count += src->m_frame_count;
    dest->m_spike_count += src->m_spike_count;
    dest->m_sample_count += src->m_sample_count;
}

void profile_session_append_timing_data(c_profile_session_timing * __restrict dest, c_profile_session_timing const * __restrict src)
{
    assert_tag_debug_untracked_jul_11_2011(442, src);
    assert_tag_debug_untracked_jul_11_2011(443, dest);
    dest->m_active = 1;
    dest->m_start_time = (dest->m_start_time == 0) ? src->m_start_time : ((dest->m_start_time > src->m_start_time) ? src->m_start_time : dest->m_start_time);
    dest->m_end_time = (dest->m_start_time > src->m_start_time) ? dest->m_start_time : src->m_start_time;
    dest->m_sample_count++;
    dest->m_duration += src->m_duration;
    dest->m_child_duration += src->m_child_duration;
    dest->m_child_overhead += src->m_child_overhead;
    dest->m_self_overhead += src->m_self_overhead;
    dest->m_profiler_overhead += src->m_profiler_overhead;
    dest->m_game_tick = src->m_game_tick;

    for (int i = 0; i < s_static_array<c_profiler_timing_report, k_maximum_profile_definitions>::get_count(); i++)
    {
        combine_profiler_timing_reports(&dest->m_section_timings[i], &src->m_section_timings[i]);
    }
    for (int j = 0; j < s_static_array<c_profiler_budget_report, k_total_profile_budgets>::get_count(); j++)
    {
        profiler_budget_append_report(&dest->m_budget_timing[j], &src->m_budget_timing[j]);
    }
}

void combine_profiler_timing_reports(c_profiler_timing_report * __restrict dest, c_profiler_timing_report const * __restrict src)
{
    assert_decomp(dest, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler_definitions.h", 83);
    assert_decomp(src, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler_definitions.h", 84);

    bool new_peak_inclusive;
    bool new_peak_blocking;
    bool exclusive_changed;
    bool new_peak_gpu_stall;
    new_peak_inclusive = src->m_peak_inclusive_time > dest->m_peak_inclusive_time;
    exclusive_changed = src->m_peak_exclusive_time > dest->m_peak_exclusive_time;
    new_peak_blocking = src->m_peak_blocking_time > dest->m_peak_blocking_time;
    new_peak_gpu_stall = src->m_peak_gpu_stall_time > dest->m_peak_gpu_stall_time;

    dest->m_definition_index = src->m_definition_index;
    dest->m_inclusive_time += src->m_inclusive_time;
    dest->m_child_time += src->m_child_time;
    dest->m_inclusive_count += src->m_inclusive_count;
    dest->m_child_count += src->m_child_count;
    dest->m_max_inclusive_time = (dest->m_max_inclusive_time > src->m_max_inclusive_time) ? dest->m_max_inclusive_time : src->m_max_inclusive_time;
    dest->m_max_exclusive_time = (dest->m_max_exclusive_time > src->m_max_exclusive_time) ? dest->m_max_exclusive_time : src->m_max_exclusive_time;
    dest->m_call_count += src->m_call_count;
    dest->m_blocking_count += src->m_blocking_count;
    dest->m_gpu_stall_count += src->m_gpu_stall_count;
    dest->m_sample_count += src->m_sample_count;

    if (new_peak_inclusive)
    {
        dest->m_peak_inclusive_tick = src->m_peak_inclusive_tick;
        dest->m_peak_inclusive_time = src->m_peak_inclusive_time;
    }
    if (exclusive_changed)
    {
        dest->m_peak_exclusive_tick = src->m_peak_exclusive_tick;
        dest->m_peak_exclusive_time = src->m_peak_exclusive_time;
    }
    if (new_peak_blocking)
    {
        dest->m_blocking_thread = src->m_blocking_thread;
        dest->m_blocking_type = src->m_blocking_type;
        dest->m_blocking_index = src->m_blocking_index;
        dest->m_peak_blocking_tick = src->m_peak_blocking_tick;
        dest->m_peak_blocking_time = src->m_peak_blocking_time;
    }
    if (new_peak_gpu_stall)
    {
        dest->m_gpu_stall_type = src->m_gpu_stall_type;
        dest->m_peak_gpu_stall_tick = src->m_peak_gpu_stall_tick;
        dest->m_peak_gpu_stall_time = src->m_peak_gpu_stall_time;
    }
}

void c_profile_session_collector::initialize(long session_index)
{
    vassert_tag_debug_untracked_jul_11_2011(474, session_index >= 0 && session_index < k_total_profile_sessions, "invalid session index");
    m_session_index = session_index;
    m_current_profile_instance = NULL;
    m_session_queue.initialize();
    m_active_session = m_session_queue.allocate_event();
    assert_tag_debug_untracked_jul_11_2011(481, m_active_session);
}

void c_profile_session_collector::begin_session(void)
{
    vassert_tag_debug_untracked_jul_11_2011(486, !m_active, "WTF? We already have a session active");
    assert_tag_debug_untracked_jul_11_2011(487, m_active_session);
    m_active = true;
    long current_thread_index = get_current_thread_index();
    assert_tag_debug_untracked_jul_11_2011(492, current_thread_index>=0 && current_thread_index<k_registered_thread_count);
    m_parent_collector = g_profiler_globals.thread_collectors[current_thread_index].set(this);
    long previous_owner = m_owning_thread_index.set(get_current_thread_index());
    vassert_tag_debug_untracked_jul_11_2011(497, previous_owner == NONE, "this session may not be used by more than one thread.");

    if (m_parent_collector != NULL)
    {
        m_parent_timing = m_parent_collector->m_active_session;
        m_current_profile_instance = m_parent_collector->m_current_profile_instance;
    }
    else
    {
        m_parent_timing = NULL;
        m_current_profile_instance = NULL;
    }

    m_active_session->begin_session(m_session_index, m_active_budget_index);
}

void c_profile_session_collector::end_session(void)
{
    if (m_active)
    {
        assert_tag_debug_untracked_jul_11_2011(518, m_active_session);
        m_active_session->end_session();

        if (m_parent_timing != NULL)
        {
            m_parent_timing->m_child_overhead += m_active_session->m_child_overhead;
            m_parent_timing->m_self_overhead += m_active_session->m_self_overhead;
            m_parent_timing->m_child_duration += m_active_session->m_child_duration;
            m_parent_timing->add_profiler_overhead(m_active_session->m_profiler_overhead);
        }

        if (m_active_session->m_event_count > 0)
        {
            c_profile_session_timing * next_event = m_session_queue.try_to_allocate_event();
            if (next_event != NULL)
            {
                m_session_queue.queue_event(m_active_session);
                m_active_session = next_event;
                m_pending_session_count.increment();
            }
        }

        m_active = false;
        m_owning_thread_index.set(-1);
        long current_thread_index = get_current_thread_index();
        assert_tag_debug_untracked_jul_11_2011(559, current_thread_index>=0 && current_thread_index<k_registered_thread_count);
        c_profile_session_collector * previous_collector = g_profiler_globals.thread_collectors[current_thread_index].set(m_parent_collector);
        vassert_tag_debug_untracked_jul_11_2011(562, previous_collector == this, "WTF? Invalid profiler session nesting.");
        m_parent_timing = NULL;
        m_parent_collector = NULL;
    }
}

void c_profile_session_timing::add_profiler_overhead(long overhead)
{
    m_profiler_overhead += overhead;
}

void c_profile_session_collector::handle_sync_primitive_report(long thread_index, long blocking_type, s_blocking_instance_report const & report)
{
    if (m_active && m_current_profile_instance != NULL)
    {
        m_current_profile_instance->handle_sync_primitive_report(thread_index, blocking_type, report);
    }
}

void c_profile_session_collector::handle_gpu_stall_report(long stall_type, long stall_time)
{
    if (m_active && m_current_profile_instance != NULL)
    {
        m_current_profile_instance->handle_gpu_stall_report(stall_type, stall_time);
    }
}

bool c_profile_session_collector::request_published_data(c_profile_session_timing * last_timing, c_profile_session_timing * accumulated_timing, c_profile_session_timing * interval_timing)
{
    bool got_data = false;
    if (m_pending_session_count.set(0) != 0)
    {
        c_profile_session_timing * event = m_session_queue.acquire_event_chain(_event_queue_chain_order_fifo);
        if (event != NULL)
        {
            got_data = true;
            if (last_timing != NULL)
            {
                memcpy(last_timing, event, sizeof(c_profile_session_timing));
            }

            while (event != NULL)
            {
                if (accumulated_timing != NULL)
                {
                    profile_session_append_timing_data(accumulated_timing, event);
                }
                if (interval_timing != NULL)
                {
                    profile_session_append_timing_data(interval_timing, event);
                }
                event->clear();
                event = m_session_queue.release_chain_top_event(event);
            }
        }
    }
    return got_data;
}

unsigned long profiler_thread(void * parameter)
{
    if (shell_application_type() != 0)
    {
        unsigned long const k_update_interval_ms = 11;
        while (!current_thread_should_exit())
        {
            unsigned long start_time = GetTickCount();
            current_thread_update_test_functions();
            g_profiler_performance_monitor.update();
            profiler_monitor_pulse_and_session_data();
            profiler_export_update();
            unsigned long end_time = GetTickCount();
            unsigned long elapsed_time = end_time - start_time;
            if (elapsed_time < k_update_interval_ms)
            {
                sleep(k_update_interval_ms - elapsed_time);
            }
        }
    }
    return 0;
}

void profiler_monitor_pulse_and_session_data(void)
{
    if (g_profiler_export_enabled)
    {
        static unsigned long last_tick = GetTickCount();

        unsigned long current_time_ms = GetTickCount();
        unsigned long delta_ms = current_time_ms - last_tick;
        last_tick = current_time_ms;

        long pause_triggered = g_profiler_globals.session_data.pause_requested.set(0);
        if (pause_triggered)
        {
            profiler_export_debug_pulse_summary(g_profiler_globals.session_data.last_pause_game_tick, saved_film_manager_get_current_tick_estimate());
            g_profiler_globals.session_data.last_pause_game_tick = saved_film_manager_get_current_tick_estimate();
            profiler_pause_reporting();

            for (long i = 0; i < k_profiler_pulse_type_count; i++)
            {
                g_profiler_globals.pulse_data[i].pulse_count.set(0);
                g_profiler_globals.pulse_data[i].pulse_rate = 0.0f;
                g_profiler_globals.pulse_data[i].pulse_rate_samples = 0;
                g_profiler_globals.pulse_data[i].pulse_rate_sum = 0.0f;
            }

            long active_index = g_profiler_globals.session_data.active_map_data_index.peek();
        long writing_index = (active_index == 0) ? 1 : 0;
            vassert_tag_debug_untracked_jul_11_2011(725, writing_index>=0 && writing_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers), "writing_index>=0 && writing_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers)");
            g_profiler_globals.session_data.active_map_data_index.set(writing_index);
            profiler_export_current_map_and_section(saved_film_manager_get_current_tick_estimate());
        }

        if (g_profiler_globals.pulse_rate_update_enabled.peek() != 0)
        {
            unsigned long const k_pulse_interval_ms = 1000;
            g_profiler_globals.pulse_rate_elapsed_ms.add(delta_ms);
            unsigned long pulse_total_elapsed = g_profiler_globals.pulse_rate_elapsed_ms.peek();
            if (pulse_total_elapsed > k_pulse_interval_ms)
            {
                g_profiler_globals.pulse_rate_elapsed_ms.set(0);
                float elapsed_seconds;
                elapsed_seconds = static_cast<float>(static_cast<long>(pulse_total_elapsed)) / 1000.0f;
                for (long i = 0; i < k_profiler_pulse_type_count; i++)
                {
                    long count = g_profiler_globals.pulse_data[i].pulse_count.set(0);
                    g_profiler_globals.pulse_data[i].pulse_rate = static_cast<float>(count) / elapsed_seconds;
                    g_profiler_globals.pulse_data[i].pulse_rate_samples++;
                    g_profiler_globals.pulse_data[i].pulse_rate_sum += g_profiler_globals.pulse_data[i].pulse_rate;
                }
                profiler_export_debug_pulse_stats();
                profiler_export_debug_input_lag_stats();
            }
        }

        if (g_profiler_globals.sampled_data_update_enabled.peek() != 0)
        {
            unsigned long const k_sample_timeout_ms = 1000;
            g_profiler_globals.sampled_data_elapsed_ms.add(delta_ms);
            unsigned long sample_ms = g_profiler_globals.sampled_data_elapsed_ms.peek();
            if (sample_ms > k_sample_timeout_ms)
            {
                s_profiler_sampled_performance_data * sampled_data = profiler_try_and_get_sampled_performance_data();
                if (sampled_data != NULL)
                {
                    if (g_profiler_globals.sampled_data.valid)
                    {
                        profiler_export_sampled_performance_data(&g_profiler_globals.sampled_data.data);
                        g_profiler_globals.sampled_data_elapsed_ms.set(0);
                        g_profiler_globals.sampled_data.valid = false;
                    }
                    profiler_release_sampled_performance_data();
                }
            }
        }
    }
}

void profiler_begin_session_internal(long session_index)
{
    vassert_tag_debug_untracked_jul_11_2011(858, session_index >= 0 && session_index < k_total_profile_sessions, "invalid session index");
    if (g_profiler_initialized)
    {
        g_profiler_globals.session_collectors[session_index].begin_session();
    }
}

void profiler_end_session_internal(long session_index)
{
    vassert_tag_debug_untracked_jul_11_2011(868, session_index >= 0 && session_index < k_total_profile_sessions, "invalid session index");
    if (g_profiler_initialized)
    {
        g_profiler_globals.session_collectors[session_index].end_session();
    }
}

void profiler_notify_blocking_time_internal(long thread_index, long blocking_type, s_blocking_instance_report const & report)
{
    c_profile_session_collector * collector;
    if (g_profiler_initialized)
    {
        long current_thread_index = get_current_thread_index();
        assert_tag_debug_untracked_jul_11_2011(884, current_thread_index>=0 && current_thread_index<k_registered_thread_count);
        collector = g_profiler_globals.thread_collectors[current_thread_index].peek();
        if (collector != NULL)
        {
            collector->handle_sync_primitive_report(thread_index, blocking_type, report);
        }
    }
}

void profiler_notify_gpu_stall_time(long stall_type, float stall_time_ms)
{
    c_profile_session_collector * collector;
    if (g_profiler_initialized)
    {
        long current_thread_index = get_current_thread_index();
        assert_tag_debug_untracked_jul_11_2011(901, current_thread_index>=0 && current_thread_index<k_registered_thread_count);
        collector = g_profiler_globals.thread_collectors[current_thread_index].peek();
        if (collector != NULL)
        {
            collector->handle_gpu_stall_report(stall_type, real_to_fixed(stall_time_ms));
        }
    }
}

long real_to_fixed(float value)
{
    long result = static_cast<long>(value * 65536.0f);
    return result;
}

char const * get_profile_session_name(long session_index)
{
    vassert_tag_debug_untracked_jul_11_2011(913, session_index >= 0 && session_index < k_total_profile_sessions, "session_index>=0 && session_index<k_total_profile_sessions");
    return k_profile_session_names[session_index];
}

void c_profiler_performance_monitor::initialize(void)
{
    m_last_update_ticks = __mftb();
    m_last_collection_ticks = __mftb();
    m_last_game_tick = saved_film_manager_get_current_tick_estimate();

    for (unsigned long i = 0; i < k_total_profile_sessions; i++)
    {
        m_session_collections[i].m_has_data = false;
        m_session_collections[i].m_has_new_data = false;
        m_session_collections[i].m_update_count = 0;
        m_session_collections[i].m_last_timing.clear();
        m_session_collections[i].m_interval_timing.clear();
        m_session_collections[i].m_accumulated_timing.clear();
    }

    for (unsigned long i = 0; i < k_maximum_display_data_buffers; i++)
    {
        m_sortable_display_data[i].clear();
    }

    m_private_sorted_sesson_index = 0;
    m_public_sorted_sesson_index = 1;
    memset(m_history_grid_line, -1, sizeof(m_history_grid_line));
    m_history_write_index.set(0);
    m_history_count.set(0);
    m_display_enabled = false;
    m_display_frozen = false;
    m_display_session.set(0);
    m_sort_method.set(0);
    m_update_type.set(0);
    m_display_attribute.set(0);
    m_layout_type.set(0);
    m_timings_scroll.set(0);
    m_collect_immediately.set(0);
    m_spike_threshold = 10.0f;
    m_saved_debug_game_speed = 0.0f;
    m_saved_film_playback_speed = 0.0f;
}

void c_profiler_performance_display_data::clear(void)
{
    m_valid = false;
    m_start_time = 0;
    m_end_time = 0;
    m_session_index = NONE;
    m_duration = 0;
    m_child_duration = 0;
    m_child_overhead = 0;
    m_self_overhead = 0;
    m_profiler_overhead = 0;
    XMemSet(m_section_display_data.get_elements(), 0, m_section_display_data.get_total_element_size());
}

void c_profiler_performance_monitor::reset_accumulated_data(void)
{
    for (unsigned long i = 0; i < k_total_profile_sessions; i++)
    {
        m_session_collections[i].m_accumulated_timing.clear();
    }
    m_last_update_ticks = __mftb();
    m_last_game_tick = saved_film_manager_get_current_tick_estimate();
}

void c_profiler_performance_monitor::update(void)
{
    __int64 sample_time = __mftb();
    float frame_elapsed_ms = static_cast<float>(static_cast<double>(sample_time - m_last_update_ticks) / 49875.0);
    float collection_elapsed = static_cast<float>(static_cast<double>(sample_time - m_last_collection_ticks) / 49875.0);
    long display_session = m_display_session.peek();
    long paused_display = m_display_frozen;
    long metric = m_display_attribute.peek();
    long sort_order = m_sort_method.peek();
    long display_update_type = m_update_type.peek();

    if (paused_display)
    {
        for (unsigned long i = 0; i < k_total_profile_sessions; i++)
        {
            g_profiler_globals.session_collectors[i].request_published_data(NULL, NULL, NULL);
        }
    }
    else
    {
        for (unsigned long i = 0; i < k_total_profile_sessions; i++)
        {
            c_profile_session_timing * accumulated_timing = NULL;
            c_profile_session_timing * interval_timing = NULL;
            if (display_update_type == 0)
            {
                accumulated_timing = &m_session_collections[i].m_interval_timing;
                interval_timing = &m_session_collections[i].m_last_timing;
            }
            else if (display_update_type == 1)
            {
                accumulated_timing = &m_session_collections[i].m_last_timing;
                interval_timing = NULL;
            }
            else
            {
                accumulated_timing = NULL;
                interval_timing = &m_session_collections[i].m_last_timing;
            }

            bool received_data = g_profiler_globals.session_collectors[i].request_published_data(
                accumulated_timing,
                interval_timing,
                &m_session_collections[i].m_accumulated_timing);
            if (display_update_type == 0)
            {
                m_session_collections[i].m_has_data |= received_data;
            }
            else
            {
                m_session_collections[i].m_has_new_data |= received_data;
            }
            if (received_data)
            {
                m_session_collections[i].m_update_count++;
            }
        }
    }

    float collect_interval_ms = 1000.0f * static_cast<float>(g_profiler_collection_interval);
    if (collection_elapsed > collect_interval_ms)
    {
        m_last_collection_ticks = __mftb();
        if (display_update_type != 0)
        {
            for (unsigned long i = 0; i < k_total_profile_sessions; i++)
            {
                if (m_session_collections[i].m_has_new_data)
                {
                    m_session_collections[i].m_interval_timing = m_session_collections[i].m_last_timing;
                    m_session_collections[i].m_last_timing.clear();
                    m_session_collections[i].m_has_data = true;
                    m_session_collections[i].m_has_new_data = false;
                }
            }
        }
    }

    vassert_tag_debug_untracked_jul_11_2011(1065, m_private_sorted_sesson_index >=0 && m_private_sorted_sesson_index< NUMBEROF(m_sortable_display_data), "m_private_sorted_sesson_index >=0 && m_private_sorted_sesson_index< NUMBEROF(m_sortable_display_data)");
    vassert_tag_debug_untracked_jul_11_2011(1066, m_public_sorted_sesson_index >=0 && m_public_sorted_sesson_index< NUMBEROF(m_sortable_display_data), "m_public_sorted_sesson_index >=0 && m_public_sorted_sesson_index< NUMBEROF(m_sortable_display_data)");
    vassert_tag_debug_untracked_jul_11_2011(1067, m_private_sorted_sesson_index != m_public_sorted_sesson_index, "m_private_sorted_sesson_index != m_public_sorted_sesson_index");
    vassert_tag_debug_untracked_jul_11_2011(1068, display_session >=0 && display_session< NUMBEROF(m_session_collections), "display_session >=0 && display_session< NUMBEROF(m_session_collections)");

    long collect_immediately = m_timings_scroll.set(0);
    if (m_session_collections[display_session].m_has_data || collect_immediately)
    {
        m_sortable_display_data[m_private_sorted_sesson_index].refresh(
            m_session_collections[display_session].m_interval_timing,
            display_session,
            sort_order,
            metric);

        long history_index = m_history_write_index.peek();
        history_index = static_cast<unsigned long>(history_index + 1) % NUMBEROF(m_history_grid_line);
        vassert_tag_debug_untracked_jul_11_2011(1086, history_index>=0 && history_index<NUMBEROF(m_history_grid_line), "history_index>=0 && history_index<NUMBEROF(m_history_grid_line)");

        s_profile_history_grid_line * history_line = &m_history_grid_line[history_index];
        history_line->max_value = 0.0f;
        history_line->sort_method = static_cast<short>(metric);
        history_line->display_session = static_cast<short>(display_session);
        history_line->attribute = static_cast<short>(sort_order);
        history_line->peak_def_index = NONE;
        history_line->game_tick = m_session_collections[display_session].m_interval_timing.m_game_tick;

        for (long i = 0; i < NUMBEROF(history_line->entries); i++)
        {
            history_line->entries[i].definition_index = m_sortable_display_data[m_private_sorted_sesson_index].m_section_display_data[i].definition_index;
            history_line->entries[i].value = fixed_to_real(m_sortable_display_data[m_private_sorted_sesson_index].m_section_display_data[i].sort_key);
            if (history_line->entries[i].value > history_line->max_value)
            {
                history_line->max_value = history_line->entries[i].value;
                history_line->peak_def_index = static_cast<short>(history_line->entries[i].definition_index);
                history_line->m_timing = m_sortable_display_data[m_private_sorted_sesson_index].m_section_display_data[i].report;
            }
        }

        long history_count = m_history_count.peek();
        history_count = (history_count + 1 > 89) ? 89 : (history_count + 1);
        if (critical_section_try_and_enter_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(60)]))
        {
            xchg(m_private_sorted_sesson_index, m_public_sorted_sesson_index);
            m_history_write_index.set(history_index);
            m_history_count.set(history_count);
            critical_section_leave_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(60)], static_cast<e_critical_section_recursive>(0));
        }

        m_session_collections[display_session].m_has_data = false;
    }

    if (!paused_display)
    {
        float reporting_interval = 1000.0f * static_cast<float>(g_profiler_reporting_interval);
        long collect_immediately_now = m_collect_immediately.set(0);
        if (collect_immediately_now || frame_elapsed_ms > reporting_interval)
        {
            report_spikes(frame_elapsed_ms);
            reset_accumulated_data();
        }
    }
}

void c_profiler_performance_monitor::report_spikes(float threshold_ms)
{
    s_profiler_map_data const * profile_map_data = profiler_get_map_data();
    long current_tick = saved_film_manager_get_current_tick_estimate();
    c_static_string<256> saved_film_name;
    c_static_string<1024> inclusive_text;
    c_static_string<1024> exclusive_str;

    for (unsigned long session_index = 0; session_index < k_total_profile_sessions; session_index++)
    {
        c_profile_session_timing const * session_data = &m_session_collections[session_index].m_accumulated_timing;
        long budget_count = s_static_array<c_profiler_budget_report, k_total_profile_budgets>::get_count();
        for (long budget_index = 0; budget_index < budget_count; budget_index++)
        {
            c_profiler_budget_report const * budget = &session_data->m_budget_timing[budget_index];
            if (budget->m_inclusive_timing.m_call_count > 0 && budget->m_spike_count > 0)
            {
                s_profiling_vtable const * budget_def = &g_profile_budget_definitions[budget_index];
                if (budget_def->sessions[session_index].peak_spike_threshold > 0)
                {
                    char title_text[64] = "";
                    char detail_text[256] = "";
                    if (budget_def->sessions[session_index].format_callback != NULL)
                    {
                        char const * title = "";
                        budget_def->sessions[session_index].format_callback(budget->m_spike_data, &title, detail_text, sizeof(detail_text));
                        for (unsigned long i = 0; i < sizeof(detail_text); i++)
                        {
                            if (detail_text[i] == ',')
                            {
                                detail_text[i] = ';';
                            }
                        }
                        if (title != NULL)
                        {
                            csnzprintf(title_text, sizeof(title_text), "%s", title);
                            for (unsigned long i = 0; i < sizeof(title_text); i++)
                            {
                                if (title_text[i] == ',')
                                {
                                    title_text[i] = ';';
                                }
                            }
                        }
                    }

                    saved_film_name.set("no_film_available");
                    saved_film_manager_get_current_film_name(&saved_film_name);
                    budget_string_from_timing_report(budget->m_inclusive_timing, inclusive_text);
                    budget_string_from_timing_report(budget->m_exclusive_timing, exclusive_str);

                    s_profile_definition const * peak_def = NULL;
                    if (budget->m_inclusive_timing.m_definition_index != NONE)
                    {
                        peak_def = profiler_get_definition_internal(budget->m_exclusive_timing.m_definition_index);
                    }

                    profiler_export_io_message(
                        "spke, %i, %s, %s, %6.02f, %s, %s, %s, TOTALS, %d, %d, %8.02f, %d, %8.02f, %d, %8.02f, SPIKE, %s, SECTION, %s, %s, %i, %s, GAME, %X,%X, %s, %s, %s, %s, %s, %s, %s, %i, %i, %i, %i, %i, %s, %6.02f, %6.02f, ",
                        static_cast<long>(budget->m_peak_spike_tick),
                        budget_def->name,
                        get_profile_session_name(session_index),
                        fixed_to_real(budget_def->sessions[session_index].peak_spike_threshold),
                        get_registered_thread_name(budget->m_peak_spike_thread),
                        title_text,
                        detail_text,
                        m_last_game_tick,
                        current_tick,
                        threshold_ms,
                        budget->m_sample_count,
                        budget_def->sessions[session_index].is_inclusive ?
                            fixed_to_real(budget->m_total_inclusive_time) :
                            fixed_to_real(budget->m_total_exclusive_time),
                        budget->m_spike_count,
                        fixed_to_real(budget->m_peak_time),
                        inclusive_text.get_string(),
                        (peak_def != NULL) ? peak_def->name : "",
                        (peak_def != NULL) ? peak_def->file : "",
                        (peak_def != NULL) ? peak_def->line : 0,
                        exclusive_str.get_string(),
                        (profile_map_data->game_info.m_game_id >> 32) & 0x00000000FFFFFFFFULL,
                        profile_map_data->game_info.m_game_id & 0x00000000FFFFFFFFULL,
                        netdebug_get_sessionid(),
                        saved_film_name.get_string(),
                        profile_map_data->game_info.m_map_name,
                        profile_map_data->section_name.get_string(),
                        get_game_engine_name(profile_map_data->game_engine_index),
                        get_game_difficulty_name(static_cast<short>(profile_map_data->campaign_difficulty)),
                        version_get_build_identifier_string(),
                        profile_map_data->map_minor_version,
                        g_profiler_globals.player_and_machine_data.local_players.peek(),
                        g_profiler_globals.player_and_machine_data.total_players.peek(),
                        g_profiler_globals.player_and_machine_data.local_machine_index.peek(),
                        g_profiler_globals.player_and_machine_data.machine_count.peek(),
                        g_profiler_globals.player_and_machine_data.is_client.peek() ? "Host" : "Client",
                        profiler_estimate_pulse_rate(k_profiler_pulse_game_update),
                        profiler_estimate_pulse_rate(k_profiler_pulse_game_render));
                }
            }
        }
    }
}

float fixed_to_real(long value)
{
    float result = static_cast<float>(value) / 65536.0f;
    return result;
}

bool saved_film_manager_get_current_film_name(c_static_string<256> * out_name)
{
    return false;
}

s_profile_definition const * profiler_get_definition_internal(long definition_index)
{
    s_profile_definition const * result = NULL;
    if (g_profiler_initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(808, definition_index>= 0 && definition_index<g_profiler_globals.registered_definition_count.peek());
        result = &g_profiler_globals.registered_definitions[definition_index];
    }
    return result;
}

void budget_string_from_timing_report(c_profiler_timing_report const & report, c_static_string<1024> & out_string)
{
    char const * blocking_name = "(n/a)";
    char const * wait_section_name = "(n/a)";
    char const * wait_thread_name = "(n/a)";
    if (report.m_peak_blocking_time > 0)
    {
        blocking_name = get_sync_primitive_name(report.m_blocking_thread, report.m_blocking_type);
        if (report.m_peak_blocking_tick != NONE)
        {
            wait_section_name = profiler_get_definition_name(report.m_peak_blocking_tick);
        }
        if (report.m_blocking_index != NONE)
        {
            wait_thread_name = get_registered_thread_name(report.m_blocking_index);
        }
    }

    char const * gpu_stall_name = "(n/a)";
    char const * stall_section_name = "(n/a)";
    if (report.m_peak_gpu_stall_time > 0)
    {
        gpu_stall_name = rasterizer_profile_get_stall_name(report.m_gpu_stall_type);
        stall_section_name = profiler_get_definition_name(report.m_peak_gpu_stall_tick);
    }

    char const * max_inclusive_name = "(n/a)";
    char const * peak_excl_name = "(n/a)";
    if (report.m_peak_inclusive_tick != NONE)
    {
        max_inclusive_name = profiler_get_definition_name(report.m_peak_inclusive_tick);
    }
    if (report.m_peak_exclusive_tick != NONE)
    {
        peak_excl_name = profiler_get_definition_name(report.m_peak_exclusive_tick);
    }

    out_string.print(
        "%i, %6.02f, %i, %6.02f, %6.02f, %s, %6.02f, %s, %i, %6.02f, %6.02f, %s, %s, %s, %i, %6.02f, %6.02f, %s, %s",
        static_cast<long>(report.m_call_count),
        fixed_to_real(report.m_inclusive_time),
        static_cast<long>(report.m_blocking_count),
        fixed_to_real(report.m_child_time),
        fixed_to_real(report.m_peak_inclusive_time),
        max_inclusive_name,
        fixed_to_real(report.m_peak_exclusive_time),
        peak_excl_name,
        static_cast<long>(report.m_gpu_stall_count),
        fixed_to_real(report.m_inclusive_count),
        fixed_to_real(report.m_peak_blocking_time),
        blocking_name,
        wait_section_name,
        wait_thread_name,
        static_cast<long>(report.m_sample_count),
        fixed_to_real(report.m_child_count),
        fixed_to_real(report.m_peak_gpu_stall_time),
        gpu_stall_name,
        stall_section_name);
}

void c_profiler_performance_monitor::display_enable(bool enable)
{
    m_display_enabled = enable;
    if (enable)
    {
        m_timings_scroll.set(1);
    }
    profiler_enable(enable);
}

void c_profiler_performance_monitor::display_freeze_toggle(void)
{
    if (m_display_enabled)
    {
        m_display_frozen = !m_display_frozen;
        if (!m_display_frozen)
        {
            m_timings_scroll.set(1);
        }

        if (m_display_frozen)
        {
            m_saved_debug_game_speed = debug_game_speed;
            m_saved_film_playback_speed = saved_film_manager_get_playback_game_speed();
            debug_game_speed = 0.0f;
            saved_film_manager_set_playback_game_speed(0.0f);
        }
        else
        {
            if (debug_game_speed == 0.0f)
            {
                debug_game_speed = m_saved_debug_game_speed;
            }
            if (saved_film_manager_get_playback_game_speed() == 0.0f)
            {
                saved_film_manager_set_playback_game_speed(m_saved_film_playback_speed);
            }
        }
    }
}

bool saved_film_manager_set_playback_game_speed(float speed)
{
    return false;
}

c_synchronized_int32 & c_synchronized_int32::operator=(long value)
{
    set(value);
    return *this;
}

void c_profiler_performance_monitor::display_session_cycle(long delta)
{
    if (m_display_enabled)
    {
        long value = static_cast<long>(m_display_session) + delta;
        if (value >= k_total_profile_sessions)
        {
            value = 0;
        }
        if (value < 0)
        {
            value = k_total_profile_sessions - 1;
        }
        m_display_session = value;
        m_timings_scroll.set(1);
    }
}

void c_profiler_performance_monitor::display_sort_method_cycle(long delta)
{
    if (m_display_enabled)
    {
        long value = static_cast<long>(m_display_attribute) + delta;
        if (value >= 9)
        {
            value = 0;
        }
        if (value < 0)
        {
            value = 8;
        }
        m_display_attribute = value;
        m_timings_scroll.set(1);
    }
}

void c_profiler_performance_monitor::display_attribute_cycle(long delta)
{
    if (m_display_enabled)
    {
        long value = static_cast<long>(m_sort_method) + delta;
        if (value >= k_total_profile_budgets)
        {
            value = 0;
        }
        if (value < 0)
        {
            value = k_total_profile_budgets - 1;
        }
        m_sort_method = value;
        m_timings_scroll.set(1);
    }
}

void c_profiler_performance_monitor::display_update_type_cycle(long delta)
{
    if (m_display_enabled)
    {
        long value = static_cast<long>(m_update_type) + delta;
        if (value >= 3)
        {
            value = 0;
        }
        if (value < 0)
        {
            value = static_cast<long>(m_update_type) - 1;
        }
        m_update_type = value;
        m_timings_scroll.set(1);
    }
}

void c_profiler_performance_monitor::display_layout_type_cycle(long delta)
{
    if (m_display_enabled)
    {
        long value = static_cast<long>(m_layout_type) + delta;
        if (value >= 4)
        {
            value = 0;
        }
        if (value < 0)
        {
            value = static_cast<long>(m_layout_type) - 1;
        }
        m_layout_type = value;
        m_timings_scroll.set(1);
    }
}

void c_profiler_performance_monitor::display_timings_scroll(long delta)
{
}

void c_profiler_performance_monitor::gather_budgets_data(s_profiler_performance_budgets_data * data)
{
    data->budgets.set_memory(0);
    if (critical_section_try_and_enter_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(60)]))
    {
        c_profiler_performance_display_data * display = &m_sortable_display_data[m_public_sorted_sesson_index];
        for (long i = 0; i < k_total_profile_budgets; i++)
        {
            data->budgets[i] = display->m_budget_display_data[i];
        }
        critical_section_leave_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(60)], static_cast<e_critical_section_recursive>(0));
    }
}

bool sortable_display_data_comparison_function(void const * a, void const * b, void const * context)
{
    s_profile_section_display_data const * element_a = static_cast<s_profile_section_display_data const *>(a);
    s_profile_section_display_data const * element_b = static_cast<s_profile_section_display_data const *>(b);
    if (element_a->sort_key > element_b->sort_key)
    {
        return false;
    }
    else if (element_a->sort_key < element_b->sort_key)
    {
        return true;
    }
    if (element_a->report.m_inclusive_time > element_b->report.m_inclusive_time)
    {
        return false;
    }
    else if (element_a->report.m_inclusive_time < element_b->report.m_inclusive_time)
    {
        return true;
    }
    return false;
}

void c_profiler_performance_display_data::refresh(c_profile_session_timing const & source_session, long display_session, long sort_method, long attribute)
{
    assert_tag_debug_untracked_jul_11_2011(1502, m_section_display_data.get_count() == source_session.m_section_timings.get_count());
    m_start_time = source_session.m_start_time;
    m_end_time = source_session.m_end_time;
    m_session_index = static_cast<long>(source_session.m_sample_count);
    m_duration = source_session.m_duration;
    m_child_duration = source_session.m_child_duration;
    m_child_overhead = source_session.m_child_overhead;
    m_self_overhead = source_session.m_self_overhead;
    m_profiler_overhead = source_session.m_profiler_overhead;
    m_section_count = 0;

    for (long i = 0; i < s_static_array<s_budget_display_data, k_total_profile_budgets>::get_count(); i++)
    {
        vassert_tag_debug_untracked_jul_11_2011(1517, i >= 0 && i < k_total_profile_budgets, "invalid budget index");
        float inclusive_time = fixed_to_real(source_session.m_budget_timing.element(i).m_total_inclusive_time);
        float exclusive_time = fixed_to_real(source_session.m_budget_timing.element(i).m_total_exclusive_time);
        float budget = fixed_to_real(g_profile_budget_definitions[i].sessions[display_session].peak_spike_threshold);
        float sample_scale = (static_cast<float>(source_session.m_budget_timing.element(i).m_sample_count) > 1.0f) ? static_cast<float>(source_session.m_budget_timing.element(i).m_sample_count) : 1.0f;
        inclusive_time /= sample_scale;
        exclusive_time /= sample_scale;
        float selected_time = g_profile_budget_definitions[i].sessions[display_session].is_inclusive ? inclusive_time : exclusive_time;
        m_budget_display_data[i].inclusive_ms = inclusive_time;
        m_budget_display_data[i].exclusive_ms = exclusive_time;
        m_budget_display_data[i].percent_of_budget = (budget > 0.0001f) ? (selected_time * 100.0f / budget) : 0.0f;
    }

    for (long j = 0; j < s_static_array<s_profile_section_display_data, k_maximum_profile_definitions>::get_count(); j++)
    {
        s_profile_section_display_data * entry = &m_section_display_data[m_section_count];
        c_profiler_timing_report const * timing = &source_session.m_section_timings[j];
        if (timing->m_call_count > 0)
        {
            s_profile_definition const * def = profiler_get_definition_internal(timing->m_definition_index);
            if ((sort_method == 0 || def->budget_index == sort_method) && def->active != 0 || def->budget_index == 1)
            {
                entry->report = *timing;
                entry->definition_index = timing->m_definition_index;
                entry->sort_key = 0;
                m_section_count++;
            }
        }
    }

    switch (attribute)
    {
    case 0:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.m_inclusive_time;
        }
        break;
    case 1:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.total_exclusive_time();
        }
        break;
    case 2:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.m_max_inclusive_time;
        }
        break;
    case 3:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.m_max_exclusive_time;
        }
        break;
    case 5:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = (m_section_display_data[i].report.m_peak_blocking_tick == m_section_display_data[i].definition_index) ? m_section_display_data[i].report.m_peak_blocking_time : 0;
        }
        break;
    case 4:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.m_inclusive_count;
        }
        break;
    case 7:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = (m_section_display_data[i].report.m_peak_gpu_stall_tick == m_section_display_data[i].definition_index) ? m_section_display_data[i].report.m_peak_gpu_stall_time : 0;
        }
        break;
    case 6:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = m_section_display_data[i].report.m_child_count;
        }
        break;
    case 8:
        for (long i = 0; i < m_section_count; i++)
        {
            m_section_display_data[i].sort_key = static_cast<long>(m_section_display_data[i].report.m_call_count);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1627, "unreachable");
        break;
    }

    m_section_display_data.sort_range(m_section_count, sortable_display_data_comparison_function, NULL);
    m_valid = true;
}

void c_profile_instance::begin(void)
{
    if (g_profiler_initialized && g_profiler_collection_enabled)
    {
        __int64 start_time = __mftb();
        vassert_tag_debug_untracked_jul_11_2011(1647, reinterpret_cast<s_profile_instance_data *>(this)->definition_index != NONE, "invalid definition index");
        vassert_tag_debug_untracked_jul_11_2011(1648, !reinterpret_cast<s_profile_instance_data *>(this)->active, "we can't be active already.");
        long thread_index = get_current_thread_index();
        if (thread_index == k_thread_unknown)
        {
            return;
        }
        reinterpret_cast<s_profile_instance_data *>(this)->session_collector = g_profiler_globals.thread_collectors[thread_index].peek();
            if (reinterpret_cast<s_profile_instance_data *>(this)->session_collector != NULL)
            {
                reinterpret_cast<s_profile_instance_data *>(this)->parent_session = reinterpret_cast<s_profile_instance_data *>(this)->session_collector->get_session_timing_record();
                if (reinterpret_cast<s_profile_instance_data *>(this)->parent_session != NULL)
                {
                    reinterpret_cast<s_profile_instance_data *>(this)->active_report = &reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_section_timings[reinterpret_cast<s_profile_instance_data *>(this)->definition_index];
                    if (reinterpret_cast<s_profile_instance_data *>(this)->active_report != NULL)
                    {
                        reinterpret_cast<s_profile_instance_data *>(this)->report.clear();
                        reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_index = reinterpret_cast<s_profile_instance_data *>(this)->session_collector->get_active_budget_index();
                        reinterpret_cast<s_profile_instance_data *>(this)->start_time = start_time;
                        reinterpret_cast<s_profile_instance_data *>(this)->report.m_definition_index = reinterpret_cast<s_profile_instance_data *>(this)->definition_index;
                        s_profile_definition const * section_definition = profiler_get_definition_internal(reinterpret_cast<s_profile_instance_data *>(this)->definition_index);
                        reinterpret_cast<s_profile_instance_data *>(this)->blocking_time = 0;
                        reinterpret_cast<s_profile_instance_data *>(this)->gpu_stall_time = 0;
                        reinterpret_cast<s_profile_instance_data *>(this)->parent_instance = reinterpret_cast<s_profile_instance_data *>(this)->session_collector->set_current_profile_instance(this);

                        if (section_definition->budget_index != 0 && section_definition->budget_index != reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_index)
                        {
                            reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_index = reinterpret_cast<s_profile_instance_data *>(this)->session_collector->set_active_budget_index(section_definition->budget_index);
                            reinterpret_cast<s_profile_instance_data *>(this)->switched_budget = 1;
                            reinterpret_cast<s_profile_instance_data *>(this)->current_budget_report = &reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_budget_timing[section_definition->budget_index];
                            reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_report = reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_active_budget;
                            reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_active_budget = reinterpret_cast<s_profile_instance_data *>(this)->current_budget_report;
                        }
                        else
                        {
                            reinterpret_cast<s_profile_instance_data *>(this)->switched_budget = 0;
                            reinterpret_cast<s_profile_instance_data *>(this)->current_budget_report = reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_active_budget;
                            reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_report = reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_active_budget;
                        }

                        reinterpret_cast<s_profile_instance_data *>(this)->active_report->m_definition_index = reinterpret_cast<s_profile_instance_data *>(this)->definition_index;
                        __int64 end_time = __mftb();
                        long begin_overhead = static_cast<long>(((end_time - start_time) << 16) / 49875);
                        reinterpret_cast<s_profile_instance_data *>(this)->parent_session->add_profiler_overhead(begin_overhead);
                        reinterpret_cast<s_profile_instance_data *>(this)->active = 1;
                    }
                }
            }
    }
}

long c_profile_session_collector::set_active_budget_index(long budget_index)
{
    long previous = m_active_budget_index;
    m_active_budget_index = budget_index;
    return previous;
}

long c_profile_session_collector::get_active_budget_index(void) const
{
    return m_active_budget_index;
}

c_profile_instance * c_profile_session_collector::set_current_profile_instance(c_profile_instance * instance)
{
    c_profile_instance * previous = m_current_profile_instance;
    m_current_profile_instance = instance;
    return previous;
}

c_profile_session_timing * c_profile_session_collector::get_session_timing_record(void)
{
    return m_active_session;
}

void c_profile_instance::end(void)
{
    if (reinterpret_cast<s_profile_instance_data *>(this)->active)
    {
        vassert_tag_debug_untracked_jul_11_2011(1730, reinterpret_cast<s_profile_instance_data *>(this)->active_report, "m_active_report");
        __int64 end_time = __mftb();
        s_profile_instance_data * parent_data = NULL;
        if (reinterpret_cast<s_profile_instance_data *>(this)->parent_instance != NULL)
        {
            parent_data = reinterpret_cast<s_profile_instance_data *>(reinterpret_cast<s_profile_instance_data *>(this)->parent_instance);
        }

        long calling_thread = get_current_thread_index();
        vassert_tag_debug_untracked_jul_11_2011(1742, reinterpret_cast<s_profile_instance_data *>(this)->parent_session, "m_parent_session");
        if (calling_thread == k_thread_unknown)
        {
            return;
        }
        long instance_time = static_cast<long>(((end_time - reinterpret_cast<s_profile_instance_data *>(this)->start_time) << 16) / 49875);
        reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_event_count++;
        reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_child_overhead += reinterpret_cast<s_profile_instance_data *>(this)->blocking_time;
        reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_self_overhead += reinterpret_cast<s_profile_instance_data *>(this)->gpu_stall_time;
        reinterpret_cast<s_profile_instance_data *>(this)->active = 0;
        reinterpret_cast<s_profile_instance_data *>(this)->session_collector->set_current_profile_instance(reinterpret_cast<s_profile_instance_data *>(this)->parent_instance);

        reinterpret_cast<s_profile_instance_data *>(this)->report.m_call_count = 1;
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_inclusive_time = instance_time;
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_max_inclusive_time = instance_time;
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_max_exclusive_time = instance_time - reinterpret_cast<s_profile_instance_data *>(this)->report.m_child_time;

        if (parent_data != NULL)
        {
            parent_data->report.m_blocking_count++;
            parent_data->report.m_child_time += instance_time;
            parent_data->report.m_sample_count += reinterpret_cast<s_profile_instance_data *>(this)->report.m_sample_count;
            parent_data->report.m_child_count += reinterpret_cast<s_profile_instance_data *>(this)->report.m_child_count;
            parent_data->report.m_gpu_stall_count += reinterpret_cast<s_profile_instance_data *>(this)->report.m_gpu_stall_count;
            parent_data->report.m_inclusive_count += reinterpret_cast<s_profile_instance_data *>(this)->report.m_inclusive_count;
        }

        combine_profiler_timing_reports(reinterpret_cast<s_profile_instance_data *>(this)->active_report, &reinterpret_cast<s_profile_instance_data *>(this)->report);
        if (reinterpret_cast<s_profile_instance_data *>(this)->switched_budget)
        {
            profiler_budget_handle_inclusive_timing_report(reinterpret_cast<s_profile_instance_data *>(this)->current_budget_report, &reinterpret_cast<s_profile_instance_data *>(this)->report);
            reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_active_budget = reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_report;
            reinterpret_cast<s_profile_instance_data *>(this)->session_collector->set_active_budget_index(reinterpret_cast<s_profile_instance_data *>(this)->previous_budget_index);
        }
        else
        {
            profiler_budget_handle_exclusive_timing_report(reinterpret_cast<s_profile_instance_data *>(this)->current_budget_report, &reinterpret_cast<s_profile_instance_data *>(this)->report);
        }

        if (parent_data != NULL)
        {
            if (instance_time > parent_data->report.m_peak_inclusive_time)
            {
                parent_data->report.m_peak_inclusive_time = instance_time;
                parent_data->report.m_peak_inclusive_tick = static_cast<short>(reinterpret_cast<s_profile_instance_data *>(this)->definition_index);
            }
            if (reinterpret_cast<s_profile_instance_data *>(this)->report.m_max_exclusive_time > parent_data->report.m_peak_exclusive_time)
            {
                parent_data->report.m_peak_exclusive_time = reinterpret_cast<s_profile_instance_data *>(this)->report.m_max_exclusive_time;
                parent_data->report.m_peak_exclusive_tick = static_cast<short>(reinterpret_cast<s_profile_instance_data *>(this)->definition_index);
            }
            if (reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_time > parent_data->report.m_peak_gpu_stall_time)
            {
                parent_data->report.m_peak_gpu_stall_time = reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_time;
                parent_data->report.m_gpu_stall_type = reinterpret_cast<s_profile_instance_data *>(this)->report.m_gpu_stall_type;
                parent_data->report.m_peak_gpu_stall_tick = reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_tick;
            }
            if (reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_time > parent_data->report.m_peak_blocking_time)
            {
                parent_data->report.m_peak_blocking_time = reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_time;
                parent_data->report.m_blocking_thread = reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_thread;
                parent_data->report.m_blocking_type = reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_type;
                parent_data->report.m_blocking_index = reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_index;
                parent_data->report.m_peak_blocking_tick = reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_tick;
            }
        }

            reinterpret_cast<s_profile_instance_data *>(this)->parent_session->m_child_duration += reinterpret_cast<s_profile_instance_data *>(this)->report.m_max_exclusive_time;
            __int64 finish_time = __mftb();
            long overhead = static_cast<long>(((finish_time - end_time) << 16) / 49875);
            reinterpret_cast<s_profile_instance_data *>(this)->parent_session->add_profiler_overhead(overhead);
    }
}

void profiler_budget_handle_inclusive_timing_report(c_profiler_budget_report * __restrict budget, c_profiler_timing_report const * __restrict report)
{
    assert_decomp(budget, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler_definitions.h", 183);
    assert_decomp(report, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\profiler\\profiler_definitions.h", 184);
    long exclusive_time = report->total_exclusive_time();
    combine_profiler_timing_reports(&budget->m_inclusive_timing, report);
    copy_profiler_timing_report_if_greater(&budget->m_exclusive_timing, report);
    budget->m_sample_count = 1;
    budget->m_frame_count++;
    budget->m_total_inclusive_time += report->m_inclusive_time;
    budget->m_total_exclusive_time += exclusive_time;
}

bool copy_profiler_timing_report_if_greater(c_profiler_timing_report * __restrict dest, c_profiler_timing_report const * __restrict src)
{
    bool copy = src->m_max_inclusive_time > dest->m_max_inclusive_time;
    if (copy)
    {
        XMemCpy(dest, src, sizeof(c_profiler_timing_report));
    }
    return copy;
}

void profiler_budget_handle_exclusive_timing_report(c_profiler_budget_report * __restrict budget, c_profiler_timing_report const * __restrict report)
{
    long exclusive_time = report->total_exclusive_time();
    copy_profiler_timing_report_if_greater(&budget->m_exclusive_timing, report);
    budget->m_sample_count = 1;
    budget->m_frame_count++;
    budget->m_total_exclusive_time += exclusive_time;
}

void c_profile_instance::handle_gpu_stall_report(long stall_type, long stall_time)
{
    reinterpret_cast<s_profile_instance_data *>(this)->report.m_sample_count++;
    reinterpret_cast<s_profile_instance_data *>(this)->report.m_child_count += stall_time;
    reinterpret_cast<s_profile_instance_data *>(this)->gpu_stall_time += stall_time;
    if (stall_time > reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_time)
    {
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_gpu_stall_type = static_cast<unsigned char>(stall_type);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_tick = static_cast<short>(reinterpret_cast<s_profile_instance_data *>(this)->definition_index);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_gpu_stall_time = stall_time;
    }
}

void c_profile_instance::handle_sync_primitive_report(long thread_index, long blocking_type, s_blocking_instance_report const & report)
{
    reinterpret_cast<s_profile_instance_data *>(this)->report.m_gpu_stall_count++;
    reinterpret_cast<s_profile_instance_data *>(this)->report.m_inclusive_count += report.sync_primitive_index;
    reinterpret_cast<s_profile_instance_data *>(this)->blocking_time += report.sync_primitive_index;
    if (report.sync_primitive_index > reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_time)
    {
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_thread = static_cast<unsigned char>(thread_index);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_type = static_cast<unsigned char>(blocking_type);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_blocking_index = static_cast<char>(report.blocking_time);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_tick = static_cast<short>(reinterpret_cast<s_profile_instance_data *>(this)->definition_index);
        reinterpret_cast<s_profile_instance_data *>(this)->report.m_peak_blocking_time = report.sync_primitive_index;
    }
}

void profiler_initialize_system(void)
{
    assert_tag_debug_untracked_jul_11_2011(1886, !g_profiler_initialized);
    vassert_tag_debug_untracked_jul_11_2011(1887, get_current_thread_index() == _thread_main, "get_current_thread_index() == k_thread_main");
    memset(g_profiler_globals.registered_definitions, 0, sizeof(g_profiler_globals.registered_definitions));
    g_profiler_globals.registered_definition_count.set(0);
    g_profiler_globals.start_time_tb = __mftb();
    g_profiler_globals.start_time_lo = static_cast<unsigned long>(__mftb());
    g_profiler_collection_enabled = false;
    g_profiler_globals.auto_core_save = false;
    g_profiler_globals.substring_filtering_active = false;

    for (long i = 0; i < k_profiler_pulse_type_count; i++)
    {
        g_profiler_globals.pulse_data[i].pulse_count.set(0);
        g_profiler_globals.pulse_data[i].pulse_rate = 0.0f;
        g_profiler_globals.pulse_data[i].pulse_rate_samples = 0;
        g_profiler_globals.pulse_data[i].pulse_rate_sum = 0.0f;
    }

    for (unsigned long i = 0; i < k_registered_thread_count; i++)
    {
        g_profiler_globals.thread_collectors[i].set(NULL);
    }

    for (unsigned long i = 0; i < k_total_profile_sessions; i++)
    {
        g_profiler_globals.session_collectors[i].initialize(i);
    }

    g_profiler_globals.tracedump_settings.session_index = -1;
    g_profiler_globals.tracedump_settings.duration_ms = 0;
    g_profiler_globals.tracedump_settings.cooldown_ms = 0;
    g_profiler_globals.tracedump_settings.trigger_mode = 0;
    g_profiler_globals.tracedump_settings.current_dumps = 0;
    g_profiler_globals.tracedump_settings.reserved_1C = 1;
    g_profiler_globals.tracedump_settings.enabled = false;
    g_profiler_globals.tracedump_settings.max_dumps = 0;
    g_profiler_globals.tracedump_settings.active.set(0);
    g_profiler_globals.tracedump_settings.pending.set(0);
    g_profiler_globals.session_data.pause_requested.set(0);
    g_profiler_globals.session_data.active_map_data_index.set(0);
    csstrnzcpy(g_profiler_globals.session_data.map_data_buffers[0].game_info.m_map_name, "<unknown>", 260);
    csstrnzcpy(g_profiler_globals.session_data.map_data_buffers[1].game_info.m_map_name, "<unknown>", 260);
    g_profiler_globals.session_data.map_data_buffers[0].section_name.set("<initialization>");
    g_profiler_globals.session_data.map_data_buffers[1].section_name.set("<initialization>");
    g_profiler_globals.session_data.map_data_buffers[0].timestamp = GetTickCount();
    g_profiler_globals.session_data.map_data_buffers[1].timestamp = GetTickCount();
    g_profiler_globals.session_data.map_data_buffers[1].game_engine_index = 0;
    g_profiler_globals.session_data.map_data_buffers[0].game_engine_index = 0;
    g_profiler_globals.session_data.map_data_buffers[1].campaign_difficulty = 0;
    g_profiler_globals.session_data.map_data_buffers[0].campaign_difficulty = 0;
    g_profiler_globals.session_data.map_data_buffers[1].map_minor_version = 0;
    g_profiler_globals.session_data.map_data_buffers[0].map_minor_version = 0;
    g_profiler_globals.session_data.last_pause_game_tick = saved_film_manager_get_current_tick_estimate();
    g_profiler_globals.player_and_machine_data.is_client.set(0);
    g_profiler_globals.player_and_machine_data.local_players.set(1);
    g_profiler_globals.player_and_machine_data.total_players.set(1);
    g_profiler_globals.player_and_machine_data.local_machine_index.set(0);
    g_profiler_globals.player_and_machine_data.machine_count.set(1);
    g_profiler_performance_monitor.initialize();
    g_profiler_globals.pulse_rate_update_enabled.set(0);
    g_profiler_globals.pulse_rate_elapsed_ms.set(0);
    g_profiler_globals.sampled_data_update_enabled.set(0);
    g_profiler_globals.sampled_data_elapsed_ms.set(0);
    g_profiler_initialized = true;
    profiler_export_initialize();
    profiler_export_io_initialize();
    start_thread(static_cast<e_registered_threads>(9));
}

void profiler_initialize(void)
{
}

void profiler_dispose(void)
{
}

void profiler_pause_reporting(void)
{
    g_profiler_globals.pulse_rate_update_enabled.set(0);
    g_profiler_globals.sampled_data_update_enabled.set(0);
}

void profiler_initialize_for_new_map(void)
{
    profiler_notify_map_or_session_change("<starting>");
    g_profiler_globals.map_change_pending = true;
}

void profiler_dispose_from_old_map(void)
{
    profiler_pause_reporting();
    profiler_notify_map_or_session_change("<ending>");
    g_profiler_globals.map_change_pending = true;
}

void profiler_notify_game_time_advance(void)
{
    long game_time = game_time_get();
    if (game_time == 1 && g_profiler_globals.map_change_pending)
    {
        profiler_notify_map_or_session_change("<running>");
    }

    if (g_profiler_globals.pulse_rate_update_enabled.peek() == 0)
    {
        for (long i = 0; i < k_profiler_pulse_type_count; i++)
        {
            g_profiler_globals.pulse_data[i].pulse_count.set(0);
        }
        g_profiler_globals.pulse_rate_elapsed_ms.set(0);
        g_profiler_globals.pulse_rate_update_enabled.set(1);
    }

    if (g_profiler_globals.sampled_data_update_enabled.peek() == 0)
    {
        g_profiler_globals.pulse_rate_elapsed_ms.set(0);
        g_profiler_globals.sampled_data_update_enabled.set(1);
    }
}

void profiler_enable(bool enable)
{
    g_profiler_collection_enabled = enable;
}

void profiler_auto_core_save(bool enable)
{
    g_profiler_globals.auto_core_save = enable;
}

long profiler_get_total_definitions(void)
{
    return g_profiler_initialized ? g_profiler_globals.registered_definition_count.peek() : 0;
}

s_profile_definition const * profiler_get_definition(long definition_index)
{
    return profiler_get_definition_internal(definition_index);
}

long profiler_add_new_definition(char const * name, long budget_index, char const * file, long line)
{
    assert_tag_debug_untracked_jul_11_2011(2057, name);
    vassert_tag_debug_untracked_jul_11_2011(2058, budget_index >= 0 && budget_index < k_total_profile_budgets, "budget_index>= 0 && budget_index<k_total_profile_budgets");
    long new_index;
    long definition_count;
    bool acquired_lock;
    new_index = -1;
    acquired_lock = false;
    if (synchronization_objects_ready_for_use())
    {
        critical_section_enter_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(61)], static_cast<e_critical_section_recursive>(0));
        acquired_lock = true;
    }

    definition_count = g_profiler_globals.registered_definition_count.peek();
    vassert_tag_debug_untracked_jul_11_2011(2074, VALID_COUNT(definition_count, NUMBEROF(g_profiler_globals.registered_definitions)), "VALID_COUNT(total_entries, NUMBEROF(g_profiler_globals.registered_definitions))");

    for (long i = 0; i < definition_count; i++)
    {
        if (g_profiler_globals.registered_definitions[i].name == name &&
            g_profiler_globals.registered_definitions[i].file == file &&
            g_profiler_globals.registered_definitions[i].line == line)
        {
            new_index = i;
            break;
        }
    }

    if (new_index == NONE && (static_cast<unsigned long>(definition_count + 1) < k_maximum_profile_definitions))
    {
        vassert_tag_debug_untracked_jul_11_2011(2090, VALID_INDEX(definition_count, NUMBEROF(g_profiler_globals.registered_definitions)), "VALID_INDEX(total_entries, NUMBEROF(g_profiler_globals.registered_definitions))");
        new_index = definition_count;
        g_profiler_globals.registered_definitions[definition_count].name = name;
        g_profiler_globals.registered_definitions[definition_count].file = file;
        g_profiler_globals.registered_definitions[definition_count].line = static_cast<unsigned short>(line);
        g_profiler_globals.registered_definitions[definition_count].budget_index = static_cast<short>(budget_index);
        g_profiler_globals.registered_definitions[definition_count].active = 1;
        g_profiler_globals.registered_definitions[definition_count].index = static_cast<short>(new_index);
        g_profiler_globals.registered_definition_count.increment();
    }

    if (acquired_lock)
    {
        critical_section_leave_internal(g_omaha_critical_sections[static_cast<e_critical_sections>(61)], static_cast<e_critical_section_recursive>(0));
    }

    vassert_tag_debug_untracked_jul_11_2011(2111, new_index != NONE, "profile definition overflow");
    return new_index;
}

void profiler_notify_pulse(e_profiler_pulse_types pulse_type)
{
    if (g_profiler_initialized)
    {
        g_profiler_globals.pulse_data[pulse_type].pulse_count.increment();
    }
}

void profiler_render_display(void)
{
    profiler_display_render();
}

float profiler_get_pulse_rate(e_profiler_pulse_types pulse_type)
{
    return g_profiler_globals.pulse_data[pulse_type].pulse_rate;
}

float profiler_get_average_pulse_rate(e_profiler_pulse_types pulse_type)
{
    float rate = 0.0f;
    if (g_profiler_globals.pulse_data[pulse_type].pulse_rate_samples > 0)
    {
        rate = g_profiler_globals.pulse_data[pulse_type].pulse_rate_sum / static_cast<float>(g_profiler_globals.pulse_data[pulse_type].pulse_rate_samples);
    }
    return rate;
}

float profiler_estimate_pulse_rate(e_profiler_pulse_types pulse_type)
{
    float rate = profiler_get_average_pulse_rate(pulse_type);
    if (rate == 0.0f)
    {
        rate = g_profiler_globals.pulse_data[pulse_type].pulse_rate;
    }
    return rate;
}

void profiler_ignore_deadlocks(bool ignore)
{
    if (ignore)
    {
        g_ignore_deadlock_reference_count.increment();
    }
    else
    {
        g_ignore_deadlock_reference_count.decrement();
    }
}

void profiler_dump_recent_history(void)
{
    profiler_export_dump_recent_history();
}

void profiler_enable_profiling(bool enable)
{
    if (g_profiler_initialized)
    {
        g_profiler_collection_enabled = enable;
    }
}

char const * profiler_get_budget_name(long index)
{
    vassert_tag_debug_untracked_jul_11_2011(2196, index >= 0 && index < NUMBEROF(g_profile_budget_definitions), "index>=0 && index<NUMBEROF(g_profile_budget_definitions)");
    return g_profile_budget_definitions[index].name;
}

void profiler_notify_map_or_session_change(char const * section_name)
{
    if (g_profiler_initialized)
    {
        long active_index = g_profiler_globals.session_data.active_map_data_index.peek();
        long writing_index = (active_index == 0) ? 1 : 0;
        vassert_tag_debug_untracked_jul_11_2011(2206, writing_index>=0 && writing_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers), "writing_index>=0 && writing_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers)");
        g_profiler_globals.session_data.map_data_buffers[writing_index].game_info.create_from_game_globals();
        g_profiler_globals.session_data.map_data_buffers[writing_index].section_name.set(section_name);
        g_profiler_globals.session_data.map_data_buffers[writing_index].timestamp = GetTickCount();
        g_profiler_globals.session_data.map_data_buffers[writing_index].game_engine_index = get_current_game_engine_index();
        g_profiler_globals.session_data.map_data_buffers[writing_index].campaign_difficulty = game_difficulty_level_get();
        g_profiler_globals.session_data.map_data_buffers[writing_index].map_minor_version = get_map_minor_version();
        g_profiler_globals.session_data.pause_requested.set(1);
        g_profiler_performance_monitor.collect_immediatly();
        g_profiler_globals.map_change_pending = false;
    }
}

void c_profiler_performance_monitor::collect_immediatly(void)
{
    m_collect_immediately.set(1);
}

s_profiler_map_data const * profiler_get_map_data(void)
{
    assert_tag_debug_untracked_jul_11_2011(2260, g_profiler_initialized);
    long reading_index = g_profiler_globals.session_data.active_map_data_index.peek();
    vassert_tag_debug_untracked_jul_11_2011(2264, reading_index>=0 && reading_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers), "reading_index>=0 && reading_index< NUMBEROF(g_profiler_globals.session_data.map_data_buffers)");
    return &g_profiler_globals.session_data.map_data_buffers[reading_index];
}

s_profiler_sampled_performance_data * profiler_try_and_get_sampled_performance_data(void)
{
    s_profiler_sampled_performance_data * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(2274, g_profiler_initialized);
    long previous = g_profiler_globals.sampled_data.locked.set_if_equal(1, 0);
    if (previous == 0)
    {
        result = &g_profiler_globals.sampled_data.data;
    }
    return result;
}

void profiler_release_sampled_performance_data(void)
{
    g_profiler_globals.sampled_data.locked.set(0);
}

char const * profiler_get_definition_name(long index)
{
    char const * result = "";
    if (g_profiler_initialized && index >= 0 && index < static_cast<long>(g_profiler_globals.registered_definition_count))
    {
        vassert_tag_debug_untracked_jul_11_2011(2296, VALID_INDEX(index, NUMBEROF(g_profiler_globals.registered_definitions)), "VALID_INDEX(index, NUMBEROF(g_profiler_globals.registered_definitions))");
        result = g_profiler_globals.registered_definitions[index].name;
    }
    return result;
}

void profiler_gather_player_and_machine_data(void)
{
    if (g_profiler_initialized)
    {
        long thread_index = get_current_thread_index();
        if (thread_index == _thread_main)
        {
            bool acting_as_host = !game_options_valid() || game_is_server();
            long machine_count = int_max<long>(1, user_interface_squad_exists() ? user_interface_squad_get_machine_count() : 0);
            long local_machine_index = (players_get_local_machine_index() < 0) ? 0 : players_get_local_machine_index();
            long num_players = (players_get_total_players_in_game() < 1) ? 1 : players_get_total_players_in_game();
            long output_user_count = (player_mapping_output_user_active_count() < 1) ? 1 : player_mapping_output_user_active_count();

            g_profiler_globals.player_and_machine_data.is_client.set(acting_as_host ? 1 : 0);
            g_profiler_globals.player_and_machine_data.local_players.set(output_user_count);
            g_profiler_globals.player_and_machine_data.total_players.set(num_players);
            g_profiler_globals.player_and_machine_data.local_machine_index.set(local_machine_index);
            g_profiler_globals.player_and_machine_data.machine_count.set(machine_count);
        }
    }
}

void profiler_gather_sampled_performance_data(void)
{
    if (g_profiler_initialized && g_profiler_export_enabled)
    {
        long thread_index = get_current_thread_index();
        if (thread_index == k_thread_render)
        {
            s_profiler_sampled_performance_data * data = profiler_try_and_get_sampled_performance_data();
            if (data != NULL)
            {
                profiler_gather_summary_data(&data->summary);
                profiler_gather_budgets_data(&data->budgets);
                profiler_gather_observers_data(&data->observers);
                g_profiler_globals.sampled_data.valid = true;
                profiler_release_sampled_performance_data();
            }
        }
    }
}

void profiler_gather_summary_data(s_profiler_performance_summary_data * data)
{
    long thread_index = get_current_thread_index();
    assert_tag_debug_untracked_jul_11_2011(2331, thread_index == k_thread_render);
    profile_summary_objects_fetch(&data->objects);
    profile_summary_effects_fetch(&data->effects);
    c_decal_system::profile_fetch(&data->decals_a, &data->decals_b);
    ai_profile_fetch(&data->ai_a, &data->ai_b);
    collision_log_fetch(&data->collision);
    visibility_profile_fetch(&data->visibility);
    profile_environment_artist_fetch(&data->environment_artist);
}

void profiler_gather_budgets_data(s_profiler_performance_budgets_data * data)
{
    g_profiler_performance_monitor.gather_budgets_data(data);
}

void profiler_gather_observers_data(s_profiler_performance_observers_data * data)
{
    memset(data, 0, sizeof(*data));
    for (e_output_user_index user = first_output_user(); user != k_output_user_none; user = next_output_user(user))
    {
        s_observer_result const * camera = observer_try_and_get_camera(user);
        if (camera != NULL)
        {
            data->valid[user] = true;
            data->position[user] = camera->position;
            data->forward[user] = camera->forward;
        }
    }
}

bool profiler_substring_filtering_active(void)
{
    return g_profiler_globals.substring_filtering_active;
}

void profiler_sections_activate(char const * pattern)
{
    profile_definitions_change_activation(pattern, true);
}

void profile_definitions_change_activation(char const * pattern, bool activate)
{
    bool was_inactive = !g_profiler_globals.substring_filtering_active;
    bool match_all = true;
    bool match_prefix = false;
    if (pattern)
    {
        match_all = (strcmp(pattern, "*") == 0 || strcmp(pattern, " ") == 0 || strcmp(pattern, "''") == 0 || strlen(pattern) == 0);
        match_prefix = ('`' == *pattern);
    }

    long active_count = 0;
    vassert_tag_debug_untracked_jul_11_2011(2434, VALID_COUNT(g_profiler_globals.registered_definition_count, NUMBEROF(g_profiler_globals.registered_definitions)), "VALID_COUNT(g_profiler_globals.registered_definition_count, NUMBEROF(g_profiler_globals.registered_definitions))");

    for (long index = 0; index < g_profiler_globals.registered_definition_count; index++)
    {
        s_profile_definition * section_def = &g_profiler_globals.registered_definitions[index];
        if (match_all || (pattern != NULL && match_prefix && string_has_prefix(section_def->name, pattern + 1)) || (pattern != NULL && !match_prefix && strstr(section_def->name, pattern) != NULL))
        {
            section_def->active = activate;
        }
        else if (was_inactive && activate)
        {
            section_def->active = 0;
        }

        if (section_def->active)
        {
            active_count++;
        }
    }

    g_profiler_globals.substring_filtering_active = (active_count != g_profiler_globals.registered_definition_count);
}

bool string_has_prefix(char const * __restrict str, char const * __restrict prefix)
{
    bool match = true;
    while (*prefix != '\0')
    {
        if (*prefix != *str)
        {
            match = false;
            break;
        }
        prefix++;
        str++;
    }
    return match;
}

void profiler_sections_deactivate(char const * pattern)
{
    profile_definitions_change_activation(pattern, false);
}

bool session_timing_comparison_function(void const * a, void const * b, void const * context)
{
    s_session_timing const * element_a = static_cast<s_session_timing const *>(a);
    s_session_timing const * element_b = static_cast<s_session_timing const *>(b);
    if (element_a->time > element_b->time)
    {
        return false;
    }
    else if (element_a->time < element_b->time)
    {
        return true;
    }
    if (element_a->budget_index > element_b->budget_index)
    {
        return false;
    }
    else if (element_a->budget_index < element_b->budget_index)
    {
        return true;
    }
    return false;
}

void session_budget_spike_callback(s_spike_report_data & data)
{
    c_profile_session_collector * session_collector;
    memset(&data, 0, sizeof(data));
    long thread_index = get_current_thread_index();
    session_collector = g_profiler_globals.thread_collectors[thread_index].peek();
    if (session_collector != NULL)
    {
        c_profile_session_timing * timing = session_collector->get_session_timing_record();
        if (timing != NULL)
        {
            s_static_array<s_session_timing, k_total_profile_budgets> sorted_budgets;
            for (long budget_index = 0; budget_index < k_total_profile_budgets; budget_index++)
            {
                sorted_budgets[budget_index].budget_index = budget_index;
                if (budget_index == 0 || budget_index == 1)
                {
                    sorted_budgets[budget_index].time = -1;
                }
                else
                {
                    sorted_budgets[budget_index].time = timing->m_budget_timing[budget_index].m_total_exclusive_time;
                }
            }
            sorted_budgets.sort(session_timing_comparison_function, NULL);
            unsigned long report_count = 4;
            report_count = (report_count > k_total_profile_budgets) ? k_total_profile_budgets : report_count;
            memcpy(&data, sorted_budgets.get_elements(), report_count * sizeof(s_session_timing));
        }
    }
}

void session_budget_format_callback(s_spike_report_data const & data, char const ** out_title, char * buffer, long buffer_size)
{
    *out_title = "session spike";
    s_session_timing const * budget_reports;
    unsigned long report_count = 4;
    report_count = (report_count > k_total_profile_budgets) ? k_total_profile_budgets : report_count;
    budget_reports = reinterpret_cast<s_session_timing const *>(&data);
    csnzprintf(buffer, buffer_size, "top budgets: ");
    for (unsigned long i = 0; i < report_count; i++)
    {
        if (budget_reports->budget_index != 0 && budget_reports->budget_index != 1)
        {
            long budget_index = budget_reports->budget_index;
            long budget_time = budget_reports->time;
            csnzappendf(buffer, buffer_size, "%s(%.02f) ", profiler_get_budget_name(budget_index), fixed_to_real(budget_time));
        }
        budget_reports++;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
