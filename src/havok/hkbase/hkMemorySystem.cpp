#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkbase\hkMemorySystem.h"

#include "havok\hkbase\hkArrayInline.h"
#include "havok\hkbase\hkThreadMemory.h"
#include "havok\hkbase\hkMath.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkMemorySystem * hkMemorySystem::s_instance = 0;

hkMemorySystem::FrameInfo::FrameInfo()
    : m_stackSize(200 * 1024)
    , m_solverBufferSize(6 * 1024 * 1024)
{
}

void hkMemorySystem::replaceInstance(hkMemorySystem * instance)
{
    s_instance = instance;
}

hkMemorySystem & hkMemorySystem::getInstance()
{
    return *s_instance;
}

hkMemorySystem * hkMemorySystem::getInstancePtr()
{
    return s_instance;
}

hkMemorySystem::~hkMemorySystem()
{
}

void printDetailedStatistics(char const * name, hkOstream & stream,
    hkMemoryAllocator::MemoryStatistics & stats, unsigned int softLimit)
{
    unsigned int total = hkMath::max2(stats.m_allocated, stats.m_inUse);
    int overhead = total - stats.m_inUse - stats.m_available;
    float scale = float(overhead) / (stats.m_inUse + stats.m_available);
    if (softLimit == 0 || softLimit == 0x7fffffff)
        softLimit = total;
    float fraction;
    unsigned int reservedSize;
    {
        unsigned int available = static_cast<unsigned int>((1.0f - scale) * softLimit);
        reservedSize = total - softLimit;
        fraction = 100.0f / hkMath::min2(softLimit, available);

        stream.printf("\t%s:\n", name);
        stream.printf("            totalSize:   %10i\n", total);
        if (softLimit < total)
        {
            stream.printf("\n            - reserved:  %10i (%4.1f%%)\n", reservedSize, 100.0f * reservedSize / available);
            stream.printf("            = softlimit: %10i\n", softLimit);
        }
        stream.printf("            - overhead:  %10i (%4.1f%%)\n", overhead, 100.0f * overhead / softLimit);
        stream.printf("            = available: %10i\n", available);
    }
    stream.printf("              used:      %10i (%4.1f%%)\n", stats.m_inUse, stats.m_inUse * fraction);
    stream.printf("              free:      %10i (%4.1f%%)\n", stats.m_available, stats.m_available * fraction);
    stream.printf("              peak:      %10i (%4.1f%%)\n\n", stats.m_peakInUse, stats.m_peakInUse * fraction);
}

void hkMemorySystem::_printStatistics(hkOstream & stream, _PrintStatisticsInput const & input)
{
    hkMemoryAllocator::MemoryStatistics stats;
    unsigned int total;
    {
        hkMemoryAllocator * heap = input.m_heap;
        heap->getMemoryStatistics(stats);
        total = stats.m_inUse;
    }
    printDetailedStatistics("Heap", stream, stats, input.m_softLimit);

    {
        stream.printf("\tThreadMemory (=CachedHeapMemory)\n");
        unsigned int total = 0;
        for (int i = 0; i < input.m_threads.getSize(); ++i)
        {
            unsigned int size = input.m_threads[i]->getCachedSizeUnchecked();
            if (size > 0)
            {
                stream.printf("            Thread %i  size %10i\n", i, size);
                total += size;
            }
        }
        stream.printf("            = total %i\n\n", total);
    }

    {
        stream.printf("\tStackMemory\n");
        int total = 0;
        for (int i = 0; i < input.m_stacks.getSize(); ++i)
        {
            int size;
            int stackUsed;
            {
                hkStackMemory * stack = input.m_stacks[i];
                size = hkGetByteOffset(stack->getStackStart(), stack->getStackEnd());
                total += size;
                stackUsed = size - stack->getFreeStackSize();
            }
            stream.printf("            Thread %i  size %10i      used:    %6i (%4.1f%%)\n",
                i, size, stackUsed, 100.0f * stackUsed / size);
        }
        if (input.m_stacks.isEmpty())
            total = input.m_stackSize;
        stream.printf("            = total %i\n\n", total);
    }

    hkMemoryRouter::getInstance().solver().getMemoryStatistics(stats);
    stream.printf("\t%s:\n", "Solver");
    stream.printf("            totalSize:   %10i\n", stats.m_allocated);
    stream.printf("              peak:      %10i (%4.1f%%)\n\n", stats.m_peakInUse,
        100.0f * stats.m_peakInUse / stats.m_allocated);

    {
        hkMemoryAllocator & debug = hkMemoryRouter::getInstance().debug();
        debug.getMemoryStatistics(stats);
        if (total == stats.m_inUse)
            stream.printf("\tDebugMem: Not used.\n\n");
        else
            printDetailedStatistics("DebugMem", stream, stats, 0x7fffffff);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static unsigned int const hkMemChunk::PINUSE_BIT; // "?PINUSE_BIT@hkMemChunk@@2IB"
// public: static unsigned int const hkMemChunk::CINUSE_BIT; // "?CINUSE_BIT@hkMemChunk@@2IB"
// public: static unsigned int const hkMemChunk::INUSE_BITS; // "?INUSE_BITS@hkMemChunk@@2IB"
// public: static unsigned int const hkMemChunk::ALIGN; // "?ALIGN@hkMemChunk@@2IB"
// public: static unsigned int const hkMemChunk::ALIGN_MASK; // "?ALIGN_MASK@hkMemChunk@@2IB"
// public: static unsigned int const hkMemChunk::PAYLOAD_OFFSET; // "?PAYLOAD_OFFSET@hkMemChunk@@2IB"
// protected: static unsigned int const hkLargeBlockAllocator::NTREEBINS; // "?NTREEBINS@hkLargeBlockAllocator@@1IB"
// protected: static unsigned int const hkLargeBlockAllocator::TREEBIN_SHIFT; // "?TREEBIN_SHIFT@hkLargeBlockAllocator@@1IB"
// protected: static unsigned int const hkLargeBlockAllocator::MIN_LARGE_SIZE; // "?MIN_LARGE_SIZE@hkLargeBlockAllocator@@1IB"
// protected: static unsigned int const hkLargeBlockAllocator::SIZE_T_BITSIZE; // "?SIZE_T_BITSIZE@hkLargeBlockAllocator@@1IB"
// const hkMemorySystem::`RTTI Complete Object Locator'; // "??_R4hkMemorySystem@@6B@"
// hkMemorySystem::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMemorySystem@@8"
// hkMemorySystem::`RTTI Base Class Array'; // "??_R2hkMemorySystem@@8"
// hkMemorySystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMemorySystem@@8"
// class hkMemorySystem::`RTTI Type Descriptor'; // "??_R0?AVhkMemorySystem@@@8"
// protected: static class hkMemorySystem *hkMemorySystem::s_instance; // "?s_instance@hkMemorySystem@@1PAV1@A"

// public: hkMemorySystem::FrameInfo::FrameInfo(void);
// public: static void hkMemorySystem::replaceInstance(class hkMemorySystem *);
// public: static class hkMemorySystem & hkMemorySystem::getInstance(void);
// public: static class hkMemorySystem * hkMemorySystem::getInstancePtr(void);
// public: virtual hkMemorySystem::~hkMemorySystem(void);
// protected: void hkMemorySystem::_printStatistics(class hkOstream &, struct hkMemorySystem::_PrintStatisticsInput const &);
// void printDetailedStatistics(char const *, class hkOstream &, struct hkMemoryAllocator::MemoryStatistics &, unsigned int);
// public: void const * hkStackMemory::getStackEnd(void);
// public: class hkMemoryAllocator & hkMemoryRouter::solver(void);
// public: class hkThreadMemory *const & hkArrayBase<class hkThreadMemory *>::operator[](int) const;
// public: int hkArrayBase<class hkThreadMemory *>::getSize(void) const;
// public: struct hkStackMemory *const & hkArrayBase<struct hkStackMemory *>::operator[](int) const;
// public: int hkArrayBase<struct hkStackMemory *>::getSize(void) const;
// public: class hkBool hkArrayBase<struct hkStackMemory *>::isEmpty(void) const;
// unsigned int hkMath::max2<unsigned int>(unsigned int, unsigned int);
// unsigned int hkMath::min2<unsigned int>(unsigned int, unsigned int);

//public: hkMemorySystem::FrameInfo::FrameInfo(void)
//{
//    mangled_ppc("??0FrameInfo@hkMemorySystem@@QAA@XZ");
//};

//public: static void hkMemorySystem::replaceInstance(class hkMemorySystem *)
//{
//    mangled_ppc("?replaceInstance@hkMemorySystem@@SAXPAV1@@Z");
//};

//public: static class hkMemorySystem & hkMemorySystem::getInstance(void)
//{
//    mangled_ppc("?getInstance@hkMemorySystem@@SAAAV1@XZ");
//};

//public: static class hkMemorySystem * hkMemorySystem::getInstancePtr(void)
//{
//    mangled_ppc("?getInstancePtr@hkMemorySystem@@SAPAV1@XZ");
//};

//public: virtual hkMemorySystem::~hkMemorySystem(void)
//{
//    mangled_ppc("??1hkMemorySystem@@UAA@XZ");
//};

//protected: void hkMemorySystem::_printStatistics(class hkOstream &, struct hkMemorySystem::_PrintStatisticsInput const &)
//{
//    mangled_ppc("?_printStatistics@hkMemorySystem@@IAAXAAVhkOstream@@ABU_PrintStatisticsInput@1@@Z");
//};

//void printDetailedStatistics(char const *, class hkOstream &, struct hkMemoryAllocator::MemoryStatistics &, unsigned int)
//{
//    mangled_ppc("?printDetailedStatistics@@YAXPBDAAVhkOstream@@AAUMemoryStatistics@hkMemoryAllocator@@I@Z");
//};

//public: void const * hkStackMemory::getStackEnd(void)
//{
//    mangled_ppc("?getStackEnd@hkStackMemory@@QAAPBXXZ");
//};

//public: class hkMemoryAllocator & hkMemoryRouter::solver(void)
//{
//    mangled_ppc("?solver@hkMemoryRouter@@QAAAAVhkMemoryAllocator@@XZ");
//};

//public: class hkThreadMemory *const & hkArrayBase<class hkThreadMemory *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkThreadMemory@@@@QBAABQAVhkThreadMemory@@H@Z");
//};

//public: int hkArrayBase<class hkThreadMemory *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkThreadMemory@@@@QBAHXZ");
//};

//public: struct hkStackMemory *const & hkArrayBase<struct hkStackMemory *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PAUhkStackMemory@@@@QBAABQAUhkStackMemory@@H@Z");
//};

//public: int hkArrayBase<struct hkStackMemory *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUhkStackMemory@@@@QBAHXZ");
//};

//public: class hkBool hkArrayBase<struct hkStackMemory *>::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@?$hkArrayBase@PAUhkStackMemory@@@@QBA?AVhkBool@@XZ");
//};

//unsigned int hkMath::max2<unsigned int>(unsigned int, unsigned int)
//{
//    mangled_ppc("??$max2@I@hkMath@@YAIII@Z");
//};

//unsigned int hkMath::min2<unsigned int>(unsigned int, unsigned int)
//{
//    mangled_ppc("??$min2@I@hkMath@@YAIII@Z");
//};

