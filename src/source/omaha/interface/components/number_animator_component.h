#pragma once
#ifndef __NUMBER_ANIMATOR_COMPONENT_H__
#define __NUMBER_ANIMATOR_COMPONENT_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_number_animator_component :
    public c_cui_object_component
{
public:
    enum e_animation_mode
    {
        _animation_mode_linear = 0,
        _animation_mode_exponential,
        _animation_mode_interpolate,
        _animation_mode_slot_machine,
        k_animation_mode_count,
    };

    typedef c_enum<e_animation_mode, unsigned char, _animation_mode_linear, k_animation_mode_count> t_animation_mode_enum;

    c_number_animator_component(void);
    c_number_animator_component(c_number_animator_component const & other);
    virtual ~c_number_animator_component(void);

    t_animation_mode_enum get_animation_mode(void) const
    {
        return t_animation_mode_enum(m_animation_mode);
    }

    void set_animation_mode(t_animation_mode_enum animation_mode)
    {
        m_animation_mode = animation_mode;
        m_animation_start_milliseconds = NONE;
    }

    float get_animation_param(void) const { return m_animation_param; }
    void set_animation_param(float animation_param) { m_animation_param = animation_param; }

    long get_digit_count(void) const { return m_digit_count; }
    void set_digit_count(long digit_count) { m_digit_count = digit_count; }

    float get_animation_start_time(void) const { return m_animation_start_time; }
    void set_animation_start_time(float animation_start_time) { m_animation_start_time = animation_start_time; }

    float get_animated_value(void) const { return m_animated_value; }

    float get_current_value(void) const { return m_current_value; }
    void set_current_value(float current_value)
    {
        if (m_current_value != current_value)
        {
            m_animation_start_milliseconds = NONE;
        }
        m_current_value = current_value;
    }

    float get_initial_animated_value(void) const { return m_initial_animated_value; }
    void set_initial_animated_value(float initial_animated_value)
    {
        m_initial_animated_value = initial_animated_value;
        m_has_initial_animated_value = true;
    }

    void get_counting_sound_reference(s_tag_reference * out_sound_reference) const;
    bool set_counting_sound_reference(s_tag_reference const * sound_reference);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_animation_mode m_animation_mode;
    float m_animation_param;
    float m_animation_start_time;
    long m_digit_count;
    float m_current_value;
    float m_animated_value;
    float m_initial_animated_value;
    bool m_has_initial_animated_value;
    long m_last_update_time;
    long m_animation_start_milliseconds;
    float m_start_animated_value;
    s_tag_reference m_counting_sound_reference;
    long m_counting_sound_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NUMBER_ANIMATOR_COMPONENT_H__
