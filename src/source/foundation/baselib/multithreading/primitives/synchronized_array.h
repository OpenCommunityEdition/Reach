#ifndef __SYNCHRONIZED_ARRAY_H__
#define __SYNCHRONIZED_ARRAY_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/multithreading/primitives/synchronized_array.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_synchronized_int32_array
{
public:
    c_synchronized_int32_array(void)
    {
        set_array(0);
    }

    c_synchronized_int32 & get_member(long index)
    {
        assert_tag_debug_untracked_jul_11_2011(32, VALID_INDEX(index, k_maximum_count));
        return m_members[index];
    }

    c_synchronized_int32 const & get_member_const(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(38, VALID_INDEX(index, k_maximum_count));
        return m_members[index];
    }

    void set_array(long value)
    {
        for (long index = 0; index < k_maximum_count; index++)
        {
            m_members[index].set(value);
        }
    }

private:
    c_synchronized_int32 m_members[k_maximum_count];
};

template<long k_bit_count>
class c_synchronized_bitvector
{
public:
    void clear(void)
    {
        m_words.set_array(0);
    }

    bool test_bit(long bit_index) const
    {
        long word_index = bit_index >> 5;
        unsigned long word_bit = bit_index & 0x1F;
        long word = m_words.get_member_const(word_index).peek();
        return (word & (1 << word_bit)) != 0;
    }

    void set_bit(long bit_index, bool value)
    {
        long word_index = bit_index >> 5;
        long bit_offset = bit_index & 0x1F;
        {
            c_synchronized_int32 & member = m_words.get_member(word_index);
            if (value)
            {
                member |= (1 << bit_offset);
            }
            else
            {
                member &= ~(1 << bit_offset);
            }
        }
    }

private:
    c_synchronized_int32_array<(k_bit_count + 31) / 32> m_words;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SYNCHRONIZED_ARRAY_H__

