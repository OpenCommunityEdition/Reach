#ifndef __ANIMATION_CHANNEL_H__
#define __ANIMATION_CHANNEL_H__
#pragma once

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\channel_base.h"

/* ---------- constants */

enum e_animation_state_flags
{
    _animation_state_flag_bit_3 = 3,
    k_animation_state_flag_count = 10,
};

typedef c_flags<e_animation_state_flags, unsigned long, k_animation_state_flag_count> t_animation_state_flags;

/* ---------- definitions */

class c_animation_channel :
    public c_channel_base
{
public:
    void initialize(void);
    bool playback_complete(void) const;
    void set_playback_complete(void);
    void reset(void);
    t_animation_state_flags const & get_state_flags(void) const;

private:
    unsigned char m_unknown_20[0x54 - 0x20];
    t_animation_state_flags m_state_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_CHANNEL_H__

