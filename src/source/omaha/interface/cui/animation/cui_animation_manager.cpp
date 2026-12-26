/* ---------- headers */

#include "omaha\interface\cui\animation\cui_animation_manager.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_animation_manager.cpp"

/* ---------- constants */

enum
{
    k_string_id_empty_string = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_cui_animation_manager::start(
    long name,
    struct s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop)
{
#line 19
    assert_tag_debug_untracked_jul_11_2011(19, name != k_string_id_invalid && name != k_string_id_empty_string);
#line 20
    assert_tag_debug_untracked_jul_11_2011(20, definition);

    c_cui_active_animation * existing = m_animations.find(name);
    bool started = false;
    if (existing == m_animations.end())
    {
        c_cui_active_animation * animation = m_animations.add();
        if (animation != NULL)
        {
            animation->set_name(name);
            animation->set_definition(definition);
            animation->set_start_milliseconds(start_milliseconds);
            animation->set_allow_looping(allow_looping);
            animation->set_auto_stop(auto_stop);
            animation->set_finished(true);
            animation->set_looping(true);
            m_animations.sort();
            started = true;
        }
    }

    return started;
}

bool c_cui_animation_manager::restart(
    long name,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop)
{
#line 56
    assert_tag_debug_untracked_jul_11_2011(56, name != k_string_id_invalid && name != k_string_id_empty_string);

    c_cui_active_animation * animation = m_animations.find(name);
    if (animation != m_animations.end())
    {
        animation->set_start_milliseconds(start_milliseconds);
        animation->set_allow_looping(allow_looping);
        animation->set_auto_stop(auto_stop);
        animation->set_finished(true);
        animation->set_looping(true);
    }

    return animation != m_animations.end();
}

bool c_cui_animation_manager::start_or_restart(
    long name,
    struct s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    bool allow_looping,
    bool auto_stop)
{
#line 81
    assert_tag_debug_untracked_jul_11_2011(81, name != k_string_id_invalid && name != k_string_id_empty_string);
#line 82
    assert_tag_debug_untracked_jul_11_2011(82, definition);

    c_cui_active_animation * existing = m_animations.find(name);
    bool started = false;
    if (existing != m_animations.end())
    {
        existing->set_start_milliseconds(start_milliseconds);
        existing->set_allow_looping(allow_looping);
        existing->set_auto_stop(auto_stop);
        existing->set_finished(true);
        existing->set_looping(true);
        started = true;
    }
    else
    {
        c_cui_active_animation * animation = m_animations.add();
        if (animation != NULL)
        {
            animation->set_name(name);
            animation->set_definition(definition);
            animation->set_start_milliseconds(start_milliseconds);
            animation->set_allow_looping(allow_looping);
            animation->set_auto_stop(auto_stop);
            existing->set_finished(true);
            existing->set_looping(true);
            m_animations.sort();
            started = true;
        }
    }

    return started;
}

bool c_cui_animation_manager::stop(long name)
{
#line 127
    assert_tag_debug_untracked_jul_11_2011(127, name != k_string_id_invalid && name != k_string_id_empty_string);

    c_cui_active_animation * animation = m_animations.find(name);
    if (animation != m_animations.end())
    {
        m_animations.remove(animation);
    }

    return animation != m_animations.end();
}

void c_cui_animation_manager::prepare_frame(unsigned long current_milliseconds)
{
    c_cui_active_animation * animation = m_animations.begin();
    while (animation != m_animations.end())
    {
        if (animation->should_stop())
        {
            m_animations.remove(animation);
        }
        else
        {
            animation->set_finished(true);
            animation->set_looping(true);
            animation++;
        }
    }
}

void c_cui_animation_manager::animate(
    unsigned long current_milliseconds,
    class c_cui_property_animator * const * animators,
    unsigned int animator_count)
{
    for (c_cui_active_animation * animation = m_animations.begin(); animation != m_animations.end(); animation++)
    {
        animation->animate(current_milliseconds, animators, animator_count);
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
