/* ---------- headers */

#include "interfacelib\tab_widget.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

enum
{
    k_cui_component_type_tab_widget = 0x0010015E,
    k_cui_component_type_flags_tab_widget = 0x0000005E,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
    c_cui_class_component_description<c_tab_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_scroll_list_widget>::get()),
    k_cui_component_type_tab_widget,
    k_cui_component_type_flags_tab_widget,
    &cui_component_create<c_tab_widget>,
    &cui_component_clone<c_tab_widget>,
    &cui_component_destroy,
};

/* ---------- public code */

c_tab_widget::c_tab_widget(void) :
    c_scroll_list_widget(
        c_cui_class_component_description<c_tab_widget>::get(),
        c_cui_class_property_table<c_scroll_list_widget>::get_instance())
{
}

c_tab_widget::c_tab_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_scroll_list_widget(description, property_table)
{
}

c_tab_widget::c_tab_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_scroll_list_widget(description, property_table, flags)
{
}

c_tab_widget::c_tab_widget(c_tab_widget const & other) :
    c_scroll_list_widget(other)
{
}

c_tab_widget::~c_tab_widget(void)
{
}

bool c_tab_widget::is_input_next(e_event_type event_type, e_controller_component component)
{
    return event_type == _event_type_button_press && component == _controller_component_button_right_shoulder;
}

bool c_tab_widget::is_input_prev(e_event_type event_type, e_controller_component component)
{
    return event_type == _event_type_button_press && component == _controller_component_button_left_shoulder;
}
