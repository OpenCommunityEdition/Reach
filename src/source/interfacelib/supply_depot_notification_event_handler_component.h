#pragma once
#ifndef __SUPPLY_DEPOT_NOTIFICATION_EVENT_HANDLER_COMPONENT_H__
#define __SUPPLY_DEPOT_NOTIFICATION_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_supply_depot_notification_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index_enum;

    c_supply_depot_notification_event_handler_component(void);
    c_supply_depot_notification_event_handler_component(c_supply_depot_notification_event_handler_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);

private:
    long m_delay_ms; // 0x68
    unsigned long m_last_update_ms; // 0x6C
    e_controller_index m_driving_controller_index; // 0x70
    bool m_notified; // 0x74
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SUPPLY_DEPOT_NOTIFICATION_EVENT_HANDLER_COMPONENT_H__

