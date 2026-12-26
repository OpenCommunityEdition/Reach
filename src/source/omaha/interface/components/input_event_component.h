#ifndef __INPUT_EVENT_COMPONENT_H__
#define __INPUT_EVENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_input_event.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_input_event_controller_index;

class c_input_event_component : public c_event_component
{
public:
    c_input_event_component(void);
    c_input_event_component(c_input_event_component const & other);
    virtual ~c_input_event_component(void);

    t_input_event_controller_index get_controller_index(void) const;
    c_cui_input_event * get_input_event(void);
    void set_input_event(c_cui_input_event const * input_event);

protected:
    c_cui_input_event m_input_event; // +0x3C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_EVENT_COMPONENT_H__

