#pragma once
#ifndef __SOUND_TRACKER_MANAGER_H__
#define __SOUND_TRACKER_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\multithreading\primitives\synchronized_list_windows.h"
#include "omaha\main\console.h"
#include "omaha\memory\data_debug.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\sound_manager.h"

/* ---------- constants */

enum
{
    MAXIMUM_SOUND_CALLBACK_DATA = 48,
    k_maximum_number_of_sound_trackers = 384,
    k_maximum_number_of_sound_tracker_events = 1152,
};

enum e_sound_tracker_bit
{
    _sound_tracker_explicitly_stopped_bit = 0,
    k_number_of_sound_tracker_bits = 1
};

enum e_sound_tracker_event_type
{
    _sound_tracker_event_none = 0,
    _sound_tracker_event_new = 1,
    _sound_tracker_event_touch = 2,
    _sound_tracker_event_stop = 3,
    _sound_tracker_event_playback_position = 4,
    k_number_of_sound_tracker_event_types
};

/* ---------- definitions */

struct s_sound_output_parameters;
struct s_sound_permutation;
class c_tag_resource_collector;

struct s_sound_tracker
{
    bool (*track_proc)(long identifier, long sound_index, void const * track_data, s_sound_source * source); // 0x0
    void (*notify_channel_proc)(long identifier, long sound_index, long channel_index, void const * track_data); // 0x4
    void (*notify_proc)(long identifier, void const * track_data, long sound_index, long sound_definition_index, s_sound_permutation const * permutation, float playback_position); // 0x8
    bool (*update_output_proc)(long identifier, long sound_index, void const * track_data, s_sound_output_parameters * output); // 0xC
    void (*on_stop_proc)(long identifier, long sound_tracker_index, long sound_index, e_sound_event_stop_reason reason); // 0x10
    void (*on_scripted_stop_proc)(long identifier, long sound_tracker_index, long sound_index); // 0x14
    bool (*is_equivalent_track_data_proc)(void const * track_data_a, void const * track_data_b); // 0x18
    bool (*identifiers_are_equivalent)(long identifier_a, void const * track_data_a, long identifier_b, void const * track_data_b); // 0x1C
    void * m_unknown20; // 0x20
    bool (*can_play_facial_animation_proc)(long identifier); // 0x24
};

struct s_sound_tracker_datum
{
    short datum_identifier; // 0x0
    c_flags_no_init<e_sound_tracker_bit, unsigned char, k_number_of_sound_tracker_bits> flags; // 0x2
    unsigned char flip_flop; // 0x3
    c_enum<e_sound_event_stop_reason, char, _sound_stopped_unknown, k_number_of_sound_event_stop_reasons> stop_reason; // 0x4
    long sound_definition_index; // 0x8
    long identifier; // 0xC
    s_sound_tracker const * tracker; // 0x10
    unsigned char track_data[MAXIMUM_SOUND_CALLBACK_DATA]; // 0x14
};

struct __declspec(align(16)) s_sound_tracker_event :
    public s_synchronized_list_entry
{
    e_sound_tracker_event_type type; // 0x4
    long sound_tracker_index; // 0x8
    union
    {
        e_sound_event_stop_reason stop_reason; // 0xC
        struct
        {
            long sound_index; // 0xC
            long sound_definition_index; // 0x10
            s_sound_permutation const * permutation; // 0x14
            float position; // 0x18
        } playback;
    };
};

class c_status_line_data_array_tracker
{
public:
    void initialize(char const * name, s_data_array ** data)
    {
        m_data = data;
        status_lines_initialize_simple(&m_status_line, &m_render_status_line, name, 1);
    }

    void update(void)
    {
        if (*m_data != NULL && m_render_status_line)
        {
            status_line_printf(&m_status_line, "%s: %d", (*m_data)->name, (*m_data)->actual_count);
        }
        else
        {
            status_line_clear_text(&m_status_line);
        }
    }

private:
    s_data_array ** m_data; // 0x0
    c_status_line m_status_line; // 0x4
    bool m_render_status_line; // 0x128
};

struct s_sound_tracker_globals
{
    c_smart_data_array<s_sound_tracker_datum> sound_tracker_data; // 0x0
    c_status_line_data_array_tracker status_line_tracker; // 0x4
    bool inside_update; // 0x130
    unsigned char flip_flop; // 0x131
    bool initialized; // 0x132
    long queue_high_water_mark; // 0x134
};

/* ---------- prototypes */

extern bool sound_trackers_initialize(void);
extern void sound_trackers_dispose(void);
extern void sound_trackers_initialize_for_new_map(void);
extern void sound_trackers_dispose_from_old_map(void);
extern void sound_trackers_demand_facial_animation_resources(c_tag_resource_collector * collector);
extern s_sound_tracker_datum * sound_tracker_get_mutable(long sound_tracker_index);
extern s_sound_tracker_datum * sound_tracker_try_to_get_mutable(long sound_tracker_index);
extern s_sound_tracker_datum const * sound_tracker_get(long sound_tracker_index);
extern s_sound_tracker_datum const * sound_tracker_try_to_get(long sound_tracker_index);
extern bool sound_trackers_can_update(void);
extern bool sound_tracker_track_sound(long sound_tracker_index, long sound_index, s_sound_source * source);
extern bool sound_tracker_update_output(long sound_tracker_index, long sound_index, s_sound_output_parameters * output);
extern void sound_tracker_notify_while_playing(long sound_tracker_index, long sound_index, long channel_index);
extern void sound_tracker_notify_playback_position(long sound_tracker_index, long sound_index, long sound_definition_index, s_sound_permutation const * permutation, float playback_position);
extern void sound_tracker_notify_playback_position_queue(long sound_tracker_index, long sound_index, long sound_definition_index, s_sound_permutation const * permutation, float playback_position);
extern void sound_tracker_notify_on_stop(long sound_tracker_index, e_sound_event_stop_reason reason);
extern void sound_tracker_notify_on_stop_queue(long sound_tracker_index, e_sound_event_stop_reason reason);
extern bool sound_tracker_was_stopped(long sound_tracker_index);
extern bool sound_tracker_was_explicitly_stopped(long sound_tracker_index);
extern long sound_tracker_new(long sound_definition_index, long identifier, s_sound_tracker const * tracker, c_basic_buffer<void const> tracker_data);
extern void sound_tracker_stop(long sound_tracker_index);
extern long sound_tracker_get_definition_index(long sound_tracker_index);
extern void sound_trackers_refresh_begin(void);
extern void sound_trackers_refresh_end(void);
extern void sound_tracker_touch(long sound_tracker_index);
extern void sound_tracker_touch_queue(long sound_tracker_index);
extern void sound_manager_dispatch_audio_to_main(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_TRACKER_MANAGER_H__
