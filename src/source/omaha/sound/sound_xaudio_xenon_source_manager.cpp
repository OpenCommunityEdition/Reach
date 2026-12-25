#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_source_manager.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_source_manager.h"

#include "blamlib\sound_xaudio_xenon_output_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\sound\sound_math.h"
#include "omaha\sound\sound_preferences.h"
#include "omaha\sound\sound_xaudio_xenon_dsp_manager.h"
#include "omaha\sound\sound_xaudio_xenon_mix_master.h"

#include <xtl.h>
#include <numeric>

/* ---------- constants */

enum
{
    k_xaudio_samples_per_second = 44100,
    k_xaudio_output_speaker_count = 6,
    k_debug_string_length = 4096,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_xenon_audio_source_manager::initialize(c_xenon_audio_dsp_manager * dsp_manager, s_sound_preferences const * preferences, c_xenon_audio_output_manager * output_manager, PFNXAUDIOVOICEPACKETCALLBACK packet_callback)
{
    assert_tag_debug_untracked_jul_11_2011(38, dsp_manager);
    assert_tag_debug_untracked_jul_11_2011(39, preferences);

    m_debug_source_slots.set_all(NONE);

    long total_source_count = std::accumulate(array_begin(preferences->physical_source_counts), array_end(preferences->physical_source_counts), 0);
    assert_tag_debug_untracked_jul_11_2011(51, total_source_count<=NUMBEROF(m_platform_sources));

    unsigned char source_channel_counts[k_number_of_sound_channel_types] = { 1, 2, 4, 6, 0 };

    for (long source_type = 0; source_type < NUMBEROF(source_channel_counts); source_type++)
    {
        m_first_platform_source_indices[source_type] = m_platform_sources.count();

        if (source_channel_counts[source_type] > 0)
        {
            XAUDIOSOURCEVOICEINIT source_init = {};
            source_init.Format.SampleType = XAUDIOSAMPLETYPE_XMA;
            source_init.Format.NumStreams = static_cast<unsigned char>(MAX(source_channel_counts[source_type] / 2, 1));
            assert_tag_debug_untracked_jul_11_2011(76, VALID_COUNT(source_init.Format.NumStreams, NUMBEROF(source_init.Format.Stream)));
            for (long stream_index = 0; stream_index < source_init.Format.NumStreams; stream_index++)
            {
                source_init.Format.Stream[stream_index].ChannelCount = static_cast<unsigned char>(source_channel_counts[source_type] > 2 ? 2 : source_channel_counts[source_type]);
                source_init.Format.Stream[stream_index].SampleRate = k_xaudio_samples_per_second;
                source_init.Format.Stream[stream_index].ChannelMask = 0;
            }
            source_init.pEffectChain = c_xenon_audio_dsp_manager::get_per_source_effect_chain(source_channel_counts[source_type]);
            source_init.MaxPacketCount = 2;
            source_init.pfnPacketCompletionCallback = packet_callback;
            source_init.MaxPitch = 5.0f;

            c_wrapped_array<XAUDIOVOICEOUTPUTENTRY> output_entries = output_manager->get_source_output(static_cast<e_sound_channel_type>(source_type));
            XAUDIOVOICEOUTPUT output;
            output.EntryCount = static_cast<unsigned char>(output_entries.count());
            output.pEntries = output_entries.get_elements();
            source_init.MaxOutputVoiceCount = static_cast<unsigned char>(output_entries.count() + 1);
            source_init.MaxChannelMapEntryCount = static_cast<unsigned char>(source_channel_counts[source_type] * k_xaudio_output_speaker_count);
            source_init.pVoiceOutput = &output;

            for (long source_index = 0; source_index < preferences->physical_source_counts[source_type]; source_index++)
            {
                c_platform_source_datum new_source;
                source_init.pVoiceContext = reinterpret_cast<void *>(m_platform_sources.count());
                if (new_source.initialize(&source_init, &m_packet_controller, source_type, source_channel_counts[source_type]))
                {
                    m_platform_sources.add_element() = new_source;
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(116, "failed to create source voice... ICK?!");
                }
            }
        }

        m_one_past_last_platform_source_indices[source_type] = m_platform_sources.count();
    }

    for (long player_index = 0; player_index < k_maximum_xaudio_player_voices; player_index++)
    {
        s_player_voice_state * player_speaker_state = &m_player_voices[player_index];
        player_speaker_state->submix_voice = dsp_manager->create_remote_voice_output(player_index, output_manager);
        assert_tag_debug_untracked_jul_11_2011(130, player_speaker_state->submix_voice);
        player_speaker_state->submix_voice->SetEffectState(0, false);
        player_speaker_state->enabled = false;
    }

    {
        XAUDIOSOURCEVOICEINIT source_init = {};
        source_init.Format.SampleType = XAUDIOSAMPLETYPE_16BITPCM;
        source_init.Format.Stream[0].SampleRate = 1;
        source_init.Format.NumStreams = 1;
        source_init.pEffectChain = NULL;
        source_init.MaxPacketCount = 1;

        XAUDIOCHANNELMAPENTRY channel_map_entry;
        channel_map_entry.InputChannel = 0;
        channel_map_entry.OutputChannel = 0;
        channel_map_entry.Volume = 0.0f;

        XAUDIOCHANNELMAP channel_map;
        channel_map.EntryCount = 1;
        channel_map.pEntries = &channel_map_entry;

        XAUDIOVOICEOUTPUTENTRY submix_entries[k_maximum_xaudio_player_voices];
        for (long player_index = 0; player_index < k_maximum_xaudio_player_voices; player_index++)
        {
            submix_entries[player_index].pChannelMap = &channel_map;
            submix_entries[player_index].pDestVoice = m_player_voices[player_index].submix_voice;
        }

        XAUDIOVOICEOUTPUT output;
        output.EntryCount = k_maximum_xaudio_player_voices;
        output.pEntries = submix_entries;
        source_init.MaxOutputVoiceCount = k_maximum_xaudio_player_voices;
        source_init.MaxChannelMapEntryCount = 1;
        source_init.pVoiceOutput = &output;

        long hr = XAudioCreateSourceVoice(&source_init, &m_silence_voice);
        assert_tag_debug_untracked_jul_11_2011(164, SUCCEEDED(hr));

        XAUDIOPACKET packet = { 0 };
        packet.pBuffer = &m_silence_sample;
        packet.BufferSize = sizeof(m_silence_sample);
        packet.LoopCount = 0xFFFFFFFF;
        packet.LoopRegions[0].LoopStartOffset = 0;
        packet.LoopRegions[0].LoopEndOffset = 1;
        packet.pContext = NULL;

        m_silence_voice->Start(0);
        m_silence_voice->SubmitPacket(&packet, 0);
    }
}

void c_xenon_audio_source_manager::dispose(void)
{
    for (long source_index = 0; source_index < m_platform_sources.count(); source_index++)
    {
        m_platform_sources[source_index].dispose();
    }
    m_platform_sources.clear();

    for (long player_index = 0; player_index < k_maximum_xaudio_player_voices; player_index++)
    {
        if (m_player_voices[player_index].submix_voice)
        {
            m_player_voices[player_index].submix_voice->Release();
            m_player_voices[player_index].submix_voice = NULL;
        }
        m_player_voices[player_index].enabled = false;
    }

    if (m_silence_voice)
    {
        m_silence_voice->Release();
        m_silence_voice = NULL;
    }
}

void c_xenon_audio_source_manager::update_source_status(s_platform_sound_status * out_platform_status)
{
    for (long source_index = 0; source_index < m_platform_sources.count(); source_index++)
    {
        c_platform_source_datum * source = m_platform_sources.get_element(source_index);
        assert_tag_debug_untracked_jul_11_2011(217, VALID_INDEX(source->m_state, k_number_of_sound_source_states));
        out_platform_status->available_sources.set(source_index, source->m_state == _sound_source_idle);
    }

    for (long source_type = 0; source_type < k_number_of_sound_channel_types; source_type++)
    {
        out_platform_status->source_first_indices[source_type] = m_first_platform_source_indices[source_type];
        out_platform_status->source_one_past_last_indices[source_type] = m_one_past_last_platform_source_indices[source_type];
    }
}

c_platform_source_datum * c_xenon_audio_source_manager::get_source(long source_index)
{
    return m_platform_sources.get_element(source_index);
}

long c_xenon_audio_source_manager::get_source_count(void) const
{
    return m_platform_sources.count();
}

void c_xenon_audio_source_manager::begin_scene(void)
{
    m_any_sound_still_playing = false;

    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        c_platform_source_datum * source = get_source(source_index);
        if (source->m_state == _sound_source_stopping)
        {
            source->update_stopped_status(false);
        }
        if (source->flushing())
        {
            source->update_flushed_status();
        }
        source->verify_channel();
        m_any_sound_still_playing = m_any_sound_still_playing || source->is_playing();
    }
}

bool c_platform_source_datum::flushing(void) const
{
    return m_flags.test(_platform_source_flushing_bit);
}

bool c_platform_source_datum::is_playing(void) const
{
    return m_flags.test(_platform_source_playing_bit);
}

void c_xenon_audio_source_manager::end_scene(void)
{
    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        c_platform_source_datum * source = get_source(source_index);
        source->verify_channel();
        source->fill();
        source->verify_channel();
    }
}

void c_xenon_audio_source_manager::xaudio_packet_callback(XAUDIOVOICEPACKETCALLBACK const * callback)
{
    if (callback)
    {
        long source_index = reinterpret_cast<long>(callback->pVoiceContext);
        if (VALID_INDEX(source_index, m_platform_sources.count()))
        {
            c_platform_source_datum * source = get_source(source_index);
            source->completion_callback(callback->pPacketContext, callback->dwCompletionReason);
        }
        else
        {
            generate_event(_event_warning, "callback invoked on an invalid channel (%d).", source_index);
        }
    }
}

void c_xenon_audio_source_manager::sync_playback(long hardware_synch_id)
{
    bool any_source_started = false;

    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        c_platform_source_datum * source = get_source(source_index);
        if (source->m_synch_id == hardware_synch_id && source->m_state != _sound_source_idle)
        {
            source->start_for_synch();
            any_source_started = true;
        }
    }

    if (any_source_started)
    {
        XAudioSynchStart();
    }
}

void c_xenon_audio_source_manager::source_initialize_for_playback(long source_index, s_platform_sound_source_properties const * properties)
{
    c_platform_source_datum * source = get_source(source_index);
    source->initialize_channel(properties->hardware_synch_id);
}

void c_xenon_audio_source_manager::source_pause(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    source->pause_channel();
}

void c_xenon_audio_source_manager::source_prepare_for_unpause(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    source->clear_channel();
}

void c_xenon_audio_source_manager::source_unpause(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    source->flush();
    source->prepare_for_unpause();
}

void c_xenon_audio_source_manager::source_set_initial_sample_offset(long source_index, long sample_offset)
{
    c_platform_source_datum * source = get_source(source_index);
    source->set_initial_sample_offset(sample_offset);
}

void c_xenon_audio_source_manager::source_queue_sound(long source_index, s_sound_permutation_chunk const * sound)
{
    assert_tag_debug_untracked_jul_11_2011(388, sound);

    c_platform_source_datum * source = get_source(source_index);

    static long profile_index = profiler_add_new_definition("sound_source_queue", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 392);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    source->queue_sound(const_cast<s_sound_permutation_chunk *>(sound));

    profile_instance.end();
}

bool c_xenon_audio_source_manager::source_verify_sounds(long source_index, s_sound_permutation_chunk const * sound, s_sound_permutation_chunk const * queued_sound)
{
    c_platform_source_datum * source = get_source(source_index);
    return source->verify_sounds(sound, queued_sound);
}

void c_xenon_audio_source_manager::source_signal_complete(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    source->signal_complete();
}

void c_xenon_audio_source_manager::source_stop(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    source->stop();
}

short c_xenon_audio_source_manager::source_get_state(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    return static_cast<short>(source->get_state());
}

bool c_xenon_audio_source_manager::source_just_finished_transition_chunk(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    return source->just_finished_transition_chunk();
}

bool c_xenon_audio_source_manager::source_is_playing(long source_index)
{
    c_platform_source_datum * source = get_source(source_index);
    return source->get_state() > _sound_source_idle;
}

float c_xenon_audio_source_manager::source_get_bend(long source_index, e_sound_sample_rate sample_rate)
{
    c_platform_source_datum * source = get_source(source_index);

    float pitch;
    source->m_voice->GetPitch(&pitch);
    float base_pitch = XAudioSampleRateToPitch(k_xaudio_samples_per_second, sound_sample_rate_samples_per_second[sample_rate]);
    float pitch_delta = pitch - base_pitch;
    float bend = power_2(pitch_delta);

    return bend;
}

void c_xenon_audio_source_manager::stop_all(void)
{
    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        c_platform_source_datum * source = get_source(source_index);
        source->stop();
    }
}

bool c_xenon_audio_source_manager::any_sound_still_playing(void) const
{
    return m_any_sound_still_playing;
}

void c_xenon_audio_source_manager::player_voice_enable(long player_index)
{
    m_player_voices[player_index].enabled = true;
    m_player_voices[player_index].submix_voice->SetEffectState(0, true);
}

void c_xenon_audio_source_manager::player_voice_disable(long player_index)
{
    m_player_voices[player_index].enabled = false;
    m_player_voices[player_index].submix_voice->SetEffectState(0, false);
}

IXAudioVoice * c_xenon_audio_source_manager::get_player_voice(long player_index)
{
    return m_player_voices[player_index].submix_voice;
}

void c_xenon_audio_source_manager::debug_sound_cache(c_sound_cache_debugger * debugger)
{
    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        c_platform_source_datum * source = get_source(source_index);
        source->debug_sound_cache(debugger);
    }
}

void c_xenon_audio_source_manager::render_debug(c_sound_xaudio_xenon_mix_master const * mix_master)
{
    char text[k_debug_string_length];
    text[0] = '\0';

    c_big_flags<k_maximum_xaudio_sources> pending_sources;
    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        s_xaudio_source_state const * source_state = mix_master->get_source_state(source_index);
        c_platform_source_datum * source = get_source(source_index);
        unsigned char voice_state;
        source->m_voice->GetVoiceState(&voice_state);
        bool stopped = (voice_state & k_xaudio_source_active_state_mask) == 0;
        pending_sources.set(source_index, source_state->flags.test(_platform_sound_source_show_in_debug_bit) && (!stopped || source->get_state() != _sound_source_idle));
    }

    // sources which are still shown keep their slots, all other slots are released
    for (long slot_index = 0; slot_index < NUMBEROF(m_debug_source_slots.m_elements); slot_index++)
    {
        long source_index = m_debug_source_slots[slot_index];
        if (source_index != NONE)
        {
            if (pending_sources.test(source_index))
            {
                pending_sources.set(source_index, false);
            }
            else
            {
                m_debug_source_slots[slot_index] = NONE;
            }
        }
    }

    // newly shown sources take the first free slots
    long free_slot_index = 0;
    for (long source_index = 0, source_count = get_source_count(); source_index < source_count; source_index++)
    {
        if (pending_sources.test(source_index))
        {
            while (free_slot_index < NUMBEROF(m_debug_source_slots.m_elements) && m_debug_source_slots[free_slot_index] != NONE)
            {
                free_slot_index++;
            }
            if (free_slot_index < NUMBEROF(m_debug_source_slots.m_elements))
            {
                m_debug_source_slots[free_slot_index] = static_cast<short>(source_index);
            }
            else
            {
                break;
            }
        }
    }

    for (long slot_index = 0; slot_index < NUMBEROF(m_debug_source_slots.m_elements); slot_index++)
    {
        long source_index = m_debug_source_slots[slot_index];
        if (source_index != NONE)
        {
            s_xaudio_source_state const * source_state = mix_master->get_source_state(source_index);
            c_platform_source_datum * source = get_source(source_index);
            XAUDIOSOURCEFORMAT source_format;
            unsigned char voice_state;
            unsigned long stream_position;
            float pitch;
            source->m_voice->GetVoiceFormat(&source_format);
            source->m_voice->GetVoiceState(&voice_state);
            source->m_voice->GetStreamPosition(&stream_position);
            source->m_voice->GetPitch(&pitch);
            csnzappendf(
                text,
                sizeof(text),
                "s%02d: vol: %1.1f % 6.1f (fp: % 3.1f 3p: % 3.1f) %d %03x %02x %s:%d(%s:%d) %d %d %d %d",
                source_index,
                source_state->gain_db.to_real(),
                pitch * 1200.0f,
                source_state->first_person_gain_db.to_real(),
                source_state->spatial_gain_db.to_real(),
                source->m_state,
                source->m_flags.get_unsafe(),
                voice_state,
                source->try_to_get_queued_chunk(0) ? sound_permutation_chunk_get_debug_name(source->try_to_get_queued_chunk(0)) : "",
                source->try_to_get_queued_chunk(0) ? sound_permutation_chunk_get_debug_index(source->try_to_get_queued_chunk(0)) : NONE,
                source->try_to_get_queued_chunk(1) ? sound_permutation_chunk_get_debug_name(source->try_to_get_queued_chunk(1)) : "",
                source->try_to_get_queued_chunk(1) ? sound_permutation_chunk_get_debug_index(source->try_to_get_queued_chunk(1)) : NONE,
                source_format.SampleType,
                source_format.Stream[0].SampleRate,
                source_format.NumStreams,
                stream_position);
        }
        csstrnzcat(text, "|n", sizeof(text));
    }

    render_debug_string(text);
}

/* ---------- private code */

/* ---------- reverse engineering */
