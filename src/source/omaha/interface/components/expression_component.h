#pragma once
#ifndef __EXPRESSION_COMPONENT_H__
#define __EXPRESSION_COMPONENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_object_component.h"

class c_expression_component : public c_cui_object_component
{
public:
    c_cui_string_id get_expression_name() const;
    s_cui_expression_definition const * get_expression_definition() const;
    void set_expression_definition(s_cui_expression_definition const * definition);

private:
    long m_expression_name;
    s_cui_expression_definition const * m_expression_definition;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXPRESSION_COMPONENT_H__

