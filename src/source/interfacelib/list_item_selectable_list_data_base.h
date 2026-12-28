#pragma once
#ifndef __LIST_ITEM_SELECTABLE_LIST_DATA_BASE_H__
#define __LIST_ITEM_SELECTABLE_LIST_DATA_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_list_item_selectable_list_data_base :
    public c_cui_object_component
{
public:
    c_list_item_selectable_list_data_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_list_item_selectable_list_data_base(c_list_item_selectable_list_data_base const & other);

    virtual long get_element_selectable(long element_index) const = 0;

    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIST_ITEM_SELECTABLE_LIST_DATA_BASE_H__

