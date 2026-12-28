#pragma once
#ifndef __GAME_SETTINGS_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__
#define __GAME_SETTINGS_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_screen_pipe_component;

class c_game_settings_screen_change_event_handler_component :
    public c_event_handler_component
{
public:
    c_game_settings_screen_change_event_handler_component(void);
    c_game_settings_screen_change_event_handler_component(c_game_settings_screen_change_event_handler_component const & other);

    bool get_moving_forward(void) const;
    void set_moving_forward(bool moving_forward);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

protected:
    c_game_settings_screen_change_event_handler_component(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    bool m_moving_forward;
    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__

