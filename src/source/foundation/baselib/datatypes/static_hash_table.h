#ifndef __STATIC_HASH_TABLE_H__
#define __STATIC_HASH_TABLE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_hash_table_data.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/datatypes/static_hash_table.h"

/* ---------- constants */

#ifndef k_int16_max
#define k_int16_max 32767
#endif

/* ---------- definitions */

template<typename t_hash_data, long k_key_a_multiplier, long k_key_b_multiplier, long k_key_c_multiplier>
class c_static_hash_table
{
public:
    static long const k_hash_invalid = -1;

    static long iterator_next(t_hash_data const * hash_data, long index)
    {
        if (hash_data->get_total_count() == 0)
        {
            index = k_hash_invalid;
        }
        else
        {
            bool empty = true;
            while (empty)
            {
                if (index == hash_data->get_maximum_count() - 1)
                {
                    empty = false;
                    index = k_hash_invalid;
                }
                else
                {
                    empty = hash_data->get_original_hash_entry()[++index] == t_hash_data::k_hash_entry_invalid;
                }
            }
        }
        return index;
    }

    static long add_entry(t_hash_data * hash_data, long key_a, long key_b, long key_c)
    {
        long entry_index = k_hash_invalid;
        if (hash_data->get_total_count() < hash_data->get_maximum_count())
        {
            long hash = calculate_hash(hash_data, key_a, key_b, key_c);
            entry_index = find_new_hash_entry(hash_data, hash);
            if (entry_index != k_hash_invalid)
            {
                typename t_hash_data::s_data * data = hash_data->get_data(entry_index);
                long new_count = hash_data->get_hash_entry_count()[hash] + 1;
                data->key_a = key_a;
                data->key_b = key_b;
                data->key_c = key_c;
                hash_data->get_original_hash_entry()[entry_index] = static_cast<short>(hash);
                assert_tag_debug_untracked_jul_11_2011(69, new_count<=k_int16_max);
                hash_data->get_hash_entry_count()[hash] = static_cast<short>(new_count);
            }
            hash_data->increment_total_count();
        }
        return entry_index;
    }

    static void remove_entry(t_hash_data * hash_data, long actual_hash_index)
    {
        hash_data->get_hash_entry_count()[hash_data->get_original_hash_entry()[actual_hash_index]]--;
        assert_tag_debug_untracked_jul_11_2011(85, hash_data->get_hash_entry_count()[hash_data->get_original_hash_entry()[actual_hash_index]]>=0);

        hash_data->get_original_hash_entry()[actual_hash_index] = static_cast<short>(k_hash_invalid);
        hash_data->decrement_total_count();
    }

    static long find_entry(t_hash_data const * hash_data, long key_a, long key_b, long key_c)
    {
        long const original_hash_index = calculate_hash(hash_data, key_a, key_b, key_c);
        long current_hash_index = original_hash_index;
        long original_count = hash_data->get_hash_entry_count()[original_hash_index];
        assert_tag_debug_untracked_jul_11_2011(103, original_count<=hash_data->get_maximum_count());

        long found_index = k_hash_invalid;
        if (original_count > 0)
        {
            short const * original_hash_entries = hash_data->get_original_hash_entry();
            long count;
            for (count = 0; count < hash_data->get_maximum_count(); count++)
            {
                if (original_hash_entries[current_hash_index] == original_hash_index)
                {
                    typename t_hash_data::s_data const * data = hash_data->get_data(current_hash_index);
                    if (data->key_a == key_a && data->key_b == key_b && data->key_c == key_c)
                    {
                        found_index = current_hash_index;
                        break;
                    }

                    original_count--;
                    if (original_count <= 0)
                    {
                        break;
                    }
                }

                current_hash_index = (current_hash_index + 1) % hash_data->get_maximum_count();
            }

            if (count == hash_data->get_maximum_count())
            {
                static volatile long x_event_category_index = -1;
                s_event_properties properties = { _event_warning, 0, x_event_category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "c_static_hash_table: didn't find entry in hash table");
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &x_event_category_index);
                    }
                }
            }
        }
        return found_index;
    }

private:
    static long calculate_hash(t_hash_data const * hash_data, long key_a, long key_b, long key_c)
    {
        unsigned long hash = key_a * k_key_a_multiplier + key_b * k_key_b_multiplier + key_c * k_key_c_multiplier;
        return hash % hash_data->get_maximum_count();
    }

    static long find_new_hash_entry(t_hash_data * hash_data, long hash)
    {
        long count = hash_data->get_hash_entry_count()[hash];
        long current_index = hash;
        while (count > 0)
        {
            if (hash_data->get_original_hash_entry()[current_index++ % hash_data->get_maximum_count()] == hash)
            {
                count--;
            }
        }
        bool found_entry = false;
        while (!found_entry)
        {
            found_entry = hash_data->get_original_hash_entry()[current_index % hash_data->get_maximum_count()] == t_hash_data::k_hash_entry_invalid;
            if (!found_entry)
            {
                current_index++;
            }
        }
        return current_index % hash_data->get_maximum_count();
    }
};

template<typename t_type, long k_maximum_count, long k_key_a_multiplier, long k_key_b_multiplier, long k_key_c_multiplier>
class c_simple_hash_table : public c_static_hash_table_data<t_type, k_maximum_count>
{
public:
    typedef c_static_hash_table_data<t_type, k_maximum_count> t_hash_data;
    typedef c_static_hash_table<t_hash_data, k_key_a_multiplier, k_key_b_multiplier, k_key_c_multiplier> t_hash_table;

    void clear_all(void)
    {
        t_hash_data::clear_all();
    }

    long add_entry(long key_a, long key_b, long key_c)
    {
        return t_hash_table::add_entry(this, key_a, key_b, key_c);
    }

    void remove_entry(long index)
    {
        t_hash_table::remove_entry(this, index);
    }

    t_type * get_element(long index)
    {
        return t_hash_data::get_element(index);
    }

    void get_index_keys(long index, long * key_a, long * key_b, long * key_c)
    {
        typename t_hash_data::s_data * data = t_hash_data::get_data(index);
        *key_a = data->key_a;
        *key_b = data->key_b;
        *key_c = data->key_c;
    }

    long find_entry(long key_a, long key_b, long key_c) const
    {
        return t_hash_table::find_entry(this, key_a, key_b, key_c);
    }

    long iterator_next(long index)
    {
        return t_hash_table::iterator_next(this, index);
    }
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_HASH_TABLE_H__
