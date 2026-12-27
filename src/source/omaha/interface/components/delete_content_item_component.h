#pragma once
#ifndef __DELETE_CONTENT_ITEM_COMPONENT_H__
#define __DELETE_CONTENT_ITEM_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;

class c_delete_content_item_component :
    public c_event_handler_component
{
public:
    c_delete_content_item_component(void);
    c_delete_content_item_component(c_delete_content_item_component const & other);

    c_content_item_data_component_base * get_content_item_data(void) const;
    void set_content_item_data(c_content_item_data_component_base * content_item_data);
    long get_item_index(void) const;
    void set_item_index(long item_index);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_content_item_data_component_base * m_content_item_data;
    long m_item_index;
    s_content_enumeration_result m_enumeration_result;
    c_cui_dialog_reference m_dialog_reference;
    c_ui_content_task_pointer<c_content_delete_item_task> m_delete_task_ptr;
    c_cui_in_progress_reference m_in_progress_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DELETE_CONTENT_ITEM_COMPONENT_H__
