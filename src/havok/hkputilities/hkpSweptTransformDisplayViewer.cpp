/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkputilities\hkpSweptTransformDisplayViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkputilities/hkpShapeDisplayBuilder.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

static int const HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T0 = hkColor::rgbFromChars(200, 200, 255, 80);
static int const HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T1 = hkColor::rgbFromChars(200, 255, 200, 150);

int hkpSweptTransformDisplayViewer::m_tag;

void hkpSweptTransformDisplayViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpSweptTransformDisplayViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpSweptTransformDisplayViewer(contexts);
}

char const * hkpSweptTransformDisplayViewer::getName()
{
    return "Swept Transforms";
}

int hkpSweptTransformDisplayViewer::getProcessTag()
{
    return m_tag;
}

hkpSweptTransformDisplayViewer::hkpSweptTransformDisplayViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
}

void hkpSweptTransformDisplayViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpSweptTransformDisplayViewer::~hkpSweptTransformDisplayViewer()
{
    int numWorlds = m_data.getSize();
    for (int i = numWorlds - 1; i >= 0; --i)
    {
        removeWorld(i);
    }
}

void hkpSweptTransformDisplayViewer::worldRemovedCallback(hkpWorld * world)
{
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        removeWorld(worldIndex);
    }
}

void hkpSweptTransformDisplayViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpSweptTransformDisplayViewer::addWorld(hkpWorld * world)
{
    world->markForWrite();
    world->addEntityListener(this);
    world->addWorldPostSimulationListener(this);

    WorldToEntityData * data = new WorldToEntityData;
    data->m_world = world;
    m_data.pushBack(data);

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

    {
        hkArray<hkpEntity *> const & entities = world->getFixedIsland()->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            entityAddedCallback(entities[i]);
        }
    }
    world->unmarkForWrite();
}

void hkpSweptTransformDisplayViewer::entityAddedCallback(hkpEntity * entity)
{
    if (!entity->getCollidable()->getShape())
    {
        return;
    }
    hkpWorld * world = entity->getWorld();
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        WorldToEntityData * data = m_data[worldIndex];
        hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
        {
            hkArray<hkDisplayGeometry *> geometries;
            {
                hkpShapeDisplayBuilder::hkpShapeDisplayBuilderEnvironment env;
                hkpShapeDisplayBuilder builder(env);
                builder.buildDisplayGeometries(body->getCollidable()->getShape(), geometries);
                for (int i = geometries.getSize() - 1; i >= 0; --i)
                {
                    if (geometries[i]->getType() == HK_DISPLAY_CONVEX && !geometries[i]->getGeometry())
                    {
                        {
                            char buf[512];
                            hkErrStream ostr(buf, sizeof(buf));
                            ostr << "Unable to build display geometry from hkpShape geometry data";
                            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf,
                                ".\\VisualDebugger\\Viewer\\Dynamics\\hkpSweptTransformDisplayViewer.cpp", 168);
                        }
                        geometries.removeAt(i);
                    }
                }
            }

            if (geometries.getSize() > 0)
            {
                if (body->isFixed())
                {
                    // A fixed body has no swept motion to display.
                }
                else
                {
                    unsigned long id = reinterpret_cast<unsigned long>(body->getCollidable()) + 1;
                    data->m_ids.pushBack(id);
                    hkTransform transformAtT0;
                    hkSweptTransformUtil::calcTransAtT0(body->getRigidMotion()->getMotionState()->getSweptTransform(), transformAtT0);
                    hkTransform transformAtT1;
                    hkSweptTransformUtil::calcTransAtT1(body->getRigidMotion()->getMotionState()->getSweptTransform(), transformAtT1);
                    m_displayHandler->addGeometry(geometries, transformAtT0, id, m_tag, 0);
                    m_displayHandler->setGeometryColor(HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T0, id, m_tag);

                    id = reinterpret_cast<unsigned long>(body->getCollidable()) + 2;
                    data->m_ids.pushBack(id);
                    m_displayHandler->addGeometry(geometries, transformAtT1, id, m_tag, 0);
                    m_displayHandler->setGeometryColor(HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T1, id, m_tag);
                }
            }
            for (int i = 0; i < geometries.getSize(); ++i)
            {
                delete geometries[i];
            }
        }
    }
}

void hkpSweptTransformDisplayViewer::entityRemovedCallback(hkpEntity * entity)
{
    if (!entity->getCollidable()->getShape())
    {
        return;
    }
    hkpWorld * world = entity->getWorld();
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        WorldToEntityData * data = m_data[worldIndex];
        hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
        unsigned long id = reinterpret_cast<unsigned long>(body->getCollidable()) + 1;
        m_displayHandler->removeGeometry(id, m_tag, 0);
        {
            int index = data->m_ids.indexOf(id);
            if (index >= 0)
            {
                data->m_ids.removeAt(index);
            }
        }
        id = reinterpret_cast<unsigned long>(body->getCollidable()) + 2;
        m_displayHandler->removeGeometry(id, m_tag, 0);
        {
            int index = data->m_ids.indexOf(id);
            if (index >= 0)
            {
                data->m_ids.removeAt(index);
            }
        }
    }
}

void hkpSweptTransformDisplayViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpSweptTransformDisplayViewer");
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpRigidBody * body = static_cast<hkpRigidBody *>(entities[j]);
                {
                    hkTransform transform;
                    hkSweptTransformUtil::calcTransAtT0(body->getRigidMotion()->getMotionState()->getSweptTransform(), transform);
                    unsigned long displayId = reinterpret_cast<unsigned long>(body->getCollidable()) + 1;
                    m_displayHandler->updateGeometry(transform, displayId, m_tag);
                }
                {
                    hkTransform transform;
                    hkSweptTransformUtil::calcTransAtT1(body->getRigidMotion()->getMotionState()->getSweptTransform(), transform);
                    unsigned long displayId = reinterpret_cast<unsigned long>(body->getCollidable()) + 2;
                    m_displayHandler->updateGeometry(transform, displayId, m_tag);
                }
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpSweptTransformDisplayViewer::removeAllGeometries(int index)
{
    WorldToEntityData * data = m_data[index];
    for (int i = 0; i < data->m_ids.getSize(); ++i)
    {
        m_displayHandler->removeGeometry(data->m_ids[i], m_tag, 0);
    }
    data->m_ids.setSize(0);
}

int hkpSweptTransformDisplayViewer::findWorld(hkpWorld * world)
{
    int numWorlds = m_data.getSize();
    for (int i = 0; i < numWorlds; ++i)
    {
        if (m_data[i]->m_world == world)
        {
            return i;
        }
    }
    return -1;
}

void hkpSweptTransformDisplayViewer::removeWorld(int index)
{
    m_data[index]->m_world->markForWrite();
    m_data[index]->m_world->removeEntityListener(this);
    m_data[index]->m_world->removeWorldPostSimulationListener(this);
    removeAllGeometries(index);
    m_data[index]->m_world->unmarkForWrite();
    delete m_data[index];
    m_data.removeAt(index);
}

void hkpSweptTransformDisplayViewer::inactiveEntityMovedCallback(hkpEntity * entity)
{
    hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
    {
        hkTransform transform;
        hkSweptTransformUtil::calcTransAtT0(body->getRigidMotion()->getMotionState()->getSweptTransform(), transform);
        unsigned long displayId = reinterpret_cast<unsigned long>(body->getCollidable()) + 1;
        m_displayHandler->updateGeometry(transform, displayId, m_tag);
    }
    {
        unsigned long displayId = reinterpret_cast<unsigned long>(body->getCollidable()) + 2;
        hkTransform transform;
        hkSweptTransformUtil::calcTransAtT1(body->getRigidMotion()->getMotionState()->getSweptTransform(), transform);
        m_displayHandler->updateGeometry(transform, displayId, m_tag);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSweptTransformDisplayViewer::`vftable'{for `hkpWorldPostSimulationListener'}; // "??_7hkpSweptTransformDisplayViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpSweptTransformDisplayViewer::`vftable'{for `hkpEntityListener'}; // "??_7hkpSweptTransformDisplayViewer@@6BhkpEntityListener@@@"
// const hkpSweptTransformDisplayViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpSweptTransformDisplayViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpSweptTransformDisplayViewer::`vftable'{for `hkProcess'}; // "??_7hkpSweptTransformDisplayViewer@@6BhkProcess@@@"
// const hkpSweptTransformDisplayViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpSweptTransformDisplayViewer@@6BhkReferencedObject@@@"
// const hkpSweptTransformDisplayViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpSweptTransformDisplayViewer@@6BhkReferencedObject@@@"
// hkpSweptTransformDisplayViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSweptTransformDisplayViewer@@8"
// hkpSweptTransformDisplayViewer::`RTTI Base Class Array'; // "??_R2hkpSweptTransformDisplayViewer@@8"
// hkpSweptTransformDisplayViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSweptTransformDisplayViewer@@8"
// const hkpSweptTransformDisplayViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpSweptTransformDisplayViewer@@6BhkProcess@@@"
// const hkpSweptTransformDisplayViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpSweptTransformDisplayViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpSweptTransformDisplayViewer::`RTTI Complete Object Locator'{for `hkpEntityListener'}; // "??_R4hkpSweptTransformDisplayViewer@@6BhkpEntityListener@@@"
// const hkpSweptTransformDisplayViewer::`RTTI Complete Object Locator'{for `hkpWorldPostSimulationListener'}; // "??_R4hkpSweptTransformDisplayViewer@@6BhkpWorldPostSimulationListener@@@"
// class hkpSweptTransformDisplayViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpSweptTransformDisplayViewer@@@8"
// protected: static int hkpSweptTransformDisplayViewer::m_tag; // "?m_tag@hkpSweptTransformDisplayViewer@@1HA"

// public: static class hkProcess * hkpSweptTransformDisplayViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpSweptTransformDisplayViewer::registerViewer(void);
// protected: hkpSweptTransformDisplayViewer::hkpSweptTransformDisplayViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpSweptTransformDisplayViewer::init(void);
// protected: virtual hkpSweptTransformDisplayViewer::~hkpSweptTransformDisplayViewer(void);
// protected: virtual void hkpSweptTransformDisplayViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpSweptTransformDisplayViewer::worldAddedCallback(class hkpWorld *);
// protected: void hkpSweptTransformDisplayViewer::addWorld(class hkpWorld *);
// protected: virtual void hkpSweptTransformDisplayViewer::entityAddedCallback(class hkpEntity *);
// protected: virtual void hkpSweptTransformDisplayViewer::entityRemovedCallback(class hkpEntity *);
// protected: virtual void hkpSweptTransformDisplayViewer::postSimulationCallback(class hkpWorld *);
// protected: void hkpSweptTransformDisplayViewer::removeAllGeometries(int);
// protected: int hkpSweptTransformDisplayViewer::findWorld(class hkpWorld *);
// protected: void hkpSweptTransformDisplayViewer::removeWorld(int);
// protected: virtual void hkpSweptTransformDisplayViewer::inactiveEntityMovedCallback(class hkpEntity *);
// public: static char const * hkpSweptTransformDisplayViewer::getName(void);
// public: virtual int hkpSweptTransformDisplayViewer::getProcessTag(void);
// merged_83F4CF00;
// public: static void * hkpSweptTransformDisplayViewer::WorldToEntityData::operator new(unsigned int);
// public: hkpSweptTransformDisplayViewer::WorldToEntityData::WorldToEntityData(void);
// public: virtual hkpShapeDisplayBuilder::~hkpShapeDisplayBuilder(void);
// public: void * hkpSweptTransformDisplayViewer::WorldToEntityData::`scalar deleting destructor'(unsigned int);
// public: static void hkpSweptTransformDisplayViewer::WorldToEntityData::operator delete(void *);
// public: hkpSweptTransformDisplayViewer::WorldToEntityData::~WorldToEntityData(void);
// public: hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::pushBack(struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &);
// public: hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(void);
// public: struct hkpSweptTransformDisplayViewer::WorldToEntityData *& hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::operator[](int);
// public: int hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::getSize(void) const;
// public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::removeAt(int);
// public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::_pushBack(class hkMemoryAllocator &, struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &);
// public: hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::~hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::~hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(void);
// public: void hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(struct hkpSweptTransformDisplayViewer::WorldToEntityData **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(struct hkpSweptTransformDisplayViewer::WorldToEntityData **, int, struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::clear(void);
// [thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpSweptTransformDisplayViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpSweptTransformDisplayViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpSweptTransformDisplayViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpSweptTransformDisplayViewer@@SAXXZ");
//};

//protected: hkpSweptTransformDisplayViewer::hkpSweptTransformDisplayViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpSweptTransformDisplayViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpSweptTransformDisplayViewer::init(void)
//{
//    mangled_ppc("?init@hkpSweptTransformDisplayViewer@@UAAXXZ");
//};

//protected: virtual hkpSweptTransformDisplayViewer::~hkpSweptTransformDisplayViewer(void)
//{
//    mangled_ppc("??1hkpSweptTransformDisplayViewer@@MAA@XZ");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpSweptTransformDisplayViewer::addWorld(class hkpWorld *)
//{
//    mangled_ppc("?addWorld@hkpSweptTransformDisplayViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::entityAddedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityAddedCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpSweptTransformDisplayViewer::removeAllGeometries(int)
//{
//    mangled_ppc("?removeAllGeometries@hkpSweptTransformDisplayViewer@@IAAXH@Z");
//};

//protected: int hkpSweptTransformDisplayViewer::findWorld(class hkpWorld *)
//{
//    mangled_ppc("?findWorld@hkpSweptTransformDisplayViewer@@IAAHPAVhkpWorld@@@Z");
//};

//protected: void hkpSweptTransformDisplayViewer::removeWorld(int)
//{
//    mangled_ppc("?removeWorld@hkpSweptTransformDisplayViewer@@IAAXH@Z");
//};

//protected: virtual void hkpSweptTransformDisplayViewer::inactiveEntityMovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?inactiveEntityMovedCallback@hkpSweptTransformDisplayViewer@@MAAXPAVhkpEntity@@@Z");
//};

//public: static char const * hkpSweptTransformDisplayViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpSweptTransformDisplayViewer@@SAPBDXZ");
//};

//public: virtual int hkpSweptTransformDisplayViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpSweptTransformDisplayViewer@@UAAHXZ");
//};

//merged_83F4CF00
//{
//    mangled_ppc("merged_83F4CF00");
//};

//public: static void * hkpSweptTransformDisplayViewer::WorldToEntityData::operator new(unsigned int)
//{
//    mangled_ppc("??2WorldToEntityData@hkpSweptTransformDisplayViewer@@SAPAXI@Z");
//};

//public: hkpSweptTransformDisplayViewer::WorldToEntityData::WorldToEntityData(void)
//{
//    mangled_ppc("??0WorldToEntityData@hkpSweptTransformDisplayViewer@@QAA@XZ");
//};

//public: virtual hkpShapeDisplayBuilder::~hkpShapeDisplayBuilder(void)
//{
//    mangled_ppc("??1hkpShapeDisplayBuilder@@UAA@XZ");
//};

//public: void * hkpSweptTransformDisplayViewer::WorldToEntityData::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GWorldToEntityData@hkpSweptTransformDisplayViewer@@QAAPAXI@Z");
//};

//public: static void hkpSweptTransformDisplayViewer::WorldToEntityData::operator delete(void *)
//{
//    mangled_ppc("??3WorldToEntityData@hkpSweptTransformDisplayViewer@@SAXPAX@Z");
//};

//public: hkpSweptTransformDisplayViewer::WorldToEntityData::~WorldToEntityData(void)
//{
//    mangled_ppc("??1WorldToEntityData@hkpSweptTransformDisplayViewer@@QAA@XZ");
//};

//public: hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::pushBack(struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@UhkContainerHeapAllocator@@@@QAAXABQAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@Z");
//};

//public: hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAA@XZ");
//};

//public: struct hkpSweptTransformDisplayViewer::WorldToEntityData *& hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAAAAPAUWorldToEntityData@hkpSweptTransformDisplayViewer@@H@Z");
//};

//public: int hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::_pushBack(class hkMemoryAllocator &, struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAAXAAVhkMemoryAllocator@@ABQAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@Z");
//};

//public: hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::~hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::~hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpSweptTransformDisplayViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(struct hkpSweptTransformDisplayViewer::WorldToEntityData **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@hkArrayUtil@@SAXPAPAUWorldToEntityData@hkpSweptTransformDisplayViewer@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>(struct hkpSweptTransformDisplayViewer::WorldToEntityData **, int, struct hkpSweptTransformDisplayViewer::WorldToEntityData *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@hkArrayUtil@@SAXPAPAUWorldToEntityData@hkpSweptTransformDisplayViewer@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkpSweptTransformDisplayViewer::WorldToEntityData *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUWorldToEntityData@hkpSweptTransformDisplayViewer@@@@QAAXXZ");
//};

//[thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSweptTransformDisplayViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSweptTransformDisplayViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSweptTransformDisplayViewer@@OCI@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpSweptTransformDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSweptTransformDisplayViewer@@OCM@AAPAXI@Z");
//};

