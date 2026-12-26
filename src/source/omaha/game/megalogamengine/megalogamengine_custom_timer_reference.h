#pragma once
#ifndef __MEGALOGAMENGINE_CUSTOM_TIMER_REFERENCE_H__
#define __MEGALOGAMENGINE_CUSTOM_TIMER_REFERENCE_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_object.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_player.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_team.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_game_engine_timer;

class c_custom_timer_reference
{
public:
    enum e_custom_timer_type
    {
        _custom_timer_type_global_variable = 0,
        _custom_timer_type_player_variable = 1,
        _custom_timer_type_team_variable = 2,
        _custom_timer_type_object_variable = 3,
        _custom_timer_type_round_timer = 4,
        _custom_timer_type_sudden_death_timer = 5,
        _custom_timer_type_grace_period_timer = 6,
        k_custom_timer_type_count
    };

    c_game_engine_timer * get_timer(void) const;
    c_game_engine_timer const * get_const_timer(void) const;
    long get_max_value_ticks(void) const;
    void mark_for_networking_update(void) const;
    long try_and_get_seconds_left_for_display(void) const;
    bool is_writeable(void) const;
    bool operator==(c_custom_timer_reference const & other) const;
    bool operator!=(c_custom_timer_reference const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    c_game_engine_timer * get_timer_internal(bool writeable) const;

    union
    {
        c_explicit_player m_explicit_player;
        c_explicit_object m_explicit_object;
        c_explicit_team m_explicit_team;
    };
    c_enum_no_init<e_custom_timer_type, unsigned char, _custom_timer_type_global_variable, k_custom_timer_type_count> m_type; // 0x1
    unsigned char m_variable_index; // 0x2
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CUSTOM_TIMER_REFERENCE_H__

