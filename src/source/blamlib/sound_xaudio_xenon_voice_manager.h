#pragma once
#ifndef __SOUND_XAUDIO_XENON_VOICE_MANAGER_H__
#define __SOUND_XAUDIO_XENON_VOICE_MANAGER_H__

/* ---------- headers */

#include <xtl.h>
#include <x3daudio.h>

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\sound\sound_xaudio_xenon.h"
#include "omaha\sound\sound_xaudio_xenon_3d_voice.h"

/* ---------- constants */

/* ---------- definitions */

class c_xenon_audio_voice_manager
{
public:
    void initialize(c_xenon_audio_source_manager * source_manager, float speed_of_sound);
    void dispose(void);
    void update_listeners(
        s_platform_sound_listener const * listeners,
        c_flags<long, unsigned long, k_number_of_output_users> valid_listeners);
    static void update_voice_status(s_platform_sound_status * status);
    static bool voice_is_idle_async(long voice_index);
    static void voice_initialize_properties(long voice_index);
    void voice_update_properties(
        long voice_index,
        s_platform_sound_voice_update_definition const * definition,
        float time_delta);
    void voice_get_platform_output(
        long voice_index,
        s_xaudio_voice_mix_state const * mix_state,
        s_xaudio_voice_setup const * voice_setup,
        s_xaudio_platform_output * in_out_platform_output,
        float * out_gain);

private:
    c_xenon_audio_source_manager * m_source_manager; // 0x0
    s_static_array<X3DAUDIO_LISTENER, k_number_of_output_users> m_listeners; // 0x4
    c_flags<long, unsigned long, k_number_of_output_users> m_valid_listeners; // 0xD4
    s_static_array<c_xaudio_voice_speaker_datum, k_maximum_xaudio_voices> m_voices; // 0xD8
    X3DAUDIO_HANDLE m_x3daudio_instance; // 0x1EA8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_VOICE_MANAGER_H__

