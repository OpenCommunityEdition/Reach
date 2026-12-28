#pragma once
#ifndef __RESUME_CAMPAIGN_COMPONENT_H__
#define __RESUME_CAMPAIGN_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\saved_games\game_state.h"

/* ---------- constants */

/* ---------- definitions */

class c_resume_campaign_component : public c_event_handler_component
{
public:
    c_resume_campaign_component(void);
    c_resume_campaign_component(c_resume_campaign_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    s_game_state_header m_game_state_header;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RESUME_CAMPAIGN_COMPONENT_H__
