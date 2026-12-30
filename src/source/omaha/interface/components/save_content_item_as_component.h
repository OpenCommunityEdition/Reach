#ifndef __SAVE_CONTENT_ITEM_AS_COMPONENT_H__
#define __SAVE_CONTENT_ITEM_AS_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\cui\cui_memory.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/save_content_item_as_component.h"

class c_content_item_full_data_component;

class c_save_content_item_as_component : public c_event_handler_component
{
public:
    class c_save_as_async
    {
    public:
        static long const k_async_priority = 6;
        static long const k_async_category = 4;

        c_save_as_async(unsigned char * buffer, unsigned int size, s_content_item_metadata const * metadata);
        c_save_as_async * initialize(s_content_item_mini_metadata const & first_mini_metadata,
            s_opened_content_item const & first_item, s_content_item_mini_metadata const & second_mini_metadata,
            s_opened_content_item const & second_item);
        e_async_pending_bool update(c_synchronized_int32 * cancel);

    private:
        enum e_state { _state_copy, _state_update_metadata };
        void switch_state(e_state state) { m_state = state; }
        e_async_pending_bool update_copy(c_synchronized_int32 * cancel);
        e_async_pending_bool update_update_metadata(c_synchronized_int32 * cancel);

        e_state m_state;
        c_saved_game_file_copy_async m_copy;
        s_content_item_metadata const * m_metadata;
        c_saved_game_file_update_metadata_async m_update_metadata;
        s_file_reference m_source;
        s_file_reference m_target;
    };

    c_save_content_item_as_component(void);
    c_save_content_item_as_component(c_save_content_item_as_component const & other);
    virtual ~c_save_content_item_as_component(void);

    c_content_item_full_data_component * get_content_item_full_data(void) const { return m_content_item_full_data; }
    void set_content_item_full_data(c_content_item_full_data_component * data) { m_content_item_full_data = data; }
    long get_item_index(void) const { return m_item_index; }
    void set_item_index(long index) { m_item_index = index; }
    wchar_t const * get_display_name(void) const { return m_display_name; }
    void set_display_name(wchar_t const * name) { m_display_name.set(name ? name : L""); }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(131, out_result_event_component);
        return m_result_event_component.get_event_name() != -1 ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1) : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    typedef c_content_open_create_close_items_async<c_save_as_async> t_save_task;
    static unsigned int const k_copy_buffer_size = 8192;

    c_content_item_full_data_component * m_content_item_full_data;
    long m_item_index;
    c_static_wchar_string<128> m_display_name;
    c_input_event_component m_result_event_component;
    unsigned char m_copy_buffer[k_copy_buffer_size];
    s_content_item_metadata m_metadata;
    c_cui_unique_ptr<t_save_task> m_save_task;
    s_content_enumeration_result m_item;
    c_synchronized_int32 m_cancel;
    c_async_task<e_async_pending_bool> m_async_task;
    c_cui_in_progress_reference m_in_progress_reference;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SAVE_CONTENT_ITEM_AS_COMPONENT_H__

