#pragma once
#ifndef __HKPINERTIATENSORCOMPUTER_H__
#define __HKPINERTIATENSORCOMPUTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

struct hkpMassProperties
{
public:
    hkpMassProperties();
    void scaleToMass(float mass);
    void scaleToDensity(float density);
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpMassProperties))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkpMassProperties)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/Dynamics/Inertia/hkpInertiaTensorComputer.h", 27))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    explicit hkpMassProperties(hkFinishLoadedObjectFlag)
    {
        // The serialized values already occupy this storage.
    }

    float m_volume;
    float m_mass;
    hkVector4 m_centerOfMass;
    hkMatrix3 m_inertiaTensor;
};

#include "havok/hkbase/hkTransform.h"

struct hkpMassElement
{
    hkpMassElement();
    hkpMassProperties m_properties;
    hkTransform m_transform;
};

struct hkStridedVertices;
struct hkGeometry;
class hkpConstraintInstance;
class hkpRigidBody;
class hkpShape;
class hkpRigidBodyCinfo;

class hkpInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkpMassProperties & result);
    static hkResult computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkpMassProperties & result);
    static hkResult computeBoxSurfaceMassProperties(hkVector4 const & halfExtents, float mass, float surfaceThickness, hkpMassProperties & result);
    static hkResult computeTriangleSurfaceMassProperties(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2, float mass, float surfaceThickness, hkpMassProperties & result);
    static hkResult computeBoxVolumeMassProperties(hkVector4 const & halfExtents, float mass, hkpMassProperties & result);
    static hkResult computeConvexHullMassProperties(hkStridedVertices const & vertices, float radius, hkpMassProperties & result);
    static hkResult computeVertexHullVolumeMassProperties(float const * vertices, int stride, int count, float mass, hkpMassProperties & result);
    static hkResult computeVertexCloudMassProperties(float const * vertices, int stride, int count, float mass, hkpMassProperties & result);
    static hkResult computeCapsuleVolumeMassProperties(hkVector4 const & startAxis, hkVector4 const & endAxis, float radius, float mass, hkpMassProperties & result);
    static hkResult computeCylinderVolumeMassProperties(hkVector4 const & startAxis, hkVector4 const & endAxis, float radius, float mass, hkpMassProperties & result);
    static hkResult computeGeometrySurfaceMassProperties(hkGeometry const * geom, float surfaceThickness, hkBool distributeUniformly, float mass, hkpMassProperties & result);
    static hkResult combineMassProperties(hkArray<hkpMassElement, struct hkContainerHeapAllocator> const & elements, hkpMassProperties & result);
    static void setShapeVolumeMassProperties(hkpShape const * shape, float mass, hkpRigidBodyCinfo & info);
    static void setMassProperties(hkpMassProperties const & props, hkpRigidBodyCinfo & info);
    static void setAndScaleToMass(hkpMassProperties const & props, float mass, hkpRigidBodyCinfo & info);
    static void setAndScaleToDensity(hkpMassProperties const & props, float density, hkpRigidBodyCinfo & info);
    static void clipInertia(float maxInertiaRatio, hkpRigidBodyCinfo & body);
    static void computeShapeVolumeMassProperties(hkpShape const * shape, float mass, hkpMassProperties & result);
    static void shiftInertiaToCom(hkVector4 & shift, float mass, hkMatrix3 & inertia);
    static void shiftInertiaFromCom(hkVector4 & shift, float mass, hkMatrix3 & inertia);
    static void simplifyInertiaTensorToOrientedParticle(hkMatrix3 & tensor);
    static void computeGeometryVolumeMassProperties(hkGeometry const * geom, float mass, hkpMassProperties & result);
    static hkResult computeGeometryVolumeMassPropertiesChecked(hkGeometry const * geom, float mass, hkpMassProperties & result);
    static void optimizeInertiasOfConstraintTree(hkpConstraintInstance * const * constraints, int count, hkpRigidBody * root, float inertiaFactor);
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3 & inertia, hkRotation & axisOut);
    static void calculatePrincipalAxis(hkpShape const * shape, hkMatrix3 const & inertiaTensor, hkVector4 & primaryAxis, hkVector4 & secondaryAxis);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPINERTIATENSORCOMPUTER_H__

