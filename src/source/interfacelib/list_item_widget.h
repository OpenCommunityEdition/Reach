#pragma once
#ifndef __LIST_ITEM_WIDGET_H__
#define __LIST_ITEM_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_list_item_widget :
    public c_cui_container_widget
{
public:
    c_list_item_widget(void);
    c_list_item_widget(c_list_item_widget const & other);
    long get_item_index(void) const;
    c_cui_string_id get_item_name(void) const;
    void set_item_name(c_cui_string_id item_name);
    bool is_selected(void) const;
    void set_selected(bool selected);

protected:
    c_list_item_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_list_item_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);

    virtual void do_initialize(c_cui_update_context * update_context);

    long m_item_name;
    long m_unused;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIST_ITEM_WIDGET_H__

