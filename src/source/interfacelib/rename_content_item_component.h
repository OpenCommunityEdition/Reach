#pragma once
#ifndef __RENAME_CONTENT_ITEM_COMPONENT_H__
#define __RENAME_CONTENT_ITEM_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\saved_games\content\content_extensions.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_data_component_base;

class c_rename_content_item_component :
    public c_event_handler_component
{
public:
    c_rename_content_item_component(void);
    c_rename_content_item_component(c_rename_content_item_component const & other);

    c_content_item_data_component_base * get_content_item_data(void) const;
    void set_content_item_data(c_content_item_data_component_base * content_item_data);
    long get_item_index(void) const;
    void set_item_index(long item_index);
    wchar_t const * get_display_name(void) const;
    void set_display_name(wchar_t const * display_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    static long const k_default_timeout_second_count;

    c_content_item_data_component_base * m_content_item_data;
    long m_item_index;
    c_static_wchar_string<128> m_display_name;
    c_ui_content_task_pointer<c_content_rename_item_task> m_rename_task;
    c_cui_in_progress_reference m_in_progress_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENAME_CONTENT_ITEM_COMPONENT_H__

