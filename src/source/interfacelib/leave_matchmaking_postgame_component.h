#pragma once
#ifndef __LEAVE_MATCHMAKING_POSTGAME_COMPONENT_H__
#define __LEAVE_MATCHMAKING_POSTGAME_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"

/* ---------- constants */

/* ---------- definitions */

class c_leave_matchmaking_postgame_component : public c_event_handler_component
{
public:
    c_leave_matchmaking_postgame_component(void);
    c_leave_matchmaking_postgame_component(c_leave_matchmaking_postgame_component const & other);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_cui_dialog_reference m_confirmation_dialog;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LEAVE_MATCHMAKING_POSTGAME_COMPONENT_H__

