#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_search_path_iterator.cpp"

/* ---------- headers */

#include "omaha\animations\animation_search_path_iterator.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\animations\animation_graph.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_animation_search_path_iterator::c_animation_search_path_iterator(c_model_animation_graph const * graph, c_animation_graph_search_cache * search_cache, long mode, long weapon_class, long weapon_type, long set) :
    m_path_iterator(mode, weapon_class, weapon_type, set)
{
    assert_tag_debug_untracked_jul_11_2011(29, graph!= NULL);

    m_graph = graph;
    m_search_cache = search_cache;
    m_any_mode = NULL;
    m_desired_mode = NULL;
    m_any_weapon_class = NULL;
    m_desired_weapon_class = NULL;
    m_any_weapon_type = NULL;
    m_desired_weapon_type = NULL;
    m_valid_path_flags = 0;
}

c_weapon_class const * c_animation_search_path_iterator::get_next_weapon_class(long * result_mode, long * result_weapon_class)
{
    assert_tag_debug_untracked_jul_11_2011(44, m_graph);
    assert_tag_debug_untracked_jul_11_2011(45, result_mode);
    assert_tag_debug_untracked_jul_11_2011(46, result_weapon_class);

    c_weapon_class const * weapon_class = NULL;
    c_animation_mode const * mode = NULL;
    long current_mode;
    long current_weapon_class;
    long current_weapon_type;
    long current_animation_set;

    do
    {
        if (!m_path_iterator.next(&current_mode, &current_weapon_class, &current_weapon_type, &current_animation_set, m_valid_path_flags))
        {
            break;
        }

        c_animation_mode const ** mode_pointer;
        if (current_mode == _animation_path_string_id_any)
        {
            mode_pointer = &m_any_mode;
        }
        else
        {
            mode_pointer = &m_desired_mode;
        }

        if (*mode_pointer == NULL)
        {
            *mode_pointer = m_graph->find_mode(current_mode, m_search_cache);
            m_any_weapon_class = NULL;
            m_desired_weapon_class = NULL;
            m_any_weapon_type = NULL;
            m_desired_weapon_type = NULL;
        }

        mode = *mode_pointer;
        if (mode != NULL)
        {
            c_weapon_class const ** weapon_class_pointer;
            if (current_weapon_class == _animation_path_string_id_any)
            {
                weapon_class_pointer = &m_any_weapon_class;
            }
            else
            {
                weapon_class_pointer = &m_desired_weapon_class;
            }

            if (*weapon_class_pointer == NULL)
            {
                *weapon_class_pointer = mode->find_class(current_weapon_class);
                m_any_weapon_type = NULL;
                m_desired_weapon_type = NULL;
            }

            weapon_class = *weapon_class_pointer;
        }

        m_valid_path_flags = mode != NULL ? FLAG(_animation_path_mode_bit) : 0;
        m_valid_path_flags |= weapon_class != NULL ? FLAG(_animation_path_weapon_class_bit) : 0;
    } while (weapon_class == NULL);

    if (weapon_class != NULL)
    {
        *result_mode = current_mode;
        *result_weapon_class = current_weapon_class;
    }

    return weapon_class;
}

c_animation_set const * c_animation_search_path_iterator::get_next_animation_set(long * result_mode, long * result_weapon_class, long * result_weapon_type, long * result_set)
{
    assert_tag_debug_untracked_jul_11_2011(126, m_graph);
    assert_tag_debug_untracked_jul_11_2011(127, result_mode);
    assert_tag_debug_untracked_jul_11_2011(128, result_weapon_class);
    assert_tag_debug_untracked_jul_11_2011(129, result_weapon_type);
    assert_tag_debug_untracked_jul_11_2011(130, result_set);

    c_animation_mode const ** mode_pointer = NULL;
    c_weapon_class const ** weapon_class_pointer = NULL;
    c_weapon_type const ** weapon_type_pointer = NULL;
    c_animation_set const * candidate_animation_set = NULL;
    long current_mode;
    long current_weapon_class;
    long current_weapon_type;
    long current_animation_set;

    do
    {
        if (!m_path_iterator.next(&current_mode, &current_weapon_class, &current_weapon_type, &current_animation_set, m_valid_path_flags))
        {
            break;
        }

        if (current_mode == _animation_path_string_id_any)
        {
            mode_pointer = &m_any_mode;
        }
        else
        {
            mode_pointer = &m_desired_mode;
        }

        if (*mode_pointer == NULL)
        {
            *mode_pointer = m_graph->find_mode(current_mode, m_search_cache);
            m_any_weapon_class = NULL;
            m_desired_weapon_class = NULL;
            m_any_weapon_type = NULL;
            m_desired_weapon_type = NULL;
        }

        if (*mode_pointer != NULL)
        {
            if (current_weapon_class == _animation_path_string_id_any)
            {
                weapon_class_pointer = &m_any_weapon_class;
            }
            else
            {
                weapon_class_pointer = &m_desired_weapon_class;
            }

            if (*weapon_class_pointer == NULL)
            {
                *weapon_class_pointer = (*mode_pointer)->find_class(current_weapon_class);
                m_any_weapon_type = NULL;
                m_desired_weapon_type = NULL;
            }

            if (*weapon_class_pointer != NULL)
            {
                if (current_weapon_type == _animation_path_string_id_any)
                {
                    weapon_type_pointer = &m_any_weapon_type;
                }
                else
                {
                    weapon_type_pointer = &m_desired_weapon_type;
                }

                if (*weapon_type_pointer == NULL)
                {
                    *weapon_type_pointer = (*weapon_class_pointer)->find_type(current_weapon_type);
                }

                if (*weapon_type_pointer != NULL)
                {
                    candidate_animation_set = (*weapon_type_pointer)->find_set(current_animation_set);
                }
            }
        }

        m_valid_path_flags = mode_pointer != NULL && *mode_pointer != NULL ? FLAG(_animation_path_mode_bit) : 0;
        m_valid_path_flags |= weapon_class_pointer != NULL && *weapon_class_pointer != NULL ? FLAG(_animation_path_weapon_class_bit) : 0;
        m_valid_path_flags |= weapon_type_pointer != NULL && *weapon_type_pointer != NULL ? FLAG(_animation_path_weapon_type_bit) : 0;
    } while (candidate_animation_set == NULL);

    if (candidate_animation_set != NULL)
    {
        *result_mode = current_mode;
        *result_weapon_class = current_weapon_class;
        *result_weapon_type = current_weapon_type;
        *result_set = current_animation_set;
    }

    return candidate_animation_set;
}

void c_animation_graph_universal_path_iterator::initialize(long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(229, object_index!=NONE);

    c_animation_manager const * animation_manager = static_cast<c_animation_manager const *>(object_header_block_get(object_index, &static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE))->object.animation));
    s_animation_state_change_settings settings;
    animation_manager->get_current_settings(&settings);
    initialize(settings.mode, settings.weapon_class, _animation_path_string_id_empty, _animation_path_string_id_empty);
}

void c_animation_graph_universal_path_iterator::initialize(long mode, long weapon_class, long weapon_type, long set)
{
    m_desired_mode = mode;
    m_desired_weapon_class = weapon_class;
    m_desired_weapon_type = weapon_type;
    m_desired_set = set;
    m_current_mode = _animation_path_string_id_invalid;
    m_current_weapon_class = _animation_path_string_id_invalid;
    m_current_weapon_type = _animation_path_string_id_invalid;
    m_current_set = _animation_path_string_id_invalid;
    m_iteration_flags = 0;
}

c_animation_graph_universal_path_iterator::c_animation_graph_universal_path_iterator(void)
{
    initialize(_animation_path_string_id_invalid, _animation_path_string_id_invalid, _animation_path_string_id_invalid, _animation_path_string_id_invalid);
}

c_animation_graph_universal_path_iterator::c_animation_graph_universal_path_iterator(long mode, long weapon_class, long weapon_type, long set)
{
    initialize(mode, weapon_class, weapon_type, set);
}

c_animation_graph_universal_path_iterator::c_animation_graph_universal_path_iterator(long object_index)
{
    initialize(object_index);
}

void c_animation_graph_universal_path_iterator::reset(void)
{
    initialize(m_desired_mode, m_desired_weapon_class, m_desired_weapon_type, m_desired_set);
}

void c_animation_graph_universal_path_iterator::advance(bool mode_valid, bool weapon_class_valid, bool weapon_type_valid)
{
    if (!mode_valid)
    {
        m_iteration_flags += FLAG(_animation_path_mode_bit);
    }
    else if (!weapon_class_valid)
    {
        m_iteration_flags += FLAG(_animation_path_weapon_class_bit);
    }
    else if (!weapon_type_valid)
    {
        m_iteration_flags += FLAG(_animation_path_weapon_type_bit);
    }
    else
    {
        m_iteration_flags += FLAG(_animation_path_set_bit);
    }
}

bool c_animation_graph_universal_path_iterator::next(long * result_mode, long * result_weapon_class, long * result_weapon_type, long * result_set, long valid_path_flags)
{
    bool result = true;

    if (m_current_mode == _animation_path_string_id_invalid)
    {
        if (m_desired_mode != _animation_path_string_id_invalid)
        {
            m_current_mode = m_desired_mode;
            m_current_weapon_class = m_desired_weapon_class;
            m_current_weapon_type = m_desired_weapon_type;
            m_current_set = m_desired_set;
            m_iteration_flags = 0;
        }
        else
        {
            result = false;
        }
    }
    else
    {
        advance((valid_path_flags & FLAG(_animation_path_mode_bit)) != 0, (valid_path_flags & FLAG(_animation_path_weapon_class_bit)) != 0, (valid_path_flags & FLAG(_animation_path_weapon_type_bit)) != 0);

        if (m_iteration_flags <= FLAG(k_animation_path_iteration_bit_count) - 1)
        {
            m_current_mode = TEST_BIT(m_iteration_flags, _animation_path_mode_bit) ? _animation_path_string_id_any : m_desired_mode;
            m_current_weapon_class = TEST_BIT(m_iteration_flags, _animation_path_weapon_class_bit) ? _animation_path_string_id_any : m_desired_weapon_class;
            m_current_weapon_type = TEST_BIT(m_iteration_flags, _animation_path_weapon_type_bit) ? _animation_path_string_id_any : m_desired_weapon_type;
            m_current_set = TEST_BIT(m_iteration_flags, _animation_path_set_bit) ? _animation_path_string_id_any : m_desired_set;
        }
        else
        {
            result = false;
        }
    }

    if (result)
    {
        if (result_mode != NULL)
        {
            *result_mode = m_current_mode == _animation_path_string_id_empty ? _animation_path_string_id_any : m_current_mode;
        }
        if (result_weapon_class != NULL)
        {
            *result_weapon_class = m_current_weapon_class == _animation_path_string_id_empty ? _animation_path_string_id_any : m_current_weapon_class;
        }
        if (result_weapon_type != NULL)
        {
            *result_weapon_type = m_current_weapon_type == _animation_path_string_id_empty ? _animation_path_string_id_any : m_current_weapon_type;
        }
        if (result_set != NULL)
        {
            *result_set = m_current_set == _animation_path_string_id_empty ? _animation_path_string_id_any : m_current_set;
        }
    }

    return result;
}

/* ---------- private code */
