#pragma once
#ifndef __HKPCONSTRAINTCHAINUTIL_H__
#define __HKPCONSTRAINTCHAINUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpPositionConstraintMotor;
class hkpConstraintChainInstance;
class hkpBallSocketChainData;
class hkpEntity;
class hkVector4;
class hkQuaternion;

class hkpConstraintChainUtil
{
public:
    static hkpConstraintChainInstance * buildPoweredChain(
        hkArray<hkpConstraintInstance *> & constraints,
        hkBool cloneMotors);

    static void addConstraintToBallSocketChain(
        hkpConstraintChainInstance * instance,
        hkpEntity * entityToAppend,
        hkVector4 const & pivotWs);

    static void addConstraintToPoweredChain(
        hkpConstraintChainInstance * instance,
        hkpEntity * entityToAppend,
        hkVector4 const & pivotWs,
        hkpConstraintMotor * motor0,
        hkpConstraintMotor * motor1,
        hkpConstraintMotor * motor2);

    static hkResult addConstraintToChain(
        hkpConstraintInstance * newChildInstance,
        hkpConstraintChainInstance * chainInstance,
        hkpBallSocketChainData * chainData);

    static hkResult findConstraintLinkBetweenEntities(
        hkArray<hkpConstraintInstance *> const & allConstraints,
        hkpEntity * entityA,
        hkpEntity * entityB,
        hkArray<hkpEntity *> & entitiesOut,
        hkArray<hkpConstraintInstance *> & constraintsOut);

    static void getAdjointEntities(
        hkArray<hkpConstraintInstance *> const & allConstraints,
        hkpEntity const * entity,
        hkArray<hkpEntity *> & entitiesOut,
        hkArray<hkpConstraintInstance *> & constraintsOut);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCHAINUTIL_H__

