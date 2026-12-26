#pragma once
#ifndef __MEGALOGAMENGINE_PLAYER_FILTER_H__
#define __MEGALOGAMENGINE_PLAYER_FILTER_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_player_reference.h"
#include "omaha\memory\static_arrays.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_constants.h"

/* ---------- constants */

enum e_player_filter_type
{
    _player_filter_type_none = 0,
    _player_filter_type_everyone = 1,
    _player_filter_type_2 = 2,
    _player_filter_type_3 = 3,
    _player_filter_type_specific_player = 4,
    _player_filter_type_5 = 5,
    k_player_filter_type_count
};

/* ---------- definitions */

class c_bitstream;
class c_player_filter;

class c_player_filter_modifier
{
public:
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void apply_to(c_player_filter * filter) const;

private:
    c_enum<e_player_filter_type, unsigned char, _player_filter_type_none, k_player_filter_type_count> m_type;
    c_player_reference m_player;
    c_custom_variable_reference m_included;
};

class c_player_filter
{
    friend class c_player_filter_modifier;

public:
    c_player_filter(void)
    {
    }

    void initialize(e_player_filter_type type);
    bool operator==(c_player_filter const & other) const;
    bool operator!=(c_player_filter const & other) const;
    c_string_builder describe(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool player_matches_filter(long player_index, e_multiplayer_team_designator team_designator) const;
    bool team_matches_filter(e_multiplayer_team_designator our_team_designator, e_multiplayer_team_designator other_team_designator) const;

    bool is_no_one(void) const
    {
        return m_type == _player_filter_type_none;
    }

    bool is_default(void) const
    {
        return m_type == _player_filter_type_5;
    }

private:
    c_enum<e_player_filter_type, unsigned char, _player_filter_type_none, k_player_filter_type_count> m_type;
    c_flags_no_init<long, unsigned long, 16> m_player_mask;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_PLAYER_FILTER_H__

