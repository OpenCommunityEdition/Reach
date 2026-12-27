#pragma once
#ifndef __SPINNER_ITEM_WIDGET_H__
#define __SPINNER_ITEM_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_spinner_item_widget :
    public c_cui_container_widget
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * other);
    static void destroy(c_cui_component * component);

    c_spinner_item_widget(void);

    bool get_item_name(long element_index, s_cui_property_value * out_value) const;
    long get_item_name(void) const;
    bool set_item_name(long element_index, s_cui_property_value const * value);
    void set_item_name(long item_name);

protected:
    c_spinner_item_widget(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);
    c_spinner_item_widget(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table,
        unsigned long flags);
    c_spinner_item_widget(c_spinner_item_widget const & other);

private:
    long m_item_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SPINNER_ITEM_WIDGET_H__

