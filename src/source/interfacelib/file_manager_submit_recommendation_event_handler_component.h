#pragma once
#ifndef __FILE_MANAGER_SUBMIT_RECOMMENDATION_EVENT_HANDLER_COMPONENT_H__
#define __FILE_MANAGER_SUBMIT_RECOMMENDATION_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_file_manager_listing_component;
class c_screen_pipe_component;

class c_file_manager_submit_recommendation_event_handler_component :
    public c_event_handler_component
{
public:
    c_file_manager_submit_recommendation_event_handler_component(void);
    c_file_manager_submit_recommendation_event_handler_component(c_file_manager_submit_recommendation_event_handler_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * file_manager_component);
    long get_file_index(void) const;
    void set_file_index(long file_index);
    bool is_busy(void) const;

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_file_browser_pipe_component * m_pipe_component;
    c_file_manager_listing_component * m_file_manager_component;
    long m_pending_owner_low;
    long m_pending_owner_high;
    long m_pending_share_low;
    long m_pending_share_high;
    long m_file_index;
    long m_pending_file_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_SUBMIT_RECOMMENDATION_EVENT_HANDLER_COMPONENT_H__

