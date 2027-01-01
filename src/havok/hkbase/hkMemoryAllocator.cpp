/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMath.h"
#include "havok\hkbase\hkMemUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Memory\\Allocator\\hkMemoryAllocator.cpp"

void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int nbytes)
{
#line 15
    HK_ASSERT2(0x13aa0880, nbytes <= (hkUint16(-1)>>1), "Object is too big");
}

hkMemoryAllocator::~hkMemoryAllocator()
{
}

void * hkMemoryAllocator::bufAlloc(int & numElem, int elemSize)
{
    return blockAlloc(numElem * elemSize);
}

void hkMemoryAllocator::bufFree(void * p, int numElem, int elemSize)
{
    blockFree(p, numElem * elemSize);
}

void * hkMemoryAllocator::bufRealloc(void * p, int oldNumElem, int & numElem, int elemSize)
{
    void * result = bufAlloc(numElem, elemSize);
    hkMemUtil::memCpy(result, p, hkMath::min2(oldNumElem, numElem) * elemSize);
    bufFree(p, oldNumElem, elemSize);
    return result;
}

void hkMemoryAllocator::blockAllocBatch(void ** blocks, int numBlocks, int blockSize)
{
    for (int i = 0; i < numBlocks; ++i)
        blocks[i] = blockAlloc(blockSize);
}

void hkMemoryAllocator::blockFreeBatch(void ** blocks, int numBlocks, int blockSize)
{
    for (int i = 0; i < numBlocks; ++i)
        blockFree(blocks[i], blockSize);
}

bool hkMemoryAllocator::canAllocSingleBlock(int numBytes)
{
    return canAllocTotal(numBytes);
}

bool hkMemoryAllocator::canAllocTotal(int)
{
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkMemoryAllocator::`RTTI Complete Object Locator'; // "??_R4hkMemoryAllocator@@6B@"
// hkMemoryAllocator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMemoryAllocator@@8"
// hkMemoryAllocator::`RTTI Base Class Array'; // "??_R2hkMemoryAllocator@@8"
// hkMemoryAllocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMemoryAllocator@@8"
// class hkMemoryAllocator::`RTTI Type Descriptor'; // "??_R0?AVhkMemoryAllocator@@@8"

// void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int);
// public: virtual hkMemoryAllocator::~hkMemoryAllocator(void);
// public: virtual void * hkMemoryAllocator::bufAlloc(int &, int);
// public: virtual void hkMemoryAllocator::bufFree(void *, int, int);
// public: virtual void * hkMemoryAllocator::bufRealloc(void *, int, int &, int);
// public: virtual void hkMemoryAllocator::blockAllocBatch(void **, int, int);
// public: virtual void hkMemoryAllocator::blockFreeBatch(void **, int, int);
// public: virtual bool hkMemoryAllocator::canAllocSingleBlock(int);
// public: virtual bool hkMemoryAllocator::canAllocTotal(int);
// int hkMath::min2<int>(int, int);

//void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int)
//{
//    mangled_ppc("?HK_ASSERT_OBJECT_SIZE_OK_FUNC@@YAXI@Z");
//};

//public: virtual hkMemoryAllocator::~hkMemoryAllocator(void)
//{
//    mangled_ppc("??1hkMemoryAllocator@@UAA@XZ");
//};

//public: virtual void * hkMemoryAllocator::bufAlloc(int &, int)
//{
//    mangled_ppc("?bufAlloc@hkMemoryAllocator@@UAAPAXAAHH@Z");
//};

//public: virtual void hkMemoryAllocator::bufFree(void *, int, int)
//{
//    mangled_ppc("?bufFree@hkMemoryAllocator@@UAAXPAXHH@Z");
//};

//public: virtual void * hkMemoryAllocator::bufRealloc(void *, int, int &, int)
//{
//    mangled_ppc("?bufRealloc@hkMemoryAllocator@@UAAPAXPAXHAAHH@Z");
//};

//public: virtual void hkMemoryAllocator::blockAllocBatch(void **, int, int)
//{
//    mangled_ppc("?blockAllocBatch@hkMemoryAllocator@@UAAXPAPAXHH@Z");
//};

//public: virtual void hkMemoryAllocator::blockFreeBatch(void **, int, int)
//{
//    mangled_ppc("?blockFreeBatch@hkMemoryAllocator@@UAAXPAPAXHH@Z");
//};

//public: virtual bool hkMemoryAllocator::canAllocSingleBlock(int)
//{
//    mangled_ppc("?canAllocSingleBlock@hkMemoryAllocator@@UAA_NH@Z");
//};

//public: virtual bool hkMemoryAllocator::canAllocTotal(int)
//{
//    mangled_ppc("?canAllocTotal@hkMemoryAllocator@@UAA_NH@Z");
//};

//int hkMath::min2<int>(int, int)
//{
//    mangled_ppc("??$min2@H@hkMath@@YAHHH@Z");
//};

