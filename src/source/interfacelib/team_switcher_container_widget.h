#pragma once
#ifndef __TEAM_SWITCHER_CONTAINER_WIDGET_H__
#define __TEAM_SWITCHER_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_roster_list_data_component;
class c_active_roster_list_data_component;

class c_team_switcher_container_widget :
    public c_cui_container_widget
{
public:
    c_team_switcher_container_widget(void);
    c_team_switcher_container_widget(c_team_switcher_container_widget const & other);

    c_roster_list_data_component * get_roster_list_data(void) const;
    void set_roster_list_data(c_roster_list_data_component * roster_list_data);
    c_active_roster_list_data_component * get_active_roster_list_data(void) const;
    void set_active_roster_list_data(c_active_roster_list_data_component * active_roster_list_data);
    c_cui_widget * get_forwarding_widget(void) const;
    void set_forwarding_widget(c_cui_widget * forwarding_widget);

protected:
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);

private:
    c_roster_list_data_component * m_roster_list_data; // 0xD8
    c_active_roster_list_data_component * m_active_roster_list_data; // 0xDC
    c_cui_widget * m_forwarding_widget; // 0xE0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TEAM_SWITCHER_CONTAINER_WIDGET_H__

