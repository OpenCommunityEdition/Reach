#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_property_animator.h"

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "interfacelib\cui_property_animator.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\cui_load.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, long value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_long),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_long(&m_value, value);
    cui_property_value_set_long(&m_secondary_value, 0);
    initialize_relative_long();
    m_flags.set(_initialized_bit, true);
}

void c_cui_property_animator::initialize_relative_long(void)
{
    long identity_value = 0;
    switch (m_relative_composition)
    {
    case _cui_property_relative_composition_add:
        break;
    case _cui_property_relative_composition_multiply:
        identity_value = 1;
        break;
    default:
        assert_tag_debug_untracked_jul_11_2011(304, false && "missing implementation");
        break;
    }
    cui_property_value_set_long(&m_relative_identity_value, identity_value);
}

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, long value, long secondary_value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_long),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_long(&m_value, value);
    cui_property_value_set_long(&m_secondary_value, secondary_value);
    initialize_relative_long();
    m_flags.set(_initialized_bit, true);
}

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, float value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_real),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_real(&m_value, value);
    cui_property_value_set_real(&m_secondary_value, 0.0f);
    initialize_relative_real();
    m_flags.set(_initialized_bit, true);
}

void c_cui_property_animator::initialize_relative_real(void)
{
    float identity_value = 0.0f;
    switch (m_relative_composition)
    {
    case _cui_property_relative_composition_add:
        break;
    case _cui_property_relative_composition_multiply:
        identity_value = 1.0f;
        break;
    default:
        assert_tag_debug_untracked_jul_11_2011(324, false && "missing implementation");
        break;
    }
    cui_property_value_set_real(&m_relative_identity_value, identity_value);
}

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, float value, float secondary_value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_real),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_real(&m_value, value);
    cui_property_value_set_real(&m_secondary_value, secondary_value);
    initialize_relative_real();
    m_flags.set(_initialized_bit, true);
}

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, argb_color const * value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_argb_color),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_argb_color(&m_value, value);
    cui_property_value_set_argb_color(&m_secondary_value, global_real_argb_black);
    initialize_relative_argb_color();
    m_flags.set(_initialized_bit, true);
}

void c_cui_property_animator::initialize_relative_argb_color(void)
{
    argb_color const * identity_value = global_real_argb_black;
    m_relative_identity_value.type = _cui_property_type_argb_color;
    switch (m_relative_composition)
    {
    case _cui_property_relative_composition_add:
        break;
    case _cui_property_relative_composition_multiply:
        identity_value = global_real_argb_white;
        break;
    default:
        assert_tag_debug_untracked_jul_11_2011(345, false && "missing implementation");
        break;
    }
    cui_property_value_set_argb_color(&m_relative_identity_value, identity_value);
}

c_cui_property_animator::c_cui_property_animator(long property_name, e_cui_property_absolute_composition_type absolute_composition, e_cui_property_relative_composition_type relative_composition, argb_color const * value, argb_color const * secondary_value) :
    m_property_name(property_name),
    m_property_type(_cui_property_type_argb_color),
    m_absolute_composition(absolute_composition),
    m_relative_composition(relative_composition)
{
    cui_property_value_set_argb_color(&m_value, value);
    cui_property_value_set_argb_color(&m_secondary_value, secondary_value);
    initialize_relative_argb_color();
    m_flags.set(_initialized_bit, true);
}

/* ---------- private code */
