#pragma once
#ifndef __BUMP_ACTIVE_TRANSFER_PRIORITY_COMPONENT_H__
#define __BUMP_ACTIVE_TRANSFER_PRIORITY_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_transfer_data_component;

class c_bump_active_transfer_priority_component :
    public c_event_handler_component
{
public:
    c_bump_active_transfer_priority_component(void);
    c_bump_active_transfer_priority_component(c_bump_active_transfer_priority_component const & other);

    c_active_transfer_data_component * get_data(void) const
    {
        return m_data;
    }

    void set_data(c_active_transfer_data_component * data)
    {
        m_data = data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_active_transfer_data_component * m_data; // 0x54
    long m_item_index; // 0x58
    long m_priority; // 0x5C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BUMP_ACTIVE_TRANSFER_PRIORITY_COMPONENT_H__

