#ifndef __ANIMATION_INLINE_H__
#define __ANIMATION_INLINE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_graph.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_inline.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_tag_block const & c_model_animation::get_sound_events(void) const
{
    c_shared_model_animation const * shared_animation = NULL;

    if (is_shared())
    {
        assert_tag_debug_untracked_jul_11_2011(301, m_shared_animation_reference.graph_reference.index!=NONE);
        c_model_animation_graph * parent_graph = c_model_animation_graph::get_writable(m_shared_animation_reference.graph_reference.index);
        assert_tag_debug_untracked_jul_11_2011(301, parent_graph);
        c_model_animation const * parent_animation = parent_graph->get_local_writable_animation(m_shared_animation_reference.animation_index);
        assert_tag_debug_untracked_jul_11_2011(301, parent_animation);
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&parent_animation->m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }
    else
    {
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }

    assert_tag_debug_untracked_jul_11_2011(301, shared_animation);
    return shared_animation->m_sound_events;
}

inline s_tag_block const & c_model_animation::get_dialogue_events(void) const
{
    c_shared_model_animation const * shared_animation = NULL;

    if (is_shared())
    {
        assert_tag_debug_untracked_jul_11_2011(311, m_shared_animation_reference.graph_reference.index!=NONE);
        c_model_animation_graph * parent_graph = c_model_animation_graph::get_writable(m_shared_animation_reference.graph_reference.index);
        assert_tag_debug_untracked_jul_11_2011(311, parent_graph);
        c_model_animation const * parent_animation = parent_graph->get_local_writable_animation(m_shared_animation_reference.animation_index);
        assert_tag_debug_untracked_jul_11_2011(311, parent_animation);
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&parent_animation->m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }
    else
    {
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }

    assert_tag_debug_untracked_jul_11_2011(311, shared_animation);
    return shared_animation->m_dialogue_events;
}

inline s_tag_block const & c_model_animation::get_object_space_nodes(void) const
{
    c_shared_model_animation const * shared_animation = NULL;

    if (is_shared())
    {
        assert_tag_debug_untracked_jul_11_2011(316, m_shared_animation_reference.graph_reference.index!=NONE);
        c_model_animation_graph * parent_graph = c_model_animation_graph::get_writable(m_shared_animation_reference.graph_reference.index);
        assert_tag_debug_untracked_jul_11_2011(316, parent_graph);
        c_model_animation const * parent_animation = parent_graph->get_local_writable_animation(m_shared_animation_reference.animation_index);
        assert_tag_debug_untracked_jul_11_2011(316, parent_animation);
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&parent_animation->m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }
    else
    {
        shared_animation = static_cast<c_shared_model_animation const *>(tag_block_get_element_with_size(&m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    }

    assert_tag_debug_untracked_jul_11_2011(316, shared_animation);
    return shared_animation->m_script_events;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ANIMATION_INLINE_H__

