/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_CONVEX_LIST_AGENT3_INTERNAL

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpConvexListShape.h"
#include "havok/hkpcollide/hkpPredGskAgent3.h"
#include "havok/hkpcollide/hkpConvexListAgent3Internal.h"
#include "havok/hkpinternal/hkpGsk.h"
#include <string.h>

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\ConvexList3\\hkpConvexListAgent3.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * hkpContactMgr::operator new(unsigned int size)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return object;
}

void hkpContactMgr::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkpContactMgr::hkpContactMgr(Type type)
    : m_type(type)
{
}

void hkpContactMgr::cleanup()
{
}

unsigned short hkpContactMgr::addContactPoint(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
                                              hkpProcessCollisionOutput & output, hkpGskCache const * cache, hkContactPoint & point)
{
    return addContactPointImpl(a, b, input, output, cache, point);
}

hkResult hkpContactMgr::reserveContactPoints(int count)
{
    return reserveContactPointsImpl(count);
}

void hkpContactMgr::removeContactPoint(unsigned short id, hkpConstraintOwner & owner)
{
    removeContactPointImpl(id, owner);
}

hkpContactMgr::ToiAccept hkpContactMgr::addToi(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
                                               hkpProcessCollisionOutput & output, float toi, hkContactPoint & cp, hkpGskCache const * cache,
                                               float & projectedVelocity, hkpContactPointProperties & propertiesOut)
{
    return addToiImpl(a, b, input, output, toi, cp, cache, projectedVelocity, propertiesOut);
}

void hkpContactMgr::removeToi(hkpConstraintOwner & owner, hkpContactPointProperties & properties)
{
    removeToiImpl(owner, properties);
}

float hkpCollidable::getAllowedPenetrationDepth() const
{
    return m_allowedPenetrationDepth;
}

void hkpGskManifold::init()
{
    *reinterpret_cast<unsigned int *>(this) = 0;
}

hkpGsk::GetClosesetPointInput::GetClosesetPointInput()
{
}

hkpAgent3ProcessInput::hkpAgent3ProcessInput(hkpAgent3ProcessInput const & input)
    : hkpAgent3Input(input),
      m_distAtT1(input.m_distAtT1)
{
    reinterpret_cast<__vector4 &>(m_linearTimInfo) = reinterpret_cast<__vector4 const &>(input.m_linearTimInfo);
}

void * hkConvexListAgent3Data::operator new(unsigned int n, void * storage)
{
#line 83
    HK_ASSERT(0x77bb90a1, n == sizeof(hkConvexListAgent3Data));
    return storage;
}

hkConvexListAgent3Data::hkConvexListAgent3Data()
{
}

hkpProcessCollisionOutputBackup::hkpProcessCollisionOutputBackup(hkpProcessCollisionOutput const & output)
{
    m_firstFreeContactPoint = output.m_firstFreeContactPoint;
    m_toi = output.m_toi;
    if (output.m_potentialContacts)
    {
        m_potentialInfo = *output.m_potentialContacts;
    }
}

void hkpProcessCollisionOutputBackup::rollbackOutput(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpProcessCollisionOutput & output, hkpContactMgr * mgr)
{
    if (output.m_toi.m_time != m_toi.m_time)
    {
        mgr->removeToi(*output.m_constraintOwner.val(), output.m_toi.m_properties);
        output.m_toi = m_toi;
    }
    output.m_firstFreeContactPoint = m_firstFreeContactPoint;
    if (output.m_potentialContacts)
    {
        *output.m_potentialContacts = m_potentialInfo;
    }
}

hkpMapPointsToSubShapeContactMgr::hkpMapPointsToSubShapeContactMgr(hkpContactMgr * mgr)
    : hkpContactMgr(hkpContactMgr::TYPE_NULL_CONTACT_MGR)
{
    m_contactMgr = mgr;
    m_invalidPoint = false;
}

unsigned short hkpMapPointsToSubShapeContactMgr::addContactPointImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
                                                                     hkpProcessCollisionOutput & output, hkpGskCache const * contactCache, hkContactPoint & cp)
{
    hkpCdBody const * aMod = &a;
    hkpCdBody const * bMod = &b;
    hkpCdBody aTemp;
    hkpCdBody bTemp;
    if (a.getShape()->getType() == HK_SHAPE_CONVEX_LIST)
    {
        int shapeKey = (0xff00 & contactCache->m_vertices[0]) >> 8;
        for (int i = 1; i < contactCache->m_dimA; ++i)
        {
            int shapeKey2 = (0xff00 & contactCache->m_vertices[i]) >> 8;
            if (shapeKey2 != shapeKey)
            {
                m_invalidPoint = true;
                return 0xffff;
            }
        }
        hkpShapeBuffer buffer;
        hkpShape const * childShape = static_cast<hkpConvexListShape const *>(a.getShape())->getChildShape(shapeKey, buffer);
        new (&aTemp) hkpCdBody(&a);
        aTemp.setShape(childShape, shapeKey);
        aMod = &aTemp;
    }
    if (b.getShape()->getType() == HK_SHAPE_CONVEX_LIST)
    {
        int shapeKey = (0xff00 & contactCache->m_vertices[contactCache->m_dimA]) >> 8;
        for (int i = contactCache->m_dimA + 1; i < contactCache->m_dimA + contactCache->m_dimB; ++i)
        {
            int shapeKey2 = (0xff00 & contactCache->m_vertices[i]) >> 8;
            if (shapeKey2 != shapeKey)
            {
                m_invalidPoint = true;
                return 0xffff;
            }
        }
        hkpShapeBuffer buffer;
        hkpShape const * childShape = static_cast<hkpConvexListShape const *>(b.getShape())->getChildShape(shapeKey, buffer);
        new (&bTemp) hkpCdBody(&b);
        bTemp.setShape(childShape, shapeKey);
        bMod = &bTemp;
    }
    return m_contactMgr->addContactPoint(*aMod, *bMod, input, output, contactCache, cp);
}

hkResult hkpMapPointsToSubShapeContactMgr::reserveContactPointsImpl(int numPoints)
{
    return m_contactMgr->reserveContactPoints(numPoints);
}

void hkpMapPointsToSubShapeContactMgr::removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner)
{
    m_contactMgr->removeContactPoint(id, owner);
}

void hkpMapPointsToSubShapeContactMgr::processContactImpl(hkpCollidable const & a, hkpCollidable const & b, hkpProcessCollisionInput const & input,
                                                          hkpProcessCollisionData & collisionData)
{
    m_contactMgr->processContact(a, b, input, collisionData);
}

void hkpMapPointsToSubShapeContactMgr::cleanup()
{
    m_contactMgr->cleanup();
}

hkpContactMgr::ToiAccept hkpMapPointsToSubShapeContactMgr::addToiImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
                                                                      hkpProcessCollisionOutput & output, float toi, hkContactPoint & cp,
                                                                      hkpGskCache const * gskCache, float & projectedVelocity, hkpContactPointProperties & propertiesOut)
{
    hkpCdBody const * aMod = &a;
    hkpCdBody const * bMod = &b;
    hkpCdBody aTemp;
    hkpCdBody bTemp;
    if (a.getShape()->getType() == HK_SHAPE_CONVEX_LIST)
    {
        int shapeKey = (0xff00 & gskCache->m_vertices[0]) >> 8;
        for (int i = 1; i < gskCache->m_dimA; ++i)
        {
            int shapeKey2 = (0xff00 & gskCache->m_vertices[i]) >> 8;
            if (shapeKey2 != shapeKey)
            {
                m_invalidPoint = true;
                return TOI_REJECT;
            }
        }
        hkpShapeBuffer buffer;
        hkpShape const * childShape = static_cast<hkpConvexListShape const *>(a.getShape())->getChildShape(shapeKey, buffer);
        new (&aTemp) hkpCdBody(&a);
        aTemp.setShape(childShape, shapeKey);
        aMod = &aTemp;
    }
    if (b.getShape()->getType() == HK_SHAPE_CONVEX_LIST)
    {
        int shapeKey = (0xff00 & gskCache->m_vertices[gskCache->m_dimA]) >> 8;
        for (int i = gskCache->m_dimA + 1; i < gskCache->m_dimA + gskCache->m_dimB; ++i)
        {
            int shapeKey2 = (0xff00 & gskCache->m_vertices[i]) >> 8;
            if (shapeKey2 != shapeKey)
            {
                m_invalidPoint = true;
                return TOI_REJECT;
            }
        }
        hkpShapeBuffer buffer;
        hkpShape const * childShape = static_cast<hkpConvexListShape const *>(b.getShape())->getChildShape(shapeKey, buffer);
        new (&bTemp) hkpCdBody(&b);
        bTemp.setShape(childShape, shapeKey);
        bMod = &bTemp;
    }
    return m_contactMgr->addToi(*aMod, *bMod, input, output, toi, cp, gskCache, projectedVelocity, propertiesOut);
}

void hkpMapPointsToSubShapeContactMgr::removeToiImpl(hkpConstraintOwner & owner, hkpContactPointProperties & properties)
{
    m_contactMgr->removeToi(owner, properties);
}

namespace hkPredGskAgent3
{
void setGskFlagToTrue(void * data, hkpGskCache::GskFlagValues flag)
{
    static_cast<hkpGskCache *>(data)->m_flags |= flag;
}

void setGskFlagToFalse(void * data, hkpGskCache::GskFlagValues flag)
{
    static_cast<hkpGskCache *>(data)->m_flags &= ~flag;
}
}

namespace hkConvexListAgent3
{
int isInGskMode(void const * data)
{
    return hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE);
}

hkConvexListAgent3Data * getConvexListaData(hkpAgentEntry const * entry, void * data)
{
#line 106
    HK_ASSERT2(0xad6544aa, !isInGskMode(data), "Wrong mode.");
    return reinterpret_cast<hkConvexListAgent3Data *>(static_cast<char *>(data) + sizeof(hkpGskCache));
}

hkPredGskAgent3Data * getPredGskData(hkpAgentEntry const * entry, void * data)
{
    return static_cast<hkPredGskAgent3Data *>(data);
}

void switchToStreamMode(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkpProcessCollisionOutput & output)
{
#line 118
    HK_ASSERT2(0xad8755da, isInGskMode(agentData), "Not in Gsk mode ?");
    hkPredGskAgent3::cleanup(entry, getPredGskData(entry, agentData), input.m_contactMgr, *output.m_constraintOwner.val());
    hkPredGskAgent3::setGskFlagToFalse(agentData, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE);
    new (getConvexListaData(entry, agentData)) hkConvexListAgent3Data();
    hkAgent1nMachine_Create(&getConvexListaData(entry, agentData)->m_track);
    getConvexListaData(entry, agentData)->m_streamCounter = 25;
}

void switchToGskMode(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkpProcessCollisionOutput & output)
{
    hkAgent1nMachine_Destroy(&getConvexListaData(entry, agentData)->m_track, input.m_input->m_dispatcher, input.m_contactMgr, *output.m_constraintOwner.val());
    hkPredGskAgent3::setGskFlagToTrue(agentData, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE);
    getPredGskData(entry, agentData)->m_manifold.init();
}

void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    funcs.m_createFunc = create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = sepNormal;
    funcs.m_cleanupFunc = cleanup;
    funcs.m_removePointFunc = removePoint;
    funcs.m_commitPotentialFunc = commitPotential;
    funcs.m_createZombieFunc = createZombie;
    funcs.m_updateFilterFunc = updateFilter;
    funcs.m_calcStatisticsFunc = calcStatistics;
    funcs.m_invalidateTimFunc = invalidateTim;
    funcs.m_warpTimeFunc = warpTime;
    funcs.m_destroyFunc = destroy;
    funcs.m_isPredictive = true;
}

void registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX_LIST);
    dispatcher->registerAgent3(funcs, HK_SHAPE_CONVEX_LIST, HK_SHAPE_CONVEX_LIST);
}

hkpAgent1nTrack * getAgent1nTrack(hkpAgentEntry const * entry, void * agentData)
{
    return &getConvexListaData(entry, agentData)->m_track;
}

hkpAgent1nTrack const * getAgent1nTrack(hkpAgentEntry const * entry, void const * agentData)
{
    return &getConvexListaData(entry, const_cast<void *>(agentData))->m_track;
}

void updateFilter(hkpAgentEntry * entry, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB,
                  hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
    if (!isInGskMode(agentData))
    {
#line 156
        HK_ASSERT(0xf031ed45, bodyB.getShape()->getType() == HK_SHAPE_CONVEX_LIST);
        hkpConvexListShape const * shapeB = static_cast<hkpConvexListShape const *>(bodyB.getShape());
        hkpShapeContainer const * container = shapeB->getContainer();
        hkpAgent1nMachine_VisitorInput filterInput;
        filterInput.m_bodyA = &bodyA;
        filterInput.m_bodyB = &bodyB;
        filterInput.m_input = &input;
        filterInput.m_contactMgr = mgr;
        filterInput.m_constraintOwner = &owner;
        filterInput.m_containerB = container;
        hkpAgent1nTrack * agent = &getConvexListaData(entry, agentData)->m_track;
        hkAgent1nMachine_UpdateShapeCollectionFilter(agent, filterInput);
    }
}

void calcStatistics(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    if (!isInGskMode(agentData))
    {
        collector->pushDir("hkConvexListAgent3");
        hkpAgent1nTrack * track = &getConvexListaData(entry, agentData)->m_track;
        hkpAgentMachineUtil::calc1nStatistics(*track, input, collector);
        collector->popDir();
    }
}

void invalidateTim(hkpAgentEntry * entry, void * agentData, hkpCollisionInput const & input)
{
    if (!isInGskMode(agentData))
    {
        hkpAgent1nTrack * track = &getConvexListaData(entry, agentData)->m_track;
        hkAgent1nMachine_InvalidateTim(track, input);
    }
}

void warpTime(hkpAgentEntry * entry, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input)
{
    if (!isInGskMode(agentData))
    {
        hkpAgent1nTrack * track = &getConvexListaData(entry, agentData)->m_track;
        hkAgent1nMachine_WarpTime(track, oldTime, newTime, input);
    }
}

void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * freeMemory)
{
#line 206
    HK_ASSERT(0xf031ed46, input.m_bodyB->getShape()->getType() == HK_SHAPE_CONVEX_LIST);
    void * ret = hkPredGskAgent3::create(input, entry, freeMemory);
    hkPredGskAgent3::setGskFlagToTrue(freeMemory, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE);
    hkPredGskAgent3::setGskFlagToFalse(freeMemory, static_cast<hkpGskCache::GskFlagValues>(FLAG_PROCESS_FUNCTION_CALLED));
    return ret;
}

void destroy(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher)
{
    if (isInGskMode(agentData))
    {
        hkPredGskAgent3::destroy(entry, getPredGskData(entry, agentData), mgr, owner, dispatcher);
    }
    else
    {
        hkAgent1nMachine_Destroy(&getConvexListaData(entry, agentData)->m_track, dispatcher, mgr, owner);
    }
}

void sepNormal(hkpAgent3Input const & input, hkpAgentEntry * entry, void * agentData, hkVector4 & separatingNormalOut)
{
    if (isInGskMode(agentData))
    {
        hkPredGskAgent3::sepNormal(input, entry, agentData, separatingNormalOut);
    }
    else
    {
        separatingNormalOut = hkTransform::getIdentity().getColumn(0);
        separatingNormalOut(3) = -0.5f * 3.40282e38f;
    }
}

void * cleanup(hkpAgentEntry * entry, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
#line 247
    HK_ASSERT2(0xad7644dd, isInGskMode(agentData), "This can only happen in gsk-mode. Other wise the separating distance should be set to -0.5f*HK_REAL_MAX.");
    return hkPredGskAgent3::cleanup(entry, getPredGskData(entry, agentData), mgr, owner);
}

void removePoint(hkpAgentEntry * entry, void * agentData, unsigned short idToRemove)
{
    if (isInGskMode(agentData))
    {
        hkPredGskAgent3::removePoint(entry, getPredGskData(entry, agentData), idToRemove);
    }
}

void commitPotential(hkpAgentEntry * entry, void * agentData, unsigned short idToCommit)
{
    if (isInGskMode(agentData))
    {
        hkPredGskAgent3::commitPotential(entry, getPredGskData(entry, agentData), idToCommit);
    }
}

void createZombie(hkpAgentEntry * entry, void * agentData, unsigned short idToConvert)
{
    if (isInGskMode(agentData))
    {
        hkPredGskAgent3::createZombie(entry, getPredGskData(entry, agentData), idToConvert);
    }
}

void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output)
{
#line 284
    HK_ASSERT2(0x57213df1, input.m_contactMgr.val(), "No contact manager defined: You probably called processCollision on an Agent which is created without a valid hkpContactMgr (e.g. like hkpShapePhantom)");
    HK_MONITOR_TIMER_LIST("LtCvxLst", "StTim");
    void * retVal = HK_NULL;
#line 292
    HK_ASSERT(0xf031ed45, input.m_bodyB->getShape()->getType() == HK_SHAPE_CONVEX_LIST);
    hkVector4 timInfo;
    hkpConvexListShape const * list = static_cast<hkpConvexListShape const *>(input.m_bodyB->getShape());
    hkSweptTransformUtil::calcTimInfo(*input.m_bodyA->getMotionState(), *input.m_bodyB->getMotionState(), input.m_input->m_stepInfo.m_deltaTime, timInfo);
    hkpProcessCollisionOutputBackup backupOutput(output);

    if (isInGskMode(agentData))
    {
checkHull:
        hkpMapPointsToSubShapeContactMgr myMgr(input.m_contactMgr);
        hkpAgent3ProcessInput gskInput(input);
        gskInput.m_contactMgr = &myMgr;
        retVal = hkPredGskAgent3::process(gskInput, entry, getPredGskData(entry, agentData), separatingNormal, output);
        gskInput.m_contactMgr = myMgr.m_contactMgr;
        if (myMgr.m_invalidPoint)
        {
useChildren:
            backupOutput.rollbackOutput(*input.m_bodyA.val(), *input.m_bodyB.val(), output, input.m_contactMgr);
            switchToStreamMode(input, entry, agentData, output);
            retVal = HK_NULL;
            goto processChildren;
        }
        if (getPredGskData(entry, agentData)->m_manifold.m_numContactPoints &&
            !hkPredGskAgent3::getGskFlag(agentData, static_cast<hkpGskCache::GskFlagValues>(FLAG_PROCESS_FUNCTION_CALLED)))
        {
            float maxDepth = 2.0f * hkMath::min2(input.m_bodyA->getRootCollidable()->getAllowedPenetrationDepth(), input.m_bodyB->getRootCollidable()->getAllowedPenetrationDepth());
            if ((*separatingNormal)(3) < -maxDepth)
            {
                goto useChildren;
            }
        }
    }
    else
    {
processChildren:
        HK_MONITOR_TIMER("StStream");
        if (getConvexListaData(entry, agentData)->m_streamCounter-- >= 0x8000u)
        {
            getConvexListaData(entry, agentData)->m_streamCounter = 25;
            hkpGsk::GetClosesetPointInput query;
            hkTransform aTb;
            aTb.setMulInverseMul(input.m_bodyA->getTransform(), input.m_bodyB->getTransform());
            query.m_shapeA = static_cast<hkpConvexShape const *>(input.m_bodyA->getShape());
            query.m_shapeB = static_cast<hkpConvexShape const *>(input.m_bodyB->getShape());
            query.m_aTb = &aTb;
            query.m_transformA = &input.m_bodyA->getTransform();
            query.m_tolerance = input.m_input->getTolerance();
            hkVector4 point;
            if (hkpGsk::getClosestPoint(query, getPredGskData(entry, agentData)->m_cache, *separatingNormal, point))
            {
                switchToGskMode(input, entry, agentData, output);
                backupOutput.rollbackOutput(*input.m_bodyA, *input.m_bodyB, output, input.m_contactMgr);
                goto checkHull;
            }
        }

        (*separatingNormal)(3) = -0.5f * 3.40282e38f;
        {
            int numChildren = list->m_childShapes.getSize();
            hkLocalBuffer<hkpShapeKey> hits(numChildren + 1, HK_NULL);
            for (int i = 0; i < numChildren; ++i)
            {
                hits[i] = i;
            }
            hits[numChildren] = HK_INVALID_SHAPE_KEY;
            hkAgent1nMachine_Process(&getConvexListaData(entry, agentData)->m_track, input, list, hits.begin(), output);
        }
        retVal = hkAddByteOffset(getConvexListaData(entry, agentData), sizeof(hkConvexListAgent3Data));
    }

    hkPredGskAgent3::setGskFlagToTrue(agentData, static_cast<hkpGskCache::GskFlagValues>(FLAG_PROCESS_FUNCTION_CALLED));
    HK_MONITOR_TIMER("lt");
    retVal = reinterpret_cast<void *>((reinterpret_cast<unsigned long>(retVal) + 15) & ~15);
    return retVal;
}
}

/* ---------- private code */
