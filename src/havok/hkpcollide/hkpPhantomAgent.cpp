#define HK_LIBRARY_BUILD
#include "havok/hkpcollide/hkpPhantomAgent.h"
#include "havok/hkpcollide/hkpPhantomCallbackShape.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"

void hkpPhantomAgent::registerAgent(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::AgentFuncs funcs;
    funcs.m_createFunc = createPhantomAgent;
    funcs.m_getPenetrationsFunc = staticGetPenetrations;
    funcs.m_getClosestPointFunc = staticGetClosestPoints;
    funcs.m_linearCastFunc = staticLinearCast;
    funcs.m_isPredictive = true;
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_PHANTOM_CALLBACK, HK_SHAPE_ALL);
    dispatcher->registerCollisionAgent(funcs, HK_SHAPE_ALL, HK_SHAPE_PHANTOM_CALLBACK);
}

hkpPhantomAgent::hkpPhantomAgent(hkpCdBody const & a, hkpCdBody const & b, hkpContactMgr * mgr)
    : hkpCollisionAgent(mgr)
{
    m_collidableA = a.getRootCollidable();
    m_collidableB = b.getRootCollidable();
    m_typeA = a.getShape()->getType();
    m_typeB = b.getShape()->getType();
}

hkpCollisionAgent * hkpPhantomAgent::createPhantomAgent(hkpCdBody const & a, hkpCdBody const & b,
    hkpCollisionInput const & input, hkpContactMgr * mgr)
{
    hkpPhantomAgent * agent = new hkpPhantomAgent(a, b, mgr);
    if (agent->m_typeA == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkpShape const * shape = a.getShape();
        hkpPhantomCallbackShape * phantom = static_cast<hkpPhantomCallbackShape *>(const_cast<hkpShape *>(shape));
        phantom->phantomEnterEvent(a.getRootCollidable(), b.getRootCollidable(), input);
        agent->m_phantomA = phantom;
    }
    if (agent->m_typeB == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkpShape const * shape = b.getShape();
        hkpPhantomCallbackShape * phantom = static_cast<hkpPhantomCallbackShape *>(const_cast<hkpShape *>(shape));
        phantom->phantomEnterEvent(b.getRootCollidable(), a.getRootCollidable(), input);
        agent->m_phantomB = phantom;
    }
    return agent;
}

hkpCollisionAgent * hkpPhantomAgent::createNoPhantomAgent(hkpCdBody const & a, hkpCdBody const & b,
    hkpCollisionInput const & input, hkpContactMgr *)
{
    if (a.getShape()->getType() == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkpShape const * shape = a.getShape();
        hkpPhantomCallbackShape * phantom = static_cast<hkpPhantomCallbackShape *>(const_cast<hkpShape *>(shape));
        phantom->phantomEnterEvent(a.getRootCollidable(), b.getRootCollidable(), input);
    }
    if (b.getShape()->getType() == HK_SHAPE_PHANTOM_CALLBACK)
    {
        hkpShape const * shape = b.getShape();
        hkpPhantomCallbackShape * phantom = static_cast<hkpPhantomCallbackShape *>(const_cast<hkpShape *>(shape));
        phantom->phantomEnterEvent(b.getRootCollidable(), a.getRootCollidable(), input);
    }
    return HK_NULL;
}

void hkpPhantomAgent::cleanup(hkpConstraintOwner &)
{
    if (m_typeA == HK_SHAPE_PHANTOM_CALLBACK)
        m_phantomA->phantomLeaveEvent(m_collidableA, m_collidableB);
    if (m_typeB == HK_SHAPE_PHANTOM_CALLBACK)
        m_phantomB->phantomLeaveEvent(m_collidableB, m_collidableA);
    delete this;
}

void hkpPhantomAgent::processCollision(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &)
{
    // Retail phantoms produce no contact response.
}

void hkpPhantomAgent::getPenetrations(hkpCdBody const & a, hkpCdBody const & b,
    hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    collector.addCdBodyPair(a, b);
}

void hkpPhantomAgent::staticGetPenetrations(hkpCdBody const & a, hkpCdBody const & b,
    hkpCollisionInput const &, hkpCdBodyPairCollector & collector)
{
    collector.addCdBodyPair(a, b);
}

void hkpPhantomAgent::getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &)
{
    // The retail closest-point query returns without adding any points.
}

void hkpPhantomAgent::staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &)
{
    // The retail static query also leaves the collector untouched.
}

void hkpPhantomAgent::linearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &,
    hkpCdPointCollector &, hkpCdPointCollector *)
{
    // The retail cast returns without adding any hits.
}

void hkpPhantomAgent::staticLinearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &,
    hkpCdPointCollector &, hkpCdPointCollector *)
{
    // The retail static cast also returns without adding hits.
}
