/* ---------- headers */

#include "havok\hkputilities\hkpActiveContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpWorld.h"

int hkpActiveContactPointViewer::s_tag;

void hkpActiveContactPointViewer::registerViewer()
{
    s_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpActiveContactPointViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpActiveContactPointViewer(contexts);
}

char const * hkpActiveContactPointViewer::getName()
{
    return "Contact Points (Active)";
}

int hkpActiveContactPointViewer::getProcessTag()
{
    return s_tag;
}

hkpActiveContactPointViewer::hkpActiveContactPointViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpContactPointViewer(contexts, 0xff0000ff)
{
}

hkArray<hkpSimulationIsland *> const & hkpActiveContactPointViewer::getIslands(hkpWorld * world) const
{
    return world->getActiveSimulationIslands();
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpActiveContactPointViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpActiveContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpActiveContactPointViewer::`vftable'{for `hkProcess'}; // "??_7hkpActiveContactPointViewer@@6BhkProcess@@@"
// const hkpActiveContactPointViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpActiveContactPointViewer@@6BhkReferencedObject@@@"
// const hkpActiveContactPointViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpActiveContactPointViewer@@6BhkReferencedObject@@@"
// hkpActiveContactPointViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpActiveContactPointViewer@@8"
// hkpActiveContactPointViewer::`RTTI Base Class Array'; // "??_R2hkpActiveContactPointViewer@@8"
// hkpActiveContactPointViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpActiveContactPointViewer@@8"
// const hkpActiveContactPointViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpActiveContactPointViewer@@6BhkProcess@@@"
// const hkpActiveContactPointViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpActiveContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpActiveContactPointViewer::`RTTI Complete Object Locator'; // "??_R4hkpActiveContactPointViewer@@6B@"
// class hkpActiveContactPointViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpActiveContactPointViewer@@@8"
// protected: static int hkpActiveContactPointViewer::s_tag; // "?s_tag@hkpActiveContactPointViewer@@1HA"

// public: static void hkpActiveContactPointViewer::registerViewer(void);
// public: static class hkProcess * hkpActiveContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpActiveContactPointViewer::hkpActiveContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: virtual class hkArray<class hkpSimulationIsland *, struct hkContainerHeapAllocator> const & hkpActiveContactPointViewer::getIslands(class hkpWorld *) const;
// public: static char const * hkpActiveContactPointViewer::getName(void);
// public: static void * hkpActiveContactPointViewer::operator new(unsigned int);
// public: virtual int hkpActiveContactPointViewer::getProcessTag(void);
// merged_83F4BE08;
// public: static void hkpActiveContactPointViewer::operator delete(void *);
// public: virtual hkpActiveContactPointViewer::~hkpActiveContactPointViewer(void);
// [thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpActiveContactPointViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpActiveContactPointViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpActiveContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpActiveContactPointViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpActiveContactPointViewer::hkpActiveContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpActiveContactPointViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: virtual class hkArray<class hkpSimulationIsland *, struct hkContainerHeapAllocator> const & hkpActiveContactPointViewer::getIslands(class hkpWorld *) const
//{
//    mangled_ppc("?getIslands@hkpActiveContactPointViewer@@MBAABV?$hkArray@PAVhkpSimulationIsland@@UhkContainerHeapAllocator@@@@PAVhkpWorld@@@Z");
//};

//public: static char const * hkpActiveContactPointViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpActiveContactPointViewer@@SAPBDXZ");
//};

//public: static void * hkpActiveContactPointViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpActiveContactPointViewer@@SAPAXI@Z");
//};

//public: virtual int hkpActiveContactPointViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpActiveContactPointViewer@@UAAHXZ");
//};

//merged_83F4BE08
//{
//    mangled_ppc("merged_83F4BE08");
//};

//public: static void hkpActiveContactPointViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpActiveContactPointViewer@@SAXPAX@Z");
//};

//public: virtual hkpActiveContactPointViewer::~hkpActiveContactPointViewer(void)
//{
//    mangled_ppc("??1hkpActiveContactPointViewer@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpActiveContactPointViewer@@WCA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpActiveContactPointViewer@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpActiveContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpActiveContactPointViewer@@WCI@AAPAXI@Z");
//};

