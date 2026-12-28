#pragma once
#ifndef __ROW_SELECTOR_COMPONENT_H__
#define __ROW_SELECTOR_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_row_selector_component :
    public c_cui_object_component
{
public:
    c_row_selector_component(void);
    c_row_selector_component(c_row_selector_component const & other);

    long get_row_index(void) const;
    void set_row_index(long row_index);
    c_cui_component * get_component(void) const;
    void set_component(c_cui_component * component);

protected:
    virtual long do_get_property_count(void) const;
    virtual long do_get_property_index(long property_id) const;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long property_index) const;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);

private:
    long m_row_index;
    c_cui_component * m_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ROW_SELECTOR_COMPONENT_H__

