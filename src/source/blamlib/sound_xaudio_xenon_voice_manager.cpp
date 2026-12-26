#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\blamlib\\sound_xaudio_xenon_voice_manager.cpp"

/* ---------- headers */

#include "blamlib\sound_xaudio_xenon_voice_manager.h"

#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_manager_platform_playback.h"
#include "omaha\sound\sound_xaudio_xenon_3d_voice.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void copy_to_xaudio_vector(D3DVECTOR & destination, vector3d const & source);
static void copy_to_xaudio_position(D3DVECTOR & destination, real_point3d const & source);

/* ---------- globals */

/* ---------- public code */

void c_xenon_audio_voice_manager::initialize(c_xenon_audio_source_manager * source_manager, float speed_of_sound)
{
    X3DAudioInitialize(SPEAKER_5POINT1, speed_of_sound, m_x3daudio_instance);
    m_source_manager = source_manager;
}

void c_xenon_audio_voice_manager::dispose(void)
{
    m_source_manager = NULL;
}

void c_xenon_audio_voice_manager::update_listeners(
    s_platform_sound_listener const * listeners,
    c_flags<long, unsigned long, k_number_of_output_users> valid_listeners)
{
    m_valid_listeners = valid_listeners;
    for (long listener_index = 0; listener_index < k_number_of_output_users; listener_index++)
    {
        if (m_valid_listeners.test(listener_index))
        {
            X3DAUDIO_LISTENER * hardware_listener = &m_listeners[listener_index];
            copy_to_xaudio_vector(hardware_listener->OrientFront, listeners[listener_index].forward);
            copy_to_xaudio_vector(hardware_listener->OrientTop, listeners[listener_index].up);
            copy_to_xaudio_position(hardware_listener->Position, listeners[listener_index].position);
            copy_to_xaudio_vector(hardware_listener->Velocity, listeners[listener_index].velocity);
        }
    }
}

void c_xenon_audio_voice_manager::update_voice_status(s_platform_sound_status * status)
{
    status->available_voices.set_all();
    for (long source_index = 0; source_index < k_maximum_xaudio_sources; source_index++)
    {
        status->available_voices.set(source_index, status->available_sources.test(source_index));
    }
}

bool c_xenon_audio_voice_manager::voice_is_idle_async(long voice_index)
{
    return true;
}

void c_xenon_audio_voice_manager::voice_initialize_properties(long voice_index)
{
}

void c_xenon_audio_voice_manager::voice_update_properties(
    long voice_index,
    s_platform_sound_voice_update_definition const * definition,
    float time_delta)
{
    if (m_valid_listeners.test(definition->listener_index))
    {
        X3DAUDIO_LISTENER * listener = &m_listeners[static_cast<e_output_user_index>(definition->listener_index)];
        m_voices[voice_index].calculate(m_x3daudio_instance, listener, definition, time_delta);
    }
}

void c_xenon_audio_voice_manager::voice_get_platform_output(
    long voice_index,
    s_xaudio_voice_mix_state const * mix_state,
    s_xaudio_voice_setup const * voice_setup,
    s_xaudio_platform_output * in_out_platform_output,
    float * out_gain)
{
    m_voices[voice_index].get_platform_output(mix_state, voice_setup, in_out_platform_output, out_gain);
}

/* ---------- private code */

static void copy_to_xaudio_vector(D3DVECTOR & destination, vector3d const & source)
{
    destination.x = source.i;
    destination.y = source.j;
    destination.z = source.k;
}

static void copy_to_xaudio_position(D3DVECTOR & destination, real_point3d const & source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}
