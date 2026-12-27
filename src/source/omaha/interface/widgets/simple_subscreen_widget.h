#pragma once
#ifndef __SIMPLE_SUBSCREEN_WIDGET_H__
#define __SIMPLE_SUBSCREEN_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\widgets\subscreen_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_simple_subscreen_widget :
    public c_subscreen_widget
{
public:
    c_simple_subscreen_widget(void);

    s_tag_reference const * get_screen_reference(void) const
    {
        return &m_screen_reference;
    }

    bool set_screen_reference(s_tag_reference const * screen_reference);

    c_cui_string_id get_transition_in_animation_name(void) const
    {
        return c_cui_string_id(m_transition_in_animation_name);
    }

    void set_transition_in_animation_name(c_cui_string_id transition_in_animation_name)
    {
        m_transition_in_animation_name = transition_in_animation_name;
    }

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    void set_screen_reference_changed(bool changed);
    bool get_screen_reference_changed(void) const;

    s_tag_reference m_screen_reference;
    long m_transition_in_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMPLE_SUBSCREEN_WIDGET_H__

