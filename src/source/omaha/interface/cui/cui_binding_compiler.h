#pragma once
#ifndef __CUI_BINDING_COMPILER_H__
#define __CUI_BINDING_COMPILER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename t_element, unsigned int k_maximum_count> class c_cui_static_vector;
class c_cui_component;
struct s_cui_property_binding;
struct s_cui_property_binding_definition;

class c_cui_binding_compiler
{
public:
    enum e_compile_error;
    c_cui_binding_compiler(c_cui_static_vector<c_cui_component *, 8192> * components, c_cui_static_vector<s_cui_property_binding, 8192> * sequence);
    bool compile(e_compile_error * error, s_cui_property_binding_definition const ** definition);

private:
    c_cui_static_vector<c_cui_component *, 8192> * m_components;
    c_cui_static_vector<s_cui_property_binding, 8192> * m_sequence;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_COMPILER_H__

