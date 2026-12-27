#pragma once
#ifndef __EXIT_EXPERIENCE_PIPE_WRITER_COMPONENT_H__
#define __EXIT_EXPERIENCE_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;
class c_exit_experience_pipe;
class c_exit_experience_pipe_component;

class c_exit_experience_pipe_writer_component :
    public c_screen_pipe_client_component
{
public:
    c_exit_experience_pipe_writer_component(void);
    c_exit_experience_pipe_writer_component(c_exit_experience_pipe_writer_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index);

    c_event_component * get_go_to_next_item_event(void) const
    {
        return m_go_to_next_item_event;
    }

    void set_go_to_next_item_event(c_event_component * go_to_next_item_event)
    {
        m_go_to_next_item_event = go_to_next_item_event;
    }

    c_cui_string_id get_test_go_to_next_item_event_name(void) const
    {
        return c_cui_string_id(m_test_go_to_next_item_event_name);
    }

    void set_test_go_to_next_item_event_name(c_cui_string_id event_name)
    {
        m_test_go_to_next_item_event_name = event_name;
    }

    c_event_component * get_skip_to_end_event(void) const
    {
        return m_skip_to_end_event;
    }

    void set_skip_to_end_event(c_event_component * skip_to_end_event)
    {
        m_skip_to_end_event = skip_to_end_event;
    }

    c_cui_string_id get_test_skip_to_end_event_name(void) const
    {
        return c_cui_string_id(m_test_skip_to_end_event_name);
    }

    void set_skip_to_end_event_name(c_cui_string_id event_name)
    {
        m_test_skip_to_end_event_name = event_name;
    }

protected:
    c_exit_experience_pipe_component * get_exit_experience_pipe_component(void) const;
    c_exit_experience_pipe * get_exit_experience_pipe(void) const;
    bool event_valid(c_event_component * event) const;
    bool test_event(c_event_component * event, long test_event_name) const;

private:
    virtual void do_update(c_cui_update_context * update_context);

    c_event_component * m_go_to_next_item_event;
    long m_test_go_to_next_item_event_name;
    c_event_component * m_skip_to_end_event;
    long m_test_skip_to_end_event_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXIT_EXPERIENCE_PIPE_WRITER_COMPONENT_H__


