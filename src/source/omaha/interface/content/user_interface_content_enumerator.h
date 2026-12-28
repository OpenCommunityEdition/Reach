#ifndef __USER_INTERFACE_CONTENT_ENUMERATOR_H__
#define __USER_INTERFACE_CONTENT_ENUMERATOR_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_tasks.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_ui_content_enumerator
{
public:
    enum e_state
    {
        _state_idle = -1,
        _state_acquire_cache = 0,
        _state_enumerate = 1,
        _state_complete = 2,
    };

    c_ui_content_enumerator(void);
    ~c_ui_content_enumerator(void);

    void start(
        e_controller_index controller_index,
        c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types);
    void start(
        e_controller_index controller_index,
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types);
    void reset(void);
    bool is_busy(void) const;
    bool is_complete(void) const;

    template<typename t_callback>
    bool update(t_callback callback)
    {
        e_state previous_state = m_state;
        if (m_state == _state_acquire_cache)
        {
            if (update_acquire_cache())
            {
                assert_decomp(m_cache_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_enumerator.h", 94);
                assert_decomp(m_cache_ptr->is_ready(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_enumerator.h", 95);
                c_cui_vector<s_content_enumeration_result, c_cui_dynamic_allocator<s_content_enumeration_result> > const & results = m_cache_ptr->get_enumeration_results();
                process_results(results.begin(), results.end(), callback);
                m_cache_ptr.reset();
            }
        }
        else if (m_state == _state_enumerate)
        {
            if (update_enumerate())
            {
                assert_decomp(m_task_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_enumerator.h", 108);
                assert_decomp(m_task_ptr->is_complete_and_succeeded(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content_enumerator.h", 109);
                c_content_enumerate_items_task::s_results const * results = m_task_ptr->get_results();
                bool should_continue = process_results(reinterpret_cast<s_content_enumeration_result *>(results->results), reinterpret_cast<s_content_enumeration_result *>(results->results) + results->result_count, callback) || (m_cache_ptr && m_cache_ptr->is_busy());
                resume_enumeration(should_continue);
            }
        }
        return m_state == _state_complete && m_state != previous_state;
    }

private:
    void switch_state(e_state new_state);
    bool update_acquire_cache(void);
    bool update_enumerate(void);
    void resume_enumeration(bool should_continue);

    template<typename t_iterator, typename t_callback>
    bool process_results(t_iterator first, t_iterator last, t_callback callback) const
    {
        bool should_continue = true;
        for (t_iterator iterator = first; iterator != last; ++iterator)
        {
            if (m_types.test(iterator->mini_metadata.type) && !callback(&(*iterator)))
            {
                should_continue = false;
                break;
            }
        }
        return should_continue;
    }

    e_state m_state;
    e_controller_index m_controller_index;
    c_flags<e_content_origin, unsigned char, k_content_origin_count> m_origins;
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> m_types;
    c_ui_content_cache_ptr m_cache_ptr;
    c_ui_content_task_pointer<c_ui_content_enumerate_items_task<100> > m_task_ptr;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_CONTENT_ENUMERATOR_H__

