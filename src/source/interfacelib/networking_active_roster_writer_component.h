#pragma once
#ifndef __NETWORKING_ACTIVE_ROSTER_WRITER_COMPONENT_H__
#define __NETWORKING_ACTIVE_ROSTER_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_active_roster.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_networking_active_roster_writer_component :
    public c_cui_object_component
{
public:
    c_networking_active_roster_writer_component(void);
    c_networking_active_roster_writer_component(c_networking_active_roster_writer_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const
    {
        return m_controller_index;
    }
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_controller_index = controller_index;
    }
    c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count> get_roster_mode(void) const
    {
        return m_roster_mode;
    }
    void set_roster_mode(c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count> roster_mode)
    {
        m_roster_mode = roster_mode;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_active_controller_index;
    e_controller_index m_controller_index;
    e_network_active_roster_mode m_active_roster_mode;
    e_network_active_roster_mode m_roster_mode;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORKING_ACTIVE_ROSTER_WRITER_COMPONENT_H__

