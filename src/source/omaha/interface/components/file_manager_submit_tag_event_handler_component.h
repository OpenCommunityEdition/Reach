#pragma once
#ifndef __FILE_MANAGER_SUBMIT_TAG_EVENT_HANDLER_COMPONENT_H__
#define __FILE_MANAGER_SUBMIT_TAG_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_file_manager_submit_tag_max_length = 24,
    k_file_manager_submit_tag_min_length = 3,
};

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_file_manager_listing_component;
class c_screen_pipe_component;

class c_file_manager_submit_tag_event_handler_component :
    public c_event_handler_component
{
public:
    c_file_manager_submit_tag_event_handler_component(void);
    c_file_manager_submit_tag_event_handler_component(c_file_manager_submit_tag_event_handler_component const & other);
    virtual ~c_file_manager_submit_tag_event_handler_component(void);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);

    long get_file_index(void) const;
    void set_file_index(long file_index);

    wchar_t const * get_name(void) const;
    void set_name(wchar_t const * name);

    bool is_busy(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_file_browser_pipe_component * m_pipe_component;                         // +0x54
    c_file_manager_listing_component * m_file_manager_component;              // +0x58
    long m_file_index;                                                        // +0x5C
    e_controller_index m_controller_index;                                    // +0x60
    unsigned __int64 m_owner_xuid;                                            // +0x68
    unsigned __int64 m_share_id;                                              // +0x70
    unsigned __int64 m_server_file_id;                                        // +0x78
    c_static_wchar_string<k_file_manager_submit_tag_max_length> m_tag_name;   // +0x80
    c_cui_in_progress_reference m_in_progress_reference;                      // +0xB0
    c_verify_strings_task<1, k_file_manager_submit_tag_max_length> m_verify_strings_task; // +0xB8
    bool m_verifying_tag;                                                     // +0x11C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_SUBMIT_TAG_EVENT_HANDLER_COMPONENT_H__

