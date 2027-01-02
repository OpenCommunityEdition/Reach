#define HK_LIBRARY_BUILD
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpcollide/hkpCapsuleTriangleAgent3.h"

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"
template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpCollideCapsuleUtil.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpTriangleShape.h"

/* ---------- constants */

/* ---------- definitions */

inline hkpConvexShape::WeldResult hkpConvexShape::weldContactPoint(unsigned short * ids, unsigned char & count,
    hkVector4 & point, hkTransform const * transform, hkpConvexShape const * other,
    hkTransform const * otherTransform, hkVector4 & normal) const
{
    return static_cast<WeldResult>(weldContactPointImpl(ids, count, point, transform, other, otherTransform, normal));
}

inline hkpProcessCdPoint * hkpProcessCollisionOutput::reserveContactPoints(int)
{
    return m_firstFreeContactPoint;
}

inline void hkpProcessCollisionOutput::commitContactPoints(int numberOfPoints)
{
    m_firstFreeContactPoint = m_firstFreeContactPoint + numberOfPoints;
    if (!(m_firstFreeContactPoint < &m_contactPoints[256]))
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "m_firstFreeContactPoint < &m_contactPoints[HK_MAX_CONTACT_POINT]" << "\n";
        ostr << "ContactPoint Overflow in hkpProcessCollisionOutput";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0100101, buf,
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/hkpProcessCollisionOutput.h", 49))
        {
            __debugbreak();
        }
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkCapsuleTriangleAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs f;
    f.m_createFunc = create;
    f.m_processFunc = process;
    f.m_sepNormalFunc = sepNormal;
    f.m_cleanupFunc = cleanup;
    f.m_removePointFunc = removePoint;
    f.m_commitPotentialFunc = commitPotential;
    f.m_createZombieFunc = createZombie;
    f.m_updateFilterFunc = HK_NULL;
    f.m_destroyFunc = destroy;
    f.m_isPredictive = false;
    dispatcher->registerAgent3(f, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}

void * hkCapsuleTriangleAgent3::create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * freeMemory)
{
    hkpCapsuleTriangleCache3 * cache = static_cast<hkpCapsuleTriangleCache3 *>(freeMemory);
    hkpShape const * shapeB = input.m_bodyB->getShape();
    entry->m_numContactPoints = 0;
    cache->m_contactPointIds[0] = 0xffff;
    cache->m_contactPointIds[1] = 0xffff;
    cache->m_contactPointIds[2] = 0xffff;
    hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(shapeB);
    hkpCollideTriangleUtil::setupPointTriangleDistanceCache(triangle->getVertices(), cache->m_cache);
    return hkAddByteOffset(freeMemory, 32);
}

void hkCapsuleTriangleAgent3::sepNormal(hkpAgent3Input const & input, hkpAgentEntry *, void * agentData, hkVector4 & separatingNormalOut)
{
    hkpCapsuleTriangleCache3 * ctCache = static_cast<hkpCapsuleTriangleCache3 *>(agentData);
    hkpCapsuleShape const * capsule = static_cast<hkpCapsuleShape const *>(input.m_bodyA->getShape());
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(input.m_bodyB->getShape());

    hkVector4 vertsA[2];
    hkVector4Util::transformPoints(input.m_bodyA->getTransform(), capsule->getVertices(), 2, vertsA);
    hkVector4 vertsB[3];
    hkVector4Util::transformPoints(input.m_bodyB->getTransform(), tri->getVertices(), 3, vertsB);

    hkContactPoint points[3];
    int getManifold = 0;
    hkCollideCapsuleUtilCapsVsTri(vertsA, capsule->getRadius(), vertsB, tri->getRadius(),
        ctCache->m_cache, 3.40282e38f, getManifold, points, HK_NULL);

    float dist0 = points[0].getDistance();
    float dist1 = points[1].getDistance();
    if (dist0 < dist1)
    {
        separatingNormalOut = points[0].getSeparatingNormal();
    }
    else
    {
        separatingNormalOut = points[1].getSeparatingNormal();
    }
}

void * hkCapsuleTriangleAgent3::cleanup(hkpAgentEntry *, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner)
{
    hkpCapsuleTriangleCache3 * cache = static_cast<hkpCapsuleTriangleCache3 *>(agentData);
    for (int i = 0; i < 3; ++i)
    {
        if (cache->m_contactPointIds[i] != 0xffff)
        {
            mgr->removeContactPoint(cache->m_contactPointIds[i], constraintOwner);
            cache->m_contactPointIds[i] = 0xffff;
        }
    }
    return hkAddByteOffset(agentData, 32);
}

void hkCapsuleTriangleAgent3::removePoint(hkpAgentEntry *, void * agentData, unsigned short idToRemove)
{
    hkpCapsuleTriangleCache3 * cache = static_cast<hkpCapsuleTriangleCache3 *>(agentData);
    for (int i = 0; i < 3; ++i)
    {
        if (cache->m_contactPointIds[i] == idToRemove)
        {
            cache->m_contactPointIds[i] = 0xffff;
            break;
        }
    }
}

void hkCapsuleTriangleAgent3::commitPotential(hkpAgentEntry *, void * agentData, unsigned short idToCommit)
{
    hkpCapsuleTriangleCache3 * cache = static_cast<hkpCapsuleTriangleCache3 *>(agentData);
    for (int i = 0; i < 3; ++i)
    {
        if (cache->m_contactPointIds[i] == 0xffff)
        {
            cache->m_contactPointIds[i] = idToCommit;
            break;
        }
    }
}

void hkCapsuleTriangleAgent3::createZombie(hkpAgentEntry *, void *, unsigned short)
{
}

void hkCapsuleTriangleAgent3::destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & constraintOwner, hkpCollisionDispatcher *)
{
    cleanup(entry, agentData, mgr, constraintOwner);
}

void * hkCapsuleTriangleAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & result)
{
    HK_MONITOR_TIMER("TtCapsTri3");

    hkpCapsuleTriangleCache3 * ctCache = static_cast<hkpCapsuleTriangleCache3 *>(agentData);
    int numContacts = 0;

    hkpCapsuleShape const * capsule = static_cast<hkpCapsuleShape const *>(input.m_bodyA->getShape());
    hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(input.m_bodyB->getShape());

    hkVector4 vertsA[2];
    hkVector4Util::transformPoints(input.m_bodyA->getTransform(), capsule->getVertices(), 2, vertsA);
    hkVector4 vertsB[3];
    hkVector4Util::transformPoints(input.m_bodyB->getTransform(), tri->getVertices(), 3, vertsB);

    hkContactPoint points[3];
    hkpFeatureOutput featuresOut[3];
    int getManifold = 1;
    hkCollideCapsuleUtilCapsVsTri(vertsA, capsule->getRadius(), vertsB, tri->getRadius(),
        ctCache->m_cache, 3.40282e38f, getManifold, points, featuresOut);

    int minIdx;
    float dist0 = points[0].getDistance();
    float dist1 = points[1].getDistance();
    if (dist0 < dist1)
    {
        minIdx = 0;
    }
    else
    {
        minIdx = 1;
    }

    for (int i = 0; i < 3; ++i)
    {
        unsigned short id = ctCache->m_contactPointIds[i];
        if (points[i].getDistance() < input.m_input->getTolerance())
        {
            if (id == 0xffff)
            {
                if (result.m_potentialContacts)
                {
                    hkResult res = input.m_contactMgr->reserveContactPoints(1);
                    if (res == HK_SUCCESS)
                    {
                        hkpProcessCollisionOutput::PotentialInfo::ContactRef * pot = result.m_potentialContacts->m_firstFreePotentialContact++;
                        pot->m_contactPoint = result.m_firstFreeContactPoint;
                        pot->m_agentData = agentData;
                        pot->m_agentEntry = entry;
                        goto contact_ok;
                    }
                }
                else
                {
                    id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input, result, HK_NULL, points[i]);
                }
            }
            if (id != 0xffff)
            {
            contact_ok:
                unsigned char numFeatures = featuresOut[i].numFeatures;
                if (numFeatures > 0)
                {
                    hkVector4 normal;
                    reinterpret_cast<__vector4 &>(normal) = reinterpret_cast<__vector4 const &>(points[i].getSeparatingNormal());
                    hkpConvexShape::WeldResult weldResult = tri->weldContactPoint(
                        featuresOut[i].featureIds,
                        numFeatures,
                        points[i].getPosition(),
                        &input.m_bodyB->getTransform(),
                        capsule,
                        &input.m_bodyA->getTransform(),
                        normal);
                    if (weldResult == hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT)
                    {
                        if (id != 0xffff)
                        {
                            input.m_contactMgr->removeContactPoint(id, *result.m_constraintOwner.val());
                            ctCache->m_contactPointIds[i] = 0xffff;
                        }
                        continue;
                    }
                    else if (weldResult == hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED)
                    {
                        points[i].setNormal(normal);
                    }
                }

                numContacts++;
                hkpProcessCdPoint * out = result.reserveContactPoints(1);
                result.commitContactPoints(1);
                out->m_contact.getPosition() = points[i].getPosition();
                out->m_contact.getSeparatingNormal() = points[i].getSeparatingNormal();
                out->m_contactPointId = id;
                if (i == minIdx && result.m_potentialContacts)
                {
                    *(result.m_potentialContacts->m_firstFreeRepresentativeContact++) = out;
                }
            }
        }
        else if (id != 0xffff)
        {
            input.m_contactMgr->removeContactPoint(id, *result.m_constraintOwner.val());
            id = 0xffff;
        }
        ctCache->m_contactPointIds[i] = id;
    }

    *separatingNormal = points[minIdx].getSeparatingNormal();
    entry->m_numContactPoints = static_cast<unsigned char>(numContacts);

    HK_MONITOR_TIMER("Et");
    return hkAddByteOffset(agentData, 32);
}

/* ---------- private code */
