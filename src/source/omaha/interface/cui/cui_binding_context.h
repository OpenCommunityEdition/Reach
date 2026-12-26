#ifndef __CUI_BINDING_CONTEXT_H__
#define __CUI_BINDING_CONTEXT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_vector.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element, typename t_allocator> class c_cui_vector;
template<typename t_element> class c_cui_placement_allocator;
class c_cui_component;
class c_cui_update_context;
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
    void clear_updated_components();
    void set_component_updated(long component_index, bool updated);
    void update(c_cui_update_context * update_context, c_cui_binding_context * parent);

private:
    c_cui_binding_context * m_parent;
    t_components m_components;
    t_sequence m_sequence;
    unsigned long * m_updated_components;
    long m_bound_element;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_CONTEXT_H__

