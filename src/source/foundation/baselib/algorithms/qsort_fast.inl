#pragma once
#ifndef __QSORT_FAST_INL__
#define __QSORT_FAST_INL__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/algorithms/qsort_fast.inl"

/* ---------- public code */

template<typename t_element>
void qsort_elements_fast_inlined(t_element * base, long count, void * userdata)
{
    t_element * lo;
    t_element * hi;
    t_element * mid;
    t_element * loguy;
    t_element * higuy;
    t_element * lostk[30];
    t_element * histk[30];
    long stkptr;
    long size;

    if (count < 2)
    {
        return;
    }
    else
    {
        stkptr = 0;
        lo = base;
        hi = base + (count - 1);

    recurse:
        size = static_cast<long>(hi - lo) + 1;
        if (size <= 8)
        {
            t_element * short_lo = lo;
            t_element * short_hi = hi;
            t_element * max;
            t_element * p;
            while (short_hi > short_lo)
            {
                max = short_lo;
                for (p = short_lo + 1; p <= short_hi; p++)
                {
                    if (t_element::compare(p, max))
                    {
                        max = p;
                    }
                }
                t_element::swap(max, short_hi, userdata);
                short_hi--;
            }
        }
        else
        {
            mid = lo + (size / 2);
            t_element::swap(mid, lo, userdata);
            loguy = lo;
            higuy = hi + 1;
            for (;;)
            {
                do
                {
                    loguy++;
                }
                while (loguy <= hi && !t_element::compare(loguy, lo));

                do
                {
                    higuy--;
                }
                while (higuy > lo && !t_element::compare(lo, higuy));

                if (higuy < loguy)
                {
                    break;
                }
                t_element::swap(loguy, higuy, userdata);
            }
            t_element::swap(lo, higuy, userdata);

            if (higuy - 1 - lo >= hi - loguy)
            {
                if (lo + 1 < higuy)
                {
                    lostk[stkptr] = lo;
                    histk[stkptr] = higuy - 1;
                    stkptr++;
                }
                if (loguy < hi)
                {
                    lo = loguy;
                    goto recurse;
                }
            }
            else
            {
                if (loguy < hi)
                {
                    lostk[stkptr] = loguy;
                    histk[stkptr] = hi;
                    stkptr++;
                }
                if (lo + 1 < higuy)
                {
                    hi = higuy - 1;
                    goto recurse;
                }
            }
        }

        stkptr--;
        if (stkptr >= 0)
        {
            lo = lostk[stkptr];
            hi = histk[stkptr];
            goto recurse;
        }

        for (long index = 0; index < count - 1; index++)
        {
            assert_tag_debug_untracked_jul_11_2011(200, !t_element::compare(&base[index], &base[index + 1]));
        }
    }
}

template<typename t_element>
void qsort_elements_fast(t_element * base, long count, void * userdata)
{
    qsort_elements_fast_inlined(base, count, userdata);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __QSORT_FAST_INL__
