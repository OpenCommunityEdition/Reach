#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_object_property_table.cpp"
/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_property_description.h"
#include "interfacelib\cui_object_property_table.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_object_property_table::c_cui_object_property_table(c_cui_object_property_table * parent, s_cui_object_property_table_entry * entries, long entry_count) :
    m_parent(parent),
    m_entries(entries),
    m_entry_count(entry_count),
    m_initialized(false)
{
}

c_cui_object_property_table::c_cui_object_property_table(s_cui_object_property_table_entry * entries, long entry_count) :
    m_parent(0),
    m_entries(entries),
    m_entry_count(entry_count),
    m_initialized(false)
{
}

void c_cui_object_property_table::initialize()
{
    if (!m_initialized)
    {
        qsort_elements(m_entries, m_entry_count, sizeof(s_cui_object_property_table_entry), cui_property_description_compare_sort, 0);
        m_initialized = true;

        if (m_parent)
        {
            m_parent->initialize();
        }
    }
}

long c_cui_object_property_table::get_entry_count() const
{
    long parent_entry_count = m_parent ? m_parent->get_entry_count() : 0;

    return m_entry_count + parent_entry_count;
}

s_cui_object_property_table_entry const * c_cui_object_property_table::find_entry(long name, long * out_index) const
{
    long index = binary_search_elements_fast<s_compare_entry_search>(name, m_entries, m_entry_count);
    s_cui_object_property_table_entry const * result = 0;

    if (index != NONE)
    {
        long parent_entry_count = m_parent ? m_parent->get_entry_count() : 0;

        result = &m_entries[index];
        index += parent_entry_count;
    }
    else if (m_parent)
    {
        result = m_parent->find_entry(name, &index);
    }

    if (out_index)
    {
        *out_index = index;
    }

    return result;
}

s_cui_object_property_table_entry const * c_cui_object_property_table::get_entry(long index) const
{
    long parent_entry_count = m_parent ? m_parent->get_entry_count() : 0;
    long entry_index = index - parent_entry_count;
    s_cui_object_property_table_entry const * result = 0;

    if (entry_index >= 0 && entry_index < m_entry_count)
    {
        result = &m_entries[entry_index];
    }
    else if (m_parent)
    {
        result = m_parent->get_entry(index);
    }

    return result;
}

long s_compare_entry_search::compare(long name, s_cui_object_property_table_entry const * entry)
{
    return name - entry->name;
}

/* ---------- private code */
