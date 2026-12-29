#ifndef __STATIC_HASH_TABLE_H__
#define __STATIC_HASH_TABLE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\static_hash_table.h"
#ifdef __STATIC_HASH_TABLE_DATA_H__
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/datatypes/static_hash_table.h"
#endif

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

    static long find_entry(t_hash_data const * hash_data, long key_a, long key_b, long key_c)
    {
        long const original_hash_index = calculate_hash(hash_data, key_a, key_b, key_c);
        long current_index = original_hash_index;
        long original_count = hash_data->get_hash_entry_count()[original_hash_index];
        assert_tag_debug_untracked_jul_11_2011(103, original_count<=hash_data->get_maximum_count());
        long result = k_hash_invalid;
        if (original_count > 0)
        {
            short const * original_hash_entry = hash_data->get_original_hash_entry();
            long entry_index;
            for (entry_index = 0; entry_index < hash_data->get_maximum_count(); entry_index++)
            {
                if (original_hash_entry[current_index] == original_hash_index)
                {
                    typename t_hash_data::s_data const * data = hash_data->get_data(current_index);
                    if (data->key_a == key_a && data->key_b == key_b && data->key_c == key_c)
                    {
                        result = current_index;
                        break;
                    }
                    original_count--;
                    if (original_count <= 0)
                    {
                        break;
                    }
                }
                current_index = (current_index + 1) % hash_data->get_maximum_count();
            }
            if (entry_index == hash_data->get_maximum_count())
            {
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
        }
        return result;
    }

    static long iterator_next(t_hash_data const * hash_data, long index)
    {
        if (hash_data->get_total_count() == 0)
        {
            index = k_hash_invalid;
        }
        else
        {
            bool keep_going = true;
            while (keep_going)
            {
                if (index == hash_data->get_maximum_count() - 1)
                {
                    keep_going = false;
                    index = k_hash_invalid;
                }
                else
                {
                    keep_going = hash_data->get_original_hash_entry()[++index] == t_hash_data::k_hash_entry_invalid;
                }
            }
        }
        return index;
    }

    static void remove_entry(t_hash_data * hash_data, long actual_hash_index)
    {
        hash_data->get_hash_entry_count()[hash_data->get_original_hash_entry()[actual_hash_index]]--;
        assert_tag_debug_untracked_jul_11_2011(85, hash_data->get_hash_entry_count()[hash_data->get_original_hash_entry()[actual_hash_index]]>=0);
        hash_data->get_original_hash_entry()[actual_hash_index] = t_hash_data::k_hash_entry_invalid;
        hash_data->decrement_total_count();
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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_HASH_TABLE_H__
