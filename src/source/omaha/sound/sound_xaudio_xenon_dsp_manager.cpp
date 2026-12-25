#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_dsp_manager.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_dsp_manager.h"

#include "blamlib\sound_xaudio_xenon_output_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\math\random_math.h"
#include "omaha\sound\sound_xaudio_xenon_reverb_manager.h"
#include "omaha\sound\xenon\dsp\look_up_table_distortion_effect.h"
#include "omaha\sound\xenon\dsp\remote_voice_ring_buffer_effect.h"
#include "omaha\sound\xenon\dsp\voice_ring_buffer_effect.h"
#include "omaha\sound\xenon\dsp\waves_effect_helpers.h"
#include "omaha\sound\xenon\dsp\xaudio_dsp_math.h"

#include <xtl.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long create_surround_to_parallel_mono_fx_mixbin(
    IXAudioSubmixVoice ** mixbin,
    s_static_array<IXAudioSubmixVoice *, k_xaudio_surround_channel_count> & mono_voices,
    IXAudioSubmixVoice * destination_voice,
    unsigned char effect_id,
    void * effect_context,
    long processing_stage)
{
    long hr = E_FAIL;

    // one mono voice per surround channel, each running its own copy of the effect
    {
        XAUDIOFXINIT effect_init = { effect_id, effect_context };
        XAUDIOFXINIT const * effect_inits[1] = { &effect_init };
        XAUDIOVOICEFXCHAIN effects = { 1, effect_inits };
        XAUDIOCHANNELMAPENTRY map_entries[k_xaudio_surround_channel_count] =
        {
            { 0, 0, 1.0f },
            { 0, 1, 1.0f },
            { 0, 2, 1.0f },
            { 0, 3, 1.0f },
            { 0, 4, 1.0f },
            { 0, 5, 1.0f },
        };
        XAUDIOCHANNELMAP map;
        XAUDIOVOICEOUTPUTENTRY output_entry;
        XAUDIOVOICEOUTPUT output = { 1, &output_entry };

        output_entry.pDestVoice = destination_voice;
        output_entry.pChannelMap = &map;

        for (int channel_index = 0; channel_index < k_xaudio_surround_channel_count; channel_index++)
        {
            map.EntryCount = 1;
            map.pEntries = &map_entries[channel_index];

            XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
            voice_init.pEffectChain = &effects;
            voice_init.MaxOutputVoiceCount = 1;
            voice_init.MaxChannelMapEntryCount = 1;
            voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
            voice_init.Format.SampleRate = k_xaudio_sample_rate;
            voice_init.Format.ChannelCount = 1;
            voice_init.pVoiceOutput = &output;
            voice_init.ProcessingStage = static_cast<unsigned char>(processing_stage + 1);

            hr = XAudioCreateSubmixVoice(&voice_init, &mono_voices[channel_index]);
            assert_tag_debug_untracked_jul_11_2011(102, SUCCEEDED(hr));
            REFERENCE_RESULT(hr);
        }
    }

    // the surround mixbin that splits its channels out to the mono voices
    {
        XAUDIOVOICEOUTPUTENTRY output_entry[k_xaudio_surround_channel_count];
        XAUDIOCHANNELMAP mono_channel_maps[k_xaudio_surround_channel_count];
        XAUDIOCHANNELMAPENTRY map_entries[k_xaudio_surround_channel_count] =
        {
            { 0, 0, 1.0f },
            { 1, 0, 1.0f },
            { 2, 0, 1.0f },
            { 3, 0, 1.0f },
            { 4, 0, 1.0f },
            { 5, 0, 1.0f },
        };
        XAUDIOVOICEOUTPUT output = { k_xaudio_surround_channel_count, output_entry };

        for (int channel_index = 0; channel_index < k_xaudio_surround_channel_count; channel_index++)
        {
            output_entry[channel_index].pDestVoice = mono_voices[channel_index];
            output_entry[channel_index].pChannelMap = &mono_channel_maps[channel_index];
            mono_channel_maps[channel_index].EntryCount = 1;
            mono_channel_maps[channel_index].pEntries = &map_entries[channel_index];
        }

        XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
        voice_init.pEffectChain = NULL;
        voice_init.MaxOutputVoiceCount = k_xaudio_surround_channel_count;
        voice_init.MaxChannelMapEntryCount = 1;
        voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
        voice_init.Format.SampleRate = k_xaudio_sample_rate;
        voice_init.Format.ChannelCount = k_xaudio_surround_channel_count;
        voice_init.pVoiceOutput = &output;
        voice_init.ProcessingStage = static_cast<unsigned char>(processing_stage);

        hr = XAudioCreateSubmixVoice(&voice_init, mixbin);
        assert_tag_debug_untracked_jul_11_2011(150, SUCCEEDED(hr));
        REFERENCE_RESULT(hr);
    }

    return hr;
}

void c_xenon_audio_dsp_manager::initialize(void)
{
    waves_bind_waveshell_functions();
    waves_verify_dll_versions();
    waves_register_memory_handlers();

    XAUDIOFXTABLEENTRY effect_entries[k_number_of_sound_xaudio_dsp_effects] =
    {
        { 0, c_voice_headset_ring_buffer_effect::xaudio_fx_query_size, c_voice_headset_ring_buffer_effect::xaudio_fx_create_mixbin_effect },
        { 0, waves_query_effect_size, waves_create_l360_effect },
        { 0, waves_query_effect_size, waves_create_q1_effect },
        { 0, waves_query_effect_size, waves_create_q1_effect },
        { 0, c_look_up_table_distortion_effect::EffectSize, c_look_up_table_distortion_effect::CreateInstance },
        { 0, waves_query_effect_size, waves_create_q3_effect },
    };
    XAUDIOFXTABLE effect_table = { k_number_of_sound_xaudio_dsp_effects, effect_entries };

    long hr = XAudioRegisterEffects(&effect_table);
    assert_tag_debug_untracked_jul_11_2011(178, hr==S_OK);

    m_effect_chain.EffectCount = k_number_of_sound_xaudio_dsp_effects;
    m_effect_chain.ppEffectInit = m_effect_init_pointers;
    for (long effect_index = 0; effect_index < k_number_of_sound_xaudio_dsp_effects; effect_index++)
    {
        m_effect_init_pointers[effect_index] = &m_effect_inits[effect_index];
        m_effect_inits[effect_index].EffectId = effect_entries[effect_index].EffectId;
    }

    m_headset_output_ring_buffer.initialize("headset output ring buffer", 4);
    m_remote_voice_output_ring_buffer.initialize("remote voice output ring buffer", 16);

    // headset output effect
    {
        XAUDIOFXTABLEENTRY headset_entry = { 0, c_voice_headset_ring_buffer_effect::xaudio_fx_query_size, c_voice_headset_ring_buffer_effect::xaudio_fx_create_output_effect };
        XAUDIOFXTABLE headset_table = { 1, &headset_entry };

        long headset_hr = XAudioRegisterEffects(&headset_table);
        assert_tag_debug_untracked_jul_11_2011(200, headset_hr==S_OK);

        m_headset_effect_init.EffectId = headset_entry.EffectId;
        m_headset_effect_init.pContext = &m_headset_output_ring_buffer;
        m_headset_effect_init_pointer = &m_headset_effect_init;
        m_headset_effect_chain.EffectCount = 1;
        m_headset_effect_chain.ppEffectInit = &m_headset_effect_init_pointer;
    }

    // remote voice mixbin effect
    {
        XAUDIOFXTABLEENTRY ring_effect = { 0, c_remote_voice_ring_buffer_effect::xaudio_fx_query_size, c_remote_voice_ring_buffer_effect::xaudio_fx_create_mixbin_effect };
        XAUDIOFXTABLE ring_table = { 1, &ring_effect };

        long headset_hr = XAudioRegisterEffects(&ring_table);
        assert_tag_debug_untracked_jul_11_2011(216, headset_hr==S_OK);

        m_remote_voice_mixbin_effect_init.EffectId = ring_effect.EffectId;
        m_remote_voice_mixbin_effect_init.pContext = &m_remote_voice_output_ring_buffer;
        m_remote_voice_mixbin_effect_init_pointer = &m_remote_voice_mixbin_effect_init;
        m_remote_voice_mixbin_effect_chain.EffectCount = 1;
        m_remote_voice_mixbin_effect_chain.ppEffectInit = &m_remote_voice_mixbin_effect_init_pointer;
    }

    // remote voice output effect
    {
        XAUDIOFXTABLEENTRY ring_effect = { 0, c_remote_voice_ring_buffer_effect::xaudio_fx_query_size, c_remote_voice_ring_buffer_effect::xaudio_fx_create_output_effect };
        XAUDIOFXTABLE ring_table = { 1, &ring_effect };

        long headset_hr = XAudioRegisterEffects(&ring_table);
        assert_tag_debug_untracked_jul_11_2011(231, headset_hr==S_OK);

        m_remote_voice_output_effect_id = ring_effect.EffectId;
    }

    // surround mix, feeds the mastering voice
    m_global_dsp_effects[_sound_xaudio_dsp_effect_mix] = NULL;
    {
        XAUDIOFXINIT effect_init = { m_effect_inits[_sound_xaudio_dsp_effect_mix].EffectId, "mix_l360" };
        XAUDIOFXINIT const * effect_inits[1] = { &effect_init };
        XAUDIOVOICEFXCHAIN effects = { 1, effect_inits };
        XAUDIOCHANNELMAPENTRY map_entries[k_xaudio_surround_channel_count] =
        {
            { 0, 0, 1.0f },
            { 1, 1, 1.0f },
            { 2, 2, 1.0f },
            { 3, 3, 1.0f },
            { 4, 4, 1.0f },
            { 5, 5, 1.0f },
        };
        XAUDIOCHANNELMAP map;
        XAUDIOVOICEOUTPUTENTRY output_entry;
        XAUDIOVOICEOUTPUT output = { 1, &output_entry };

        output_entry.pChannelMap = &map;
        output_entry.pDestVoice = NULL;
        map.EntryCount = k_xaudio_surround_channel_count;
        map.pEntries = map_entries;

        XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
        voice_init.pEffectChain = &effects;
        voice_init.MaxOutputVoiceCount = 1;
        voice_init.MaxChannelMapEntryCount = k_xaudio_surround_channel_count;
        voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
        voice_init.Format.SampleRate = k_xaudio_sample_rate;
        voice_init.Format.ChannelCount = k_xaudio_surround_channel_count;
        voice_init.pVoiceOutput = &output;
        voice_init.ProcessingStage = 3;

        hr = XAudioCreateSubmixVoice(&voice_init, &m_global_dsp_effects[_sound_xaudio_dsp_effect_mix]);
        assert_tag_debug_untracked_jul_11_2011(285, SUCCEEDED(hr));
        REFERENCE_RESULT(hr);
    }

    // obstruction, one mono lowpass per surround channel
    m_global_dsp_effects[_sound_xaudio_dsp_effect_obstruction] = NULL;
    if (create_surround_to_parallel_mono_fx_mixbin(
        &m_global_dsp_effects[_sound_xaudio_dsp_effect_obstruction],
        m_obstruction_voices,
        m_global_dsp_effects[_sound_xaudio_dsp_effect_mix],
        m_effect_inits[_sound_xaudio_dsp_effect_obstruction].EffectId,
        "obstr_qn",
        1) < 0)
    {
        halt_tag_debug_untracked_jul_11_2011(299, "false");
    }

    // headset capture, writes the headset ring buffer and stays silent in the mix
    {
        XAUDIOFXINIT headset_input_init = { m_effect_inits[_sound_xaudio_dsp_effect_headset].EffectId, &m_headset_output_ring_buffer };
        XAUDIOFXINIT const * effect_init_references[1] = { &headset_input_init };
        XAUDIOVOICEFXCHAIN fx_chain = { 1, effect_init_references };
        XAUDIOCHANNELMAPENTRY map_entries[4] =
        {
            { 0, 0, 0.0f },
            { 1, 1, 0.0f },
            { 2, 2, 0.0f },
            { 3, 3, 0.0f },
        };
        XAUDIOCHANNELMAP map;
        XAUDIOVOICEOUTPUTENTRY output_entry;
        XAUDIOVOICEOUTPUT output = { 1, &output_entry };

        output_entry.pDestVoice = m_global_dsp_effects[_sound_xaudio_dsp_effect_mix];
        output_entry.pChannelMap = &map;
        map.EntryCount = NUMBEROF(map_entries);
        map.pEntries = map_entries;

        XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
        voice_init.pEffectChain = &fx_chain;
        voice_init.MaxChannelMapEntryCount = NUMBEROF(map_entries);
        voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
        voice_init.Format.SampleRate = k_xaudio_sample_rate;
        voice_init.Format.ChannelCount = NUMBEROF(map_entries);
        voice_init.pVoiceOutput = &output;
        voice_init.ProcessingStage = 1;

        hr = XAudioCreateSubmixVoice(&voice_init, &m_global_dsp_effects[_sound_xaudio_dsp_effect_headset]);
        assert_tag_debug_untracked_jul_11_2011(345, SUCCEEDED(hr));
        REFERENCE_RESULT(hr);
    }

    // radio equalizer, feeds the front channels of the mix
    {
        XAUDIOFXINIT effect_init = { m_effect_inits[_sound_xaudio_dsp_effect_radio_equalizer].EffectId, NULL };
        XAUDIOFXINIT const * effect_inits[1] = { &effect_init };
        XAUDIOVOICEFXCHAIN effects = { 1, effect_inits };
        XAUDIOCHANNELMAPENTRY map_entries[3] =
        {
            { 0, 0, 0.0f },
            { 0, 1, 0.0f },
            { 0, 2, 0.0f },
        };
        XAUDIOCHANNELMAP map;
        XAUDIOVOICEOUTPUTENTRY output_entry;
        XAUDIOVOICEOUTPUT output = { 1, &output_entry };

        output_entry.pDestVoice = m_global_dsp_effects[_sound_xaudio_dsp_effect_mix];
        output_entry.pChannelMap = &map;
        map.EntryCount = NUMBEROF(map_entries);
        map.pEntries = map_entries;

        XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
        voice_init.pEffectChain = &effects;
        voice_init.MaxOutputVoiceCount = 1;
        voice_init.MaxChannelMapEntryCount = NUMBEROF(map_entries);
        voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
        voice_init.Format.SampleRate = k_xaudio_sample_rate;
        voice_init.Format.ChannelCount = 1;
        voice_init.pVoiceOutput = &output;
        voice_init.ProcessingStage = 2;

        long hr = XAudioCreateSubmixVoice(&voice_init, &m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_equalizer]);
        assert_tag_debug_untracked_jul_11_2011(396, SUCCEEDED(hr));
        REFERENCE_RESULT(hr);
    }

    // radio distortion, feeds the radio equalizer
    {
        XAUDIOFXINIT effect_init = { m_effect_inits[_sound_xaudio_dsp_effect_radio_distortion].EffectId, NULL };
        XAUDIOFXINIT const * effect_inits[1] = { &effect_init };
        XAUDIOVOICEFXCHAIN chain = { 1, effect_inits };
        XAUDIOCHANNELMAPENTRY mono_entry[1] =
        {
            { 0, 0, 1.0f },
        };
        XAUDIOCHANNELMAP map;
        XAUDIOVOICEOUTPUTENTRY output_entry;
        XAUDIOVOICEOUTPUT output = { 1, &output_entry };

        output_entry.pDestVoice = m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_equalizer];
        output_entry.pChannelMap = &map;
        map.EntryCount = NUMBEROF(mono_entry);
        map.pEntries = mono_entry;

        XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
        voice_init.pEffectChain = &chain;
        voice_init.MaxChannelMapEntryCount = NUMBEROF(mono_entry);
        voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
        voice_init.Format.SampleRate = k_xaudio_sample_rate;
        voice_init.Format.ChannelCount = 1;
        voice_init.pVoiceOutput = &output;
        voice_init.ProcessingStage = 1;

        long hr = XAudioCreateSubmixVoice(&voice_init, &m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_distortion]);
        assert_tag_debug_untracked_jul_11_2011(442, SUCCEEDED(hr));
        REFERENCE_RESULT(hr);
    }

    memset(&m_obstruction_settings, 0, sizeof(m_obstruction_settings));
    memset(&m_occlusion_settings, 0, sizeof(m_occlusion_settings));
    memset(&m_radio_distortion_settings, 0, sizeof(m_radio_distortion_settings));
    memset(&m_radio_equalizer_settings, 0, sizeof(m_radio_equalizer_settings));
}

void c_xenon_audio_dsp_manager::initialize_occlusion(c_xenon_audio_reverb_manager * reverb_manager)
{
    XAUDIOFXINIT effect_init = { m_effect_inits[_sound_xaudio_dsp_effect_occlusion].EffectId, "occl_qn" };
    XAUDIOFXINIT const * effect_inits[1] = { &effect_init };
    XAUDIOVOICEFXCHAIN effects = { 1, effect_inits };
    XAUDIOVOICEOUTPUTENTRY outputs[2];
    XAUDIOCHANNELMAPENTRY map_entries[1] =
    {
        { 0, 0, 1.0f },
    };
    XAUDIOCHANNELMAP map;
    XAUDIOVOICEOUTPUT output = { static_cast<unsigned char>(reverb_manager->m_submix_voices.get_count()), outputs };

    for (int output_index = 0; output_index < reverb_manager->m_submix_voices.get_count(); output_index++)
    {
        outputs[output_index].pDestVoice = reverb_manager->m_submix_voices[output_index];
        outputs[output_index].pChannelMap = &map;
    }

    map.EntryCount = NUMBEROF(map_entries);
    map.pEntries = map_entries;

    XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
    voice_init.pEffectChain = &effects;
    voice_init.MaxOutputVoiceCount = static_cast<unsigned char>(reverb_manager->m_submix_voices.get_count());
    voice_init.MaxChannelMapEntryCount = NUMBEROF(map_entries);
    voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
    voice_init.Format.SampleRate = k_xaudio_sample_rate;
    voice_init.Format.ChannelCount = 1;
    voice_init.pVoiceOutput = &output;
    voice_init.ProcessingStage = 1;

    long hr = XAudioCreateSubmixVoice(&voice_init, &m_global_dsp_effects[_sound_xaudio_dsp_effect_occlusion]);
    assert_tag_debug_untracked_jul_11_2011(499, SUCCEEDED(hr));
}

XAUDIOVOICEFXCHAIN const * c_xenon_audio_dsp_manager::get_per_source_effect_chain(long channel_count)
{
    return NULL;
}

XAUDIOVOICEFXCHAIN const * c_xenon_audio_dsp_manager::get_headset_effect_chain(void) const
{
    return &m_headset_effect_chain;
}

XAUDIOVOICEFXCHAIN const * c_xenon_audio_dsp_manager::get_remote_voice_mixbin_chain(void) const
{
    return &m_remote_voice_mixbin_effect_chain;
}

IXAudioSubmixVoice * c_xenon_audio_dsp_manager::create_remote_voice_output(long ring_buffer_index, c_xenon_audio_output_manager * output_manager)
{
    assert_tag_debug_untracked_jul_11_2011(526, VALID_INDEX(ring_buffer_index, m_remote_voice_output_ring_buffer.get_ring_count()));

    IXAudioSubmixVoice * remote_voice_output;
    XAUDIOFXINIT output_effect_init = { m_remote_voice_output_effect_id, &m_remote_voice_output_ring_buffer };
    XAUDIOFXINIT const * effect_reference[1] = { &output_effect_init };
    XAUDIOVOICEFXCHAIN fx_chain = { 1, effect_reference };

    XAUDIOSUBMIXVOICEINIT voice_init = { 0 };
    voice_init.Format.SampleType = XAUDIOSAMPLETYPE_NATIVE;
    voice_init.Format.SampleRate = k_xaudio_sample_rate;
    voice_init.Format.ChannelCount = 1;
    voice_init.pEffectChain = &fx_chain;
    voice_init.ProcessingStage = 0;

    c_wrapped_array<XAUDIOVOICEOUTPUTENTRY> source_outputs = output_manager->get_source_output(_sound_channel_type_mono);
    XAUDIOVOICEOUTPUT output = { static_cast<unsigned char>(source_outputs.count()), source_outputs.get_elements() };
    voice_init.MaxOutputVoiceCount = static_cast<unsigned char>(source_outputs.count() + 1);
    voice_init.MaxChannelMapEntryCount = k_xaudio_surround_channel_count;
    voice_init.pVoiceOutput = &output;

    long hr = XAudioCreateSubmixVoice(&voice_init, &remote_voice_output);
    assert_tag_debug_untracked_jul_11_2011(559, SUCCEEDED(hr));

    XAUDIOFXPARAM effect_param;
    effect_param.Dword = ring_buffer_index;
    remote_voice_output->SetEffectParam(0, 0, XAUDIOFXPARAMTYPE_DWORD, &effect_param);

    return remote_voice_output;
}

IXAudioVoice * c_xenon_audio_dsp_manager::get_global_dsp_effect(e_sound_xaudio_dsp_effect effect)
{
    return m_global_dsp_effects[effect];
}

void c_xenon_audio_dsp_manager::update_obstruction(s_sound_lowpass_settings const * settings)
{
    if (memcmp(settings, &m_obstruction_settings, sizeof(m_obstruction_settings)) != 0)
    {
        for (long index = 0; index < k_xaudio_surround_channel_count; index++)
        {
            IXAudioVoice * voice = m_obstruction_voices[index];
            set_lowpass_settings_for_waves_q1(voice, 0, settings);
        }

        m_obstruction_settings = *settings;
    }
}

void set_lowpass_settings_for_waves_q1(IXAudioVoice * voice, long effect_index, s_sound_lowpass_settings const * settings)
{
    XAUDIOFXPARAM param;

    param.Float = 1.0f;
    XAudioVoice_SetEffectParam(voice, static_cast<unsigned char>(effect_index), _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &param);

    param.Float = 3.0f;
    XAudioVoice_SetEffectParam(voice, static_cast<unsigned char>(effect_index), _waves_q_param_band_type, XAUDIOFXPARAMTYPE_FLOAT, &param);

    param.Float = settings->cutoff_frequency;
    XAudioVoice_SetEffectParam(voice, static_cast<unsigned char>(effect_index), _waves_q_param_band_frequency, XAUDIOFXPARAMTYPE_FLOAT, &param);

    param.Float = settings->output_gain.to_real();
    XAudioVoice_SetEffectParam(voice, static_cast<unsigned char>(effect_index), _waves_q_param_output_gain, XAUDIOFXPARAMTYPE_FLOAT, &param);
}

void c_xenon_audio_dsp_manager::update_occlusion(s_sound_lowpass_settings const * settings)
{
    if (memcmp(settings, &m_occlusion_settings, sizeof(m_occlusion_settings)) != 0)
    {
        IXAudioVoice * voice = m_global_dsp_effects[_sound_xaudio_dsp_effect_occlusion];
        set_lowpass_settings_for_waves_q1(voice, 0, settings);

        m_occlusion_settings = *settings;
    }
}

void c_xenon_audio_dsp_manager::update_radio_distortion(s_sound_look_up_table_distortion_settings const * settings)
{
    if (memcmp(settings, &m_radio_distortion_settings, sizeof(m_radio_distortion_settings)) != 0)
    {
        c_static_stack<float, 256> look_up_table;
        look_up_table.resize(settings->table_size);

        float step = 1.0f / settings->table_size;
        unsigned long seed = 0xca55e77e;
        for (long index = 0; index < settings->table_size; index++)
        {
            float fraction = index * step;
            float noise = _real_random_range(
                &seed,
                "sound_radio_distortion",
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                634,
                real_max(-settings->noise_amount, -fraction),
                real_min(settings->noise_amount, 1.0f - fraction));

            look_up_table[index] = (index == 0) ? 0.0f : noise + fraction;
        }

        XAUDIOFXPARAM param;
        param.Data.pBuffer = look_up_table.get_elements();
        param.Data.BufferSize = look_up_table.element_size() * look_up_table.count();
        XAudioVoice_SetEffectParam(m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_distortion], 0, 0, XAUDIOFXPARAMTYPE_DATA, &param);

        param.Dword = settings->flags.test(_sound_look_up_table_distortion_interpolate_bit);
        XAudioVoice_SetEffectParam(m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_distortion], 0, 0, XAUDIOFXPARAMTYPE_DWORD, &param);

        m_radio_distortion_settings = *settings;
    }
}

void c_xenon_audio_dsp_manager::update_radio_equalizer(s_sound_equalizer_settings const * settings)
{
    if (memcmp(settings, &m_radio_equalizer_settings, sizeof(m_radio_equalizer_settings)) != 0)
    {
        IXAudioVoice * voice = m_global_dsp_effects[_sound_xaudio_dsp_effect_radio_equalizer];

        {
            XAUDIOFXPARAM enabled;
            XAUDIOFXPARAM type;
            XAUDIOFXPARAM gain;
            XAUDIOFXPARAM frequency;
            XAUDIOFXPARAM q;

            if (settings->bands.count >= 1)
            {
                s_sound_equalizer_band_settings const * band = static_cast<s_sound_equalizer_band_settings const *>(tag_block_get_element_with_size(&settings->bands, 0, sizeof(s_sound_equalizer_band_settings)));

                enabled.Float = 1.0f;
                type.Float = static_cast<float>(band->type);
                gain.Float = band->gain.to_real();
                frequency.Float = band->frequency;
                q.Float = band->q;

                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_type, XAUDIOFXPARAMTYPE_FLOAT, &type);
                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_gain, XAUDIOFXPARAMTYPE_FLOAT, &gain);
                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_frequency, XAUDIOFXPARAMTYPE_FLOAT, &frequency);
                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_q, XAUDIOFXPARAMTYPE_FLOAT, &q);
            }
            else
            {
                enabled.Float = 0.0f;
                XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
            }
        }

        {
            XAUDIOFXPARAM enabled;
            XAUDIOFXPARAM type;
            XAUDIOFXPARAM gain;
            XAUDIOFXPARAM frequency;
            XAUDIOFXPARAM q;

            if (settings->bands.count >= 2)
            {
                s_sound_equalizer_band_settings const * band = static_cast<s_sound_equalizer_band_settings const *>(tag_block_get_element_with_size(&settings->bands, 1, sizeof(s_sound_equalizer_band_settings)));

                enabled.Float = 1.0f;
                type.Float = static_cast<float>(band->type);
                gain.Float = band->gain.to_real();
                frequency.Float = band->frequency;
                q.Float = band->q;

                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_type, XAUDIOFXPARAMTYPE_FLOAT, &type);
                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_gain, XAUDIOFXPARAMTYPE_FLOAT, &gain);
                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_frequency, XAUDIOFXPARAMTYPE_FLOAT, &frequency);
                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_q, XAUDIOFXPARAMTYPE_FLOAT, &q);
            }
            else
            {
                enabled.Float = 0.0f;
                XAudioVoice_SetEffectParam(voice, 0, 1 * k_waves_q_params_per_band + _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
            }
        }

        {
            XAUDIOFXPARAM enabled;
            XAUDIOFXPARAM type;
            XAUDIOFXPARAM gain;
            XAUDIOFXPARAM frequency;
            XAUDIOFXPARAM q;

            if (settings->bands.count >= 3)
            {
                s_sound_equalizer_band_settings const * band = static_cast<s_sound_equalizer_band_settings const *>(tag_block_get_element_with_size(&settings->bands, 2, sizeof(s_sound_equalizer_band_settings)));

                enabled.Float = 1.0f;
                type.Float = static_cast<float>(band->type);
                gain.Float = band->gain.to_real();
                frequency.Float = band->frequency;
                q.Float = band->q;

                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_type, XAUDIOFXPARAMTYPE_FLOAT, &type);
                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_gain, XAUDIOFXPARAMTYPE_FLOAT, &gain);
                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_frequency, XAUDIOFXPARAMTYPE_FLOAT, &frequency);
                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_q, XAUDIOFXPARAMTYPE_FLOAT, &q);
            }
            else
            {
                enabled.Float = 0.0f;
                XAudioVoice_SetEffectParam(voice, 0, 2 * k_waves_q_params_per_band + _waves_q_param_band_enabled, XAUDIOFXPARAMTYPE_FLOAT, &enabled);
            }
        }

        XAUDIOFXPARAM param;
        param.Float = settings->input_gain.to_real();
        XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_input_gain, XAUDIOFXPARAMTYPE_FLOAT, &param);

        param.Float = settings->output_gain.to_real();
        XAudioVoice_SetEffectParam(voice, 0, _waves_q_param_output_gain, XAUDIOFXPARAMTYPE_FLOAT, &param);

        m_radio_equalizer_settings = *settings;
    }
}

/* ---------- private code */
