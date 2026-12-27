#ifndef __INPUT_EVENT_COMPONENT_H__
#define __INPUT_EVENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_input_event.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_input_event_controller_index;
typedef c_enum<e_event_type, char, 0, 17, s_default_enum_string_resolver> t_event_type_enum;
typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index_enum;
typedef c_enum<e_controller_component, char, 0, 30, s_default_enum_string_resolver> t_controller_component_enum;

class c_input_event_component : public c_event_component
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);
    static bool create_or_update(c_input_event_component ** component, c_cui_input_event const * input_event);

    c_input_event_component(void);
    c_input_event_component(c_cui_input_event const & input_event);
    c_input_event_component(c_input_event_component const & other);
    virtual ~c_input_event_component(void);

    t_event_type_enum get_event_type(void) const;
    void set_event_type(t_event_type_enum event_type);
    t_input_event_controller_index get_controller_index(void) const;
    void set_controller_index(t_controller_index_enum controller_index);
    t_controller_component_enum get_controller_component(void) const;
    void set_controller_component(t_controller_component_enum controller_component);
    c_cui_input_event * get_input_event(void);
    void set_input_event(c_cui_input_event const * input_event);
    bool is_consumed(void) const;
    void set_consumed(bool consumed);

protected:
    c_cui_input_event m_input_event; // +0x3C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INPUT_EVENT_COMPONENT_H__

