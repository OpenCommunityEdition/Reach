#ifndef __CUI_BOOL_PROPERTY_H__
#define __CUI_BOOL_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

bool cui_property_value_get(s_cui_property_value const * property_value, bool * out_value);
void cui_property_value_set(s_cui_property_value * property_value, bool value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get_bool(s_cui_property_value const * property_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_bool_property.h", 47);
    assert_decomp(property_value->type == _cui_property_type_bool, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_bool_property.h", 48);
    return *reinterpret_cast<bool const *>(property_value->storage);
}

#endif // __CUI_BOOL_PROPERTY_H__

