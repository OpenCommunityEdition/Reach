/* ---------- headers */

#include "havok/hkputilities/hkpConstraintViewer.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpBreakableConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpMalleableConstraintData.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkputilities/hkpBallSocketDrawer.h"
#include "havok/hkputilities/hkpConstraintChainDrawer.h"
#include "havok/hkputilities/hkpHingeDrawer.h"
#include "havok/hkputilities/hkpHingeLimitsDrawer.h"
#include "havok/hkputilities/hkpLimitedHingeDrawer.h"
#include "havok/hkputilities/hkpPointToPathDrawer.h"
#include "havok/hkputilities/hkpPointToPlaneDrawer.h"
#include "havok/hkputilities/hkpPrismaticDrawer.h"
#include "havok/hkputilities/hkpPulleyDrawer.h"
#include "havok/hkputilities/hkpRagdollDrawer.h"
#include "havok/hkputilities/hkpRagdollLimitsDrawer.h"
#include "havok/hkputilities/hkpStiffSpringDrawer.h"
#include "havok/hkputilities/hkpWheelDrawer.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\VisualDebugger\\Viewer\\Dynamics\\hkpConstraintViewer.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float hkpConstraintViewer::m_scale = 0.1f;
int hkpConstraintViewer::m_tag = 0;

/* ---------- public code */

void hkpConstraintViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpConstraintViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpConstraintViewer(contexts);
}

char const * hkpConstraintViewer::getName()
{
    return "Constraints";
}

int hkpConstraintViewer::getProcessTag()
{
    return m_tag;
}

/* ---------- private code */

hkpConstraintViewer::hkpConstraintViewer(hkArray<hkProcessContext *> const & contexts)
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

hkpConstraintViewer::~hkpConstraintViewer()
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

void hkpConstraintViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpConstraintViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpConstraintViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpConstraintViewer");

    {
        hkArray<hkpSimulationIsland *> const & activeIslands = world->getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            for (int j = 0; j < activeIslands[i]->getEntities().getSize(); ++j)
            {
                hkpEntity * ent = activeIslands[i]->getEntities()[j];
                hkSmallArray<hkConstraintInternal> const & cs = ent->getConstraintMasters();
                for (int k = 0; k < cs.getSize(); ++k)
                {
                    draw(cs[k].m_constraint, ent, m_displayHandler);
                }
            }
        }
    }

    {
        hkArray<hkpSimulationIsland *> const & inactiveIslands = world->getInactiveSimulationIslands();
        for (int i = 0; i < inactiveIslands.getSize(); ++i)
        {
            for (int j = 0; j < inactiveIslands[i]->getEntities().getSize(); ++j)
            {
                hkpEntity * ent = inactiveIslands[i]->getEntities()[j];
                hkSmallArray<hkConstraintInternal> const & cs = ent->getConstraintMasters();
                for (int k = 0; k < cs.getSize(); ++k)
                {
                    draw(cs[k].m_constraint, ent, m_displayHandler);
                }
            }
        }
    }

    HK_MONITOR_TIMER("Et");
}

void hkpConstraintViewer::draw(hkpConstraintInstance * constraint, hkpEntity const * ent, hkDebugDisplayHandler * displayHandler)
{
    HK_MONITOR_TIMER("Ttdraw");

    int type = constraint->getData()->getType();
#line 148
    HK_ASSERT2(0x21d74fd9, displayHandler, "displayHandler is NULL");

    hkReferencedObject::lockAll();

    int id = reinterpret_cast<int>(ent->getCollidable());

    switch (type)
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        {
            hkpBallSocketDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        {
            hkpHingeDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpLimitedHingeDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        {
            hkpPrismaticDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
        {
            hkpStiffSpringDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        {
            hkpWheelDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PATH:
        {
            hkpPointToPathDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
        {
            hkpPointToPlaneDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        {
            hkpBreakableConstraintData * breakableData = static_cast<hkpBreakableConstraintData *>(constraint->getDataRw());
            hkpConstraintInstance ci(constraint->getEntityA(), constraint->getEntityB(), breakableData->getWrappedConstraintData(), hkpConstraintInstance::PRIORITY_PSI);
            draw(&ci, ent, displayHandler);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            hkpMalleableConstraintData * malleableData = static_cast<hkpMalleableConstraintData *>(constraint->getDataRw());
            hkpConstraintInstance ci(constraint->getEntityA(), constraint->getEntityB(), malleableData->getWrappedConstraintData(), hkpConstraintInstance::PRIORITY_PSI);
            draw(&ci, ent, displayHandler);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        {
            hkpPulleyDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_SOCKET_CHAIN:
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING_CHAIN:
    case hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN:
        {
            hkpConstraintChainDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE_LIMITS:
        {
            hkpHingeLimitsDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL_LIMITS:
        {
            hkpRagdollLimitsDrawer drawer;
            drawer.setScale(m_scale);
            drawer.drawConstraint(constraint, displayHandler, id, m_tag);
        }
        break;
    default:
        break;
    }

    hkReferencedObject::unlockAll();

    HK_MONITOR_TIMER("Et");
}
