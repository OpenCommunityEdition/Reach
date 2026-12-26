#pragma once
#ifndef __CUI_OBJECT_COMPONENT_H__
#define __CUI_OBJECT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_object_property_table;

class c_cui_object_component :
    public c_cui_component
{
public:
    c_cui_object_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual ~c_cui_object_component();

protected:
    c_cui_object_component(c_cui_object_component const & other);

    virtual long do_get_property_count() const;
    virtual long do_get_property_index(long property_id) const;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long property_index) const;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);

    c_cui_object_property_table * m_property_table;
};

/* ---------- prototypes */

extern void cui_property_value_set_component_ptr(s_cui_property_value * value, c_cui_component * component);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_OBJECT_COMPONENT_H__

