#pragma once
#ifndef __SOUND_XAUDIO_XENON_MIX_MASTER_H__
#define __SOUND_XAUDIO_XENON_MIX_MASTER_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_math.h"

/* ---------- constants */

enum e_xaudio_output_speaker
{
	_xaudio_output_speaker_front_left = 0,
	_xaudio_output_speaker_front_right,
	_xaudio_output_speaker_front_center,
	_xaudio_output_speaker_low_frequency,
	_xaudio_output_speaker_back_left,
	_xaudio_output_speaker_back_right,
	k_number_of_xaudio_output_speakers
};

/* ---------- definitions */

struct s_xaudio_voice_mix_state
{
	long channel_count;
	s_sound_transmission_envelope transmission_envelope;
	float gain;
	float obstruction;
	float occlusion;
	real_decibel low_frequency_gain_db;
};

struct s_xaudio_voice_setup
{
	float direct_gain;
	float crossbleed_gain;
};

struct s_xaudio_platform_output
{
	c_static_sized_dynamic_array<float, 36> speaker_volumes;
	float reverb_send_gain;
	float reverb_gain;
	float pitch_in_octaves;
	float obstruction;
	float occlusion;
	float radio_gain;
	long radio_user_index;
	unsigned long radio_user_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_MIX_MASTER_H__

