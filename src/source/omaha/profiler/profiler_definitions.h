#ifndef __PROFILER_DEFINITIONS_H__
#define __PROFILER_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\primitives\synchronized_pointer.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

enum
{
    k_total_profile_sessions = 14,
    k_total_profile_budgets = 12,
    k_maximum_profile_definitions = 650,
    k_maximum_profile_history_grid_lines = 92,
    k_maximum_profile_session_buffers = 3,
    k_maximum_display_data_buffers = 2,
    k_maximum_profiler_map_data_buffers = 2,
};

enum e_profiler_pulse_types
{
    k_profiler_pulse_update_thread = 0,
    k_profiler_pulse_game_update = 1,
    k_profiler_pulse_render_thread = 2,
    k_profiler_pulse_game_render = 3,
    k_profiler_pulse_type_count = 4,
};

enum
{
    k_thread_unknown = 0,
    k_thread_render = 2,
};

/* ---------- definitions */

struct s_blocking_instance_report
{
    long sync_primitive_index;
    long blocking_time;
};

struct s_spike_report_data
{
    unsigned long data[8];
};

struct s_session_timing
{
    long budget_index;
    long time;
};

struct s_profile_budget_session_threshold
{
    long peak_spike_threshold;
    bool is_inclusive;
    void (* spike_callback)(s_spike_report_data &);
    void (* format_callback)(s_spike_report_data const &, char const **, char *, long);
};

struct s_profiling_vtable
{
    char const * name;
    s_profile_budget_session_threshold sessions[k_total_profile_sessions];
};

class c_profiler_timing_report
{
public:
    c_profiler_timing_report(void);
    ~c_profiler_timing_report(void) {}
    long total_exclusive_time(void) const;
    void clear(void);

    long m_inclusive_time;           // 0x00
    long m_child_time;               // 0x04
    long m_inclusive_count;          // 0x08
    long m_child_count;              // 0x0C
    long m_max_inclusive_time;       // 0x10
    long m_max_exclusive_time;       // 0x14
    long m_peak_blocking_time;       // 0x18
    long m_peak_gpu_stall_time;      // 0x1C
    long m_definition_index;         // 0x20
    long m_peak_inclusive_time;      // 0x24
    long m_peak_exclusive_time;      // 0x28
    short m_call_count;              // 0x2C
    short m_blocking_count;          // 0x2E
    short m_gpu_stall_count;         // 0x30
    short m_sample_count;            // 0x32
    short m_peak_inclusive_tick;     // 0x34
    short m_peak_exclusive_tick;     // 0x36
    short m_peak_blocking_tick;      // 0x38
    short m_peak_gpu_stall_tick;     // 0x3A
    unsigned char m_blocking_thread; // 0x3C
    unsigned char m_blocking_type;   // 0x3D
    char m_blocking_index;           // 0x3E
    unsigned char m_gpu_stall_type;  // 0x3F
};

class c_profiler_budget_report
{
public:
    c_profiler_budget_report(void) {}
    ~c_profiler_budget_report(void) {}

    c_profiler_timing_report m_inclusive_timing; // 0x00
    c_profiler_timing_report m_exclusive_timing; // 0x40
    long m_total_inclusive_time;                 // 0x80
    long m_total_exclusive_time;                 // 0x84
    long m_peak_time;                            // 0x88
    long m_peak_spike_time;                      // 0x8C
    long m_sample_count;                         // 0x90
    long m_frame_count;                          // 0x94
    long m_spike_count;                          // 0x98
    short m_peak_spike_tick;                     // 0x9C
    short m_peak_spike_thread;                   // 0x9E
    s_spike_report_data m_spike_data;            // 0xA0
};

class c_profile_session_timing : public s_synchronized_list_entry
{
public:
    c_profile_session_timing(void) { clear(); }
    ~c_profile_session_timing(void) {}
    void clear(void);
    void begin_session(long session_index, long budget_index);
    void end_session(void);
    void add_profiler_overhead(long overhead);

    short m_active;                                                           // 0x04
    short m_sample_count;                                                     // 0x06
    __int64 m_start_time;                                                     // 0x08
    __int64 m_end_time;                                                       // 0x10
    long m_duration;                                                          // 0x18
    long m_child_duration;                                                    // 0x1C
    long m_child_overhead;                                                    // 0x20
    long m_self_overhead;                                                     // 0x24
    long m_profiler_overhead;                                                 // 0x28
    long m_event_count;                                                       // 0x2C
    long m_session_index;                                                     // 0x30
    long m_game_tick;                                                         // 0x34
    long m_reserved_38;                                                       // 0x38
    c_profiler_budget_report * m_active_budget;                               // 0x3C
    s_static_array<c_profiler_timing_report, k_maximum_profile_definitions> m_section_timings; // 0x40
    s_static_array<c_profiler_budget_report, k_total_profile_budgets> m_budget_timing;         // 0xA2C0
};

class c_profile_instance;

class __declspec(align(32)) c_profile_session_collector
{
public:
    c_profile_session_collector(void) :
        m_owning_thread_index(-1),
        m_pending_session_count(0),
        m_active(false),
        m_session_index(-1),
        m_active_budget_index(0),
        m_parent_collector(NULL),
        m_parent_timing(NULL),
        m_current_profile_instance(NULL),
        m_active_session(NULL)
    {
    }
    ~c_profile_session_collector(void) {}
    void initialize(long session_index);
    void begin_session(void);
    void end_session(void);
    void handle_sync_primitive_report(long thread_index, long blocking_type, s_blocking_instance_report const & report);
    void handle_gpu_stall_report(long stall_type, long stall_time);
    bool request_published_data(c_profile_session_timing * last_timing, c_profile_session_timing * accumulated_timing, c_profile_session_timing * interval_timing);
    long set_active_budget_index(long budget_index);
    long get_active_budget_index(void) const;
    c_profile_instance * set_current_profile_instance(c_profile_instance * instance);
    c_profile_session_timing * get_session_timing_record(void);

    c_interlocked_int32 m_owning_thread_index;                               // 0x00
    c_interlocked_int32 m_pending_session_count;                             // 0x04
    bool m_active;                                                           // 0x08
    long m_session_index;                                                    // 0x0C
    long m_active_budget_index;                                              // 0x10
    c_profile_session_collector * m_parent_collector;                        // 0x14
    c_profile_session_timing * m_parent_timing;                              // 0x18
    c_profile_instance * m_current_profile_instance;                         // 0x1C
    c_profile_session_timing * m_active_session;                             // 0x20
    t_event_queue<c_profile_session_timing, k_maximum_profile_session_buffers> m_session_queue; // 0x40
    unsigned char m_collector_tail[32];                                      // align to 0x203C0
};

struct s_profile_definition
{
    char const * name;      // 0x00
    char const * file;      // 0x04
    unsigned short line;    // 0x08
    short index;            // 0x0A
    short budget_index;     // 0x0C
    short active;           // 0x0E
};

struct s_profile_section_display_data
{
    s_profile_section_display_data(void) {}
    ~s_profile_section_display_data(void) {}

    long sort_key;                   // 0x00
    long definition_index;           // 0x04
    c_profiler_timing_report report; // 0x08
};

struct s_budget_display_data
{
    float inclusive_ms;     // 0x00
    float exclusive_ms;     // 0x04
    float percent_of_budget;// 0x08
};

struct s_profiler_performance_budgets_data
{
    s_static_array<s_budget_display_data, k_total_profile_budgets> budgets;
};

struct s_profiler_summary_object_data
{
    unsigned char storage[0x208];
};

struct s_profiler_summary_effect_data
{
    unsigned char storage[0x100];
};

struct s_decal_profile_set
{
    unsigned char storage[0x1C];
};

struct s_collision_log_data
{
    unsigned char storage[0x60];
};

struct s_visibility_profile_display_information
{
    unsigned char storage[0xB0];
};

struct s_profile_environment_artist_data
{
    unsigned char storage[0xB4];
};

struct s_profiler_performance_summary_data
{
    s_profiler_summary_object_data objects;                 // 0x000
    s_profiler_summary_effect_data effects;                 // 0x208
    s_decal_profile_set decals_a;                           // 0x308
    s_decal_profile_set decals_b;                           // 0x324
    long ai_a;                                              // 0x340
    long ai_b;                                              // 0x344
    s_collision_log_data collision;                         // 0x348
    s_visibility_profile_display_information visibility;    // 0x3A8
    s_profile_environment_artist_data environment_artist;   // 0x458
};

struct s_observer_vector3d
{
    float x;
    float y;
    float z;
};

struct s_observer_result
{
    s_observer_vector3d position;          // 0x00
    unsigned char observer_padding[0x1C];  // 0x0C..0x27
    s_observer_vector3d forward;           // 0x28
};

class c_decal_system
{
public:
    static void profile_fetch(s_decal_profile_set * a, s_decal_profile_set * b);
};

struct s_profiler_performance_observers_data
{
    bool valid[4];                    // 0x00
    s_observer_vector3d position[4];  // 0x04
    s_observer_vector3d forward[4];   // 0x34
};

class c_profiler_performance_display_data
{
public:
    c_profiler_performance_display_data(void) : m_valid(false) { clear(); }
    ~c_profiler_performance_display_data(void) {}
    void clear(void);
    void refresh(c_profile_session_timing const & source_session, long display_session, long sort_method, long attribute);

    __int64 m_start_time;                                                    // 0x00
    __int64 m_end_time;                                                      // 0x08
    bool m_valid;                                                            // 0x10
    long m_session_index;                                                    // 0x14
    long m_section_count;                                                    // 0x18
    long m_duration;                                                         // 0x1C
    long m_child_duration;                                                   // 0x20
    long m_child_overhead;                                                   // 0x24
    long m_self_overhead;                                                    // 0x28
    long m_profiler_overhead;                                                // 0x2C
    s_static_array<s_profile_section_display_data, k_maximum_profile_definitions> m_section_display_data; // 0x30
    s_static_array<s_budget_display_data, k_total_profile_budgets> m_budget_display_data; // 0xB700
};

class c_profiler_performance_monitor
{
public:
    struct s_profile_session_collection
    {
        s_profile_session_collection(void) {}
        ~s_profile_session_collection(void) {}

        bool m_has_data;
        bool m_has_new_data;
        long m_update_count;
        unsigned char m_alignment[56];
        c_profile_session_timing m_last_timing;
        c_profile_session_timing m_accumulated_timing;
        c_profile_session_timing m_interval_timing;
    };

    struct s_profile_history_entry
    {
        long definition_index;
        float value;
    };

    struct s_profile_history_grid_line
    {
        s_profile_history_grid_line(void) {}
        ~s_profile_history_grid_line(void) {}

        s_profile_history_entry entries[8]; // 0x00
        float max_value;                    // 0x40
        short sort_method;                  // 0x44
        short display_session;              // 0x46
        short attribute;                    // 0x48
        short peak_def_index;               // 0x4A
        long game_tick;                     // 0x4C
        c_profiler_timing_report m_timing;  // 0x50
    };

    c_profiler_performance_monitor(void) {}
    ~c_profiler_performance_monitor(void) {}
    void initialize(void);
    void reset_accumulated_data(void);
    void update(void);
    void report_spikes(float threshold_ms);
    void display_enable(bool enable);
    void display_freeze_toggle(void);
    void display_session_cycle(long delta);
    void display_sort_method_cycle(long delta);
    void display_attribute_cycle(long delta);
    void display_update_type_cycle(long delta);
    void display_layout_type_cycle(long delta);
    void display_timings_scroll(long delta);
    void gather_budgets_data(s_profiler_performance_budgets_data * data);
    void collect_immediatly(void);
    void render_display(void);

    s_profile_session_collection m_session_collections[k_total_profile_sessions]; // 0x00000
    __int64 m_last_update_ticks;                                                  // 0x1C3100
    __int64 m_last_collection_ticks;                                              // 0x1C3108
    long m_last_game_tick;                                                        // 0x1C3110
    long m_private_sorted_sesson_index;                                           // 0x1C3114
    long m_public_sorted_sesson_index;                                            // 0x1C3118
    long m_reserved_1C311C;                                                       // 0x1C311C
    c_profiler_performance_display_data m_sortable_display_data[k_maximum_display_data_buffers]; // 0x1C3120
    bool m_display_enabled;                                                       // 0x1DA040
    bool m_display_frozen;                                                        // 0x1DA041
    c_synchronized_int32 m_display_session;                                       // 0x1DA044
    c_synchronized_int32 m_sort_method;                                           // 0x1DA048
    c_synchronized_int32 m_display_attribute;                                     // 0x1DA04C
    c_synchronized_int32 m_update_type;                                           // 0x1DA050
    c_synchronized_int32 m_layout_type;                                           // 0x1DA054
    c_synchronized_int32 m_timings_scroll;                                        // 0x1DA058
    c_synchronized_int32 m_history_write_index;                                   // 0x1DA05C
    c_synchronized_int32 m_history_count;                                         // 0x1DA060
    c_synchronized_int32 m_collect_immediately;                                   // 0x1DA064
    s_profile_history_grid_line m_history_grid_line[k_maximum_profile_history_grid_lines]; // 0x1DA068
    float m_spike_threshold;                                                      // 0x1DD428
    float m_saved_debug_game_speed;                                               // 0x1DD42C
    float m_saved_film_playback_speed;                                            // 0x1DD430
};

#pragma pack(push, 4)
class c_datamine_game_info
{
public:
    c_datamine_game_info(void) {}
    ~c_datamine_game_info(void) {}
    void create_from_game_globals(void);

    unsigned __int64 m_game_id; // 0x000
    char m_map_name[260];       // 0x008..0x10B
};
#pragma pack(pop)

struct s_profiler_map_data
{
    s_profiler_map_data(void) {}
    ~s_profiler_map_data(void) {}

    c_datamine_game_info game_info;        // 0x000
    c_static_string<32> section_name;      // 0x10C
    unsigned long timestamp;               // 0x12C
    long campaign_difficulty;              // 0x130
    short game_engine_index;               // 0x134
    short map_padding;                     // 0x136
    long map_minor_version;                // 0x138
};

struct s_profiler_pulse_data
{
    s_profiler_pulse_data(void) {}
    ~s_profiler_pulse_data(void) {}

    c_interlocked_int32 pulse_count; // 0x00
    float pulse_rate;                // 0x04
    float pulse_rate_sum;            // 0x08
    long pulse_rate_samples;         // 0x0C
};

struct s_profiler_session_data
{
    s_profiler_session_data(void) {}
    ~s_profiler_session_data(void) {}

    s_profiler_map_data map_data_buffers[k_maximum_profiler_map_data_buffers]; // 0x000
    c_synchronized_int32 active_map_data_index;                                // 0x278
    c_synchronized_int32 pause_requested;                                      // 0x27C
    unsigned long last_pause_game_tick;                                        // 0x280
};

struct s_profiler_player_and_machine_data
{
    s_profiler_player_and_machine_data(void) {}
    ~s_profiler_player_and_machine_data(void) {}

    c_interlocked_int32 is_client;
    c_interlocked_int32 local_machine_index;
    c_interlocked_int32 machine_count;
    c_interlocked_int32 local_players;
    c_interlocked_int32 total_players;
};

struct s_profiler_sampled_performance_data
{
    s_profiler_performance_summary_data summary;     // 0x000..0x50B
    unsigned char sampled_padding[0x60];             // 0x50C..0x56B
    s_profiler_performance_budgets_data budgets;     // 0x56C..0x5FB
    s_profiler_performance_observers_data observers; // 0x5FC..0x65F
};

struct s_profiler_sampled_performance_data_synchronized
{
    s_profiler_sampled_performance_data_synchronized(void) {}
    ~s_profiler_sampled_performance_data_synchronized(void) {}

    s_profiler_sampled_performance_data data; // 0x000
    c_synchronized_int32 locked;              // 0x660
    bool valid;                               // 0x664
};

struct s_automatic_tracedump_settings
{
    s_automatic_tracedump_settings(void) {}
    ~s_automatic_tracedump_settings(void) {}

    bool enabled;                             // 0x00
    long session_index;                       // 0x04
    long trigger_mode;                        // 0x08
    long cooldown_ms;                         // 0x0C
    long duration_ms;                         // 0x10
    long max_dumps;                           // 0x14
    long current_dumps;                       // 0x18
    long reserved_1C;                         // 0x1C
    c_interlocked_int32 pending;              // 0x20
    c_interlocked_int32 active;               // 0x24
};

struct s_profiler_globals
{
    s_profiler_globals(void) {}
    ~s_profiler_globals(void) {}

    c_synchronized_int32 registered_definition_count;                        // 0x00000
    s_profile_definition registered_definitions[k_maximum_profile_definitions]; // 0x00004
    s_profiler_pulse_data pulse_data[k_profiler_pulse_type_count];           // 0x028A4
    unsigned long pulse_alignment_pad;                                       // 0x028E4
    __int64 start_time_tb;                                                   // 0x028E8
    unsigned long start_time_lo;                                             // 0x028F0
    bool substring_filtering_active;                                         // 0x028F4
    bool auto_core_save;                                                     // 0x028F5
    s_profiler_session_data session_data;                                    // 0x028F8
    s_profiler_player_and_machine_data player_and_machine_data;              // 0x02B7C
    s_profiler_sampled_performance_data_synchronized sampled_data;           // 0x02B90
    s_automatic_tracedump_settings tracedump_settings;                       // 0x031F8
    unsigned char collector_alignment[32];                                   // 0x03220
    c_profile_session_collector session_collectors[k_total_profile_sessions]; // 0x03240
    c_synchronized_pointer<c_profile_session_collector> thread_collectors[17]; // 0x1C66C0
    bool map_change_pending;                                                 // 0x1C6704
    c_synchronized_int32 pulse_rate_update_enabled;                          // 0x1C6708
    c_synchronized_int32 pulse_rate_elapsed_ms;                              // 0x1C670C
    c_synchronized_int32 sampled_data_update_enabled;                        // 0x1C6710
    c_synchronized_int32 sampled_data_elapsed_ms;                            // 0x1C6714
};

struct s_profile_instance_data
{
    c_profiler_timing_report report;                    // 0x00
    __int64 start_time;                                 // 0x40
    long active;                                        // 0x48
    long definition_index;                              // 0x4C
    long previous_budget_index;                         // 0x50
    long switched_budget;                               // 0x54
    long blocking_time;                                 // 0x58
    long gpu_stall_time;                                // 0x5C
    c_profile_session_collector * session_collector;    // 0x60
    c_profile_session_timing * parent_session;          // 0x64
    c_profile_instance * parent_instance;               // 0x68
    c_profiler_timing_report * active_report;           // 0x6C
    c_profiler_budget_report * previous_budget_report;  // 0x70
    c_profiler_budget_report * current_budget_report;   // 0x74
};

/* ---------- prototypes */

extern void profile_session_handle_child_session_report(c_profile_session_timing * __restrict dest, c_profile_session_timing const * __restrict src);
extern void profiler_budget_append_report(c_profiler_budget_report * __restrict dest, c_profiler_budget_report const * __restrict src);
extern void profile_session_append_timing_data(c_profile_session_timing * __restrict dest, c_profile_session_timing const * __restrict src);
extern void combine_profiler_timing_reports(c_profiler_timing_report * __restrict dest, c_profiler_timing_report const * __restrict src);
extern void profiler_budget_handle_inclusive_timing_report(c_profiler_budget_report * __restrict budget, c_profiler_timing_report const * __restrict report);
extern void profiler_budget_handle_exclusive_timing_report(c_profiler_budget_report * __restrict budget, c_profiler_timing_report const * __restrict report);
extern bool copy_profiler_timing_report_if_greater(c_profiler_timing_report * __restrict dest, c_profiler_timing_report const * __restrict src);
extern long real_to_fixed(float value);
extern float fixed_to_real(long value);
extern char const * get_profile_session_name(long session_index);
extern char const * profiler_get_budget_name(long index);
extern char const * profiler_get_definition_name(long index);
extern s_profile_definition const * profiler_get_definition_internal(long definition_index);
extern s_profile_definition const * profiler_get_definition(long definition_index);
extern bool profiler_substring_filtering_active(void);
extern s_profiler_map_data const * profiler_get_map_data(void);
extern s_profiler_sampled_performance_data * profiler_try_and_get_sampled_performance_data(void);
extern void profiler_release_sampled_performance_data(void);
extern void profiler_notify_map_or_session_change(char const * section_name);
extern void profiler_enable(bool enable);
extern void profiler_gather_summary_data(s_profiler_performance_summary_data * data);
extern void profiler_gather_budgets_data(s_profiler_performance_budgets_data * data);
extern void profiler_gather_observers_data(s_profiler_performance_observers_data * data);

/* ---------- globals */

extern s_profiling_vtable g_profile_budget_definitions[k_total_profile_budgets];
extern c_profiler_performance_monitor g_profiler_performance_monitor;

/* ---------- public code */

#endif // __PROFILER_DEFINITIONS_H__


