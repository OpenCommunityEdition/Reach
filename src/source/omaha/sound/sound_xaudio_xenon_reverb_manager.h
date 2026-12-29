#pragma once
#ifndef __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__
#define __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\sound\xenon\xaudio_effects.h"

#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_dsp_settings_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_xenon_audio_dsp_manager;

struct s_platform_sound_listener_reverb
{
    s_sound_reverb_settings const * settings; // 0x0
    s_sound_azimuth_image azimuth_image; // 0x4
    float volume; // 0x14
};

class c_xenon_audio_reverb_manager
{
public:
    s_static_array<IXAudioSubmixVoice *, 2> m_submix_voices; // 0x0

    void initialize(c_xenon_audio_dsp_manager * dsp_manager);
    void dispose(void);
    void update_reverbs(long reverb_count, s_platform_sound_listener_reverb const * reverbs);

private:
    void update_reverb(long reverb_index, s_platform_sound_listener_reverb const * reverb);

    s_static_array<s_sound_reverb_settings, 2> m_reverb_settings; // 0x8
    s_static_array<float, 2> m_reverb_volumes; // 0x68
    s_static_array<s_sound_azimuth_image, 2> m_reverb_azimuth_images; // 0x70
    bool m_force_update; // 0x90
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_REVERB_MANAGER_H__

