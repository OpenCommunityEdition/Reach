#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_source.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_source.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_xaudio_xenon_packet_controller_default.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_needs_packet_states =
        FLAG(c_platform_source_datum::_sound_source_ready) |
        FLAG(c_platform_source_datum::_sound_source_starved) |
        FLAG(c_platform_source_datum::_sound_source_partially_queued) |
        FLAG(c_platform_source_datum::_sound_source_fully_queued),
};

#define TEST_FLAG(flags, bit) ((flags).test(bit))

#define voice_state_assert(line, status, ...) \
    vassert_tag_debug_untracked_jul_11_2011(line, __VA_ARGS__, dump_voice_state_error(#__VA_ARGS__, status))

#define vwarn(message) \
    do \
    { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { _event_critical, 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, "vwarn: '%s'", message); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
        if (assert_is_debugger_present()) \
        { \
            __debugbreak(); \
        } \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_platform_source_datum::get_state(void) const
{
    return m_state;
}

bool c_platform_source_datum::just_finished_transition_chunk(void) const
{
    return m_flags.test(_platform_source_just_finished_transition_chunk_bit);
}

void c_platform_source_datum::stop(void)
{
    if (m_state != _sound_source_idle)
    {
        unsigned char status;
        m_voice->GetVoiceState(&status);
        signal_complete();
        m_voice->Stop(0);
        c_platform_source_packet_controller::flush();
        m_flags.set(_platform_source_flushing_bit, true);
        m_flags.set(_platform_source_waiting_for_synch_bit, false);
    }
}

void c_platform_source_datum::stop_immediately(void)
{
    stop();
    flush_xaudio_source_internal();
}

void c_platform_source_datum::signal_complete(void)
{
    if (m_state == _sound_source_starved)
    {
        m_state = _sound_source_stopping;
    }
    m_flags.set(_platform_source_no_more_packets_bit, true);
}

void c_platform_source_datum::queue_sound(s_sound_permutation_chunk * sound)
{
    assert_tag_debug_untracked_jul_11_2011(102, !m_flags.test(_platform_source_no_more_packets_bit));
    assert_tag_debug_untracked_jul_11_2011(103, !m_flags.test(_platform_source_submitted_final_packet_bit));

    switch (m_state)
    {
    case _sound_source_idle:
    case _sound_source_stopping:
        halt_tag_debug_untracked_jul_11_2011(109, "attempting to queue data to a stopping sound");
        break;
    case _sound_source_ready:
        m_flags.set(_platform_source_using_xma2_bit, sound_cache_sound_uses_xma2(sound));
    case _sound_source_starved:
        assert_tag_debug_untracked_jul_11_2011(117, m_playing_sound_count==0);
        m_state = _sound_source_partially_queued;
        break;
    case _sound_source_partially_queued:
        assert_tag_debug_untracked_jul_11_2011(123, m_queued_sound_count==1);
        assert_tag_debug_untracked_jul_11_2011(124, m_playing_sound_count<=1);
        m_state = _sound_source_fully_queued;
        break;
    case _sound_source_fully_queued:
        halt_tag_debug_untracked_jul_11_2011(129, "cannot queue into a full sound source");
        break;
    default:
        vwarn("bad DirectSound source state.");
        break;
    }

    vassert_tag_debug_untracked_jul_11_2011(136, !!TEST_FLAG(m_flags, _platform_source_using_xma2_bit) == !!sound_cache_sound_uses_xma2(sound), "can't mix xma and xma2 on the same voice!!!");

    if (m_queued_sound_count < 2)
    {
        sound_cache_sound_add_reference(sound);
        assert_tag_debug_untracked_jul_11_2011(141, VALID_INDEX(m_queued_sound_count, NUMBEROF(m_sound_queue)));
        m_sound_queue[m_queued_sound_count] = sound;
        m_queued_sound_count++;
    }

    if (m_playing_sound_count == 0)
    {
        c_platform_source_packet_controller::notify_first_packet(this);
    }

    m_flags.set(_platform_source_just_finished_transition_chunk_bit, false);
}

void c_platform_source_datum::dequeue_sound(s_sound_permutation_chunk * finished_sound)
{
    assert_tag_debug_untracked_jul_11_2011(160, m_sound_queue[0]==finished_sound);
    assert_tag_debug_untracked_jul_11_2011(161, m_playing_sound_count<=m_queued_sound_count);

    m_playing_sound_count--;
    m_queued_sound_count--;

    m_flags.set(
        _platform_source_just_finished_transition_chunk_bit,
        finished_sound->test_flag(_sound_chunk_transition_out_bit) || finished_sound->test_flag(_sound_chunk_has_block_sample_end_bit));

    sound_cache_sound_finished(finished_sound);

    memmove_guarded(m_sound_queue, m_sound_queue + 1, m_queued_sound_count * sizeof(m_sound_queue[0]), m_sound_queue, sizeof(m_sound_queue));

    if ((NUMBEROF(m_sound_queue) - m_queued_sound_count) * sizeof(m_sound_queue[0]) > 32)
    {
        memset_big_crossplatform_internal(m_sound_queue + m_queued_sound_count, 0, (NUMBEROF(m_sound_queue) - m_queued_sound_count) * sizeof(m_sound_queue[0]));
    }
    else if (!pointer_is_aligned(m_sound_queue + m_queued_sound_count, 2) ||
        (((NUMBEROF(m_sound_queue) - m_queued_sound_count) * sizeof(m_sound_queue[0])) & (sizeof(unsigned long) - 1)) != 0)
    {
        memset_big_crossplatform_internal(m_sound_queue + m_queued_sound_count, 0, (NUMBEROF(m_sound_queue) - m_queued_sound_count) * sizeof(m_sound_queue[0]));
    }
    else
    {
        unsigned long word_count = ((NUMBEROF(m_sound_queue) - m_queued_sound_count) * sizeof(m_sound_queue[0])) >> 2;
        unsigned long fill_value = 0;
        unsigned long pattern = 0;
        for (unsigned long word_index = 0; word_index < word_count; word_index++)
        {
            reinterpret_cast<unsigned long *>(m_sound_queue + m_queued_sound_count)[word_index] = 0;
        }
    }

    switch (m_queued_sound_count)
    {
    case 0:
        if (no_more_packets())
        {
            m_state = _sound_source_stopping;
        }
        else
        {
            m_state = _sound_source_starved;
        }
        break;
    case 1:
        m_state = _sound_source_partially_queued;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(205, "sound source in bad state");
        break;
    }
}

bool c_platform_source_datum::no_more_packets(void) const
{
    return m_flags.test(_platform_source_no_more_packets_bit);
}

bool c_platform_source_datum::verify_sounds(s_sound_permutation_chunk const * first_sound, s_sound_permutation_chunk const * second_sound) const
{
    return first_sound == m_sound_queue[0] && second_sound == m_sound_queue[1];
}

bool c_platform_source_datum::initialize(XAUDIOSOURCEVOICEINIT const * source_init, c_platform_source_packet_controller * packet_controller, long source_type, long sound_channel_count)
{
    assert_tag_debug_untracked_jul_11_2011(227, packet_controller);
    assert_tag_debug_untracked_jul_11_2011(228, source_init);

    m_state = _sound_source_idle;
    m_packet_controller = packet_controller;
    c_platform_source_packet_controller::set_owner(this);
    m_source_type = source_type;
    m_initial_sample_offset = 0;
    m_submitted_sample_offset = 0;

    bool result = false;
    long hresult = XAudioCreateSourceVoice(source_init, &m_voice);
    if (hresult >= 0)
    {
        result = true;
    }

    m_sound_channel_count = sound_channel_count;
    m_playing_sound_count = 0;
    m_queued_sound_count = 0;
    m_synch_id = NONE;
    m_flags.clear();
    memset(m_sound_queue, 0, sizeof(m_sound_queue));

    return result;
}

long c_platform_source_datum::get_sound_channel_count(void) const
{
    return m_sound_channel_count;
}

void c_platform_source_datum::dispose(void)
{
    if (m_voice)
    {
        m_voice->Release();
        m_voice = NULL;
    }
}

void c_platform_source_datum::flush(void)
{
    assert_tag_debug_untracked_jul_11_2011(284, m_queued_sound_count==0);
    assert_tag_debug_untracked_jul_11_2011(285, m_playing_sound_count==0);

    if (m_state != _sound_source_idle)
    {
        while (!update_stopped_status(true))
        {
        }
    }

    if (m_playing_sound_count != 0)
    {
        generate_event(_event_warning, "DirectSound: you're screwed if you try to save and quit -- the devil.");
        m_playing_sound_count = 0;
    }

    if (m_queued_sound_count != 0)
    {
        generate_event(_event_warning, "DirectSound: you're definitely screwed if you try to save and quit -- the devil.");
        m_queued_sound_count = 0;
    }
}

void c_platform_source_datum::initialize_channel(long synch_id)
{
    unsigned char status;

    m_synch_id = synch_id;
    m_flags.set(_platform_source_waiting_for_synch_bit, m_synch_id != NONE);
    m_flags.set(_platform_source_start_on_first_packet_bit, !m_flags.test(_platform_source_waiting_for_synch_bit));
    m_flags.set(_platform_source_paused_bit, false);
    m_voice->GetVoiceState(&status);
    assert_tag_debug_untracked_jul_11_2011(323, (status & ~XAUDIOSOURCESTATE_DISCONTINUITY)==XAUDIOSOURCESTATE_READYPACKET);
    m_flags.set(_platform_source_flushing_bit, false);
    m_flags.set(_platform_source_no_more_packets_bit, false);
    m_flags.set(_platform_source_submitted_final_packet_bit, false);
    m_flags.set(_platform_source_playing_bit, true);
    m_flags.set(_platform_source_using_xma2_bit, false);
    m_flags.set(_platform_source_just_finished_transition_chunk_bit, false);
    set_envelope(0.0f, 0.1f);
    m_initial_sample_offset = 0;
    m_state = _sound_source_ready;
}

void c_platform_source_datum::pause_channel(void)
{
    if (is_playing())
    {
        m_flags.set(_platform_source_paused_bit, true);
    }
}

void c_platform_source_datum::prepare_for_unpause(void)
{
    if (m_state == _sound_source_stopping)
    {
        while (!update_stopped_status(true))
        {
        }
    }
    initialize_channel(m_synch_id);
}

void c_platform_source_datum::set_envelope(float attack_seconds, float release_seconds)
{
}

void c_platform_source_datum::clear_channel(void)
{
    if (!(TEST_BIT(k_needs_packet_states, m_state) || m_state!=_sound_source_idle || (m_queued_sound_count==0 && m_playing_sound_count==0)))
    {
        vwarn("TEST_BIT(k_needs_packet_states, m_state) || m_state!=_sound_source_idle || (m_queued_sound_count==0 && m_playing_sound_count==0)");
    }
    m_flags.set(_platform_source_flushing_bit, true);
    signal_complete();
    stop_immediately();
}

void c_platform_source_datum::restart_channel(void)
{
}

s_sound_permutation_chunk * c_platform_source_datum::try_to_get_queued_chunk(long queue_index) const
{
    return queue_index < m_queued_sound_count ? m_sound_queue[queue_index] : NULL;
}

c_static_string<256> c_platform_source_datum::dump_voice_state_error(char const * message, unsigned long status)
{
    c_static_string<256> result;
    result.print(
        "%s: this: 0x%p, status: %02x, sound_queue[0]: 0x%x, sound_queue[1]: 0x%x",
        message,
        this,
        status,
        m_sound_queue[0] ? m_sound_queue[0]->cache_datum_index : NONE,
        m_sound_queue[1] ? m_sound_queue[1]->cache_datum_index : NONE);
    return result;
}

void c_platform_source_datum::verify_channel(void)
{
    unsigned char status;
    m_voice->GetVoiceState(&status);
    voice_state_assert(445, status, m_flags.valid());

    switch (m_state)
    {
    case _sound_source_idle:
        voice_state_assert(450, status, m_queued_sound_count==0);
        voice_state_assert(451, status, m_playing_sound_count==0);
        voice_state_assert(455, status, (status&XAUDIOSOURCESTATE_STOPPING)!=0 || (status&XAUDIOSOURCESTATE_STARTED)==0);
        break;
    case _sound_source_stopping:
    case _sound_source_ready:
    case _sound_source_starved:
        voice_state_assert(461, status, m_queued_sound_count==0);
        voice_state_assert(462, status, m_playing_sound_count==0);
        break;
    case _sound_source_partially_queued:
        voice_state_assert(466, status, m_queued_sound_count==1);
        voice_state_assert(467, status, m_playing_sound_count<=1);
        voice_state_assert(468, status, is_playing());
        if (m_playing_sound_count == 0)
        {
        }
        else if (no_more_packets())
        {
        }
        else if (flushing())
        {
            voice_state_assert(484, status, (status&XAUDIOSOURCESTATE_STOPPING)!=0 || (status&XAUDIOSOURCESTATE_STARTED)==0);
        }
        else if (!m_flags.test(_platform_source_waiting_for_synch_bit))
        {
            voice_state_assert(490, status, (status & XAUDIOSOURCESTATE_STOPPING)==0 && (status&(k_xaudio_playing_status_mask))!=0);
        }
        break;
    case _sound_source_fully_queued:
        voice_state_assert(496, status, m_queued_sound_count==2);
        voice_state_assert(497, status, m_playing_sound_count<=2);
        voice_state_assert(498, status, is_playing());
        if (m_playing_sound_count == 0)
        {
        }
        else if (no_more_packets())
        {
        }
        else if (flushing())
        {
            voice_state_assert(513, status, (status&XAUDIOSOURCESTATE_STOPPING)!=0 || (status&XAUDIOSOURCESTATE_STARTED)==0);
        }
        else if (!m_flags.test(_platform_source_waiting_for_synch_bit))
        {
            voice_state_assert(519, status, (status & XAUDIOSOURCESTATE_STOPPING)==0 && (status&(k_xaudio_playing_status_mask))!=0);
        }
        break;
    default:
        voice_state_assert(525, status, !"bad DirectSound source state.");
        break;
    }
}

void c_platform_source_datum::set_initial_sample_offset(long initial_sample_offset)
{
    m_initial_sample_offset = initial_sample_offset;
}

bool c_platform_source_datum::update_stopped_status(bool force_stop)
{
    assert_tag_debug_untracked_jul_11_2011(545, force_stop || m_state==_sound_source_stopping);

    bool stopped = false;
    unsigned char status;
    m_voice->GetVoiceState(&status);
    stopped = (status & (XAUDIOSOURCESTATE_STARTED | XAUDIOSOURCESTATE_STARTING | XAUDIOSOURCESTATE_STOPPING)) == 0;
    if (stopped || force_stop)
    {
        flush_xaudio_source_internal();
        c_platform_source_packet_controller::flush();
        voice_state_assert(564, status, m_playing_sound_count==0);
        m_state = _sound_source_idle;
        release_sound_data();
        m_flags.set(_platform_source_flushing_bit, false);
        m_flags.set(_platform_source_playing_bit, false);
        m_flags.set(_platform_source_start_on_first_packet_bit, false);
    }
    return stopped || force_stop;
}

void c_platform_source_datum::update_flushed_status(void)
{
    assert_tag_debug_untracked_jul_11_2011(585, flushing());
    fake_finish_packets_due_to_stop();
}

bool c_platform_source_datum::can_queue_packets(void)
{
    bool result = false;
    if (!flushing() && TEST_BIT(k_needs_packet_states, m_state))
    {
        unsigned char status;
        long hresult = m_voice->GetVoiceState(&status);
        if (hresult >= 0)
        {
            result = (status & XAUDIOSOURCESTATE_READYPACKET) != 0;
        }
        else
        {
            generate_event(_event_warning, "DSOUND(%x): couldn't get channel status.", hresult);
        }

        if (m_flags.test(_platform_source_waiting_for_synch_bit) || m_flags.test(_platform_source_start_on_first_packet_bit))
        {
            voice_state_assert(636, status, (status&(XAUDIOSOURCESTATE_STARTED|XAUDIOSOURCESTATE_STARTING))==0);
        }
        else
        {
            voice_state_assert(645, status, m_flags.test(_platform_source_submitted_final_packet_bit) || ( (status&XAUDIOSOURCESTATE_STOPPING)==0 && (status&(k_xaudio_playing_status_mask))!=0 ));
        }
    }
    return result;
}

void c_platform_source_datum::fill(void)
{
    bool packet_queued = false;
    while (can_queue_packets())
    {
        if (queue_packet(packet_queued))
        {
            packet_queued = true;
        }
        else
        {
            break;
        }
    }
}

void c_platform_source_datum::start_for_synch(void)
{
    assert_tag_debug_untracked_jul_11_2011(675, m_synch_id!=NONE);
    if (m_flags.test(_platform_source_waiting_for_synch_bit))
    {
        m_voice->Start(1);
        m_flags.set(_platform_source_waiting_for_synch_bit, false);
    }
}

bool c_platform_source_datum::queue_packet(bool include_queued_packets)
{
    bool result = false;
    s_platform_source_packet packet = {};
    if (c_platform_source_packet_controller::more_sound_data_available(this, include_queued_packets) &&
        c_platform_source_packet_controller::acquire_packet(this, &packet))
    {
        long submit_result;
        unsigned char status;

        assert_tag_debug_untracked_jul_11_2011(695, !m_flags.test(_platform_source_submitted_final_packet_bit));
        m_voice->GetVoiceState(&status);
        if (m_flags.test(_platform_source_waiting_for_synch_bit) || m_flags.test(_platform_source_start_on_first_packet_bit))
        {
            assert_tag_debug_untracked_jul_11_2011(705, (status&(XAUDIOSOURCESTATE_STARTED|XAUDIOSOURCESTATE_STARTING))==0);
        }
        else
        {
            voice_state_assert(713, status, ( (status&XAUDIOSOURCESTATE_STOPPING)==0 && (status&(k_xaudio_playing_status_mask))!=0 ));
        }

        switch (packet.type)
        {
        case _platform_source_packet_xaudio_packet:
            assert_tag_debug_untracked_jul_11_2011(722, !TEST_FLAG(m_flags, _platform_source_using_xma2_bit));
            submit_result = m_voice->SubmitPacket(&packet.xaudio_packet, 0);
            break;
        case _platform_source_packet_source_buffer:
            {
                unsigned long submit_flags = 0;
                if (!c_platform_source_packet_controller::more_sound_data_available(this, true) && no_more_packets())
                {
                    submit_flags = 1;
                }
                assert_tag_debug_untracked_jul_11_2011(737, TEST_FLAG(m_flags, _platform_source_using_xma2_bit));
                submit_result = m_voice->SubmitSourceBuffer(&packet.source_buffer, static_cast<unsigned char>(submit_flags));
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(743, "unreachable");
            break;
        }

        result = true;
        if (result)
        {
            m_initial_sample_offset = 0;
            c_platform_source_packet_controller::success_packet(this, &packet);
            if (m_flags.test(_platform_source_start_on_first_packet_bit))
            {
                m_voice->Start(1);
                m_flags.set(_platform_source_start_on_first_packet_bit, false);
            }
            if (!m_flags.test(_platform_source_waiting_for_synch_bit))
            {
                unsigned char submit_status;
                m_voice->GetVoiceState(&submit_status);
                voice_state_assert(767, status, (submit_status & XAUDIOSOURCESTATE_STOPPING)==0 && (submit_status&(k_xaudio_playing_status_mask))!=0);
            }
            if (!c_platform_source_packet_controller::more_sound_data_available(this, true) && no_more_packets())
            {
                m_voice->Discontinuity();
                m_flags.set(_platform_source_submitted_final_packet_bit, true);
            }
        }
        else
        {
            c_platform_source_packet_controller::failed_packet(this, &packet);
        }
        m_flags.set(_platform_source_queue_packet_pending_bit, false);
    }
    return result;
}

void c_platform_source_datum::debug_sound_cache(c_sound_cache_debugger * debugger)
{
    assert_tag_debug_untracked_jul_11_2011(792, m_playing_sound_count<=m_queued_sound_count);
    for (long queue_index = 0; queue_index < m_queued_sound_count; queue_index++)
    {
        debugger->add_reference(m_sound_queue[queue_index]);
    }
    c_platform_source_packet_controller::debug_hardware_references(this, debugger);
}

void c_platform_source_datum::completion_callback(void * context, unsigned long reason)
{
    c_platform_source_packet_controller::finished_packet(this, context, reason);
    if (no_more_packets())
    {
    }
    else if (!flushing())
    {
        fill();
    }
}

/* ---------- private code */

void c_platform_source_datum::release_sound_data(void)
{
    assert_tag_debug_untracked_jul_11_2011(827, VALID_COUNT(m_queued_sound_count, NUMBEROF(m_sound_queue)));
    while (m_queued_sound_count > 0)
    {
        sound_cache_sound_finished(m_sound_queue[m_queued_sound_count - 1]);
        m_queued_sound_count--;
    }
}

void c_platform_source_datum::fake_finish_packets_due_to_stop(void)
{
    if (m_playing_sound_count < m_queued_sound_count)
    {
        while (m_queued_sound_count > m_playing_sound_count)
        {
            sound_cache_sound_finished(m_sound_queue[m_queued_sound_count - 1]);
            m_queued_sound_count--;
        }
    }
    resync_internal_state_due_to_faked_completions();

    unsigned char status;
    m_voice->GetVoiceState(&status);
    bool stopped = (status & (XAUDIOSOURCESTATE_STARTED | XAUDIOSOURCESTATE_STARTING | XAUDIOSOURCESTATE_STOPPING)) == 0;
    if (stopped && m_state > _sound_source_stopping)
    {
        flush_xaudio_source_internal();
    }
}

void c_platform_source_datum::resync_internal_state_due_to_faked_completions(void)
{
    e_platform_source_state const k_state_according_to_queued_count[] =
    {
        _sound_source_stopping,
        _sound_source_partially_queued,
        _sound_source_fully_queued,
    };
    assert_tag_debug_untracked_jul_11_2011(878, VALID_INDEX(m_queued_sound_count, NUMBEROF(k_state_according_to_queued_count)));
    m_state = k_state_according_to_queued_count[m_queued_sound_count];
}

void c_platform_source_datum::flush_xaudio_source_internal(void)
{
    m_voice->Stop(1);
    if (m_flags.test(_platform_source_using_xma2_bit))
    {
        m_voice->FlushSourceBuffers();
    }
    else
    {
        m_voice->FlushPackets();
    }
}
