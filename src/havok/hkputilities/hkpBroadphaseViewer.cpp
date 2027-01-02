#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkputilities\hkpBroadphaseViewer.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

int hkpBroadphaseViewer::m_tag;

/* ---------- public code */

void hkpBroadphaseViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpBroadphaseViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpBroadphaseViewer(contexts);
}

hkpBroadphaseViewer::hkpBroadphaseViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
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

void hkpBroadphaseViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpBroadphaseViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpBroadphaseViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpBroadphaseViewer");

    hkVector4 origin;
    hkArray<hkAabb> aabbs(1024);
    aabbs.setSizeUnchecked(1024);

    hkpBroadPhase * broadPhase = world->getBroadPhase();
    broadPhase->getAllAabbs(aabbs);

    if (aabbs.getSize() > m_broadPhaseDisplayGeometries.getSize())
    {
        m_broadPhaseDisplayGeometries.setSize(aabbs.getSize());
    }

    hkArray<hkDisplayGeometry *> displayGeometries;
    displayGeometries.setSize(aabbs.getSize());

    for (int i = aabbs.getSize() - 1; i >= 0; --i)
    {
        m_broadPhaseDisplayGeometries[i].setExtents(aabbs[i].m_min, aabbs[i].m_max);
        displayGeometries[i] = &m_broadPhaseDisplayGeometries[i];
    }

    m_displayHandler->displayGeometry(displayGeometries, 0xffff0000, 0, m_tag);

    HK_MONITOR_TIMER("Et");
}

hkpBroadphaseViewer::~hkpBroadphaseViewer()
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

/* ---------- private code */
