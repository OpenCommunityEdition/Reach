#pragma once
#ifndef __CANCEL_ACTIVE_TRANSFER_COMPONENT_H__
#define __CANCEL_ACTIVE_TRANSFER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\networking\online\files\online_file_transfer.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_transfer_data_component;

class c_cancel_active_transfer_component : public c_event_handler_component
{
public:
    c_cancel_active_transfer_component(void);
    c_cancel_active_transfer_component(c_cancel_active_transfer_component const & other);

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
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_active_transfer_data_component * m_data; // 0x54
    long m_item_index; // 0x58
    c_online_file_transfer m_transfer; // 0x60
    c_cui_dialog_reference m_dialog_reference; // 0x450
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CANCEL_ACTIVE_TRANSFER_COMPONENT_H__

