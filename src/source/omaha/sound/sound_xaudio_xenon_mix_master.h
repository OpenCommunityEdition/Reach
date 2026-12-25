#pragma once
#ifndef __SOUND_XAUDIO_XENON_MIX_MASTER_H__
#define __SOUND_XAUDIO_XENON_MIX_MASTER_H__

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon.h"

/* ---------- constants */

static float const k_center_speaker_pan_gain = 0.70710677f;

/* ---------- definitions */

class c_xenon_audio_dsp_manager;
class c_xenon_audio_source_manager;
class c_xenon_audio_voice_manager;

class c_sound_xaudio_volume_output_builder
{
public:
    c_sound_xaudio_volume_output_builder(s_xaudio_platform_output & platform_output);

    XAUDIOVOICEOUTPUTVOLUME * get_xaudio_output_volume(void)
    {
        return &m_output_volume;
    }

private:
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_number_of_xaudio_output_speakers * k_maximum_xaudio_source_channels> m_channel_volume_entries_dry;
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_number_of_xaudio_output_speakers * k_maximum_xaudio_source_channels> m_channel_volume_entries_dry_obstruction;
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_maximum_xaudio_source_channels> m_channel_volume_entries_wet;
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_maximum_xaudio_source_channels> m_channel_volume_entries_wet_occlusion;
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_number_of_xaudio_headset_outputs * k_maximum_xaudio_source_channels> m_channel_volume_entries_headset;
    s_static_array<XAUDIOCHANNELVOLUMEENTRY, k_number_of_xaudio_radio_outputs * k_maximum_xaudio_source_channels> m_channel_volume_entries_radio;
    XAUDIOCHANNELVOLUME m_channel_volume_dry;
    XAUDIOCHANNELVOLUME m_channel_volume_headset;
    XAUDIOCHANNELVOLUME m_channel_volume_dry_obstruction;
    XAUDIOCHANNELVOLUME m_channel_volume_wet;
    XAUDIOCHANNELVOLUME m_channel_volume_wet_occlusion;
    XAUDIOCHANNELVOLUME m_channel_volume_radio;
    s_static_array<XAUDIOVOICEOUTPUTVOLUMEENTRY, k_number_of_xenon_audio_source_outputs> m_output_volume_entries;
    XAUDIOVOICEOUTPUTVOLUME m_output_volume;
};

class c_sound_speaker_mixer
{
public:
    typedef c_flags_no_init<e_platform_sound_source_bit, unsigned long, k_number_of_platform_sound_source_flags> c_source_flags;

    c_sound_speaker_mixer(s_xaudio_source_state const * source_state);
    void attenuate_all_speakers(float gain);
    void attenuate_front_speakers(float gain);
    void attenuate_rear_speakers(float gain);
    void attenuate_center_channel_speakers(float gain, float lfe_folddown_gain, c_source_flags flags);
    void attenuate_lfe_channel(float gain, c_source_flags flags);
    void attenuate_all_but_lfe_channel(float gain);
    void set_first_person_weapon_stereo_pan(float left_send_gain, float right_send_gain);
    void set_stereo_pan(float left_send_gain, float right_send_gain);
    void set_left_stereo_pan(float left_send_gain, float right_send_gain);
    void set_right_stereo_pan(float left_send_gain, float right_send_gain);
    void set_speaker_volumes(long channel_count, s_xaudio_platform_output * platform_output);

private:
    void update_volumes(c_wrapped_array<e_xaudio_output_speaker> speakers, float gain);
    void combine_speaker_output(s_xaudio_platform_output * platform_output, unsigned long speaker_offset, unsigned long speaker_stride, float left_pan_gain, float right_pan_gain);

    s_static_array<float, k_number_of_xaudio_output_speakers> m_speaker_gains;
    s_static_array<s_static_array<float, k_number_of_xaudio_stereo_channels>, k_number_of_xaudio_stereo_channels> m_stereo_gains;
};

class c_sound_xaudio_xenon_mix_master
{
public:
    void set_global_mixes(s_sound_surround_mix_definition const * first_person_mix, s_sound_surround_mix_definition const * ambient_surround_mix, s_sound_global_mix_configuration const * global_mix);
    void set_pause_gain(float pause_gain);
    void source_initialize_properties(long source_index, s_platform_sound_source_properties const * source_properties, s_platform_sound_effect_properties const * effect_properties);
    void source_update_properties(long source_index, s_platform_sound_source_properties const * source_properties, s_platform_sound_effect_properties const * effect_properties, bool set_gain_only);
    void player_voice_update_properties(long player_voice_index, s_platform_sound_player_voice_properties const * properties);
    s_xaudio_source_state const * get_source_state(long source_index) const;
    bool is_radio_active(void) const;
    void update_mix(c_xenon_audio_source_manager * source_manager, c_xenon_audio_voice_manager * voice_manager, c_xenon_audio_dsp_manager * dsp_manager);

private:
    s_xaudio_source_state * get_mutable_source_state(long source_index);
    void update_voice_center_mix(IXAudioVoice * voice, s_sound_center_mix_definition const * center_mix);
    void update_source_hardware_output(c_xenon_audio_source_manager * source_manager, c_xenon_audio_voice_manager * voice_manager, long source_index);
    void update_player_voice_hardware_output(c_xenon_audio_source_manager * source_manager, c_xenon_audio_voice_manager * voice_manager, long player_voice_index);
    s_sound_center_mix_definition const * get_active_center_mix(void) const;
    s_sound_center_mix_definition const * get_active_radio_center_mix(void) const;
    void source_get_output(long source_index, long channel_count, s_xaudio_platform_output * platform_output);
    real_decibel get_3d_attenuation(long channel_count) const;
    real_decibel get_first_person_attenuation(long channel_count) const;
    real_decibel get_lfe_folddown_attenuation(long channel_count) const;

    s_static_array<s_xaudio_source_state, k_maximum_xaudio_sources> m_source_states;
    s_static_array<s_platform_sound_player_voice_properties, k_maximum_xaudio_player_voices> m_player_voice_properties;
    s_xaudio_voice_setup m_voice_setup;
    s_sound_surround_mix_definition m_first_person_surround_mix;
    s_sound_surround_mix_definition m_ambient_surround_mix;
    s_sound_global_mix_configuration m_global_mix;
    float m_pause_gain;
    bool m_surround_sound_enabled;
    bool m_radio_active;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_MIX_MASTER_H__

