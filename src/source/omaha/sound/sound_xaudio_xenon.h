#pragma once
#ifndef __SOUND_XAUDIO_XENON_H__
#define __SOUND_XAUDIO_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_math.h"
#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

enum e_sound_speaker_encoding
{
    _sound_effect_none = 0,
    _sound_output_front_speakers,
    _sound_output_rear_speakers,
    _sound_output_center_speakers,
    k_number_of_platform_sound_effects,
};

enum e_platform_sound_source_bit
{
    _platform_sound_source_suppress_default_output_bit = 0,
    _platform_sound_source_use_center_channel_bit,
    _platform_sound_source_suppress_global_effects_bit,
    _platform_sound_source_bypass_global_effects_bit,
    _platform_sound_source_ambient_mix_bit,
    _platform_sound_source_override_speaker_output_bit,
    _platform_sound_source_ignore_stereo_headroom_bit,
    _platform_sound_source_not_spatialized_yet_bit,
    _platform_sound_source_show_in_debug_bit,
    _platform_sound_source_play_naked_bit,
    _platform_sound_source_use_first_person_weapon_stereo_mix_bit,
    _platform_sound_source_is_music_bit,
    _platform_sound_source_fake_spatialization_if_no_object_bit,
    _platform_sound_source_spatialize_gain_only_bit,
    _platform_sound_source_lfe_channel_only_bit,
    _platform_sound_source_use_lfe_folddown_bit,
    k_number_of_platform_sound_source_flags,
};

enum e_sound_radio_mix_setting
{
    _sound_radio_mix_setting_full = 0,
    _sound_radio_mix_setting_3d,
    _sound_radio_mix_setting_none,
    k_number_of_sound_radio_mix_settings,
};

enum e_platform_sound_effect_type
{
    _platform_sound_effect_type_none = 0,
    _platform_sound_effect_type_radio,
};

enum e_xaudio_output_speaker
{
    _xaudio_output_speaker_front_left = 0,
    _xaudio_output_speaker_front_right,
    _xaudio_output_speaker_front_center,
    _xaudio_output_speaker_low_frequency,
    _xaudio_output_speaker_back_left,
    _xaudio_output_speaker_back_right,
    k_number_of_xaudio_output_speakers,
};

enum e_xaudio_stereo_channel
{
    _xaudio_stereo_left = 0,
    _xaudio_stereo_right,
    k_number_of_xaudio_stereo_channels,
};

enum e_xenon_audio_source_output
{
    _xenon_audio_source_output_speakers = 0,
    _xenon_audio_source_output_first_reverb,
    _xenon_audio_source_output_second_reverb,
    _xenon_audio_source_output_headset,
    _xenon_audio_source_output_obstruction,
    _xenon_audio_source_output_occlusion,
    _xenon_audio_source_output_radio,
    k_number_of_xenon_audio_source_outputs,
};

enum e_sound_xaudio_source_state_bit
{
    _sound_xaudio_source_state_using_3d_bit = 0,
    k_number_of_sound_xaudio_source_state_flags,
};

enum
{
    k_number_of_xaudio_headset_outputs = 4,
    k_number_of_xaudio_radio_outputs = 1,
    k_maximum_xaudio_source_channels = 6,
    k_maximum_xaudio_sources = 196,
    k_maximum_xaudio_player_voices = 16,
    k_maximum_xaudio_voices = k_maximum_xaudio_sources + k_maximum_xaudio_player_voices,
};

/* ---------- definitions */

struct s_platform_sound_listener
{
    real_point3d position;
    vector3d velocity;
    vector3d forward;
    vector3d up;
};

struct s_platform_sound_source_properties
{
    long listener_index;
    long samples_per_second;
    float pitch_in_cents;
    real_decibel gain_db;
    short sound_class_index;
    short override_speaker_index;
    real_decibel direct_path_gain_db;
    real_decibel reverb_gain_db;
    real_decibel first_person_gain_db;
    real_decibel left_stereo_mix_db;
    real_decibel right_stereo_mix_db;
    real_decibel lfe_gain_db;
    float cone_rolloff_factor;
    s_sound_transmission_envelope transmission;
    float obstruction;
    float occlusion;
    short output_3d_channel_index;
    real_decibel output_3d_gain_db;
    long hardware_synch_id;
    c_flags_no_init<e_platform_sound_source_bit, unsigned long, k_number_of_platform_sound_source_flags> flags;
    e_sound_speaker_encoding effect_type;
    s_static_array<real_decibel, k_number_of_positional_speakers> override_speaker_gain_db;
};

struct s_platform_sound_effect_properties
{
    long effect_index;
    e_platform_sound_effect_type type;
    c_enum<e_sound_radio_mix_setting, long, _sound_radio_mix_setting_full, k_number_of_sound_radio_mix_settings> radio_mix_setting;
    unsigned char effect_parameters[52];
    long headset_output_index;
};

struct s_platform_sound_status
{
    c_big_flags<k_maximum_xaudio_sources> available_sources;
    s_static_array<long, k_number_of_sound_channel_types> source_first_indices;
    s_static_array<long, k_number_of_sound_channel_types> source_one_past_last_indices;
    c_big_flags<k_maximum_xaudio_voices> available_voices;
};

struct s_platform_sound_player_voice_properties
{
    bool active;
    long player_index;
    real_decibel gain_db;
    real_decibel direct_path_gain_db;
    real_decibel reverb_gain_db;
    float obstruction;
    float occlusion;
    short output_3d_channel_index;
    s_sound_transmission_envelope transmission;
};

struct s_xaudio_voice_setup
{
    float same_channel_crossfade;
    float opposite_channel_crossfade;
};

struct s_xaudio_voice_mix_state
{
    long channel_count;
    s_sound_transmission_envelope transmission;
    float cone_rolloff_factor;
    float obstruction;
    float occlusion;
    real_decibel lfe_gain_db;
};

struct s_xaudio_source_state
{
    c_flags_no_init<e_platform_sound_source_bit, unsigned long, k_number_of_platform_sound_source_flags> flags;
    c_flags_no_init<e_sound_xaudio_source_state_bit, unsigned long, k_number_of_sound_xaudio_source_state_flags> xaudio_flags;
    c_flags_no_init<unsigned long, unsigned long, k_number_of_xaudio_headset_outputs> headset_outputs;
    e_sound_speaker_encoding speaker_encoding;
    long samples_per_second;
    float pitch_in_cents;
    float cone_rolloff_factor;
    s_sound_transmission_envelope transmission;
    real_decibel gain_db;
    real_decibel first_person_gain_db;
    real_decibel spatial_gain_db;
    real_decibel direct_path_gain_db;
    real_decibel reverb_gain_db;
    real_decibel left_stereo_db;
    real_decibel right_stereo_db;
    real_decibel lfe_gain_db;
    c_enum_no_init<e_sound_radio_mix_setting, long, _sound_radio_mix_setting_full, k_number_of_sound_radio_mix_settings> radio_mix_setting;
    s_static_array<real_decibel, k_number_of_positional_speakers> override_speaker_gain_db;
    float obstruction;
    float occlusion;
};

struct s_xaudio_platform_output
{
    c_static_sized_dynamic_array<float, k_number_of_xaudio_output_speakers * k_maximum_xaudio_source_channels> speaker_gains;
    float direct_gain;
    float reverb_gain;
    float pitch_in_octaves;
    float direct_obstruction;
    float reverb_occlusion;
    float radio_send;
    long channel_count;
    c_flags_no_init<unsigned long, unsigned long, k_number_of_xaudio_headset_outputs> headset_outputs;

    float & get_channel_speaker(long channel_index, long channel_stride, e_xaudio_output_speaker speaker)
    {
        return speaker_gains[speaker * channel_stride + channel_index];
    }
};

/* ---------- prototypes */

extern bool sound_xaudio_xenon_get_custom_music_playing(void);
extern void * sound_xaudio_xenon_allocate_packet_completion_event(void * packet_context);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_H__

