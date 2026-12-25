#pragma once
#ifndef __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__
#define __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\sound_xaudio_xenon.h"

/* ---------- constants */

/* ---------- definitions */

class c_xenon_audio_dsp_manager;
class c_xenon_audio_reverb_manager;

class c_xenon_audio_output_manager
{
public:
    void initialize(c_xenon_audio_reverb_manager * reverb_manager, c_xenon_audio_dsp_manager * dsp_manager);
    c_wrapped_array<XAUDIOVOICEOUTPUTENTRY> get_source_output(e_sound_channel_type channel_type);

private:
    s_static_array<s_static_array<XAUDIOVOICEOUTPUTENTRY, k_number_of_xenon_audio_source_outputs>, k_number_of_sound_channel_types> m_source_outputs;
};

/* ---------- prototypes */

extern XAUDIOVOICEOUTPUTENTRY make_xaudio_voice_output_entry(IXAudioVoice * voice, XAUDIOCHANNELMAP * channel_map);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__
