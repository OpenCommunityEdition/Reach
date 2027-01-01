/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define __FILE_HAVOK__ ".\\Agent\\ConvexAgent\\Gjk\\hkpGskfAgent.cpp"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpinternal/hkpGskAgentUtil.h"

#include "havok\hkpcollide\hkpGskfAgent.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpGskfAgent::initAgentFunc(hkpCollisionDispatcher::AgentFuncs & funcs)
{
    funcs.m_createFunc = createGskfAgent;
    funcs.m_getPenetrationsFunc = staticGetPenetrations;
    funcs.m_getClosestPointFunc = staticGetClosestPoints;
    funcs.m_linearCastFunc = staticLinearCast;
    funcs.m_isFlipped = false;
    funcs.m_isPredictive = false;
}

void hkpGskfAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    initAgentFunc(funcs);
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
}

hkpGskfAgent::hkpGskfAgent(hkpCdBody const & a, hkpCdBody const & b, hkpContactMgr * mgr)
    : hkpGskBaseAgent(a, b, mgr)
{
}

hkpCollisionAgent * hkpGskfAgent::createGskfAgent(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const &, hkpContactMgr * mgr)
{
    hkpCollisionAgent * agent;
    if (mgr)
    {
        agent = new hkpGskfAgent(a, b, mgr);
    }
    else
    {
        agent = new hkpGskBaseAgent(a, b, mgr);
    }
    return agent;
}

void hkpGskfAgent::cleanup(hkpConstraintOwner & owner)
{
    hkGskManifold_cleanup(m_manifold, m_contactMgr, owner);
    delete this;
}

void hkpGskfAgent::removePoint(unsigned short id)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        if (m_manifold.m_contactPoints[i].m_id == id)
        {
            hkGskManifold_removePoint(m_manifold, i);
            break;
        }
    }
}

void hkpGskfAgent::commitPotential(unsigned short id)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        if (m_manifold.m_contactPoints[i].m_id == 0xffff)
        {
            m_manifold.m_contactPoints[i].m_id = id;
            break;
        }
    }
}

void hkpGskfAgent::createZombie(unsigned short id)
{
    for (int i = 0; i < m_manifold.m_numContactPoints; ++i)
    {
        hkpGskManifold::ContactPoint & point = m_manifold.m_contactPoints[i];
        if (point.m_id == id)
        {
            point.m_dimA = 0;
            point.m_dimB = 0;
            break;
        }
    }
}

void hkpGskfAgent::processCollisionNoTim(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
    hkpAgent3ProcessInput agentInput;
    agentInput.m_bodyA = &a;
    agentInput.m_bodyB = &b;
    agentInput.m_contactMgr = m_contactMgr;
    agentInput.m_input = &input;

    {
        hkMotionState const * motionA = a.getMotionState();
        hkMotionState const * motionB = b.getMotionState();
        agentInput.m_aTb.setMulInverseMul(motionA->getTransform(), motionB->getTransform());
    }

    hkpGskCache agentData;
    hkpAgentEntry entry;
    hkGskAgentUtil_processCollisionNoTim(agentInput, &entry, &agentData, m_cache, m_manifold, m_separatingNormal, output);
}

void hkpGskfAgent::processCollision(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output)
{
#line 175
    HK_ASSERT2(0x57213df1, m_contactMgr, "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");

    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerBeginListCommand * timer = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(stream.getEnd());
            timer->m_commandAndMonitor = "LtGskAgent";
            timer->m_firstSplit = "StTim";
            timer->setTime();
            stream.setEnd(reinterpret_cast<char *>(timer + 1));
        }
    }

    if (m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime)
    {
        hkVector4 timInfo;
        hkSweptTransformUtil::calcTimInfo(*a.getMotionState(), *b.getMotionState(), input.m_stepInfo.m_deltaTime, timInfo);
        if (m_separatingNormal(3) > input.getTolerance())
        {
            m_separatingNormal(3) -= timInfo.dot4xyz1(m_separatingNormal);
            if (m_separatingNormal(3) > input.getTolerance())
            {
                goto endList;
            }
        }
    }

    HK_MONITOR_TIMER("StGsk");

    m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
    processCollisionNoTim(a, b, input, output);

endList:
    HK_MONITOR_TIMER("lt");
}

hkpGskManifold::hkpGskManifold()
{
    init();
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpGskfAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &);
// public: static void hkpGskfAgent::registerAgent(class hkpCollisionDispatcher *);
// protected: hkpGskfAgent::hkpGskfAgent(class hkpCdBody const &, class hkpCdBody const &, class hkpContactMgr *);
// public: static class hkpCollisionAgent * hkpGskfAgent::createGskfAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *);
// public: virtual void hkpGskfAgent::cleanup(class hkpConstraintOwner &);
// public: virtual void hkpGskfAgent::removePoint(unsigned short);
// public: virtual void hkpGskfAgent::commitPotential(unsigned short);
// public: virtual void hkpGskfAgent::createZombie(unsigned short);
// protected: void hkpGskfAgent::processCollisionNoTim(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: virtual void hkpGskfAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &);
// public: hkpGskManifold::hkpGskManifold(void);

//public: static void hkpGskfAgent::initAgentFunc(struct hkpCollisionDispatcher::AgentFuncs &)
//{
//    mangled_ppc("?initAgentFunc@hkpGskfAgent@@SAXAAUAgentFuncs@hkpCollisionDispatcher@@@Z");
//};

//public: static void hkpGskfAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpGskfAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//protected: hkpGskfAgent::hkpGskfAgent(class hkpCdBody const &, class hkpCdBody const &, class hkpContactMgr *)
//{
//    mangled_ppc("??0hkpGskfAgent@@IAA@ABVhkpCdBody@@0PAVhkpContactMgr@@@Z");
//};

//public: static class hkpCollisionAgent * hkpGskfAgent::createGskfAgent(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *)
//{
//    mangled_ppc("?createGskfAgent@hkpGskfAgent@@SAPAVhkpCollisionAgent@@ABVhkpCdBody@@0ABUhkpCollisionInput@@PAVhkpContactMgr@@@Z");
//};

//public: virtual void hkpGskfAgent::cleanup(class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkpGskfAgent@@UAAXAAVhkpConstraintOwner@@@Z");
//};

//public: virtual void hkpGskfAgent::removePoint(unsigned short)
//{
//    mangled_ppc("?removePoint@hkpGskfAgent@@UAAXG@Z");
//};

//public: virtual void hkpGskfAgent::commitPotential(unsigned short)
//{
//    mangled_ppc("?commitPotential@hkpGskfAgent@@UAAXG@Z");
//};

//public: virtual void hkpGskfAgent::createZombie(unsigned short)
//{
//    mangled_ppc("?createZombie@hkpGskfAgent@@UAAXG@Z");
//};

//protected: void hkpGskfAgent::processCollisionNoTim(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollisionNoTim@hkpGskfAgent@@IAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: virtual void hkpGskfAgent::processCollision(class hkpCdBody const &, class hkpCdBody const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?processCollision@hkpGskfAgent@@UAAXABVhkpCdBody@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: hkpGskManifold::hkpGskManifold(void)
//{
//    mangled_ppc("??0hkpGskManifold@@QAA@XZ");
//};

