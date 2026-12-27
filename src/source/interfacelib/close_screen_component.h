#pragma once
#ifndef __CLOSE_SCREEN_COMPONENT_H__
#define __CLOSE_SCREEN_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_close_screen_component : public c_event_handler_component
{
public:
    c_close_screen_component(void);
    c_close_screen_component(c_close_screen_component const & other);

    c_cui_string_id get_transition_out_animation_name(void) const;
    void set_transition_out_animation_name(c_cui_string_id transition_out_animation_name);
    bool get_close_root(void) const;
    void set_close_root(bool close_root);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    bool m_close_root;
    long m_transition_out_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CLOSE_SCREEN_COMPONENT_H__

