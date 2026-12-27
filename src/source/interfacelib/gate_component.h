#pragma once
#ifndef __GATE_COMPONENT_H__
#define __GATE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_gate_component :
    public c_cui_object_component
{
public:
    c_gate_component(void);

    c_cui_component * get_component(void) const;
    void set_component(c_cui_component * component);
    bool is_open(void) const;
    void set_open(bool open);

protected:
    c_gate_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual long do_get_property_count(void) const;
    virtual long do_get_property_index(long name) const;
    virtual bool do_get_property_description(long index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long index) const;
    virtual bool do_get_property(long index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long index, long element_index, s_cui_property_value const * value);

private:
    c_cui_component * m_component;
    bool m_open;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_component * c_gate_component::get_component(void) const
{
    return m_component;
}

inline void c_gate_component::set_component(c_cui_component * component)
{
    m_component = component;
}

inline bool c_gate_component::is_open(void) const
{
    return m_open;
}

inline void c_gate_component::set_open(bool open)
{
    m_open = open;
}

#endif // __GATE_COMPONENT_H__

