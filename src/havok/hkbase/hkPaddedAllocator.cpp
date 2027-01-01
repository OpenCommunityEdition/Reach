/* ---------- headers */

#include "havok\hkbase\hkPaddedAllocator.h"

#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkRadixSort.h"
#include "havok\hkbase\hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkPaddedAllocator::Cinfo::Cinfo()
    : m_numQuads(1)
    , m_padValue(0x7ffdadad)
    , m_allocValue(0x7ffa110c)
    , m_freeValue(0x7fffefef)
{
}

hkPaddedAllocator::hkPaddedAllocator()
    : m_allocator(0)
{
}

void hkPaddedAllocator::init(hkMemoryAllocator * allocator, Cinfo * info)
{
    m_allocator = allocator;
    Cinfo defaults;
    m_info = info ? *info : defaults;
}

void hkPaddedAllocator::quit()
{
    m_allocator = 0;
}

void * hkPaddedAllocator::blockAlloc(int numBytes)
{
    numBytes = (numBytes + 15) & ~15;
    int padSize = m_info.m_numQuads * 16;
    void * block = m_allocator->blockAlloc(numBytes + 2 * padSize);
    hkString::memSet4(block, m_info.m_padValue, padSize / sizeof(int));
    hkString::memSet4(hkAddByteOffset(block, padSize), m_info.m_allocValue, numBytes / sizeof(int));
    hkString::memSet4(hkAddByteOffset(block, padSize + numBytes), m_info.m_padValue, padSize / sizeof(int));
    return hkAddByteOffset(block, padSize);
}

void hkPaddedAllocator::blockFree(void * p, int numBytes)
{
    int padding = m_info.m_numQuads * 16;
    int paddedSize = (numBytes + 15) & ~15;
    unsigned int * start = static_cast<unsigned int *>(hkAddByteOffset(p, -padding));
    unsigned int * end = static_cast<unsigned int *>(hkAddByteOffset(p, paddedSize));
    for (int i = 0; i < m_info.m_numQuads * 4; ++i)
    {
        if (start[i] != m_info.m_padValue)
            __debugbreak();
        if (end[i] != m_info.m_padValue)
            __debugbreak();
    }

    {
        unsigned int pattern = m_info.m_allocValue;
        unsigned char * bytes = static_cast<unsigned char *>(p);
        for (int i = numBytes; i < paddedSize; ++i)
        {
            if (bytes[i] != reinterpret_cast<unsigned char *>(&pattern)[i & 3])
                __debugbreak();
        }
    }

    hkString::memSet4(start, m_info.m_freeValue, m_info.m_numQuads * 8);
    m_allocator->blockFree(start, paddedSize + 2 * padding);
}

int hkPaddedAllocator::isOk(void const * p, int numBytes) const
{
    int padding = m_info.m_numQuads * 16;
    int paddedSize = (numBytes + 15) & ~15;
    unsigned int const * start = static_cast<unsigned int const *>(hkAddByteOffsetConst(p, -padding));
    unsigned int const * end = static_cast<unsigned int const *>(hkAddByteOffsetConst(p, paddedSize));
    for (int i = 0; i < m_info.m_numQuads * 4; ++i)
    {
        if (start[i] != m_info.m_padValue)
            return 0;
        if (end[i] != m_info.m_padValue)
            return 0;
    }

    {
        unsigned int pattern = m_info.m_allocValue;
        unsigned char const * bytes = static_cast<unsigned char const *>(p);
        for (int i = numBytes; i < paddedSize; ++i)
        {
            if (bytes[i] != reinterpret_cast<unsigned char *>(&pattern)[i & 3])
                return 0;
        }
    }
    return 1;
}

void hkPaddedAllocator::getMemoryStatistics(MemoryStatistics & stats)
{
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "hkPaddedAllocator does not support getMemoryStatistics(), data will be wrong";
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xf0345465, buf,
            ".\\Memory\\Allocator\\Checking\\hkPaddedAllocator.cpp", 108);
    }
    m_allocator->getMemoryStatistics(stats);
}

int hkPaddedAllocator::getAllocatedSize(void const * p, int numBytes)
{
    return m_allocator->getAllocatedSize(p, numBytes);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkPaddedAllocator::`RTTI Complete Object Locator'; // "??_R4hkPaddedAllocator@@6B@"
// hkPaddedAllocator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkPaddedAllocator@@8"
// hkPaddedAllocator::`RTTI Base Class Array'; // "??_R2hkPaddedAllocator@@8"
// hkPaddedAllocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkPaddedAllocator@@8"
// class hkPaddedAllocator::`RTTI Type Descriptor'; // "??_R0?AVhkPaddedAllocator@@@8"

// public: hkPaddedAllocator::hkPaddedAllocator(void);
// public: void hkPaddedAllocator::init(class hkMemoryAllocator *, struct hkPaddedAllocator::Cinfo *);
// public: void hkPaddedAllocator::quit(void);
// public: virtual void * hkPaddedAllocator::blockAlloc(int);
// public: virtual void hkPaddedAllocator::blockFree(void *, int);
// public: int hkPaddedAllocator::isOk(void const *, int) const;
// public: virtual void hkPaddedAllocator::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &);
// public: virtual int hkPaddedAllocator::getAllocatedSize(void const *, int);
// public: hkPaddedAllocator::Cinfo::Cinfo(void);
// merged_83F09AF8;

//public: hkPaddedAllocator::hkPaddedAllocator(void)
//{
//    mangled_ppc("??0hkPaddedAllocator@@QAA@XZ");
//};

//public: void hkPaddedAllocator::init(class hkMemoryAllocator *, struct hkPaddedAllocator::Cinfo *)
//{
//    mangled_ppc("?init@hkPaddedAllocator@@QAAXPAVhkMemoryAllocator@@PAUCinfo@1@@Z");
//};

//public: void hkPaddedAllocator::quit(void)
//{
//    mangled_ppc("?quit@hkPaddedAllocator@@QAAXXZ");
//};

//public: virtual void * hkPaddedAllocator::blockAlloc(int)
//{
//    mangled_ppc("?blockAlloc@hkPaddedAllocator@@UAAPAXH@Z");
//};

//public: virtual void hkPaddedAllocator::blockFree(void *, int)
//{
//    mangled_ppc("?blockFree@hkPaddedAllocator@@UAAXPAXH@Z");
//};

//public: int hkPaddedAllocator::isOk(void const *, int) const
//{
//    mangled_ppc("?isOk@hkPaddedAllocator@@QBAHPBXH@Z");
//};

//public: virtual void hkPaddedAllocator::getMemoryStatistics(struct hkMemoryAllocator::MemoryStatistics &)
//{
//    mangled_ppc("?getMemoryStatistics@hkPaddedAllocator@@UAAXAAUMemoryStatistics@hkMemoryAllocator@@@Z");
//};

//public: virtual int hkPaddedAllocator::getAllocatedSize(void const *, int)
//{
//    mangled_ppc("?getAllocatedSize@hkPaddedAllocator@@UAAHPBXH@Z");
//};

//public: hkPaddedAllocator::Cinfo::Cinfo(void)
//{
//    mangled_ppc("??0Cinfo@hkPaddedAllocator@@QAA@XZ");
//};

//merged_83F09AF8
//{
//    mangled_ppc("merged_83F09AF8");
//};

