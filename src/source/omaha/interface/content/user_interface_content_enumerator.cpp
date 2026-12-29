/* ---------- headers */

#include <new>

#include "omaha\interface\content\user_interface_content_enumerator.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\content\\user_interface_content_enumerator.cpp"

/* ---------- constants */

static char const * const k_ui_content_enumerator_state_names[] =
{
    "acquire cache",
    "enumerate",
    "finish"
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_ui_content_enumerator::start(
    e_controller_index controller_index,
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types)
{
    assert_tag_debug_untracked_jul_11_2011(17, VALID_CONTROLLER(controller_index));
    reset();
    m_controller_index = controller_index;
    m_origins = origins;
    m_types = types;
    generate_event(_event_message, "ui:content:enumerator: starting enumeration for controller %d", controller_index);
    switch_state(_state_acquire_cache);
}

void c_ui_content_enumerator::start(
    e_controller_index controller_index,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types)
{
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins;
    origins.set(static_cast<e_content_origin>(1), true);
    start(controller_index, origins, types);
}

bool c_ui_content_cross_title_enumerator::start(
    e_controller_index controller_index,
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins)
{
    assert_tag_debug_untracked_jul_11_2011(220, VALID_CONTROLLER(controller_index));
    bool started = false;
    m_task_ptr = ui_content_task_make<c_ui_content_enumerate_cross_title_items_task<1> >(origins);
    m_complete = false;
    if (m_task_ptr)
    {
        started = ui_content_task_submit(controller_index, m_task_ptr);
        if (!started)
        {
            m_task_ptr.reset();
            generate_event(_event_warning, "ui:content:cross_title_enumerator: failed to submit task");
        }
    }
    else
    {
        generate_event(_event_warning, "ui:content:cross_title_enumerator: failed to make task");
    }
    return started;
}

bool c_ui_content_cross_title_enumerator::start(e_controller_index controller_index)
{
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origins;
    origins.set(static_cast<e_content_origin>(2), true);
    return start(controller_index, origins);
}

/* ---------- private code */

void c_ui_content_enumerator::switch_state(e_state new_state)
{
    m_state = new_state;
    generate_event(_event_message, "ui:content:enumerator: switching to state %s", k_ui_content_enumerator_state_names[new_state]);
}

bool c_ui_content_enumerator::update_acquire_cache(void)
{
    c_ui_content_cache_ptr(user_interface_content_acquire_cache()).swap(m_cache_ptr);
    bool ready = false;
    if (m_cache_ptr)
    {
        m_cache_ptr->set_controller_index(m_controller_index);
        if (m_cache_ptr->is_invalid() || m_cache_ptr->is_busy())
        {
            generate_event(_event_message, "ui:content:enumerator: starting new enumeration and filling cache");
            m_cache_ptr->set_busy();
            switch_state(_state_enumerate);
        }
        else if (m_cache_ptr->is_ready())
        {
            generate_event(_event_message, "ui:content:enumerator: reading results from ready cache");
            switch_state(_state_complete);
            ready = true;
        }
        else if (m_cache_ptr->is_inadequate())
        {
            generate_event(_event_message, "ui:content:enumerator: cache inadequate; enumerating without it");
            m_cache_ptr.reset();
            switch_state(_state_enumerate);
        }
    }
    return ready;
}

bool c_ui_content_enumerator::update_enumerate(void)
{
    bool finished = false;
    bool result = false;
    if (!m_task_ptr)
    {
        c_flags<e_content_item_type, unsigned short, k_content_item_type_count> types;
        if (m_cache_ptr)
        {
            types.set_all();
            types.set(static_cast<e_content_item_type>(1), false);
        }
        else
        {
            types = m_types;
        }
        m_task_ptr = ui_content_task_make<c_ui_content_enumerate_items_task<100> >(m_origins, types);
        if (m_task_ptr)
        {
            if (!ui_content_task_submit(m_controller_index, m_task_ptr))
            {
                finished = true;
                generate_event(_event_error, "ui:content:enumerator: failed to submit task");
            }
        }
        else
        {
            finished = true;
            generate_event(_event_error, "ui:content:enumerator: failed to make task");
        }
    }
    else if (m_task_ptr->is_complete())
    {
        if (m_task_ptr->is_complete_and_succeeded())
        {
            if (m_cache_ptr)
            {
                if (m_cache_ptr->is_busy())
                {
                    c_content_enumerate_items_task::s_results const * results = m_task_ptr->get_results();
                    for (long i = 0; i < results->result_count; ++i)
                    {
                        if (!m_cache_ptr->add(reinterpret_cast<s_content_enumeration_result const *>(results->results)[i]))
                        {
                            break;
                        }
                    }
                }
                if (!m_cache_ptr->is_busy())
                {
                    m_cache_ptr.reset();
                }
            }
            result = true;
        }
        else if (m_task_ptr->is_complete_and_failed())
        {
            finished = true;
            generate_event(_event_error, "ui:content:enumerator: task failed");
        }
    }
    if (finished)
    {
        m_cache_ptr.reset();
        m_task_ptr.reset();
        switch_state(_state_complete);
    }
    return result;
}

void c_ui_content_enumerator::resume_enumeration(bool should_continue)
{
    assert_tag_debug_untracked_jul_11_2011(174, m_task_ptr);
    assert_tag_debug_untracked_jul_11_2011(175, m_task_ptr->is_complete_and_succeeded());
    bool finished = false;
    if (m_task_ptr->has_remaining_items())
    {
        if (!should_continue)
        {
            finished = true;
            generate_event(_event_message, "ui:content:enumerator: resubmit not requested; finishing");
        }
        else if (!content_continue_enumerating_items(m_task_ptr->get_controller_index(), m_task_ptr.get()))
        {
            finished = true;
            generate_event(_event_error, "ui:content:enumerator: failed to continue enumerating");
        }
    }
    else
    {
        if (m_cache_ptr && m_cache_ptr->is_busy())
        {
            generate_event(_event_message, "ui:content:enumerator: no more results; cache now ready");
            m_cache_ptr->set_ready();
        }
        finished = true;
    }
    if (finished)
    {
        m_cache_ptr.reset();
        m_task_ptr.reset();
        switch_state(_state_complete);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
