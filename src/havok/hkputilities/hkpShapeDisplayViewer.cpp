/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkputilities\hkpShapeDisplayViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkString.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpPropertyClass.h"
#include "havok/hkvisualize/hkDisplayConvex.h"
#include "havok/hkbase/hkColor.h"
#include "havok/hkputilities/hkpShapeDisplayBuilder.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

static int const HK_SHAPE_DISPLAY_VIEWER_DEFAULT_OBJECT_COLOR = hkColor::rgbFromChars(240, 240, 240, 255);
static int const HK_SHAPE_DISPLAY_VIEWER_DEFAULT_FIXED_OBJECT_COLOR = hkColor::rgbFromChars(120, 120, 120, 255);

int hkpShapeDisplayViewer::m_tag;

void hkpShapeDisplayViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpShapeDisplayViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpShapeDisplayViewer(contexts);
}

char const * hkpShapeDisplayViewer::getName()
{
    return "Shapes";
}

int hkpShapeDisplayViewer::getProcessTag()
{
    return m_tag;
}

hkpShapeDisplayViewer::hkpShapeDisplayViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
    m_updateTransforms = true;
    m_instancing = false;
    m_cacheBodies = false;
    m_createBodies = true;
    m_autoGeometry = true;
    m_autoColor = true;
    m_overrideColor = false;
    m_fixedObjectColor = HK_SHAPE_DISPLAY_VIEWER_DEFAULT_FIXED_OBJECT_COLOR;
    m_objectColor = HK_SHAPE_DISPLAY_VIEWER_DEFAULT_OBJECT_COLOR;
    m_time = -1.0f;

    int numContexts = contexts.getSize();
    for (int i = 0; i < numContexts; ++i)
    {
        if (hkString::strCmp("ShapeDisplayViewerOptions", contexts[i]->getType()) == 0)
        {
            hkpShapeDisplayViewerOptions * options = static_cast<hkpShapeDisplayViewerOptions *>(contexts[i]);
            m_updateTransforms = options->m_updateTransforms;
            break;
        }
    }
}

void hkpShapeDisplayViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpShapeDisplayViewer::~hkpShapeDisplayViewer()
{
    int numWorlds = m_data.getSize();
    for (int i = numWorlds - 1; i >= 0; --i)
    {
        removeWorld(i);
    }
}

void hkpShapeDisplayViewer::worldRemovedCallback(hkpWorld * world)
{
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        removeWorld(worldIndex);
    }
}

void hkpShapeDisplayViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpShapeDisplayViewer::addWorld(hkpWorld * world)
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

void hkpShapeDisplayViewer::setInstancingEnabled(bool enabled)
{
    m_instancing = enabled;
}

void hkpShapeDisplayViewer::setAutoColorMode(bool enabled)
{
    m_autoColor = enabled;
}

void hkpShapeDisplayViewer::setDisplayBodyCachingEnabled(bool enabled)
{
    m_cacheBodies = enabled;
}

void hkpShapeDisplayViewer::setDisplayBodyCreateEnabled(bool enabled)
{
    m_createBodies = enabled;
}

void hkpShapeDisplayViewer::setAutoGeometryCreation(bool enabled)
{
    m_autoGeometry = enabled;
}

enum DisplayProperty
{
    DISPLAY_COLOR = 4400,
    DISPLAY_GEOMETRY = 4401,
    DISPLAY_ID = 4404,
    DISPLAY_SHAPE = 4405,
    SHARED_DISPLAY_GEOMETRY = 4406,
    LOCAL_PROXY_SHAPE = 4660,
    PROXY_SHAPE = 4661
};

hkpShape const * _getProxyShape(hkpEntity * entity, bool local, bool & skip)
{
    hkpShape const * tempShape = static_cast<hkpShape const *>(entity->getProperty(DISPLAY_SHAPE).getPtr());
    hkpShape const * localShape = static_cast<hkpShape const *>(entity->getProperty(PROXY_SHAPE).getPtr());
    hkpShape const * shape = static_cast<hkpShape const *>(entity->getProperty(LOCAL_PROXY_SHAPE).getPtr());
    hkpShape const * displayShape = HK_NULL;
    skip = false;
    if (local && entity->hasProperty(LOCAL_PROXY_SHAPE))
    {
        if (!shape)
        {
            skip = true;
            return HK_NULL;
        }
        displayShape = shape;
    }
    if (!displayShape)
    {
        if (entity->hasProperty(PROXY_SHAPE))
        {
            if (!localShape)
            {
                skip = true;
                return HK_NULL;
            }
            displayShape = localShape;
        }
        else if (entity->hasProperty(DISPLAY_SHAPE))
        {
            if (!tempShape)
            {
                skip = true;
                return HK_NULL;
            }
            displayShape = tempShape;
        }
    }
    return displayShape;
}

void hkpShapeDisplayViewer::entityAddedCallback(hkpEntity * entity)
{
    bool isLocal = !m_inStream && !m_outStream;
    bool skipDisplay;
    hkpShape const * proxy = _getProxyShape(entity, isLocal, skipDisplay);
    if (skipDisplay)
    {
        return;
    }
    hkpWorld * simulationWorld = entity->getWorld();
    int entryIndex = findWorld(simulationWorld);
    if (entryIndex >= 0)
    {
        WorldToEntityData * data = m_data[entryIndex];
        hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
        hkpShape const * shape = proxy;
        if (!shape)
        {
            shape = rigidBody->getCollidable()->getShape();
        }
        if (!shape)
        {
            return;
        }

        bool geometryCached = false;
        if (m_cacheBodies)
        {
            unsigned long found = m_cache.getWithDefault(shape, 0);
            geometryCached = found > 0;
            if (!found)
            {
                m_cache.insert(shape, 1);
            }
        }
        unsigned long originalId = 0;
        if (m_instancing)
        {
            originalId = m_instances.getWithDefault(shape, 0);
        }
        hkInplaceArray<hkDisplayGeometry *, 8> displayGeometries;
        unsigned char deleteGeometry = true;
        if (!originalId && !geometryCached && m_createBodies && m_autoGeometry)
        {
            hkGeometry * sourceGeometry = static_cast<hkGeometry *>(rigidBody->getProperty(SHARED_DISPLAY_GEOMETRY).getPtr());
            hkGeometry * geometry = static_cast<hkGeometry *>(rigidBody->getProperty(DISPLAY_GEOMETRY).getPtr());
            if (sourceGeometry || geometry)
            {
                deleteGeometry = sourceGeometry == HK_NULL;
                if (geometry)
                {
                    rigidBody->removeProperty(DISPLAY_GEOMETRY);
                }
                hkDisplayGeometry * display = new hkDisplayConvex(sourceGeometry ? sourceGeometry : geometry);
                display->getTransform().setIdentity();
                displayGeometries.pushBackUnchecked(display);
            }
            else
            {
                hkpShapeDisplayBuilder::hkpShapeDisplayBuilderEnvironment env;
                hkpShapeDisplayBuilder builder(env);
                builder.buildDisplayGeometries(shape, displayGeometries);
                for (int i = displayGeometries.getSize() - 1; i >= 0; --i)
                {
                    if (displayGeometries[i]->getType() == HK_DISPLAY_CONVEX && !displayGeometries[i]->getGeometry())
                    {
                        {
                            char buf[512];
                            hkErrStream ostr(buf, sizeof(buf));
                            ostr << "Unable to build display geometry from hkpShape geometry data";
                            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf,
                                ".\\VisualDebugger\\Viewer\\Collide\\hkpShapeDisplayViewer.cpp", 316);
                        }
                        displayGeometries.removeAt(i);
                    }
                }
                hkpShape * proxyToRelease = static_cast<hkpShape *>(entity->getProperty(DISPLAY_SHAPE).getPtr());
                if (proxyToRelease && proxyToRelease == proxy)
                {
                    proxyToRelease->removeReference();
                    entity->removeProperty(DISPLAY_SHAPE);
                }
            }
        }

        unsigned long id = getId(rigidBody);
        data->m_ids.pushBack(id);
        if (!originalId && (displayGeometries.getSize() > 0 || geometryCached || !m_autoGeometry))
        {
            m_displayHandler->addGeometry(displayGeometries, rigidBody->getTransform(), id, m_tag, reinterpret_cast<unsigned long>(shape));
            if (m_instancing)
            {
                m_instances.insert(shape, id);
                m_counts.insert(shape, 1);
            }
            int color = rigidBody->getProperty(DISPLAY_COLOR).getInt();
            if (m_autoColor && (m_overrideColor || !color))
            {
                if (rigidBody->isFixed())
                {
                    color = m_fixedObjectColor;
                }
                else
                {
                    color = m_objectColor;
                }
            }
            if (color)
            {
                m_displayHandler->setGeometryColor(color, id, m_tag);
            }
        }
        else if (originalId)
        {
            unsigned long currentNum = m_counts.getWithDefault(shape, 1);
            ++currentNum;
            m_counts.insert(shape, currentNum);
            m_displayHandler->addGeometryInstance(originalId, rigidBody->getTransform(), id, m_tag, reinterpret_cast<unsigned long>(shape));
        }
        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            if (!deleteGeometry)
            {
                displayGeometries[i]->m_geometry = HK_NULL;
            }
            delete displayGeometries[i];
        }
    }
}

void hkpShapeDisplayViewer::entityRemovedCallback(hkpEntity * entity)
{
    bool isLocal = !m_inStream && !m_outStream;
    bool skipDisplay;
    hkpShape const * proxy = _getProxyShape(entity, isLocal, skipDisplay);
    hkpWorld * simulationWorld = entity->getWorld();
    int entryIndex = findWorld(simulationWorld);
    if (entryIndex >= 0)
    {
        WorldToEntityData * data = m_data[entryIndex];
        hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
        hkpShape const * shape = proxy;
        if (!shape)
        {
            shape = rigidBody->getCollidable()->getShape();
        }
        unsigned long id = getId(rigidBody);
        m_displayHandler->removeGeometry(id, m_tag, reinterpret_cast<unsigned long>(shape));
        if (m_instancing && shape)
        {
            unsigned long currentNum = m_counts.getWithDefault(shape, 0);
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\VisualDebugger\\Viewer\\Collide\\hkpShapeDisplayViewer.cpp"
#line 414
            HK_ASSERT(0x23eefc3b, currentNum > 0);
            --currentNum;
            if (!currentNum)
            {
                m_instances.remove(shape);
                m_counts.remove(shape);
            }
            else
            {
                m_counts.insert(shape, currentNum);
            }
        }
        int entryIndex = data->m_ids.indexOf(id);
        if (entryIndex >= 0)
        {
            data->m_ids.removeAt(entryIndex);
        }
    }
}

void hkpShapeDisplayViewer::clearCache()
{
    m_cache.clear();
}

void hkpShapeDisplayViewer::synchronizeTransforms(hkDebugDisplayHandler * handler, hkpWorld * world)
{
    float time = m_time > 0 ? m_time : world->getCurrentTime();
    handler->lockForUpdate();
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entities[j]);
                unsigned long id = getId(rigidBody);
                hkTransform transform;
                rigidBody->approxTransformAt(time, transform);
                handler->updateGeometry(transform, id, m_tag);
            }
        }
    }
    static bool const updateInactive = false;
    static bool const updateFixed = false;
    if (updateInactive)
    {
        hkArray<hkpSimulationIsland *> const & islands = world->getInactiveSimulationIslands();
        for (int i = 0; i < islands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = islands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entities[j]);
                unsigned long id = getId(rigidBody);
                handler->updateGeometry(rigidBody->getTransform(), id, m_tag);
            }
        }
    }
    if (updateFixed)
    {
        hkArray<hkpEntity *> const & entities = world->getFixedIsland()->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entities[i]);
            unsigned long id = getId(rigidBody);
            handler->updateGeometry(rigidBody->getTransform(), id, m_tag);
        }
    }
    handler->unlockForUpdate();
}

void hkpShapeDisplayViewer::synchronizeTransforms(hkpWorld * world)
{
    synchronizeTransforms(m_displayHandler, world);
}

void hkpShapeDisplayViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpShapeDisplayViewer");
    if (!m_updateTransforms)
    {
        HK_MONITOR_TIMER("Et");
        return;
    }
    synchronizeTransforms(m_displayHandler, world);
    HK_MONITOR_TIMER("Et");
}

void hkpShapeDisplayViewer::removeAllGeometries(int index)
{
    WorldToEntityData * data = m_data[index];
    for (int i = 0; i < data->m_ids.getSize(); ++i)
    {
        hkpShape const * shape = reinterpret_cast<hkpCollidable const *>(data->m_ids[i])->getShape();
        m_displayHandler->removeGeometry(data->m_ids[i], m_tag, reinterpret_cast<unsigned long>(shape));
    }
    data->m_ids.setSize(0);
}

int hkpShapeDisplayViewer::findWorld(hkpWorld * world)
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

void hkpShapeDisplayViewer::removeWorld(int index)
{
    m_data[index]->m_world->markForWrite();
    m_data[index]->m_world->removeEntityListener(this);
    m_data[index]->m_world->removeWorldPostSimulationListener(this);
    removeAllGeometries(index);
    m_data[index]->m_world->unmarkForWrite();
    delete m_data[index];
    m_data.removeAt(index);
}

void hkpShapeDisplayViewer::inactiveEntityMovedCallback(hkpEntity * entity)
{
    hkpRigidBody * rigidBody = static_cast<hkpRigidBody *>(entity);
    unsigned long id = getId(rigidBody);
    m_displayHandler->updateGeometry(rigidBody->getTransform(), id, m_tag);
}

void * hkpPropertyValue::getPtr() const
{
    return reinterpret_cast<void *>(static_cast<unsigned long>(m_data));
}

unsigned long hkpShapeDisplayViewer::getId(hkpEntity * entity)
{
    return entity->hasProperty(DISPLAY_ID) ? static_cast<unsigned long>(entity->getProperty(DISPLAY_ID).getInt())
                                           : reinterpret_cast<unsigned long>(entity->getCollidable());
}

void hkpRigidBody::approxTransformAt(float time, hkTransform & transform) const
{
    getRigidMotion()->approxTransformAt(time, transform);
}
