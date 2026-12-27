#pragma once
#ifndef __EVENT_GATE_COMPONENT_H__
#define __EVENT_GATE_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\gate_component.h"
#include "omaha\interface\components\event_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_gate_component :
    public c_gate_component
{
public:
    c_event_gate_component(void);

    c_event_component * get_event(void) const;
    void set_event(c_event_component * event);
    c_cui_string_id get_test_event_name(void) const;
    void set_test_event_name(c_cui_string_id test_event_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    bool test_event(void) const;

private:
    c_event_component * m_event;
    long m_test_event_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_event_component * c_event_gate_component::get_event(void) const
{
    return m_event;
}

inline void c_event_gate_component::set_event(c_event_component * event)
{
    m_event = event;
}

inline c_cui_string_id c_event_gate_component::get_test_event_name(void) const
{
    return m_test_event_name;
}

inline void c_event_gate_component::set_test_event_name(c_cui_string_id test_event_name)
{
    m_test_event_name = test_event_name;
}

#endif // __EVENT_GATE_COMPONENT_H__

