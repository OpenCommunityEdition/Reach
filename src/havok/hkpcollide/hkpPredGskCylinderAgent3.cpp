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
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpCylinderShapeClass.h"
#include "havok/hkpinternal/hkpGskAgentUtil.h"
#include "havok/hkpinternal/hkpGskManifoldUtil.h"

#include "havok\hkpcollide\hkpPredGskCylinderAgent3.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\PredGskCylinderAgent3\\hkpPredGskCylinderAgent3.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern "C" void hk4dGskCollideCalcToi(hkpAgent3ProcessInput const &, float, float, float, hkpGskCache &, hkVector4 &, hkpProcessCollisionOutput &);

/* ---------- globals */

/* ---------- public code */

void hkPredGskCylinderAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    funcs.m_createFunc = create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = hkPredGskAgent3::sepNormal;
    funcs.m_cleanupFunc = hkPredGskAgent3::cleanup;
    funcs.m_removePointFunc = hkPredGskAgent3::removePoint;
    funcs.m_commitPotentialFunc = hkPredGskAgent3::commitPotential;
    funcs.m_createZombieFunc = hkPredGskAgent3::createZombie;
    funcs.m_destroyFunc = hkPredGskAgent3::destroy;
    funcs.m_isPredictive = true;
    funcs.m_ignoreSymmetricVersion = true;
    dispatcher->registerAgent3(funcs, HK_SHAPE_CYLINDER, HK_SHAPE_CONVEX);
    funcs.m_reusePreviousEntry = true;
    dispatcher->registerAgent3(funcs, HK_SHAPE_CONVEX, HK_SHAPE_CYLINDER);
}

void * hkPredGskCylinderAgent3::create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data)
{
    void * end = hkPredGskAgent3::create(input, entry, data);
    hkPredGskAgent3::setGskFlagToFalse(data, hkpGskCache::FLAG_CYLINDER_MASK);
    if (input.m_bodyA->getShape()->getType() == HK_SHAPE_CYLINDER)
    {
        hkPredGskAgent3::setGskFlagToTrue(data, hkpGskCache::FLAG_CYLINDER_A);
        hkPredGskAgent3::setGskFlagToTrue(data, hkpGskCache::FLAG_USE_CAPSULE_A);
    }
    if (input.m_bodyB->getShape()->getType() == HK_SHAPE_CYLINDER)
    {
        hkPredGskAgent3::setGskFlagToTrue(data, hkpGskCache::FLAG_CYLINDER_B);
        hkPredGskAgent3::setGskFlagToTrue(data, hkpGskCache::FLAG_USE_CAPSULE_B);
    }
    return end;
}

void replaceCylindersWithCapsulesInCdBodies(hkPadSpu<hkpCdBody const *> ** bodies, hkPadSpu<int> * useCapsule, hkpCdBody * temporary, hkPadSpu<hkpCdBody const *> * originals)
{
    for (int i = 0; i < 2; ++i)
    {
        if (useCapsule[i])
        {
            hkpCylinderShape const * cylinder = static_cast<hkpCylinderShape const *>((*bodies[i])->getShape());
            hkpCapsuleShape * capsule = new hkpCapsuleShape(cylinder->getVertex(0), cylinder->getVertex(1), cylinder->getCylinderRadius() + cylinder->getRadius() + 0.002f);
            new (&temporary[i]) hkpCdBody(*bodies[i], (*bodies[i])->getMotionState());
            temporary[i].setShape(capsule, HK_INVALID_SHAPE_KEY);
            originals[i] = bodies[i]->val();
            *bodies[i] = &temporary[i];
        }
        else
        {
            originals[i] = HK_NULL;
        }
    }
}

void restoreOriginalShapesInCdBodies(hkPadSpu<hkpCdBody const *> ** bodies, hkPadSpu<hkpCdBody const *> * originals)
{
    for (int i = 0; i < 2; ++i)
    {
        if (originals[i])
        {
            (*bodies[i])->getShape()->removeReference();
            *bodies[i] = originals[i];
        }
    }
}

void resetGskManifold(hkpGskManifold * manifold, hkpAgentEntry * entry, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
    hkGskManifold_cleanup(*manifold, mgr, owner);
    entry->m_numContactPoints = manifold->m_numContactPoints;
#line 105
    HK_ASSERT2(0xad324443, unsigned(entry->m_numContactPoints) == 0, "Internal check");
}

void convertCylinderCacheToCapsuleCache(hkpGskCache & cache, hkPadSpu<int> * useCapsule)
{
    if (useCapsule[0])
    {
        cache.m_vertices[0] = (1 - ((cache.m_vertices[0] >> hkpCylinderShape::VERTEX_ID_ENCODING_IS_BASE_A_SHIFT) & 1)) << 4;
        if (static_cast<unsigned char>(cache.m_dimA) > 1)
        {
            cache.m_vertices[0] = 16;
            cache.m_vertices[1] = 0;
            if (static_cast<unsigned char>(cache.m_dimA) == 3)
            {
                cache.m_dimA = 2;
                cache.m_vertices[2] = cache.m_vertices[3];
            }
        }
    }
    if (useCapsule[1])
    {
        cache.m_vertices[static_cast<unsigned char>(cache.m_dimA)] = (1 - ((cache.m_vertices[static_cast<unsigned char>(cache.m_dimA)] >> hkpCylinderShape::VERTEX_ID_ENCODING_IS_BASE_A_SHIFT) & 1)) << 4;
        if (static_cast<unsigned char>(cache.m_dimB) > 1)
        {
            cache.m_vertices[static_cast<unsigned char>(cache.m_dimA)] = 16;
            cache.m_vertices[static_cast<unsigned char>(cache.m_dimA) + 1] = 0;
            if (static_cast<unsigned char>(cache.m_dimB) == 3)
            {
                cache.m_dimB = 2;
            }
        }
    }
}

float separatingDistanceUsingCapsuleRepresentations(hkpAgent3ProcessInput const & originalInput, hkpAgentEntry * entry, void * data)
{
    hkVector4 normal;
    hkpConvexShape const * shapeB;
    {
        hkpAgent3ProcessInput castInput(originalInput);
        hkPadSpu<hkpCdBody const *> * inputLocal[2] = { &castInput.m_bodyA, &castInput.m_bodyB };
        hkPadSpu<int> useCapsules[2] = { hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CYLINDER_A), hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CYLINDER_B) };
        hkPadSpu<hkpCdBody const *> savedBodyPtrs[2] = { HK_NULL, HK_NULL };
        hkpCdBody tempBodies[2];
        replaceCylindersWithCapsulesInCdBodies(inputLocal, useCapsules, tempBodies, savedBodyPtrs);

        hkpConvexShape const * shapeA = static_cast<hkpConvexShape const *>(castInput.m_bodyA->getShape());
        shapeB = static_cast<hkpConvexShape const *>(castInput.m_bodyB->getShape());
        hkpGskCache sourceCache;
        sourceCache.init(shapeA, shapeB, originalInput.m_aTb);
        hkPredGskAgent3::sepNormal(castInput, entry, &sourceCache, normal);
        restoreOriginalShapesInCdBodies(inputLocal, savedBodyPtrs);
    }
    return normal(3);
}

int hkpGskManifold::getTotalSizeInBytes() const
{
    return 4 + m_numContactPoints * sizeof(ContactPoint) + (m_numVertsA + m_numVertsB) * sizeof(unsigned short);
}

unsigned short const * hkpGskManifold::getVertexIds() const
{
    return reinterpret_cast<unsigned short const *>(m_contactPoints + m_numContactPoints);
}

extern "C" void hkGskManifold_init(hkpGskManifold const & manifold, hkVector4 const & normal, hkpCdBody const & a, hkpCdBody const & b, float tolerance, hkpGskManifoldWork & work)
{
    work.m_tolerance = tolerance;
    hkpConvexShape const * convexShapeA = static_cast<hkpConvexShape const *>(a.getShape());
    hkpConvexShape const * convexShapeB = static_cast<hkpConvexShape const *>(b.getShape());
    work.m_radiusA = convexShapeA->getRadius();
    work.m_radiusB = convexShapeB->getRadius();
    float radiusSum = work.m_tolerance + work.m_radiusA + work.m_radiusB;
    work.m_maxDistanceSquared = radiusSum * radiusSum;
    work.m_separatingNormal = normal;
    if (!manifold.m_numContactPoints)
    {
        return;
    }

    {
        unsigned short const * vertexIds = manifold.getVertexIds();
        convexShapeA->convertVertexIdsToVertices(vertexIds, manifold.m_numVertsA, work.m_vertices);
        hkVector4Util::transformPoints(a.getTransform(), work.m_vertices, manifold.m_numVertsA, work.m_vertices);
        int numVertsA = manifold.m_numVertsA;
        hkpCdVertex * vertsB = work.m_vertices + numVertsA;
        convexShapeB->convertVertexIdsToVertices(vertexIds + numVertsA, manifold.m_numVertsB, vertsB);
        hkVector4Util::transformPoints(b.getTransform(), vertsB, manifold.m_numVertsB, vertsB);
    }
}

void * hkPredGskCylinderAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * data, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER("TtPredGskf3");
    float distAtT1 = input.m_distAtT1;
    hkpGskCache * sourceCache = static_cast<hkpGskCache *>(data);
    hkpGskManifold * manifoldStart = reinterpret_cast<hkpGskManifold *>(sourceCache + 1);
    hkpGskManifold * gskManifold = manifoldStart;
    hkPadSpu<hkpCdBody const *> * bodyPtrs[2] = { const_cast<hkPadSpu<hkpCdBody const *> *>(&input.m_bodyA), const_cast<hkPadSpu<hkpCdBody const *> *>(&input.m_bodyB) };
    hkPadSpu<int> isCylinder[2] = { hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CYLINDER_A), hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CYLINDER_B) };
    hkPadSpu<int> useCapsules[2] = { hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_USE_CAPSULE_A), hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_USE_CAPSULE_B) };
    hkPadSpu<hkpCdBody const *> originalBodies[2] = { HK_NULL, HK_NULL };
    hkpCdBody tempBodies[2];
    hkVector4 cylinderNormal;
    hkPredGskAgent3::sepNormal(input, entry, data, cylinderNormal);

    for (int i = 0; i < 2; ++i)
    {
        if (isCylinder[i])
        {
            hkpCylinderShape const * cylinder = static_cast<hkpCylinderShape const *>((*bodyPtrs[i])->getShape());
            hkVector4 axis;
            axis.setSub4(cylinder->getVertex(1), cylinder->getVertex(0));
            axis.normalize3();
            axis.setRotatedDir((*bodyPtrs[i])->getTransform().getRotation(), axis);
            float alignment = hkMath::fabs(axis.dot3(cylinderNormal));
            if (useCapsules[i])
            {
                if (alignment > 0.1f && separatingDistanceUsingCapsuleRepresentations(input, entry, data) < 0.0f)
                {
                    useCapsules[i] = 0;
                    hkPredGskAgent3::setGskFlagToFalse(data, hkpGskCache::GskFlagValues(hkpGskCache::FLAG_USE_CAPSULE_A << i));
                    resetGskManifold(gskManifold, entry, input.m_contactMgr, *output.m_constraintOwner.val());
                }
            }
            else if (alignment < 0.05f || separatingDistanceUsingCapsuleRepresentations(input, entry, data) > 0.01f)
            {
                useCapsules[i] = 1;
                hkPredGskAgent3::setGskFlagToTrue(data, hkpGskCache::GskFlagValues(hkpGskCache::FLAG_USE_CAPSULE_A << i));
                resetGskManifold(gskManifold, entry, input.m_contactMgr, *output.m_constraintOwner.val());
            }
        }
    }

    hkpCollisionQualityInfo const * qualityData = input.m_input->m_collisionQualityInfo;
    if (qualityData->m_useContinuousPhysics.val())
    {
        float allowedPenetrationDepthA = input.m_bodyA->getRootCollidable()->m_allowedPenetrationDepth;
        float allowedPenetrationDepthB = input.m_bodyB->getRootCollidable()->m_allowedPenetrationDepth;
        float allowedPenetrationDepth = hkMath::min2(allowedPenetrationDepthA, allowedPenetrationDepthB);
        float minSeparation;
        {
#line 311
            HK_ASSERT2(0xad56dbbe, allowedPenetrationDepth > 0.0f, "hkpCollidable::m_allowedPenetrationDepth must always be set to a positive non-zero value.");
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
    if (distAtT1 > qualityData->m_manifoldTimDistance && !hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_DISABLE_CONTACT_TIM) && cylinderNormal(3) < input.m_input->m_tolerance)
    {
        (*separatingNormal)(3) = distAtT1;
        if (gskManifold->m_numContactPoints)
        {
            replaceCylindersWithCapsulesInCdBodies(bodyPtrs, useCapsules, tempBodies, originalBodies);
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
        if (cylinderNormal(3) < input.m_input->m_tolerance)
        {
            replaceCylindersWithCapsulesInCdBodies(bodyPtrs, useCapsules, tempBodies, originalBodies);
            hkpGskCache * activeCache = sourceCache;
            hkpGskCache capsuleCache;
            if (useCapsules[0] || useCapsules[1])
            {
                activeCache = &capsuleCache;
                capsuleCache = *sourceCache;
                convertCylinderCacheToCapsuleCache(capsuleCache, useCapsules);
            }
            hkGskAgentUtil_processCollisionNoTim(input, entry, data, *activeCache, *gskManifold, *separatingNormal, output);
        }
        else if (gskManifold->m_numContactPoints)
        {
            hkGskManifold_cleanup(*gskManifold, input.m_contactMgr, *output.m_constraintOwner.val());
        }
        *separatingNormal = cylinderNormal;
    }
    restoreOriginalShapesInCdBodies(bodyPtrs, originalBodies);
    entry->m_numContactPoints = gskManifold->m_numContactPoints;
    HK_MONITOR_TIMER("Et");
    return hkAddByteOffset(data, (gskManifold->getTotalSizeInBytes() + sizeof(hkpGskCache) + 15) & ~15);
}

/* ---------- private code */

/* ---------- reverse engineering */

// void hkPredGskCylinderAgent3::registerAgent3(class hkpCollisionDispatcher *);
// void * hkPredGskCylinderAgent3::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *);
// void * hkPredGskCylinderAgent3::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &);
// void replaceCylindersWithCapsulesInCdBodies(class hkPadSpu<class hkpCdBody const *> **, class hkPadSpu<int> *, class hkpCdBody *, class hkPadSpu<class hkpCdBody const *> *);
// void restoreOriginalShapesInCdBodies(class hkPadSpu<class hkpCdBody const *> **, class hkPadSpu<class hkpCdBody const *> *);
// void resetGskManifold(struct hkpGskManifold *, struct hkpAgentEntry *, class hkpContactMgr *, class hkpConstraintOwner &);
// void convertCylinderCacheToCapsuleCache(class hkpGskCache &, class hkPadSpu<int> *);
// float separatingDistanceUsingCapsuleRepresentations(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *);
// public: int hkpGskManifold::getTotalSizeInBytes(void) const;
// hkGskManifold_init;
// public: unsigned short const * hkpGskManifold::getVertexIds(void) const;
// public: hkpGskManifoldWork::hkpGskManifoldWork(void);
// public: struct hkpProcessCollisionOutput::PotentialInfo * hkPadSpu<struct hkpProcessCollisionOutput::PotentialInfo *>::operator->(void) const;

//void hkPredGskCylinderAgent3::registerAgent3(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent3@hkPredGskCylinderAgent3@@YAXPAVhkpCollisionDispatcher@@@Z");
//};

//void * hkPredGskCylinderAgent3::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *)
//{
//    mangled_ppc("?create@hkPredGskCylinderAgent3@@YAPAXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAX@Z");
//};

//void * hkPredGskCylinderAgent3::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?process@hkPredGskCylinderAgent3@@YAPAXABUhkpAgent3ProcessInput@@PAUhkpAgentEntry@@PAXPAVhkVector4@@AAUhkpProcessCollisionOutput@@@Z");
//};

//void replaceCylindersWithCapsulesInCdBodies(class hkPadSpu<class hkpCdBody const *> **, class hkPadSpu<int> *, class hkpCdBody *, class hkPadSpu<class hkpCdBody const *> *)
//{
//    mangled_ppc("?replaceCylindersWithCapsulesInCdBodies@@YAXPAPAV?$hkPadSpu@PBVhkpCdBody@@@@PAV?$hkPadSpu@H@@PAVhkpCdBody@@PAV1@@Z");
//};

//void restoreOriginalShapesInCdBodies(class hkPadSpu<class hkpCdBody const *> **, class hkPadSpu<class hkpCdBody const *> *)
//{
//    mangled_ppc("?restoreOriginalShapesInCdBodies@@YAXPAPAV?$hkPadSpu@PBVhkpCdBody@@@@PAV1@@Z");
//};

//void resetGskManifold(struct hkpGskManifold *, struct hkpAgentEntry *, class hkpContactMgr *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?resetGskManifold@@YAXPAUhkpGskManifold@@PAUhkpAgentEntry@@PAVhkpContactMgr@@AAVhkpConstraintOwner@@@Z");
//};

//void convertCylinderCacheToCapsuleCache(class hkpGskCache &, class hkPadSpu<int> *)
//{
//    mangled_ppc("?convertCylinderCacheToCapsuleCache@@YAXAAVhkpGskCache@@PAV?$hkPadSpu@H@@@Z");
//};

//float separatingDistanceUsingCapsuleRepresentations(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *)
//{
//    mangled_ppc("?separatingDistanceUsingCapsuleRepresentations@@YAMABUhkpAgent3ProcessInput@@PAUhkpAgentEntry@@PAX@Z");
//};

//public: int hkpGskManifold::getTotalSizeInBytes(void) const
//{
//    mangled_ppc("?getTotalSizeInBytes@hkpGskManifold@@QBAHXZ");
//};

//hkGskManifold_init
//{
//    mangled_ppc("hkGskManifold_init");
//};

//public: unsigned short const * hkpGskManifold::getVertexIds(void) const
//{
//    mangled_ppc("?getVertexIds@hkpGskManifold@@QBAPBGXZ");
//};

//public: hkpGskManifoldWork::hkpGskManifoldWork(void)
//{
//    mangled_ppc("??0hkpGskManifoldWork@@QAA@XZ");
//};

//public: struct hkpProcessCollisionOutput::PotentialInfo * hkPadSpu<struct hkpProcessCollisionOutput::PotentialInfo *>::operator->(void) const
//{
//    mangled_ppc("??C?$hkPadSpu@PAUPotentialInfo@hkpProcessCollisionOutput@@@@QBAPAUPotentialInfo@hkpProcessCollisionOutput@@XZ");
//};

