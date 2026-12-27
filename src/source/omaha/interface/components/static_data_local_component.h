#pragma once
#ifndef __STATIC_DATA_LOCAL_COMPONENT_H__
#define __STATIC_DATA_LOCAL_COMPONENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_object_component.h"

class c_static_data_base_component : public c_cui_object_component
{
public:
    virtual ~c_static_data_base_component(void);

    virtual long do_get_property_count() const;
    virtual long do_get_property_index(long property_id) const;
    virtual bool do_get_property_description(long property_index, s_cui_property_description * description) const;
    virtual long do_get_property_element_count(long property_index) const;
    virtual bool do_get_property(long property_index, long element_index, s_cui_property_value * value) const;
    virtual bool do_set_property(long property_index, long element_index, s_cui_property_value const * value);

    c_cui_string_id get_static_data_table_name() const;
    s_cui_static_data const * get_static_data_table() const;
    void set_static_data_table(s_cui_static_data const * table);

protected:
    c_static_data_base_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_static_data_base_component(c_static_data_base_component const & other);

private:
    long m_table_name;
    s_cui_static_data const * m_table;
};

class c_static_data_local_component : public c_static_data_base_component
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_DATA_LOCAL_COMPONENT_H__

