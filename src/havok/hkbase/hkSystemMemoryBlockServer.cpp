/* ---------- headers */

#include "havok\hkbase\hkSystemMemoryBlockServer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkMemoryBlockServer::hkMemoryBlockServer()
{
}

hkSystemMemoryBlockServer::hkSystemMemoryBlockServer(hkMemoryAllocator * allocator, unsigned int blockSize)
    : m_allocated(0), m_memoryLimit(0), m_allocator(allocator)
{
    if (!blockSize)
    {
        m_blockSize = 128 * 1024;
    }
    else
    {
        m_blockSize = blockSize;
    }
}

unsigned int hkSystemMemoryBlockServer::recommendSize(unsigned int size)
{
    if (m_memoryLimit)
    {
        unsigned int available = m_memoryLimit - m_allocated;
        if (available < size)
        {
            return size;
        }
        return available;
    }
    if (size < m_blockSize)
    {
        return m_blockSize;
    }
    if (m_memoryLimit)
    {
        unsigned int remaining = m_memoryLimit - m_allocated;
        if (size < remaining)
        {
            return remaining;
        }
    }

    unsigned int const alignment = 32 * 1024;
    return (size + alignment - 1) & ~(alignment - 1);
}

void * hkSystemMemoryBlockServer::allocate(unsigned int size, unsigned int & allocatedSize)
{
    if (m_memoryLimit && m_allocated + size > m_memoryLimit)
    {
        return HK_NULL;
    }
    allocatedSize = size;
    m_allocated += size;
    return m_allocator->blockAlloc(size);
}

void hkSystemMemoryBlockServer::free(void * block, unsigned int size)
{
    m_allocated -= size;
    m_allocator->blockFree(block, size);
}

unsigned int hkSystemMemoryBlockServer::getTotalAvailableMemory()
{
    if (!m_memoryLimit)
    {
        return ~0u;
    }
    return m_memoryLimit - m_allocated;
}

unsigned int hkSystemMemoryBlockServer::getMemoryLimit()
{
    return m_memoryLimit;
}

hkBool hkSystemMemoryBlockServer::setMemoryLimit(unsigned int limit)
{
    if (!limit)
    {
        m_memoryLimit = limit;
        return true;
    }
    if (m_allocated > limit)
    {
        return false;
    }
    m_memoryLimit = limit;
    return true;
}

void * hkSystemMemoryBlockServer::criticalAlloc(unsigned int size)
{
    return m_allocator->blockAlloc(size);
}

void hkSystemMemoryBlockServer::criticalFree(void * block, unsigned int size)
{
    m_allocator->blockFree(block, size);
}

hkBool hkSystemMemoryBlockServer::isSingleBlockServer()
{
    return false;
}

hkBool hkSystemMemoryBlockServer::resize(void *, unsigned int, unsigned int, unsigned int &)
{
    // System blocks cannot be resized in place.
    return false;
}

void hkSystemMemoryBlockServer::operator delete(void *)
{
    // The owning memory system supplies storage for the server.
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkSystemMemoryBlockServer::`RTTI Complete Object Locator'; // "??_R4hkSystemMemoryBlockServer@@6B@"
// hkSystemMemoryBlockServer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSystemMemoryBlockServer@@8"
// hkSystemMemoryBlockServer::`RTTI Base Class Array'; // "??_R2hkSystemMemoryBlockServer@@8"
// hkSystemMemoryBlockServer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSystemMemoryBlockServer@@8"
// hkMemoryBlockServer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMemoryBlockServer@@8"
// hkMemoryBlockServer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMemoryBlockServer@@8"
// hkMemoryBlockServer::`RTTI Base Class Array'; // "??_R2hkMemoryBlockServer@@8"
// const hkMemoryBlockServer::`RTTI Complete Object Locator'; // "??_R4hkMemoryBlockServer@@6B@"
// class hkSystemMemoryBlockServer::`RTTI Type Descriptor'; // "??_R0?AVhkSystemMemoryBlockServer@@@8"
// class hkMemoryBlockServer::`RTTI Type Descriptor'; // "??_R0?AVhkMemoryBlockServer@@@8"

// public: hkSystemMemoryBlockServer::hkSystemMemoryBlockServer(class hkMemoryAllocator *, unsigned int);
// public: virtual unsigned int hkSystemMemoryBlockServer::recommendSize(unsigned int);
// public: virtual void * hkSystemMemoryBlockServer::allocate(unsigned int, unsigned int &);
// public: virtual void hkSystemMemoryBlockServer::free(void *, unsigned int);
// public: virtual unsigned int hkSystemMemoryBlockServer::getTotalAvailableMemory(void);
// public: virtual unsigned int hkSystemMemoryBlockServer::getMemoryLimit(void);
// public: virtual class hkBool hkSystemMemoryBlockServer::setMemoryLimit(unsigned int);
// public: virtual void * hkSystemMemoryBlockServer::criticalAlloc(unsigned int);
// public: virtual void hkSystemMemoryBlockServer::criticalFree(void *, unsigned int);
// public: virtual class hkBool hkSystemMemoryBlockServer::isSingleBlockServer(void);
// public: virtual class hkBool hkSystemMemoryBlockServer::resize(void *, unsigned int, unsigned int, unsigned int &);
// merged_83EC6D68;
// public: static void hkSystemMemoryBlockServer::operator delete(void *);
// public: hkMemoryBlockServer::hkMemoryBlockServer(void);

//public: hkSystemMemoryBlockServer::hkSystemMemoryBlockServer(class hkMemoryAllocator *, unsigned int)
//{
//    mangled_ppc("??0hkSystemMemoryBlockServer@@QAA@PAVhkMemoryAllocator@@I@Z");
//};

//public: virtual unsigned int hkSystemMemoryBlockServer::recommendSize(unsigned int)
//{
//    mangled_ppc("?recommendSize@hkSystemMemoryBlockServer@@UAAII@Z");
//};

//public: virtual void * hkSystemMemoryBlockServer::allocate(unsigned int, unsigned int &)
//{
//    mangled_ppc("?allocate@hkSystemMemoryBlockServer@@UAAPAXIAAI@Z");
//};

//public: virtual void hkSystemMemoryBlockServer::free(void *, unsigned int)
//{
//    mangled_ppc("?free@hkSystemMemoryBlockServer@@UAAXPAXI@Z");
//};

//public: virtual unsigned int hkSystemMemoryBlockServer::getTotalAvailableMemory(void)
//{
//    mangled_ppc("?getTotalAvailableMemory@hkSystemMemoryBlockServer@@UAAIXZ");
//};

//public: virtual unsigned int hkSystemMemoryBlockServer::getMemoryLimit(void)
//{
//    mangled_ppc("?getMemoryLimit@hkSystemMemoryBlockServer@@UAAIXZ");
//};

//public: virtual class hkBool hkSystemMemoryBlockServer::setMemoryLimit(unsigned int)
//{
//    mangled_ppc("?setMemoryLimit@hkSystemMemoryBlockServer@@UAA?AVhkBool@@I@Z");
//};

//public: virtual void * hkSystemMemoryBlockServer::criticalAlloc(unsigned int)
//{
//    mangled_ppc("?criticalAlloc@hkSystemMemoryBlockServer@@UAAPAXI@Z");
//};

//public: virtual void hkSystemMemoryBlockServer::criticalFree(void *, unsigned int)
//{
//    mangled_ppc("?criticalFree@hkSystemMemoryBlockServer@@UAAXPAXI@Z");
//};

//public: virtual class hkBool hkSystemMemoryBlockServer::isSingleBlockServer(void)
//{
//    mangled_ppc("?isSingleBlockServer@hkSystemMemoryBlockServer@@UAA?AVhkBool@@XZ");
//};

//public: virtual class hkBool hkSystemMemoryBlockServer::resize(void *, unsigned int, unsigned int, unsigned int &)
//{
//    mangled_ppc("?resize@hkSystemMemoryBlockServer@@UAA?AVhkBool@@PAXIIAAI@Z");
//};

//merged_83EC6D68
//{
//    mangled_ppc("merged_83EC6D68");
//};

//public: static void hkSystemMemoryBlockServer::operator delete(void *)
//{
//    mangled_ppc("??3hkSystemMemoryBlockServer@@SAXPAX@Z");
//};

//public: hkMemoryBlockServer::hkMemoryBlockServer(void)
//{
//    mangled_ppc("??0hkMemoryBlockServer@@QAA@XZ");
//};

