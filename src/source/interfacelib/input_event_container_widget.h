#pragma once
#ifndef __INPUT_EVENT_CONTAINER_WIDGET_H__
#define __INPUT_EVENT_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_input_event_container_widget :
    public c_cui_container_widget
{
public:
    c_input_event_container_widget(void);
    c_input_event_container_widget(c_input_event_container_widget const & other);
    virtual ~c_input_event_container_widget(void);

    bool is_input_event_valid(void) const;

    c_cui_string_id get_test_event_name(void) const
    {
        return c_cui_string_id(m_test_event_name);
    }

    void set_test_event_name(c_cui_string_id test_event_name)
    {
        m_test_event_name = test_event_name;
    }

    c_input_event_component * get_input_event(void) const
    {
        return m_input_event;
    }

    c_cui_component * get_component(void) const
    {
        return m_component;
    }

    void set_component(c_cui_component * component)
    {
        m_component = cui_dynamic_cast<c_cui_widget *>(component);
    }

    template<e_cui_input_event_id k_input_event_id>
    bool get_input_event_id_flag(void) const
    {
        return m_input_event_id_flags.test(k_input_event_id);
    }

    template<e_cui_input_event_id k_input_event_id>
    void set_input_event_id_flag(bool enabled)
    {
        m_input_event_id_flags.set(k_input_event_id, enabled);
    }

protected:
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual void do_update(c_cui_update_context * update_context);

private:
    void set_input_event_valid(bool valid);

    long m_test_event_name;
    c_big_flags<k_cui_input_event_id_count> m_input_event_id_flags;
    c_input_event_component * m_input_event;
    c_cui_component * m_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_EVENT_CONTAINER_WIDGET_H__

