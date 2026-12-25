#pragma once
#ifndef __GAME_SOUND_DEFINITIONS_H__
#define __GAME_SOUND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\sound\real_decibel.h"
#include "omaha\cseries\location.h"

/* ---------- constants */

static float const k_ln2_gain = 0.6931472f;
static float const k_ln10_gain = 2.3025851f;
static float const k_speed_of_sound = 111.548553f;

enum e_sound_channel_type
{
    _sound_channel_type_mono = 0,
    _sound_channel_type_stereo,
    _sound_channel_type_quad,
    _sound_channel_type_5_dot_1,
    _sound_channel_type_codec,
    k_number_of_sound_channel_types,
};

enum e_sound_sample_rate
{
    _sound_sample_rate_22k = 0,
    _sound_sample_rate_44k,
    _sound_sample_rate_32k,
};

enum e_sound_volume_type
{
    _sound_volume_sphere = 0,
    _sound_volume_cylinder,
    _sound_volume_pill,
    k_number_of_sound_volume_types,
};

enum e_sound_gain_scale_type
{
    _sound_gain_scale_linear = 0,
    _sound_gain_scale_intensity,
    _sound_gain_scale_power,
    _sound_gain_scale_inverse_power,
    _sound_gain_scale_ease_in_out,
    k_number_of_sound_gain_scale_types,
};

/* ---------- definitions */

struct s_sound_location
{
    real_point3d position;
    real_quaternion orientation;
    vector3d translational_velocity;
    s_location game_location;
};

static real_decibel const k_maximum_sound_gain_db = { 0.0f };
static real_decibel const k_minimum_sound_gain_db = { -64.0f };

struct s_sound_surround_mix_definition
{
    real_decibel front_surround_mix;
    real_decibel rear_surround_mix;
};

struct s_sound_center_mix_definition
{
    real_decibel front_speaker_gain_db;
    real_decibel center_speaker_gain_db;
};

struct s_sound_global_mix_configuration
{
    real_decibel mono_unspatialized_attenuation_db;
    real_decibel stereo_to_3d_attenuation_db;
    real_decibel surround_to_stereo_attenuation_db;
    s_sound_center_mix_definition surround_center_mix;
    s_sound_center_mix_definition stereo_center_mix;
    s_sound_center_mix_definition surround_radio_center_mix;
    s_sound_center_mix_definition stereo_radio_center_mix;
    real_decibel stereo_unspatialized_attenuation_db;
    real_decibel quad_lfe_folddown_attenuation_db;
    float unknown34[8];
    float left_right_bleed;
    float unknown58;
};

struct s_sound_distance_parameters
{
    float dont_obstruct_distance;
    float dont_play_distance;
    float attack_distance;
    float minimum_distance;
    float sustain_begin_distance;
    float sustain_end_distance;
    float maximum_distance;
    float sustain_db;
};

struct s_sound_playback_parameter
{
    float scale_lower_bound;
    float scale_upper_bound;
    float random_base;
    float random_variance;
};

/* ---------- prototypes */

extern float real_decibels_to_gain(real_decibel gain_db);
extern float power_10(float exponent);
extern real_decibel convert_real_to_decibels_direct(float gain_in_decibels);
extern real_decibel pin_gain_db(real_decibel gain_db);
extern real_decibel real_decibel_interpolate(e_sound_gain_scale_type scale_type, real_decibel start_gain, real_decibel end_gain, float t);
extern real_decibel scale_real_decibel(e_sound_gain_scale_type scale_type, real_decibel gain_db, float scale);
extern real_decibel real_decibel_difference(real_decibel start, real_decibel end);
extern real_decibel real_gain_to_decibels(float gain);
extern float sound_playback_parameter_get_value(s_sound_playback_parameter const * parameter, unsigned long * in_out_random_seed, float scale);
extern void sound_location_set_forward(s_sound_location * sound_location, vector3d const * forward);
extern void sound_location_set_identity_forward(s_sound_location * sound_location);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SOUND_DEFINITIONS_H__
