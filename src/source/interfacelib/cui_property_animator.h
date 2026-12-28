#pragma once
#ifndef __CUI_PROPERTY_ANIMATOR_H__
#define __CUI_PROPERTY_ANIMATOR_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"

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

template<typename t_value> class c_cui_animated_value;

class __declspec(align(16)) c_cui_property_animator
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

    void get(c_cui_animated_value<float> * out_value) const;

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

#endif // __CUI_PROPERTY_ANIMATOR_H__
