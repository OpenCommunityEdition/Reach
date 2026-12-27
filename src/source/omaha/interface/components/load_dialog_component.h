#pragma once
#ifndef __LOAD_DIALOG_COMPONENT_H__
#define __LOAD_DIALOG_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;
class c_input_event_component;

class c_load_dialog_component :
    public c_event_handler_component
{
public:
    c_load_dialog_component(void);
    virtual ~c_load_dialog_component(void);
    c_load_dialog_component(c_load_dialog_component const & other);

    s_tag_reference const * get_screen_reference(void) const
    {
        return &m_screen_reference;
    }
    bool set_screen_reference(s_tag_reference const * screen_reference);

    c_cui_string_id get_transition_in_animation_name(void) const
    {
        return c_cui_string_id(m_transition_in_animation_name);
    }
    void set_transition_in_animation_name(c_cui_string_id animation_name)
    {
        m_transition_in_animation_name = animation_name;
    }

    c_cui_string_id get_dialog_name(void) const
    {
        return c_cui_string_id(m_dialog_name);
    }
    void set_dialog_name(c_cui_string_id dialog_name)
    {
        m_dialog_name = dialog_name;
    }

    c_event_component * get_result_event(void) const
    {
        return reinterpret_cast<c_event_component *>(m_result_event);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    void destroy_result_event(void);

    s_tag_reference m_screen_reference;
    long m_transition_in_animation_name;
    long m_dialog_name;
    c_cui_dialog_reference m_dialog_reference;
    c_input_event_component * m_result_event;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOAD_DIALOG_COMPONENT_H__

