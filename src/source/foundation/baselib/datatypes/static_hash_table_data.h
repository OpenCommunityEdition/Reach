#ifndef __STATIC_HASH_TABLE_DATA_H__
#define __STATIC_HASH_TABLE_DATA_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_hash_table.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/datatypes/static_hash_table_data.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element, long k_maximum_count>
class c_static_hash_table_data
{
public:
    static short const k_hash_entry_invalid = -1;

    struct s_data
    {
        t_element element;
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

    t_element * get_element(long index)
    {
        return &m_data[index].element;
    }

    t_element const * get_element(long index) const
    {
        return &m_data[index].element;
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

    void clear_all(void)
    {
        m_total_count = 0;
        m_hash_entry_count.set_memory(0);
        m_original_hash_entry.set_memory(k_hash_entry_invalid);
    }

private:
    long m_total_count;
    s_static_array<s_data, k_maximum_count> m_data;
    s_static_array<short, k_maximum_count> m_hash_entry_count;
    s_static_array<short, k_maximum_count> m_original_hash_entry;
};

template<typename t_element, long k_maximum_count, long k_key_a_multiplier, long k_key_b_multiplier, long k_key_c_multiplier>
class c_simple_hash_table
{
public:
    typedef c_static_hash_table_data<t_element, k_maximum_count> t_data;
    typedef c_static_hash_table<t_data, k_key_a_multiplier, k_key_b_multiplier, k_key_c_multiplier> t_hash_table;

    void clear_all(void)
    {
        m_data.clear_all();
    }

    long add_entry(long key_a, long key_b, long key_c)
    {
        return t_hash_table::add_entry(&m_data, key_a, key_b, key_c);
    }

    void remove_entry(long index)
    {
        t_hash_table::remove_entry(&m_data, index);
    }

    t_element * get_element(long index)
    {
        return m_data.get_element(index);
    }

    void get_index_keys(long index, long * key_a, long * key_b, long * key_c)
    {
        typename t_data::s_data * data = m_data.get_data(index);
        *key_a = data->key_a;
        *key_b = data->key_b;
        *key_c = data->key_c;
    }

    long find_entry(long key_a, long key_b, long key_c) const
    {
        return t_hash_table::find_entry(&m_data, key_a, key_b, key_c);
    }

    long iterator_next(long index)
    {
        return t_hash_table::iterator_next(&m_data, index);
    }

private:
    t_data m_data;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_HASH_TABLE_DATA_H__

