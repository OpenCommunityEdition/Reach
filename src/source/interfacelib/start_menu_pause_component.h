#pragma once
#ifndef __START_MENU_PAUSE_COMPONENT_H__
#define __START_MENU_PAUSE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_menu_pause_component :
    public c_cui_object_component
{
public:
    c_start_menu_pause_component(void);
    c_start_menu_pause_component(c_start_menu_pause_component const & other);
    virtual ~c_start_menu_pause_component(void);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

    void update_pause(c_cui_update_context * update_context);
    bool wants_to_pause(void);

private:
    bool m_needs_pause;
    float m_saved_film_playback_speed;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_PAUSE_COMPONENT_H__


