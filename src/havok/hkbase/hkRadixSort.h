#pragma once
#ifndef __HKRADIXSORT_H__
#define __HKRADIXSORT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */
class hkRadixSort
{
public:
    struct SortData16
    {
        unsigned short m_key;
        unsigned short m_userData;
    };

    struct SortData32
    {
        unsigned int m_key;
        unsigned int m_userData;
    };

    static void sort16(SortData16 * data, int numObjects, SortData16 * buffer);
    static void sort32(SortData32 * data, int numObjects, SortData32 * buffer);
};

template<typename T>
inline T const * hkAddByteOffsetConst(T const * ptr, long offset)
{
    return reinterpret_cast<T const *>(reinterpret_cast<char const *>(ptr) + offset);
}


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRADIXSORT_H__

