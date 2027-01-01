/* ---------- headers */

#include "havok\hkbase\hkMemUtil.h"
#include "havok\hkbase\hkError.h"
#include <string.h>

/* ---------- constants */

#define HK_MEM_ASSERT(id, cond, line) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, ".\\Memory\\Util\\hkMemUtil.cpp", line)) \
                __debugbreak(); \
        } \
    } while (0)

/* ---------- private code */

template<unsigned N>
void memCopyBackwards(void * dst, void const * src, int nbytes)
{
    typedef unsigned long hkUlong;
    typedef typename hkMemCopyWord<N>::Type Word;
    HK_MEM_ASSERT(0x341ec349, dst != src, 17);
    HK_MEM_ASSERT(0x4543e434, (dst > src) || ((static_cast<char*>(dst)+nbytes) <= src), 18);
    HK_MEM_ASSERT(0x70ffeb38, N == 1 || ( ((hkUlong)dst & (N-1)) == 0 && ((hkUlong)src & (N-1)) == 0 && (nbytes & (N-1)) == 0 ), 20);

    for (unsigned count = nbytes, i = nbytes / N - 1; count >= N; count -= N, --i)
        static_cast<Word *>(dst)[i] = static_cast<Word const *>(src)[i];
}

/* ---------- public code */

void hkMemUtil::memCpy(void * dst, void const * src, int nbytes)
{
    memcpy(dst, src, nbytes);
}

void hkMemUtil::memSet(void * dst, int value, int nbytes)
{
    memset(dst, value, nbytes);
}

void hkMemUtil::memCpyBackwards(void * dst, void const * src, int nbytes)
{
    if ((nbytes & ~7) && !(nbytes & 7) && !(reinterpret_cast<unsigned long>(dst) & 7) && !(reinterpret_cast<unsigned long>(src) & 7))
    {
        memCopyBackwards<8>(dst, src, nbytes);
        dst = static_cast<char *>(dst) + (nbytes & ~7);
        src = static_cast<char const *>(src) + (nbytes & ~7);
        nbytes &= 7;
    }
    if ((nbytes & ~3) && !(nbytes & 3) && !(reinterpret_cast<unsigned long>(dst) & 3) && !(reinterpret_cast<unsigned long>(src) & 3))
    {
        memCopyBackwards<4>(dst, src, nbytes);
        dst = static_cast<char *>(dst) + (nbytes & ~3);
        src = static_cast<char const *>(src) + (nbytes & ~3);
        nbytes &= 3;
    }
    if ((nbytes & ~1) && !(nbytes & 1) && !(reinterpret_cast<unsigned long>(dst) & 1) && !(reinterpret_cast<unsigned long>(src) & 1))
    {
        memCopyBackwards<2>(dst, src, nbytes);
        dst = static_cast<char *>(dst) + (nbytes & ~1);
        src = static_cast<char const *>(src) + (nbytes & ~1);
        nbytes &= 1;
    }
    memCopyBackwards<1>(dst, src, nbytes);
}

void hkMemUtil::memMove(void * dst, void const * src, int nbytes)
{
    if (dst > src)
        memCpyBackwards(dst, src, nbytes);
    else if (dst < src)
        memCpy(dst, src, nbytes);
}
