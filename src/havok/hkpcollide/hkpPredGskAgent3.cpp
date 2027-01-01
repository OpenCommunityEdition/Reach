/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkpinternal/hkpGsk.h"
#include "havok/hkpinternal/hkpGskAgentUtil.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"

#include "havok\hkpcollide\hkpPredGskAgent3.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\PredGskAgent3\\hkpPredGskAgent3.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern "C" void hk4dGskCollideCalcToi(hkpAgent3ProcessInput const &, float, float, float, hkpGskCache &, hkVector4 &, hkpProcessCollisionOutput &);

/* ---------- globals */

/* ---------- public code */

namespace hkPredGskAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}

// Retail determinism checks only spill their arguments and return on Xbox 360.
template<typename T>
void hkCheckDeterminismUtil::checkMt(int id, T const & value)
{
}

template<typename T>
void hkCheckDeterminismUtil::checkMtCrc(int id, T const * data, int count)
{
}

void hkpGsk::checkForChangesAndUpdateCache(hkpGskCache & sourceCache) const
{
    if (!m_featureChange)
    {
        return;
    }
    exitAndExportCacheImpl(sourceCache);
}

namespace hkPredGskAgent3
{
void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    funcs.m_createFunc = create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = sepNormal;
    funcs.m_cleanupFunc = cleanup;
    funcs.m_removePointFunc = removePoint;
    funcs.m_commitPotentialFunc = commitPotential;
    funcs.m_createZombieFunc = createZombie;
    funcs.m_destroyFunc = destroy;
    funcs.m_isPredictive = true;
}

void registerAgent3(hkpCollisionDispatcher * dispatcher, hkpShapeType typeA, hkpShapeType typeB)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, typeA, typeB);
}

void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data)
{
    hkpGskCache * sourceCache = static_cast<hkpGskCache *>(data);
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(input.m_bodyA->getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(input.m_bodyB->getShape());
    if (shapeB->getType() == HK_SHAPE_TRIANGLE)
    {
        sourceCache->initTriangle(shapeA, static_cast<hkpTriangleShape const *>(shapeB), input.m_aTb);
    }
    else
    {
        sourceCache->init(shapeA, shapeB, input.m_aTb);
    }
    entry->m_numContactPoints = 0;
    setGskFlagToFalse(data, hkpGskCache::FLAG_DISABLE_CONTACT_TIM);
    hkpGskManifold * manifoldStart = reinterpret_cast<hkpGskManifold *>(sourceCache + 1);
    manifoldStart->init();
    {
        int size = manifoldStart->getTotalSizeInBytes() + sizeof(hkpGskCache);
        return hkAddByteOffset(data, (size + 15) & ~15);
    }
}

void sepNormal(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data, hkVector4 & normal)
{
    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
    hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(input.m_bodyA->getShape());
    hkpConvexShape const * shapeB = static_cast<hkpConvexShape const *>(input.m_bodyB->getShape());
    hkpGsk gsk;
    gsk.init(shapeA, shapeB, *cache);
    hkVector4 separatingNormal;
    gsk.getClosestFeature(shapeA, shapeB, input.m_aTb, separatingNormal);
    gsk.checkForChangesAndUpdateCache(*cache);
    normal._setRotatedDir(input.m_bodyA->getTransform().getRotation(), separatingNormal);
    normal(3) = separatingNormal(3) - (shapeA->getRadius() + shapeB->getRadius());
}

void removePoint(hkpAgentEntry * entry, void * data, unsigned short id)
{
    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
    for (int i = 0; i < manifold->m_numContactPoints; ++i)
    {
        if (manifold->m_contactPoints[i].m_id == id)
        {
            hkGskManifold_removePoint(*manifold, i);
            return;
        }
    }
}

void commitPotential(hkpAgentEntry * entry, void * data, unsigned short id)
{
    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
    for (int i = 0; i < manifold->m_numContactPoints; ++i)
    {
        if (manifold->m_contactPoints[i].m_id == 0xffff)
        {
            manifold->m_contactPoints[i].m_id = id;
            return;
        }
    }
#line 136
    HK_ASSERT2(0xf0de2ead, 0, "Cannot find contact point in agent, maybe the memory is corrupt");
}

void createZombie(hkpAgentEntry * entry, void * data, unsigned short id)
{
    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
    for (int i = 0; i < manifold->m_numContactPoints; ++i)
    {
        hkpGskManifold::ContactPoint & point = manifold->m_contactPoints[i];
        if (point.m_id == id)
        {
            point.m_dimA = 0;
            point.m_dimB = 0;
            return;
        }
    }
}

void * cleanup(hkpAgentEntry * entry, void * data, hkpContactMgr * manager, hkpConstraintOwner & owner)
{
    hkpGskCache * cache = static_cast<hkpGskCache *>(data);
    hkpGskManifold * manifold = reinterpret_cast<hkpGskManifold *>(cache + 1);
    hkGskManifold_cleanup(*manifold, manager, owner);
    int manifoldSize = manifold->getTotalSizeInBytes();
    entry->m_numContactPoints = 0;
    return hkAddByteOffset(data, (manifoldSize + sizeof(hkpGskCache) + 15) & ~15);
}

void destroy(hkpAgentEntry * entry, void * data, hkpContactMgr * manager, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher)
{
    cleanup(entry, data, manager, owner);
}

void * process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * data, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output)
{
    float distAtT1;
    hkpGskManifold * manifoldStart;
    hkpGskManifold * gskManifold;
    hkTimeFunctionHelper functionTimer;
    {
        HK_MONITOR_TIMER("TtPredGskf3");
        distAtT1 = input.m_distAtT1;
        hkpGskCache * sourceCache = static_cast<hkpGskCache *>(data);
        manifoldStart = reinterpret_cast<hkpGskManifold *>(sourceCache + 1);
        gskManifold = manifoldStart;

        hkCheckDeterminismUtil::checkMt(0xf00001c0, 0xadadadad);
        hkCheckDeterminismUtil::checkMt(0xf00001c0, gskManifold->m_numContactPoints);
        hkCheckDeterminismUtil::checkMtCrc(0xf00001c1, &input.m_bodyA->getTransform(), 1);
        hkCheckDeterminismUtil::checkMtCrc(0xf00001c2, &input.m_bodyB->getTransform(), 1);
        hkCheckDeterminismUtil::checkMtCrc(0xf00001c3, &input.m_linearTimInfo, 1);
        hkCheckDeterminismUtil::checkMt(0xf00001c4, input.m_input->m_collisionQualityInfo->m_minSeparation);

        hkpCollisionQualityInfo const * qualityData = input.m_input->m_collisionQualityInfo;
        hkCheckDeterminismUtil::checkMt(0xf00001c5, qualityData->m_useContinuousPhysics.val());
        if (qualityData->m_useContinuousPhysics.val())
        {
            float allowedPenetrationDepthA = input.m_bodyA->getRootCollidable()->m_allowedPenetrationDepth;
            float allowedPenetrationDepthB = input.m_bodyB->getRootCollidable()->m_allowedPenetrationDepth;
            float allowedPenetrationDepth = hkMath::min2(allowedPenetrationDepthA, allowedPenetrationDepthB);
            float minSeparation;
            {
#line 254
                HK_ASSERT2(0xad56dbbf, allowedPenetrationDepth > 0.0f, "hkpCollidable::m_allowedPenetrationDepth must always be set to a positive non-zero value.");
                float startSeparation = (*separatingNormal)(3);
                minSeparation = hkMath::min2(qualityData->m_minSeparation * allowedPenetrationDepth, startSeparation + qualityData->m_minExtraSeparation * allowedPenetrationDepth);
                if (distAtT1 >= minSeparation)
                {
                    goto checkManifold;
                }
                float toiDistance = hkMath::min2(qualityData->m_toiSeparation * allowedPenetrationDepth, startSeparation + qualityData->m_toiExtraSeparation * allowedPenetrationDepth);
                hk4dGskCollideCalcToi(input, allowedPenetrationDepth, minSeparation, toiDistance, *sourceCache, *separatingNormal, output);
                goto processContacts;
            }
        }

checkManifold:
        if (distAtT1 > qualityData->m_manifoldTimDistance && !hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_DISABLE_CONTACT_TIM))
        {
            (*separatingNormal)(3) = distAtT1;
            if (gskManifold->m_numContactPoints)
            {
                hkpGskManifoldWork work;
                hkGskManifold_init(*gskManifold, *separatingNormal, *input.m_bodyA, *input.m_bodyB, input.m_input->getTolerance(), work);
                hkGskManifold_verifyAndGetPoints(*gskManifold, work, 0, output, input.m_contactMgr);
                if (gskManifold->m_numContactPoints && output.m_potentialContacts)
                {
                    *output.m_potentialContacts->m_firstFreeRepresentativeContact++ = output.m_firstFreeContactPoint - gskManifold->m_numContactPoints;
                }
            }
        }
        else
        {
processContacts:
            hkGskAgentUtil_processCollisionNoTim(input, entry, sourceCache, *sourceCache, *gskManifold, *separatingNormal, output);
        }
        entry->m_numContactPoints = gskManifold->m_numContactPoints;
        hkCheckDeterminismUtil::checkMt(0xf00001c6, gskManifold->m_numContactPoints);
        hkCheckDeterminismUtil::checkMtCrc(0xf00002e6, sourceCache, 1);
    }
    return hkAddByteOffset(data, (gskManifold->getTotalSizeInBytes() + sizeof(hkpGskCache) + 15) & ~15);
}
}

/* ---------- reverse engineering */

// void hkPredGskAgent3::initAgentFunc(struct hkpCollisionDispatcher::Agent3Funcs &);
// void hkPredGskAgent3::registerAgent3(class hkpCollisionDispatcher *, enum hkpShapeType, enum hkpShapeType);
// void * hkPredGskAgent3::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *);
// void hkPredGskAgent3::sepNormal(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *, class hkVector4&);
// void hkPredGskAgent3::removePoint(struct hkpAgentEntry *, void *, unsigned short);
// void hkPredGskAgent3::commitPotential(struct hkpAgentEntry *, void *, unsigned short);
// void hkPredGskAgent3::createZombie(struct hkpAgentEntry *, void *, unsigned short);
// void * hkPredGskAgent3::cleanup(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &);
// void hkPredGskAgent3::destroy(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &, class hkpCollisionDispatcher *);
// void * hkPredGskAgent3::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &);
// public: void hkpGsk::checkForChangesAndUpdateCache(class hkpGskCache &) const;
// public: static void hkCheckDeterminismUtil::checkMt<unsigned int>(int, unsigned int const &);
// public: static void hkCheckDeterminismUtil::checkMt<unsigned char>(int, unsigned char const &);
// public: static void hkCheckDeterminismUtil::checkMtCrc<class hkTransform>(int, class hkTransform const *, int);
// public: static void hkCheckDeterminismUtil::checkMtCrc<class hkVector4>(int, class hkVector4const *, int);
// public: static void hkCheckDeterminismUtil::checkMt<float>(int, float const &);
// public: static void hkCheckDeterminismUtil::checkMt<int>(int, int const &);
// public: static void hkCheckDeterminismUtil::checkMtCrc<class hkpGskCache>(int, class hkpGskCache const *, int);

//void hkPredGskAgent3::initAgentFunc(struct hkpCollisionDispatcher::Agent3Funcs &)
//{
//    mangled_ppc("?initAgentFunc@hkPredGskAgent3@@YAXAAUAgent3Funcs@hkpCollisionDispatcher@@@Z");
//};

//void hkPredGskAgent3::registerAgent3(class hkpCollisionDispatcher *, enum hkpShapeType, enum hkpShapeType)
//{
//    mangled_ppc("?registerAgent3@hkPredGskAgent3@@YAXPAVhkpCollisionDispatcher@@W4hkpShapeType@@1@Z");
//};

//void * hkPredGskAgent3::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *)
//{
//    mangled_ppc("?create@hkPredGskAgent3@@YAPAXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAX@Z");
//};

//void hkPredGskAgent3::sepNormal(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *, class hkVector4&)
//{
//    mangled_ppc("?sepNormal@hkPredGskAgent3@@YAXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAXAAVhkVector4@@@Z");
//};

//void hkPredGskAgent3::removePoint(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?removePoint@hkPredGskAgent3@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void hkPredGskAgent3::commitPotential(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?commitPotential@hkPredGskAgent3@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void hkPredGskAgent3::createZombie(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?createZombie@hkPredGskAgent3@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void * hkPredGskAgent3::cleanup(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?cleanup@hkPredGskAgent3@@YAPAXPAUhkpAgentEntry@@PAXPAVhkpContactMgr@@AAVhkpConstraintOwner@@@Z");
//};

//void hkPredGskAgent3::destroy(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &, class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?destroy@hkPredGskAgent3@@YAXPAUhkpAgentEntry@@PAXPAVhkpContactMgr@@AAVhkpConstraintOwner@@PAVhkpCollisionDispatcher@@@Z");
//};

//void * hkPredGskAgent3::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?process@hkPredGskAgent3@@YAPAXABUhkpAgent3ProcessInput@@PAUhkpAgentEntry@@PAXPAVhkVector4@@AAUhkpProcessCollisionOutput@@@Z");
//};

//public: void hkpGsk::checkForChangesAndUpdateCache(class hkpGskCache &) const
//{
//    mangled_ppc("?checkForChangesAndUpdateCache@hkpGsk@@QBAXAAVhkpGskCache@@@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMt<unsigned int>(int, unsigned int const &)
//{
//    mangled_ppc("??$checkMt@I@hkCheckDeterminismUtil@@SAXHABI@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMt<unsigned char>(int, unsigned char const &)
//{
//    mangled_ppc("??$checkMt@E@hkCheckDeterminismUtil@@SAXHABE@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMtCrc<class hkTransform>(int, class hkTransform const *, int)
//{
//    mangled_ppc("??$checkMtCrc@VhkTransform@@@hkCheckDeterminismUtil@@SAXHPBVhkTransform@@H@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMtCrc<class hkVector4>(int, class hkVector4const *, int)
//{
//    mangled_ppc("??$checkMtCrc@VhkVector4@@@hkCheckDeterminismUtil@@SAXHPBVhkVector4@@H@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMt<float>(int, float const &)
//{
//    mangled_ppc("??$checkMt@M@hkCheckDeterminismUtil@@SAXHABM@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMt<int>(int, int const &)
//{
//    mangled_ppc("??$checkMt@H@hkCheckDeterminismUtil@@SAXHABH@Z");
//};

//public: static void hkCheckDeterminismUtil::checkMtCrc<class hkpGskCache>(int, class hkpGskCache const *, int)
//{
//    mangled_ppc("??$checkMtCrc@VhkpGskCache@@@hkCheckDeterminismUtil@@SAXHPBVhkpGskCache@@H@Z");
//};

