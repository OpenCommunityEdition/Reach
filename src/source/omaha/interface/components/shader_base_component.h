#ifndef __SHADER_BASE_COMPONENT_H__
#define __SHADER_BASE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_shader_base_component :
    public c_cui_object_component
{
public:
    virtual ~c_shader_base_component(void);

protected:
    c_shader_base_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_shader_base_component ** out_shader_base_component_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/shader_base_component.h", 35);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/shader_base_component.h", 36);
    assert_decomp(out_shader_base_component_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/shader_base_component.h", 37);
    *out_shader_base_component_value = cui_dynamic_cast<c_shader_base_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_shader_base_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/shader_base_component.h", 47);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __SHADER_BASE_COMPONENT_H__

