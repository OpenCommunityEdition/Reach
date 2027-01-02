#pragma once
#ifndef __HKMEMORYROUTER_H__
#define __HKMEMORYROUTER_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkPadSpu
{
public:
    hkPadSpu(T value);
    hkPadSpu() {}
    T val() const { return m_value; }
    void operator=(T value);
    operator T() const;
    T operator->() const;

private:
    T m_value;
};

struct hkStackMemory
{
    static hkStackMemory & getInstance();
    hkStackMemory();
    void shrinkAllocatedStack(void * p, int newSize);
    ~hkStackMemory();
    void initMemory(void * p, int size);
    void const * getStackNext();
    void const * getStackStart();
    void const * getStackEnd() { return m_end; }
    int getFreeStackSize();
    void * allocateStack(int size, char const * name);
    void deallocateStack(void * p);

    hkPadSpu<void *> m_next;
    hkPadSpu<void *> m_start;
    hkPadSpu<void *> m_end;
};

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    hkMemoryRouter();
    static void replaceInstance(hkMemoryRouter * router);
    static hkMemoryRouter * getInstancePtr();
    static hkMemoryRouter & getInstance();
    hkStackMemory & stack();
    void setTemp(hkMemoryAllocator * allocator);
    void setHeap(hkMemoryAllocator * allocator);
    void setDebug(hkMemoryAllocator * allocator);
    void setGlobal(hkMemoryAllocator * allocator);
    void setSolver(hkMemoryAllocator * allocator);
    void * getUserData() const;
    void setUserData(void * data);
    hkMemoryAllocator & temp();
    hkMemoryAllocator & heap();
    hkMemoryAllocator & debug();
    hkMemoryAllocator & solver() { return *m_solver; }
    static void * alignedAlloc(hkMemoryAllocator & allocator, int size, int alignment);
    static void alignedFree(hkMemoryAllocator & allocator, void * p);
    static void * easyAlloc(hkMemoryAllocator & allocator, int size);
    static void easyFree(hkMemoryAllocator & allocator, void * p);
    void resetPeakMemoryStatistics();

private:
    struct __declspec(align(16)) AllocationHeader
    {
        hkMemoryAllocator * m_allocator;
        int m_size;
        int m_offset;
    };

    hkStackMemory m_stack;
    hkMemoryAllocator * m_temp;
    hkMemoryAllocator * m_heap;
    hkMemoryAllocator * m_debug;
    hkMemoryAllocator * m_solver;
    hkMemoryAllocator * m_global;
    void * m_userData;
};

void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);

template<typename T>
inline T * hkAllocate(int count, int memoryClass)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    return static_cast<T *>(hkMemoryRouter::easyAlloc(router.heap(), count * sizeof(T)));
}

template<typename T>
inline void hkDeallocate(T * p)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    hkMemoryRouter::easyFree(router.heap(), p);
}

/* ---------- prototypes */

template<typename T>
inline T * hkAllocateStack(int count, char const *)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    return static_cast<T *>(router.stack().allocateStack((count * sizeof(T) + 127) & ~127, 0));
}

template<typename T>
inline void hkDeallocateStack(T * p)
{
    hkMemoryRouter::getInstance().stack().deallocateStack(p);
}

/* ---------- globals */

/* ---------- public code */

template<typename T>
T * hkAlignedAllocate(int alignment, int count, int memoryClass)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    return static_cast<T *>(hkMemoryRouter::alignedAlloc(router.heap(), count * sizeof(T), alignment));
}

template<typename T>
void hkAlignedDeallocate(T * memory)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    hkMemoryRouter::alignedFree(router.heap(), memory);
}

template<typename T>
inline T * hkMemHeapBlockAlloc(int numBytes)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().heap().blockAlloc(numBytes * sizeof(T)));
}

template<typename T>
inline T * hkMemHeapBufAlloc(int & numElems)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().heap().bufAlloc(numElems, sizeof(T)));
}

template<typename T>
inline void hkMemHeapBlockFree(T * ptr, int numBytes)
{
    hkMemoryRouter::getInstance().heap().blockFree(ptr, numBytes);
}

template<typename T>
inline T * hkMemDebugBlockAlloc(int count)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().debug().blockAlloc(count * sizeof(T)));
}

template<typename T>
inline void hkMemDebugBlockFree(T * memory, int count)
{
    hkMemoryRouter::getInstance().debug().blockFree(memory, count * sizeof(T));
}

template<typename T>
inline T * hkMemDebugBufAlloc(int & count)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().debug().bufAlloc(count, sizeof(T)));
}

template<typename T>
inline void hkMemDebugBufFree(T * memory, int count)
{
    hkMemoryRouter::getInstance().debug().bufFree(memory, count, sizeof(T));
}


template<typename T>
T * hkAllocateChunk(int count, int memoryClass);

template<typename T>
void hkDeallocateChunk(T * data, int count, int memoryClass);

template<typename T>
T * hkMemSolverBufAlloc(int & size);

template<typename T>
void hkMemSolverBufFree(T * buffer, int size);

template<typename T>
inline void hkMemHeapBufFree(T * buffer, int count)
{
    hkMemoryRouter::getInstance().heap().bufFree(buffer, count, sizeof(T));
}

template<typename T>
inline T * hkAllocateChunk(int count, int memoryClass)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().heap().blockAlloc(count * sizeof(T)));
}

template<typename T>
inline void hkDeallocateChunk(T * data, int count, int memoryClass)
{
    hkMemoryRouter::getInstance().heap().blockFree(data, count * sizeof(T));
}

#ifndef __HAVOK_BASE_H__
template<>
inline void * hkAllocateChunk<void>(int count, int memoryClass)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(count);
}
#endif


template<typename T> T * hkAddByteOffset(T * ptr, long offset);

inline void hkStackMemory::shrinkAllocatedStack(void * p, int newSize)
{
    m_next = hkAddByteOffset(p, newSize);
}


template<typename T>
inline void hkShrinkAllocatedStack(T * p, int newSize)
{
    hkMemoryRouter & router = hkMemoryRouter::getInstance();
    router.stack().shrinkAllocatedStack(p, (newSize * sizeof(T) + 127) & ~127);
}

#endif // __HKMEMORYROUTER_H__

