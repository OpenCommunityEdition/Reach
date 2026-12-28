#pragma once
#ifndef __DIALOG_EVENT_HANDLER_COMPONENT_H__
#define __DIALOG_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_input_event.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_dialog_event_handler_component : public c_event_handler_component
{
public:
    virtual c_cui_string_id get_dialog_name(void) const;
    void set_dialog_name(c_cui_string_id dialog_name);
    c_input_event_component * get_dialog_selection_event(void) const;
    c_cui_string_id get_dialog_selection_event_name(void) const;
    c_input_event_component * get_dialog_selection_index_event(void) const;
    c_cui_string_id get_dialog_selection_index_event_name(void) const;

protected:
    c_dialog_event_handler_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_dialog_event_handler_component(long dialog_name, s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_dialog_event_handler_component(c_dialog_event_handler_component const & other);
    virtual ~c_dialog_event_handler_component(void);

    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result) = 0;

    void show_alert(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index, long alert_name);
    void show_alert(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index, long alert_name, wchar_t const * custom_message);
    void show_dialog(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index, c_cui_update_context * update_context, long dialog_name);

private:
    long m_dialog_name;
    c_cui_dialog_reference m_dialog_reference;
    c_input_event_component * m_dialog_selection_event;
    c_input_event_component * m_dialog_selection_index_event;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_dialog_event_handler_component::set_dialog_name(c_cui_string_id dialog_name)
{
    m_dialog_name = dialog_name;
}

inline c_cui_string_id c_dialog_event_handler_component::get_dialog_name(void) const
{
    return c_cui_string_id(m_dialog_name);
}

#endif // __DIALOG_EVENT_HANDLER_COMPONENT_H__

