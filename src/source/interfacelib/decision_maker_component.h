#pragma once
#ifndef __DECISION_MAKER_COMPONENT_H__
#define __DECISION_MAKER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_decision_maker_component :
    public c_cui_object_component
{
public:
    c_decision_maker_component(void);
    c_decision_maker_component(c_decision_maker_component const & other);

    c_enum<e_cui_property_type, short, -1, k_cui_property_type_count> get_property_type(void) const;
    void set_property_type(c_enum<e_cui_property_type, short, -1, k_cui_property_type_count> property_type);

    bool get_if(void) const;
    void set_if(bool value);

protected:
    virtual long do_get_property_count(void) const;
    virtual long do_get_property_index(long name) const;
    virtual bool do_get_property_description(long index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long index) const;
    virtual bool do_get_property(long index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long index, long element_index, s_cui_property_value const * value);

private:
    static long const k_dynamic_property_count;

    e_cui_property_type m_property_type;
    bool m_if;
    s_cui_property_value m_then_value;
    s_cui_property_value m_else_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DECISION_MAKER_COMPONENT_H__


