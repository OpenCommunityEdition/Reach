#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_reverb_manager.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_reverb_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\sound\sound_xaudio_xenon_dsp_manager.h"

#include <string.h>
#include <xtl.h>

/* ---------- constants */

enum
{
    XAUDIOFXID_REVERB = 3,
    XAUDIOFXPARAMID_REVERB_I3DL2PARAMS = 1,
};

enum e_reverb_speaker
{
    _reverb_speaker_front_left = 0,
    _reverb_speaker_front_right,
    _reverb_speaker_back_left,
    _reverb_speaker_back_right,
    k_number_of_reverb_speakers,
};

static float const k_front_left_ranges[6] =
{
    -k_eighth_circle,
    3.0f * k_eighth_circle,
    k_full_circle - k_eighth_circle,
    k_full_circle,
    -k_full_circle,
    3.0f * k_eighth_circle - k_full_circle,
};

static float const k_front_right_ranges[6] =
{
    -3.0f * k_eighth_circle,
    k_eighth_circle,
    k_full_circle - 3.0f * k_eighth_circle,
    k_full_circle,
    -k_full_circle,
    -k_full_circle + k_eighth_circle,
};

static float const k_back_left_ranges[6] =
{
    k_eighth_circle,
    5.0f * k_eighth_circle,
    -k_full_circle + k_eighth_circle,
    -k_full_circle + 5.0f * k_eighth_circle,
    0.0f,
    0.0f,
};

static float const k_back_right_ranges[6] =
{
    3.0f * k_eighth_circle,
    7.0f * k_eighth_circle,
    -k_full_circle + 3.0f * k_eighth_circle,
    -k_full_circle + 7.0f * k_eighth_circle,
    0.0f,
    0.0f,
};

static float const * const k_reverb_speaker_ranges[k_number_of_reverb_speakers] =
{
    k_front_left_ranges,
    k_front_right_ranges,
    k_back_left_ranges,
    k_back_right_ranges,
};

/* ---------- definitions */

struct XAUDIOFXI3DL2REVERBPARAMETERS
{
    long lRoom; // 0x0
    long lRoomHF; // 0x4
    float flRoomRolloffFactor; // 0x8
    float flDecayTime; // 0xC
    float flDecayHFRatio; // 0x10
    long lReflections; // 0x14
    float flReflectionsDelay; // 0x18
    long lReverb; // 0x1C
    float flReverbDelay; // 0x20
    float flDiffusion; // 0x24
    float flDensity; // 0x28
    float flHFReference; // 0x2C
};

/* ---------- prototypes */

float azimuth_intersection(float start1, float end1, float start2, float end2);
float reverb_calculate_speaker_volume(e_reverb_speaker speaker, s_sound_azimuth_image const * azimuth_image);

/* ---------- globals */

/* ---------- public code */

void c_xenon_audio_reverb_manager::initialize(c_xenon_audio_dsp_manager * dsp_manager)
{
    XAUDIOFXINIT reverb_effect_init = { XAUDIOFXID_REVERB, NULL };
    XAUDIOFXINIT const * reverb_effects[1] = { &reverb_effect_init };
    XAUDIOVOICEFXCHAIN effects = { 1, reverb_effects };
    XAUDIOCHANNELMAPENTRY map_entries[k_xaudio_surround_channel_count] =
    {
        { 0, 0, 1.0f },
        { 1, 1, 1.0f },
        { 2, 2, 0.0f },
        { 3, 3, 1.0f },
        { 4, 4, 1.0f },
        { 5, 5, 1.0f },
    };
    XAUDIOVOICEOUTPUTENTRY output_entry;
    XAUDIOVOICEOUTPUT output = { 1, &output_entry };
    output_entry.pDestVoice = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_mix);

    XAUDIOCHANNELMAP map;
    output_entry.pChannelMap = &map;
    map.EntryCount = NUMBEROF(map_entries);
    map.pEntries = map_entries;

    XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
    voice_init.pEffectChain = &effects;
    voice_init.MaxChannelMapEntryCount = NUMBEROF(map_entries);
    voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
    voice_init.Format.SampleRate = k_xaudio_sample_rate;
    voice_init.Format.ChannelCount = 1;
    voice_init.pVoiceOutput = &output;
    voice_init.ProcessingStage = 2;

    for (long reverb_index = 0; reverb_index < m_submix_voices.get_count(); reverb_index++)
    {
        long hr = XAudioCreateSubmixVoice(&voice_init, &m_submix_voices[reverb_index]);
        assert_tag_debug_untracked_jul_11_2011(68, SUCCEEDED(hr));
    }

    m_force_update = true;
}

void c_xenon_audio_reverb_manager::dispose(void)
{
    for (long reverb_index = 0; reverb_index < m_submix_voices.get_count(); reverb_index++)
    {
        m_submix_voices[reverb_index]->Release();
    }
}

float azimuth_intersection(float start1, float end1, float start2, float end2)
{
    float difference = CEILING(end1, end2) - MAX(start1, start2);
    return MAX(difference, 0.0f);
}

float reverb_calculate_speaker_volume(e_reverb_speaker speaker, s_sound_azimuth_image const * azimuth_image)
{
    float intersection =
        azimuth_intersection(azimuth_image->start_angle, azimuth_image->end_angle, k_reverb_speaker_ranges[speaker][0], k_reverb_speaker_ranges[speaker][1]) +
        azimuth_intersection(azimuth_image->start_angle, azimuth_image->end_angle, k_reverb_speaker_ranges[speaker][2], k_reverb_speaker_ranges[speaker][3]) +
        azimuth_intersection(azimuth_image->start_angle, azimuth_image->end_angle, k_reverb_speaker_ranges[speaker][4], k_reverb_speaker_ranges[speaker][5]);
    intersection /= k_pi;
    intersection = interpolate_linear(azimuth_image->unused, intersection, azimuth_image->scale);
    return intersection;
}

void c_xenon_audio_reverb_manager::update_reverbs(long reverb_count, s_platform_sound_listener_reverb const * reverbs)
{
    vassert_tag_debug_untracked_jul_11_2011(260, reverb_count == m_submix_voices.get_count(), "reverb_count==m_xaudio_reverbs.get_count()");

    for (long reverb_index = 0; reverb_index < m_submix_voices.get_count(); reverb_index++)
    {
        update_reverb(reverb_index, &reverbs[reverb_index]);
    }

    m_force_update = false;
}

/* ---------- private code */

void c_xenon_audio_reverb_manager::update_reverb(long reverb_index, s_platform_sound_listener_reverb const * reverb)
{
    bool settings_changed = (reverb->settings != NULL) && (m_force_update || memcmp(&m_reverb_settings[reverb_index], reverb->settings, sizeof(*reverb->settings)) != 0);
    if (settings_changed)
    {
        s_sound_reverb_settings const * settings = reverb->settings;

        XAUDIOFXI3DL2REVERBPARAMETERS params;
        params.lRoom = static_cast<long>(settings->room_intensity.to_real() * 100.0f);
        params.lRoomHF = static_cast<long>(settings->room_intensity_hf.to_real() * 100.0f);
        params.flRoomRolloffFactor = settings->room_rolloff;
        params.flDecayTime = settings->decay_time;
        params.flDecayHFRatio = settings->decay_hf_ratio;
        params.lReflections = static_cast<long>(settings->reflections_intensity.to_real() * 100.0f);
        params.flReflectionsDelay = settings->reflections_delay;
        params.lReverb = static_cast<long>(settings->reverb_intensity.to_real() * 100.0f);
        params.flReverbDelay = settings->reverb_delay;
        params.flDiffusion = 100.0f * settings->diffusion;
        params.flDensity = 100.0f * settings->density;
        params.flHFReference = settings->hf_reference;

        XAUDIOFXPARAM param;
        param.Data.pBuffer = &params;
        param.Data.BufferSize = sizeof(params);
        m_submix_voices[reverb_index]->SetEffectParam(0, XAUDIOFXPARAMID_REVERB_I3DL2PARAMS, XAUDIOFXPARAMTYPE_DATA, &param);
        m_reverb_settings[reverb_index] = *reverb->settings;
    }

    {
        XAUDIOCHANNELVOLUMEENTRY volume_entries[5];
        volume_entries[0].Channel = 0;
        volume_entries[0].Volume = reverb->volume * reverb_calculate_speaker_volume(_reverb_speaker_front_left, &reverb->azimuth_image);
        volume_entries[1].Channel = 1;
        volume_entries[1].Volume = reverb->volume * reverb_calculate_speaker_volume(_reverb_speaker_front_right, &reverb->azimuth_image);
        volume_entries[2].Channel = 4;
        volume_entries[2].Volume = reverb->volume * reverb_calculate_speaker_volume(_reverb_speaker_back_left, &reverb->azimuth_image);
        volume_entries[3].Channel = 5;
        volume_entries[3].Volume = reverb->volume * reverb_calculate_speaker_volume(_reverb_speaker_back_right, &reverb->azimuth_image);
        volume_entries[4].Channel = 3;
        volume_entries[4].Volume = reverb->volume;

        {
            XAUDIOCHANNELVOLUME channel_volume = { 5, volume_entries };
            XAUDIOVOICEOUTPUTVOLUME output_volume;
            {
                XAUDIOVOICEOUTPUTVOLUMEENTRY output_volume_entry = { 0, &channel_volume };
                output_volume.EntryCount = 1;
                output_volume.pEntries = &output_volume_entry;
                m_submix_voices[reverb_index]->SetVoiceOutputVolume(&output_volume);
            }
        }
    }

    m_reverb_volumes[reverb_index] = reverb->volume;
}
