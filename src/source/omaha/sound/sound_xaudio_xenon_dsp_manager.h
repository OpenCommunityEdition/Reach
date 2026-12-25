#pragma once
#ifndef __SOUND_XAUDIO_XENON_DSP_MANAGER_H__
#define __SOUND_XAUDIO_XENON_DSP_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_dsp_settings_definitions.h"
#include "omaha\sound\xenon\dsp\xaudio_output_ring_buffer.h"
#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

// keeps a result referenced in builds that compile asserts out
#define REFERENCE_RESULT(result) ((result) = (result))

enum
{
    k_xaudio_sample_rate = 48000,
    k_xaudio_surround_channel_count = 6,
};

enum e_sound_xaudio_dsp_effect
{
    _sound_xaudio_dsp_effect_headset = 0,
    _sound_xaudio_dsp_effect_mix,
    _sound_xaudio_dsp_effect_occlusion,
    _sound_xaudio_dsp_effect_obstruction,
    _sound_xaudio_dsp_effect_radio_distortion,
    _sound_xaudio_dsp_effect_radio_equalizer,
    k_number_of_sound_xaudio_dsp_effects
};

// waves q filter parameters, five per band
enum
{
    _waves_q_param_band_enabled = 0,
    _waves_q_param_band_type,
    _waves_q_param_band_gain,
    _waves_q_param_band_frequency,
    _waves_q_param_band_q,
    k_waves_q_params_per_band,

    _waves_q_param_input_gain = 100,
    _waves_q_param_output_gain = 102,
};

/* ---------- definitions */

class c_xenon_audio_output_manager;
class c_xenon_audio_reverb_manager;

class c_xenon_audio_dsp_manager
{
public:
    void initialize(void);
    void initialize_occlusion(c_xenon_audio_reverb_manager * reverb_manager);
    static XAUDIOVOICEFXCHAIN const * get_per_source_effect_chain(long channel_count);
    XAUDIOVOICEFXCHAIN const * get_headset_effect_chain(void) const;
    XAUDIOVOICEFXCHAIN const * get_remote_voice_mixbin_chain(void) const;
    IXAudioSubmixVoice * create_remote_voice_output(long ring_buffer_index, c_xenon_audio_output_manager * output_manager);
    IXAudioVoice * get_global_dsp_effect(e_sound_xaudio_dsp_effect effect);
    void update_obstruction(s_sound_lowpass_settings const * settings);
    void update_occlusion(s_sound_lowpass_settings const * settings);
    void update_radio_distortion(s_sound_look_up_table_distortion_settings const * settings);
    void update_radio_equalizer(s_sound_equalizer_settings const * settings);

private:
    XAUDIOFXINIT m_effect_inits[k_number_of_sound_xaudio_dsp_effects]; // 0x0
    XAUDIOFXINIT const * m_effect_init_pointers[k_number_of_sound_xaudio_dsp_effects]; // 0x30
    XAUDIOVOICEFXCHAIN m_effect_chain; // 0x48
    XAUDIOFXINIT m_headset_effect_init; // 0x50
    XAUDIOFXINIT const * m_headset_effect_init_pointer; // 0x58
    XAUDIOVOICEFXCHAIN m_headset_effect_chain; // 0x5C
    XAUDIOFXINIT m_remote_voice_mixbin_effect_init; // 0x64
    XAUDIOFXINIT const * m_remote_voice_mixbin_effect_init_pointer; // 0x6C
    XAUDIOVOICEFXCHAIN m_remote_voice_mixbin_effect_chain; // 0x70
    unsigned char m_remote_voice_output_effect_id; // 0x78
    long m_unknown7c[5]; // 0x7C
    s_static_array<IXAudioSubmixVoice *, k_number_of_sound_xaudio_dsp_effects> m_global_dsp_effects; // 0x90
    long m_unknowna8[6]; // 0xA8
    s_static_array<IXAudioSubmixVoice *, k_xaudio_surround_channel_count> m_obstruction_voices; // 0xC0
    c_xaudio_output_ring_buffer m_headset_output_ring_buffer; // 0xD8
    c_xaudio_output_ring_buffer m_remote_voice_output_ring_buffer; // 0xFC
    s_sound_lowpass_settings m_obstruction_settings; // 0x120
    s_sound_lowpass_settings m_occlusion_settings; // 0x128
    s_sound_look_up_table_distortion_settings m_radio_distortion_settings; // 0x130
    s_sound_equalizer_settings m_radio_equalizer_settings; // 0x13C
};

/* ---------- prototypes */

extern long create_surround_to_parallel_mono_fx_mixbin(
    IXAudioSubmixVoice ** mixbin,
    s_static_array<IXAudioSubmixVoice *, k_xaudio_surround_channel_count> & mono_voices,
    IXAudioSubmixVoice * destination_voice,
    unsigned char effect_id,
    void * effect_context,
    long processing_stage);
extern void set_lowpass_settings_for_waves_q1(IXAudioVoice * voice, long effect_index, s_sound_lowpass_settings const * settings);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_DSP_MANAGER_H__

