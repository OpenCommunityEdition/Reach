#pragma once
#ifndef __HKPMOPPUSINGFLOATAABBVIRTUALMACHINE_H__
#define __HKPMOPPUSINGFLOATAABBVIRTUALMACHINE_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpinternal/hkpMoppFindAllVirtualMachine.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppPlanesQueryInput
{
    enum { HK_MAX_NUM_PLANES = 32 };

    int m_numPlanes;
    const hkVector4 * m_planes;
};

class __declspec(align(16)) hkpMoppQueryObject : public hkpMoppFindAllVirtualMachine
{
public:
    using hkpMoppVirtualMachine::m_primitives;

    enum hkpCheckCollisionResult
    {
        HKT_OUTSIDE = 0,
        HKT_COMPLETELY_INSIDE = 1,
        HKT_PARTIALLY_INSIDE = 2
    };
};

class hkMoppPlanesQueryObject : public hkpMoppQueryObject
{
public:
    void initializeQueryObject(const hkpMoppPlanesQueryInput & in, const hkpMoppCode * code);
    hkpMoppQueryObject::hkpCheckCollisionResult checkCollision(
        const hkAabb & aabb,
        const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
        const unsigned char * code);

    __declspec(align(16)) int m_numTransforms;
    hkTransform m_transforms[8];
    hkTransform m_absTransforms[8];
};

class hkMoppPlanesQueryObjectOptimized : public hkMoppPlanesQueryObject
{
public:
    hkpMoppQueryObject::hkpCheckCollisionResult checkCollision(
        const hkAabb & aabb,
        const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
        const unsigned char * code);
};

class hkMoppSphereQueryObject : public hkpMoppQueryObject
{
public:
    void initializeQueryObject(const hkSphere & sphere, const hkpMoppCode * code);
    hkpMoppQueryObject::hkpCheckCollisionResult checkCollision(
        const hkAabb & aabb,
        const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
        const unsigned char * code);

    hkSphere m_sphere;
};

class hkMoppSphereQueryObjectOptimized : public hkMoppSphereQueryObject
{
public:
    hkpMoppQueryObject::hkpCheckCollisionResult checkCollision(
        const hkAabb & aabb,
        const hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery * query,
        const unsigned char * code);
};

template<typename QueryInput, typename QueryObject>
class hkpMoppUsingFloatAabbVirtualMachine : public hkpMoppVirtualMachine
{
public:
    void queryMopp(
        const hkpMoppCode * code,
        const QueryInput & query,
        hkArray<hkpMoppPrimitiveInfo> * partialHitsOut,
        hkArray<hkpMoppPrimitiveInfo> * fullyIncludedHitsOut);

protected:
    struct hkpMoppUsingFloatAabbVirtualMachineQueryInt : public hkpMoppFindAllVirtualMachine::hkpMoppFindAllVirtualMachineQuery
    {
        int m_offset[3];
        int m_shift;
    };

    struct hkpMoppTempAabb : public hkAabb
    {
    };

    void queryMoppTree(
        const hkpMoppUsingFloatAabbVirtualMachineQueryInt * query,
        const unsigned char * code,
        hkpMoppTempAabb & aabb);

    __declspec(align(16)) float m_invScale;
    QueryObject m_queryObject;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPUSINGFLOATAABBVIRTUALMACHINE_H__
