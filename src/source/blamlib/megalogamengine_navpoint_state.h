#pragma once
#ifndef __MEGALOGAMENGINE_NAVPOINT_STATE_H__
#define __MEGALOGAMENGINE_NAVPOINT_STATE_H__

/* ---------- headers */

#include "blamlib\megalogamengine_player_filter.h"
#include "omaha\game\megalogamengine\megalogamengine_text.h"
#include "omaha\interface\chud\chud_navpoints.h"

/* ---------- constants */

enum e_navpoint_priority
{
    _navpoint_priority_0 = 0,
    _navpoint_priority_1 = 1,
    _navpoint_priority_2 = 2,
    _navpoint_priority_3 = 3,
    k_navpoint_priority_count
};

/* ---------- definitions */

class c_bitstream;

struct s_megalogamengine_navpoint_state
{
    void initialize(void);
    bool operator==(s_megalogamengine_navpoint_state const & other) const;
    bool operator!=(s_megalogamengine_navpoint_state const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_dynamic_string m_text; // 0x0
    c_enum<e_chud_navpoint_icon_type, char, _chud_navpoint_icon_type_none, k_chud_navpoint_icon_type_count> m_icon; // 0xA
    c_player_filter m_visibility_filter; // 0xC
    c_enum<e_navpoint_priority, unsigned char, _navpoint_priority_0, k_navpoint_priority_count> m_priority; // 0x14
    char m_timer_index; // 0x15
    unsigned char m_minimum_distance; // 0x16
    unsigned char m_maximum_distance; // 0x17
};

/* ---------- prototypes */

/* ---------- globals */

extern char const * navpoint_icon_names[k_chud_navpoint_icon_type_count + 1];

/* ---------- public code */

#endif // __MEGALOGAMENGINE_NAVPOINT_STATE_H__

