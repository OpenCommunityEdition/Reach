/* ---------- headers */

#include "havok\hkputilities\hkpWorldMemoryViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

int hkpWorldMemoryViewer::m_tag;

void hkpWorldMemoryViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpWorldMemoryViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpWorldMemoryViewer(0, contexts);
}

char const * hkpWorldMemoryViewer::getName()
{
    return "World Memory";
}

int hkpWorldMemoryViewer::getProcessTag()
{
    return m_tag;
}

hkpWorldMemoryViewer::hkpWorldMemoryViewer(hkVtableClassRegistry * registry, hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
    , m_collector(registry, 500000)
{
}

void hkpWorldMemoryViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            worldAddedCallback(m_context->getWorld(i));
        }
    }
}

hkpWorldMemoryViewer::~hkpWorldMemoryViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            worldRemovedCallback(m_context->getWorld(i));
        }
    }
}

void hkpWorldMemoryViewer::step(float)
{
    m_collector.reset();
    m_collector.beginSnapshot(0);
    for (int i = 0; i < m_context->getNumWorlds(); ++i)
    {
        hkpWorld * world = m_context->getWorld(i);
        world->markForWrite();
        m_collector.addReferencedObject("World", world, 0);
        world->unmarkForWrite();
    }
    m_collector.endSnapshot();

    if (m_collector.getDataStream())
    {
        m_displayHandler->sendMemStatsDump(m_collector.getDataStream(), m_collector.getDataStreamSize());
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpWorldMemoryViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpWorldMemoryViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpWorldMemoryViewer::`vftable'{for `hkProcess'}; // "??_7hkpWorldMemoryViewer@@6BhkProcess@@@"
// const hkpWorldMemoryViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpWorldMemoryViewer@@6BhkReferencedObject@@@"
// const hkpWorldMemoryViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpWorldMemoryViewer@@6BhkReferencedObject@@@"
// hkpWorldMemoryViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWorldMemoryViewer@@8"
// hkpWorldMemoryViewer::`RTTI Base Class Array'; // "??_R2hkpWorldMemoryViewer@@8"
// hkpWorldMemoryViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWorldMemoryViewer@@8"
// const hkpWorldMemoryViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpWorldMemoryViewer@@6BhkProcess@@@"
// const hkpWorldMemoryViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpWorldMemoryViewer@@6BhkpPhysicsContextWorldListener@@@"
// class hkpWorldMemoryViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpWorldMemoryViewer@@@8"
// protected: static int hkpWorldMemoryViewer::m_tag; // "?m_tag@hkpWorldMemoryViewer@@1HA"

// public: static void hkpWorldMemoryViewer::registerViewer(void);
// public: static class hkProcess * hkpWorldMemoryViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpWorldMemoryViewer::hkpWorldMemoryViewer(class hkVtableClassRegistry *, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpWorldMemoryViewer::init(void);
// protected: virtual hkpWorldMemoryViewer::~hkpWorldMemoryViewer(void);
// public: virtual void hkpWorldMemoryViewer::step(float);
// public: static char const * hkpWorldMemoryViewer::getName(void);
// public: static void * hkpWorldMemoryViewer::operator new(unsigned int);
// public: virtual int hkpWorldMemoryViewer::getProcessTag(void);
// merged_83F3E748;
// public: static void hkpWorldMemoryViewer::operator delete(void *);
// public: char const * hkStreamStatisticsCollector::getDataStream(void);
// public: int hkStreamStatisticsCollector::getDataStreamSize(void);
// [thunk]: protected: virtual void * hkpWorldMemoryViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpWorldMemoryViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpWorldMemoryViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpWorldMemoryViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpWorldMemoryViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpWorldMemoryViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpWorldMemoryViewer::hkpWorldMemoryViewer(class hkVtableClassRegistry *, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpWorldMemoryViewer@@IAA@PAVhkVtableClassRegistry@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpWorldMemoryViewer::init(void)
//{
//    mangled_ppc("?init@hkpWorldMemoryViewer@@UAAXXZ");
//};

//protected: virtual hkpWorldMemoryViewer::~hkpWorldMemoryViewer(void)
//{
//    mangled_ppc("??1hkpWorldMemoryViewer@@MAA@XZ");
//};

//public: virtual void hkpWorldMemoryViewer::step(float)
//{
//    mangled_ppc("?step@hkpWorldMemoryViewer@@UAAXM@Z");
//};

//public: static char const * hkpWorldMemoryViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpWorldMemoryViewer@@SAPBDXZ");
//};

//public: static void * hkpWorldMemoryViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpWorldMemoryViewer@@SAPAXI@Z");
//};

//public: virtual int hkpWorldMemoryViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpWorldMemoryViewer@@UAAHXZ");
//};

//merged_83F3E748
//{
//    mangled_ppc("merged_83F3E748");
//};

//public: static void hkpWorldMemoryViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpWorldMemoryViewer@@SAXPAX@Z");
//};

//public: char const * hkStreamStatisticsCollector::getDataStream(void)
//{
//    mangled_ppc("?getDataStream@hkStreamStatisticsCollector@@QAAPBDXZ");
//};

//public: int hkStreamStatisticsCollector::getDataStreamSize(void)
//{
//    mangled_ppc("?getDataStreamSize@hkStreamStatisticsCollector@@QAAHXZ");
//};

//[thunk]: protected: virtual void * hkpWorldMemoryViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldMemoryViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpWorldMemoryViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldMemoryViewer@@O7AAPAXI@Z");
//};

