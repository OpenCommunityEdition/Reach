#ifndef __AIMING_CHANNEL_H__
#define __AIMING_CHANNEL_H__
#pragma once

/* ---------- headers */

#include "omaha\animations\mixing_board\channels\channel_base.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct animation_aiming_screen_bounds;
struct real_orientation;

class c_aiming_channel_settings :
    public c_base_channel_settings
{
public:
    euler_angles2d angles;    // 0x14
    bool angles_are_valid;    // 0x1C
};

class c_aiming_channel :
    public c_channel_base
{
public:
    c_aiming_channel(void);
    ~c_aiming_channel(void);

    void initialize(void);
    void reset(void);
    void append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const;
    void apply_node_orientations(
        render_model_definition const * model,
        float weight,
        c_big_flags_typed_no_init<long, 256> const * node_mask,
        long node_orientations_count,
        real_orientation * out_node_orientations,
        void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float),
        long profile_user_data);
    void set_euler_angles(euler_angles2d const & src);
    void set_yaw(float yaw);
    void set_pitch(float pitch);
    animation_aiming_screen_bounds const * get_aiming_screen_bounds(void) const;
    void get_channel_settings(c_aiming_channel_settings * settings) const;
    bool update(void);

private:
    c_aiming_channel(c_aiming_channel const &);
    c_aiming_channel & operator=(c_aiming_channel const &);
    bool setup_channel(c_aiming_channel_settings const * settings);

    euler_angles2d m_angles;        // 0x20
    euler_angles2d m_target_angles; // 0x28
    real_rectangle2d m_bounds;      // 0x30
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AIMING_CHANNEL_H__

