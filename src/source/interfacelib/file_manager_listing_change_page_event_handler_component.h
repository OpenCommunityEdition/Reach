#pragma once
#ifndef __FILE_MANAGER_LISTING_CHANGE_PAGE_EVENT_HANDLER_COMPONENT_H__
#define __FILE_MANAGER_LISTING_CHANGE_PAGE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\file_manager_listing_reader_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_change_page_event_handler_component :
    public c_event_handler_component
{
public:
    c_file_manager_listing_change_page_event_handler_component(void);
    c_file_manager_listing_change_page_event_handler_component(c_file_manager_listing_change_page_event_handler_component const & other);

    bool get_moving_forward(void) const
    {
        return m_moving_forward;
    }

    void set_moving_forward(bool moving_forward)
    {
        m_moving_forward = moving_forward;
    }

    c_file_manager_listing_reader_component * get_file_manager_listing_reader(void) const
    {
        return m_file_manager_listing_reader;
    }

    void set_file_manager_listing_reader(c_file_manager_listing_reader_component * file_manager_listing_reader)
    {
        m_file_manager_listing_reader = file_manager_listing_reader;
    }

protected:
    c_file_manager_listing_change_page_event_handler_component(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);

    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    bool m_moving_forward;
    c_file_manager_listing_reader_component * m_file_manager_listing_reader;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_LISTING_CHANGE_PAGE_EVENT_HANDLER_COMPONENT_H__


