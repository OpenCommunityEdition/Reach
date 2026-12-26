#ifndef __CUI_BINDING_CONTEXT_H__
#define __CUI_BINDING_CONTEXT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename t_element, typename t_allocator> class c_cui_vector;
template<typename t_element> class c_cui_placement_allocator;
class c_cui_component;
struct s_cui_property_binding;

class c_cui_binding_context
{
public:
    typedef c_cui_vector<c_cui_component *, c_cui_placement_allocator<c_cui_component *> > t_components;
    typedef c_cui_vector<s_cui_property_binding, c_cui_placement_allocator<s_cui_property_binding> > t_sequence;
    static c_cui_binding_context * create(unsigned int component_count, unsigned int binding_count);
    t_components * get_components();
    t_sequence * get_sequence();
    void set_parent(c_cui_binding_context * parent);
    void initialize();
    c_cui_component * find_component_by_name(long name);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_CONTEXT_H__

