#pragma once
#ifndef __MIXING_BOARD_SLIDER_H__
#define __MIXING_BOARD_SLIDER_H__

/* ---------- headers */

#include "omaha\math\fixed_point_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_slider_movement_pattern
{
    _movement_pattern_linear = 0,
    _movement_pattern_light_ease_in,
    _movement_pattern_full_ease_in,
    _movement_pattern_light_ease_out,
    _movement_pattern_full_ease_out,
    _movement_pattern_light_ease_in_and_out,
    _movement_pattern_full_ease_in_and_out,
    k_total_slider_movement_patterns
};

enum e_slider_target_positions
{
    _slider_target_unspecified = 0,
    _slider_target_off,
    _slider_target_half,
    _slider_target_on,
    k_total_slider_target_positions
};
typedef c_enum<e_slider_target_positions, unsigned char, _slider_target_unspecified, k_total_slider_target_positions> c_slider_target_positions;

enum e_mixing_board_parent_slider_type
{
    _mixing_board_parent_slider_unused = 0,
    _mixing_board_parent_slider_regular,
    _mixing_board_parent_slider_invert,
    k_total_mixing_board_parent_slider_types
};
typedef c_enum<e_mixing_board_parent_slider_type, unsigned char, _mixing_board_parent_slider_unused, k_total_mixing_board_parent_slider_types> c_parent_slider_types;

/* ---------- definitions */

class c_mixing_board_slider
{
public:
    c_mixing_board_slider(void) {}
    ~c_mixing_board_slider(void) {}
    void initialize(void);
    void move_to_target(e_slider_target_positions target, long pattern, c_short_fixed seconds);
    void move_to_target(e_slider_target_positions target, long pattern, float seconds);
    void snap_to_target(e_slider_target_positions target);
    void freeze(void);
    void snap_to_position(c_short_fixed_unit position);
    void snap_to_position(float position);
    bool update(void);
    bool active(void) const;
    c_short_fixed time_remaining(void);
    void set_parent_slider(long index, e_mixing_board_parent_slider_type slider_type);
    c_short_fixed_unit get_value(void) const;
    e_slider_target_positions get_target(void) const;
    long get_parent_slider_index(void) const;
    c_parent_slider_types get_parent_slider_type(void) const;
    bool parent_slider_valid(void) const;

private:
    c_short_fixed_unit m_value;
    c_short_fixed_unit m_starting_value;
    c_short_fixed m_total_seconds;
    c_short_fixed m_seconds_remaining;
    unsigned char m_slider_pattern;
    c_slider_target_positions m_slider_target;
    c_parent_slider_types m_parent_slider_type;
    char m_parent_slider_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_mixing_board_slider::initialize(void)
{
    m_value.raw_bits = 0;
    m_starting_value.raw_bits = 0;
    m_total_seconds.raw_bits = 0;
    m_seconds_remaining.raw_bits = 0;
    m_slider_target = _slider_target_unspecified;
    m_slider_pattern = 0;
    m_parent_slider_type = _mixing_board_parent_slider_unused;
    m_parent_slider_index = -1;
}

#endif // __MIXING_BOARD_SLIDER_H__

