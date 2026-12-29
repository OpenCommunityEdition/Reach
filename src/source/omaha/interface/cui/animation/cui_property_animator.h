#ifndef __CUI_PROPERTY_ANIMATOR_H__
#define __CUI_PROPERTY_ANIMATOR_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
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

    void get(c_cui_animated_value<float> * value) const;
    void get(c_cui_animated_value<argb_color> * out_animated_value) const;
    void get_absolute_argb_color(argb_color * out_argb_color) const;
    void get_relative_argb_color(argb_color * out_argb_color) const;

private:
    void initialize_relative_long(void);
    void initialize_relative_real(void);
    void initialize_relative_argb_color(void);

    long m_property_name;
    long m_property_type; // e_cui_property_type
    c_enum<e_cui_property_absolute_composition_type, unsigned char, _cui_property_absolute_composition_replace, k_cui_property_absolute_composition_type_count> m_absolute_composition;
    c_enum<e_cui_property_relative_composition_type, unsigned char, _cui_property_relative_composition_multiply, k_cui_property_relative_composition_type_count> m_relative_composition;
    c_flags<e_flags, unsigned char, k_number_of_flags> m_flags;
    s_cui_property_value m_value;
    s_cui_property_value m_secondary_value;
    s_cui_property_value m_relative_identity_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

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

#endif // __CUI_PROPERTY_ANIMATOR_H__

