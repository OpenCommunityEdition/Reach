#ifndef __STATIC_HASH_TABLE_DATA_H__
#define __STATIC_HASH_TABLE_DATA_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_array.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/datatypes/static_hash_table_data.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_type, long k_maximum_count>
class c_static_hash_table_data
{
public:
    static short const k_hash_entry_invalid = -1;

    struct s_data
    {
        t_type entry;
        long key_a;
        long key_b;
        long key_c;
    };

    s_data * get_data(long index)
    {
        return &m_data[index];
    }

    s_data const * get_data(long index) const
    {
        return &m_data[index];
    }

    t_type * get_element(long index)
    {
        return &m_data[index].entry;
    }

    void clear_all(void)
    {
        m_total_count = 0;
        m_hash_entry_count.set_memory(0);
        m_original_hash_entry.set_memory(k_hash_entry_invalid);
    }

    long get_total_count(void) const
    {
        return m_total_count;
    }

    long get_maximum_count(void) const
    {
        return k_maximum_count;
    }

    void increment_total_count(void)
    {
        m_total_count++;
    }

    void decrement_total_count(void)
    {
        m_total_count--;
        assert_tag_debug_untracked_jul_11_2011(34, m_total_count>=0);
    }

    short * get_hash_entry_count(void)
    {
        return m_hash_entry_count.get_elements();
    }

    short const * get_hash_entry_count(void) const
    {
        return m_hash_entry_count.get_elements();
    }

    short * get_original_hash_entry(void)
    {
        return m_original_hash_entry.get_elements();
    }

    short const * get_original_hash_entry(void) const
    {
        return m_original_hash_entry.get_elements();
    }

private:
    long m_total_count;
    s_static_array<s_data, k_maximum_count> m_data;
    s_static_array<short, k_maximum_count> m_hash_entry_count;
    s_static_array<short, k_maximum_count> m_original_hash_entry;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_HASH_TABLE_DATA_H__
