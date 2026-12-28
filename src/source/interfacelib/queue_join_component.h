#pragma once
#ifndef __QUEUE_JOIN_COMPONENT_H__
#define __QUEUE_JOIN_COMPONENT_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;

class c_queue_join_component : public c_event_handler_component
{
public:
    c_queue_join_component(void);
    c_queue_join_component(c_queue_join_component const & other);

    unsigned __int64 get_xuid(void) const;
    void set_xuid(unsigned __int64 xuid);
    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    unsigned __int64 m_xuid;
    c_static_wchar_string<16> m_gamertag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __QUEUE_JOIN_COMPONENT_H__

