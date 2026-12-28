#pragma once
#ifndef __SAVED_SEARCH_SAVE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__
#define __SAVED_SEARCH_SAVE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\input\controllers.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;
struct s_online_file_search_query;

class c_saved_search_save_custom_search_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    c_saved_search_save_custom_search_event_handler_component(void);
    c_saved_search_save_custom_search_event_handler_component(c_saved_search_save_custom_search_event_handler_component const & other);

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

    bool is_enabled(void) const;

    wchar_t const * get_default_text(void) const
    {
        return m_default_text.get_string();
    }

    wchar_t const * get_desired_name(void) const
    {
        return m_desired_name.get_string();
    }

    void set_desired_name(wchar_t const * desired_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    void save(c_cui_update_context * update_context, e_controller_index controller_index, s_online_file_search_query const * query);

private:
    c_file_browser_pipe_component * m_pipe_component;
    e_controller_index m_driving_controller_index;
    c_static_wchar_string<256> m_default_text;
    c_static_wchar_string<256> m_desired_name;
};

/* ---------- prototypes */

extern c_static_wchar_string<256> generate_default_save_search_name(e_controller_index controller_index, s_online_file_search_query const * query, c_cui_component const * component, c_cui_update_context * update_context);
extern void save_search_to_profile(e_controller_index controller_index, s_online_file_search_query const * query, unsigned __int64 share_id, c_static_wchar_string<256> * desired_name, c_cui_component const * component, c_cui_update_context * update_context);

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_SAVE_CUSTOM_SEARCH_EVENT_HANDLER_COMPONENT_H__


