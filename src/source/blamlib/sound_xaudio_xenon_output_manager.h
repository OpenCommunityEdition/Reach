#pragma once
#ifndef __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__
#define __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\sound_xaudio_xenon.h"

/* ---------- constants */

/* ---------- definitions */

class c_xenon_audio_output_manager
{
public:
    c_wrapped_array<XAUDIOVOICEOUTPUTENTRY> get_source_output(e_sound_channel_type channel_type);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_OUTPUT_MANAGER_H__

