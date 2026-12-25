#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_3d_voice.cpp"

/* ---------- headers */

#include <xtl.h>
#include <x3daudio.h>
#include <float.h>
#include <math.h>

#include "omaha\sound\sound_xaudio_xenon_3d_voice.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_manager_platform_playback.h"
#include "omaha\sound\sound_math.h"
#include "omaha\sound\sound_xaudio_xenon_mix_master.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void copy_to_xaudio_vector(D3DVECTOR & destination, vector3d const & source)
{
	destination.x = source.i;
	destination.y = source.j;
	destination.z = source.k;
}

void copy_to_xaudio_position(D3DVECTOR & destination, real_point3d const & source)
{
	destination.x = source.x;
	destination.y = source.y;
	destination.z = source.z;
}

void c_xaudio_voice_speaker_datum::calculate(
	unsigned char const (&x3daudio_instance)[20],
	X3DAUDIO_LISTENER const * listener,
	s_platform_sound_voice_update_definition const * definition,
	float time_delta)
{
	X3DAUDIO_EMITTER emitter = {};

	copy_to_xaudio_vector(emitter.OrientFront, definition->forward);
	copy_to_xaudio_vector(emitter.OrientTop, definition->up);
	copy_to_xaudio_position(emitter.Position, definition->position);
	copy_to_xaudio_vector(emitter.Velocity, definition->velocity);

	float channel_azimuths[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

	emitter.ChannelCount = 1;
	emitter.ChannelRadius = 0.0f;
	emitter.pChannelAzimuths = channel_azimuths;

	X3DAUDIO_DISTANCE_CURVE_POINT one_curve_points[2] = { { 0.0f, 1.0f }, { 1.0f, 1.0f } };
	X3DAUDIO_DISTANCE_CURVE one_curve = { one_curve_points, 2 };
	X3DAUDIO_DISTANCE_CURVE_POINT zero_volume_curve_points[2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f } };
	X3DAUDIO_DISTANCE_CURVE zero_volume_curve = { zero_volume_curve_points, 2 };

	emitter.pVolumeCurve = &one_curve;

	unsigned long flags =
		X3DAUDIO_CALCULATE_MATRIX |
		X3DAUDIO_CALCULATE_LPF_DIRECT |
		X3DAUDIO_CALCULATE_LPF_REVERB |
		X3DAUDIO_CALCULATE_REVERB |
		X3DAUDIO_CALCULATE_DOPPLER |
		X3DAUDIO_CALCULATE_ZEROCENTER;

	if (TEST_BIT(definition->flags, 0) || TEST_BIT(definition->flags, 1))
	{
		flags |= X3DAUDIO_CALCULATE_REDIRECT_TO_LFE;
		emitter.pLFECurve = &one_curve;
	}
	else
	{
		emitter.pLFECurve = &zero_volume_curve;
	}

	if (TEST_BIT(definition->flags, 0))
	{
		emitter.pLPFDirectCurve = &zero_volume_curve;
		emitter.pReverbCurve = &zero_volume_curve;
	}
	else
	{
		emitter.pReverbCurve = &one_curve;
	}

	emitter.CurveDistanceScaler = FLT_MAX;

	X3DAUDIO_DSP_SETTINGS dsp_settings = {};
	dsp_settings.pMatrixCoefficients = m_speaker_volumes.get_elements();
	dsp_settings.SrcChannelCount = emitter.ChannelCount;
	dsp_settings.DstChannelCount = k_number_of_xaudio_output_speakers;

	X3DAudioCalculate(x3daudio_instance, listener, &emitter, flags, &dsp_settings);

	xchg(m_speaker_volumes[_xaudio_output_speaker_front_left], m_speaker_volumes[_xaudio_output_speaker_front_right]);
	xchg(m_speaker_volumes[_xaudio_output_speaker_back_left], m_speaker_volumes[_xaudio_output_speaker_back_right]);

	m_reverb_level = dsp_settings.ReverbLevel;
	m_distance = dsp_settings.EmitterToListenerDistance;
	m_doppler_frequency_shift = dsp_settings.DopplerFactor;
	assert_tag_debug_untracked_jul_11_2011(159, m_doppler_frequency_shift>0.0f);
}

double bend_to_octaves(double bend)
{
	return log(bend) / k_ln2_gain;
}

void apply_crossbleed_with_equal_power(float * left, float * right, float direct_gain, float crossbleed_gain)
{
	float left_mix = *left;
	float right_mix = *right;
	float original_power = left_mix * left_mix + right_mix * right_mix;

	left_mix = left_mix * direct_gain + right_mix * crossbleed_gain;
	right_mix = right_mix * direct_gain + left_mix * crossbleed_gain;

	float new_power = left_mix * left_mix + right_mix * right_mix;
	if (new_power > k_valid_real_epsilon)
	{
		float scale_factor = square_root(original_power / new_power);
		left_mix *= scale_factor;
		right_mix *= scale_factor;
	}

	*left = left_mix;
	*right = right_mix;
}

void c_xaudio_voice_speaker_datum::get_platform_output(
	s_xaudio_voice_mix_state const * mix_state,
	s_xaudio_voice_setup const * voice_setup,
	s_xaudio_platform_output * in_out_platform_output,
	float * out_gain)
{
	assert_tag_debug_untracked_jul_11_2011(201, mix_state);
	assert_tag_debug_untracked_jul_11_2011(202, in_out_platform_output);

	float falloff = calculate_distance_attenuation(mix_state->transmission, m_distance);
	float voice_gain = mix_state->cone_rolloff_factor;

	if (out_gain)
	{
		*out_gain = falloff * voice_gain;
	}

	in_out_platform_output->radio_send = 1.0 - falloff * voice_gain;
	in_out_platform_output->speaker_gains.resize(mix_state->channel_count * k_number_of_xaudio_output_speakers);
	in_out_platform_output->reverb_gain = m_reverb_level * falloff * voice_gain;
	in_out_platform_output->pitch_in_octaves = bend_to_octaves(m_doppler_frequency_shift);
	in_out_platform_output->direct_obstruction = mix_state->obstruction;
	in_out_platform_output->reverb_occlusion = mix_state->occlusion;

	m_speaker_volumes[_xaudio_output_speaker_low_frequency] *= real_decibels_to_gain(mix_state->lfe_gain_db);

	for (long index = 0, volume_count = in_out_platform_output->speaker_gains.count(); index < volume_count; index++)
	{
		long xaudio_speaker = index / mix_state->channel_count;
		in_out_platform_output->speaker_gains[index] = m_speaker_volumes[xaudio_speaker] * falloff * voice_gain;
	}

	for (long sound_channel_index = 0; sound_channel_index < mix_state->channel_count; sound_channel_index++)
	{
		apply_crossbleed_with_equal_power(
			&in_out_platform_output->speaker_gains[_xaudio_output_speaker_front_left * mix_state->channel_count + sound_channel_index],
			&in_out_platform_output->speaker_gains[_xaudio_output_speaker_front_right * mix_state->channel_count + sound_channel_index],
			voice_setup->same_channel_crossfade,
			voice_setup->opposite_channel_crossfade);
		apply_crossbleed_with_equal_power(
			&in_out_platform_output->speaker_gains[_xaudio_output_speaker_back_left * mix_state->channel_count + sound_channel_index],
			&in_out_platform_output->speaker_gains[_xaudio_output_speaker_back_right * mix_state->channel_count + sound_channel_index],
			voice_setup->same_channel_crossfade,
			voice_setup->opposite_channel_crossfade);
	}
}

/* ---------- private code */
