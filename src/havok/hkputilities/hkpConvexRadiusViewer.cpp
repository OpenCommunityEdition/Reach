/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkputilities\hkpConvexRadiusViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkputilities/hkpConvexRadiusBuilder.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

static int const HK_DEFAULT_OBJECT_COLOR = hkColor::rgbFromChars(140, 240, 140, 140);
static int const HK_DEFAULT_FIXED_OBJECT_COLOR = hkColor::rgbFromChars(70, 200, 70, 140);

int hkpConvexRadiusViewer::m_tag;

void hkpConvexRadiusViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpConvexRadiusViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpConvexRadiusViewer(contexts);
}

char const * hkpConvexRadiusViewer::getName()
{
    return "Convex Radius";
}

int hkpConvexRadiusViewer::getProcessTag()
{
    return m_tag;
}

hkpConvexRadiusViewer::hkpConvexRadiusViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
    , m_fixedObjectColor(HK_DEFAULT_FIXED_OBJECT_COLOR)
    , m_objectColor(HK_DEFAULT_OBJECT_COLOR)
{
}

void hkpConvexRadiusViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpConvexRadiusViewer::~hkpConvexRadiusViewer()
{
    int numWorlds = m_data.getSize();
    for (int i = numWorlds - 1; i >= 0; --i)
    {
        removeWorld(i);
    }
}

void hkpConvexRadiusViewer::worldRemovedCallback(hkpWorld * world)
{
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        removeWorld(worldIndex);
    }
}

void hkpConvexRadiusViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpConvexRadiusViewer::addWorld(hkpWorld * world)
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

void hkpConvexRadiusViewer::entityAddedCallback(hkpEntity * entity)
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
                hkpConvexRadiusBuilder::hkpConvexRadiusBuilderEnvironment env;
                hkpConvexRadiusBuilder builder(env);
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
                                ".\\VisualDebugger\\Viewer\\Collide\\hkpConvexRadiusViewer.cpp", 167);
                        }
                        geometries.removeAt(i);
                    }
                }
            }

            if (geometries.getSize() > 0)
            {
                hkpCollidable const * collidable = body->getCollidable();
                unsigned long displayId = reinterpret_cast<unsigned long>(collidable) + 3;
                data->m_ids.pushBack(displayId);
                m_displayHandler->addGeometry(geometries, body->getTransform(), displayId, m_tag, 0);
                if (body->isFixed())
                {
                    m_displayHandler->setGeometryColor(m_fixedObjectColor, displayId, m_tag);
                }
                else
                {
                    m_displayHandler->setGeometryColor(m_objectColor, displayId, m_tag);
                }
            }
            for (int i = 0; i < geometries.getSize(); ++i)
            {
                delete geometries[i];
            }
        }
    }
}

void hkpConvexRadiusViewer::entityRemovedCallback(hkpEntity * entity)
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
        hkpCollidable const * collidable = body->getCollidable();
        {
            unsigned long displayId = reinterpret_cast<unsigned long>(collidable) + 3;
            m_displayHandler->removeGeometry(displayId, m_tag, 0);
            int index = data->m_ids.indexOf(displayId);
            if (index >= 0)
            {
                data->m_ids.removeAt(index);
            }
        }
    }
}

void hkpConvexRadiusViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpConvexRadiusViewer");
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpRigidBody * body = static_cast<hkpRigidBody *>(entities[j]);
                hkpCollidable const * collidable = body->getCollidable();
                unsigned long displayId = reinterpret_cast<unsigned long>(collidable) + 3;
                hkTransform transform;
                body->approxTransformAt(world->getCurrentTime(), transform);
                m_displayHandler->updateGeometry(transform, displayId, m_tag);
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpConvexRadiusViewer::removeAllGeometries(int index)
{
    WorldToEntityData * data = m_data[index];
    for (int i = 0; i < data->m_ids.getSize(); ++i)
    {
        m_displayHandler->removeGeometry(data->m_ids[i], m_tag, 0);
    }
    data->m_ids.setSize(0);
}

int hkpConvexRadiusViewer::findWorld(hkpWorld * world)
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

void hkpConvexRadiusViewer::removeWorld(int index)
{
    m_data[index]->m_world->markForWrite();
    m_data[index]->m_world->removeEntityListener(this);
    m_data[index]->m_world->removeWorldPostSimulationListener(this);
    removeAllGeometries(index);
    m_data[index]->m_world->unmarkForWrite();
    delete m_data[index];
    m_data.removeAt(index);
}

void hkpConvexRadiusViewer::inactiveEntityMovedCallback(hkpEntity * entity)
{
    hkpRigidBody * body = static_cast<hkpRigidBody *>(entity);
    unsigned long id = reinterpret_cast<unsigned long>(body->getCollidable());
    id += 3;
    m_displayHandler->updateGeometry(body->getTransform(), id, m_tag);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConvexRadiusViewer::`vftable'{for `hkpWorldPostSimulationListener'}; // "??_7hkpConvexRadiusViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpConvexRadiusViewer::`vftable'{for `hkpEntityListener'}; // "??_7hkpConvexRadiusViewer@@6BhkpEntityListener@@@"
// const hkpConvexRadiusViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpConvexRadiusViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpConvexRadiusViewer::`vftable'{for `hkProcess'}; // "??_7hkpConvexRadiusViewer@@6BhkProcess@@@"
// const hkpConvexRadiusViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpConvexRadiusViewer@@6BhkReferencedObject@@@"
// const hkpConvexRadiusViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpConvexRadiusViewer@@6BhkReferencedObject@@@"
// hkpConvexRadiusViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexRadiusViewer@@8"
// hkpConvexRadiusViewer::`RTTI Base Class Array'; // "??_R2hkpConvexRadiusViewer@@8"
// hkpConvexRadiusViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexRadiusViewer@@8"
// const hkpConvexRadiusViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpConvexRadiusViewer@@6BhkProcess@@@"
// const hkpConvexRadiusViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpConvexRadiusViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpConvexRadiusViewer::`RTTI Complete Object Locator'{for `hkpEntityListener'}; // "??_R4hkpConvexRadiusViewer@@6BhkpEntityListener@@@"
// const hkpConvexRadiusViewer::`RTTI Complete Object Locator'{for `hkpWorldPostSimulationListener'}; // "??_R4hkpConvexRadiusViewer@@6BhkpWorldPostSimulationListener@@@"
// class hkpConvexRadiusViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexRadiusViewer@@@8"
// protected: static int hkpConvexRadiusViewer::m_tag; // "?m_tag@hkpConvexRadiusViewer@@1HA"

// public: static class hkProcess * hkpConvexRadiusViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpConvexRadiusViewer::registerViewer(void);
// protected: hkpConvexRadiusViewer::hkpConvexRadiusViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpConvexRadiusViewer::init(void);
// protected: virtual hkpConvexRadiusViewer::~hkpConvexRadiusViewer(void);
// protected: virtual void hkpConvexRadiusViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpConvexRadiusViewer::worldAddedCallback(class hkpWorld *);
// protected: void hkpConvexRadiusViewer::addWorld(class hkpWorld *);
// protected: virtual void hkpConvexRadiusViewer::entityAddedCallback(class hkpEntity *);
// protected: virtual void hkpConvexRadiusViewer::entityRemovedCallback(class hkpEntity *);
// protected: virtual void hkpConvexRadiusViewer::postSimulationCallback(class hkpWorld *);
// protected: void hkpConvexRadiusViewer::removeAllGeometries(int);
// protected: int hkpConvexRadiusViewer::findWorld(class hkpWorld *);
// protected: void hkpConvexRadiusViewer::removeWorld(int);
// protected: virtual void hkpConvexRadiusViewer::inactiveEntityMovedCallback(class hkpEntity *);
// public: static char const * hkpConvexRadiusViewer::getName(void);
// public: virtual int hkpConvexRadiusViewer::getProcessTag(void);
// merged_83F4CF00;
// public: static void * hkpConvexRadiusViewer::WorldToEntityData::operator new(unsigned int);
// public: hkpConvexRadiusViewer::WorldToEntityData::WorldToEntityData(void);
// public: virtual hkpConvexRadiusBuilder::~hkpConvexRadiusBuilder(void);
// public: void * hkpConvexRadiusViewer::WorldToEntityData::`scalar deleting destructor'(unsigned int);
// public: static void hkpConvexRadiusViewer::WorldToEntityData::operator delete(void *);
// public: hkpConvexRadiusViewer::WorldToEntityData::~WorldToEntityData(void);
// public: hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::pushBack(struct hkpConvexRadiusViewer::WorldToEntityData *const &);
// public: hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>(void);
// public: struct hkpConvexRadiusViewer::WorldToEntityData *& hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::operator[](int);
// public: int hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::getSize(void) const;
// public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::removeAt(int);
// public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::_pushBack(class hkMemoryAllocator &, struct hkpConvexRadiusViewer::WorldToEntityData *const &);
// public: hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::~hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::~hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>(void);
// public: void hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkpConvexRadiusViewer::WorldToEntityData *>(struct hkpConvexRadiusViewer::WorldToEntityData **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkpConvexRadiusViewer::WorldToEntityData *>(struct hkpConvexRadiusViewer::WorldToEntityData **, int, struct hkpConvexRadiusViewer::WorldToEntityData *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::clear(void);
// [thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpConvexRadiusViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpConvexRadiusViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpConvexRadiusViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpConvexRadiusViewer@@SAXXZ");
//};

//protected: hkpConvexRadiusViewer::hkpConvexRadiusViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpConvexRadiusViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpConvexRadiusViewer::init(void)
//{
//    mangled_ppc("?init@hkpConvexRadiusViewer@@UAAXXZ");
//};

//protected: virtual hkpConvexRadiusViewer::~hkpConvexRadiusViewer(void)
//{
//    mangled_ppc("??1hkpConvexRadiusViewer@@MAA@XZ");
//};

//protected: virtual void hkpConvexRadiusViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpConvexRadiusViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpConvexRadiusViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpConvexRadiusViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpConvexRadiusViewer::addWorld(class hkpWorld *)
//{
//    mangled_ppc("?addWorld@hkpConvexRadiusViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpConvexRadiusViewer::entityAddedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityAddedCallback@hkpConvexRadiusViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpConvexRadiusViewer::entityRemovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?entityRemovedCallback@hkpConvexRadiusViewer@@MAAXPAVhkpEntity@@@Z");
//};

//protected: virtual void hkpConvexRadiusViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpConvexRadiusViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpConvexRadiusViewer::removeAllGeometries(int)
//{
//    mangled_ppc("?removeAllGeometries@hkpConvexRadiusViewer@@IAAXH@Z");
//};

//protected: int hkpConvexRadiusViewer::findWorld(class hkpWorld *)
//{
//    mangled_ppc("?findWorld@hkpConvexRadiusViewer@@IAAHPAVhkpWorld@@@Z");
//};

//protected: void hkpConvexRadiusViewer::removeWorld(int)
//{
//    mangled_ppc("?removeWorld@hkpConvexRadiusViewer@@IAAXH@Z");
//};

//protected: virtual void hkpConvexRadiusViewer::inactiveEntityMovedCallback(class hkpEntity *)
//{
//    mangled_ppc("?inactiveEntityMovedCallback@hkpConvexRadiusViewer@@MAAXPAVhkpEntity@@@Z");
//};

//public: static char const * hkpConvexRadiusViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpConvexRadiusViewer@@SAPBDXZ");
//};

//public: virtual int hkpConvexRadiusViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpConvexRadiusViewer@@UAAHXZ");
//};

//merged_83F4CF00
//{
//    mangled_ppc("merged_83F4CF00");
//};

//public: static void * hkpConvexRadiusViewer::WorldToEntityData::operator new(unsigned int)
//{
//    mangled_ppc("??2WorldToEntityData@hkpConvexRadiusViewer@@SAPAXI@Z");
//};

//public: hkpConvexRadiusViewer::WorldToEntityData::WorldToEntityData(void)
//{
//    mangled_ppc("??0WorldToEntityData@hkpConvexRadiusViewer@@QAA@XZ");
//};

//public: virtual hkpConvexRadiusBuilder::~hkpConvexRadiusBuilder(void)
//{
//    mangled_ppc("??1hkpConvexRadiusBuilder@@UAA@XZ");
//};

//public: void * hkpConvexRadiusViewer::WorldToEntityData::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GWorldToEntityData@hkpConvexRadiusViewer@@QAAPAXI@Z");
//};

//public: static void hkpConvexRadiusViewer::WorldToEntityData::operator delete(void *)
//{
//    mangled_ppc("??3WorldToEntityData@hkpConvexRadiusViewer@@SAXPAX@Z");
//};

//public: hkpConvexRadiusViewer::WorldToEntityData::~WorldToEntityData(void)
//{
//    mangled_ppc("??1WorldToEntityData@hkpConvexRadiusViewer@@QAA@XZ");
//};

//public: hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUWorldToEntityData@hkpConvexRadiusViewer@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::pushBack(struct hkpConvexRadiusViewer::WorldToEntityData *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUWorldToEntityData@hkpConvexRadiusViewer@@UhkContainerHeapAllocator@@@@QAAXABQAUWorldToEntityData@hkpConvexRadiusViewer@@@Z");
//};

//public: hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAA@XZ");
//};

//public: struct hkpConvexRadiusViewer::WorldToEntityData *& hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAAAAPAUWorldToEntityData@hkpConvexRadiusViewer@@H@Z");
//};

//public: int hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::_pushBack(class hkMemoryAllocator &, struct hkpConvexRadiusViewer::WorldToEntityData *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAAXAAVhkMemoryAllocator@@ABQAUWorldToEntityData@hkpConvexRadiusViewer@@@Z");
//};

//public: hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::~hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUWorldToEntityData@hkpConvexRadiusViewer@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::~hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpConvexRadiusViewer::WorldToEntityData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUWorldToEntityData@hkpConvexRadiusViewer@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpConvexRadiusViewer::WorldToEntityData *>(struct hkpConvexRadiusViewer::WorldToEntityData **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUWorldToEntityData@hkpConvexRadiusViewer@@@hkArrayUtil@@SAXPAPAUWorldToEntityData@hkpConvexRadiusViewer@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpConvexRadiusViewer::WorldToEntityData *>(struct hkpConvexRadiusViewer::WorldToEntityData **, int, struct hkpConvexRadiusViewer::WorldToEntityData *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUWorldToEntityData@hkpConvexRadiusViewer@@@hkArrayUtil@@SAXPAPAUWorldToEntityData@hkpConvexRadiusViewer@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkpConvexRadiusViewer::WorldToEntityData *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUWorldToEntityData@hkpConvexRadiusViewer@@@@QAAXXZ");
//};

//[thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexRadiusViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexRadiusViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexRadiusViewer@@OCI@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpConvexRadiusViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexRadiusViewer@@OCM@AAPAXI@Z");
//};

