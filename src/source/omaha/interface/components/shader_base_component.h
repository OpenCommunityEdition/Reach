#ifndef __SHADER_BASE_COMPONENT_H__
#define __SHADER_BASE_COMPONENT_H__
#pragma once

/* ---------- headers */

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

#endif // __SHADER_BASE_COMPONENT_H__

