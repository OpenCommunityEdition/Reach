/* ---------- headers */

#include "havok\hkputilities\hkpRigidBodyCentreOfMassViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

float hkpRigidBodyCentreOfMassViewer::m_scale = 1.0f;
int hkpRigidBodyCentreOfMassViewer::m_tag;

void hkpRigidBodyCentreOfMassViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpRigidBodyCentreOfMassViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpRigidBodyCentreOfMassViewer(contexts);
}

char const * hkpRigidBodyCentreOfMassViewer::getName()
{
    return "Center of Mass";
}

int hkpRigidBodyCentreOfMassViewer::getProcessTag()
{
    return m_tag;
}

hkpRigidBodyCentreOfMassViewer::hkpRigidBodyCentreOfMassViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
}

void hkpRigidBodyCentreOfMassViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpRigidBodyCentreOfMassViewer::~hkpRigidBodyCentreOfMassViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            removeWorld(m_context->getWorld(i));
        }
    }
}

void hkpRigidBodyCentreOfMassViewer::worldRemovedCallback(hkpWorld * world)
{
    removeWorld(world);
}

void hkpRigidBodyCentreOfMassViewer::removeWorld(hkpWorld * world)
{
    world->markForWrite();
    world->removeEntityListener(this);
    world->removeWorldPostSimulationListener(this);

    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                entityRemovedCallback(entities[j]);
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
                entityRemovedCallback(entities[j]);
            }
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

void hkpRigidBodyCentreOfMassViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpRigidBodyCentreOfMassViewer::addWorld(hkpWorld * world)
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

void hkpRigidBodyCentreOfMassViewer::entityAddedCallback(hkpEntity * entity)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
    m_bodies.pushBack(rigidBody);
}

void hkpRigidBodyCentreOfMassViewer::entityRemovedCallback(hkpEntity * entity)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
    int index = m_bodies.indexOf(rigidBody);
    if (index >= 0)
    {
        m_bodies.removeAt(index);
    }
}

void hkpRigidBodyCentreOfMassViewer::postSimulationCallback(hkpWorld *)
{
    HK_MONITOR_TIMER("TthkpRigidBodyCentreOfMassViewer");
    for (int i = 0; i < m_bodies.getSize(); ++i)
    {
        float mass = m_bodies[i]->getMass();
        if (mass != 0.0f)
        {
            HK_MONITOR_TIMER("TtgetMassAndLines");
            hkVector4 center = m_bodies[i]->getCenterOfMassInWorld();
            hkVector4 x, y, z;
            x.setAddMul4(center, m_bodies[i]->getTransform().getRotation().getColumn(0), m_scale);
            y.setAddMul4(center, m_bodies[i]->getTransform().getRotation().getColumn(1), m_scale);
            z.setAddMul4(center, m_bodies[i]->getTransform().getRotation().getColumn(2), m_scale);
            HK_MONITOR_TIMER("Et");

            HK_MONITOR_TIMER("Ttdisplay3lines");
            int id = reinterpret_cast<int>(m_bodies[i]->getCollidable());
            m_displayHandler->displayLine(center, x, 0xffff0000, id, m_tag);
            m_displayHandler->displayLine(center, y, 0xff008000, id, m_tag);
            m_displayHandler->displayLine(center, z, 0xff0000ff, id, m_tag);
            HK_MONITOR_TIMER("Et");
        }
    }
    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpRigidBodyCentreOfMassViewer::`vftable'{for `hkpWorldPostSimulationListener'}; // "??_7hkpRigidBodyCentreOfMassViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpRigidBodyCentreOfMassViewer::`vftable'{for `hkpEntityListener'}; // "??_7hkpRigidBodyCentreOfMassViewer@@6BhkpEntityListener@@@"
// const hkpRigidBodyCentreOfMassViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpRigidBodyCentreOfMassViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpRigidBodyCentreOfMassViewer::`vftable'{for `hkProcess'}; // "??_7hkpRigidBodyCentreOfMassViewer@@6BhkProcess@@@"
// const hkpRigidBodyCentreOfMassViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpRigidBodyCentreOfMassViewer@@6BhkReferencedObject@@@"
// const hkpRigidBodyCentreOfMassViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpRigidBodyCentreOfMassViewer@@6BhkReferencedObject@@@"
// hkpRigidBodyCentreOfMassViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRigidBodyCentreOfMassViewer@@8"
// hkpRigidBodyCentreOfMassViewer::`RTTI Base Class Array'; // "??_R2hkpRigidBodyCentreOfMassViewer@@8"
// hkpRigidBodyCentreOfMassViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRigidBodyCentreOfMassViewer@@8"
// const hkpRigidBodyCentreOfMassViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpRigidBodyCentreOfMassViewer@@6BhkProcess@@@"
// const hkpRigidBodyCentreOfMassViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpRigidBodyCentreOfMassViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpRigidBodyCentreOfMassViewer::`RTTI Complete Object Locator'{for `hkpEntityListener'}; // "??_R4hkpRigidBodyCentreOfMassViewer@@6BhkpEntityListener@@@"
// const hkpRigidBodyCentreOfMassViewer::`RTTI Complete Object Locator'{for `hkpWorldPostSimulationListener'}; // "??_R4hkpRigidBodyCentreOfMassViewer@@6BhkpWorldPostSimulationListener@@@"
// public: static float hkpRigidBodyCentreOfMassViewer::m_scale; // "?m_scale@hkpRigidBodyCentreOfMassViewer@@2MA"
// class hkpRigidBodyCentreOfMassViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpRigidBodyCentreOfMassViewer@@@8"
// protected: static int hkpRigidBodyCentreOfMassViewer::m_tag; // "?m_tag@hkpRigidBodyCentreOfMassViewer@@1HA"

// public: static class hkProcess * hkpRigidBodyCentreOfMassViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpRigidBodyCentreOfMassViewer::registerViewer(void);
// protected: hkpRigidBodyCentreOfMassViewer::hkpRigidBodyCentreOfMassViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpRigidBodyCentreOfMassViewer::init(void);
// protected: virtual hkpRigidBodyCentreOfMassViewer::~hkpRigidBodyCentreOfMassViewer(void);
// protected: virtual void hkpRigidBodyCentreOfMassViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpRigidBodyCentreOfMassViewer::worldAddedCallback(class hkpWorld *);
// protected: void hkpRigidBodyCentreOfMassViewer::removeWorld(class hkpWorld *);
// protected: void hkpRigidBodyCentreOfMassViewer::addWorld(class hkpWorld *);
// protected: virtual void hkpRigidBodyCentreOfMassViewer::entityAddedCallback(class hkpEntity *);
// protected: virtual void hkpRigidBodyCentreOfMassViewer::entityRemovedCallback(class hkpEntity *);
// protected: virtual void hkpRigidBodyCentreOfMassViewer::postSimulationCallback(class hkpWorld *);
// public: static char const * hkpRigidBodyCentreOfMassViewer::getName(void);
// public: virtual int hkpRigidBodyCentreOfMassViewer::getProcessTag(void);
// merged_83F4FA08;
// [thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpRigidBodyCentreOfMassViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpRigidBodyCentreOfMassViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpRigidBodyCentreOfMassViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpRigidBodyCentreOfMassViewer@@SAXXZ");
//};

//protected: hkpRigidBodyCentreOfMassViewer::hkpRigidBodyCentreOfMassViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpRigidBodyCentreOfMassViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpRigidBodyCentreOfMassViewer::init(void)
//{
//    mangled_ppc("?init@hkpRigidBodyCentreOfMassViewer@@UAAXXZ");
//};

//protected: virtual hkpRigidBodyCentreOfMassViewer::~hkpRigidBodyCentreOfMassViewer(void)
//{
//    mangled_ppc("??1hkpRigidBodyCentreOfMassViewer@@MAA@XZ");
//};

//protected: virtual void hkpRigidBodyCentreOfMassViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpRigidBodyCentreOfMassViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpRigidBodyCentreOfMassViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpRigidBodyCentreOfMassViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpRigidBodyCentreOfMassViewer::removeWorld(class hkpWorld *)
//{
//    mangled_ppc("?removeWorld@hkpRigidBodyCentreOfMassViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpRigidBodyCentreOfMassViewer::addWorld(class hkpWorld *)
//{
//    mangled_ppc("?addWorld@hkpRigidBodyCentreOfMassViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpRigidBodyCentreOfMassViewer::entityAddedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityAddedCallback@hkpRigidBodyCentreOfMassViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpRigidBodyCentreOfMassViewer::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpRigidBodyCentreOfMassViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpRigidBodyCentreOfMassViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpRigidBodyCentreOfMassViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: static char const * hkpRigidBodyCentreOfMassViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpRigidBodyCentreOfMassViewer@@SAPBDXZ");
//};

//public: virtual int hkpRigidBodyCentreOfMassViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpRigidBodyCentreOfMassViewer@@UAAHXZ");
//};

//merged_83F4FA08
//{
//    mangled_ppc("merged_83F4FA08");
//};

//[thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyCentreOfMassViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyCentreOfMassViewer@@OCI@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyCentreOfMassViewer@@OCM@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpRigidBodyCentreOfMassViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRigidBodyCentreOfMassViewer@@OCA@AAPAXI@Z");
//};

