#pragma once
#ifndef __SAVED_SEARCH_EDIT_TEXT_EVENT_HANDLER_COMPONENT_H__
#define __SAVED_SEARCH_EDIT_TEXT_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_saved_search_edit_text_event_handler_component :
    public c_event_handler_component
{
public:
    c_saved_search_edit_text_event_handler_component(void);
    c_saved_search_edit_text_event_handler_component(c_saved_search_edit_text_event_handler_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        return m_driving_controller_index;
    }

    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    long get_saved_search_index(void) const
    {
        return m_saved_search_index;
    }

    void set_saved_search_index(long saved_search_index)
    {
        m_saved_search_index = saved_search_index;
    }

    wchar_t const * get_name(void) const;
    bool set_name(wchar_t const * name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    void update_internal(c_cui_update_context * update_context);

private:
    e_controller_index m_driving_controller_index;
    long m_saved_search_index;
    bool m_name_dirty;
    c_static_wchar_string<24> m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_EDIT_TEXT_EVENT_HANDLER_COMPONENT_H__


