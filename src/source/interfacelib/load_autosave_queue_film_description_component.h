#pragma once
#ifndef __LOAD_AUTOSAVE_QUEUE_FILM_DESCRIPTION_COMPONENT_H__
#define __LOAD_AUTOSAVE_QUEUE_FILM_DESCRIPTION_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\film_description_component.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\autosave_queue_data_component.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\saved_film.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/load_autosave_queue_film_description_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_load_autosave_queue_film_description_component :
    public c_event_handler_component
{
public:
    c_load_autosave_queue_film_description_component(void);
    c_load_autosave_queue_film_description_component(c_load_autosave_queue_film_description_component const & other);
    virtual ~c_load_autosave_queue_film_description_component(void);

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

    c_film_description_component * get_film_description_component(void) const
    {
        return const_cast<c_film_description_component *>(&m_film_description_component);
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(74, out_result_event_component);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            && ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_autosave_queue_data_component * m_autosave_queue_data;
    long m_item_index;
    s_autosave_queue_item m_item;
    c_synchronized_int32 m_cancel;
    s_blf_saved_film m_blf_file;
    c_typed_opaque_data<c_saved_game_file_load_buffer_async, 20, 4> m_load_buffer_task;
    c_async_task<e_async_pending_bool> m_load_task;
    c_cui_in_progress_reference m_in_progress_reference;
    c_film_description_component m_film_description_component;
    c_input_event_component m_result_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __LOAD_AUTOSAVE_QUEUE_FILM_DESCRIPTION_COMPONENT_H__

