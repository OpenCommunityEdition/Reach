#pragma once
#ifndef __SOUND_XAUDIO_XENON_SOURCE_H__
#define __SOUND_XAUDIO_XENON_SOURCE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\xbox_sound_cache.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

enum
{
    k_xaudio_playing_status_mask = XAUDIOSOURCESTATE_STARTED | XAUDIOSOURCESTATE_STARTING | XAUDIOSOURCESTATE_STARVED,
    k_xaudio_source_active_state_mask = XAUDIOSOURCESTATE_STARTED | XAUDIOSOURCESTATE_STARTING | XAUDIOSOURCESTATE_STOPPING,
};

enum e_sound_source_state
{
    _sound_source_idle = 0,
    _sound_source_stopping,
    _sound_source_ready,
    _sound_source_starved,
    _sound_source_partially_queued,
    _sound_source_fully_queued,
    k_number_of_sound_source_states,
};

/* ---------- definitions */

class c_platform_source_packet_controller;

class c_platform_source_datum
{
    friend class c_platform_source_packet_controller;
    friend class c_sound_xaudio_xenon_mix_master;
    friend class c_xenon_audio_source_manager;

public:
    enum e_platform_source_xenon_bit
    {
        _platform_source_playing_bit = 0,
        _platform_source_flushing_bit = 2,
        _platform_source_no_more_packets_bit = 3,
        _platform_source_queue_packet_pending_bit = 4,
        _platform_source_submitted_final_packet_bit = 5,
        _platform_source_start_on_first_packet_bit = 6,
        _platform_source_waiting_for_synch_bit = 7,
        _platform_source_using_xma2_bit = 8,
        _platform_source_paused_bit = 9,
        _platform_source_just_finished_transition_chunk_bit = 10,
        k_platform_source_xenon_bit_count = 11,
    };

    long get_state(void) const;
    bool flushing(void) const;
    bool is_playing(void) const;
    bool is_paused(void) const
    {
        return m_flags.test(_platform_source_paused_bit);
    }
    bool just_finished_transition_chunk(void) const;
    void stop(void);
    void stop_immediately(void);
    void signal_complete(void);
    void queue_sound(s_sound_permutation_chunk * sound);
    void dequeue_sound(s_sound_permutation_chunk * finished_sound);
    bool no_more_packets(void) const;
    bool verify_sounds(s_sound_permutation_chunk const * first_sound, s_sound_permutation_chunk const * second_sound) const;
    bool initialize(XAUDIOSOURCEVOICEINIT const * source_init, c_platform_source_packet_controller * packet_controller, long source_type, long sound_channel_count);
    long get_sound_channel_count(void) const;
    void dispose(void);
    void flush(void);
    void initialize_channel(long synch_id);
    void pause_channel(void);
    void prepare_for_unpause(void);
    void clear_channel(void);
    static void restart_channel(void);
    s_sound_permutation_chunk * try_to_get_queued_chunk(long queue_index) const;
    c_static_string<256> dump_voice_state_error(char const * message, unsigned long status);
    void verify_channel(void);
    void set_initial_sample_offset(long initial_sample_offset);
    bool update_stopped_status(bool force_stop);
    void update_flushed_status(void);
    void fill(void);
    void start_for_synch(void);
    void debug_sound_cache(c_sound_cache_debugger * debugger);
    void completion_callback(void * context, unsigned long reason);

private:
    static void set_envelope(float attack_seconds, float release_seconds);
    bool can_queue_packets(void);
    bool queue_packet(bool include_queued_packets);
    void release_sound_data(void);
    void fake_finish_packets_due_to_stop(void);
    void resync_internal_state_due_to_faked_completions(void);
    void flush_xaudio_source_internal(void);

    short m_state : 4; // 0x0
    unsigned short m_sound_channel_count : 3;
    short m_queued_sound_count : 3;
    short m_playing_sound_count : 3;
    short m_source_type : 3;
    c_flags_no_init<e_platform_source_xenon_bit, unsigned short, k_platform_source_xenon_bit_count> m_flags; // 0x2
    s_sound_permutation_chunk * m_sound_queue[2]; // 0x4
    IXAudioSourceVoice * m_voice; // 0xC
    long m_synch_id; // 0x10
    long m_initial_sample_offset; // 0x14
    long m_submitted_sample_offset; // 0x18
    c_platform_source_packet_controller * m_packet_controller; // 0x1C
    long m_unknown20; // 0x20
};

/* ---------- prototypes */

extern void memmove_guarded(void * destination, void const * source, size_t size, void const * bounds_start, size_t bounds_size);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_SOURCE_H__

