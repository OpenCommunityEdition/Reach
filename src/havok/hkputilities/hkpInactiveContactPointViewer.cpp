/* ---------- headers */

#include "havok\hkputilities\hkpInactiveContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpWorld.h"

int hkpInactiveContactPointViewer::s_tag;

void hkpInactiveContactPointViewer::registerViewer()
{
    s_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpInactiveContactPointViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpInactiveContactPointViewer(contexts);
}

char const * hkpInactiveContactPointViewer::getName()
{
    return "Contact Points (Inactive)";
}

int hkpInactiveContactPointViewer::getProcessTag()
{
    return s_tag;
}

hkpInactiveContactPointViewer::hkpInactiveContactPointViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpContactPointViewer(contexts, 0xff008000)
{
}

hkArray<hkpSimulationIsland *> const & hkpInactiveContactPointViewer::getIslands(hkpWorld * world) const
{
    return world->getInactiveSimulationIslands();
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpInactiveContactPointViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpInactiveContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpInactiveContactPointViewer::`vftable'{for `hkProcess'}; // "??_7hkpInactiveContactPointViewer@@6BhkProcess@@@"
// const hkpInactiveContactPointViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpInactiveContactPointViewer@@6BhkReferencedObject@@@"
// const hkpInactiveContactPointViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpInactiveContactPointViewer@@6BhkReferencedObject@@@"
// hkpInactiveContactPointViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpInactiveContactPointViewer@@8"
// hkpInactiveContactPointViewer::`RTTI Base Class Array'; // "??_R2hkpInactiveContactPointViewer@@8"
// hkpInactiveContactPointViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpInactiveContactPointViewer@@8"
// hkpContactPointViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpContactPointViewer@@8"
// hkpContactPointViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpContactPointViewer@@8"
// hkpContactPointViewer::`RTTI Base Class Array'; // "??_R2hkpContactPointViewer@@8"
// const hkpInactiveContactPointViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpInactiveContactPointViewer@@6BhkProcess@@@"
// const hkpInactiveContactPointViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpInactiveContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpInactiveContactPointViewer::`RTTI Complete Object Locator'; // "??_R4hkpInactiveContactPointViewer@@6B@"
// class hkpInactiveContactPointViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpInactiveContactPointViewer@@@8"
// class hkpContactPointViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpContactPointViewer@@@8"
// protected: static int hkpInactiveContactPointViewer::s_tag; // "?s_tag@hkpInactiveContactPointViewer@@1HA"

// public: static void hkpInactiveContactPointViewer::registerViewer(void);
// public: static class hkProcess * hkpInactiveContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpInactiveContactPointViewer::hkpInactiveContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: virtual class hkArray<class hkpSimulationIsland *, struct hkContainerHeapAllocator> const & hkpInactiveContactPointViewer::getIslands(class hkpWorld *) const;
// public: static char const * hkpInactiveContactPointViewer::getName(void);
// public: static void * hkpInactiveContactPointViewer::operator new(unsigned int);
// public: virtual int hkpInactiveContactPointViewer::getProcessTag(void);
// merged_83F4BB18;
// public: static void hkpInactiveContactPointViewer::operator delete(void *);
// public: virtual hkpInactiveContactPointViewer::~hkpInactiveContactPointViewer(void);
// [thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpInactiveContactPointViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpInactiveContactPointViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpInactiveContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpInactiveContactPointViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpInactiveContactPointViewer::hkpInactiveContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpInactiveContactPointViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: virtual class hkArray<class hkpSimulationIsland *, struct hkContainerHeapAllocator> const & hkpInactiveContactPointViewer::getIslands(class hkpWorld *) const
//{
//    mangled_ppc("?getIslands@hkpInactiveContactPointViewer@@MBAABV?$hkArray@PAVhkpSimulationIsland@@UhkContainerHeapAllocator@@@@PAVhkpWorld@@@Z");
//};

//public: static char const * hkpInactiveContactPointViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpInactiveContactPointViewer@@SAPBDXZ");
//};

//public: static void * hkpInactiveContactPointViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpInactiveContactPointViewer@@SAPAXI@Z");
//};

//public: virtual int hkpInactiveContactPointViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpInactiveContactPointViewer@@UAAHXZ");
//};

//merged_83F4BB18
//{
//    mangled_ppc("merged_83F4BB18");
//};

//public: static void hkpInactiveContactPointViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpInactiveContactPointViewer@@SAXPAX@Z");
//};

//public: virtual hkpInactiveContactPointViewer::~hkpInactiveContactPointViewer(void)
//{
//    mangled_ppc("??1hkpInactiveContactPointViewer@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpInactiveContactPointViewer@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpInactiveContactPointViewer@@WCI@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpInactiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpInactiveContactPointViewer@@WCA@AAPAXI@Z");
//};

