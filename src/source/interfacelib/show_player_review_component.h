#pragma once
#ifndef __SHOW_PLAYER_REVIEW_COMPONENT_H__
#define __SHOW_PLAYER_REVIEW_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_show_player_review_component : public c_event_handler_component
{
public:
    c_show_player_review_component(void);
    c_show_player_review_component(c_show_player_review_component const & other);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    s_player_configuration m_player_configuration;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SHOW_PLAYER_REVIEW_COMPONENT_H__

