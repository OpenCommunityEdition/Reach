#ifndef __CHANGE_CONTENT_ITEM_DESCRIPTION_COMPONENT_H__
#define __CHANGE_CONTENT_ITEM_DESCRIPTION_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\saved_games\saved_game_file_tasks.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;

class c_change_content_item_description_component :
    public c_event_handler_component
{
public:
    c_change_content_item_description_component(void);
    c_change_content_item_description_component(c_change_content_item_description_component const & other);
    virtual ~c_change_content_item_description_component(void);

    c_content_item_full_data_component * get_content_item_full_data(void) const
    {
        return m_content_item_full_data;
    }

    void set_content_item_full_data(c_content_item_full_data_component * content_item_full_data)
    {
        m_content_item_full_data = content_item_full_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

    wchar_t const * get_display_description(void) const
    {
        return m_display_description.get_string();
    }

    void set_display_description(wchar_t const * display_description)
    {
        m_display_description.set(display_description != NULL ? display_description : L"");
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/change_content_item_description_component.h"
        assert_tag_debug_untracked_jul_11_2011(75, out_result_event_component);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        return m_result_event_component.get_event_name() != -1 ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1) : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    typedef c_content_open_close_item_async<c_saved_game_file_update_metadata_in_content_item_async> t_open_close_task;

    c_content_item_full_data_component * m_content_item_full_data;
    long m_item_index;
    c_static_wchar_string<128> m_display_description;
    c_input_event_component m_result_event_component;
    s_content_item_platform_handle m_platform_handle;
    s_content_item_metadata m_metadata;
    c_synchronized_int32 m_cancel;
    c_typed_opaque_data<t_open_close_task, 3604, 4> m_open_close_task_data;
    c_async_task<e_async_pending_bool> m_async_task;
    c_cui_in_progress_reference m_in_progress_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHANGE_CONTENT_ITEM_DESCRIPTION_COMPONENT_H__

