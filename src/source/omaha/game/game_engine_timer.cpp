#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_timer.cpp"
#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/bitstream.h"

/* ---------- headers */

#include "omaha\game\game_engine_timer.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_time.h"
#include "omaha\memory\bitstream.h"

#include <math.h>

/* ---------- constants */

static float const k_game_engine_timer_real_rates[k_game_engine_timer_rate_count] =
{
    0.0f,
    0.1f,
    0.25f,
    0.5f,
    0.75f,
    1.0f,
    1.25f,
    1.5f,
    1.75f,
    2.0f,
    3.0f,
    4.0f,
    5.0f,
    10.0f,
    -0.1f,
    -0.25f,
    -0.5f,
    -0.75f,
    -1.0f,
    -1.25f,
    -1.5f,
    -1.75f,
    -2.0f,
    -3.0f,
    -4.0f,
    -5.0f,
    -10.0f,
};

/* ---------- definitions */

/* ---------- prototypes */

extern long quanta_from_ticks(long ticks);
extern long ticks_from_quanta(long quanta);
extern long quantized_rate_from_timer_rate(e_game_engine_timer_rate timer_rate);

/* ---------- globals */

/* ---------- public code */

void s_game_engine_timer_state_data::build_simulation_baseline(long initial_seconds_left)
{
    seconds_left = static_cast<unsigned short>(initial_seconds_left);
    timer_rate = _game_engine_timer_rate_stopped;
    on_edge = false;
}

void s_game_engine_timer_state_data::encode(c_bitstream * packet, long time_encoding_bit_count) const
{
#line 72
    assert_tag_debug_untracked_jul_11_2011(72, SUFFICIENT_UNSIGNED_BIT_COUNT(seconds_left, time_encoding_bit_count));
    packet->write_integer("timer-seconds-left", seconds_left, time_encoding_bit_count);
    packet->write_enum("timer-enumerated-rate", timer_rate);
    packet->write_bool("timer-at-edge", on_edge);
}

void s_game_engine_timer_state_data::decode(c_bitstream * packet, long time_encoding_bit_count)
{
    seconds_left = static_cast<unsigned short>(packet->read_integer("timer-seconds-left", time_encoding_bit_count));
    packet->read_enum("timer-enumerated-rate", &timer_rate);
    on_edge = packet->read_bool("timer-at-edge");
}

void c_game_engine_timer::initialize(long ticks_left)
{
    set_ticks_left(ticks_left);
    set_rate(_game_engine_timer_rate_100_percent);
}

void c_game_engine_timer::update(void)
{
    long quantized_rate = quantized_rate_from_timer_rate(m_timer_rate);
    if (quantized_rate >= static_cast<long>(m_quanta_left))
    {
        m_quanta_left = 0;
        m_timer_rate = _game_engine_timer_rate_stopped;
    }
    else
    {
        m_quanta_left = m_quanta_left - quantized_rate;
    }
}

bool c_game_engine_timer::update_with_max_value(long maximum_ticks)
{
    long original_seconds_left = get_seconds_left_for_display();
    update();
    maximum_ticks = PIN(maximum_ticks, 0, k_game_engine_timer_maximum_ticks);
    long maximum_quanta = quanta_from_ticks(maximum_ticks);
    if (maximum_quanta > 0 && m_quanta_left > static_cast<unsigned long>(maximum_quanta) && k_game_engine_timer_real_rates[m_timer_rate] < 0.0f)
    {
        m_timer_rate = _game_engine_timer_rate_stopped;
        m_quanta_left = maximum_quanta;
    }
    return original_seconds_left != get_seconds_left_for_display();
}

long quanta_from_ticks(long ticks)
{
    return ticks * k_game_engine_timer_quanta_per_tick;
}

bool c_game_engine_timer::is_expired(void) const
{
    return m_quanta_left == 0;
}

void c_game_engine_timer::set_rate(e_game_engine_timer_rate rate)
{
    m_timer_rate = rate;
}

long c_game_engine_timer::get_ticks_left(void) const
{
    return ticks_from_quanta(m_quanta_left);
}

long ticks_from_quanta(long quanta)
{
    return quanta / k_game_engine_timer_quanta_per_tick;
}

void c_game_engine_timer::set_ticks_left(long ticks_left)
{
    ticks_left = PIN(ticks_left, 0, k_game_engine_timer_maximum_ticks);
    m_quanta_left = quanta_from_ticks(ticks_left);
}

long c_game_engine_timer::get_seconds_left_for_display(void) const
{
    return game_ticks_to_seconds_ceil(get_ticks_left());
}

void c_game_engine_timer::set_seconds_left_for_display(long seconds_left)
{
    long ticks_left = 0;
    if (seconds_left >= 0)
    {
        if (k_game_engine_timer_real_rates[m_timer_rate] >= 0.0f)
        {
            ticks_left = game_seconds_integer_to_ticks(seconds_left);
        }
        else
        {
            ticks_left = int_max(0, game_seconds_integer_to_ticks(seconds_left - 1) + 1);
        }
    }
    else
    {
        generate_event(_event_error, "game_engine:timer:set_seconds_left_for_display: seconds value out of range: %i", ticks_left);
    }
    m_quanta_left = quanta_from_ticks(ticks_left);
}

void c_game_engine_timer::copy_from(c_game_engine_timer const * other)
{
    m_quanta_left = other->m_quanta_left;
    m_timer_rate = other->m_timer_rate;
}

bool c_game_engine_timer::build_update(s_game_engine_timer_state_data * state_data) const
{
    bool updated = false;
    long tick_rate = game_tick_rate();
    long ticks_past_second = get_ticks_left() % tick_rate;
    long seconds_left = get_seconds_left_for_display();
    if (seconds_left != state_data->seconds_left)
    {
        state_data->seconds_left = static_cast<unsigned short>(seconds_left);
        updated = true;
    }
    if (m_timer_rate != state_data->timer_rate)
    {
        state_data->timer_rate = m_timer_rate;
        updated = true;
    }
    if (k_game_engine_timer_real_rates[m_timer_rate] > 0.0f)
    {
        state_data->on_edge = ticks_past_second == 0 || ticks_past_second == tick_rate - 1;
    }
    else if (k_game_engine_timer_real_rates[m_timer_rate] < 0.0f)
    {
        state_data->on_edge = ticks_past_second == 1 || ticks_past_second == 2;
    }
    else if (k_game_engine_timer_real_rates[m_timer_rate] == 0.0f)
    {
        state_data->on_edge = ticks_past_second == 0;
    }
    if (updated)
    {
        generate_event(_event_verbose, "game_engine:timer:build_update: seconds_left %i rate %2.2f on_edge %i",
            state_data->seconds_left,
            k_game_engine_timer_real_rates[state_data->timer_rate],
            state_data->on_edge);
    }
    return updated;
}

void c_game_engine_timer::apply_update(s_game_engine_timer_state_data const * state_data)
{
    long ticks_left = 0;
    if (state_data->on_edge)
    {
        if (k_game_engine_timer_real_rates[state_data->timer_rate] >= 0.0f)
        {
            ticks_left = game_seconds_integer_to_ticks(state_data->seconds_left);
        }
        else
        {
            ticks_left = game_seconds_integer_to_ticks(state_data->seconds_left - 1) + 1;
        }
    }
    else
    {
        ticks_left = int_max(0, game_seconds_integer_to_ticks(state_data->seconds_left) - game_tick_rate() / 2);
    }

    if (ticks_left >= 0 && ticks_left <= k_game_engine_timer_maximum_ticks)
    {
        long display_seconds = game_ticks_to_seconds_ceil(ticks_from_quanta(m_quanta_left));
        float delta_seconds = game_ticks_to_seconds(static_cast<float>(ticks_left - ticks_from_quanta(m_quanta_left)));
        if (m_timer_rate != state_data->timer_rate)
        {
            if (k_game_engine_timer_real_rates[state_data->timer_rate] == 0.0f)
            {
                if (state_data->seconds_left == display_seconds)
                {
                    generate_event(_event_status, "game_engine:timer:discarded update on stopping timer with same display value (delta %f seconds)", delta_seconds);
                }
                else if (state_data->on_edge)
                {
                    generate_event(_event_status, "game_engine:timer:applied on-edge update (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(ticks_left);
                }
                else if (state_data->seconds_left - display_seconds == 1)
                {
                    generate_event(_event_status, "game_engine:timer:minimally increased stopping timer with nearby display value (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(game_seconds_integer_to_ticks(state_data->seconds_left - 1) + 1);
                }
                else if (state_data->seconds_left - display_seconds == -1)
                {
                    generate_event(_event_status, "game_engine:timer:minimally decreased stopping timer with nearby display value (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(game_seconds_integer_to_ticks(state_data->seconds_left));
                }
                else
                {
                    generate_event(_event_status, "game_engine:timer:treating stopping timer with distant display value (delta %f seconds) as a manual value set", delta_seconds);
                    m_quanta_left = quanta_from_ticks(ticks_left);
                }
            }
            else if ((state_data->on_edge && fabs(delta_seconds) <= 0.34f) || fabs(delta_seconds) >= 1.0f)
            {
                generate_event(_event_status, "game_engine:timer:applied on-edge update during rate change (delta %f seconds)", delta_seconds);
                m_quanta_left = quanta_from_ticks(ticks_left);
            }
            else if (fabs(delta_seconds) >= 1.0f)
            {
                if (state_data->seconds_left - display_seconds == 1)
                {
                    generate_event(_event_status, "game_engine:timer:minimally increased rate-changing timer with nearby display value (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(game_seconds_integer_to_ticks(state_data->seconds_left - 1) + 1);
                }
                else if (state_data->seconds_left - display_seconds == -1)
                {
                    generate_event(_event_status, "game_engine:timer:minimally decreased rate-changing timer with nearby display value (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(game_seconds_integer_to_ticks(state_data->seconds_left));
                }
                else
                {
                    generate_event(_event_status, "game_engine:timer:applied distant update bundled with rate change (delta %f seconds)", delta_seconds);
                    m_quanta_left = quanta_from_ticks(ticks_left);
                }
            }
            else
            {
                generate_event(_event_status, "game_engine:timer:discarded nearby update due to rate change (delta %f seconds)", delta_seconds);
            }
        }
        else if ((delta_seconds > 0.0f && delta_seconds < 1.0f && k_game_engine_timer_real_rates[state_data->timer_rate] < 0.0f) ||
            (delta_seconds < 0.0f && delta_seconds > -1.0f && k_game_engine_timer_real_rates[state_data->timer_rate] > 0.0f))
        {
            generate_event(_event_status, "game_engine:timer:discarded update that appears to have been resent off-schedule (delta %f seconds)", delta_seconds);
        }
        else if (k_game_engine_timer_real_rates[state_data->timer_rate] == 0.0f && state_data->seconds_left == display_seconds)
        {
            generate_event(_event_status, "game_engine:timer:discarded update on stopped timer with same display value (delta %f seconds)", delta_seconds);
        }
        else if (state_data->on_edge)
        {
            generate_event(_event_status, "game_engine:timer:applied on-edge update (delta %f seconds)", delta_seconds);
            m_quanta_left = quanta_from_ticks(ticks_left);
        }
        else if (delta_seconds > 1.0f || delta_seconds < -1.0f)
        {
            generate_event(_event_status, "game_engine:timer:applied distant update (delta %f seconds)", delta_seconds);
            m_quanta_left = quanta_from_ticks(ticks_left);
        }
    }
    else
    {
        generate_event(_event_error, "game_engine:timer:received tick value out of range %i", ticks_left);
    }

    m_timer_rate = state_data->timer_rate;
    if (m_quanta_left == 0)
    {
        m_timer_rate = _game_engine_timer_rate_stopped;
    }
    generate_event(_event_verbose, "game_engine:timer:apply_update: seconds_left %i rate %2.2f",
        state_data->seconds_left,
        k_game_engine_timer_real_rates[state_data->timer_rate]);
}

e_game_engine_timer_rate timer_rate_from_real_rate(float real_rate)
{
    long best_rate = _game_engine_timer_rate_stopped;
    float best_distance_squared = (real_rate - k_game_engine_timer_real_rates[best_rate]) * (real_rate - k_game_engine_timer_real_rates[best_rate]);
    for (long rate_index = 0; rate_index < k_game_engine_timer_rate_count; rate_index++)
    {
        float difference = real_rate - k_game_engine_timer_real_rates[rate_index];
        float distance_squared = difference * difference;
        if (distance_squared < best_distance_squared)
        {
            best_rate = rate_index;
            best_distance_squared = distance_squared;
        }
    }
    return static_cast<e_game_engine_timer_rate>(best_rate);
}

long quantized_rate_from_timer_rate(e_game_engine_timer_rate timer_rate)
{
    return static_cast<long>(k_game_engine_timer_real_rates[timer_rate] * k_game_engine_timer_quanta_per_tick + 0.5f);
}

/* ---------- private code */
