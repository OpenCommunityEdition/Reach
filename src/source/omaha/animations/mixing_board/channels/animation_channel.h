#ifndef __ANIMATION_CHANNEL_H__
#define __ANIMATION_CHANNEL_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"

#include "omaha\animations\mixing_board\channels\channel_base.h"

/* ---------- constants */

enum e_animation_state_flags
{
    _animation_state_flag_bit_3 = 3,
    k_animation_state_flag_count = 10,
};

typedef c_flags<e_animation_state_flags, unsigned long, k_animation_state_flag_count> t_animation_state_flags;

/* ---------- definitions */

class c_animation_manager;
struct s_animation_event_data;

class c_animation_channel :
    public c_channel_base
{
public:
    void initialize(void);
    bool playback_complete(void) const;
    void set_playback_complete(void);
    void reset(void);
    t_animation_state_flags const & get_state_flags(void) const;
    long get_function_overlay_index(void) const;
    float get_frame_position(void) const;
    float get_playback_ratio(void) const;
    float get_playback_duration(void) const;
    bool get_primary_key_authored_time(float * out_time) const;
    bool update_to_playback_ratio(float ratio, c_animation_manager const * manager, void (*callback)(s_animation_event_data const *, long), long user_data);
    void set_playback_speed(float speed);

private:
    union
    {
    unsigned char m_unknown_20[0x54 - 0x20];
        float m_playback_speed;
    };
    t_animation_state_flags m_state_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\channels\\animation_channel.h"

inline void c_animation_channel::set_playback_speed(float speed)
{
    assert_tag_debug_untracked_jul_11_2011(458, valid());
    m_playback_speed = MAX(speed, k_real_epsilon);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ANIMATION_CHANNEL_H__

