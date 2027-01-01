#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkputilities\hkpWorldSnapshotViewer.h"

#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkputilities/hkpHavokSnapshot.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"
#include "havok/hkvisualize/hkProcessHandler.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

int hkpWorldSnapshotViewer::m_tagNative;
int hkpWorldSnapshotViewer::m_tagPC;

void hkpWorldSnapshotViewer::registerViewer()
{
    m_tagNative = hkProcessFactory::getInstance().registerProcess(getNameNative(), createNative);
    m_tagPC = hkProcessFactory::getInstance().registerProcess(getNamePC(), createPC);
}

hkProcess * hkpWorldSnapshotViewer::createNative(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpWorldSnapshotViewer(contexts, false);
}

hkProcess * hkpWorldSnapshotViewer::createPC(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpWorldSnapshotViewer(contexts, true);
}

hkpWorldSnapshotViewer::hkpWorldSnapshotViewer(hkArray<hkProcessContext *> const & contexts, bool pc)
    : hkpWorldViewerBase(contexts), m_pc(pc)
{
}

void hkpWorldSnapshotViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
            worldAddedCallback(m_context->getWorld(i));
    }
}

hkpWorldSnapshotViewer::~hkpWorldSnapshotViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
            worldRemovedCallback(m_context->getWorld(i));
    }
}

void hkpWorldSnapshotViewer::step(float)
{
    hkStructureLayout::LayoutRules const * rules;
    if (m_outStream)
    {
        hkArray<char> buffer;
        buffer.reserve(100 * 1024);
        {
            hkArrayStreamWriter arrayWriter(&buffer, hkArrayStreamWriter::ARRAY_INPLACE);
            rules = &(m_pc ? hkStructureLayout::MsvcWin32LayoutRules : hkStructureLayout::HostLayoutRules);
            for (int i = 0; i < m_context->getNumWorlds(); ++i)
            {
                buffer.setSize(0);
                hkpHavokSnapshot::save(m_context->getWorld(i), &arrayWriter, true, rules);
                int size = buffer.getSize();
                if (size < 1)
                    continue;
                int packetSize = size + 9;
                m_outStream->write32u(packetSize);
                m_outStream->write8u(208);
                m_outStream->write8u(rules->m_bytesInPointer);
                m_outStream->write8u(rules->m_littleEndian);
                m_outStream->write8u(rules->m_reusePaddingOptimization);
                m_outStream->write8u(rules->m_emptyBaseClassOptimization);
                m_outStream->write32(size);
                m_outStream->writeRaw(buffer.begin(), size);
            }
        }
    }
    if (m_processHandler)
        m_processHandler->deleteProcess(m_pc ? m_tagPC : m_tagNative);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpWorldSnapshotViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpWorldSnapshotViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpWorldSnapshotViewer::`vftable'{for `hkProcess'}; // "??_7hkpWorldSnapshotViewer@@6BhkProcess@@@"
// const hkpWorldSnapshotViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpWorldSnapshotViewer@@6BhkReferencedObject@@@"
// const hkpWorldSnapshotViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpWorldSnapshotViewer@@6BhkReferencedObject@@@"
// hkpWorldSnapshotViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWorldSnapshotViewer@@8"
// hkpWorldSnapshotViewer::`RTTI Base Class Array'; // "??_R2hkpWorldSnapshotViewer@@8"
// hkpWorldSnapshotViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWorldSnapshotViewer@@8"
// const hkpWorldSnapshotViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpWorldSnapshotViewer@@6BhkProcess@@@"
// const hkpWorldSnapshotViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpWorldSnapshotViewer@@6BhkpPhysicsContextWorldListener@@@"
// class hkpWorldSnapshotViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpWorldSnapshotViewer@@@8"
// protected: static int hkpWorldSnapshotViewer::m_tagPC; // "?m_tagPC@hkpWorldSnapshotViewer@@1HA"
// protected: static int hkpWorldSnapshotViewer::m_tagNative; // "?m_tagNative@hkpWorldSnapshotViewer@@1HA"

// public: static void hkpWorldSnapshotViewer::registerViewer(void);
// public: static class hkProcess * hkpWorldSnapshotViewer::createNative(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static class hkProcess * hkpWorldSnapshotViewer::createPC(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpWorldSnapshotViewer::hkpWorldSnapshotViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &, bool);
// public: virtual void hkpWorldSnapshotViewer::init(void);
// protected: virtual hkpWorldSnapshotViewer::~hkpWorldSnapshotViewer(void);
// public: virtual void hkpWorldSnapshotViewer::step(float);
// public: static char const * hkpWorldSnapshotViewer::getNameNative(void);
// public: static char const * hkpWorldSnapshotViewer::getNamePC(void);
// public: static void * hkpWorldSnapshotViewer::operator new(unsigned int);
// public: virtual void hkpWorldViewerBase::worldRemovedCallback(class hkpWorld *);
// public: virtual void hkpWorldViewerBase::worldAddedCallback(class hkpWorld *);
// public: virtual int hkpWorldSnapshotViewer::getProcessTag(void);
// merged_83F3E208;
// public: static void hkpWorldSnapshotViewer::operator delete(void *);
// [thunk]: protected: virtual void * hkpWorldSnapshotViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpWorldSnapshotViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpWorldSnapshotViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpWorldSnapshotViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpWorldSnapshotViewer::createNative(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?createNative@hkpWorldSnapshotViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static class hkProcess * hkpWorldSnapshotViewer::createPC(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?createPC@hkpWorldSnapshotViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpWorldSnapshotViewer::hkpWorldSnapshotViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &, bool)
//{
//    mangled_ppc("??0hkpWorldSnapshotViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@_N@Z");
//};

//public: virtual void hkpWorldSnapshotViewer::init(void)
//{
//    mangled_ppc("?init@hkpWorldSnapshotViewer@@UAAXXZ");
//};

//protected: virtual hkpWorldSnapshotViewer::~hkpWorldSnapshotViewer(void)
//{
//    mangled_ppc("??1hkpWorldSnapshotViewer@@MAA@XZ");
//};

//public: virtual void hkpWorldSnapshotViewer::step(float)
//{
//    mangled_ppc("?step@hkpWorldSnapshotViewer@@UAAXM@Z");
//};

//public: static char const * hkpWorldSnapshotViewer::getNameNative(void)
//{
//    mangled_ppc("?getNameNative@hkpWorldSnapshotViewer@@SAPBDXZ");
//};

//public: static char const * hkpWorldSnapshotViewer::getNamePC(void)
//{
//    mangled_ppc("?getNamePC@hkpWorldSnapshotViewer@@SAPBDXZ");
//};

//public: static void * hkpWorldSnapshotViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpWorldSnapshotViewer@@SAPAXI@Z");
//};

//public: virtual void hkpWorldViewerBase::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpWorldViewerBase@@UAAXPAVhkpWorld@@@Z");
//};

//public: virtual void hkpWorldViewerBase::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpWorldViewerBase@@UAAXPAVhkpWorld@@@Z");
//};

//public: virtual int hkpWorldSnapshotViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpWorldSnapshotViewer@@UAAHXZ");
//};

//merged_83F3E208
//{
//    mangled_ppc("merged_83F3E208");
//};

//public: static void hkpWorldSnapshotViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpWorldSnapshotViewer@@SAXPAX@Z");
//};

//[thunk]: protected: virtual void * hkpWorldSnapshotViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldSnapshotViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpWorldSnapshotViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldSnapshotViewer@@OCA@AAPAXI@Z");
//};

