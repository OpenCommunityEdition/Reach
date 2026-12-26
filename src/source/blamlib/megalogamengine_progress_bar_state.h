#pragma once
#ifndef __MEGALOGAMENGINE_PROGRESS_BAR_STATE_H__
#define __MEGALOGAMENGINE_PROGRESS_BAR_STATE_H__

/* ---------- headers */

#include "blamlib\megalogamengine_player_filter.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_progress_bar_state
{
    s_progress_bar_state(void);
    void initialize(void);
    bool operator==(s_progress_bar_state const & other) const;
    bool operator!=(s_progress_bar_state const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_player_filter m_visibility_filter; // 0x0
    char m_timer_index; // 0x8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_PROGRESS_BAR_STATE_H__

