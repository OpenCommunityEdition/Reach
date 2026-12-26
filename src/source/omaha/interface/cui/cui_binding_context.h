#ifndef __CUI_BINDING_CONTEXT_H__
#define __CUI_BINDING_CONTEXT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;

class c_cui_binding_context
{
public:
    c_cui_component * find_component_by_name(long name);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_CONTEXT_H__

