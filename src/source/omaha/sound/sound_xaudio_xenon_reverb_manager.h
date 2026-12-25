#pragma once
#ifndef __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__
#define __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\sound\xenon\xaudio_effects.h"

/* ---------- constants */

/* ---------- definitions */

class c_xenon_audio_reverb_manager
{
public:
    s_static_array<IXAudioSubmixVoice *, 2> m_submix_voices; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__

