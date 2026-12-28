#pragma once
#ifndef __SAVED_SEARCH_DELETE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__
#define __SAVED_SEARCH_DELETE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_saved_search_delete_custom_search_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    c_saved_search_delete_custom_search_event_handler_component(void);
    c_saved_search_delete_custom_search_event_handler_component(c_saved_search_delete_custom_search_event_handler_component const & other);

    long get_saved_search_index(void) const
    {
        return m_saved_search_index;
    }

    void set_saved_search_index(long saved_search_index)
    {
        m_saved_search_index = saved_search_index;
    }

    bool is_enabled(void) const;

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);

private:
    long m_saved_search_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_DELETE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__


