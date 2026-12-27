#pragma once
#ifndef __ROW_SUBDATA_COMPONENT_H__
#define __ROW_SUBDATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */



class c_row_subdata_component : public c_cui_object_component
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * component);
    static void destroy(c_cui_component * component);

    c_row_subdata_component(void);

    bool get_component(long element_index, s_cui_property_value * out_value) const;
    c_cui_component * get_component(void) const;
    bool set_component(long element_index, s_cui_property_value const * value);
    void set_component(c_cui_component * component);

    bool get_property_name(long element_index, s_cui_property_value * out_value) const;
    long get_property_name(void) const;
    bool set_property_name(long element_index, s_cui_property_value const * value);
    void set_property_name(long property_name);

protected:
    c_row_subdata_component(c_row_subdata_component const & other);

    virtual long do_get_property_count(void) const;
    virtual long do_get_property_index(long name) const;
    virtual bool do_get_property_description(long index, s_cui_property_description * out_description) const;
    virtual long do_get_property_element_count(long index) const;
    virtual bool do_get_property(long index, long element_index, s_cui_property_value * out_value) const;
    virtual bool do_set_property(long index, long element_index, s_cui_property_value const * value);

private:
    c_cui_component * get_row_subdata(void) const;

    c_cui_component * m_component;
    long m_property_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ROW_SUBDATA_COMPONENT_H__

