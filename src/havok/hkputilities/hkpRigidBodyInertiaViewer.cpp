#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkputilities\hkpRigidBodyInertiaViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkArrayInline.h"


#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

int hkpRigidBodyInertiaViewer::m_tag;

void hkpRigidBodyInertiaViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpRigidBodyInertiaViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpRigidBodyInertiaViewer(contexts);
}

char const * hkpRigidBodyInertiaViewer::getName()
{
    return "Inertia Tensors";
}

int hkpRigidBodyInertiaViewer::getProcessTag()
{
    return m_tag;
}

hkpRigidBodyInertiaViewer::hkpRigidBodyInertiaViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
}

void hkpRigidBodyInertiaViewer::init()
{
    if (m_context)
    {
        int numWorlds = m_context->getNumWorlds();
        for (int i = 0; i < numWorlds; ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpRigidBodyInertiaViewer::~hkpRigidBodyInertiaViewer()
{
    if (m_context)
    {
        int numWorlds = m_context->getNumWorlds();
        for (int i = 0; i < numWorlds; ++i)
        {
            removeWorld(m_context->getWorld(i));
        }
    }
}

void hkpRigidBodyInertiaViewer::worldRemovedCallback(hkpWorld * world)
{
    removeWorld(world);
}

void hkpRigidBodyInertiaViewer::removeWorld(hkpWorld * world)
{
    world->markForWrite();
    world->removeEntityListener(this);
    world->removeWorldPostSimulationListener(this);

    hkArray<hkpSimulationIsland *> const & activeIslands = world->getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        hkArray<hkpEntity *> const & entities = activeIslands[i]->getEntities();
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityRemovedCallback(entities[j]);
        }
    }

    hkArray<hkpSimulationIsland *> const & inactiveIslands = world->getInactiveSimulationIslands();
    for (int i = 0; i < inactiveIslands.getSize(); ++i)
    {
        hkArray<hkpEntity *> const & entities = inactiveIslands[i]->getEntities();
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityRemovedCallback(entities[j]);
        }
    }

    if (world->getFixedIsland())
    {
        hkArray<hkpEntity *> const & entities = world->getFixedIsland()->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            entityRemovedCallback(entities[i]);
        }
    }
    world->unmarkForWrite();
}

void hkpRigidBodyInertiaViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpRigidBodyInertiaViewer::addWorld(hkpWorld * world)
{
    world->markForWrite();
    world->addEntityListener(this);
    world->addWorldPostSimulationListener(this);

    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                entityAddedCallback(entities[j]);
            }
        }
    }

    {
        hkArray<hkpSimulationIsland *> const & islands = world->getInactiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                entityAddedCallback(entities[j]);
            }
        }
    }

    if (world->getFixedIsland())
    {
        hkArray<hkpEntity *> const & entities = world->getFixedIsland()->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            entityAddedCallback(entities[i]);
        }
    }
    world->unmarkForWrite();
}

void hkpRigidBodyInertiaViewer::entityAddedCallback(hkpEntity * entity)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
    m_bodies.pushBack(rigidBody);
}

void hkpRigidBodyInertiaViewer::entityRemovedCallback(hkpEntity * entity)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
    int index = m_bodies.indexOf(rigidBody);
    if (index >= 0)
    {
        m_bodies.removeAt(index);
    }
}

void hkpRigidBodyInertiaViewer::postSimulationCallback(hkpWorld *)
{
    HK_MONITOR_TIMER("TthkpRigidBodyInertiaViewer");
    HK_MONITOR_TIMER("TtgetProps");
    m_boxes.setSize(m_bodies.getSize());
    int numBoxes = 0;
    for (int i = 0; i < m_bodies.getSize(); ++i)
    {
        float mass = m_bodies[i]->getMass();
        if (mass != 0.0f)
        {
            hkMatrix3 inertiaLocal;
            m_bodies[i]->getInertiaLocal(inertiaLocal);
            float squaredY = (inertiaLocal(0, 0) - inertiaLocal(1, 1) + inertiaLocal(2, 2)) / mass * 6.0f;
            float boxSizeY = squaredY < 0.0f ? 0.0f : hkMath::sqrt(squaredY);
            float sz2 = inertiaLocal(0, 0) / mass * 12.0f - squaredY;
            float z = sz2 < 0.0f ? 0.0f : hkMath::sqrt(sz2);
            float sizeXSquared = inertiaLocal(2, 2) / mass * 12.0f - squaredY;
            float x = sizeXSquared < 0.0f ? 0.0f : hkMath::sqrt(sizeXSquared);
            float scale = 1.01f;
            hkVector4 halfExtents;
            halfExtents.set(scale * x * 0.5f, scale * boxSizeY * 0.5f, scale * z * 0.5f, 0.0f);

            hkTransform t = m_bodies[i]->getTransform();
            hkVector4 centerOfMass = m_bodies[i]->getCenterOfMassLocal();
            hkVector4 worldCenter;
            worldCenter.setRotatedDir(t.getRotation(), centerOfMass);
            worldCenter.add4(t.getTranslation());
            t.setTranslation(worldCenter);
            m_boxes[numBoxes++].setParameters(halfExtents, t);
        }
    }
    HK_MONITOR_TIMER("Et");

    HK_MONITOR_TIMER("TtsendProps");
    m_boxes.setSize(numBoxes);
    hkArray<hkDisplayGeometry *> geometries;
    geometries.setSize(m_boxes.getSize());
    for (int i = m_boxes.getSize() - 1; i >= 0; --i)
    {
        geometries[i] = &m_boxes[i];
    }
    m_displayHandler->displayGeometry(geometries, 0xffff00ff, 0, m_tag);
    HK_MONITOR_TIMER("Et");
    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpRigidBodyInertiaViewer::`vftable'{for `hkpWorldPostSimulationListener'}; // "??_7hkpRigidBodyInertiaViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpRigidBodyInertiaViewer::`vftable'{for `hkpEntityListener'}; // "??_7hkpRigidBodyInertiaViewer@@6BhkpEntityListener@@@"
// const hkpRigidBodyInertiaViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpRigidBodyInertiaViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpRigidBodyInertiaViewer::`vftable'{for `hkProcess'}; // "??_7hkpRigidBodyInertiaViewer@@6BhkProcess@@@"
// const hkpRigidBodyInertiaViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpRigidBodyInertiaViewer@@6BhkReferencedObject@@@"
// const hkpRigidBodyInertiaViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpRigidBodyInertiaViewer@@6BhkReferencedObject@@@"
// hkpRigidBodyInertiaViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRigidBodyInertiaViewer@@8"
// hkpRigidBodyInertiaViewer::`RTTI Base Class Array'; // "??_R2hkpRigidBodyInertiaViewer@@8"
// hkpRigidBodyInertiaViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRigidBodyInertiaViewer@@8"
// const hkpRigidBodyInertiaViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpRigidBodyInertiaViewer@@6BhkProcess@@@"
// const hkpRigidBodyInertiaViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpRigidBodyInertiaViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpRigidBodyInertiaViewer::`RTTI Complete Object Locator'{for `hkpEntityListener'}; // "??_R4hkpRigidBodyInertiaViewer@@6BhkpEntityListener@@@"
// const hkpRigidBodyInertiaViewer::`RTTI Complete Object Locator'{for `hkpWorldPostSimulationListener'}; // "??_R4hkpRigidBodyInertiaViewer@@6BhkpWorldPostSimulationListener@@@"
// class hkpRigidBodyInertiaViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpRigidBodyInertiaViewer@@@8"
// protected: static int hkpRigidBodyInertiaViewer::m_tag; // "?m_tag@hkpRigidBodyInertiaViewer@@1HA"

// public: static class hkProcess * hkpRigidBodyInertiaViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpRigidBodyInertiaViewer::registerViewer(void);
// protected: hkpRigidBodyInertiaViewer::hkpRigidBodyInertiaViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpRigidBodyInertiaViewer::init(void);
// protected: virtual hkpRigidBodyInertiaViewer::~hkpRigidBodyInertiaViewer(void);
// protected: virtual void hkpRigidBodyInertiaViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpRigidBodyInertiaViewer::worldAddedCallback(class hkpWorld *);
// protected: void hkpRigidBodyInertiaViewer::removeWorld(class hkpWorld *);
// protected: void hkpRigidBodyInertiaViewer::addWorld(class hkpWorld *);
// protected: virtual void hkpRigidBodyInertiaViewer::entityAddedCallback(class hkpEntity *);
// protected: virtual void hkpRigidBodyInertiaViewer::entityRemovedCallback(class hkpEntity *);
// protected: virtual void hkpRigidBodyInertiaViewer::postSimulationCallback(class hkpWorld *);
// public: static char const * hkpRigidBodyInertiaViewer::getName(void);
// public: virtual int hkpRigidBodyInertiaViewer::getProcessTag(void);
// merged_83F4A890;
// public: hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArrayBase<class hkpRigidBody *>::removeAt(int);
// public: hkArrayBase<class hkDisplayBox>::hkArrayBase<class hkDisplayBox>(void);
// public: class hkDisplayBox & hkArrayBase<class hkDisplayBox>::operator[](int);
// public: int hkArrayBase<class hkDisplayBox>::getSize(void) const;
// public: void hkArrayBase<class hkDisplayBox>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::~hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkDisplayBox>::~hkArrayBase<class hkDisplayBox>(void);
// public: void hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkDisplayBox>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkDisplayBox>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<class hkDisplayBox>(class hkDisplayBox *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<class hkDisplayBox>(class hkDisplayBox *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<class hkDisplayBox>::getCapacity(void) const;
// public: void hkArrayBase<class hkDisplayBox>::clear(void);
// [thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpRigidBodyInertiaViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpRigidBodyInertiaViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpRigidBodyInertiaViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpRigidBodyInertiaViewer@@SAXXZ");
//};

//protected: hkpRigidBodyInertiaViewer::hkpRigidBodyInertiaViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpRigidBodyInertiaViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpRigidBodyInertiaViewer::init(void)
//{
//    mangled_ppc("?init@hkpRigidBodyInertiaViewer@@UAAXXZ");
//};

//protected: virtual hkpRigidBodyInertiaViewer::~hkpRigidBodyInertiaViewer(void)
//{
//    mangled_ppc("??1hkpRigidBodyInertiaViewer@@MAA@XZ");
//};

//protected: virtual void hkpRigidBodyInertiaViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpRigidBodyInertiaViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpRigidBodyInertiaViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpRigidBodyInertiaViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpRigidBodyInertiaViewer::removeWorld(class hkpWorld *)
//{
//    mangled_ppc("?removeWorld@hkpRigidBodyInertiaViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpRigidBodyInertiaViewer::addWorld(class hkpWorld *)
//{
//    mangled_ppc("?addWorld@hkpRigidBodyInertiaViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpRigidBodyInertiaViewer::entityAddedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityAddedCallback@hkpRigidBodyInertiaViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpRigidBodyInertiaViewer::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpRigidBodyInertiaViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpRigidBodyInertiaViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpRigidBodyInertiaViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: static char const * hkpRigidBodyInertiaViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpRigidBodyInertiaViewer@@SAPBDXZ");
//};

//public: virtual int hkpRigidBodyInertiaViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpRigidBodyInertiaViewer@@UAAHXZ");
//};

//merged_83F4A890
//{
//    mangled_ppc("merged_83F4A890");
//};

//public: hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkDisplayBox@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@VhkDisplayBox@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<class hkpRigidBody *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAVhkpRigidBody@@@@QAAXH@Z");
//};

//public: hkArrayBase<class hkDisplayBox>::hkArrayBase<class hkDisplayBox>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkDisplayBox@@@@QAA@XZ");
//};

//public: class hkDisplayBox & hkArrayBase<class hkDisplayBox>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@VhkDisplayBox@@@@QAAAAVhkDisplayBox@@H@Z");
//};

//public: int hkArrayBase<class hkDisplayBox>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkDisplayBox@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkDisplayBox>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@VhkDisplayBox@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::~hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkDisplayBox@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkDisplayBox>::~hkArrayBase<class hkDisplayBox>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkDisplayBox@@@@QAA@XZ");
//};

//public: void hkArray<class hkDisplayBox, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkDisplayBox@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkDisplayBox>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkDisplayBox@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkDisplayBox>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@VhkDisplayBox@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkDisplayBox>(class hkDisplayBox *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkDisplayBox@@@hkArrayUtil@@SAXPAVhkDisplayBox@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkDisplayBox>(class hkDisplayBox *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkDisplayBox@@@hkArrayUtil@@SAXPAVhkDisplayBox@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<class hkDisplayBox>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkDisplayBox@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkDisplayBox>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkDisplayBox@@@@QAAXXZ");
//};

//[thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyInertiaViewer@@OCM@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyInertiaViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyInertiaViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyInertiaViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyInertiaViewer@@OCI@AAPAXI@Z");
//};

