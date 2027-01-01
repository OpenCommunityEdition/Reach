#pragma once
#ifndef __HKMEMUTIL_H__
#define __HKMEMUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<unsigned N> struct hkMemCopyWord;
template<> struct hkMemCopyWord<1> { typedef unsigned char Type; };
template<> struct hkMemCopyWord<2> { typedef unsigned short Type; };
template<> struct hkMemCopyWord<4> { typedef unsigned int Type; };
template<> struct hkMemCopyWord<8> { typedef unsigned __int64 Type; };

template<> struct hkMemCopyWord<16> { typedef unsigned __int64 Type; };

/* ---------- prototypes */

namespace hkMemUtil
{
    template<unsigned N> void memCpy(void * dst, void const * src, int nbytes);

    template<unsigned N>
    inline void memCpy(void * dst, void const * src, int nbytes)
    {
        if (dst == src)
        {
            __debugbreak();
        }
        typedef typename hkMemCopyWord<N>::Type Word;
        for (int count = 0, i = 0; count < nbytes; count += N, ++i)
        {
            static_cast<Word *>(dst)[i] = static_cast<Word const *>(src)[i];
        }
    }

    template<int Size, int Alignment> void memCpyOneAligned(void * dst, void const * src);
    template<int Size, int Alignment>
    inline void memCpyOneAligned(void * dst, void const * src)
    {
        typedef typename hkMemCopyWord<Alignment>::Type Word;
        unsigned int i = 0;
        do
        {
            static_cast<Word *>(dst)[i] = static_cast<Word const *>(src)[i];
            ++i;
        } while (i < Size / sizeof(Word));
    }

    void memCpy(void * dst, void const * src, int nbytes);
    void memSet(void * dst, int value, int nbytes);
    void memCpyBackwards(void * dst, void const * src, int nbytes);
    void memMove(void * dst, void const * src, int nbytes);
}

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMUTIL_H__

