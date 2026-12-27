#pragma once
#ifndef __CAMPAIGN_SKULL_TOGGLE_EVENT_HANDLER_COMPONENT_H__
#define __CAMPAIGN_SKULL_TOGGLE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_campaign_skull_toggle_event_handler_component :
    public c_event_handler_component
{
public:
    c_campaign_skull_toggle_event_handler_component(void);
    c_campaign_skull_toggle_event_handler_component(c_campaign_skull_toggle_event_handler_component const & other);

    c_enum<e_game_skulls, char, NONE, k_game_skulls_count> get_skull_type(void) const
    {
        return m_skull_type;
    }

    void set_skull_type(c_enum<e_game_skulls, char, NONE, k_game_skulls_count> skull_type)
    {
        m_skull_type = skull_type;
    }

protected:
    c_campaign_skull_toggle_event_handler_component(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);

    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_enum<e_game_skulls, char, NONE, k_game_skulls_count> m_skull_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMPAIGN_SKULL_TOGGLE_EVENT_HANDLER_COMPONENT_H__

