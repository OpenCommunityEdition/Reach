#ifndef __SAVE_GAME_VARIANT_COMPONENT_H__
#define __SAVE_GAME_VARIANT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_variant.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\user_interface_internal.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_input_event;
class c_cui_update_context;
class c_event_component;

class c_save_game_variant_component :
    public c_event_handler_component
{
public:
    c_save_game_variant_component(void);
    c_save_game_variant_component(c_save_game_variant_component const & other);
    virtual ~c_save_game_variant_component(void);

    c_game_settings_pipe_component * get_game_settings_pipe_component(void) const
    {
        return m_game_settings_pipe_component;
    }

    void set_game_settings_pipe_component(c_game_settings_pipe_component * game_settings_pipe_component)
    {
        m_game_settings_pipe_component = game_settings_pipe_component;
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/save_game_variant_component.h"
        assert_tag_debug_untracked_jul_11_2011(74, out_result_event_component);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        return m_result_event_component.get_event_name() != -1 ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1) : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    void save(c_cui_update_context * update_context, c_cui_input_event const & input_event);

    typedef c_content_open_close_item_async<c_saved_game_file_save_buffer_to_content_item_async> t_open_close_task;

    c_game_settings_pipe_component * m_game_settings_pipe_component;          // 0x0054
    c_cui_dialog_reference m_dialog_reference;                                // 0x0058
    s_owned_content_item m_owned_content_item;                                // 0x0060
    s_content_item_platform_handle m_platform_handle;                         // 0x019C
    s_blffile_game_variant m_blffile_game_variant;                            // 0x02D0
    c_synchronized_int32 m_cancel;                                            // 0x55FC
    c_typed_opaque_data<t_open_close_task, 3616, 8> m_open_close_task_data;   // 0x5600
    __declspec(align(8)) c_async_task<e_async_pending_bool> m_async_task;     // 0x6428
    c_cui_in_progress_reference m_in_progress_reference;                      // 0x6438
    c_input_event_component m_result_event_component;                         // 0x6440
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVE_GAME_VARIANT_COMPONENT_H__


