#pragma once
#ifndef __SAVE_GAME_VARIANT_AS_COMPONENT_H__
#define __SAVE_GAME_VARIANT_AS_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_variant.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/save_game_variant_as_component.h"

class c_save_game_variant_as_component :
    public c_event_handler_component
{
public:
    c_save_game_variant_as_component(void);
    c_save_game_variant_as_component(c_save_game_variant_as_component const & other);
    virtual ~c_save_game_variant_as_component(void);

    c_game_settings_pipe_component * get_game_settings_pipe_component(void) const;
    void set_game_settings_pipe_component(c_game_settings_pipe_component * game_settings_pipe_component);

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(76, out_result_event_component);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            && ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
    }

    wchar_t const * get_display_name(void) const;
    void set_display_name(wchar_t const * display_name);
    wchar_t const * get_display_description(void) const;
    void set_display_description(wchar_t const * display_description);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_game_settings_pipe_component * m_game_settings_pipe_component; // 0x54
    c_static_wchar_string<128> m_display_name; // 0x58
    c_static_wchar_string<128> m_display_description; // 0x158
    s_content_item_mini_metadata m_mini_metadata; // 0x258
    s_blffile_game_variant m_blf_file; // 0x288
    c_synchronized_int32 m_cancel; // 0x55B4
    __declspec(align(8)) c_typed_opaque_data<c_content_create_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>, 5320, 8> m_task; // 0x55B8
    __declspec(align(8)) c_async_task<e_async_pending_bool> m_async_task; // 0x6A88
    c_cui_in_progress_reference m_in_progress_reference; // 0x6A98
    c_input_event_component m_result_event_component; // 0x6AA0
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVE_GAME_VARIANT_AS_COMPONENT_H__

