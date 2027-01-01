#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintPivotsUtil.h"

#include "havok/hkpcollide/hkpCollisionDispatcher.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpBallAndSocketConstraintData.h"
#include "havok/hkpdynamics/hkpHingeConstraintData.h"
#include "havok/hkpdynamics/hkpLimitedHingeConstraintData.h"
#include "havok/hkpdynamics/hkpPrismaticConstraintData.h"
#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkpdynamics/hkpStiffSpringConstraintData.h"
#include "havok/hkpdynamics/hkpWheelConstraintData.h"
#include "havok/hkpdynamics/hkpPointToPlaneConstraintData.h"
#include "havok/hkpdynamics/hkpPulleyConstraintData.h"
#include "havok/hkpdynamics/hkpBreakableConstraintData.h"
#include "havok/hkpdynamics/hkpMalleableConstraintData.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpNullCollisionFilter.h"

#define __FILE_HAVOK__ ".\\Constraint\\Util\\hkpConstraintPivotsUtil.cpp"

hkBool hkpConstraintPivotsUtil::constraintSupportsPivotGetSet(hkpConstraintData const * data)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return true;
    default:
        return false;
    }
}

hkVector4 const & hkpConstraintPivotsUtil::getPivotA(hkpConstraintData const * data)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        return static_cast<hkpBallAndSocketConstraintData const *>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<hkpHingeConstraintData const *>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        return static_cast<hkpLimitedHingeConstraintData const *>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<hkpPrismaticConstraintData const *>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<hkpRagdollConstraintData const *>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
        return static_cast<hkpStiffSpringConstraintData const *>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<hkpWheelConstraintData const *>(data)->m_atoms.m_suspensionBase.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
        return static_cast<hkpPointToPlaneConstraintData const *>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<hkpPulleyConstraintData const *>(data)->m_atoms.m_translations.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        return getPivotA(static_cast<hkpBreakableConstraintData const *>(data)->m_constraintData);
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotA(static_cast<hkpMalleableConstraintData const *>(data)->getWrappedConstraintData());
    default:
#line 91
        HK_WARN(0xad873344, "This constraint doesn't support getPivot() functionality.");
        return hkVector4::getZero();
    }
}

hkVector4 const & hkpConstraintPivotsUtil::getPivotB(hkpConstraintData const * data)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        return static_cast<hkpBallAndSocketConstraintData const *>(data)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<hkpHingeConstraintData const *>(data)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        return static_cast<hkpLimitedHingeConstraintData const *>(data)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<hkpPrismaticConstraintData const *>(data)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<hkpRagdollConstraintData const *>(data)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
        return static_cast<hkpStiffSpringConstraintData const *>(data)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<hkpWheelConstraintData const *>(data)->m_atoms.m_suspensionBase.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
        return static_cast<hkpPointToPlaneConstraintData const *>(data)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<hkpPulleyConstraintData const *>(data)->m_atoms.m_translations.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        return getPivotB(static_cast<hkpBreakableConstraintData const *>(data)->m_constraintData);
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotB(static_cast<hkpMalleableConstraintData const *>(data)->getWrappedConstraintData());
    default:
#line 134
        HK_WARN(0xad873344, "This constraint doesn't support getPivot() functionality.");
        return hkVector4::getZero();
    }
}

void hkpConstraintPivotsUtil::setPivot(hkpConstraintData * data, hkVector4 const & pivot, int index)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    {
        hkpHingeConstraintData * constraint = static_cast<hkpHingeConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
    {
        hkpLimitedHingeConstraintData * constraint = static_cast<hkpLimitedHingeConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        hkpPrismaticConstraintData * constraint = static_cast<hkpPrismaticConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        hkpRagdollConstraintData * constraint = static_cast<hkpRagdollConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
    {
        hkpWheelConstraintData * constraint = static_cast<hkpWheelConstraintData *>(data);
        (&constraint->m_atoms.m_suspensionBase.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
    {
        hkpPointToPlaneConstraintData * constraint = static_cast<hkpPointToPlaneConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
    {
        hkpPulleyConstraintData * constraint = static_cast<hkpPulleyConstraintData *>(data);
        (&constraint->m_atoms.m_translations.m_translationA)[index] = pivot;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
    {
        hkpBallAndSocketConstraintData * constraint = static_cast<hkpBallAndSocketConstraintData *>(data);
        (&constraint->m_atoms.m_pivots.m_translationA)[index] = pivot;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
    {
        hkpStiffSpringConstraintData * constraint = static_cast<hkpStiffSpringConstraintData *>(data);
        (&constraint->m_atoms.m_pivots.m_translationA)[index] = pivot;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        setPivot(static_cast<hkpBreakableConstraintData *>(data)->m_constraintData, pivot, index);
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        setPivot(static_cast<hkpMalleableConstraintData *>(data)->getWrappedConstraintData(), pivot, index);
        break;
    default:
#line 178
        HK_WARN(0xad873344, "This constraint doesn't support setPivot() functionality.");
    }
}

void hkpConstraintPivotsUtil::setPivotTransform(hkpConstraintData * data, hkTransform const & transform, int index)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    {
        hkpHingeConstraintData * constraint = static_cast<hkpHingeConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
    {
        hkpLimitedHingeConstraintData * constraint = static_cast<hkpLimitedHingeConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        hkpPrismaticConstraintData * constraint = static_cast<hkpPrismaticConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        hkpRagdollConstraintData * constraint = static_cast<hkpRagdollConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
    {
        hkpPointToPlaneConstraintData * constraint = static_cast<hkpPointToPlaneConstraintData *>(data);
        (&constraint->m_atoms.m_transforms.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
    {
        hkpWheelConstraintData * constraint = static_cast<hkpWheelConstraintData *>(data);
        (&constraint->m_atoms.m_suspensionBase.m_transformA)[index] = transform;
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
    {
        hkpBallAndSocketConstraintData * constraint = static_cast<hkpBallAndSocketConstraintData *>(data);
        (&constraint->m_atoms.m_pivots.m_translationA)[index] = transform.getTranslation();
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
    {
        hkpStiffSpringConstraintData * constraint = static_cast<hkpStiffSpringConstraintData *>(data);
        (&constraint->m_atoms.m_pivots.m_translationA)[index] = transform.getTranslation();
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
    {
        hkpPulleyConstraintData * constraint = static_cast<hkpPulleyConstraintData *>(data);
        (&constraint->m_atoms.m_translations.m_translationA)[index] = transform.getTranslation();
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        setPivotTransform(static_cast<hkpBreakableConstraintData *>(data)->m_constraintData, transform, index);
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        setPivotTransform(static_cast<hkpMalleableConstraintData *>(data)->getWrappedConstraintData(), transform, index);
        break;
    default:
#line 224
        HK_WARN(0xad873344, "This constraint doesn't support setPivot() functionality.");
    }
}

void hkpConstraintPivotsUtil::getPivotTransform(hkpConstraintData const * data, int index, hkTransform & transform)
{
    transform.setIdentity();
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    {
        hkpHingeConstraintData const * constraint = static_cast<hkpHingeConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_transforms.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
    {
        hkpLimitedHingeConstraintData const * constraint = static_cast<hkpLimitedHingeConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_transforms.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        hkpPrismaticConstraintData const * constraint = static_cast<hkpPrismaticConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_transforms.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        hkpRagdollConstraintData const * constraint = static_cast<hkpRagdollConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_transforms.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
    {
        hkpPointToPlaneConstraintData const * constraint = static_cast<hkpPointToPlaneConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_transforms.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
    {
        hkpWheelConstraintData const * constraint = static_cast<hkpWheelConstraintData const *>(data);
        transform = (&constraint->m_atoms.m_suspensionBase.m_transformA)[index];
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
    {
        hkpBallAndSocketConstraintData const * constraint = static_cast<hkpBallAndSocketConstraintData const *>(data);
        transform.setTranslation((&constraint->m_atoms.m_pivots.m_translationA)[index]);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
    {
        hkpStiffSpringConstraintData const * constraint = static_cast<hkpStiffSpringConstraintData const *>(data);
        transform.setTranslation((&constraint->m_atoms.m_pivots.m_translationA)[index]);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
    {
        hkpPulleyConstraintData const * constraint = static_cast<hkpPulleyConstraintData const *>(data);
        transform.setTranslation((&constraint->m_atoms.m_translations.m_translationA)[index]);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        getPivotTransform(static_cast<hkpBreakableConstraintData const *>(data)->m_constraintData, index, transform);
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        getPivotTransform(static_cast<hkpMalleableConstraintData const *>(data)->getWrappedConstraintData(), index, transform);
        break;
    default:
#line 268
        HK_WARN(0xad873344, "This constraint doesn't support setPivot() functionality.");
    }
}

unsigned int hkpConstraintPivotsUtil::findClosestShapeKey(hkpWorld const * world, hkpShape const * shape, hkVector4 const & pivot)
{
    hkpSphereShape sphere(0.01f);
    hkTransform transform;
    transform.setTranslation(pivot);
    transform.getRotation().setIdentity();

    hkpCdBody cdBodyA(&sphere, &transform);
    hkpCdBody cdBodyB(shape, &hkTransform::getIdentity());
    hkpClosestCdPointCollector collector;
    hkpCollisionDispatcher * dispatcher = world->getCollisionDispatcher();
    hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = dispatcher->getGetClosestPointsFunc(sphere.getType(), shape->getType());
    hkpCollisionInput input = *world->getCollisionInput();
    input.m_tolerance = 3.40282e38f * 0.5f;
    hkpNullCollisionFilter filter;
    input.m_filter = &filter;
    getClosestPointsFunc(cdBodyA, cdBodyB, input, collector);
    if (collector.hasHit())
    {
        return collector.getHit().m_shapeKeyB;
    }
    else
    {
        return 0;
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static class hkBool hkpConstraintPivotsUtil::constraintSupportsPivotGetSet(class hkpConstraintData const *);
// public: static class hkVector4const & hkpConstraintPivotsUtil::getPivotA(class hkpConstraintData const *);
// public: static class hkVector4const & hkpConstraintPivotsUtil::getPivotB(class hkpConstraintData const *);
// public: static void hkpConstraintPivotsUtil::setPivot(class hkpConstraintData *, class hkVector4const &, int);
// public: static void hkpConstraintPivotsUtil::setPivotTransform(class hkpConstraintData *, class hkTransform const &, int);
// public: static void hkpConstraintPivotsUtil::getPivotTransform(class hkpConstraintData const *, int, class hkTransform &);
// public: static unsigned int hkpConstraintPivotsUtil::findClosestShapeKey(class hkpWorld const *, class hkpShape const *, class hkVector4const &);

//public: static class hkBool hkpConstraintPivotsUtil::constraintSupportsPivotGetSet(class hkpConstraintData const *)
//{
//    mangled_ppc("?constraintSupportsPivotGetSet@hkpConstraintPivotsUtil@@SA?AVhkBool@@PBVhkpConstraintData@@@Z");
//};

//public: static class hkVector4const & hkpConstraintPivotsUtil::getPivotA(class hkpConstraintData const *)
//{
//    mangled_ppc("?getPivotA@hkpConstraintPivotsUtil@@SAABVhkVector4@@PBVhkpConstraintData@@@Z");
//};

//public: static class hkVector4const & hkpConstraintPivotsUtil::getPivotB(class hkpConstraintData const *)
//{
//    mangled_ppc("?getPivotB@hkpConstraintPivotsUtil@@SAABVhkVector4@@PBVhkpConstraintData@@@Z");
//};

//public: static void hkpConstraintPivotsUtil::setPivot(class hkpConstraintData *, class hkVector4const &, int)
//{
//    mangled_ppc("?setPivot@hkpConstraintPivotsUtil@@SAXPAVhkpConstraintData@@ABVhkVector4@@H@Z");
//};

//public: static void hkpConstraintPivotsUtil::setPivotTransform(class hkpConstraintData *, class hkTransform const &, int)
//{
//    mangled_ppc("?setPivotTransform@hkpConstraintPivotsUtil@@SAXPAVhkpConstraintData@@ABVhkTransform@@H@Z");
//};

//public: static void hkpConstraintPivotsUtil::getPivotTransform(class hkpConstraintData const *, int, class hkTransform &)
//{
//    mangled_ppc("?getPivotTransform@hkpConstraintPivotsUtil@@SAXPBVhkpConstraintData@@HAAVhkTransform@@@Z");
//};

//public: static unsigned int hkpConstraintPivotsUtil::findClosestShapeKey(class hkpWorld const *, class hkpShape const *, class hkVector4const &)
//{
//    mangled_ppc("?findClosestShapeKey@hkpConstraintPivotsUtil@@SAIPBVhkpWorld@@PBVhkpShape@@ABVhkVector4@@@Z");
//};

