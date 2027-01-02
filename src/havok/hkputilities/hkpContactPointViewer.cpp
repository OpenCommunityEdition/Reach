#define HK_LIBRARY_BUILD

/* ---------- headers */

#include "havok\hkputilities\hkpContactPointViewer.h"
#include "havok\hkpdynamics\hkpSimulationIsland.h"
#include "havok\hkpdynamics\hkpSimpleConstraintContactMgr.h"
#include "havok\hkpdynamics\hkpConstraintInstance.h"
#include "havok\hkpdynamics\hkpWorld.h"
#include "havok\hkbase\hkMonitorStream.h"
#include "havok\hkbase\hkVector4Util.h"
#include "havok\hkbase\hkContactPointClass.h"
#include "havok\hkvisualize\hkDebugDisplayHandler.h"
#include "havok\hkpconstraintsolver\hkp1dBilateralConstraintBuildJacobian.h"
#include "havok\hkpdynamics\hkpCollisionListener.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void hkContactPointViewer_displayArrow(hkDebugDisplayHandler * displayHandler, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag);

/* ---------- globals */

/* ---------- public code */

hkpContactPointViewer::hkpContactPointViewer(hkArray<hkProcessContext *> const & contexts, int color)
    : hkpWorldViewerBase(contexts)
    , m_impulseScale(0.0f)
    , m_color(color)
{
}

void hkpContactPointViewer::init()
{
    for (int i = 0; m_context && i < m_context->getNumWorlds(); i++)
    {
        worldAddedCallback(m_context->getWorld(i));
    }
}

hkpContactPointViewer::~hkpContactPointViewer()
{
    for (int i = 0; m_context && i < m_context->getNumWorlds(); i++)
    {
        worldRemovedCallback(m_context->getWorld(i));
    }
}

void hkpContactPointViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpContactPointViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpContactPointViewer::drawAllContactPointsInIsland(hkpSimulationIsland const * island)
{
    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TthkpContactPointViewer::drawAllContactPointsInIsland");

    for (int sectorIndex = 0; sectorIndex < island->m_agentNnTrack.m_sectors.getSize(); )
    {
        hkpAgentNnEntry * entry;
        hkpAgentNnSector * sector = island->m_agentNnTrack.m_sectors[sectorIndex];
        entry = sector->getBegin();
        sectorIndex++;
        hkpAgentNnEntry * end = (sectorIndex == island->m_agentNnTrack.m_sectors.getSize())
            ? hkAddByteOffset(entry, island->m_agentNnTrack.m_bytesUsedInLastSector)
            : sector->getEnd();

        for (; entry < end; entry = hkAddByteOffset(entry, entry->m_size))
        {
            hkpDynamicsContactMgr * contactMgr = static_cast<hkpDynamicsContactMgr *>(entry->m_contactMgr);
            if (contactMgr->getType() == hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR)
            {
                hkpSimpleConstraintContactMgr * mgr = static_cast<hkpSimpleConstraintContactMgr *>(contactMgr);
                hkLocalArray<hkUint16> ids(256);
                mgr->getAllContactPointIds(ids);

                for (int i = 0; i < ids.getSize(); i++)
                {
                    hkContactPoint * contactPoint = mgr->getContactPoint(ids[i]);
                    if (mgr->getContactPointProperties(ids[i])->getImpulseApplied() < m_impulseScale)
                    {
                        continue;
                    }

                    hkpCollidable const * collidable = mgr->m_constraint.getMasterEntity()->getCollidable();
                    hkVector4 & pos = contactPoint->getPosition();
                    hkVector4 const & normal = contactPoint->getNormal();
                    hkContactPointViewer_displayArrow(m_displayHandler, pos, normal, m_color, reinterpret_cast<int>(collidable), getProcessTag());
                }
            }
        }
    }
}

void hkContactPointViewer_displayArrow(hkDebugDisplayHandler * displayHandler, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag)
{
    hkTimeFunctionHelper watch;
    HK_MONITOR_TIMER("TthkContactPointViewer_displayArrow");

    if (direction.lengthSquared3() < 1.1920929e-07f)
    {
        return;
    }

    hkVector4 to;
    to.setAdd4(start, direction);

    hkVector4 axis;
    hkVector4Util::calculatePerpendicularVector(direction, axis);
    axis.normalize3();

    hkVector4 cross;
    cross.setCross(direction, axis);

    axis.mul4(direction.length3());

    float shaftLength = 0.85f;
    hkVector4 point;
    point.setInterpolate4(start, to, shaftLength);

    hkVector4 left;
    left.setAddMul4(point, axis, 1.0f - shaftLength);

    hkVector4 right;
    right.setAddMul4(point, axis, -(1.0f - shaftLength));

    displayHandler->displayLine(start, to, color, id, tag);
    displayHandler->displayLine(to, left, color, id, tag);
    displayHandler->displayLine(to, right, color, id, tag);
}

void hkpContactPointViewer::postSimulationCallback(hkpWorld * world)
{
    hkTimeFunctionHelper __hkTimer;
    HK_MONITOR_TIMER("TthkpActiveContactPointViewer::postSimulationCallback");

    world->markForRead();
    hkArray<hkpSimulationIsland *> const & islands = getIslands(world);
    int i;
    for (i = 0; i < islands.getSize(); i++)
    {
        drawAllContactPointsInIsland(islands[i]);
    }
    world->unmarkForRead();
}

/* ---------- private code */
