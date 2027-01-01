#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpConvexListAgent.h"
#include "havok/hkpcollide/hkpConvexListShapeClass.h"
#include "havok/hkpcollide/hkpShapeCollectionAgent.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpFlagCdBodyPairCollector.h"
#include "havok/hkpcollide/hkpSimpleClosestContactCollector.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Deprecated/ConvexList/hkpConvexListAgent.h"

hkpConvexListAgent::StreamData & hkpConvexListAgent::getStream()
{
#line 112
    HK_ASSERT(0xf0457534, m_inGskMode == false);
    return *reinterpret_cast<StreamData *>(&m_manifold);
}

hkpConvexListAgent::StreamData const & hkpConvexListAgent::getStreamConst() const
{
#line 118
    HK_ASSERT(0xf0457534, m_inGskMode == false);
    return *reinterpret_cast<StreamData const *>(&m_manifold);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Deprecated\\ConvexList\\hkpConvexListAgent.cpp"

void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);

void * hkpIterativeLinearCastAgent::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return object;
}

void hkpIterativeLinearCastAgent::operator delete(void * ptr)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(ptr);
    hkMemoryRouter::getInstance().heap().blockFree(ptr, object->m_memSizeAndFlags);
}

hkpPredGskfAgent::hkpPredGskfAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const &, hkpContactMgr * mgr)
    : hkpGskfAgent(a, b, mgr)
{
}

hkpConvexListAgent::hkpConvexListAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * mgr)
    : hkpPredGskfAgent(a, b, input, mgr)
{
    m_dispatcher = input.m_dispatcher;
    m_inGskMode = true;
    m_processCalled = false;
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(a.getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(b.getShape());
    hkTransform aTb;
    aTb.setMulInverseMul(a.getTransform(), b.getTransform());
    m_cache.init(shapeA, shapeB, aTb);
    m_separatingNormal(3) = -1.0f;
    m_timeOfSeparatingNormal = -1.0f;
}

typedef hkpSymmetricAgentLinearCast<hkpShapeCollectionAgent> FlippedCollection;
typedef hkpSymmetricAgentLinearCast<hkpConvexListAgent> FlippedConvexList;

void hkpConvexListAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createConvexListConvexAgent;
        funcs.m_getPenetrationsFunc = FlippedConvexList::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedConvexList::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedConvexList::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX_LIST, HK_SHAPE_CONVEX);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createConvexConvexListAgent;
        funcs.m_getPenetrationsFunc = staticGetPenetrations;
        funcs.m_getClosestPointFunc = staticGetClosestPoints;
        funcs.m_linearCastFunc = staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX_LIST);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = createConvexListConvexListAgent;
        funcs.m_getPenetrationsFunc = staticGetPenetrations;
        funcs.m_getClosestPointFunc = staticGetClosestPoints;
        funcs.m_linearCastFunc = staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX_LIST, HK_SHAPE_CONVEX_LIST);
    }
}

void hkpConvexListAgent::updateShapeCollectionFilter(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    if (m_inGskMode)
    {
        return;
    }
    hkpAgent1nMachine_VisitorInput filter;
    filter.m_bodyA = &a;
    filter.m_bodyB = &b;
    filter.m_input = &input;
    filter.m_contactMgr = m_contactMgr;
    filter.m_constraintOwner = &owner;
    filter.m_containerB = b.getShape()->getContainer();
    hkAgent1nMachine_UpdateShapeCollectionFilter(&getStream().m_track, filter);
}

void hkpConvexListAgent::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    if (!m_inGskMode)
    {
        hkpCollisionInput const * input = static_cast<hkpCollisionInput const *>(collector->m_currentObject);
        hkpAgentMachineUtil::calc1nStatistics(getStreamConst().m_track, *input, collector);
    }
}

void hkpConvexListAgent::invalidateTim(hkpCollisionInput const & input)
{
    if (m_inGskMode)
    {
        hkpGskBaseAgent::invalidateTim(input);
    }
    else
    {
        hkAgent1nMachine_InvalidateTim(&getStream().m_track, input);
    }
}

void hkpConvexListAgent::warpTime(float oldTime, float newTime, hkpCollisionInput const & input)
{
    if (m_inGskMode)
    {
        hkpGskBaseAgent::warpTime(oldTime, newTime, input);
    }
    else
    {
        hkAgent1nMachine_WarpTime(&getStream().m_track, oldTime, newTime, input);
    }
}

void hkpConvexListAgent::removePoint(unsigned short id)
{
    if (m_inGskMode)
    {
        hkpGskfAgent::removePoint(id);
    }
}

void hkpConvexListAgent::commitPotential(unsigned short id)
{
    if (m_inGskMode)
    {
        hkpGskfAgent::commitPotential(id);
    }
}

void hkpConvexListAgent::createZombie(unsigned short id)
{
    if (m_inGskMode)
    {
        hkpGskfAgent::createZombie(id);
    }
}

void hkpConvexListAgent::switchToStreamMode(hkpConstraintOwner & owner)
{
    hkGskManifold_cleanup(m_manifold, m_contactMgr, owner);
    m_inGskMode = false;
    new (&getStream().m_track) hkpAgent1nTrack();
    hkAgent1nMachine_Create(&getStream().m_track);
    m_streamCounter = 25;
    getStream().m_distance = 0.0f;
}

void hkpConvexListAgent::switchToGskMode(hkpConstraintOwner & owner)
{
    hkAgent1nMachine_Destroy(&getStream().m_track, m_dispatcher, m_contactMgr, owner);
    m_manifold.init();
    m_inGskMode = true;
}

void hkpConvexListAgent::cleanup(hkpConstraintOwner & owner)
{
    if (m_inGskMode)
    {
        hkGskManifold_cleanup(m_manifold, m_contactMgr, owner);
    }
    else
    {
        hkAgent1nMachine_Destroy(&getStream().m_track, m_dispatcher, m_contactMgr, owner);
    }
    delete this;
}

hkpFlagCdBodyPairCollector::hkpFlagCdBodyPairCollector()
{
    reset();
}

hkBool hkpFlagCdBodyPairCollector::hasHit() const
{
    return getEarlyOut();
}

hkpSimpleClosestContactCollector::hkpSimpleClosestContactCollector()
{
    reset();
}

void hkpSimpleClosestContactCollector::reset()
{
    m_hasHit = false;
    m_hitContact.setDistance(3.40282e38f);
    hkpCdPointCollector::reset();
}

hkBool hkpSimpleClosestContactCollector::hasHit() const
{
    return m_hasHit;
}

void hkpFlagCdBodyPairCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpFlagCdBodyPairCollector));
    }
}

void hkpSimpleClosestContactCollector::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSimpleClosestContactCollector));
    }
}

void hkpConvexListAgent::staticGetPenetrations(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LtCvxList", "StcheckHull");
    {
        hkpFlagCdBodyPairCollector test;
        hkpGskBaseAgent::staticGetPenetrations(a, b, input, test);
        if (test.hasHit())
        {
            HK_MONITOR_TIMER("Stchildren");
            FlippedCollection::staticGetPenetrations(a, b, input, collector);
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpConvexListAgent::staticLinearCast(hkpCdBody const & a, hkpCdBody const & b, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * start)
{
    HK_MONITOR_TIMER_LIST("LtCvsListAgent", "StcheckHull");
    {
        hkpSimpleClosestContactCollector test;
        hkpIterativeLinearCastAgent::staticLinearCast(a, b, input, test, &test);
        if (test.hasHit())
        {
            HK_MONITOR_TIMER("Stchild");
            FlippedCollection::staticLinearCast(a, b, input, collector, start);
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpConvexListAgent::staticGetClosestPoints(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    HK_MONITOR_TIMER_LIST("LtCvxList", "StcheckHull");
    {
        hkpFlagCdBodyPairCollector test;
        hkpGskBaseAgent::staticGetPenetrations(a, b, input, test);
        if (test.hasHit())
        {
            HK_MONITOR_TIMER("Stchildren");
            FlippedCollection::staticGetClosestPoints(a, b, input, collector);
        }
        else
        {
            hkpClosestCdPointCollector closest;
            hkpGskBaseAgent::staticGetClosestPoints(a, b, input, closest);
            if (closest.hasHit())
            {
                hkpConvexListShape const * list = static_cast<hkpConvexListShape const *>(b.getShape());
                if (closest.getHitContact().getDistance() > list->m_minDistanceToUseConvexHullForGetClosestPoints)
                {
                    hkpCdPoint point(a, b);
                    point.m_contact = closest.getHitContact();
                    collector.addCdPoint(point);
                }
                else
                {
                    HK_MONITOR_TIMER("Stchildren");
                    FlippedCollection::staticGetClosestPoints(a, b, input, collector);
                }
            }
        }
    }
    HK_MONITOR_TIMER("lt");
}

void hkpConvexListAgent::getPenetrations(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdBodyPairCollector & collector)
{
    staticGetPenetrations(a, b, input, collector);
}

void hkpConvexListAgent::getClosestPoints(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpCdPointCollector & collector)
{
    staticGetClosestPoints(a, b, input, collector);
}

void hkpConvexListAgent::linearCast(hkpCdBody const & a, hkpCdBody const & b, hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * start)
{
    staticLinearCast(a, b, input, collector, start);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetPenetrations(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdBodyPairCollector & collector)
{
    hkpSymmetricAgentFlipBodyCollector flipped(collector);
    Agent::staticGetPenetrations(bodyB, bodyA, input, flipped);
}
template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticGetClosestPoints(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpCollisionInput & input,
    hkpCdPointCollector & collector)
{
    hkpSymmetricAgentFlipCollector flipped(collector);
    Agent::staticGetClosestPoints(bodyB, bodyA, input, flipped);
}

template<class Agent>
void hkpSymmetricAgentLinearCast<Agent>::staticLinearCast(
    const hkpCdBody & bodyA, const hkpCdBody & bodyB, const hkpLinearCastCollisionInput & input,
    hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkpSymmetricAgentFlipCastCollector flipped(input.m_path, collector);
    if (startCollector)
    {
        hkpSymmetricAgentFlipCastCollector flippedStart(input.m_path, *startCollector);
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, &flippedStart);
    }
    else
    {
        Agent::staticLinearCast(bodyB, bodyA, flippedInput, flipped, HK_NULL);
    }
}

hkpCollisionAgent * hkpConvexListAgent::createConvexConvexListAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        hkpConvexListFilter::ConvexListCollisionType type = input.m_convexListFilter->getConvexListCollisionType(b, a, input);
        switch (type)
        {
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
            agent = new hkpConvexListAgent(a, b, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
            agent = new hkpPredGskfAgent(a, b, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
            agent = new hkpSymmetricAgent<hkpShapeCollectionAgent>(a, b, input, mgr);
            break;
        default:
            agent = HK_NULL;
#line 97
            HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
        }
    }
    else
    {
        agent = new hkpSymmetricAgent<hkpShapeCollectionAgent>(a, b, input, mgr);
    }
    return agent;
}

hkpCollisionAgent * hkpConvexListAgent::createConvexListConvexAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        hkpConvexListFilter::ConvexListCollisionType type = input.m_convexListFilter->getConvexListCollisionType(a, b, input);
        switch (type)
        {
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
            agent = new hkpSymmetricAgent<hkpConvexListAgent>(a, b, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
            agent = new hkpPredGskfAgent(a, b, input, mgr);
            break;
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
            agent = new hkpShapeCollectionAgent(a, b, input, mgr);
            break;
        default:
            agent = HK_NULL;
#line 135
            HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
        }
    }
    else
    {
        agent = new hkpShapeCollectionAgent(a, b, input, mgr);
    }
    return agent;
}

hkpCollisionAgent * hkpConvexListAgent::createConvexListConvexListAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    if (mgr)
    {
        hkpConvexListFilter::ConvexListCollisionType typeA = input.m_convexListFilter->getConvexListCollisionType(a, b, input);
        switch (typeA)
        {
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
            return new hkpSymmetricAgent<hkpConvexListAgent>(a, b, input, mgr);
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
            return new hkpShapeCollectionAgent(a, b, input, mgr);
        case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
        {
            hkpConvexListFilter::ConvexListCollisionType typeB = input.m_convexListFilter->getConvexListCollisionType(b, a, input);
            switch (typeB)
            {
            case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_NORMAL:
                return new hkpConvexListAgent(a, b, input, mgr);
            case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_CONVEX:
                return new hkpPredGskfAgent(a, b, input, mgr);
            case hkpConvexListFilter::TREAT_CONVEX_LIST_AS_LIST:
                return new hkpSymmetricAgent<hkpShapeCollectionAgent>(a, b, input, mgr);
            default:
#line 185
                HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
            }
        }
        default:
#line 191
            HK_ASSERT2(0xeaf09646, 0, "Unknown ConvexListCollisionType returned");
        }
    }
    else
    {
        return new hkpShapeCollectionAgent(a, b, input, mgr);
    }
    return HK_NULL;
}

#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpinternal/hkpGsk.h"
#include "havok/hkpcollide/hkpConvexListAgent3.h"
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Deprecated\\ConvexList\\hkpConvexListAgent.cpp"

void hkpConvexListAgent::processCollision(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 442
    HK_ASSERT2(0x57213df1, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER_LIST("LtCvxLst", "StTim");
    hkpConvexListShape const * list = static_cast<hkpConvexListShape const *>(b.getShape());
    hkVector4 timInfo;
    hkSweptTransformUtil::calcTimInfo(*a.getMotionState(), *b.getMotionState(), input.m_stepInfo.m_deltaTime, timInfo);
    hkpProcessCollisionOutputBackup backupOutput(output);

    if (m_inGskMode)
    {
checkHull:
        if (m_separatingNormal(3) > input.getTolerance())
        {
            m_separatingNormal(3) -= timInfo.dot4xyz1(m_separatingNormal);
            if (m_separatingNormal(3) > input.getTolerance())
            {
                if (m_manifold.m_numContactPoints)
                {
                    hkGskManifold_cleanup(m_manifold, m_contactMgr, *output.m_constraintOwner.val());
                }
                goto done;
            }
        }

        HK_MONITOR_TIMER("StGsk");
        hkpMapPointsToSubShapeContactMgr mapper(m_contactMgr);
        m_contactMgr = &mapper;
        hkpPredGskfAgent::processCollision(a, b, input, output);
        m_contactMgr = mapper.m_contactMgr;
        if (mapper.m_invalidPoint)
        {
useChildren:
            backupOutput.rollbackOutput(a, b, output, m_contactMgr);
            switchToStreamMode(*output.m_constraintOwner.val());
            goto processChildren;
        }
        if (m_manifold.m_numContactPoints && !m_processCalled)
        {
            float maxDepth = 2.0f * hkMath::min2(a.getRootCollidable()->getAllowedPenetrationDepth(), b.getRootCollidable()->getAllowedPenetrationDepth());
            if (m_separatingNormal(3) < -maxDepth)
            {
                goto useChildren;
            }
        }
    }
    else
    {
processChildren:
        HK_MONITOR_TIMER("StStream");
        if (m_streamCounter-- < 0)
        {
            m_streamCounter = 25;
            hkpGsk::GetClosesetPointInput query;
            hkTransform aTb;
            aTb.setMulInverseMul(a.getTransform(), b.getTransform());
            query.m_shapeA = static_cast<hkpConvexShape const *>(a.getShape());
            query.m_shapeB = static_cast<hkpConvexShape const *>(b.getShape());
            query.m_aTb = &aTb;
            query.m_transformA = &a.getTransform();
            query.m_tolerance = input.getTolerance();
            hkVector4 point;
            if (hkpGsk::getClosestPoint(query, m_cache, m_separatingNormal, point))
            {
                switchToGskMode(*output.m_constraintOwner.val());
                backupOutput.rollbackOutput(a, b, output, m_contactMgr);
                goto checkHull;
            }
            getStream().m_distance = -m_separatingNormal(3);
        }

        getStream().m_distance -= timInfo.length3();
        hkpAgent3ProcessInput agentInput;
        agentInput.m_bodyA = &a;
        agentInput.m_bodyB = &b;
        agentInput.m_contactMgr = m_contactMgr;
        agentInput.m_input = &input;
        agentInput.m_linearTimInfo = timInfo;
        {
            hkMotionState const * motionA = a.getMotionState();
            hkMotionState const * motionB = b.getMotionState();
            agentInput.m_aTb.setMulInverseMul(motionA->getTransform(), motionB->getTransform());
        }
        {
            int numChildren = list->m_childShapes.getSize();
            hkLocalBuffer<hkpShapeKey> hits(numChildren + 1, HK_NULL);
            for (int i = 0; i < numChildren; ++i)
            {
                hits[i] = i;
            }
            hits[numChildren] = HK_INVALID_SHAPE_KEY;
            hkAgent1nMachine_Process(&getStream().m_track, agentInput, list, hits.begin(), output);
        }
    }

done:
    m_processCalled = true;
    HK_MONITOR_TIMER("lt");
}
