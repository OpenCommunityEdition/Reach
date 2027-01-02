/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\Gjk\\hkpPredGskfAgent.cpp"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkTraceStream.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpinternal/hkpGsk.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"

#include "havok/hkpcollide/hkpPredGskfAgent.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern "C" void hk4dGskCollideCalcToi(hkpAgent3ProcessInput const &, float, float, float, hkpGskCache &, hkVector4 &, hkpProcessCollisionOutput &);

/* ---------- globals */

/* ---------- public code */

template<>
hkTraceStream & hkSingleton<hkTraceStream>::getInstance()
{
    return *s_instance;
}

void hkpPredGskfAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs f;
    f.m_createFunc = createPredGskfAgent;
    f.m_getPenetrationsFunc = staticGetPenetrations;
    f.m_getClosestPointFunc = staticGetClosestPoints;
    f.m_linearCastFunc = staticLinearCast;
    f.m_isFlipped = false;
    f.m_isPredictive = true;
    dispatcher->registerCollisionAgent(f, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
}

hkpCollisionAgent * hkpPredGskfAgent::createPredGskfAgent(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        agent = new hkpPredGskfAgent(bodyA, bodyB, input, mgr);
    }
    else
    {
        agent = new hkpGskBaseAgent(bodyA, bodyB, mgr);
    }
    return agent;
}

void hkpPredGskfAgent::processCollision(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    char names[2][128];
    hkTimeFunctionHelper functionTimer;
    {
        HK_MONITOR_TIMER("TtGsk");
    }
    {

        if (m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime)
        {
            if (!input.m_collisionQualityInfo->m_useContinuousPhysics.val())
            {
                m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                goto processContacts;
            }

            hkTransform tA0;
            hkTransform transformB;
            hkpCdBody bodyA0(&bodyA, &tA0);
            bodyA0.setShape(bodyA.getShape(), bodyA.getShapeKey());
            hkpCdBody cdBodyB(&bodyB, &transformB);
            cdBodyB.setShape(bodyB.getShape(), bodyB.getShapeKey());

            hkSweptTransformUtil::lerp2(bodyA.getMotionState()->getSweptTransform(), input.m_stepInfo.m_startTime, tA0);
            hkSweptTransformUtil::lerp2(bodyB.getMotionState()->getSweptTransform(), input.m_stepInfo.m_startTime, transformB);

            hkpConvexShape const * convA = static_cast<hkpConvexShape const *>(bodyA.getShape());
            hkpConvexShape const * convexB = static_cast<hkpConvexShape const *>(bodyB.getShape());
            hkpGsk gsk;
            gsk.init(convA, convexB, m_cache);
            calcSeparatingNormal(bodyA0, cdBodyB, input.m_collisionQualityInfo->m_keepContact, gsk, m_separatingNormal);
            gsk.checkForChangesAndUpdateCache(m_cache);
        }

        m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;

        hkVector4 timInfo;
        hkMotionState const * motionStateA = bodyA.getMotionState();
        hkMotionState const * motionStateB = bodyB.getMotionState();
        hkSweptTransformUtil::calcTimInfo(*motionStateA, *motionStateB, input.m_stepInfo.m_deltaTime, timInfo);
        float dp3 = timInfo.dot3(m_separatingNormal);
        float distAtT1 = (m_separatingNormal(3) - dp3) - timInfo(3);

        if (distAtT1 > input.m_collisionQualityInfo->m_keepContact && distAtT1 > 0.5f * m_allowedPenetration)
        {
            if (0) hkTraceStream::getInstance().dontPrintf("Tim", "#    Tim    %-6s %-6s        dist:%2.4f  \n", names[0], names[1], distAtT1);
            m_separatingNormal(3) = distAtT1;
            if (m_manifold.m_numContactPoints)
            {
                hkGskManifold_cleanup(m_manifold, m_contactMgr, *output.m_constraintOwner.val());
            }
        }
        else
        {
            if (input.m_collisionQualityInfo->m_useContinuousPhysics.val())
            {
                hkpAgent3ProcessInput agentInput;
                agentInput.m_bodyA = &bodyA;
                agentInput.m_bodyB = &bodyB;
                agentInput.m_input = &input;
                agentInput.m_contactMgr = m_contactMgr;
                agentInput.m_distAtT1 = distAtT1;
                agentInput.m_linearTimInfo = timInfo;

                hkpCollisionQualityInfo const * qualityData = input.m_collisionQualityInfo;
                float startSep = m_separatingNormal(3);
                float minSeparation = hkMath::min2(qualityData->m_minSeparation * m_allowedPenetration, startSep + qualityData->m_minExtraSeparation * m_allowedPenetration);
                if (distAtT1 >= minSeparation)
                {
                    goto checkManifold;
                }
                float toiDist = hkMath::min2(qualityData->m_toiSeparation * m_allowedPenetration, startSep + qualityData->m_toiExtraSeparation * m_allowedPenetration);
                hk4dGskCollideCalcToi(agentInput, m_allowedPenetration, minSeparation, toiDist, m_cache, m_separatingNormal, output);
                goto processContacts;
            }

checkManifold:
            if (distAtT1 > input.m_collisionQualityInfo->m_manifoldTimDistance)
            {
                if (0) hkTraceStream::getInstance().dontPrintf("Pts", "#    Pts    %-6s %-6s        dist:%2.4f  \n", names[0], names[1], distAtT1);
                m_separatingNormal(3) = distAtT1;
                hkpGskManifoldWork work;
                hkGskManifold_init(m_manifold, m_separatingNormal, bodyA, bodyB, input.getTolerance(), work);
                hkGskManifold_verifyAndGetPoints(m_manifold, work, 0, output, m_contactMgr);
            }
            else
            {
processContacts:
                processCollisionNoTim(bodyA, bodyB, input, output);
            }
        }
    }
}
