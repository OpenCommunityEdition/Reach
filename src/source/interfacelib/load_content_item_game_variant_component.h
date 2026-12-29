#pragma once
#ifndef __LOAD_CONTENT_ITEM_GAME_VARIANT_COMPONENT_H__
#define __LOAD_CONTENT_ITEM_GAME_VARIANT_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\game_variant_component.h"
#include "omaha\game\game_variant.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\megalo_game_variant_tasks.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content_task.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/load_content_item_game_variant_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_load_content_item_game_variant_component :
    public c_event_handler_component
{
public:
    enum e_state
    {
        _state_none = -1,
        _state_mglo_file = 0,
        _state_content_item = 1,
        k_state_count = 2,
    };

    struct s_mglo_file_state
    {
        s_mglo_file_state(void);

        s_file_reference file_reference;
        c_synchronized_int32 cancel;
        __declspec(align(8)) c_typed_opaque_data<c_load_game_variant_from_mglo_async, 149880, 8> task;
        __declspec(align(8)) c_async_task<e_async_pending_bool> async_task;
    };

    struct s_content_item_state
    {
        s_content_item_state(void);

        s_content_enumeration_result enumeration_result;
        c_synchronized_int32 cancel;
        s_blffile_game_variant blf_file;
        c_typed_opaque_data<c_content_open_close_item_async<c_saved_game_file_load_buffer_from_content_item_async>, 3612, 4> task;
        c_async_task<e_async_pending_bool> async_task;
    };

    c_load_content_item_game_variant_component(void);
    c_load_content_item_game_variant_component(c_load_content_item_game_variant_component const & other);
    virtual ~c_load_content_item_game_variant_component(void);

    c_content_item_data_component_base * get_content_item_data(void) const
    {
        return m_content_item_data;
    }

    void set_content_item_data(c_content_item_data_component_base * content_item_data)
    {
        m_content_item_data = content_item_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

    c_game_variant_component * get_game_variant_component(void) const
    {
        return const_cast<c_game_variant_component *>(&m_game_variant_component);
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(114, out_result_event_component);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            && ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_content_item_data_component_base * m_content_item_data;
    long m_item_index;
    e_state m_state;
    union
    {
        __declspec(align(8)) c_opaque_data<s_mglo_file_state, 150184, 8> m_mglo_file_state;
        __declspec(align(8)) c_opaque_data<s_content_item_state, 25288, 8> m_content_item_state;
    };
    c_cui_in_progress_reference m_in_progress_reference;
    c_game_variant_component m_game_variant_component;
    c_input_event_component m_result_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __LOAD_CONTENT_ITEM_GAME_VARIANT_COMPONENT_H__

