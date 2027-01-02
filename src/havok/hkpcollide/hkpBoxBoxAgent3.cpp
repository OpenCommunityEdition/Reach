/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpcollide/hkpBoxBoxAgent3.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpBoxBoxManifold.h"
#include "havok/hkpcollide/hkpBoxBoxCollisionDetection.h"
#include "havok/hkbase/hkMonitorStream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkBoxBoxAgent3::initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    funcs.m_createFunc = create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = HK_NULL;
    funcs.m_cleanupFunc = cleanup;
    funcs.m_removePointFunc = removePoint;
    funcs.m_commitPotentialFunc = commitPotential;
    funcs.m_createZombieFunc = createZombie;
    funcs.m_updateFilterFunc = HK_NULL;
    funcs.m_destroyFunc = destroy;
    funcs.m_isPredictive = false;
}

void hkBoxBoxAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_BOX, HK_SHAPE_BOX);
}

void * hkBoxBoxAgent3::create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * agentData)
{
    new (agentData) hkpBoxBoxManifold();
    return hkAddByteOffset(agentData, sizeof(hkpBoxBoxManifold));
}

void * hkBoxBoxAgent3::cleanup(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
    hkpBoxBoxManifold * manifold = static_cast<hkpBoxBoxManifold *>(agentData);
    for (int i = 0; i < manifold->getNumPoints(); ++i)
    {
        if (manifold->m_contactPoints[i].m_contactPointId != 0xffff)
        {
            mgr->removeContactPoint(manifold->m_contactPoints[i].m_contactPointId, owner);
        }
    }
    manifold->m_numPoints = 0;
    entry->m_numContactPoints = 0;
    return hkAddByteOffset(agentData, sizeof(hkpBoxBoxManifold));
}

void hkBoxBoxAgent3::removePoint(hkpAgentEntry * entry, void * agentData, unsigned short idToRemove)
{
    hkpBoxBoxManifold * manifold = static_cast<hkpBoxBoxManifold *>(agentData);
    for (int i = 0; i < manifold->getNumPoints(); ++i)
    {
        if (manifold->m_contactPoints[i].m_contactPointId == idToRemove)
        {
            manifold->removePoint(i);
            entry->m_numContactPoints--;
            break;
        }
    }
}

void hkBoxBoxAgent3::commitPotential(hkpAgentEntry * entry, void * agentData, unsigned short idToCommit)
{
    hkpBoxBoxManifold * manifold = static_cast<hkpBoxBoxManifold *>(agentData);
    for (int i = 0; i < manifold->getNumPoints(); ++i)
    {
        if (manifold->m_contactPoints[i].m_contactPointId == 0xffff)
        {
            manifold->m_contactPoints[i].m_contactPointId = idToCommit;
            break;
        }
    }
}

void hkBoxBoxAgent3::createZombie(hkpAgentEntry * entry, void * agentData, unsigned short idToConvert)
{
}

void hkBoxBoxAgent3::destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher)
{
    cleanup(entry, agentData, mgr, owner);
}

void * hkBoxBoxAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER("TtBoxBox3");
    hkpBoxBoxManifold * manifold_ptr = static_cast<hkpBoxBoxManifold *>(agentData);
    hkpBoxShape const * aShape = static_cast<hkpBoxShape const *>(input.m_bodyA->getShape());
    hkpBoxShape const * shapeBPtr = static_cast<hkpBoxShape const *>(input.m_bodyB->getShape());
    hkVector4 const & boxExtentsA = aShape->getHalfExtents();
    hkVector4 const & extentsOfB = shapeBPtr->getHalfExtents();

    hkVector4 radiusAVec;
    radiusAVec.setAll3(aShape->getRadius());
    hkVector4 extentsWithRadiusA;
    extentsWithRadiusA.setAdd4(boxExtentsA, radiusAVec);
    hkVector4 radiusB4;
    radiusB4.setAll3(shapeBPtr->getRadius());
    hkVector4 halfExtentsBRadius;
    halfExtentsBRadius.setAdd4(extentsOfB, radiusB4);
    float collisionTolerance = input.m_input->getTolerance();

    hkpBoxBoxCollisionDetection boxDetector(
        *input.m_bodyA,
        *input.m_bodyB,
        input.m_input,
        input.m_contactMgr,
        &output,
        input.m_aTb,
        input.m_bodyA->getTransform(),
        extentsWithRadiusA,
        input.m_bodyB->getTransform(),
        halfExtentsBRadius,
        collisionTolerance);
    boxDetector.calcManifold(*manifold_ptr);
    entry->m_numContactPoints = manifold_ptr->m_numPoints;
    HK_MONITOR_TIMER("Et");
    return hkAddByteOffset(agentData, sizeof(hkpBoxBoxManifold));
}

/* ---------- private code */
