#ifndef __CUI_BINDING_CONTEXT_H__
#define __CUI_BINDING_CONTEXT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\cui_binding_sequence.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element, typename t_allocator> class c_cui_vector;
template<typename t_element> class c_cui_placement_allocator;
class c_cui_component;
class c_cui_update_context;
struct s_cui_component_screen_definition;
struct s_cui_property_binding;

class c_cui_binding_context
{
public:
    typedef c_cui_vector<c_cui_component *, c_cui_placement_allocator<c_cui_component *> > t_components;
    typedef c_cui_vector<s_cui_property_binding, c_cui_placement_allocator<s_cui_property_binding> > t_sequence;
    static c_cui_binding_context * create(unsigned int component_count, unsigned int binding_count);
    unsigned int get_component_capacity() const;
    t_components const * get_components() const;
    t_components * get_components();
    unsigned int get_sequence_capacity() const;
    t_sequence const * get_sequence() const;
    t_sequence * get_sequence();
    void set_parent(c_cui_binding_context * parent);
    void initialize();
    c_cui_component * find_component_by_id(s_cui_component_screen_definition const * screen_definition, long name);
    c_cui_component * find_component_by_name(long name);
    void clear_updated_components();
    void set_component_updated(long component_index, bool updated);
    void update(c_cui_update_context * update_context, c_cui_binding_context * parent);
    long get_bound_element() const;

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

inline void c_cui_binding_context::set_parent(c_cui_binding_context * parent)
{
    m_parent = parent;
}

inline unsigned int c_cui_binding_context::get_component_capacity() const
{
    return m_components.capacity();
}

inline c_cui_binding_context::t_components const * c_cui_binding_context::get_components() const
{
    return &m_components;
}

inline c_cui_binding_context::t_components * c_cui_binding_context::get_components()
{
    return &m_components;
}

inline unsigned int c_cui_binding_context::get_sequence_capacity() const
{
    return m_sequence.capacity();
}

inline c_cui_binding_context::t_sequence const * c_cui_binding_context::get_sequence() const
{
    return &m_sequence;
}

inline c_cui_binding_context::t_sequence * c_cui_binding_context::get_sequence()
{
    return &m_sequence;
}

#endif // __CUI_BINDING_CONTEXT_H__

