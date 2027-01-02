#pragma once
#ifndef __HKPCONSTRAINTATOMCLASS_H__
#define __HKPCONSTRAINTATOMCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"

struct hkpBallSocketConstraintAtomDefaults
{
    int offsets[3];
    hkUFloat8 stabilizationFactor;
    float maxImpulse;
};

struct hkpAngLimitConstraintAtomDefaults
{
    int offsets[5];
    float angularLimitsTauFactor;
};

struct hkpTwistLimitConstraintAtomDefaults
{
    int offsets[6];
    float angularLimitsTauFactor;
};

struct hkpConeLimitConstraintAtomDefaults
{
    int offsets[8];
    unsigned char memOffsetToAngleOffset;
    float angularLimitsTauFactor;
};

extern hkClass const hkpConstraintDataClass;
extern hkClass const hkpConstraintMotorClass;
extern hkClass const hkpSimpleContactConstraintDataInfoClass;

extern hkClassEnum const * hkpConstraintAtomAtomTypeEnum;
extern hkClassEnum const * hkpConstraintAtomCallbackRequestEnum;
extern hkClassEnum const * hkpConeLimitConstraintAtomMeasurementModeEnum;

extern hkClass const hkpConstraintAtomClass;
extern hkTypeInfo const hkpConstraintAtomTypeInfo;
extern hkClass const hkpBridgeConstraintAtomClass;
extern hkTypeInfo const hkpBridgeConstraintAtomTypeInfo;
extern hkClass const hkpBridgeAtomsClass;
extern hkTypeInfo const hkpBridgeAtomsTypeInfo;
extern hkClass const hkpSimpleContactConstraintAtomClass;
extern hkTypeInfo const hkpSimpleContactConstraintAtomTypeInfo;
extern hkClass const hkpBallSocketConstraintAtomClass;
extern hkTypeInfo const hkpBallSocketConstraintAtomTypeInfo;
extern hkClass const hkpStiffSpringConstraintAtomClass;
extern hkTypeInfo const hkpStiffSpringConstraintAtomTypeInfo;
extern hkClass const hkpSetLocalTransformsConstraintAtomClass;
extern hkTypeInfo const hkpSetLocalTransformsConstraintAtomTypeInfo;
extern hkClass const hkpSetLocalTranslationsConstraintAtomClass;
extern hkTypeInfo const hkpSetLocalTranslationsConstraintAtomTypeInfo;
extern hkClass const hkpSetLocalRotationsConstraintAtomClass;
extern hkTypeInfo const hkpSetLocalRotationsConstraintAtomTypeInfo;
extern hkClass const hkpOverwritePivotConstraintAtomClass;
extern hkTypeInfo const hkpOverwritePivotConstraintAtomTypeInfo;
extern hkClass const hkpLinConstraintAtomClass;
extern hkTypeInfo const hkpLinConstraintAtomTypeInfo;
extern hkClass const hkpLinSoftConstraintAtomClass;
extern hkTypeInfo const hkpLinSoftConstraintAtomTypeInfo;
extern hkClass const hkpLinLimitConstraintAtomClass;
extern hkTypeInfo const hkpLinLimitConstraintAtomTypeInfo;
extern hkClass const hkp2dAngConstraintAtomClass;
extern hkTypeInfo const hkp2dAngConstraintAtomTypeInfo;
extern hkClass const hkpAngConstraintAtomClass;
extern hkTypeInfo const hkpAngConstraintAtomTypeInfo;
extern hkClass const hkpAngLimitConstraintAtomClass;
extern hkTypeInfo const hkpAngLimitConstraintAtomTypeInfo;
extern hkClass const hkpTwistLimitConstraintAtomClass;
extern hkTypeInfo const hkpTwistLimitConstraintAtomTypeInfo;
extern hkClass const hkpConeLimitConstraintAtomClass;
extern hkTypeInfo const hkpConeLimitConstraintAtomTypeInfo;
extern hkClass const hkpAngFrictionConstraintAtomClass;
extern hkTypeInfo const hkpAngFrictionConstraintAtomTypeInfo;
extern hkClass const hkpAngMotorConstraintAtomClass;
extern hkTypeInfo const hkpAngMotorConstraintAtomTypeInfo;
extern hkClass const hkpRagdollMotorConstraintAtomClass;
extern hkTypeInfo const hkpRagdollMotorConstraintAtomTypeInfo;
extern hkClass const hkpLinFrictionConstraintAtomClass;
extern hkTypeInfo const hkpLinFrictionConstraintAtomTypeInfo;
extern hkClass const hkpLinMotorConstraintAtomClass;
extern hkTypeInfo const hkpLinMotorConstraintAtomTypeInfo;
extern hkClass const hkpPulleyConstraintAtomClass;
extern hkTypeInfo const hkpPulleyConstraintAtomTypeInfo;
extern hkClass const hkpModifierConstraintAtomClass;
extern hkTypeInfo const hkpModifierConstraintAtomTypeInfo;
extern hkClass const hkpSoftContactModifierConstraintAtomClass;
extern hkTypeInfo const hkpSoftContactModifierConstraintAtomTypeInfo;
extern hkClass const hkpMassChangerModifierConstraintAtomClass;
extern hkTypeInfo const hkpMassChangerModifierConstraintAtomTypeInfo;
extern hkClass const hkpCenterOfMassChangerModifierConstraintAtomClass;
extern hkTypeInfo const hkpCenterOfMassChangerModifierConstraintAtomTypeInfo;
extern hkClass const hkpViscousSurfaceModifierConstraintAtomClass;
extern hkTypeInfo const hkpViscousSurfaceModifierConstraintAtomTypeInfo;
extern hkClass const hkpMovingSurfaceModifierConstraintAtomClass;
extern hkTypeInfo const hkpMovingSurfaceModifierConstraintAtomTypeInfo;
extern hkClass const hkpIgnoreModifierConstraintAtomClass;
extern hkTypeInfo const hkpIgnoreModifierConstraintAtomTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTATOMCLASS_H__
