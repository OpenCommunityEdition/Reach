#ifndef __CUI_COMPONENT_PTR_PROPERTY_H__
#define __CUI_COMPONENT_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
class c_input_event_component;
class c_screen_pipe_component;
class c_cui_widget;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_input_event_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_screen_pipe_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_screen_pipe_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_widget ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_widget * value);

/* ---------- globals */

/* ---------- public code */



inline c_cui_component * cui_property_value_get_component_ptr(s_cui_property_value const * property_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_component_ptr_property.h", 47);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_component_ptr_property.h", 48);
    return *reinterpret_cast<c_cui_component * const *>(&property_value->storage);
}

#endif // __CUI_COMPONENT_PTR_PROPERTY_H__

