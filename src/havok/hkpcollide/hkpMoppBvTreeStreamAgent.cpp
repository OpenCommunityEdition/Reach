/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpMoppBvTreeStreamAgent.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpMoppBvTreeStreamAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    typedef hkpSymmetricAgentLinearCast<hkpMoppAgent> FlippedAgent;
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = hkpBvTreeStreamAgent::createBvTreeShapeAgent;
        funcs.m_getPenetrationsFunc = FlippedAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = FlippedAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = FlippedAgent::staticLinearCast;
        funcs.m_isFlipped = true;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_MOPP, HK_SHAPE_CONVEX);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = hkpBvTreeStreamAgent::createShapeBvAgent;
        funcs.m_getPenetrationsFunc = hkpMoppAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpMoppAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpMoppAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_CONVEX, HK_SHAPE_MOPP);
    }
    {
        hkpCollisionDispatcher::AgentFuncs funcs;
        funcs.m_createFunc = hkpMoppAgent::createBvBvAgent;
        funcs.m_getPenetrationsFunc = hkpMoppAgent::staticGetPenetrations;
        funcs.m_getClosestPointFunc = hkpMoppAgent::staticGetClosestPoints;
        funcs.m_linearCastFunc = hkpMoppAgent::staticLinearCast;
        funcs.m_isFlipped = false;
        funcs.m_isPredictive = true;
        dispatcher->registerCollisionAgent(funcs, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
    }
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

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpMoppBvTreeStreamAgent::registerAgent(class hkpCollisionDispatcher *);
// public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &);
// public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *);

//public: static void hkpMoppBvTreeStreamAgent::registerAgent(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent@hkpMoppBvTreeStreamAgent@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticGetPenetrations(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdBodyPairCollector &)
//{
//    mangled_ppc("?staticGetPenetrations@?$hkpSymmetricAgentLinearCast@VhkpMoppAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdBodyPairCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticGetClosestPoints(class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpCdPointCollector &)
//{
//    mangled_ppc("?staticGetClosestPoints@?$hkpSymmetricAgentLinearCast@VhkpMoppAgent@@@@SAXABVhkpCdBody@@0ABUhkpCollisionInput@@AAVhkpCdPointCollector@@@Z");
//};

//public: static void hkpSymmetricAgentLinearCast<class hkpMoppAgent>::staticLinearCast(class hkpCdBody const &, class hkpCdBody const &, struct hkpLinearCastCollisionInput const &, class hkpCdPointCollector &, class hkpCdPointCollector *)
//{
//    mangled_ppc("?staticLinearCast@?$hkpSymmetricAgentLinearCast@VhkpMoppAgent@@@@SAXABVhkpCdBody@@0ABUhkpLinearCastCollisionInput@@AAVhkpCdPointCollector@@PAV4@@Z");
//};

