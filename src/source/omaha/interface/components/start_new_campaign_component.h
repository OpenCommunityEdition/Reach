#pragma once
#ifndef __START_NEW_CAMPAIGN_COMPONENT_H__
#define __START_NEW_CAMPAIGN_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_new_campaign_component : public c_event_handler_component
{
public:
    typedef c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> t_campaign_difficulty;

    c_start_new_campaign_component(void);
    c_start_new_campaign_component(c_start_new_campaign_component const & other);

    t_campaign_difficulty get_campaign_difficulty(void) const;
    void set_campaign_difficulty(t_campaign_difficulty difficulty);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    e_campaign_difficulty_level m_campaign_difficulty;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_NEW_CAMPAIGN_COMPONENT_H__

