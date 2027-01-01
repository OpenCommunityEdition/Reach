/* ---------- headers */

#include "havok\hkbase\hkRadixSort.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkString.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Algorithm\\Sort\\hkRadixSort.cpp"

/* ---------- public code */

void hkRadixSort::sort16(SortData16 * data, int numObjects, SortData16 * buffer)
{
    const int increment = 4;
    if (!((numObjects & (increment-1)) == 0))
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "(numObjects & (increment-1)) == 0" << "\n";
        ostr << "You can only sort an array with a multiple of 4 size";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0e591df, buf, __FILE_HAVOK__, 32))
            __debugbreak();
    }

    __declspec(align(16)) int frequency0[256];
    __declspec(align(16)) int binSize1[256];
    __declspec(align(16)) SortData16 * starts0[256];
    __declspec(align(16)) SortData16 * start1[256];
    hkString::memClear16(frequency0, 64);
    hkString::memClear16(binSize1, 64);

    {
        SortData16 const * src = data;
        SortData16 const * dst = buffer;
        for (int i = 0; i < numObjects; i += increment)
        {
#define HK_COUNT_KEYS(lane) \
            { \
                int idx0 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[1]; \
                int idx1 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[0]; \
                int count0 = frequency0[idx0]; \
                int total1 = binSize1[idx1]; \
                ++count0; \
                ++total1; \
                frequency0[idx0] = count0; \
                binSize1[idx1] = total1; \
            }
            HK_COUNT_KEYS(0)
            hkMath::prefetch128(hkAddByteOffsetConst(src, 1024));
            HK_COUNT_KEYS(1)
            hkMath::prefetch128(hkAddByteOffsetConst(dst, 1024));
            HK_COUNT_KEYS(2)
            HK_COUNT_KEYS(3)
#undef HK_COUNT_KEYS
            src += increment;
            dst += increment;
        }
    }

    {
        SortData16 * src = data;
        SortData16 * dst = buffer;
        starts0[0] = dst;
        start1[0] = src;
        for (int i = 1; i < 256; ++i)
        {
            starts0[i] = starts0[i-1] + frequency0[i-1];
            start1[i] = start1[i-1] + binSize1[i-1];
        }
    }

#define HK_SCATTER(index, byteIndex, bins) \
    { \
        int key = reinterpret_cast<unsigned char const *>(&input[index].m_key)[byteIndex]; \
        *bins[key] = input[index]; \
        ++bins[key]; \
    }
    {
        SortData16 const * input = data;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 1, starts0)
            HK_SCATTER(i + 1, 1, starts0)
            HK_SCATTER(i + 2, 1, starts0)
            HK_SCATTER(i + 3, 1, starts0)
        }
    }
    {
        SortData16 const * input = buffer;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 0, start1)
            HK_SCATTER(i + 1, 0, start1)
            HK_SCATTER(i + 2, 0, start1)
            HK_SCATTER(i + 3, 0, start1)
        }
    }
#undef HK_SCATTER

    for (int i = 0; i < numObjects - 1; ++i)
    {
        if (!(data[i].m_key <= data[i+1].m_key))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x23502af3, "data[i].m_key <= data[i+1].m_key", __FILE_HAVOK__, 112))
                __debugbreak();
        }
    }
}

void hkRadixSort::sort32(SortData32 * data, int numObjects, SortData32 * buffer)
{
    const int increment = 4;
    if (!((numObjects & (increment-1)) == 0))
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "(numObjects & (increment-1)) == 0" << "\n";
        ostr << "You can only sort an array with a multiple of 4 size";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0e591de, buf, __FILE_HAVOK__, 122))
            __debugbreak();
    }

    __declspec(align(16)) int frequency0[256];
    __declspec(align(16)) int binSize1[256];
    __declspec(align(16)) int frequency2[256];
    __declspec(align(16)) int byteCount3[256];
    __declspec(align(16)) SortData32 * starts0[256];
    __declspec(align(16)) SortData32 * start1[256];
    __declspec(align(16)) SortData32 * start2[256];
    __declspec(align(16)) SortData32 * ptr3[256];
    hkString::memClear16(frequency0, 64);
    hkString::memClear16(binSize1, 64);
    hkString::memClear16(frequency2, 64);
    hkString::memClear16(byteCount3, 64);

    {
        SortData32 const * src = data;
        SortData32 const * dst = buffer;
        for (int i = 0; i < numObjects; i += increment)
        {
#define HK_COUNT_KEYS(lane) \
            { \
                int idx0 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[3]; \
                int idx1 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[2]; \
                int byteIndex2 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[1]; \
                int byteIndex3 = reinterpret_cast<unsigned char const *>(&src[lane].m_key)[0]; \
                int count0 = frequency0[idx0]; \
                int total1 = binSize1[idx1]; \
                int value2 = frequency2[byteIndex2]; \
                int value3 = byteCount3[byteIndex3]; \
                ++count0; \
                ++total1; \
                ++value2; \
                ++value3; \
                frequency0[idx0] = count0; \
                binSize1[idx1] = total1; \
                frequency2[byteIndex2] = value2; \
                byteCount3[byteIndex3] = value3; \
            }
            HK_COUNT_KEYS(0)
            hkMath::prefetch128(hkAddByteOffsetConst(src, 1024));
            HK_COUNT_KEYS(1)
            hkMath::prefetch128(hkAddByteOffsetConst(dst, 1024));
            HK_COUNT_KEYS(2)
            HK_COUNT_KEYS(3)
#undef HK_COUNT_KEYS
            src += increment;
            dst += increment;
        }
    }

    {
        SortData32 * src = data;
        SortData32 * dst = buffer;
        starts0[0] = dst;
        start1[0] = src;
        start2[0] = dst;
        ptr3[0] = src;
        for (int i = 1; i < 256; ++i)
        {
            starts0[i] = starts0[i-1] + frequency0[i-1];
            start1[i] = start1[i-1] + binSize1[i-1];
            start2[i] = start2[i-1] + frequency2[i-1];
            ptr3[i] = ptr3[i-1] + byteCount3[i-1];
        }
    }

#define HK_SCATTER(index, byteIndex, bins) \
    { \
        int key = reinterpret_cast<unsigned char const *>(&input[index].m_key)[byteIndex]; \
        *bins[key] = input[index]; \
        ++bins[key]; \
    }
    {
        SortData32 const * input = data;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 3, starts0)
            HK_SCATTER(i + 1, 3, starts0)
            HK_SCATTER(i + 2, 3, starts0)
            HK_SCATTER(i + 3, 3, starts0)
        }
    }
    {
        SortData32 const * input = buffer;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 2, start1)
            HK_SCATTER(i + 1, 2, start1)
            HK_SCATTER(i + 2, 2, start1)
            HK_SCATTER(i + 3, 2, start1)
        }
    }
    {
        SortData32 const * input = data;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 1, start2)
            HK_SCATTER(i + 1, 1, start2)
            HK_SCATTER(i + 2, 1, start2)
            HK_SCATTER(i + 3, 1, start2)
        }
    }
    {
        SortData32 const * input = buffer;
        for (int i = 0; i < numObjects; i += increment)
        {
            HK_SCATTER(i + 0, 0, ptr3)
            HK_SCATTER(i + 1, 0, ptr3)
            HK_SCATTER(i + 2, 0, ptr3)
            HK_SCATTER(i + 3, 0, ptr3)
        }
    }
#undef HK_SCATTER

    for (int i = 0; i < numObjects - 1; ++i)
    {
        if (!(data[i].m_key <= data[i+1].m_key))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x23502af3, "data[i].m_key <= data[i+1].m_key", __FILE_HAVOK__, 241))
                __debugbreak();
        }
    }
}
