/* ---------- headers */

#include "omaha\interface\cui\cui_screen_collection.h"
#include "omaha\interface\cui\cui_component_collection.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_collection.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_screen_collection::~c_cui_screen_collection(void)
{
    destroy_all();
}

c_cui_screen_widget * c_cui_screen_collection::get(long index) const
{
    return static_cast<c_cui_screen_widget *>(m_screens[index]);
}

bool c_cui_screen_collection::add(c_cui_screen_widget * screen)
{
    assert_tag_debug_untracked_jul_11_2011(28, screen);

    bool result = false;
    if (!m_screens.full())
    {
        long screen_name = screen->get_screen_name();
        m_screens.push_back(screen);
        m_screen_list.append(screen);
        if (screen_name != -1 && screen_name != 0)
        {
            m_named_screens.push_back(screen);
            cui_component_collection_sort_by_id(m_named_screens.begin(), m_named_screens.end());
        }
        result = true;
    }

    return result;
}

bool c_cui_screen_collection::insert(long index, c_cui_screen_widget * screen)
{
    assert_tag_debug_untracked_jul_11_2011(56, index >= 0);
    assert_tag_debug_untracked_jul_11_2011(57, screen);

    bool result = false;
    if (!m_screens.full())
    {
        long screen_name = screen->get_screen_name();
        index = (index > m_screens.size()) ? m_screens.size() : index;
        m_screens.insert(m_screens.begin() + index, screen);
        m_screen_list.insert(index, screen);
        if (screen_name != -1 && screen_name != 0)
        {
            m_named_screens.push_back(screen);
            cui_component_collection_sort_by_id(m_named_screens.begin(), m_named_screens.end());
        }
        result = true;
    }

    return result;
}

bool c_cui_screen_collection::remove(c_cui_screen_widget * screen)
{
    assert_tag_debug_untracked_jul_11_2011(86, screen);

    bool result = false;
    c_cui_component ** iter = cui_find(m_screens.begin(), m_screens.end(), screen);
    if (iter != m_screens.end())
    {
        long screen_name = screen->get_screen_name();
        m_screens.erase(iter);
        m_screen_list.remove(screen);
        if (screen_name != -1 && screen_name != 0)
        {
            iter = cui_find(m_named_screens.begin(), m_named_screens.end(), screen);
            if (iter != m_named_screens.end())
            {
                m_named_screens.erase(iter);
            }
        }
        result = true;
    }

    return result;
}

bool c_cui_screen_collection::destroy(c_cui_screen_widget * screen)
{
    bool result = false;
    if (remove(screen))
    {
        cui_component_description_destroy_component(screen);
        result = true;
    }

    return result;
}

void c_cui_screen_collection::destroy_all(void)
{
    for (c_cui_component ** iter = m_screens.begin(); iter != m_screens.end(); ++iter)
    {
        m_screen_list.remove(*iter);
        cui_component_description_destroy_component(*iter);
    }
    m_named_screens.clear();
    m_screens.clear();
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_list.h"

template<>
void c_cui_list<c_cui_component>::insert(long index, c_cui_component *element)
{
    assert_tag_debug_untracked_jul_11_2011(93, index >= 0);
    assert_tag_debug_untracked_jul_11_2011(94, element);
    vassert_tag_debug_untracked_jul_11_2011(95, !element->m_prev_sibling, "!element->m_prev");
    vassert_tag_debug_untracked_jul_11_2011(96, !element->m_next_sibling, "!element->m_next");
    assert_tag_debug_untracked_jul_11_2011(97, element != m_head);

    c_cui_component * current_element = 0;
    long current_index = 0;
    for (current_element = m_head; current_element; current_element = current_element->m_next_sibling, current_index++)
    {
        if (current_index == index)
        {
            break;
        }
    }

    if (!current_element)
    {
        append(element);
    }
    else if (current_element == m_head)
    {
        assert_tag_debug_untracked_jul_11_2011(117, m_tail);
        m_head->m_prev_sibling = element;
        element->m_next_sibling = m_head;
        m_head = element;
        m_size++;
    }
    else
    {
        current_element->m_prev_sibling->m_next_sibling = element;
        element->m_prev_sibling = current_element->m_prev_sibling;
        element->m_next_sibling = current_element;
        current_element->m_prev_sibling = element;
        m_size++;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
