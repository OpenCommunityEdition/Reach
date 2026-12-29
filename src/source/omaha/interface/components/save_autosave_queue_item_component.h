#ifndef __SAVE_AUTOSAVE_QUEUE_ITEM_COMPONENT_H__
#define __SAVE_AUTOSAVE_QUEUE_ITEM_COMPONENT_H__
#pragma once

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\autosave_queue_data_component.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/save_autosave_queue_item_component.h"

class c_save_autosave_queue_item_component :
    public c_event_handler_component
{
public:
    c_save_autosave_queue_item_component(void);
    c_save_autosave_queue_item_component(c_save_autosave_queue_item_component const & other);
    virtual ~c_save_autosave_queue_item_component(void);

    c_autosave_queue_data_component * get_autosave_queue_data(void) const
    {
        return m_autosave_queue_data;
    }
    void set_autosave_queue_data(c_autosave_queue_data_component * autosave_queue_data)
    {
        m_autosave_queue_data = autosave_queue_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }
    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(74, out_result_event_component);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            && ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event_component);

private:
    c_autosave_queue_data_component * m_autosave_queue_data; // 0x54
    long m_item_index; // 0x58
    unsigned char m_block_buffer[0x2000]; // 0x5C
    s_content_item_mini_metadata m_mini_metadata; // 0x2060
    c_static_wchar_string<128> m_display_name; // 0x2090
    s_autosave_queue_item m_item; // 0x2190
    c_synchronized_int32 m_cancel; // 0x255C
    __declspec(align(8)) c_typed_opaque_data<c_content_create_close_item_async<c_saved_game_file_copy_to_content_item_async>, 5320, 8> m_task; // 0x2560
    __declspec(align(8)) c_async_task<e_async_pending_bool> m_async_task; // 0x3A30
    c_cui_in_progress_reference m_in_progress_reference; // 0x3A40
    c_input_event_component m_result_event_component; // 0x3A48
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVE_AUTOSAVE_QUEUE_ITEM_COMPONENT_H__

