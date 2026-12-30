#pragma once
#ifndef __SAVED_SEARCH_SAVE_BOOKMARK_EVENT_HANDLER_COMPONENT_H__
#define __SAVED_SEARCH_SAVE_BOOKMARK_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\input\controllers.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_saved_search_save_bookmark_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    c_saved_search_save_bookmark_event_handler_component(void);
    c_saved_search_save_bookmark_event_handler_component(c_saved_search_save_bookmark_event_handler_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        return m_driving_controller_index;
    }

    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    unsigned __int64 get_share_id(void) const
    {
        return m_share_id;
    }

    void set_share_id(unsigned __int64 share_id)
    {
        m_share_id = share_id;
    }

    wchar_t const * get_share_gamertag_string(void) const
    {
        return m_share_gamertag_string.get_string();
    }

    void set_share_gamertag_string(wchar_t const * gamertag);

    bool saving_enabled(void) const;

    wchar_t const * get_desired_name(void) const
    {
        return m_desired_name.get_string();
    }

    void set_desired_name(wchar_t const * desired_name);

protected:
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    void save(c_cui_update_context * update_context, e_controller_index controller_index, unsigned __int64 share_id, wchar_t const * gamertag);

private:
    c_file_browser_pipe_component * m_pipe_component;
    e_controller_index m_driving_controller_index;
    unsigned __int64 m_share_id;
    c_static_wchar_string<16> m_share_gamertag_string;
    bool m_has_share_gamertag;
    c_static_wchar_string<256> m_desired_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_SAVE_BOOKMARK_EVENT_HANDLER_COMPONENT_H__

