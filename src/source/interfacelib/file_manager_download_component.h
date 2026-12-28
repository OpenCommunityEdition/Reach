#pragma once
#ifndef __FILE_MANAGER_DOWNLOAD_COMPONENT_H__
#define __FILE_MANAGER_DOWNLOAD_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_component;

class c_file_manager_download_component : public c_event_handler_component
{
public:
    c_file_manager_download_component(void);
    c_file_manager_download_component(c_file_manager_download_component const & other);

    c_file_manager_listing_component * get_file_manager_listing(void) const
    {
        return m_file_manager_listing;
    }

    void set_file_manager_listing(c_file_manager_listing_component * file_manager_listing)
    {
        m_file_manager_listing = file_manager_listing;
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
    c_file_manager_listing_component * m_file_manager_listing;
    long m_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_DOWNLOAD_COMPONENT_H__

