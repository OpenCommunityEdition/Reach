/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkputilities\hkpSimulationIslandViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

int hkpSimulationIslandViewer::m_tag;

void hkpSimulationIslandViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpSimulationIslandViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpSimulationIslandViewer(contexts);
}

char const * hkpSimulationIslandViewer::getName()
{
    return "Simulation Islands";
}

int hkpSimulationIslandViewer::getProcessTag()
{
    return m_tag;
}

hkpSimulationIslandViewer::hkpSimulationIslandViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
    , m_showActive(true)
    , m_showInactive(true)
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            hkpWorld * world = m_context->getWorld(i);
            world->markForWrite();
            world->addWorldPostSimulationListener(this);
            world->unmarkForWrite();
        }
    }
}

hkpSimulationIslandViewer::~hkpSimulationIslandViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            hkpWorld * world = m_context->getWorld(i);
            world->markForWrite();
            world->removeWorldPostSimulationListener(this);
            world->unmarkForWrite();
        }
    }
}

void hkpSimulationIslandViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpSimulationIslandViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpSimulationIslandViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpSimulationIslandViewer");

    if (m_showActive)
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        if (islands.getSize() > m_activeBoxes.getSize())
        {
            m_activeBoxes.setSize(islands.getSize());
        }

        hkArray<hkDisplayGeometry *, hkContainerTempAllocator> displayGeometries;
        displayGeometries.setSize(islands.getSize());
        hkArray<hkAabb, hkContainerTempAllocator> bounds;
        bounds.setSize(islands.getSize());

        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            bounds[i].m_max.setAll(-3.40282e38f);
            bounds[i].m_min.setAll(3.40282e38f);
            {
                hkAabb entityAabb;
                hkVector4 minimum, maximum;
                maximum.setAll(-3.40282e38f);
                minimum.setAll(3.40282e38f);

                for (int j = 0; j < entities.getSize(); ++j)
                {
                    hkpCollidable const * collidable = entities[j]->getCollidable();
                    if (collidable->getShape())
                    {
                        world->getBroadPhase()->getAabb(collidable->getBroadPhaseHandle(), entityAabb);
                        maximum.setMax4(maximum, entityAabb.m_max);
                        minimum.setMin4(minimum, entityAabb.m_min);
                    }
                }
                m_activeBoxes[i].setExtents(minimum, maximum);
            }
            displayGeometries[i] = &m_activeBoxes[i];
        }
        m_displayHandler->displayGeometry(displayGeometries, 0xff0000ff, 0, m_tag);
    }

    if (m_showInactive)
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getInactiveSimulationIslands();
        if (islands.getSize() > m_inactiveBoxes.getSize())
        {
            m_inactiveBoxes.setSize(islands.getSize());
        }

        hkArray<hkDisplayGeometry *> displayGeometries;
        displayGeometries.setSize(islands.getSize());

        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            {
                hkAabb entityAabb;
                hkVector4 minimum, maximum;
                maximum.setAll(-3.40282e38f);
                minimum.setAll(3.40282e38f);

                for (int j = 0; j < entities.getSize(); ++j)
                {
                    hkpCollidable const * collidable = entities[j]->getCollidable();
                    if (collidable->getShape())
                    {
                        world->getBroadPhase()->getAabb(collidable->getBroadPhaseHandle(), entityAabb);
                        maximum.setMax4(maximum, entityAabb.m_max);
                        minimum.setMin4(minimum, entityAabb.m_min);
                    }
                }
                m_inactiveBoxes[i].setExtents(minimum, maximum);
            }
            displayGeometries[i] = &m_inactiveBoxes[i];
        }
        m_displayHandler->displayGeometry(displayGeometries, 0xff008000, 0, m_tag);
    }

    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSimulationIslandViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpSimulationIslandViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpSimulationIslandViewer::`vftable'{for `hkProcess'}; // "??_7hkpSimulationIslandViewer@@6BhkProcess@@@"
// const hkpSimulationIslandViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpSimulationIslandViewer@@6BhkReferencedObject@@@"
// const hkpSimulationIslandViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpSimulationIslandViewer@@6BhkReferencedObject@@@"
// hkpSimulationIslandViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSimulationIslandViewer@@8"
// hkpSimulationIslandViewer::`RTTI Base Class Array'; // "??_R2hkpSimulationIslandViewer@@8"
// hkpSimulationIslandViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSimulationIslandViewer@@8"
// hkpWorldPostSimulationListener::`RTTI Base Class Descriptor at (40, -1, 0, 77)'; // "??_R1CI@?0A@EN@hkpWorldPostSimulationListener@@8"
// const hkpSimulationIslandViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpSimulationIslandViewer@@6BhkProcess@@@"
// const hkpSimulationIslandViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpSimulationIslandViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpSimulationIslandViewer::`RTTI Complete Object Locator'; // "??_R4hkpSimulationIslandViewer@@6B@"
// class hkpSimulationIslandViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpSimulationIslandViewer@@@8"
// protected: static int hkpSimulationIslandViewer::m_tag; // "?m_tag@hkpSimulationIslandViewer@@1HA"

// public: static class hkProcess * hkpSimulationIslandViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpSimulationIslandViewer::registerViewer(void);
// protected: hkpSimulationIslandViewer::hkpSimulationIslandViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: virtual hkpSimulationIslandViewer::~hkpSimulationIslandViewer(void);
// protected: virtual void hkpSimulationIslandViewer::worldAddedCallback(class hkpWorld *);
// protected: virtual void hkpSimulationIslandViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpSimulationIslandViewer::postSimulationCallback(class hkpWorld *);
// public: static char const * hkpSimulationIslandViewer::getName(void);
// public: virtual int hkpSimulationIslandViewer::getProcessTag(void);
// merged_83F433D8;
// public: hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>(void);
// public: void hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::setSize(int);
// public: hkArray<class hkAabb, struct hkContainerTempAllocator>::hkArray<class hkAabb, struct hkContainerTempAllocator>(void);
// public: void hkArray<class hkAabb, struct hkContainerTempAllocator>::setSize(int);
// public: hkArrayBase<class hkDisplayAABB>::hkArrayBase<class hkDisplayAABB>(void);
// public: class hkDisplayAABB & hkArrayBase<class hkDisplayAABB>::operator[](int);
// public: int hkArrayBase<class hkDisplayAABB>::getSize(void) const;
// public: void hkArrayBase<class hkDisplayAABB>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::~hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkDisplayAABB>::~hkArrayBase<class hkDisplayAABB>(void);
// public: hkArrayBase<class hkAabb>::hkArrayBase<class hkAabb>(void);
// public: class hkAabb & hkArrayBase<class hkAabb>::operator[](int);
// public: void hkArrayBase<class hkAabb>::_setSize(class hkMemoryAllocator &, int);
// public: void hkArrayBase<class hkDisplayGeometry *>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::~hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>(void);
// public: hkArray<class hkAabb, struct hkContainerTempAllocator>::~hkArray<class hkAabb, struct hkContainerTempAllocator>(void);
// public: hkArrayBase<class hkAabb>::~hkArrayBase<class hkAabb>(void);
// public: void hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkAabb, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkDisplayAABB>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkDisplayAABB>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<class hkDisplayAABB>(class hkDisplayAABB *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<class hkDisplayAABB>(class hkDisplayAABB *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<class hkAabb>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkAabb>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<class hkAabb>(class hkAabb *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<class hkAabb>(class hkAabb *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<class hkDisplayGeometry *>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<class hkDisplayGeometry *>(class hkDisplayGeometry **, int, struct hkTraitBool<1>);
// public: int hkArrayBase<class hkDisplayAABB>::getCapacity(void) const;
// public: void hkArrayBase<class hkDisplayAABB>::clear(void);
// public: int hkArrayBase<class hkAabb>::getCapacity(void) const;
// public: void hkArrayBase<class hkAabb>::clear(void);
// [thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpSimulationIslandViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpSimulationIslandViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpSimulationIslandViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpSimulationIslandViewer@@SAXXZ");
//};

//protected: hkpSimulationIslandViewer::hkpSimulationIslandViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpSimulationIslandViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: virtual hkpSimulationIslandViewer::~hkpSimulationIslandViewer(void)
//{
//    mangled_ppc("??1hkpSimulationIslandViewer@@MAA@XZ");
//};

//protected: virtual void hkpSimulationIslandViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpSimulationIslandViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpSimulationIslandViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpSimulationIslandViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpSimulationIslandViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpSimulationIslandViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: static char const * hkpSimulationIslandViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpSimulationIslandViewer@@SAPBDXZ");
//};

//public: virtual int hkpSimulationIslandViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpSimulationIslandViewer@@UAAHXZ");
//};

//merged_83F433D8
//{
//    mangled_ppc("merged_83F433D8");
//};

//public: hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkDisplayAABB@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@VhkDisplayAABB@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkDisplayGeometry@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PAVhkDisplayGeometry@@UhkContainerTempAllocator@@@@QAAXH@Z");
//};

//public: hkArray<class hkAabb, struct hkContainerTempAllocator>::hkArray<class hkAabb, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkAabb@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkAabb, struct hkContainerTempAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@VhkAabb@@UhkContainerTempAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<class hkDisplayAABB>::hkArrayBase<class hkDisplayAABB>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkDisplayAABB@@@@QAA@XZ");
//};

//public: class hkDisplayAABB & hkArrayBase<class hkDisplayAABB>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@VhkDisplayAABB@@@@QAAAAVhkDisplayAABB@@H@Z");
//};

//public: int hkArrayBase<class hkDisplayAABB>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkDisplayAABB@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkDisplayAABB>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@VhkDisplayAABB@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::~hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkDisplayAABB@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkDisplayAABB>::~hkArrayBase<class hkDisplayAABB>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkDisplayAABB@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkAabb>::hkArrayBase<class hkAabb>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkAabb@@@@QAA@XZ");
//};

//public: class hkAabb & hkArrayBase<class hkAabb>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@VhkAabb@@@@QAAAAVhkAabb@@H@Z");
//};

//public: void hkArrayBase<class hkAabb>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@VhkAabb@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArrayBase<class hkDisplayGeometry *>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@PAVhkDisplayGeometry@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::~hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkDisplayGeometry@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkAabb, struct hkContainerTempAllocator>::~hkArray<class hkAabb, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkAabb@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkAabb>::~hkArrayBase<class hkAabb>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkAabb@@@@QAA@XZ");
//};

//public: void hkArray<class hkDisplayAABB, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkDisplayAABB@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkDisplayGeometry *, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkDisplayGeometry@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkAabb, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkAabb@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkDisplayAABB>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkDisplayAABB@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkDisplayAABB>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@VhkDisplayAABB@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkDisplayAABB>(class hkDisplayAABB *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkDisplayAABB@@@hkArrayUtil@@SAXPAVhkDisplayAABB@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkDisplayAABB>(class hkDisplayAABB *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkDisplayAABB@@@hkArrayUtil@@SAXPAVhkDisplayAABB@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<class hkAabb>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkAabb@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkAabb>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@VhkAabb@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkAabb>(class hkAabb *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkAabb@@@hkArrayUtil@@SAXPAVhkAabb@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkAabb>(class hkAabb *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkAabb@@@hkArrayUtil@@SAXPAVhkAabb@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<class hkDisplayGeometry *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkDisplayGeometry@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<class hkDisplayGeometry *>(class hkDisplayGeometry **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PAVhkDisplayGeometry@@@hkArrayUtil@@SAXPAPAVhkDisplayGeometry@@HU?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<class hkDisplayAABB>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkDisplayAABB@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkDisplayAABB>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkDisplayAABB@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkAabb>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkAabb@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkAabb>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkAabb@@@@QAAXXZ");
//};

//[thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSimulationIslandViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSimulationIslandViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpSimulationIslandViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSimulationIslandViewer@@OCI@AAPAXI@Z");
//};

