#pragma once
#ifndef __TIMER_EVENT_COMPONENT_H__
#define __TIMER_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_timer_event_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index_enum;

    c_timer_event_component(void);
    c_timer_event_component(c_timer_event_component const & other);
    virtual ~c_timer_event_component(void);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    bool get_running(void) const;
    void set_running(bool running);
    float get_timer_seconds(void) const;
    void set_timer_seconds(float timer_seconds);
    c_input_event_component * get_timer_event(void) const;
    c_event_component * get_restart_event(void) const;
    void set_restart_event(c_event_component * restart_event);
    c_cui_string_id get_test_restart_event_name(void) const;
    void set_test_restart_event_name(c_cui_string_id test_restart_event_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    bool event_valid(c_event_component * event) const;
    bool test_event(c_event_component * event, long test_event_name) const;

private:
    c_event_component * m_restart_event; // 0x38
    long m_test_restart_event_name; // 0x3C
    c_input_event_component * m_timer_event; // 0x40
    e_controller_index m_driving_controller_index; // 0x44
    bool m_running; // 0x48
    float m_timer_seconds; // 0x4C
    unsigned long m_start_milliseconds; // 0x50
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TIMER_EVENT_COMPONENT_H__

