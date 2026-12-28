#pragma once
#ifndef __LOADOUT_SELECT_COMPONENT_H__
#define __LOADOUT_SELECT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_loadout_select_component : public c_event_handler_component
{
public:
    c_loadout_select_component(void);
    c_loadout_select_component(c_loadout_select_component const & other);

    long get_loadout_index(void) const;
    void set_loadout_index(long loadout_index);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    long m_loadout_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOADOUT_SELECT_COMPONENT_H__

