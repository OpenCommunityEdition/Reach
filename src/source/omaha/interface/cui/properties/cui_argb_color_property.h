#ifndef __CUI_ARGB_COLOR_PROPERTY_H__
#define __CUI_ARGB_COLOR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct s_cui_property_value;
union argb_color;
extern void cui_property_value_set(s_cui_property_value * property_value, argb_color const & value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, argb_color * out_value);
extern void cui_property_value_set_argb_color(s_cui_property_value * property_value, argb_color const * value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, argb_color * out_argb_color_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 29);
    assert_decomp(property_value->type == _cui_property_type_argb_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 30);
    assert_decomp(out_argb_color_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 31);
    *out_argb_color_value = property_value->argb_color_value;
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, argb_color const & value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 41);
    property_value->type = _cui_property_type_argb_color;
    property_value->argb_color_value = value;
}

inline void cui_property_value_get_argb_color(s_cui_property_value const * property_value, argb_color * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 52);
    assert_decomp(property_value->type == _cui_property_type_argb_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 53);
    assert_decomp(value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 54);
    *value = property_value->argb_color_value;
}

#endif // __CUI_ARGB_COLOR_PROPERTY_H__

