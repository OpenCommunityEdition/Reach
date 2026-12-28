#pragma once
#ifndef __ONE_OFF_ANIMATION_CONTAINER_WIDGET_H__
#define __ONE_OFF_ANIMATION_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;

class c_one_off_animation_container_widget :
    public c_cui_container_widget
{
public:
    c_one_off_animation_container_widget(void);
    c_one_off_animation_container_widget(c_one_off_animation_container_widget const & other);

    c_cui_string_id get_animation_name(void) const;
    void set_animation_name(c_cui_string_id animation_name);

    bool get_allow_looping(void) const;
    void set_allow_looping(bool allow_looping);

    bool get_auto_stop(void) const;
    void set_auto_stop(bool auto_stop);

    bool get_restart(void) const;
    void set_restart(bool restart);

    c_event_component * get_event(void) const
    {
        return m_event;
    }

    void set_event(c_event_component * event)
    {
        m_event = event;
    }

    c_cui_string_id get_test_event_name(void) const;
    void set_test_event_name(c_cui_string_id test_event_name);

    long get_counter(void) const
    {
        return m_counter;
    }

    void set_counter(long counter)
    {
        m_counter = counter;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    long m_animation_name;
    long m_counter;
    long m_last_counter;
    c_event_component * m_event;
    long m_test_event_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONE_OFF_ANIMATION_CONTAINER_WIDGET_H__


