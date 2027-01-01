/* ---------- headers */

#include "havok\hkbase\hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

__declspec(thread) hkMemoryRouter * s_memoryRouter;

void hkMemoryRouter::replaceInstance(hkMemoryRouter * router)
{
    s_memoryRouter = router;
}

hkMemoryRouter & hkMemoryRouter::getInstance()
{
    return *s_memoryRouter;
}

hkMemoryRouter * hkMemoryRouter::getInstancePtr()
{
    return s_memoryRouter;
}

hkMemoryRouter::hkMemoryRouter()
    : m_temp(0)
    , m_heap(0)
    , m_debug(0)
    , m_solver(0)
    , m_global(0)
{
}

void * hkMemoryRouter::alignedAlloc(hkMemoryAllocator & allocator, int size, int alignment)
{
    char * base = static_cast<char *>(allocator.blockAlloc(alignment + size + sizeof(AllocationHeader)));
    char * aligned = reinterpret_cast<char *>((reinterpret_cast<unsigned long>(base + sizeof(AllocationHeader))
        + (alignment - 1)) & ~(alignment - 1));
    AllocationHeader * header = reinterpret_cast<AllocationHeader *>(aligned) - 1;
    header->m_allocator = &allocator;
    header->m_size = size + alignment;
    header->m_offset = aligned - base;
    return aligned;
}

void hkMemoryRouter::alignedFree(hkMemoryAllocator & allocator, void * p)
{
    AllocationHeader * header;
    if (p)
    {
        header = static_cast<AllocationHeader *>(p) - 1;
        header->m_allocator = 0;
        void * original = static_cast<char *>(p) - header->m_offset;
        allocator.blockFree(original, header->m_size + sizeof(AllocationHeader));
    }
}

void * hkMemoryRouter::easyAlloc(hkMemoryAllocator & allocator, int size)
{
    AllocationHeader * header = static_cast<AllocationHeader *>(allocator.blockAlloc(size + sizeof(AllocationHeader)));
    header->m_allocator = &allocator;
    header->m_size = size;
    return header + 1;
}

void hkMemoryRouter::easyFree(hkMemoryAllocator & allocator, void * p)
{
    if (p)
    {
        AllocationHeader * header = static_cast<AllocationHeader *>(p) - 1;
        header->m_allocator = 0;
        allocator.blockFree(header, header->m_size + sizeof(AllocationHeader));
    }
}

void hkMemoryRouter::resetPeakMemoryStatistics()
{
    m_debug->resetPeakMemoryStatistics();
    m_global->resetPeakMemoryStatistics();
    m_heap->resetPeakMemoryStatistics();
    m_solver->resetPeakMemoryStatistics();
    m_temp->resetPeakMemoryStatistics();
}

hkStackMemory::hkStackMemory()
{
    m_next = 0;
    m_start = 0;
    m_end = 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// class hkMemoryRouter *s_memoryRouter; // "?s_memoryRouter@@3PAVhkMemoryRouter@@A"

// public: static void hkMemoryRouter::replaceInstance(class hkMemoryRouter *);
// public: static class hkMemoryRouter & hkMemoryRouter::getInstance(void);
// public: static class hkMemoryRouter * hkMemoryRouter::getInstancePtr(void);
// public: hkMemoryRouter::hkMemoryRouter(void);
// public: static void * hkMemoryRouter::alignedAlloc(class hkMemoryAllocator &, int, int);
// public: static void hkMemoryRouter::alignedFree(class hkMemoryAllocator &, void *);
// public: static void * hkMemoryRouter::easyAlloc(class hkMemoryAllocator &, int);
// public: static void hkMemoryRouter::easyFree(class hkMemoryAllocator &, void *);
// public: void hkMemoryRouter::resetPeakMemoryStatistics(void);
// public: hkStackMemory::hkStackMemory(void);
// public: hkPadSpu<void *>::hkPadSpu<void *>(void);

//public: static void hkMemoryRouter::replaceInstance(class hkMemoryRouter *)
//{
//    mangled_ppc("?replaceInstance@hkMemoryRouter@@SAXPAV1@@Z");
//};

//public: static class hkMemoryRouter & hkMemoryRouter::getInstance(void)
//{
//    mangled_ppc("?getInstance@hkMemoryRouter@@SAAAV1@XZ");
//};

//public: static class hkMemoryRouter * hkMemoryRouter::getInstancePtr(void)
//{
//    mangled_ppc("?getInstancePtr@hkMemoryRouter@@SAPAV1@XZ");
//};

//public: hkMemoryRouter::hkMemoryRouter(void)
//{
//    mangled_ppc("??0hkMemoryRouter@@QAA@XZ");
//};

//public: static void * hkMemoryRouter::alignedAlloc(class hkMemoryAllocator &, int, int)
//{
//    mangled_ppc("?alignedAlloc@hkMemoryRouter@@SAPAXAAVhkMemoryAllocator@@HH@Z");
//};

//public: static void hkMemoryRouter::alignedFree(class hkMemoryAllocator &, void *)
//{
//    mangled_ppc("?alignedFree@hkMemoryRouter@@SAXAAVhkMemoryAllocator@@PAX@Z");
//};

//public: static void * hkMemoryRouter::easyAlloc(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?easyAlloc@hkMemoryRouter@@SAPAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkMemoryRouter::easyFree(class hkMemoryAllocator &, void *)
//{
//    mangled_ppc("?easyFree@hkMemoryRouter@@SAXAAVhkMemoryAllocator@@PAX@Z");
//};

//public: void hkMemoryRouter::resetPeakMemoryStatistics(void)
//{
//    mangled_ppc("?resetPeakMemoryStatistics@hkMemoryRouter@@QAAXXZ");
//};

//public: hkStackMemory::hkStackMemory(void)
//{
//    mangled_ppc("??0hkStackMemory@@QAA@XZ");
//};

//public: hkPadSpu<void *>::hkPadSpu<void *>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PAX@@QAA@XZ");
//};

