/* ---------- headers */

#include "blamlib\sound_xaudio_xenon_output_manager.h"
#include "omaha\sound\sound_xaudio_xenon_dsp_manager.h"
#include "omaha\sound\sound_xaudio_xenon_reverb_manager.h"

/* ---------- constants */

static float const k_mono_speaker_gain = 0.70710677f;

static XAUDIOCHANNELMAPENTRY k_mono_channel_map_entry_storage[6] =
{
    { 0, 0, k_mono_speaker_gain },
    { 0, 1, k_mono_speaker_gain },
    { 0, 2, 0.0f },
    { 0, 3, 0.0f },
    { 0, 4, 0.0f },
    { 0, 5, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_stereo_channel_map_entry_storage[12] =
{
    { 0, 0, 1.0f }, { 1, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 1.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f },
    { 0, 4, 0.0f }, { 1, 4, 0.0f },
    { 0, 5, 0.0f }, { 1, 5, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_quad_channel_map_entry_storage[24] =
{
    { 0, 0, 1.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 1.0f }, { 2, 1, 0.0f }, { 3, 1, 0.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f }, { 2, 2, 0.0f }, { 3, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f }, { 2, 3, 0.0f }, { 3, 3, 0.0f },
    { 0, 4, 0.0f }, { 1, 4, 0.0f }, { 2, 4, 1.0f }, { 3, 4, 0.0f },
    { 0, 5, 0.0f }, { 1, 5, 0.0f }, { 2, 5, 0.0f }, { 3, 5, 1.0f },
};

static XAUDIOCHANNELMAPENTRY k_5_dot_1_channel_map_entry_storage[36] =
{
    { 0, 0, 1.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f }, { 4, 0, 0.0f }, { 5, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 1.0f }, { 2, 1, 0.0f }, { 3, 1, 0.0f }, { 4, 1, 0.0f }, { 5, 1, 0.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f }, { 2, 2, 0.0f }, { 3, 2, 0.0f }, { 4, 2, 1.0f }, { 5, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f }, { 2, 3, 0.0f }, { 3, 3, 0.0f }, { 4, 3, 0.0f }, { 5, 3, 1.0f },
    { 0, 4, 0.0f }, { 1, 4, 0.0f }, { 2, 4, 1.0f }, { 3, 4, 0.0f }, { 4, 4, 0.0f }, { 5, 4, 0.0f },
    { 0, 5, 0.0f }, { 1, 5, 0.0f }, { 2, 5, 0.0f }, { 3, 5, 1.0f }, { 4, 5, 0.0f }, { 5, 5, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_mono_reverb_channel_map_entry_storage[1] =
{
    { 0, 0, 1.0f },
};

static XAUDIOCHANNELMAPENTRY k_stereo_reverb_channel_map_entry_storage[2] =
{
    { 0, 0, 1.0f }, { 1, 0, 1.0f },
};

static XAUDIOCHANNELMAPENTRY k_mono_headset_channel_map_entry_storage[4] =
{
    { 0, 0, 0.0f }, { 0, 1, 0.0f }, { 0, 2, 0.0f }, { 0, 3, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_stereo_headset_channel_map_entry_storage[8] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 0.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_quad_headset_channel_map_entry_storage[16] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 0.0f }, { 2, 1, 0.0f }, { 3, 1, 0.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f }, { 2, 2, 0.0f }, { 3, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f }, { 2, 3, 0.0f }, { 3, 3, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_5_dot_1_headset_channel_map_entry_storage[24] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f }, { 4, 0, 0.0f }, { 5, 0, 0.0f },
    { 0, 1, 0.0f }, { 1, 1, 0.0f }, { 2, 1, 0.0f }, { 3, 1, 0.0f }, { 4, 1, 0.0f }, { 5, 1, 0.0f },
    { 0, 2, 0.0f }, { 1, 2, 0.0f }, { 2, 2, 0.0f }, { 3, 2, 0.0f }, { 4, 2, 0.0f }, { 5, 2, 0.0f },
    { 0, 3, 0.0f }, { 1, 3, 0.0f }, { 2, 3, 0.0f }, { 3, 3, 0.0f }, { 4, 3, 0.0f }, { 5, 3, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_mono_radio_channel_map_entry_storage[1] =
{
    { 0, 0, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_stereo_radio_channel_map_entry_storage[2] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_quad_radio_channel_map_entry_storage[4] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f },
};

static XAUDIOCHANNELMAPENTRY k_5_dot_1_radio_channel_map_entry_storage[6] =
{
    { 0, 0, 0.0f }, { 1, 0, 0.0f }, { 2, 0, 0.0f }, { 3, 0, 0.0f }, { 4, 0, 0.0f }, { 5, 0, 0.0f },
};

static XAUDIOCHANNELMAP k_speaker_channel_maps[k_number_of_sound_channel_types] =
{
    { 6, k_mono_channel_map_entry_storage },
    { 12, k_stereo_channel_map_entry_storage },
    { 24, k_quad_channel_map_entry_storage },
    { 36, k_5_dot_1_channel_map_entry_storage },
    { 0, NULL },
};

static XAUDIOCHANNELMAP k_reverb_channel_maps[k_number_of_sound_channel_types] =
{
    { 1, k_mono_reverb_channel_map_entry_storage },
    { 2, k_stereo_reverb_channel_map_entry_storage },
    { 4, k_quad_channel_map_entry_storage },
    { 6, k_5_dot_1_channel_map_entry_storage },
    { 0, NULL },
};

static XAUDIOCHANNELMAP k_headset_channel_maps[k_number_of_sound_channel_types] =
{
    { 4, k_mono_headset_channel_map_entry_storage },
    { 8, k_stereo_headset_channel_map_entry_storage },
    { 16, k_quad_headset_channel_map_entry_storage },
    { 24, k_5_dot_1_headset_channel_map_entry_storage },
    { 0, NULL },
};

static XAUDIOCHANNELMAP k_radio_channel_maps[k_number_of_sound_channel_types] =
{
    { 1, k_mono_radio_channel_map_entry_storage },
    { 2, k_stereo_radio_channel_map_entry_storage },
    { 4, k_quad_radio_channel_map_entry_storage },
    { 6, k_5_dot_1_radio_channel_map_entry_storage },
    { 0, NULL },
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

XAUDIOVOICEOUTPUTENTRY make_xaudio_voice_output_entry(IXAudioVoice * voice, XAUDIOCHANNELMAP * channel_map)
{
    XAUDIOVOICEOUTPUTENTRY result;
    result.pDestVoice = voice;
    result.pChannelMap = channel_map;
    return result;
}

void c_xenon_audio_output_manager::initialize(
    c_xenon_audio_reverb_manager * reverb_manager,
    c_xenon_audio_dsp_manager * dsp_manager)
{
    IXAudioVoice * first_reverb = reverb_manager->m_submix_voices[0];
    IXAudioVoice * second_reverb = reverb_manager->m_submix_voices[1];
    IXAudioVoice * headset = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_headset);
    IXAudioVoice * obstruction = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_obstruction);
    IXAudioVoice * occlusion = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_occlusion);
    IXAudioVoice * radio = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_radio_distortion);
    IXAudioVoice * global_mix = dsp_manager->get_global_dsp_effect(_sound_xaudio_dsp_effect_mix);

    for (long channel_type = 0; channel_type < k_number_of_sound_channel_types; channel_type++)
    {
        m_source_outputs[channel_type][_xenon_audio_source_output_speakers] =
            make_xaudio_voice_output_entry(global_mix, &k_speaker_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_first_reverb] =
            make_xaudio_voice_output_entry(first_reverb, &k_reverb_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_second_reverb] =
            make_xaudio_voice_output_entry(second_reverb, &k_reverb_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_headset] =
            make_xaudio_voice_output_entry(headset, &k_headset_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_obstruction] =
            make_xaudio_voice_output_entry(obstruction, &k_speaker_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_occlusion] =
            make_xaudio_voice_output_entry(occlusion, &k_reverb_channel_maps[channel_type]);
        m_source_outputs[channel_type][_xenon_audio_source_output_radio] =
            make_xaudio_voice_output_entry(radio, &k_radio_channel_maps[channel_type]);
    }
}

c_wrapped_array<XAUDIOVOICEOUTPUTENTRY> c_xenon_audio_output_manager::get_source_output(e_sound_channel_type channel_type)
{
    return make_wrapped_array(m_source_outputs[channel_type].get_elements(), m_source_outputs[channel_type].get_count());
}
