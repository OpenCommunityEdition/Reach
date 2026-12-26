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
    c_cui_string_id get_static_data_table_name() const;
    s_cui_static_data const * get_static_data_table() const;
    void set_static_data_table(s_cui_static_data const * table);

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

