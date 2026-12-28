#pragma once
#ifndef __TAB_WIDGET_H__
#define __TAB_WIDGET_H__

/* ---------- headers */

#include "interfacelib\scroll_list_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_tab_widget :
    public c_scroll_list_widget
{
public:
    c_tab_widget(void);
    c_tab_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_tab_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_tab_widget(c_tab_widget const & other);
    virtual ~c_tab_widget(void);

    virtual bool is_input_next(e_event_type event_type, e_controller_component component);
    virtual bool is_input_prev(e_event_type event_type, e_controller_component component);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAB_WIDGET_H__

