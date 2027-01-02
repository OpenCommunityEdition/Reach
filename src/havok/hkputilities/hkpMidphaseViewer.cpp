#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkputilities\hkpMidphaseViewer.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- constants */

extern __vector4 const hkQuadReal1111;

/* ---------- definitions */

inline void hkVector4::setReciprocal3(hkVector4 const & a)
{
    hkVector4 v1111;
    v1111.getQuad() = hkQuadReal1111;
    hkVector4 tmp;
    tmp.setXYZW(a, v1111);
    setReciprocal4(tmp);
}

inline void hkVector4Util::convertAabbFromUint32(hkAabbUint32 const & aabbIn, hkVector4 const & offsetLow, hkVector4 const & scale, hkAabb & aabbOut)
{
    aabbOut.m_min.set(float(aabbIn.m_min[0]), float(aabbIn.m_min[1]), float(aabbIn.m_min[2]), 0.0f);
    aabbOut.m_max.set(float(aabbIn.m_max[0]), float(aabbIn.m_max[1]), float(aabbIn.m_max[2]), 0.0f);

    hkVector4 invScale;
    invScale.setReciprocal3(scale);

    aabbOut.m_min.mul4(invScale);
    aabbOut.m_max.mul4(invScale);

    aabbOut.m_min.sub4(offsetLow);
    aabbOut.m_max.sub4(offsetLow);
}

inline void hkVector4Util::uncompressExpandedAabbUint32(hkAabbUint32 const & unexpandedAabbInt, hkAabbUint32 & expandedAabbOut)
{
    int shift = unexpandedAabbInt.m_expansionShift;
    hkUint32 mix = unexpandedAabbInt.m_min[0] - (unexpandedAabbInt.m_expansionMin[0] << shift);
    hkUint32 miy = unexpandedAabbInt.m_min[1] - (unexpandedAabbInt.m_expansionMin[1] << shift);
    hkUint32 miz = unexpandedAabbInt.m_min[2] - (unexpandedAabbInt.m_expansionMin[2] << shift);
    expandedAabbOut.m_min[0] = mix;
    expandedAabbOut.m_min[1] = miy;
    expandedAabbOut.m_min[2] = miz;
    hkUint32 maxx = unexpandedAabbInt.m_max[0] + (unexpandedAabbInt.m_expansionMax[0] << shift);
    hkUint32 may = unexpandedAabbInt.m_max[1] + (unexpandedAabbInt.m_expansionMax[1] << shift);
    hkUint32 maz = unexpandedAabbInt.m_max[2] + (unexpandedAabbInt.m_expansionMax[2] << shift);
    expandedAabbOut.m_max[0] = maxx;
    expandedAabbOut.m_max[1] = may;
    expandedAabbOut.m_max[2] = maz;
}

/* ---------- prototypes */

/* ---------- globals */

int hkpMidphaseViewer::m_tag;

/* ---------- public code */

void hkpMidphaseViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpMidphaseViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpMidphaseViewer(contexts);
}

hkpMidphaseViewer::hkpMidphaseViewer(hkArray<hkProcessContext *> const & contexts)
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

void hkpMidphaseViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpMidphaseViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpMidphaseViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpMidphaseViewer");

    m_broadPhaseDisplayGeometries.clear();

    hkArray<hkpSimulationIsland *> const * islands = &world->getActiveSimulationIslands();
    for (int active = 0; active < 2; ++active)
    {
        for (int i = 0; i < islands->getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = (*islands)[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpCollidable::BoundingVolumeData const * bv = &entities[j]->getCollidable()->m_boundingVolumeData;
                hkAabbUint32 * aabbPtr = bv->m_childShapeAabbs;
                if (aabbPtr)
                {
                    for (int k = 0; k < bv->m_numChildShapeAabbs; ++k, ++aabbPtr)
                    {
                        hkAabb aabb;
                        hkpCollisionInput::Aabb32Info const & info = world->getCollisionInput()->m_aabb32Info;
                        hkAabbUint32 uint32Aabb;
                        hkVector4Util::uncompressExpandedAabbUint32(*aabbPtr, uint32Aabb);
                        hkVector4Util::convertAabbFromUint32(uint32Aabb, info.m_bitOffsetLow, info.m_bitScale, aabb);
                        hkDisplayAABB * displayAabb = m_broadPhaseDisplayGeometries.expandBy(1);
                        displayAabb->setExtents(aabb.m_min, aabb.m_max);
                    }
                }
            }
        }
        islands = &world->getInactiveSimulationIslands();
    }

    int numAabbs = m_broadPhaseDisplayGeometries.getSize();
    hkArray<hkDisplayGeometry *> displayGeometries(numAabbs);
    displayGeometries.setSize(numAabbs);

    for (int i = 0; i < numAabbs; ++i)
    {
        displayGeometries[i] = &m_broadPhaseDisplayGeometries[i];
    }

    m_displayHandler->displayGeometry(displayGeometries, 0xffffa500, 0, m_tag);

    HK_MONITOR_TIMER("Et");
}

hkpMidphaseViewer::~hkpMidphaseViewer()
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
