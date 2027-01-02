#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_HKPBVTREEAGENT_INTERNAL
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpcollide/hkpBvTreeAgent.h"
#include "havok/hkpcollide/hkpBvTreeAgentInternal.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCastInline.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkMemoryAllocator.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\CompoundAgent\\BvTree\\hkpBvTreeAgent.cpp"

hkBool hkpBvTreeAgent::m_useFastUpdate = false;
hkBool hkpBvTreeAgent::m_useAabbCaching = true;

hkpBvTreeAgent::hkpBvTreeAgent(hkpContactMgr * manager)
    : hkpCollisionAgent(manager)
{
    m_cachedAabb.m_max.setAll3(3.402820018375656e+38f);
    m_cachedAabb.m_min.setAll3(3.402820018375656e+38f);
}

hkpBvTreeAgent::~hkpBvTreeAgent()
{
}

hkBool hkpBvTreeAgent::getUseAabbCaching()
{
    return m_useAabbCaching;
}

void hkpBvTreeAgent::setUseAabbCaching(hkBool useIt)
{
    m_useAabbCaching = useIt;
}

void hkpBvTreeAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpBvTreeAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = createBvTreeShapeAgent;
        f.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        f.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        f.m_linearCastFunc = FlippedAgent::staticLinearCast;
        f.m_isFlipped = true;
        f.m_isPredictive = true;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_BV_TREE, HK_SHAPE_ALL);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = createShapeBvAgent;
        f.m_getPenetrationsFunc = staticGetPenetrations;
        f.m_getClosestPointFunc = staticGetClosestPoints;
        f.m_linearCastFunc = staticLinearCast;
        f.m_isFlipped = false;
        f.m_isPredictive = true;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_ALL, HK_SHAPE_BV_TREE);
    }
    {
        hkpCollisionDispatcher::AgentFuncs f;
        f.m_createFunc = createBvBvAgent;
        f.m_getPenetrationsFunc = staticGetPenetrations;
        f.m_getClosestPointFunc = staticGetClosestPoints;
        f.m_linearCastFunc = staticLinearCast;
        f.m_isFlipped = false;
        f.m_isPredictive = true;
        dispatcher->registerCollisionAgent(f, HK_SHAPE_BV_TREE, HK_SHAPE_BV_TREE);
    }
}

hkpCollisionAgent * hkpBvTreeAgent::createBvTreeShapeAgent(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpBvTreeAgent>(mgr);
    return agent;
}

hkpCollisionAgent * hkpBvTreeAgent::createShapeBvAgent(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent = new hkpBvTreeAgent(mgr);
    return agent;
}

hkpCollisionAgent * hkpBvTreeAgent::createBvBvAgent(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    float radiusA = bodyA.getMotionState()->m_objectRadius;
    float radiusB = bodyB.getMotionState()->m_objectRadius;
    if (radiusA < radiusB)
    {
        hkpCollisionAgent * agent = new hkpBvTreeAgent(mgr);
        return agent;
    }
    else
    {
        hkpCollisionAgent * agent = new hkpSymmetricAgent<hkpBvTreeAgent>(mgr);
        return agent;
    }
}

void hkpBvTreeAgent::cleanup(hkpConstraintOwner & info)
{
    hkpBvAgentEntryInfo * it = m_collisionPartners.begin();
    hkpBvAgentEntryInfo * end = m_collisionPartners.end();
    while (it != end)
    {
        if (it->m_collisionAgent)
        {
            it->m_collisionAgent->cleanup(info);
        }
        ++it;
    }
    delete this;
}

void hkpBvTreeAgent::invalidateTim(hkpCollisionInput const & input)
{
    hkpBvAgentEntryInfo * it = m_collisionPartners.begin();
    hkpBvAgentEntryInfo * end = m_collisionPartners.end();
    while (it != end)
    {
        if (it->m_collisionAgent)
        {
            it->m_collisionAgent->invalidateTim(input);
        }
        ++it;
    }
}

void hkpBvTreeAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkpBvAgentEntryInfo * it = m_collisionPartners.begin();
    hkpBvAgentEntryInfo * end = m_collisionPartners.end();
    while (it != end)
    {
        if (it->m_collisionAgent)
        {
            it->m_collisionAgent->warpTime(oldTime, newTime, input);
        }
        ++it;
    }
}

hkpCollisionAgent * hkpBvTreeAgent::defaultAgentCreate(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & env, hkpContactMgr * mgr)
{
    return env.m_dispatcher->getNewCollisionAgent(bodyA, bodyB, env, mgr);
}

void hkpBvTreeAgent::prepareCollisionPartners(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & constraintOwner)
{
    hkAabb queryBox;
    hkTransform bTa;
    hkTransform const & bTw = bodyB.getTransform();
    hkTransform const & aTw = bodyA.getTransform();
    bTa.setMulInverseMul(bTw, aTw);
    float extraTol = input.m_tolerance * 0.5f;
    bodyA.getShape()->getAabb(bTa, input.m_tolerance + extraTol, queryBox);

    if (m_useAabbCaching)
    {
        if (m_cachedAabb.contains(queryBox))
        {
            return;
        }
        m_cachedAabb = queryBox;
    }

    hkpBvTreeShape const * shapeB = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkInplaceArray<unsigned int, 128> hitList;
    shapeB->queryAabb(queryBox, hitList);

    int neededBytes = (hitList.getSize() - m_collisionPartners.getSize()) * 128;
    if (!hkHasMemoryAvailable(2, neededBytes))
    {
        hkSetOutOfMemoryState(hkMemoryAllocator::MEMORY_STATE_OUT_OF_MEMORY);
        return;
    }

    {
        hkpShapeContainer const * container = shapeB->getContainer();
        hkAgentDispatchUtilHelper helper(bodyB);
        helper.m_shapeContainerB = container;

        if (m_useFastUpdate)
        {
            hkpAgentDispatchUtil<unsigned int, hkpBvAgentEntryInfo, hkAgentDispatchUtilHelper>::fastUpdate(
                m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, constraintOwner, helper);
        }
        else
        {
            hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
            hkpAgentDispatchUtil<unsigned int, hkpBvAgentEntryInfo, hkAgentDispatchUtilHelper>::update(
                m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, constraintOwner, helper);
        }

        for (int i = 0; i < hitList.getSize(); ++i)
        {
            unsigned int & hitKey = hitList[i];
            if (hitKey != m_collisionPartners[i].getKey())
            {
#line 293
                HK_ASSERT2(0x2e8d58bd, 0, "Internal consistency problem, probably a compiler error when havok libs where build");
            }
        }
    }
}

void hkpBvTreeAgent::prepareCollisionPartnersProcess(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpConstraintOwner & constraintOwner)
{
    hkInplaceArray<unsigned int, 128> hits;
    hkTransform bTa;
    hkTransform const & bTw = bodyB.getTransform();
    hkTransform const & aTw = bodyA.getTransform();
    bTa.setMulInverseMul(bTw, aTw);

    hkVector4 timInfo;
    {
        hkMotionState const * motionA = bodyA.getMotionState();
        hkMotionState const * motionB = bodyB.getMotionState();
        hkSweptTransformUtil::calcTimInfo(*motionA, *motionB, input.m_stepInfo.m_deltaTime, timInfo);
    }

    hkAabb * cachedAabb = m_useAabbCaching ? &m_cachedAabb : HK_NULL;
    hkResult res = calcAabbAndQueryTree(bodyA, bodyB, bTa, timInfo, input, cachedAabb, hits);
    if (res != HK_SUCCESS)
    {
        return;
    }

    {
        hkpBvTreeShape const * bvTreeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
        hkpShapeContainer const * container = bvTreeShape->getContainer();
        hkAgentDispatchUtilHelper helper(bodyB);
        helper.m_shapeContainerB = container;

        if (m_useFastUpdate)
        {
            hkpAgentDispatchUtil<unsigned int, hkpBvAgentEntryInfo, hkAgentDispatchUtilHelper>::fastUpdate(
                m_collisionPartners, hits, bodyA, bodyB, input, m_contactMgr, constraintOwner, helper);
        }
        else
        {
            hkAlgorithm::quickSort(hits.begin(), hits.getSize());
            hkpAgentDispatchUtil<unsigned int, hkpBvAgentEntryInfo, hkAgentDispatchUtilHelper>::update(
                m_collisionPartners, hits, bodyA, bodyB, input, m_contactMgr, constraintOwner, helper);
        }

        for (int i = 0; i < hits.getSize(); ++i)
        {
            unsigned int & hitKey = hits[i];
            if (hitKey != m_collisionPartners[i].getKey())
            {
#line 359
                HK_ASSERT2(0x2e8d58bd, 0, "Internal consistency problem, probably a compiler error when havok libs where build");
            }
        }
    }
}

hkResult hkpBvTreeAgent::calcAabbAndQueryTree(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkTransform const & bTa,
    hkVector4 const & timInfo, hkpProcessCollisionInput const & input,
    hkAabb * cachedAabb, hkArray<unsigned int> & hits)
{
    hkAabb queryBox;
    hkMotionState const * msA = bodyA.getMotionState();
    hkMotionState const * motionB = bodyB.getMotionState();
    hkVector4 localTimVec;
    localTimVec._setRotatedInverseDir(bodyB.getTransform().getRotation(), timInfo);

    hkVector4 extents;
    if (input.m_collisionQualityInfo->m_useContinuousPhysics.val())
    {
        float timA = (msA->m_deltaAngle(3) + motionB->m_deltaAngle(3)) * msA->m_objectRadius;
        float tim1 = (motionB->m_deltaAngle(3) * motionB->m_deltaAngle(3)) * motionB->m_objectRadius;
        float expansion = (input.m_tolerance * 0.5f) + (timA + tim1);
        bodyA.getShape()->getAabb(bTa, expansion, queryBox);

        hkVector4 radius;
        radius.setAll3((msA->m_objectRadius + input.m_tolerance * 0.5f) + tim1);

        hkVector4 aInB;
        aInB._setTransformedInversePos(bodyB.getTransform(), msA->getSweptTransform().m_centerOfMass1);

        hkVector4 aabbMaxA;
        aabbMaxA.setAdd4(aInB, radius);
        hkVector4 loBnd;
        loBnd.setSub4(aInB, radius);

        queryBox.m_min.setMax4(queryBox.m_min, loBnd);
        queryBox.m_max.setMin4(queryBox.m_max, aabbMaxA);

        extents.setSub4(queryBox.m_max, queryBox.m_min);

        if (motionB->m_deltaAngle(3) > 0.0f)
        {
            hkVector4 r;
            r.setSub4(aInB, motionB->getSweptTransform().m_centerOfMassLocal);
            hkVector4 velocity;
            velocity.setCross(r, motionB->m_deltaAngle);
            float dt = input.m_stepInfo.m_deltaTime * motionB->getSweptTransform().getInvDeltaTime();
            localTimVec.addMul4(dt, velocity);
        }

        hkVector4 zero;
        zero.setZero4();
        hkVector4 minTimVec;
        minTimVec.setMin4(zero, localTimVec);
        hkVector4 timHi;
        timHi.setMax4(zero, localTimVec);
        queryBox.m_min.add4(minTimVec);
        queryBox.m_max.add4(timHi);
    }
    else
    {
        float halfTol = input.m_tolerance * 0.5f;
        bodyA.getShape()->getAabb(bTa, halfTol, queryBox);
        extents.setSub4(queryBox.m_max, queryBox.m_min);
    }

    if (cachedAabb != HK_NULL)
    {
        if (cachedAabb->contains(queryBox))
        {
            return HK_FAILURE;
        }

        hkVector4 zeroVec;
        zeroVec.setZero4();
        hkVector4 minT;
        minT.setMin4(zeroVec, localTimVec);
        hkVector4 timHi;
        timHi.setMax4(zeroVec, localTimVec);

        hkVector4 vTol;
        vTol.setAll3(input.m_tolerance * 0.5f);
        queryBox.m_min.sub4(vTol);
        queryBox.m_max.add4(vTol);

        float maxExtScale = 0.4f;
        float timScaleF = -2.0f;

        hkVector4 minDelta;
        minDelta.setMul4(timScaleF, timHi);
        hkVector4 expHi;
        expHi.setMul4(timScaleF, minT);
        hkVector4 halfExt;
        halfExt.setMul4(maxExtScale, extents);

        expHi.setMin4(expHi, halfExt);
        hkVector4 negScaled;
        negScaled.setNeg4(halfExt);
        minDelta.setMax4(minDelta, negScaled);

        queryBox.m_min.add4(minDelta);
        queryBox.m_max.add4(expHi);

        *cachedAabb = queryBox;
    }

    hkpBvTreeShape const * bvTreeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    bvTreeShape->queryAabb(queryBox, hits);
    return HK_SUCCESS;
}

void hkpBvTreeAgent::calcAabbLinearCast(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input, hkAabb & aabbOut)
{
    hkTransform bTa;
    hkTransform const & bTw = bodyB.getTransform();
    hkTransform const & aTw = bodyA.getTransform();
    bTa.setMulInverseMul(bTw, aTw);
    bodyA.getShape()->getAabb(bTa, input.m_tolerance, aabbOut);

    hkVector4 pathB;
    pathB.setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);
    hkVector4 zero;
    zero.setZero4();
    hkVector4 pathMin;
    pathMin.setMin4(zero, pathB);
    hkVector4 pathMax;
    pathMax.setMax4(zero, pathB);
    aabbOut.m_min.add4(pathMin);
    aabbOut.m_max.add4(pathMax);
}

void hkpBvTreeAgent::staticCalcAabb(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkAabb & aabbOut)
{
    hkTransform bTa;
    hkTransform const & bTw = bodyB.getTransform();
    hkTransform const & aTw = bodyA.getTransform();
    bTa.setMulInverseMul(bTw, aTw);
    bodyA.getShape()->getAabb(bTa, input.m_tolerance, aabbOut);
}

void hkpBvTreeAgent::updateShapeCollectionFilter(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpConstraintOwner & constraintOwner)
{
    hkpBvTreeShape const * bvTreeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkpShapeContainer const * container = bvTreeShape->getContainer();
    hkpShapeBuffer buffer;

    for (int i = 0; i < m_collisionPartners.getSize(); ++i)
    {
        hkpShape const * childShape = container->getChildShape(m_collisionPartners[i].getKey(), buffer);
        hkpCdBody childBody(&bodyB);
        childBody.setShape(childShape, m_collisionPartners[i].getKey());

        if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *container, m_collisionPartners[i].getKey()))
        {
            if (m_collisionPartners[i].m_collisionAgent == hkpNullAgent::getNullAgent())
            {
                m_collisionPartners[i].m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(bodyA, childBody, input, m_contactMgr);
            }
            else
            {
                m_collisionPartners[i].m_collisionAgent->updateShapeCollectionFilter(bodyA, childBody, input, constraintOwner);
            }
        }
        else if (m_collisionPartners[i].m_collisionAgent != hkpNullAgent::getNullAgent())
        {
            m_collisionPartners[i].m_collisionAgent->cleanup(constraintOwner);
            m_collisionPartners[i].m_collisionAgent = hkpNullAgent::getNullAgent();
        }
    }
}

void hkpBvTreeAgent::processCollision(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & result)
{
#line 497
    HK_ASSERT2(0x352618d8, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER_LIST("LtBvTree", "StQueryTree");

    prepareCollisionPartnersProcess(bodyA, bodyB, input, *result.m_constraintOwner.val());

    hkpBvAgentEntryInfo * it = m_collisionPartners.begin();
    hkpBvAgentEntryInfo * entriesEnd = m_collisionPartners.end();
    hkpCdBody cdBody(&bodyB);

    HK_MONITOR_TIMER("StNarrowPhase");

    hkpBvTreeShape const * shapeB = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkpShapeContainer const * shapeContainer = shapeB->getContainer();
    hkpShapeBuffer childBuffer;

    while (it != entriesEnd)
    {
        hkpShape const * childShape = shapeContainer->getChildShape(it->m_key, childBuffer);
        cdBody.setShape(childShape, it->m_key);

        if (false)
        {
            hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(childShape);
            hkVector4 offset;
            reinterpret_cast<__vector4 &>(offset) = reinterpret_cast<__vector4 const &>(bodyB.getTransform().getTranslation());
            hkVector4 a;
            a.setAdd4(tri->getVertex(0), offset);
            hkVector4 b;
            b.setAdd4(tri->getVertex(1), offset);
            hkVector4 c;
            c.setAdd4(tri->getVertex(2), offset);
            hkVector4 center;
            center.setAdd4(a, b);
            center.add4(c);
            center.mul4(1.0f / 3.0f);
        }

        it->m_collisionAgent->processCollision(bodyA, cdBody, input, result);
        ++it;
    }

    HK_MONITOR_TIMER("lt");
}

void hkpBvTreeAgent::linearCast(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    staticLinearCast(bodyA, bodyB, input, collector, startCollector);
}

void hkpBvTreeAgent::staticLinearCast(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpLinearCastCollisionInput const & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    HK_MONITOR_TIMER_LIST("LtBvTree", "StQueryTree");

    hkAabb aabb;
    calcAabbLinearCast(bodyA, bodyB, input, aabb);

    hkpBvTreeShape const * treeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkInplaceArray<unsigned int, 128> keys;
    treeShape->queryAabb(aabb, keys);

    HK_MONITOR_TIMER("StNarrowPhase");
    {
        hkpShapeType typeA = bodyA.getShape()->getType();
        unsigned int * it = keys.begin();
        unsigned int * end = keys.end();
        hkpShapeContainer const * shapeContainer;
        hkpShapeBuffer shapeBuffer;
        {
            hkpCdBody childBody(&bodyB);
            shapeContainer = treeShape->getContainer();
            while (it != end)
            {
                if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *shapeContainer, *it))
                {
                    hkpShape const * childShape = shapeContainer->getChildShape(*it, shapeBuffer);
                    childBody.setShape(childShape, *it);
                    hkpShapeType typeB = childShape->getType();
                    hkpCollisionDispatcher::LinearCastFunc agentFunc = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
                    agentFunc(bodyA, childBody, input, collector, startCollector);
                }
                ++it;
            }
        }
    }

    HK_MONITOR_TIMER("lt");
}

void hkpBvTreeAgent::getClosestPoints(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    staticGetClosestPoints(bodyA, bodyB, input, collector);
}

void hkpBvTreeAgent::staticGetClosestPoints(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LtBvTree", "StQueryTree");

    hkAabb aabb;
    staticCalcAabb(bodyA, bodyB, input, aabb);

    hkpBvTreeShape const * treeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkInplaceArray<unsigned int, 128> keys;
    treeShape->queryAabb(aabb, keys);

    HK_MONITOR_TIMER("StNarrowPhase");
    {
        hkpShapeType typeA = bodyA.getShape()->getType();
        unsigned int * it = keys.begin();
        unsigned int * end = keys.end();
        hkpShapeContainer const * shapeContainer;
        hkpShapeBuffer shapeBuffer;
        {
            hkpCdBody childBody(&bodyB);
            shapeContainer = treeShape->getContainer();
            while (it != end)
            {
                if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *shapeContainer, *it))
                {
                    hkpShape const * childShape = shapeContainer->getChildShape(*it, shapeBuffer);
                    childBody.setShape(childShape, *it);
                    hkpShapeType typeB = childShape->getType();
                    hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
                    getClosestPointsFunc(bodyA, childBody, input, collector);
                }
                ++it;
            }
        }
    }

    HK_MONITOR_TIMER("lt");
}

void hkpBvTreeAgent::getPenetrations(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(bodyA, bodyB, input, collector);
}

void hkpBvTreeAgent::staticGetPenetrations(
    hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LtBvTree", "StQueryTree");

    hkAabb aabb;
    staticCalcAabb(bodyA, bodyB, input, aabb);

    hkpBvTreeShape const * treeShape = static_cast<hkpBvTreeShape const *>(bodyB.getShape());
    hkInplaceArray<unsigned int, 128> keys;
    treeShape->queryAabb(aabb, keys);

    HK_MONITOR_TIMER("StNarrowPhase");
    {
        hkpShapeType typeA = bodyA.getShape()->getType();
        unsigned int * it = keys.begin();
        unsigned int * end = keys.end();
        hkpShapeContainer const * shapeContainer;
        hkpShapeBuffer shapeBuffer;
        {
            hkpCdBody childBody(&bodyB);
            shapeContainer = treeShape->getContainer();
            while (it != end)
            {
                if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *shapeContainer, *it))
                {
                    hkpShape const * childShape = shapeContainer->getChildShape(*it, shapeBuffer);
                    childBody.setShape(childShape, *it);
                    hkpShapeType typeB = childShape->getType();
                    hkpCollisionDispatcher::GetPenetrationsFunc agentFunc = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
                    agentFunc(bodyA, childBody, input, collector);
                    if (collector.getEarlyOut())
                    {
                        break;
                    }
                }
                ++it;
            }
        }
    }

    HK_MONITOR_TIMER("lt");
}

void hkpBvTreeAgent::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("AgentPtrs", m_collisionPartners);
    hkpBvAgentEntryInfo const * it = m_collisionPartners.begin();
    hkpBvAgentEntryInfo const * end = m_collisionPartners.end();
    while (it != end)
    {
        if (it->m_collisionAgent)
        {
            collector->addReferencedObject("Agent", it->m_collisionAgent, 0);
        }
        ++it;
    }
}
