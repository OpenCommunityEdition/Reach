#pragma once
#ifndef __SOUND_DSP_SETTINGS_DEFINITIONS_H__
#define __SOUND_DSP_SETTINGS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\sound\real_decibel.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_sound_look_up_table_distortion_flags
{
    _sound_look_up_table_distortion_interpolate_bit = 0,
    k_number_of_sound_look_up_table_distortion_flags
};

enum e_sound_equalizer_band_type
{
    k_number_of_sound_equalizer_band_types = 5
};

/* ---------- definitions */

struct s_sound_reverb_settings
{
    real_decibel room_intensity; // 0x0
    real_decibel room_intensity_hf; // 0x4
    float room_rolloff; // 0x8
    float decay_time; // 0xC
    float decay_hf_ratio; // 0x10
    real_decibel reflections_intensity; // 0x14
    float reflections_delay; // 0x18
    real_decibel reverb_intensity; // 0x1C
    float reverb_delay; // 0x20
    float diffusion; // 0x24
    float density; // 0x28
    float hf_reference; // 0x2C
};

struct s_sound_lowpass_settings
{
    float cutoff_frequency; // 0x0
    real_decibel output_gain; // 0x4
};

struct s_sound_look_up_table_distortion_settings
{
    long table_size; // 0x0
    float noise_amount; // 0x4
    c_flags_no_init<e_sound_look_up_table_distortion_flags, unsigned long, k_number_of_sound_look_up_table_distortion_flags> flags; // 0x8
};

struct s_sound_equalizer_band_settings
{
    c_enum_no_init<e_sound_equalizer_band_type, long, 0, k_number_of_sound_equalizer_band_types> type; // 0x0
    float frequency; // 0x4
    real_decibel gain; // 0x8
    float q; // 0xC
};

struct s_sound_equalizer_settings
{
    real_decibel input_gain; // 0x0
    real_decibel output_gain; // 0x4
    s_tag_block bands; // 0x8
};

struct s_tag_struct_definition;

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_struct_definition global_sound_reverb_block;
extern s_tag_struct_definition global_sound_lowpass_block;

/* ---------- public code */

#endif // __SOUND_DSP_SETTINGS_DEFINITIONS_H__

