#pragma once
#ifndef __SOUND_XAUDIO_XENON_3D_VOICE_H__
#define __SOUND_XAUDIO_XENON_3D_VOICE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\sound\sound_xaudio_xenon_mix_master.h"

/* ---------- constants */

/* ---------- definitions */

struct X3DAUDIO_LISTENER;
struct s_platform_sound_voice_update_definition;

class c_xaudio_voice_speaker_datum
{
public:
	void calculate(
		unsigned char const (&x3daudio_instance)[20],
		X3DAUDIO_LISTENER const * listener,
		s_platform_sound_voice_update_definition const * definition,
		float time_delta);
	void get_platform_output(
		s_xaudio_voice_mix_state const * mix_state,
		s_xaudio_voice_setup const * voice_setup,
		s_xaudio_platform_output * in_out_platform_output,
		float * out_gain);

private:
	s_static_array<float, k_number_of_xaudio_output_speakers> m_speaker_volumes;
	float m_doppler_frequency_shift;
	float m_reverb_level;
	float m_distance;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_3D_VOICE_H__

