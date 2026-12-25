#pragma once
#ifndef __MEGALOGAMENGINE_HUD_WIDGETS_H__
#define __MEGALOGAMENGINE_HUD_WIDGETS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_megalo_widget_position
{
    _megalo_widget_position_0 = 0,
    k_megalo_widget_position_count = 12
};

/* ---------- definitions */

class c_bitstream;

struct s_megalogamengine_widget_persistent_state
{
    c_enum<e_megalo_widget_position, unsigned char, _megalo_widget_position_0, k_megalo_widget_position_count> m_position;

    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_HUD_WIDGETS_H__
