#pragma once
#ifndef __ANIMATION_STATE_CONTAINER_WIDGET_H__
#define __ANIMATION_STATE_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_animation_state_container_widget :
    public c_cui_container_widget
{
public:
    c_animation_state_container_widget(void);
    c_animation_state_container_widget(c_animation_state_container_widget const & other);

    c_cui_string_id get_animation_name(void) const;
    void set_animation_name(c_cui_string_id animation_name);
    bool get_allow_looping(void) const;
    void set_allow_looping(bool allow_looping);
    bool get_finish_on_stop(void) const;
    void set_finish_on_stop(bool finish_on_stop);
    bool get_auto_stop(void) const;
    void set_auto_stop(bool auto_stop);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    long m_active_animation_name;
    long m_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_STATE_CONTAINER_WIDGET_H__

