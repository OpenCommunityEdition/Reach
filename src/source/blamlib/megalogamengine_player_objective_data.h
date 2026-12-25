#pragma once
#ifndef __MEGALOGAMENGINE_PLAYER_OBJECTIVE_DATA_H__
#define __MEGALOGAMENGINE_PLAYER_OBJECTIVE_DATA_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_text.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_player_objective_data
{
    c_dynamic_string m_title;
    long m_allegiance_icon_index;
    c_dynamic_string m_description;
    long m_last_changed_time;

    void initialize(void);
    bool build_update(s_player_objective_data *update) const;
    void apply_update(s_player_objective_data const *update);
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_PLAYER_OBJECTIVE_DATA_H__
