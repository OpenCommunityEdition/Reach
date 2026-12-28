#pragma once
#ifndef __MIXED_GRID_LIST_DATA_BASE_H__
#define __MIXED_GRID_LIST_DATA_BASE_H__

/* ---------- headers */

#include "interfacelib\list_item_selectable_list_data_base.h"

/* ---------- constants */

/* ---------- definitions */

class c_mixed_grid_list_data_base :
    public c_list_item_selectable_list_data_base
{
public:
    c_mixed_grid_list_data_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_mixed_grid_list_data_base(c_mixed_grid_list_data_base const & other);

    virtual long get_element_width_units(long element_index) const = 0;

    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MIXED_GRID_LIST_DATA_BASE_H__
