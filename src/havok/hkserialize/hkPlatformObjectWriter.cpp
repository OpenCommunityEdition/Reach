/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkserialize\hkPlatformObjectWriter.h"

#include "havok/hkbase/hkClassMemberClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkOffsetOnlyStreamWriter.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkserialize/hkDeepCopier.h"
#include "havok/hkserialize/hkRelocationInfo.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\Platform\\hkPlatformObjectWriter.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkPlatformObjectWriter::hkPlatformObjectWriter(hkStructureLayout const & layout)
{
    m_copier = new hkObjectCopier(hkStructureLayout::HostLayoutRules, layout, 2);
    m_cache = getLayout().getRules() == hkStructureLayout::HostLayoutRules ? HK_NULL : new Cache;
}

hkPlatformObjectWriter::~hkPlatformObjectWriter()
{
    m_copier->removeReference();
    if (m_cache)
        delete m_cache;
}

hkResult hkPlatformObjectWriter::writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations)
{
    hkClass const * klassOut = m_cache ? m_cache->get(&klass, getLayout()) : &klass;
    hkOffsetOnlyStreamWriter offsetWriter;
    hkStreamWriter * origWriter = writer;
    if (m_cache && hkString::strCmp(klassOut->getName(), "hkClass") == 0)
    {
        hkClass * copy = m_cache->get(static_cast<hkClass const *>(object), getLayout());
        offsetWriter.seek(writer->tell(), hkStreamWriter::STREAM_SET);
        hkRelocationInfo localRelocations;
        m_copier->copyObject(copy, klass, writer, *klassOut, localRelocations);
        writer = &offsetWriter;
    }
    m_copier->copyObject(object, klass, writer, *klassOut, relocations);
#line 103
    HK_ASSERT(0x263de130, writer == origWriter || writer->tell() == origWriter->tell());
    return writer->isOk() ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkPlatformObjectWriter::writeRaw(hkStreamWriter * writer, void const * data, int size)
{
    return writer->write(data, size) == size ? HK_SUCCESS : HK_FAILURE;
}

hkStructureLayout const & hkPlatformObjectWriter::getLayout() const
{
    return m_copier->getLayoutOut();
}

hkBool hkStructureLayout::LayoutRules::operator==(LayoutRules const & other) const
{
    return m_bytesInPointer == other.m_bytesInPointer && m_littleEndian == other.m_littleEndian &&
        m_reusePaddingOptimization == other.m_reusePaddingOptimization &&
        m_emptyBaseClassOptimization == other.m_emptyBaseClassOptimization;
}

void * hkPlatformObjectWriter::Cache::operator new(unsigned int nbytes)
{
#line 27
    HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkPlatformObjectWriter::Cache));
    void * ptr = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return ptr;
}

void hkPlatformObjectWriter::Cache::operator delete(void * ptr)
{
    if (ptr)
        hkMemoryRouter::getInstance().heap().blockFree(ptr, sizeof(Cache));
}

hkPlatformObjectWriter::Cache::~Cache()
{
    for (int i = 0; i < m_allocations.getSize(); ++i)
        hkDeallocate(m_allocations[i]);
}

hkClass * hkPlatformObjectWriter::Cache::get(hkClass const * klass, hkStructureLayout const & layout)
{
    void * copy = HK_NULL;
    if (m_copies.get(klass, &copy) == HK_FAILURE)
    {
        copy = hkDeepCopier::deepCopy(klass, hkClassClass, &m_copies, HK_NULL, HK_NULL, hkObjectCopier::FLAGS_NONE);
        m_allocations.pushBack(copy);
        layout.computeMemberOffsetsInplace(*static_cast<hkClass *>(copy), m_done, 1);
    }
    return static_cast<hkClass *>(copy);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkPlatformObjectWriter::`RTTI Complete Object Locator'; // "??_R4hkPlatformObjectWriter@@6B@"
// hkPlatformObjectWriter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkPlatformObjectWriter@@8"
// hkPlatformObjectWriter::`RTTI Base Class Array'; // "??_R2hkPlatformObjectWriter@@8"
// hkPlatformObjectWriter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkPlatformObjectWriter@@8"
// class hkPlatformObjectWriter::`RTTI Type Descriptor'; // "??_R0?AVhkPlatformObjectWriter@@@8"

// public: hkPlatformObjectWriter::hkPlatformObjectWriter(class hkStructureLayout const &);
// public: virtual hkPlatformObjectWriter::~hkPlatformObjectWriter(void);
// public: virtual enum hkResult hkPlatformObjectWriter::writeObject(class hkStreamWriter *, void const *, class hkClass const &, class hkRelocationInfo &);
// public: virtual enum hkResult hkPlatformObjectWriter::writeRaw(class hkStreamWriter *, void const *, int);
// public: class hkStructureLayout const & hkPlatformObjectWriter::getLayout(void) const;
// public: class hkBool hkStructureLayout::LayoutRules::operator==(struct hkStructureLayout::LayoutRules const &) const;
// public: static void * hkPlatformObjectWriter::Cache::operator new(unsigned int);
// merged_846FB780;
// public: hkPlatformObjectWriter::Cache::Cache(void);
// public: void * hkPlatformObjectWriter::Cache::`scalar deleting destructor'(unsigned int);
// public: static void hkPlatformObjectWriter::Cache::operator delete(void *);
// public: hkPlatformObjectWriter::Cache::~Cache(void);
// public: hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::~hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>(void);
// public: hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::~hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>(void);
// public: class hkClass * hkPlatformObjectWriter::Cache::get(class hkClass const *, class hkStructureLayout const &);
// public: class hkStructureLayout const & hkObjectCopier::getLayoutOut(void) const;
// public: hkFlags<enum hkObjectCopier::ObjectCopierFlagBits, unsigned int>::hkFlags<enum hkObjectCopier::ObjectCopierFlagBits, unsigned int>(unsigned int);
// public: hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>(void);
// public: enum hkResult hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::get(void const *, void **) const;
// public: hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>(void);
// void hkDeallocate<void>(void *);

//public: hkPlatformObjectWriter::hkPlatformObjectWriter(class hkStructureLayout const &)
//{
//    mangled_ppc("??0hkPlatformObjectWriter@@QAA@ABVhkStructureLayout@@@Z");
//};

//public: virtual hkPlatformObjectWriter::~hkPlatformObjectWriter(void)
//{
//    mangled_ppc("??1hkPlatformObjectWriter@@UAA@XZ");
//};

//public: virtual enum hkResult hkPlatformObjectWriter::writeObject(class hkStreamWriter *, void const *, class hkClass const &, class hkRelocationInfo &)
//{
//    mangled_ppc("?writeObject@hkPlatformObjectWriter@@UAA?AW4hkResult@@PAVhkStreamWriter@@PBXABVhkClass@@AAVhkRelocationInfo@@@Z");
//};

//public: virtual enum hkResult hkPlatformObjectWriter::writeRaw(class hkStreamWriter *, void const *, int)
//{
//    mangled_ppc("?writeRaw@hkPlatformObjectWriter@@UAA?AW4hkResult@@PAVhkStreamWriter@@PBXH@Z");
//};

//public: class hkStructureLayout const & hkPlatformObjectWriter::getLayout(void) const
//{
//    mangled_ppc("?getLayout@hkPlatformObjectWriter@@QBAABVhkStructureLayout@@XZ");
//};

//public: class hkBool hkStructureLayout::LayoutRules::operator==(struct hkStructureLayout::LayoutRules const &) const
//{
//    mangled_ppc("??8LayoutRules@hkStructureLayout@@QBA?AVhkBool@@ABU01@@Z");
//};

//public: static void * hkPlatformObjectWriter::Cache::operator new(unsigned int)
//{
//    mangled_ppc("??2Cache@hkPlatformObjectWriter@@SAPAXI@Z");
//};

//merged_846FB780
//{
//    mangled_ppc("merged_846FB780");
//};

//public: hkPlatformObjectWriter::Cache::Cache(void)
//{
//    mangled_ppc("??0Cache@hkPlatformObjectWriter@@QAA@XZ");
//};

//public: void * hkPlatformObjectWriter::Cache::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GCache@hkPlatformObjectWriter@@QAAPAXI@Z");
//};

//public: static void hkPlatformObjectWriter::Cache::operator delete(void *)
//{
//    mangled_ppc("??3Cache@hkPlatformObjectWriter@@SAXPAX@Z");
//};

//public: hkPlatformObjectWriter::Cache::~Cache(void)
//{
//    mangled_ppc("??1Cache@hkPlatformObjectWriter@@QAA@XZ");
//};

//public: hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::~hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@PBXPAXUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::~hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: class hkClass * hkPlatformObjectWriter::Cache::get(class hkClass const *, class hkStructureLayout const &)
//{
//    mangled_ppc("?get@Cache@hkPlatformObjectWriter@@QAAPAVhkClass@@PBV3@ABVhkStructureLayout@@@Z");
//};

//public: class hkStructureLayout const & hkObjectCopier::getLayoutOut(void) const
//{
//    mangled_ppc("?getLayoutOut@hkObjectCopier@@QBAABVhkStructureLayout@@XZ");
//};

//public: hkFlags<enum hkObjectCopier::ObjectCopierFlagBits, unsigned int>::hkFlags<enum hkObjectCopier::ObjectCopierFlagBits, unsigned int>(unsigned int)
//{
//    mangled_ppc("??0?$hkFlags@W4ObjectCopierFlagBits@hkObjectCopier@@I@@QAA@I@Z");
//};

//public: hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@PBXPAXUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: enum hkResult hkPointerMap<void const *, void *, struct hkContainerHeapAllocator>::get(void const *, void **) const
//{
//    mangled_ppc("?get@?$hkPointerMap@PBXPAXUhkContainerHeapAllocator@@@@QBA?AW4hkResult@@PBXPAPAX@Z");
//};

//public: hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//void hkDeallocate<void>(void *)
//{
//    mangled_ppc("??$hkDeallocate@X@@YAXPAX@Z");
//};

