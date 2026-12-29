#pragma once
#ifndef __SHADER_BASE_COMPONENT_H__
#define __SHADER_BASE_COMPONENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#include "omaha\interface\cui\cui_object_component.h"

class c_shader_base_component :
    public c_cui_object_component
{
protected:
    c_shader_base_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

#endif // __SHADER_BASE_COMPONENT_H__

