#pragma once
#ifndef __CLOSE_DIALOG_COMPONENT_H__
#define __CLOSE_DIALOG_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_dialog_pipe;
class c_screen_pipe_component;

class c_close_dialog_component :
    public c_event_handler_component
{
public:
    c_close_dialog_component(void);
    c_close_dialog_component(c_close_dialog_component const & other);

    c_screen_pipe_component * get_screen_pipe_component(void) const
    {
        return m_screen_pipe_component;
    }

    void set_screen_pipe_component(c_screen_pipe_component * screen_pipe_component)
    {
        m_screen_pipe_component = screen_pipe_component;
    }

    c_cui_string_id get_result_option_name(void) const
    {
        return c_cui_string_id(m_result_option_name);
    }

    void set_result_option_name(c_cui_string_id result_option_name)
    {
        m_result_option_name = result_option_name;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_cui_dialog_pipe * get_dialog_pipe(void) const;

    c_screen_pipe_component * m_screen_pipe_component;
    long m_result_option_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CLOSE_DIALOG_COMPONENT_H__

