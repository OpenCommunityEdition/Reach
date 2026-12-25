#pragma once
#ifndef __SOUND_XAUDIO_XENON_SOURCE_MANAGER_H__
#define __SOUND_XAUDIO_XENON_SOURCE_MANAGER_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\sound_xaudio_xenon.h"
#include "omaha\sound\sound_xaudio_xenon_packet_controller_default.h"
#include "omaha\sound\sound_xaudio_xenon_source.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_preferences;
class c_sound_xaudio_xenon_mix_master;
class c_xenon_audio_dsp_manager;
class c_xenon_audio_output_manager;

struct s_player_voice_state
{
    IXAudioSubmixVoice * submix_voice; // 0x0
    bool enabled; // 0x4
};

class c_xenon_audio_source_manager
{
public:
    void initialize(c_xenon_audio_dsp_manager * dsp_manager, s_sound_preferences const * preferences, c_xenon_audio_output_manager * output_manager, PFNXAUDIOVOICEPACKETCALLBACK packet_callback);
    void dispose(void);
    void update_source_status(s_platform_sound_status * out_platform_status);
    c_platform_source_datum * get_source(long source_index);
    long get_source_count(void) const;
    void begin_scene(void);
    void end_scene(void);
    void xaudio_packet_callback(XAUDIOVOICEPACKETCALLBACK const * callback);
    void sync_playback(long hardware_synch_id);
    void source_initialize_for_playback(long source_index, s_platform_sound_source_properties const * properties);
    void source_pause(long source_index);
    void source_prepare_for_unpause(long source_index);
    void source_unpause(long source_index);
    void source_set_initial_sample_offset(long source_index, long sample_offset);
    void source_queue_sound(long source_index, s_sound_permutation_chunk const * sound);
    bool source_verify_sounds(long source_index, s_sound_permutation_chunk const * sound, s_sound_permutation_chunk const * queued_sound);
    void source_signal_complete(long source_index);
    void source_stop(long source_index);
    short source_get_state(long source_index);
    bool source_just_finished_transition_chunk(long source_index);
    bool source_is_playing(long source_index);
    float source_get_bend(long source_index, e_sound_sample_rate sample_rate);
    void stop_all(void);
    bool any_sound_still_playing(void) const;
    void player_voice_enable(long player_index);
    void player_voice_disable(long player_index);
    IXAudioVoice * get_player_voice(long player_index);
    void debug_sound_cache(c_sound_cache_debugger * debugger);
    void render_debug(c_sound_xaudio_xenon_mix_master const * mix_master);

private:
    s_static_array<long, k_number_of_sound_channel_types> m_first_platform_source_indices; // 0x0
    s_static_array<long, k_number_of_sound_channel_types> m_one_past_last_platform_source_indices; // 0x14
    c_static_sized_dynamic_array<c_platform_source_datum, k_maximum_xaudio_sources> m_platform_sources; // 0x28
    c_platform_source_packet_controller m_packet_controller; // 0x1BBC
    s_static_array<s_player_voice_state, k_maximum_xaudio_player_voices> m_player_voices; // 0x1BC0
    IXAudioSourceVoice * m_silence_voice; // 0x1C40
    unsigned char m_silence_sample; // 0x1C44
    s_static_array<short, k_maximum_xaudio_sources> m_debug_source_slots; // 0x1C46
    bool m_any_sound_still_playing; // 0x1DCE
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_SOURCE_MANAGER_H__

