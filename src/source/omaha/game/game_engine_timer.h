#pragma once
#ifndef __GAME_ENGINE_TIMER_H__
#define __GAME_ENGINE_TIMER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_timer_rate
{
    _game_engine_timer_rate_stopped = 0,
    _game_engine_timer_rate_10_percent,
    _game_engine_timer_rate_25_percent,
    _game_engine_timer_rate_50_percent,
    _game_engine_timer_rate_75_percent,
    _game_engine_timer_rate_100_percent,
    _game_engine_timer_rate_125_percent,
    _game_engine_timer_rate_150_percent,
    _game_engine_timer_rate_175_percent,
    _game_engine_timer_rate_200_percent,
    _game_engine_timer_rate_300_percent,
    _game_engine_timer_rate_400_percent,
    _game_engine_timer_rate_500_percent,
    _game_engine_timer_rate_1000_percent,
    _game_engine_timer_rate_negative_10_percent,
    _game_engine_timer_rate_negative_25_percent,
    _game_engine_timer_rate_negative_50_percent,
    _game_engine_timer_rate_negative_75_percent,
    _game_engine_timer_rate_negative_100_percent,
    _game_engine_timer_rate_negative_125_percent,
    _game_engine_timer_rate_negative_150_percent,
    _game_engine_timer_rate_negative_175_percent,
    _game_engine_timer_rate_negative_200_percent,
    _game_engine_timer_rate_negative_300_percent,
    _game_engine_timer_rate_negative_400_percent,
    _game_engine_timer_rate_negative_500_percent,
    _game_engine_timer_rate_negative_1000_percent,
    k_game_engine_timer_rate_count
};

enum
{
    k_game_engine_timer_quanta_per_tick = 20,
    k_game_engine_timer_maximum_ticks = 7 * 60 * 60 * 30
};

/* ---------- definitions */

class c_bitstream;

template<long k_maximum_count>
class c_static_string;

typedef c_enum<e_game_engine_timer_rate, unsigned char, 0, k_game_engine_timer_rate_count, s_default_enum_string_resolver> c_game_engine_timer_rate;
typedef c_enum_no_init<e_game_engine_timer_rate, unsigned char, 0, k_game_engine_timer_rate_count, s_default_enum_string_resolver> c_game_engine_timer_rate_no_init;

struct s_game_engine_timer_state_data
{
    unsigned short seconds_left;
    c_game_engine_timer_rate timer_rate;
    bool on_edge;

    void build_simulation_baseline(long initial_seconds_left);
    void encode(c_bitstream * packet, long time_encoding_bit_count) const;
    void decode(c_bitstream * packet, long time_encoding_bit_count);
};

class c_game_engine_timer
{
public:
    void initialize(long ticks_left);
    void update(void);
    bool update_with_max_value(long maximum_ticks);
    bool is_expired(void) const;
    bool is_counting_down(void) const;
    void set_rate(e_game_engine_timer_rate rate);
    long get_ticks_left(void) const;
    void set_ticks_left(long ticks_left);
    long get_seconds_left_for_display(void) const;
    void set_seconds_left_for_display(long seconds_left);
    void copy_from(c_game_engine_timer const * other);
    bool build_update(s_game_engine_timer_state_data * state_data) const;
    void apply_update(s_game_engine_timer_state_data const * state_data);

    template<long k_maximum_count>
    void print_to(c_static_string<k_maximum_count> * string) const;

private:
    union
    {
        struct
        {
            unsigned long m_quanta_left : 24;
            unsigned long : 8;
        };
        struct
        {
            unsigned char : 8;
            unsigned char : 8;
            unsigned char : 8;
            c_game_engine_timer_rate m_timer_rate;
        };
    };
};

/* ---------- prototypes */

extern e_game_engine_timer_rate timer_rate_from_real_rate(float real_rate);

extern long int_max(int a, long b);

/* ---------- globals */

/* ---------- public code */

template<long k_maximum_count>
void print_timer_seconds_to_string(long seconds, c_static_string<k_maximum_count> * string)
{
    long minutes = seconds / 60;
    long hours = minutes / 60;

    if (hours > 0)
    {
        string->append_print("%i:%02i:%02i", hours, minutes % 60, seconds % 60);
    }
    else if (minutes > 0)
    {
        string->append_print("%i:%02i", minutes, seconds % 60);
    }
    else
    {
        string->append_print("0:%02i", seconds);
    }
}

template<long k_maximum_count>
void c_game_engine_timer::print_to(c_static_string<k_maximum_count> * string) const
{
    long seconds_left = get_seconds_left_for_display();
    print_timer_seconds_to_string(seconds_left, string);
}

#endif // __GAME_ENGINE_TIMER_H__
