#pragma once
#ifndef __MEGALOGAMENGINE_BOUNDARY_STATE_H__
#define __MEGALOGAMENGINE_BOUNDARY_STATE_H__

/* ---------- headers */

#include "blamlib\megalogamengine_player_filter.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_megalo_object_boundary_state
{
    void initialize(e_player_filter_type filter_type);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool build_update(s_megalo_object_boundary_state * update) const;
    void apply_update(s_megalo_object_boundary_state const * update);

    c_player_filter m_visibility_filter; // 0x0
    char m_color_player_variable_index; // 0x8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_BOUNDARY_STATE_H__

