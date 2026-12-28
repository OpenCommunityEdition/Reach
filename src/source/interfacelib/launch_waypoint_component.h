#pragma once
#ifndef __LAUNCH_WAYPOINT_COMPONENT_H__
#define __LAUNCH_WAYPOINT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"

/* ---------- constants */

enum e_controller_index;

/* ---------- definitions */

class c_waypoint_state_component;

struct s_waypoint_launch_data
{
    s_waypoint_launch_data(void);
    s_waypoint_launch_data(e_controller_index controller_index);

    unsigned char version;
    unsigned char controller_index;
    unsigned short flags;
    unsigned long title_id;
    unsigned long reserved;
};

class c_launch_waypoint_component :
    public c_event_handler_component
{
public:
    c_launch_waypoint_component(void);
    c_launch_waypoint_component(c_launch_waypoint_component const & other);

    c_waypoint_state_component * get_waypoint_state(void) const;
    void set_waypoint_state(c_waypoint_state_component * waypoint_state);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_waypoint_state_component * m_waypoint_state; // 0x54
    c_cui_dialog_reference m_dialog_reference; // 0x58
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LAUNCH_WAYPOINT_COMPONENT_H__

