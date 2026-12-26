#pragma once
#ifndef __MEGALOGAMENGINE_STATISTICS_H__
#define __MEGALOGAMENGINE_STATISTICS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_megalo_game_statistics = 4,
};

enum e_megalo_game_statistic_format
{
    _megalo_game_statistic_format_number = 0,
    _megalo_game_statistic_format_signed_number,
    _megalo_game_statistic_format_percentage,
    _megalo_game_statistic_format_time,
    k_megalo_game_statistic_format_count
};

enum e_megalo_game_statistic_sort
{
    _megalo_game_statistic_sort_ascending = -1,
    _megalo_game_statistic_sort_none = 0,
    _megalo_game_statistic_sort_descending = 1,
    k_megalo_game_statistic_sort_maximum_value_plus_one = 3
};

enum e_megalo_game_statistic_grouping
{
    _megalo_game_statistic_grouping_player = 0,
    _megalo_game_statistic_grouping_player_and_team,
    k_megalo_game_statistic_grouping_count
};

/* ---------- definitions */

class c_bitstream;
template<long k_maximum_count>
class c_static_wchar_string;

class c_megalo_game_statistic
{
public:
    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool format_value_for_display(long value, c_static_wchar_string<1024> * buffer) const;

    long get_name_string_index(void) const
    {
        return m_name_string_index;
    }

    bool sorts_players(void) const
    {
        return true;
    }

    bool sorts_teams(void) const
    {
        return m_grouping != _megalo_game_statistic_grouping_player;
    }

    long compare(long value_a, long value_b) const
    {
        return (value_b - value_a) * m_sort;
    }

private:
    unsigned char m_name_string_index; // 0x0
    c_enum<e_megalo_game_statistic_format, unsigned char, _megalo_game_statistic_format_number, k_megalo_game_statistic_format_count> m_format; // 0x1
    c_enum<e_megalo_game_statistic_sort, char, _megalo_game_statistic_sort_ascending, k_megalo_game_statistic_sort_maximum_value_plus_one> m_sort; // 0x2
    c_enum<e_megalo_game_statistic_grouping, char, _megalo_game_statistic_grouping_player, k_megalo_game_statistic_grouping_count> m_grouping; // 0x3
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_STATISTICS_H__
