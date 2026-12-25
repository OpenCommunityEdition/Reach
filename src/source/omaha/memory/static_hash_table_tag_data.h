#ifndef __STATIC_HASH_TABLE_TAG_DATA_H__
#define __STATIC_HASH_TABLE_TAG_DATA_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_hash_table_tag_data.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_element>
class c_static_hash_table_tag_data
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
        assert_tag_debug_untracked_jul_11_2011(29, valid());
        assert_tag_debug_untracked_jul_11_2011(29, VALID_INDEX(index, data_block.count));
        return &static_cast<s_data *>(data_block.address)[index];
    }

    s_data const * get_data(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(30, valid());
        assert_tag_debug_untracked_jul_11_2011(30, VALID_INDEX(index, data_block.count));
        return &static_cast<s_data const *>(data_block.address)[index];
    }

    t_element * get_element(long index)
    {
        return &get_data(index)->element;
    }

    t_element const * get_element(long index) const
    {
        return &get_data(index)->element;
    }

    long get_total_count(void) const
    {
        return total_count;
    }

    void increment_total_count(void)
    {
        assert_tag_debug_untracked_jul_11_2011(35, valid());
        total_count++;
    }

    long get_maximum_count(void) const
    {
        return data_block.count;
    }

    short * get_hash_entry_count(void)
    {
        assert_tag_debug_untracked_jul_11_2011(38, valid());
        return static_cast<short *>(hash_entry_count_block.address);
    }

    short const * get_hash_entry_count(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(39, valid());
        return static_cast<short const *>(hash_entry_count_block.address);
    }

    short * get_original_hash_entry(void)
    {
        assert_tag_debug_untracked_jul_11_2011(41, valid());
        return static_cast<short *>(original_hash_enrty_block.address);
    }

    short const * get_original_hash_entry(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(42, valid());
        return static_cast<short const *>(original_hash_enrty_block.address);
    }

    bool valid(void) const
    {
        long total_count = this->total_count;
        long maximum_count = data_block.count;
        assert_tag_debug_untracked_jul_11_2011(52, VALID_COUNT(total_count, maximum_count));
        assert_tag_debug_untracked_jul_11_2011(53, data_block.count==hash_entry_count_block.count && data_block.count==original_hash_enrty_block.count);
        assert_tag_debug_untracked_jul_11_2011(55, maximum_count==0 || (hash_entry_count_block.address!=NULL&&original_hash_enrty_block.address&&data_block.address));
        return true;
    }

    void clear_all(void)
    {
        total_count = 0;
        tag_block_resize(&data_block, 0);
        tag_block_resize(&hash_entry_count_block, 0);
        tag_block_resize(&original_hash_enrty_block, 0);
    }

    void resize(long maximum_count)
    {
        clear_all();
        tag_block_resize(&data_block, maximum_count);
        tag_block_resize(&hash_entry_count_block, maximum_count);
        tag_block_resize(&original_hash_enrty_block, maximum_count);
        memset(get_original_hash_entry(), k_hash_entry_invalid, original_hash_enrty_block.count * sizeof(short));
    }

private:
    long total_count;
    s_tag_block data_block;
    s_tag_block hash_entry_count_block;
    s_tag_block original_hash_enrty_block;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_HASH_TABLE_TAG_DATA_H__
