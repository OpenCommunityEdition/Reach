#ifndef __CUI_PROPERTY_ANIMATOR_H__
#define __CUI_PROPERTY_ANIMATOR_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_cui_property_absolute_composition_type
{
    _cui_property_absolute_composition_replace = 0,
    _cui_property_absolute_composition_relative,

    k_cui_property_absolute_composition_type_count
};

enum e_cui_property_relative_composition_type
{
    _cui_property_relative_composition_multiply = 0,
    _cui_property_relative_composition_add,

    k_cui_property_relative_composition_type_count
};

/* ---------- definitions */

union argb_color;

class c_cui_property_animator
{
public:
    enum e_flags
    {
        _initialized_bit = 0,

        k_number_of_flags
    };

    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, long value);
    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, long value, long secondary_value);
    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, float value);
    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, float value, float secondary_value);
    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, argb_color const * value);
    c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, argb_color const * value, argb_color const * secondary_value);

    void get(c_cui_animated_value<long> * out_animated_value) const;
    void get(c_cui_animated_value<float> * value) const;
    void get(c_cui_animated_value<argb_color> * out_animated_value) const;
    void get_absolute_argb_color(argb_color * out_argb_color) const;
    void get_relative_argb_color(argb_color * out_argb_color) const;
    long get_property_name(void) const;
    e_cui_property_type get_property_type(void) const;
    long get_absolute_long(void) const;
    long get_initial_relative_long(void) const;
    long get_relative_long(void) const;
    bool composite_absolute_long(unsigned long priority, long value);
    bool composite_relative_long(long value);
    float get_absolute_real(void) const;
    float get_initial_relative_real(void) const;
    float get_relative_real(void) const;
    bool composite_absolute_real(unsigned long priority, float value);
    bool composite_relative_real(float value);
    void get_initial_relative_argb_color(argb_color * out_argb_color) const;
    bool composite_absolute_argb_color(unsigned long priority, argb_color const * value);
    bool composite_relative_argb_color(argb_color const * value);

private:
    void initialize_relative_long(void);
    void initialize_relative_real(void);
    void initialize_relative_argb_color(void);
    void set_absolute_long(long value);
    void set_relative_long(long value);
    void set_absolute_real(float value);
    void set_relative_real(float value);
    void set_absolute_argb_color(argb_color const * value);
    bool should_overwrite_absolute(unsigned long priority) const;

    long m_property_name;
    long m_property_type; // e_cui_property_type
    c_enum<e_cui_property_absolute_composition_type, unsigned char, _cui_property_absolute_composition_replace, k_cui_property_absolute_composition_type_count> m_absolute_composition;
    c_enum<e_cui_property_relative_composition_type, unsigned char, _cui_property_relative_composition_multiply, k_cui_property_relative_composition_type_count> m_relative_composition;
    c_flags<e_flags, unsigned char, k_number_of_flags> m_flags;
    s_cui_property_value m_value;
    s_cui_property_value m_secondary_value;
    s_cui_property_value m_relative_identity_value;
    unsigned long m_absolute_priority;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_cui_property_animator::get(c_cui_animated_value<long> * out_animated_value) const
{
    assert_decomp(out_animated_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 129);
    out_animated_value->set(get_absolute_long(), get_relative_long());
}

inline void c_cui_property_animator::get(c_cui_animated_value<argb_color> * out_animated_value) const
{
    assert_decomp(out_animated_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 145);
    get_absolute_argb_color(out_animated_value->get_absolute());
    get_relative_argb_color(out_animated_value->get_relative());
}

inline void c_cui_property_animator::get_absolute_argb_color(argb_color * out_argb_color) const
{
    cui_property_value_get_argb_color(&m_value, out_argb_color);
}

inline void c_cui_property_animator::get_relative_argb_color(argb_color * out_argb_color) const
{
    cui_property_value_get_argb_color(&m_relative_identity_value, out_argb_color);
}

inline long c_cui_property_animator::get_property_name(void) const
{
    return m_property_name;
}

inline e_cui_property_type c_cui_property_animator::get_property_type(void) const
{
    return static_cast<e_cui_property_type>(m_property_type);
}

inline long c_cui_property_animator::get_absolute_long(void) const
{
    return cui_property_value_get_long(&m_value);
}

inline long c_cui_property_animator::get_initial_relative_long(void) const
{
    return cui_property_value_get_long(&m_secondary_value);
}

inline long c_cui_property_animator::get_relative_long(void) const
{
    return cui_property_value_get_long(&m_relative_identity_value);
}

inline bool c_cui_property_animator::composite_absolute_long(unsigned long priority, long value)
{
    bool composited = false;
    if (m_property_type == _cui_property_type_long && should_overwrite_absolute(priority))
    {
        set_absolute_long(value);
        m_flags.set(_initialized_bit, false);
        m_absolute_priority = priority;
        composited = true;
    }
    return composited;
}

inline void c_cui_property_animator::set_absolute_long(long value)
{
    cui_property_value_set_long(&m_value, value);
}

inline bool c_cui_property_animator::composite_relative_long(long value)
{
    bool composited = false;
    if (m_property_type == _cui_property_type_long)
    {
        switch (m_relative_composition)
        {
        case _cui_property_relative_composition_add:
            set_relative_long(get_relative_long() + value);
            composited = true;
            break;
        case _cui_property_relative_composition_multiply:
            set_relative_long(get_relative_long() * value);
            composited = true;
            break;
        default:
            assert_decomp(false && "missing implementation", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 223);
            break;
        }
    }
    return composited;
}

inline void c_cui_property_animator::set_relative_long(long value)
{
    cui_property_value_set_long(&m_relative_identity_value, value);
}

inline float c_cui_property_animator::get_initial_relative_real(void) const
{
    return cui_property_value_get_real(&m_secondary_value);
}

inline bool c_cui_property_animator::composite_absolute_real(unsigned long priority, float value)
{
    bool composited = false;
    if (m_property_type == _cui_property_type_real && should_overwrite_absolute(priority))
    {
        set_absolute_real(value);
        m_flags.set(_initialized_bit, false);
        m_absolute_priority = priority;
        composited = true;
    }
    return composited;
}

inline void c_cui_property_animator::set_absolute_real(float value)
{
    cui_property_value_set_real(&m_value, value);
}

inline bool c_cui_property_animator::composite_relative_real(float value)
{
    bool composited = false;
    if (m_property_type == _cui_property_type_real)
    {
        switch (m_relative_composition)
        {
        case _cui_property_relative_composition_add:
            set_relative_real(get_relative_real() + value);
            composited = true;
            break;
        case _cui_property_relative_composition_multiply:
            set_relative_real(get_relative_real() * value);
            composited = true;
            break;
        default:
            assert_decomp(false && "missing implementation", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 249);
            break;
        }
    }
    return composited;
}

inline void c_cui_property_animator::set_relative_real(float value)
{
    cui_property_value_set_real(&m_relative_identity_value, value);
}

inline void c_cui_property_animator::get_initial_relative_argb_color(argb_color * out_argb_color) const
{
    cui_property_value_get_argb_color(&m_secondary_value, out_argb_color);
}

inline bool c_cui_property_animator::composite_absolute_argb_color(unsigned long priority, argb_color const * value)
{
    bool composited = false;
    if (m_property_type == _cui_property_type_argb_color && should_overwrite_absolute(priority))
    {
        set_absolute_argb_color(value);
        m_flags.set(_initialized_bit, false);
        m_absolute_priority = priority;
        composited = true;
    }
    return composited;
}

inline bool c_cui_property_animator::composite_relative_argb_color(argb_color const * value)
{
    assert_decomp(value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 260);
    bool composited = false;
    if (m_property_type == _cui_property_type_argb_color)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h"
        vassert_tag_debug_untracked_jul_11_2011(266, m_relative_identity_value.type == _cui_property_type_argb_color, "m_relative_value.type == _cui_property_type_argb_color");
        vassert_tag_debug_untracked_jul_11_2011(267, m_value.type == _cui_property_type_argb_color, "m_absolute_value.type == _cui_property_type_argb_color");
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch (m_relative_composition)
        {
        case _cui_property_relative_composition_add:
            real_argb_colors_add(&m_relative_identity_value.argb_color_value, value, &m_relative_identity_value.argb_color_value);
            m_relative_identity_value.argb_color_value.alpha = PIN(m_relative_identity_value.argb_color_value.alpha, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.red = PIN(m_relative_identity_value.argb_color_value.red, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.green = PIN(m_relative_identity_value.argb_color_value.green, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.blue = PIN(m_relative_identity_value.argb_color_value.blue, 0.0f, 1.0f);
            composited = true;
            break;
        case _cui_property_relative_composition_multiply:
            real_argb_colors_multiply(&m_relative_identity_value.argb_color_value, value, &m_relative_identity_value.argb_color_value);
            m_relative_identity_value.argb_color_value.alpha = PIN(m_relative_identity_value.argb_color_value.alpha, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.red = PIN(m_relative_identity_value.argb_color_value.red, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.green = PIN(m_relative_identity_value.argb_color_value.green, 0.0f, 1.0f);
            m_relative_identity_value.argb_color_value.blue = PIN(m_relative_identity_value.argb_color_value.blue, 0.0f, 1.0f);
            composited = true;
            break;
        default:
            assert_decomp(false && "missing implementation", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 282);
            break;
        }
    }
    return composited;
}

inline void c_cui_property_animator::set_absolute_argb_color(argb_color const * value)
{
    assert_decomp(value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h", 354);
    cui_property_value_set_argb_color(&m_value, value);
}

inline bool c_cui_property_animator::should_overwrite_absolute(unsigned long priority) const
{
    return m_flags.test(_initialized_bit) ||
        (m_absolute_composition == _cui_property_absolute_composition_replace && priority < m_absolute_priority) ||
        (m_absolute_composition == _cui_property_absolute_composition_relative && priority >= m_absolute_priority);
}

#endif // __CUI_PROPERTY_ANIMATOR_H__

