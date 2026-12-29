#ifndef __MATCHMAKING_VISUALIZATION_DATA_COMPONENT_H__
#define __MATCHMAKING_VISUALIZATION_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_life_cycle_matchmaking_progress;

class c_matchmaking_visualization_data_component :
    public c_cui_object_component
{
public:
    enum e_matchmaking_visualization_mode
    {
        _matchmaking_visualization_mode_idle = 0,
        _matchmaking_visualization_mode_searching_stage_0 = 1,
        _matchmaking_visualization_mode_searching_stage_1 = 2,
        _matchmaking_visualization_mode_searching_stage_2 = 3,
        _matchmaking_visualization_mode_assembling_match = 4,
        k_matchmaking_visualization_mode_count = 5
    };

    enum e_search_result_mode
    {
        _search_result_mode_none = 0,
        _search_result_mode_qos_needed = 1,
        _search_result_mode_probe_completed = 2,
        _search_result_mode_full_qos_completed = 3,
        _search_result_mode_unsuitable = 4,
        _search_result_mode_joining = 5,
        _search_result_mode_assembling_previous = 6,
        _search_result_mode_assembling_inactive = 7,
        _search_result_mode_assembling_active = 8,
        k_search_result_mode_count = 9
    };

    struct s_search_result
    {
        s_search_result(void);

        c_enum<e_search_result_mode, unsigned char, _search_result_mode_none, k_search_result_mode_count> mode;
    };

    struct s_visualization_progress
    {
        s_visualization_progress(void);

        e_matchmaking_visualization_mode mode;
        long search_queries_sent;
        long gather_qos_replies_sent;
        s_static_array<s_search_result, 25> search_results;
    };

    template<long k_element_count>
    class c_delayed_element_list
    {
    public:
        c_delayed_element_list(void)
        {
            m_elements.set_memory(0);
            m_next_element_index = 0;
            m_desired_count = 0;
            m_current_count = 0;
            m_last_update_time_ms = 0;
        }

        void update(long desired_count, long wait_time_ms)
        {
            unsigned long current_time_ms = system_milliseconds();
            if (desired_count < m_desired_count)
            {
                m_desired_count = desired_count;
                m_current_count = desired_count;
            }
            else
            {
                m_desired_count = desired_count;
            }
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\matchmaking_visualization_data_component.h"
            assert_tag_debug_untracked_jul_11_2011(154, m_desired_count >= m_current_count);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
            if (m_desired_count > m_current_count && current_time_ms - m_last_update_time_ms > static_cast<unsigned long>(wait_time_ms))
            {
                m_elements[m_next_element_index]++;
                m_next_element_index = (m_next_element_index + 1) % get_element_count();
                m_current_count++;
                m_last_update_time_ms = current_time_ms;
            }
        }

        long get_element(long index) const
        {
            return m_elements[index];
        }

        long get_element_count(void) const
        {
            return s_static_array<long, k_element_count>::get_count();
        }

    private:
        s_static_array<long, k_element_count> m_elements;
        long m_next_element_index;
        long m_desired_count;
        long m_current_count;
        unsigned long m_last_update_time_ms;
    };

    c_matchmaking_visualization_data_component(void);

    c_enum<e_matchmaking_visualization_mode, unsigned char, _matchmaking_visualization_mode_idle, k_matchmaking_visualization_mode_count> get_visualization_mode(void) const;
    bool is_match_found(void) const;
    long get_search_queries_sent_count(void) const;
    long get_search_query_trigger_counter(long index) const;
    long get_gather_qos_replies_sent_count(void) const;
    long get_gather_qos_reply_trigger_counter(long index) const;
    long get_search_result_count(void) const;
    c_enum<e_search_result_mode, unsigned char, _search_result_mode_none, k_search_result_mode_count> get_search_result_mode(long index) const;
    long get_search_query_sent_wait_time_ms(void) const;
    void set_search_query_sent_wait_time_ms(long wait_time_ms);
    long get_gather_qos_reply_sent_wait_time_ms(void) const;
    void set_gather_qos_reply_sent_wait_time_ms(long wait_time_ms);

private:
    virtual void do_update(c_cui_update_context * update_context);

    void build_visualization_progress_from_matchmaking_progress(
        s_life_cycle_matchmaking_progress const * matchmaking_progress,
        s_visualization_progress * visualization_progress_out) const;
    void update_mode(s_visualization_progress const * visualization_progress);
    void update_search_query_sent(s_visualization_progress const * visualization_progress);
    void update_gather_qos_reply_sent(s_visualization_progress const * visualization_progress);
    void update_search_result(s_visualization_progress const * visualization_progress);

    c_enum<e_matchmaking_visualization_mode, unsigned char, _matchmaking_visualization_mode_idle, k_matchmaking_visualization_mode_count> m_visualization_mode;
    c_delayed_element_list<3> m_search_queries_sent;
    c_delayed_element_list<16> m_gather_qos_replies_sent;
    s_static_array<s_search_result, 25> m_search_results;
    bool m_previous_progress_valid;
    s_visualization_progress m_previous_progress;
    long m_search_query_sent_wait_time_ms;
    long m_gather_qos_reply_sent_wait_time_ms;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_VISUALIZATION_DATA_COMPONENT_H__
