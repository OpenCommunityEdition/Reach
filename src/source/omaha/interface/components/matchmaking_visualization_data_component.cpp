/* ---------- headers */

#include "omaha\interface\components\matchmaking_visualization_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<c_matchmaking_visualization_data_component::e_matchmaking_visualization_mode, unsigned char, c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_idle, c_matchmaking_visualization_data_component::k_matchmaking_visualization_mode_count> t_visualization_mode_enum;
typedef c_enum<c_matchmaking_visualization_data_component::e_search_result_mode, unsigned char, c_matchmaking_visualization_data_component::_search_result_mode_none, c_matchmaking_visualization_data_component::k_search_result_mode_count> t_search_result_mode_enum;

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_matchmaking_visualization_mode_name_enum_entries[] =
{
    { c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_idle, 0x000800A1 },
    { c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_searching_stage_0, 0x000800A2 },
    { c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_searching_stage_1, 0x000800A3 },
    { c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_searching_stage_2, 0x000800A4 },
    { c_matchmaking_visualization_data_component::_matchmaking_visualization_mode_assembling_match, 0x000800A5 }
};

static c_cui_long_property_enum_table g_matchmaking_visualization_mode_name_enum_table(
    g_matchmaking_visualization_mode_name_enum_entries,
    NUMBEROF(g_matchmaking_visualization_mode_name_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_matchmaking_search_result_mode_name_enum_entries[] =
{
    { c_matchmaking_visualization_data_component::_search_result_mode_none, 0x000800A6 },
    { c_matchmaking_visualization_data_component::_search_result_mode_qos_needed, 0x000800A7 },
    { c_matchmaking_visualization_data_component::_search_result_mode_probe_completed, 0x000800A8 },
    { c_matchmaking_visualization_data_component::_search_result_mode_full_qos_completed, 0x000800A9 },
    { c_matchmaking_visualization_data_component::_search_result_mode_unsuitable, 0x000800AA },
    { c_matchmaking_visualization_data_component::_search_result_mode_joining, 0x000800AB },
    { c_matchmaking_visualization_data_component::_search_result_mode_assembling_previous, 0x000800AC },
    { c_matchmaking_visualization_data_component::_search_result_mode_assembling_inactive, 0x000800AD },
    { c_matchmaking_visualization_data_component::_search_result_mode_assembling_active, 0x000800AE }
};

static c_cui_long_property_enum_table g_matchmaking_search_result_mode_name_enum_table(
    g_matchmaking_search_result_mode_name_enum_entries,
    NUMBEROF(g_matchmaking_search_result_mode_name_enum_entries));

static s_cui_object_property_table_entry g_matchmaking_visualization_data_component_properties[] =
{
    {
        { 0x000E041C, _cui_property_type_long, 2, &g_matchmaking_visualization_mode_name_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_visualization_data_component, t_visualization_mode_enum, &c_matchmaking_visualization_data_component::get_visualization_mode>,
        0
    },
    {
        { 0x000E041D, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_visualization_data_component, &c_matchmaking_visualization_data_component::get_search_queries_sent_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::get_search_queries_sent_count, &c_matchmaking_visualization_data_component::get_search_query_trigger_counter>,
        0
    },
    {
        { 0x000E041A, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_matchmaking_visualization_data_component, &c_matchmaking_visualization_data_component::get_gather_qos_replies_sent_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::get_gather_qos_replies_sent_count, &c_matchmaking_visualization_data_component::get_gather_qos_reply_trigger_counter>,
        0
    },
    {
        { 0x000E041F, _cui_property_type_long, 2, &g_matchmaking_search_result_mode_name_enum_table },
        cui_object_component_get_property_element_count<c_matchmaking_visualization_data_component, &c_matchmaking_visualization_data_component::get_search_result_count>,
        cui_get_array_property_element_by_return_value<c_matchmaking_visualization_data_component, t_search_result_mode_enum, &c_matchmaking_visualization_data_component::get_search_result_count, &c_matchmaking_visualization_data_component::get_search_result_mode>,
        0
    },
    {
        { 0x000E041B, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_visualization_data_component, bool, &c_matchmaking_visualization_data_component::is_match_found>,
        0
    },
    {
        { 0x000E041E, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::get_search_query_sent_wait_time_ms>,
        cui_set_scalar_property_by_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::set_search_query_sent_wait_time_ms>
    },
    {
        { 0x000E0419, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::get_gather_qos_reply_sent_wait_time_ms>,
        cui_set_scalar_property_by_value<c_matchmaking_visualization_data_component, long, &c_matchmaking_visualization_data_component::set_gather_qos_reply_sent_wait_time_ms>
    }
};

s_cui_component_description const c_cui_class_component_description<c_matchmaking_visualization_data_component>::g_instance =
{
    0,
    0x001000BC,
    9,
    &cui_component_create<c_matchmaking_visualization_data_component>,
    &cui_component_clone<c_matchmaking_visualization_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_matchmaking_visualization_data_component>::g_instance(
    g_matchmaking_visualization_data_component_properties,
    NUMBEROF(g_matchmaking_visualization_data_component_properties));

/* ---------- public code */

c_matchmaking_visualization_data_component::s_search_result::s_search_result(void)
{
}

c_matchmaking_visualization_data_component::s_visualization_progress::s_visualization_progress(void)
{
}

c_matchmaking_visualization_data_component::c_matchmaking_visualization_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_matchmaking_visualization_data_component>::get(),
        c_cui_class_property_table<c_matchmaking_visualization_data_component>::get_instance()),
    m_visualization_mode(),
    m_search_queries_sent(),
    m_gather_qos_replies_sent()
{
    memset(&m_previous_progress, 0, sizeof(m_previous_progress));
    m_previous_progress_valid = false;
    m_search_query_sent_wait_time_ms = 0;
    m_gather_qos_reply_sent_wait_time_ms = 0;
}

t_visualization_mode_enum c_matchmaking_visualization_data_component::get_visualization_mode(void) const
{
    return m_visualization_mode;
}

bool c_matchmaking_visualization_data_component::is_match_found(void) const
{
    return get_visualization_mode() == _matchmaking_visualization_mode_assembling_match;
}

long c_matchmaking_visualization_data_component::get_search_queries_sent_count(void) const
{
    return m_search_queries_sent.get_element_count();
}

long c_matchmaking_visualization_data_component::get_search_query_trigger_counter(long index) const
{
    return m_search_queries_sent.get_element(index);
}

long c_matchmaking_visualization_data_component::get_gather_qos_replies_sent_count(void) const
{
    return m_gather_qos_replies_sent.get_element_count();
}

long c_matchmaking_visualization_data_component::get_gather_qos_reply_trigger_counter(long index) const
{
    return m_gather_qos_replies_sent.get_element(index);
}

long c_matchmaking_visualization_data_component::get_search_result_count(void) const
{
    return s_static_array<s_search_result, 25>::get_count();
}

t_search_result_mode_enum c_matchmaking_visualization_data_component::get_search_result_mode(long index) const
{
    return m_search_results[index].mode;
}

long c_matchmaking_visualization_data_component::get_search_query_sent_wait_time_ms(void) const
{
    return m_search_query_sent_wait_time_ms;
}

void c_matchmaking_visualization_data_component::set_search_query_sent_wait_time_ms(long wait_time_ms)
{
    m_search_query_sent_wait_time_ms = wait_time_ms;
}

long c_matchmaking_visualization_data_component::get_gather_qos_reply_sent_wait_time_ms(void) const
{
    return m_gather_qos_reply_sent_wait_time_ms;
}

void c_matchmaking_visualization_data_component::set_gather_qos_reply_sent_wait_time_ms(long wait_time_ms)
{
    m_gather_qos_reply_sent_wait_time_ms = wait_time_ms;
}

/* ---------- private code */

void c_matchmaking_visualization_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        s_visualization_progress new_progress;
        s_life_cycle_matchmaking_progress matchmaking_progress;
        user_interface_matchmaking_get_matchmaking_progress(&matchmaking_progress);
        build_visualization_progress_from_matchmaking_progress(&matchmaking_progress, &new_progress);
        update_mode(&new_progress);
        update_search_query_sent(&new_progress);
        update_gather_qos_reply_sent(&new_progress);
        update_search_result(&new_progress);
        m_previous_progress = new_progress;
        m_previous_progress_valid = true;
    }
}

void c_matchmaking_visualization_data_component::build_visualization_progress_from_matchmaking_progress(
    s_life_cycle_matchmaking_progress const * matchmaking_progress,
    s_visualization_progress * visualization_progress_out) const
{
    memset(visualization_progress_out, 0, sizeof(*visualization_progress_out));

    if (matchmaking_progress->progress_type == _life_cycle_matchmaking_progress_searching_for_match)
    {
        s_replicated_life_cycle_matchmaking_progress_searching_for_match const * searching =
            reinterpret_cast<s_replicated_life_cycle_matchmaking_progress_searching_for_match const *>(&matchmaking_progress->searching.search_stage);
        switch (searching->query_stage)
        {
            case _matchmaking_search_query_state_none:
                visualization_progress_out->mode = _matchmaking_visualization_mode_searching_stage_0;
                break;

            case _matchmaking_search_query_state_1:
                visualization_progress_out->mode = _matchmaking_visualization_mode_searching_stage_1;
                break;

            case _matchmaking_search_query_state_2:
                visualization_progress_out->mode = _matchmaking_visualization_mode_searching_stage_2;
                break;
        }

        visualization_progress_out->search_queries_sent = searching->search_queries_submitted;
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\matchmaking_visualization_data_component.cpp"
        assert_tag_debug_untracked_jul_11_2011(368, visualization_progress_out->search_queries_sent >= 0);
        visualization_progress_out->gather_qos_replies_sent = searching->qos_listener_data_replies_sent;
        assert_tag_debug_untracked_jul_11_2011(371, visualization_progress_out->gather_qos_replies_sent >= 0);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

        for (long index = 0; index < s_static_array<s_search_result, 25>::get_count(); index++)
        {
            t_search_result_mode_enum result_mode(_search_result_mode_none);
            switch (searching->query_results[index].state)
            {
                case _replicated_life_cycle_matchmaking_query_result_state_none:
                    result_mode = _search_result_mode_none;
                    break;

                case _replicated_life_cycle_matchmaking_query_result_state_qos_needed:
                    result_mode = _search_result_mode_qos_needed;
                    break;

                case _replicated_life_cycle_matchmaking_query_result_state_probe_completed:
                    result_mode = _search_result_mode_probe_completed;
                    break;

                case _replicated_life_cycle_matchmaking_query_result_state_full_qos_completed:
                    result_mode = _search_result_mode_full_qos_completed;
                    break;

                case _replicated_life_cycle_matchmaking_query_result_state_joining:
                    result_mode = _search_result_mode_joining;
                    break;

                case _replicated_life_cycle_matchmaking_query_result_state_unsuitable:
                    result_mode = _search_result_mode_unsuitable;
                    break;
            }
            visualization_progress_out->search_results[index].mode = result_mode;
        }
    }
    else if (matchmaking_progress->progress_type == _life_cycle_matchmaking_progress_assembling_match)
    {
        bool found_active = false;
        s_replicated_life_cycle_matchmaking_progress_assembling_match const * assembling = &matchmaking_progress->assembling.assembling_match;
        visualization_progress_out->mode = _matchmaking_visualization_mode_assembling_match;
        visualization_progress_out->gather_qos_replies_sent = assembling->qos_listener_data_replies_sent;

        for (long index = 0; index < s_static_array<s_search_result, 25>::get_count(); index++)
        {
            t_search_result_mode_enum result_mode(_search_result_mode_none);
            if (m_previous_progress_valid)
            {
                t_search_result_mode_enum previous_mode = m_previous_progress.search_results[index].mode;
                switch (previous_mode)
                {
                    case _search_result_mode_joining:
                    case _search_result_mode_assembling_previous:
                    case _search_result_mode_assembling_active:
                        result_mode = _search_result_mode_assembling_active;
                        found_active = true;
                        break;

                    default:
                        result_mode = _search_result_mode_assembling_inactive;
                        break;
                }
            }
            else
            {
                result_mode = _search_result_mode_assembling_inactive;
            }
            visualization_progress_out->search_results[index].mode = result_mode;
        }

        if (!found_active)
        {
            long active_index = 0;
            c_network_session * session = 0;
            if (network_session_interface_get_group_session(&session))
            {
                unsigned long const * random_seed = 0;
                if (session->get_session_parameters()->m_parameters.random_seed.get_allowed())
                {
                    random_seed = session->get_session_parameters()->m_parameters.random_seed.get();
                }
                if (random_seed != 0)
                {
                    active_index = *random_seed % (s_static_array<s_search_result, 25>::get_count() - 1);
                }
                else
                {
                    active_index = 7;
                }
            }
            visualization_progress_out->search_results[active_index].mode = _search_result_mode_assembling_active;
        }
    }
}

void c_matchmaking_visualization_data_component::update_mode(s_visualization_progress const * visualization_progress)
{
    m_visualization_mode = visualization_progress->mode;
}

void c_matchmaking_visualization_data_component::update_search_query_sent(s_visualization_progress const * visualization_progress)
{
    m_search_queries_sent.update(visualization_progress->search_queries_sent, m_search_query_sent_wait_time_ms);
}

void c_matchmaking_visualization_data_component::update_gather_qos_reply_sent(s_visualization_progress const * visualization_progress)
{
    m_gather_qos_replies_sent.update(visualization_progress->gather_qos_replies_sent, m_gather_qos_reply_sent_wait_time_ms);
}

void c_matchmaking_visualization_data_component::update_search_result(s_visualization_progress const * visualization_progress)
{
    m_search_results = visualization_progress->search_results;
}
