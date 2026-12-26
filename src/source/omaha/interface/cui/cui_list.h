#ifndef __CUI_LIST_H__
#define __CUI_LIST_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_list.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element>
class c_cui_list
{
public:
    c_cui_list(void);
    t_element *get_head(void) const;
    t_element *get_tail(void) const;
    long get_size(void) const;
    void append(t_element *element);
    void insert(long index, t_element *element);
    void remove(t_element *element);
    bool contains(t_element const *element) const;

protected:
    t_element *m_head;
    t_element *m_tail;
    long m_size;
};

/* ---------- prototypes */

// Components link through their sibling pointers.
class c_cui_component;

template<> void c_cui_list<c_cui_component>::append(c_cui_component *element);
template<> void c_cui_list<c_cui_component>::insert(long index, c_cui_component *element);
template<> void c_cui_list<c_cui_component>::remove(c_cui_component *element);

/* ---------- globals */

/* ---------- public code */

template<typename t_element>
t_element *c_cui_list<t_element>::get_head(void) const
{
    return m_head;
}

template<typename t_element>
t_element *c_cui_list<t_element>::get_tail(void) const
{
    return m_tail;
}

template<typename t_element>
long c_cui_list<t_element>::get_size(void) const
{
    return m_size;
}

template<typename t_element>
void c_cui_list<t_element>::append(t_element *element)
{
    assert_tag_debug_untracked_jul_11_2011(64, element);
    assert_tag_debug_untracked_jul_11_2011(65, !element->m_prev);
    assert_tag_debug_untracked_jul_11_2011(66, !element->m_next);
    assert_tag_debug_untracked_jul_11_2011(67, element != m_head);

    if (!m_head)
    {
        assert_tag_debug_untracked_jul_11_2011(71, !m_tail);
        m_head = element;
        m_tail = element;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(78, m_tail);
        m_tail->m_next = element;
        element->m_prev = m_tail;
        m_tail = element;
    }
    ++m_size;
}

template<typename t_element>
void c_cui_list<t_element>::remove(t_element *element)
{
    assert_tag_debug_untracked_jul_11_2011(140, element);
    assert_tag_debug_untracked_jul_11_2011(141, contains(element));
    --m_size;

    if (element->m_prev)
        element->m_prev->m_next = element->m_next;
    if (element->m_next)
        element->m_next->m_prev = element->m_prev;
    if (m_head == element)
        m_head = element->m_next;
    if (m_tail == element)
        m_tail = element->m_prev;

    element->m_next = NULL;
    element->m_prev = NULL;
    assert_tag_debug_untracked_jul_11_2011(168, (m_head && m_tail) || (!m_head && !m_tail));
}

template<typename t_element>
bool c_cui_list<t_element>::contains(t_element const *element) const
{
    bool found = false;
    for (t_element const *current = m_head; current; current = current->m_next)
    {
        if (current == element)
        {
            found = true;
            break;
        }
    }
    return found;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_LIST_H__
