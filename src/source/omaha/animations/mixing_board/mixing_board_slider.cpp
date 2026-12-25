#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\mixing_board_slider.cpp"

/* ---------- headers */

#include "omaha\animations\mixing_board\mixing_board_slider.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_short_fixed_unit k_fixed_target_positions[k_total_slider_target_positions] =
{
    0,
    0,
    c_short_fixed_unit::k_fixed_half,
    c_short_fixed_unit::k_fixed_one,
};

/* ---------- public code */

void c_mixing_board_slider::move_to_target(e_slider_target_positions target, long pattern, c_short_fixed seconds)
{
    pattern = PIN(pattern, 0, k_total_slider_movement_patterns - 1);
    if (target != _slider_target_unspecified)
    {
        if (target != m_slider_target || pattern != m_slider_pattern)
        {
            m_slider_target = target;
            m_slider_pattern = static_cast<unsigned char>(pattern);
            m_total_seconds = seconds;
            m_seconds_remaining = seconds;
            m_starting_value = m_value;
        }
        else
        {
            m_seconds_remaining = m_seconds_remaining > seconds ? seconds : m_seconds_remaining;
        }
    }
}

void c_mixing_board_slider::move_to_target(e_slider_target_positions target, long pattern, float seconds)
{
    pattern = PIN(pattern, 0, k_total_slider_movement_patterns - 1);
    if (target != _slider_target_unspecified)
    {
        seconds = PIN(seconds, 0.0f, 127.0f);

        c_short_fixed fixed_seconds;
        fixed_seconds.import_real(seconds);
        move_to_target(target, pattern, fixed_seconds);
    }
}

void c_mixing_board_slider::snap_to_target(e_slider_target_positions target)
{
    if (target != _slider_target_unspecified)
    {
        freeze();
        m_slider_target = target;
        m_value = k_fixed_target_positions[target];
    }
}

void c_mixing_board_slider::freeze(void)
{
    m_starting_value = m_value;
    m_total_seconds.raw_bits = 0;
    m_seconds_remaining.raw_bits = 0;
    m_slider_target = _slider_target_unspecified;
}

void c_mixing_board_slider::snap_to_position(c_short_fixed_unit position)
{
    freeze();
    m_value = position;
}

void c_mixing_board_slider::snap_to_position(float position)
{
    freeze();
    position = clamp_to_unit_space(position);
    m_value.import_real(position);
}

bool c_mixing_board_slider::update(void)
{
    bool slider_updated = false;
    if (m_slider_target != _slider_target_unspecified)
    {
        c_short_fixed_unit target_value = k_fixed_target_positions[m_slider_target];
        if (m_value != target_value)
        {
            if (m_total_seconds.raw_bits != 0)
            {
                c_short_fixed fixed_tick_length;
                fixed_tick_length.import_real(game_tick_length());
                if (m_seconds_remaining > fixed_tick_length)
                {
                    float seconds_remaining = m_seconds_remaining.export_real();
                    seconds_remaining -= game_tick_length();

                    float starting_value = m_starting_value.export_real();
                    float value_delta = target_value.export_real() - starting_value;
                    float inverse_t = seconds_remaining / m_total_seconds.export_real();
                    float t = PIN(1.0f - inverse_t, k_real_epsilon, 1.0f);
                    float v = 0.0f;

                    switch (m_slider_pattern)
                    {
                    case _movement_pattern_linear:
                        v = t;
                        break;
                    case _movement_pattern_light_ease_in:
                        v = t + (1.0f - t) * t;
                        break;
                    case _movement_pattern_full_ease_in:
                        v = t + (1.0f - t) * t * t;
                        break;
                    case _movement_pattern_light_ease_out:
                        v = t * t;
                        break;
                    case _movement_pattern_full_ease_out:
                        v = t * t * t;
                        break;
                    case _movement_pattern_light_ease_in_and_out:
                        if (t < 0.5f)
                        {
                            t = t * 2.0f;
                            v = t * t * t;
                            v = v * 0.5f;
                        }
                        else
                        {
                            t = (t - 0.5f) * 2.0f;
                            v = t + (1.0f - t) * t;
                            v = 0.5f + v * 0.5f;
                        }
                        break;
                    case _movement_pattern_full_ease_in_and_out:
                        if (t < 0.5f)
                        {
                            t = t * 2.0f;
                            v = t * t;
                            v = v * 0.5f;
                        }
                        else
                        {
                            t = (t - 0.5f) * 2.0f;
                            v = t + (1.0f - t) * t * t;
                            v = 0.5f + v * 0.5f;
                        }
                        break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(189, "unreachable");
                        break;
                    }

                    float new_value = starting_value + v * value_delta;
                    c_short_fixed_unit old_value = m_value;
                    m_value.import_real(new_value);

                    short min_raw_value = m_starting_value.raw_bits > target_value.raw_bits ? target_value.raw_bits : m_starting_value.raw_bits;
                    short max_raw_value = MAX(m_starting_value.raw_bits, target_value.raw_bits);
                    m_value.raw_bits = PIN(m_value.raw_bits, min_raw_value, max_raw_value);
                    m_seconds_remaining.import_real(seconds_remaining);

                    if (m_value == old_value)
                    {
                        if (m_value.raw_bits < target_value.raw_bits)
                        {
                            m_value.raw_bits++;
                        }
                        else if (m_value.raw_bits > target_value.raw_bits)
                        {
                            m_value.raw_bits--;
                        }
                        else
                        {
                            snap_to_target(m_slider_target);
                        }
                    }
                }
                else
                {
                    snap_to_target(m_slider_target);
                }
            }
            else
            {
                snap_to_target(m_slider_target);
            }
        }
        else
        {
            freeze();
        }
    }
    return slider_updated;
}

void c_mixing_board_slider::set_parent_slider(long index, e_mixing_board_parent_slider_type slider_type)
{
    assert_tag_debug_untracked_jul_11_2011(245, index==NONE || (index>=0 && index<=k_char_max));

    if (slider_type == _mixing_board_parent_slider_unused || index == NONE)
    {
        m_parent_slider_type = _mixing_board_parent_slider_unused;
        m_parent_slider_index = NONE;
    }
    else
    {
        m_parent_slider_type = slider_type;
        m_parent_slider_index = static_cast<char>(index);
    }
}

/* ---------- private code */
