/* ---------- headers */

#include "omaha\memory\static_arrays.h"

#include "omaha\cseries\cseries.h"

extern long int_max(long a, int b);

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_arrays.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

template<typename t_enum, typename t_storage, t_enum t_maximum_count>
void c_flags_test_helper(void);

template<typename t_flags>
void test_left_shift(long first_bit, long last_bit, long shift);

template<typename t_flags>
void test_right_shift(long first_bit, long last_bit, long shift);

void c_flags_test(void);
void flags_shifting_test(void);
void flags_test(void);
void static_arrays_test(void);

/* ---------- globals */

/* ---------- public code */

template<typename t_enum, typename t_storage, t_enum t_maximum_count>
void c_flags_test_helper(void)
{
    c_flags<t_enum, t_storage, t_maximum_count> flags;
#line 17
    assert_tag_debug_untracked_jul_11_2011(17, flags.is_clear());
#line 18
    assert_tag_debug_untracked_jul_11_2011(18, flags.valid());
    for (t_enum flag_index = 0; flag_index < t_maximum_count; flag_index++)
    {
#line 21
        assert_tag_debug_untracked_jul_11_2011(21, !flags.test(flag_index));
        flags.set(flag_index, true);
#line 23
        assert_tag_debug_untracked_jul_11_2011(23, flags.test(flag_index));
    }
#line 25
    assert_tag_debug_untracked_jul_11_2011(25, flags.valid());
#line 26
    assert_tag_debug_untracked_jul_11_2011(26, flags.count_set()==t_maximum_count);

    if (t_maximum_count < sizeof(t_storage) * 8)
    {
        flags.set_really_unsafe(static_cast<t_storage>(-1));
#line 30
        assert_tag_debug_untracked_jul_11_2011(30, !flags.valid());
    }

    flags.clear();
#line 33
    assert_tag_debug_untracked_jul_11_2011(33, flags.is_clear());
#line 34
    assert_tag_debug_untracked_jul_11_2011(34, flags.valid());
    for (long flag_index = 0; flag_index < t_maximum_count; flag_index++)
    {
#line 37
        assert_tag_debug_untracked_jul_11_2011(37, !flags.test(flag_index));
    }
}

void c_flags_test(void)
{
    c_flags_test_helper<long, unsigned long, 7>();
    c_flags_test_helper<long, unsigned long, 8>();
    c_flags_test_helper<long, unsigned long, 9>();
    c_flags_test_helper<long, unsigned long, 16>();
    c_flags_test_helper<long, unsigned long, 17>();
    c_flags_test_helper<long, unsigned long, 31>();
    c_flags_test_helper<long, unsigned long, 32>();
    c_flags_test_helper<__int64, unsigned __int64, 16>();
    c_flags_test_helper<__int64, unsigned __int64, 17>();
    c_flags_test_helper<__int64, unsigned __int64, 32>();
    c_flags_test_helper<__int64, unsigned __int64, 33>();
    c_flags_test_helper<__int64, unsigned __int64, 63>();
    c_flags_test_helper<__int64, unsigned __int64, 64>();
}

template<typename t_flags>
void test_left_shift(long first_bit, long last_bit, long shift)
{
    t_flags flags;
    flags.clear();
    flags.set_range(first_bit, last_bit, true);
    flags <<= shift;

    {
        t_flags flags_post_shift_test;
        long shifted_first = first_bit + shift;
        long shifted_last = int_min<long>(last_bit + shift, t_flags::k_maximum_count - 1);
        if (shifted_first < t_flags::k_maximum_count)
        {
            flags_post_shift_test.set_range(shifted_first, shifted_last, true);
        }
#line 85
        assert_tag_debug_untracked_jul_11_2011(85, flags == flags_post_shift_test);
    }
}

template<typename t_flags>
void test_right_shift(long first_bit, long last_bit, long shift)
{
    t_flags flags;
    flags.clear();
    flags.set_range(first_bit, last_bit, true);
    flags >>= shift;

    {
        t_flags flags_post_shift_test;
        long shifted_first = int_max(first_bit - shift, 0);
        long shifted_last = last_bit - shift;
        if (shifted_last >= 0)
        {
            flags_post_shift_test.set_range(shifted_first, shifted_last, true);
        }
#line 112
        assert_tag_debug_untracked_jul_11_2011(112, flags == flags_post_shift_test);
    }
}

void flags_shifting_test(void)
{
    test_left_shift<c_flags<long, unsigned long, 32> >(8, 16, 4);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 31, 0);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 31, 1);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 31, 31);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 31, 32);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 1, 31);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 1, 32);
    test_left_shift<c_flags<long, unsigned long, 32> >(0, 1, 0);
    test_left_shift<c_flags<long, unsigned __int64, 48> >(0, 32, 32);
    test_left_shift<c_flags<long, unsigned __int64, 48> >(0, 32, 20);
    test_left_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 0);
    test_left_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 1);
    test_left_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 63);
    test_left_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 64);
    test_left_shift<c_flags<long, unsigned __int64, 64> >(0, 7, 56);

    test_right_shift<c_flags<long, unsigned long, 32> >(8, 16, 4);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 31, 0);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 31, 1);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 31, 31);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 31, 32);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 1, 31);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 1, 32);
    test_right_shift<c_flags<long, unsigned long, 32> >(0, 1, 0);
    test_right_shift<c_flags<long, unsigned __int64, 48> >(0, 32, 32);
    test_right_shift<c_flags<long, unsigned __int64, 48> >(0, 32, 20);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 0);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 1);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 63);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(0, 63, 64);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(0, 7, 56);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(62, 63, 0);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(62, 63, 1);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(62, 63, 62);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(62, 63, 63);
    test_right_shift<c_flags<long, unsigned __int64, 64> >(62, 63, 64);

    test_left_shift<c_big_flags<32> >(8, 16, 4);
    test_left_shift<c_big_flags<32> >(0, 31, 0);
    test_left_shift<c_big_flags<32> >(0, 31, 1);
    test_left_shift<c_big_flags<32> >(0, 31, 31);
    test_left_shift<c_big_flags<32> >(0, 31, 32);
    test_left_shift<c_big_flags<32> >(0, 1, 31);
    test_left_shift<c_big_flags<32> >(0, 1, 32);
    test_left_shift<c_big_flags<32> >(0, 1, 0);
    test_left_shift<c_big_flags<48> >(0, 32, 32);
    test_left_shift<c_big_flags<48> >(0, 32, 20);
    test_left_shift<c_big_flags<64> >(0, 63, 0);
    test_left_shift<c_big_flags<64> >(0, 63, 1);
    test_left_shift<c_big_flags<64> >(0, 63, 63);
    test_left_shift<c_big_flags<64> >(0, 63, 64);
    test_left_shift<c_big_flags<64> >(0, 7, 56);
    test_left_shift<c_big_flags<1000> >(512, 999, 200);
    test_left_shift<c_big_flags<1000> >(512, 999, 200);
    test_left_shift<c_big_flags<1000> >(512, 999, 200);

    test_right_shift<c_big_flags<32> >(8, 16, 4);
    test_right_shift<c_big_flags<32> >(0, 31, 0);
    test_right_shift<c_big_flags<32> >(0, 31, 1);
    test_right_shift<c_big_flags<32> >(0, 31, 31);
    test_right_shift<c_big_flags<32> >(0, 31, 32);
    test_right_shift<c_big_flags<32> >(0, 1, 31);
    test_right_shift<c_big_flags<32> >(0, 1, 32);
    test_right_shift<c_big_flags<32> >(0, 1, 0);
    test_right_shift<c_big_flags<48> >(0, 32, 32);
    test_right_shift<c_big_flags<48> >(0, 32, 20);
    test_right_shift<c_big_flags<64> >(0, 63, 0);
    test_right_shift<c_big_flags<64> >(0, 63, 1);
    test_right_shift<c_big_flags<64> >(0, 63, 63);
    test_right_shift<c_big_flags<64> >(0, 63, 64);
    test_right_shift<c_big_flags<64> >(0, 7, 56);
    test_right_shift<c_big_flags<64> >(62, 63, 0);
    test_right_shift<c_big_flags<64> >(62, 63, 1);
    test_right_shift<c_big_flags<64> >(62, 63, 62);
    test_right_shift<c_big_flags<64> >(62, 63, 63);
    test_right_shift<c_big_flags<64> >(62, 63, 64);
    test_right_shift<c_big_flags<1000> >(250, 350, 100);
    test_right_shift<c_big_flags<1000> >(250, 250, 200);
    test_right_shift<c_big_flags<1000> >(512, 999, 200);
}

void flags_test(void)
{
    c_flags_test();
    flags_shifting_test();
}

void static_arrays_test(void)
{
    flags_test();
}

/* ---------- private code */
