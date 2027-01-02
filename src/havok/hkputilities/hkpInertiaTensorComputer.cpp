/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkputilities/hkpInertiaTensorComputer.h"
#include "havok/hkputilities/hkpInertiaTensorComputerInternal.h"

#include <ppcintrinsics.h>
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpRigidBodyCinfo.h"
#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkpcollide/hkpCylinderShapeClass.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpConvexVerticesShapeClass.h"
#include "havok/hkpcollide/hkpConvexTranslateShapeClass.h"
#include "havok/hkpcollide/hkpConvexTransformShapeClass.h"
#include "havok/hkpcollide/hkpTransformShapeClass.h"
#include "havok/hkpcollide/hkpMultiSphereShapeClass.h"
#include "havok/hkpcollide/hkpBvShapeClass.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkinternal/hkGeometryUtility.h"
#include "havok/hkinternal/hkgpConvexHull.h"

#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"

#define __FILE_HAVOK__ ".\\Dynamics\\Inertia\\hkpInertiaTensorComputer.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

float hkInertiaTensorComputer_optimizeInertiasOfConstraintTreeInt(hkArray<hkpConstraintInstance const *> & constraints,
    hkpRigidBody * root, float inertiaFactor);

void computeRecursiveShapeVolumeMassProperties(hkpShape const * shape, hkTransform const & transform,
    float thickness, hkpMassProperties & result);

static void scaleMassProperties(float scale, hkpMassProperties & props);

/* ---------- globals */

extern float hkConvexShapeDefaultRadius;

/* ---------- public code */

hkResult hkpInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkpMassProperties & result)
{
#line 53
    HK_ASSERT2(0x5e1910e9, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 59
    HK_ASSERT2(0x63e00cfb, radius > 0.0f, "Cannot calculate sphere mass properties with zero radius or less.");
    if (radius <= 0.0f)
    {
        return HK_FAILURE;
    }
    float inertia = mass * radius * radius * 0.4f;
    result.m_inertiaTensor.setIdentity();
    result.m_inertiaTensor(0, 0) = inertia;
    result.m_inertiaTensor(1, 1) = inertia;
    result.m_inertiaTensor(2, 2) = inertia;
    result.m_centerOfMass.setZero4();
    result.m_volume = (4.0f * 3.14159265f / 3.0f) * radius * radius * radius;
    result.m_mass = mass;
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkpMassProperties & result)
{
#line 83
    HK_ASSERT2(0x2030563b, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 89
    HK_ASSERT2(0x34617801, radius > surfaceThickness, "Cannot calculate sphere surface mass properties when surfaceThickness greater than or equal to radius.");
    if (radius <= surfaceThickness)
    {
        return HK_FAILURE;
    }
#line 95
    HK_ASSERT2(0x45dd597a, surfaceThickness > 0.0f, "Cannot calculate surface mass properties with zero or negative surfaceThickness.");
    if (surfaceThickness <= 0.0f)
    {
        return HK_FAILURE;
    }

    float outR = radius;
    float rInner = radius - surfaceThickness;
    float outVol = (4.0f * 3.14159265f / 3.0f) * outR * outR * outR;
    float volIn = (4.0f * 3.14159265f / 3.0f) * rInner * rInner * rInner;
    float outerMass = 1.0f * outVol;
    float innerMass = 1.0f * volIn;

    hkpMassProperties mpOut;
    hkpMassProperties propsInner;
    computeSphereVolumeMassProperties(outR, outerMass, mpOut);
    computeSphereVolumeMassProperties(rInner, innerMass, propsInner);

    result.m_centerOfMass.setZero4();
    result.m_inertiaTensor = mpOut.m_inertiaTensor;
    result.m_inertiaTensor.sub(propsInner.m_inertiaTensor);
    result.m_mass = mpOut.m_mass - propsInner.m_mass;
    result.m_volume = mpOut.m_volume - propsInner.m_volume;
    scaleMassProperties(mass / (outVol - volIn), result);
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeBoxSurfaceMassProperties(hkVector4 const & halfExtents, float mass, float surfaceThickness, hkpMassProperties & result)
{
#line 132
    HK_ASSERT2(0x77fda9b2, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 140
    HK_ASSERT2(0x6eb97c45, (halfExtents(0) > surfaceThickness) && (halfExtents(1) > surfaceThickness) && (halfExtents(2) > surfaceThickness), "Cannot calculate box surface mass properties with surfaceThickness less than min of half-extents");
    if (!((halfExtents(0) > surfaceThickness) && (halfExtents(1) > surfaceThickness) && (halfExtents(2) > surfaceThickness)))
    {
        return HK_FAILURE;
    }
#line 146
    HK_ASSERT2(0x6f186ff2, surfaceThickness > 0.0f, "Cannot calculate surface mass properties with zero or negative surfaceThickness.");
    if (surfaceThickness <= 0.0f)
    {
        return HK_FAILURE;
    }

    hkVector4 innerExt;
    innerExt.set(
        halfExtents(0) - surfaceThickness,
        halfExtents(1) - surfaceThickness,
        halfExtents(2) - surfaceThickness,
        0.0f);

    float vOut = 8.0f * halfExtents(0) * halfExtents(1) * halfExtents(2);
    float smallVol = 8.0f * innerExt(0) * innerExt(1) * innerExt(2);
    float outerMass = 1.0f * vOut;
    float innerMass = 1.0f * smallVol;

    hkpMassProperties outerBox;
    hkpMassProperties propsInner;
    computeBoxVolumeMassProperties(halfExtents, outerMass, outerBox);
    computeBoxVolumeMassProperties(innerExt, innerMass, propsInner);

    result.m_centerOfMass.setZero4();
    result.m_inertiaTensor = outerBox.m_inertiaTensor;
    result.m_inertiaTensor.sub(propsInner.m_inertiaTensor);
    result.m_mass = outerBox.m_mass - propsInner.m_mass;
    result.m_volume = outerBox.m_volume - propsInner.m_volume;
    scaleMassProperties(mass / (vOut - smallVol), result);
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeTriangleSurfaceMassProperties(hkVector4 const & v0, hkVector4 const & v1, hkVector4 const & v2, float mass, float surfaceThickness, hkpMassProperties & result)
{
#line 181
    HK_ASSERT2(0x4c9681be, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 187
    HK_ASSERT2(0x3ee58084, surfaceThickness >= 0.0f, "Cannot calculate surface mass properties with negative surfaceThickness.");
    if (surfaceThickness < 0.0f)
    {
        return HK_FAILURE;
    }

    float minThickness = 1e-5f;
    hkVector4 centerOfMass;
    hkMatrix3 it;
    hkVector4 norm;
    float twiceArea;
    {
        hkVector4 edge2;
        hkVector4 edgeA;
        edge2.setSub4(v2, v1);
        edgeA.setSub4(v0, v1);
        norm.setCross(edge2, edgeA);
        twiceArea = norm.length3();
    }

    if (surfaceThickness < 1e-5f)
    {
        centerOfMass = v0;
        centerOfMass.add4(v1);
        centerOfMass.add4(v2);
        centerOfMass.setMul4(1.0f / 3.0f, centerOfMass);

        float sumXX = (mass / 12.0f) * (9.0f * centerOfMass(0) * centerOfMass(0) + v0(0) * v0(0) + v1(0) * v1(0) + v2(0) * v2(0));
        float zz = (mass / 12.0f) * (9.0f * centerOfMass(1) * centerOfMass(1) + v0(1) * v0(1) + v1(1) * v1(1) + v2(1) * v2(1));
        float sumXY = (mass / 12.0f) * (9.0f * centerOfMass(2) * centerOfMass(2) + v0(2) * v0(2) + v1(2) * v1(2) + v2(2) * v2(2));
        float iyy = (mass / 12.0f) * (9.0f * centerOfMass(0) * centerOfMass(1) + v0(0) * v0(1) + v1(0) * v1(1) + v2(0) * v2(1));
        float sumXZ = (mass / 12.0f) * (9.0f * centerOfMass(0) * centerOfMass(2) + v0(0) * v0(2) + v1(0) * v1(2) + v2(0) * v2(2));
        float yz = (mass / 12.0f) * (9.0f * centerOfMass(1) * centerOfMass(2) + v0(1) * v0(2) + v1(1) * v1(2) + v2(1) * v2(2));

        it(0, 0) = zz + sumXY;
        it(1, 1) = sumXX + sumXY;
        it(2, 2) = sumXX + zz;
        it(0, 1) = it(1, 0) = -iyy;
        it(0, 2) = it(2, 0) = -sumXZ;
        it(2, 1) = it(1, 2) = -yz;
        shiftInertiaToCom(centerOfMass, mass, it);
    }
    else if (twiceArea < minThickness)
    {
        centerOfMass = v0;
        centerOfMass.add4(v1);
        centerOfMass.add4(v2);
        centerOfMass.setMul4(1.0f / 3.0f, centerOfMass);
        float cx = centerOfMass(0);
        float cy = centerOfMass(1);
        float z = centerOfMass(2);
        it(0, 0) = mass * (cy * cy + z * z);
        it(1, 1) = mass * (cx * cx + z * z);
        it(2, 2) = mass * (cy * cy + cx * cx);
        it(0, 1) = -mass * (cy * cx);
        it(1, 0) = -mass * (cy * cx);
        it(0, 2) = -mass * (z * cx);
        it(2, 0) = -mass * (z * cx);
        it(2, 1) = -mass * (cy * z);
        it(1, 2) = -mass * (cy * z);
    }
    else
    {
        norm.normalize3();
        hkInplaceArray<hkVector4, 6> verts;
        verts.setSize(6);
        verts[0] = v0;
        verts[1] = v0;
        verts[0].addMul4(surfaceThickness * 0.5f, norm);
        verts[1].addMul4(-surfaceThickness * 0.5f, norm);
        verts[2] = v1;
        verts[3] = v1;
        verts[2].addMul4(surfaceThickness * 0.5f, norm);
        verts[3].addMul4(-surfaceThickness * 0.5f, norm);
        verts[4] = v2;
        verts[5] = v2;
        verts[4].addMul4(surfaceThickness * 0.5f, norm);
        verts[5].addMul4(-surfaceThickness * 0.5f, norm);

        hkpMassProperties massProps;
        {
            hkGeometry geom;
            geom.m_vertices = verts;
            geom.m_triangles.expandBy(1)->set(0, 2, 4, -1);
            geom.m_triangles.expandBy(1)->set(1, 5, 3, -1);
            geom.m_triangles.expandBy(1)->set(0, 3, 2, -1);
            geom.m_triangles.expandBy(1)->set(0, 1, 3, -1);
            geom.m_triangles.expandBy(1)->set(1, 0, 4, -1);
            geom.m_triangles.expandBy(1)->set(1, 4, 5, -1);
            geom.m_triangles.expandBy(1)->set(2, 5, 4, -1);
            geom.m_triangles.expandBy(1)->set(2, 3, 5, -1);
            computeGeometryVolumeMassProperties(&geom, mass, massProps);
        }
        centerOfMass = massProps.m_centerOfMass;
        it = massProps.m_inertiaTensor;
    }

    result.m_mass = mass;
    result.m_inertiaTensor = it;
    result.m_centerOfMass = centerOfMass;
    result.m_volume = (twiceArea * 0.5f) * surfaceThickness;
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeBoxVolumeMassProperties(hkVector4 const & halfExtents, float mass, hkpMassProperties & result)
{
#line 317
    HK_ASSERT2(0x33baaf42, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
    float x = halfExtents(0);
    float y = halfExtents(1);
    float z = halfExtents(2);
    float f = mass * (1.0f / 3.0f);
    result.m_inertiaTensor.setIdentity();
    result.m_inertiaTensor(0, 0) = (y * y + z * z) * f;
    result.m_inertiaTensor(1, 1) = (x * x + z * z) * f;
    result.m_inertiaTensor(2, 2) = (x * x + y * y) * f;
    result.m_centerOfMass.setZero4();
    result.m_volume = x * y * z * 8.0f;
    result.m_mass = mass;
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeConvexHullMassProperties(hkStridedVertices const & vertices, float radius, hkpMassProperties & result)
{
    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;
    hull.build(vertices, config);
    if (hull.getDimensions() != -1)
    {
        float minAllowedVolume = 1.1920928955078125e-05f;
        float grow = hkConvexShapeDefaultRadius / 5.0f;
        float extra = 0.0f;
        if (hull.getDimensions() == 3)
        {
            hull.buildMassProperties();
            if (radius > 0.0f)
            {
                extra = hull.getSurfaceArea() * radius;
                extra += (4.0f * 3.14159265f) * radius * radius * radius / 3.0f;
            }
        }
        while (hull.getDimensions() != 3 || hull.getVolume() < minAllowedVolume)
        {
            hull.build(vertices, config);
            hull.expandByPlanarMargin(grow);
            if (hull.getDimensions() == 3)
            {
                hull.buildMassProperties();
            }
            grow *= 2.0f;
        }
        result.m_centerOfMass = hull.getCenterOfMass();
        result.m_inertiaTensor = hull.getWorldInertia();
        result.m_volume = hull.getVolume() + extra;
        result.m_mass = 1.0f;
        if (result.m_volume > 0.0f && extra > 0.0f)
        {
            float s = 1.0f + (extra / result.m_volume);
            result.m_inertiaTensor.mul(s);
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkpInertiaTensorComputer::computeVertexCloudMassProperties(float const * vertices, int stride, int numVertices,
    float mass, hkpMassProperties & result)
{
#line 408
    HK_ASSERT2(0x60c3e8fb, numVertices > 0, "Cannot calculate mass properties with zero vertices.");
    if (numVertices <= 0)
    {
        return HK_FAILURE;
    }

    hkArray<hkVector4> vertList;
    vertList.setSize(numVertices);
    float * curPtr = const_cast<float *>(vertices);
    int it;
    for (it = 0; it < numVertices; ++it)
    {
        vertList[it](0) = curPtr[0];
        vertList[it](1) = curPtr[1];
        vertList[it](2) = curPtr[2];
        vertList[it](3) = 0.0f;
        curPtr = hkAddByteOffset(curPtr, stride);
    }

    result.m_mass = mass;
    result.m_inertiaTensor.setZero();
    result.m_centerOfMass.setZero4();
    float vertMass = mass / static_cast<float>(numVertices);
    for (it = 0; it < numVertices; ++it)
    {
        result.m_centerOfMass.add4(vertList[it]);
    }
    result.m_centerOfMass.setMul4(1.0f / static_cast<float>(numVertices), result.m_centerOfMass);

    for (it = 0; it < numVertices; ++it)
    {
        float py = vertList[it](0) - result.m_centerOfMass(0);
        float qx = vertList[it](1) - result.m_centerOfMass(1);
        float dZ = vertList[it](2) - result.m_centerOfMass(2);
        result.m_inertiaTensor(0, 0) += vertMass * (qx * qx + dZ * dZ);
        result.m_inertiaTensor(1, 1) += vertMass * (py * py + dZ * dZ);
        result.m_inertiaTensor(2, 2) += vertMass * (qx * qx + py * py);
        result.m_inertiaTensor(0, 1) -= vertMass * (qx * py);
        result.m_inertiaTensor(1, 0) -= vertMass * (qx * py);
        result.m_inertiaTensor(0, 2) -= vertMass * (dZ * py);
        result.m_inertiaTensor(2, 0) -= vertMass * (dZ * py);
        result.m_inertiaTensor(2, 1) -= vertMass * (qx * dZ);
        result.m_inertiaTensor(1, 2) -= vertMass * (qx * dZ);
    }
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeCapsuleVolumeMassProperties(hkVector4 const & startAxis, hkVector4 const & endAxis, float radius, float mass, hkpMassProperties & result)
{
#line 470
    HK_ASSERT2(0x1ab5bfed, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 477
    HK_ASSERT2(0x18f8cf41, radius > 0.0f, "Cannot calculate capsule mass properties with zero radius or less. You may edit hkpInertiaTensorComputer::computeCapsuleVolumeProperties() to bypass this assert if you are sure this is the behaviour you desire.");
    if (radius <= 0.0f)
    {
        return HK_FAILURE;
    }

    hkVector4 axis;
    axis.setSub4(endAxis, startAxis);
    float height = axis.length3();
    hkTransform transform;
    if (height > 0.0f)
    {
        axis.normalize3();
        hkVector4 zAxis;
        zAxis.set(0.0f, 0.0f, 1.0f, 0.0f);
        if (hkMath::fabs(axis.dot3(zAxis)) < 0.99999f)
        {
            hkVector4 rotAxis;
            rotAxis.setCross(zAxis, axis);
            rotAxis.normalize3();
            float angle = hkMath::acos(axis.dot3(zAxis));
            hkQuaternion quat(rotAxis, angle);
            transform.setRotation(quat);
        }
        else
        {
            transform.setIdentity();
        }
    }
    else
    {
        transform.setIdentity();
    }

    {
        hkVector4 center;
        center.setAdd4(startAxis, endAxis);
        center.mul4(0.5f);
        transform.setTranslation(center);
    }

    float sv = (4.0f * 3.14159265f / 3.0f) * radius * radius * radius;
    float volumeOfCylinder = 3.14159274f * radius * radius * height;
    float totalVolume = sv + volumeOfCylinder;
    float mSph = mass * sv / totalVolume;
    float massOfCylinder = mass * volumeOfCylinder / totalVolume;

    hkInplaceArray<hkpMassElement, 3> elements;

    {
        hkpMassElement cylElement;
        cylElement.m_transform = transform;
        cylElement.m_properties.m_centerOfMass.set(0.0f, 0.0f, 0.0f, 0.0f);
        cylElement.m_properties.m_inertiaTensor.setIdentity();
        cylElement.m_properties.m_inertiaTensor(0, 0) = radius * radius * 0.25f + (height / 2.0f) * height / 2.0f / 3.0f;
        cylElement.m_properties.m_inertiaTensor(1, 1) = cylElement.m_properties.m_inertiaTensor(0, 0);
        cylElement.m_properties.m_inertiaTensor(2, 2) = radius * radius * 0.5f;
        cylElement.m_properties.m_inertiaTensor.mul(massOfCylinder);
        cylElement.m_properties.m_centerOfMass.setZero4();
        cylElement.m_properties.m_volume = volumeOfCylinder;
        cylElement.m_properties.m_mass = massOfCylinder;
        elements.pushBack(cylElement);
    }

    {
        hkpMassElement capElement;
        capElement.m_transform = transform;
        hkVector4 offset;
        offset.set(0.0f, 0.0f, height / 2.0f, 0.0f);
        offset.setRotatedDir(transform.getRotation(), offset);
        offset.add4(capElement.m_transform.getTranslation());
        capElement.m_transform.setTranslation(offset);
        capElement.m_properties.m_centerOfMass.set(0.0f, 0.0f, 0.375f * radius, 0.0f);
        hkpMassProperties sphereProps;
        computeSphereVolumeMassProperties(radius, mSph, sphereProps);
        capElement.m_properties.m_inertiaTensor = sphereProps.m_inertiaTensor;
        capElement.m_properties.m_inertiaTensor.mul(0.5f);
        shiftInertiaToCom(capElement.m_properties.m_centerOfMass, mSph * 0.5f, capElement.m_properties.m_inertiaTensor);
        capElement.m_properties.m_volume = sv * 0.5f;
        capElement.m_properties.m_mass = mSph * 0.5f;
        elements.pushBack(capElement);
    }

    {
        hkpMassElement capElement;
        capElement.m_transform = transform;
        hkVector4 offset;
        offset.set(0.0f, 0.0f, -(height / 2.0f), 0.0f);
        offset.setRotatedDir(transform.getRotation(), offset);
        offset.add4(capElement.m_transform.getTranslation());
        capElement.m_transform.setTranslation(offset);
        capElement.m_properties.m_centerOfMass.set(0.0f, 0.0f, -0.375f * radius, 0.0f);
        hkpMassProperties sphereProps;
        computeSphereVolumeMassProperties(radius, mSph, sphereProps);
        capElement.m_properties.m_inertiaTensor = sphereProps.m_inertiaTensor;
        capElement.m_properties.m_inertiaTensor.mul(0.5f);
        shiftInertiaToCom(capElement.m_properties.m_centerOfMass, mSph * 0.5f, capElement.m_properties.m_inertiaTensor);
        capElement.m_properties.m_volume = sv * 0.5f;
        capElement.m_properties.m_mass = mSph * 0.5f;
        elements.pushBack(capElement);
    }

    combineMassProperties(elements, result);
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeCylinderVolumeMassProperties(hkVector4 const & startAxis, hkVector4 const & endAxis, float radius, float mass, hkpMassProperties & result)
{
#line 647
    HK_ASSERT2(0x1ab5bfed, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 654
    HK_ASSERT2(0x18f8cf41, radius > 0.0f, "Cannot calculate cylinder mass properties with zero radius or less. You may edit hkpInertiaTensorComputer::computeCylinderVolumeProperties() to bypass this assert if you are sure this is the behaviour you desire.");
    if (radius <= 0.0f)
    {
        return HK_FAILURE;
    }

    hkVector4 axis;
    axis.setSub4(endAxis, startAxis);
    float height = axis.length3();
    hkTransform transform;
#line 668
    HK_ASSERT2(0x15938fa4, height > 0.0f, "Cannot calculate cylinder mass properties with zero height. You may edit hkpInertiaTensorComputer::computeCylinderVolumeProperties() to bypass this assert if you are sure this is the behaviour you desire.");
    if (height > 0.0f)
    {
        axis.normalize3();
        hkVector4 zAxis(hkTransform::getIdentity().getColumn(2));
        if (hkMath::fabs(axis.dot3(zAxis)) < 0.99999f)
        {
            hkVector4 rotAxis;
            rotAxis.setCross(zAxis, axis);
            rotAxis.normalize3();
            float angle = hkMath::acos(axis.dot3(zAxis));
            hkQuaternion quat(rotAxis, angle);
            transform.setRotation(quat);
        }
        else
        {
            transform.setIdentity();
        }
    }
    else
    {
        return HK_FAILURE;
    }

    {
        hkVector4 center;
        center.setAdd4(startAxis, endAxis);
        center.mul4(0.5f);
        transform.setTranslation(center);
    }

    float volumeOfCylinder = 3.14159274f * radius * radius * height;
    float massOfCylinder = mass;

    hkInplaceArray<hkpMassElement, 1> elements;
    {
        hkpMassElement & cylElement = elements.expandOne();
        cylElement.m_transform = transform;
        cylElement.m_properties.m_centerOfMass.set(0.0f, 0.0f, 0.0f, 0.0f);
        cylElement.m_properties.m_inertiaTensor.setIdentity();
        cylElement.m_properties.m_inertiaTensor(0, 0) = radius * radius * 0.25f + (height / 2.0f) * height / 2.0f / 3.0f;
        cylElement.m_properties.m_inertiaTensor(1, 1) = cylElement.m_properties.m_inertiaTensor(0, 0);
        cylElement.m_properties.m_inertiaTensor(2, 2) = radius * radius * 0.5f;
        cylElement.m_properties.m_inertiaTensor.mul(massOfCylinder);
        cylElement.m_properties.m_centerOfMass.setZero4();
        cylElement.m_properties.m_volume = volumeOfCylinder;
        cylElement.m_properties.m_mass = massOfCylinder;
    }

    combineMassProperties(elements, result);
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::computeGeometrySurfaceMassProperties(hkGeometry const * geom, float surfaceThickness, hkBool distributeUniformly, float mass, hkpMassProperties & result)
{
#line 751
    HK_ASSERT2(0x1f2bf574, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
#line 757
    HK_ASSERT2(0x4071fc57, surfaceThickness > 0.0f, "Cannot calculate surface mass properties with zero or negative surfaceThickness.");
    if (surfaceThickness <= 0.0f)
    {
        return HK_FAILURE;
    }

    result.m_inertiaTensor.setZero();
    result.m_centerOfMass.setZero4();
    float areaMin = 1e-5f;
    hkArray<float> triWeights;
    triWeights.setSize(geom->m_triangles.getSize());
    float areaTotal = 0.0f;
    int it;

    for (it = 0; it < geom->m_triangles.getSize(); ++it)
    {
        hkGeometry::Triangle const & tr = geom->m_triangles[it];
        hkVector4 cp;
        hkVector4 pos0(geom->m_vertices[tr.m_a]);
        hkVector4 b0(geom->m_vertices[tr.m_b]);
        hkVector4 c0(geom->m_vertices[tr.m_c]);
        hkVector4 vecE1;
        hkVector4 diff2;
        vecE1.setSub4(c0, b0);
        diff2.setSub4(pos0, b0);
        cp.setCross(vecE1, diff2);
        float doubleArea = cp.length3();
        if (distributeUniformly)
        {
            if (doubleArea < areaMin)
            {
                triWeights[it] = 0.5f * areaMin;
            }
            else
            {
                triWeights[it] = 0.5f * doubleArea;
            }
        }
        else
        {
            triWeights[it] = 1.0f;
        }
        areaTotal += triWeights[it];
    }

    for (it = 0; it < geom->m_triangles.getSize(); ++it)
    {
        hkGeometry::Triangle const & face = geom->m_triangles[it];
        hkVector4 vec0(geom->m_vertices[face.m_a]);
        hkVector4 vert1(geom->m_vertices[face.m_b]);
        hkVector4 pt2(geom->m_vertices[face.m_c]);
        float triangleMass = mass * triWeights[it] / areaTotal;
        hkpMassProperties mpTri;
        computeTriangleSurfaceMassProperties(vec0, vert1, pt2, triangleMass, surfaceThickness, mpTri);
        hkVector4 tCom(mpTri.m_centerOfMass);
        hkMatrix3 triInertia(mpTri.m_inertiaTensor);
        result.m_centerOfMass.addMul4(triangleMass, tCom);
        hkVector4 comTmp(tCom);
        shiftInertiaFromCom(comTmp, triangleMass, triInertia);
        result.m_inertiaTensor.add(triInertia);
    }

    result.m_mass = mass;
    result.m_centerOfMass.setMul4(1.0f / mass, result.m_centerOfMass);
    shiftInertiaToCom(result.m_centerOfMass, mass, result.m_inertiaTensor);
    return HK_SUCCESS;
}

hkResult hkpInertiaTensorComputer::combineMassProperties(hkArray<hkpMassElement> const & elements, hkpMassProperties & result)
{
    hkVector4 totalCom;
    totalCom.setZero4();
    float mass = 0.0f;
    float totalVolume = 0.0f;
    int iter;
    for (iter = 0; iter < elements.getSize(); ++iter)
    {
        hkVector4 subCom;
        subCom.setTransformedPos(elements[iter].m_transform, elements[iter].m_properties.m_centerOfMass);
        totalCom.addMul4(elements[iter].m_properties.m_mass, subCom);
        mass += elements[iter].m_properties.m_mass;
        totalVolume += elements[iter].m_properties.m_volume;
    }
    do {
        if (!(mass > 0.0f))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "groupMass > 0.0f" << "\n";
            ostr << "Cannot calculate group mass properties with zero mass or less.";
#line 877
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x78b54666, buf, __FILE_HAVOK__, __LINE__))
            {
                __debugbreak();
            }
        }
    } while (0);
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
    totalCom.setMul4(1.0f / mass, totalCom);
    result.m_centerOfMass = totalCom;
    result.m_mass = mass;
    result.m_volume = totalVolume;
    result.m_inertiaTensor.setZero();

    for (iter = 0; iter < elements.getSize(); ++iter)
    {
        hkMatrix3 elInertia;
        elInertia = elements[iter].m_properties.m_inertiaTensor;
        elInertia.changeBasis(elements[iter].m_transform.getRotation());
        hkVector4 elCom;
        elCom.setTransformedPos(elements[iter].m_transform, elements[iter].m_properties.m_centerOfMass);
        elCom.setSub4(elCom, totalCom);
        shiftInertiaFromCom(elCom, elements[iter].m_properties.m_mass, elInertia);
        result.m_inertiaTensor.add(elInertia);
    }
    return HK_SUCCESS;
}

void hkpInertiaTensorComputer::setShapeVolumeMassProperties(hkpShape const * shape, float mass, hkpRigidBodyCinfo & info)
{
#line 920
    HK_ASSERT2(0x69e12af9, shape != HK_NULL, "shape is NULL in setShapeVolumeMassProperties()!");
    hkpMassProperties props;
    computeShapeVolumeMassProperties(shape, mass, props);
    info.m_mass = props.m_mass;
    info.m_centerOfMass = props.m_centerOfMass;
    info.m_inertiaTensor = props.m_inertiaTensor;
}

void hkpInertiaTensorComputer::setMassProperties(hkpMassProperties const & props, hkpRigidBodyCinfo & info)
{
    info.m_mass = props.m_mass;
    info.m_centerOfMass = props.m_centerOfMass;
    info.m_inertiaTensor = props.m_inertiaTensor;
}

void hkpInertiaTensorComputer::setAndScaleToMass(hkpMassProperties const & props, float mass, hkpRigidBodyCinfo & info)
{
#line 941
    HK_ASSERT2(0xf0ed3de1, props.m_mass > 0.0f, "You need to pass in a valid mass");
    float factor = mass / props.m_mass;
    info.m_mass = mass;
    info.m_centerOfMass = props.m_centerOfMass;
    info.m_inertiaTensor = props.m_inertiaTensor;
    info.m_inertiaTensor.mul(factor);
}

void hkpInertiaTensorComputer::setAndScaleToDensity(hkpMassProperties const & props, float density, hkpRigidBodyCinfo & info)
{
    float mass = density * props.m_volume;
    setAndScaleToMass(props, mass, info);
}

void hkpInertiaTensorComputer::clipInertia(float maxInertiaRatio, hkpRigidBodyCinfo & body)
{
    float maxInertia = body.m_inertiaTensor(0, 0);
    maxInertia = hkMath::max2(maxInertia, body.m_inertiaTensor(1, 1));
    maxInertia = hkMath::max2(maxInertia, body.m_inertiaTensor(2, 2));
    maxInertia /= maxInertiaRatio;
    body.m_inertiaTensor(0, 0) = hkMath::max2(body.m_inertiaTensor(0, 0), maxInertia);
    body.m_inertiaTensor(1, 1) = hkMath::max2(body.m_inertiaTensor(1, 1), maxInertia);
    body.m_inertiaTensor(2, 2) = hkMath::max2(body.m_inertiaTensor(2, 2), maxInertia);
}

void scaleMassProperties(float scale, hkpMassProperties & props)
{
    props.m_mass *= scale;
    props.m_inertiaTensor.mul(scale);
}

void hkpInertiaTensorComputer::simplifyInertiaTensorToOrientedParticle(hkMatrix3 & tensor)
{
    float inertia = hkMath::max2(hkMath::max2(tensor(0, 0), tensor(1, 1)), tensor(2, 2));
    tensor.setDiagonal(inertia, inertia, inertia);
}

void hkpInertiaTensorComputer::shiftInertiaToCom(hkVector4 & shift, float mass, hkMatrix3 & inertia)
{
    inertia(0, 0) -= mass * (shift(1) * shift(1) + shift(2) * shift(2));
    inertia(1, 1) -= mass * (shift(2) * shift(2) + shift(0) * shift(0));
    inertia(2, 2) -= mass * (shift(0) * shift(0) + shift(1) * shift(1));
    inertia(0, 1) = inertia(1, 0) += mass * shift(0) * shift(1);
    inertia(1, 2) = inertia(2, 1) += mass * shift(1) * shift(2);
    inertia(2, 0) = inertia(0, 2) += mass * shift(2) * shift(0);
}

void hkpInertiaTensorComputer::shiftInertiaFromCom(hkVector4 & shift, float mass, hkMatrix3 & inertia)
{
    inertia(0, 0) += mass * (shift(1) * shift(1) + shift(2) * shift(2));
    inertia(1, 1) += mass * (shift(2) * shift(2) + shift(0) * shift(0));
    inertia(2, 2) += mass * (shift(0) * shift(0) + shift(1) * shift(1));
    inertia(0, 1) = inertia(1, 0) -= mass * shift(0) * shift(1);
    inertia(1, 2) = inertia(2, 1) -= mass * shift(1) * shift(2);
    inertia(2, 0) = inertia(0, 2) -= mass * shift(2) * shift(0);
}

float InternalInertiaTensorComputer::sqr(float x)
{
    return x * x;
}

float InternalInertiaTensorComputer::cube(float x)
{
    return x * x * x;
}

void InternalInertiaTensorComputer::compProjectionIntegrals(hkVector4 const * f)
{
    float a0, b0, a1, b1;
    float da, db;
    float a0_2, a0_3, a0_4, b0_2, b0_3, b0_4;
    float a1_2, a1_3, b1_2, b1_3;
    float C1, Ca, Caa, Caaa, Cb, Cbb, Cbbb;
    float Cab, Kab, Caab, Kaab, Cabb, Kabb;
    int i;

    m_P1 = m_Pa = m_Pb = m_Paa = m_Pab = m_Pbb = m_Paaa = m_Paab = m_Pabb = m_Pbbb = 0.0f;

    for (i = 0; i < 3; i++)
    {
        a0 = f[i](m_A);
        b0 = f[i](m_B);
        a1 = f[(i + 1) % 3](m_A);
        b1 = f[(i + 1) % 3](m_B);
        da = a1 - a0;
        db = b1 - b0;
        a0_2 = a0 * a0; a0_3 = a0_2 * a0; a0_4 = a0_3 * a0;
        b0_2 = b0 * b0; b0_3 = b0_2 * b0; b0_4 = b0_3 * b0;
        a1_2 = a1 * a1; a1_3 = a1_2 * a1;
        b1_2 = b1 * b1; b1_3 = b1_2 * b1;

        C1 = a1 + a0;
        Ca = a1 * C1 + a0_2; Caa = a1 * Ca + a0_3; Caaa = a1 * Caa + a0_4;
        Cb = b1 * (b1 + b0) + b0_2; Cbb = b1 * Cb + b0_3; Cbbb = b1 * Cbb + b0_4;
        Cab = 3.0f * a1_2 + 2.0f * a1 * a0 + a0_2; Kab = a1_2 + 2.0f * a1 * a0 + 3.0f * a0_2;
        Caab = a0 * Cab + 4.0f * a1_3; Kaab = a1 * Kab + 4.0f * a0_3;
        Cabb = 4.0f * b1_3 + 3.0f * b1_2 * b0 + 2.0f * b1 * b0_2 + b0_3;
        Kabb = b1_3 + 2.0f * b1_2 * b0 + 3.0f * b1 * b0_2 + 4.0f * b0_3;

        m_P1 += db * C1;
        m_Pa += db * Ca;
        m_Paa += db * Caa;
        m_Paaa += db * Caaa;
        m_Pb += da * Cb;
        m_Pbb += da * Cbb;
        m_Pbbb += da * Cbbb;
        m_Pab += db * (b1 * Cab + b0 * Kab);
        m_Paab += db * (b1 * Caab + b0 * Kaab);
        m_Pabb += da * (a1 * Cabb + a0 * Kabb);
    }

    m_P1 /= 2.0f;
    m_Pa /= 6.0f;
    m_Paa /= 12.0f;
    m_Paaa /= 20.0f;
    m_Pb /= -6.0f;
    m_Pbb /= -12.0f;
    m_Pbbb /= -20.0f;
    m_Pab /= 24.0f;
    m_Paab /= 60.0f;
    m_Pabb /= -60.0f;
}

void InternalInertiaTensorComputer::compFaceIntegrals(hkVector4 const * f, hkVector4 const & n)
{
    float w;
    float k1, k2, k3, k4;

    compProjectionIntegrals(f);

    w = -n(0) * f[0](0) - n(1) * f[0](1) - n(2) * f[0](2);

    k1 = 1.0f / n(m_C);
    k2 = k1 * k1;
    k3 = k2 * k1;
    k4 = k3 * k1;

    m_Fa = k1 * m_Pa;
    m_Fb = k1 * m_Pb;
    m_Fc = -k2 * (n(m_A) * m_Pa + n(m_B) * m_Pb + w * m_P1);

    m_Faa = k1 * m_Paa;
    m_Fbb = k1 * m_Pbb;
    m_Fcc = k3 * (sqr(n(m_A)) * m_Paa + 2.0f * n(m_A) * n(m_B) * m_Pab + sqr(n(m_B)) * m_Pbb
        + w * (2.0f * (n(m_A) * m_Pa + n(m_B) * m_Pb) + w * m_P1));

    m_Faaa = k1 * m_Paaa;
    m_Fbbb = k1 * m_Pbbb;
    m_Fccc = -k4 * (cube(n(m_A)) * m_Paaa + 3.0f * sqr(n(m_A)) * n(m_B) * m_Paab
        + 3.0f * n(m_A) * sqr(n(m_B)) * m_Pabb + cube(n(m_B)) * m_Pbbb
        + 3.0f * w * (sqr(n(m_A)) * m_Paa + 2.0f * n(m_A) * n(m_B) * m_Pab + sqr(n(m_B)) * m_Pbb)
        + w * w * (3.0f * (n(m_A) * m_Pa + n(m_B) * m_Pb) + w * m_P1));

    m_Faab = k1 * m_Paab;
    m_Fbbc = -k2 * (n(m_A) * m_Pabb + n(m_B) * m_Pbbb + w * m_Pbb);
    m_Fcca = k3 * (sqr(n(m_A)) * m_Paaa + 2.0f * n(m_A) * n(m_B) * m_Paab + sqr(n(m_B)) * m_Pabb
        + w * (2.0f * (n(m_A) * m_Paa + n(m_B) * m_Pab) + w * m_Pa));
}

void InternalInertiaTensorComputer::compVolumeIntegrals(hkGeometry const * geom, hkVector4 const & offset)
{
    float nx;
    hkVector4 normal;
    hkVector4 pts[3];
    hkVector4 ab;
    hkVector4 d2;
    int nTris = geom->m_triangles.getSize();
    int idx;
    hkGeometry::Triangle face;
    float area2;
    float ny;
    float nz;
    float invLength;

    m_T0 = m_T1[0] = m_T1[1] = m_T1[2] = m_T2[0] = m_T2[1] = m_T2[2] = m_TP[0] = m_TP[1] = m_TP[2] = 0.0f;

    for (idx = 0; idx < nTris; idx++)
    {
        face = geom->m_triangles[idx];
        pts[0].setAdd4(geom->m_vertices[face.m_a], offset);
        pts[1].setAdd4(geom->m_vertices[face.m_b], offset);
        pts[2].setAdd4(geom->m_vertices[face.m_c], offset);

        ab.setSub4(pts[1], pts[0]);
        d2.setSub4(pts[2], pts[0]);
        normal.setCross(ab, d2);
        area2 = normal.length3();
        if (area2 > 0.0f)
        {
            invLength = 1.0f / area2;
            normal.mul4(invLength);
            nx = hkMath::fabs(normal(0));
            ny = hkMath::fabs(normal(1));
            nz = hkMath::fabs(normal(2));
            if (nx > ny && nx > nz)
            {
                m_C = 0;
            }
            else
            {
                m_C = (ny > nz) ? 1 : 2;
            }
            m_A = (m_C + 1) % 3;
            m_B = (m_A + 1) % 3;

            compFaceIntegrals(pts, normal);

            m_T0 += normal(0) * ((m_A == 0) ? m_Fa : ((m_B == 0) ? m_Fb : m_Fc));

            m_T1[m_A] += normal(m_A) * m_Faa;
            m_T1[m_B] += normal(m_B) * m_Fbb;
            m_T1[m_C] += normal(m_C) * m_Fcc;
            m_T2[m_A] += normal(m_A) * m_Faaa;
            m_T2[m_B] += normal(m_B) * m_Fbbb;
            m_T2[m_C] += normal(m_C) * m_Fccc;
            m_TP[m_A] += normal(m_A) * m_Faab;
            m_TP[m_B] += normal(m_B) * m_Fbbc;
            m_TP[m_C] += normal(m_C) * m_Fcca;
        }
    }

    m_T1[0] /= 2.0f; m_T1[1] /= 2.0f; m_T1[2] /= 2.0f;
    m_T2[0] /= 3.0f; m_T2[1] /= 3.0f; m_T2[2] /= 3.0f;
    m_TP[0] /= 2.0f; m_TP[1] /= 2.0f; m_TP[2] /= 2.0f;
}

void InternalInertiaTensorComputer::computeInertialTensorInternal(float mass, float density, hkVector4 & centerOfMass, hkMatrix3 & inertiaTensor)
{
    centerOfMass(0) = m_T1[0] / m_T0;
    centerOfMass(1) = m_T1[1] / m_T0;
    centerOfMass(2) = m_T1[2] / m_T0;

    inertiaTensor(0, 0) = density * (m_T2[1] + m_T2[2]);
    inertiaTensor(1, 1) = density * (m_T2[2] + m_T2[0]);
    inertiaTensor(2, 2) = density * (m_T2[0] + m_T2[1]);
    inertiaTensor(0, 1) = inertiaTensor(1, 0) = -density * m_TP[0];
    inertiaTensor(1, 2) = inertiaTensor(2, 1) = -density * m_TP[1];
    inertiaTensor(2, 0) = inertiaTensor(0, 2) = -density * m_TP[2];

    inertiaTensor(0, 0) -= mass * (centerOfMass(1) * centerOfMass(1) + centerOfMass(2) * centerOfMass(2));
    inertiaTensor(1, 1) -= mass * (centerOfMass(2) * centerOfMass(2) + centerOfMass(0) * centerOfMass(0));
    inertiaTensor(2, 2) -= mass * (centerOfMass(0) * centerOfMass(0) + centerOfMass(1) * centerOfMass(1));
    inertiaTensor(0, 1) = inertiaTensor(1, 0) += mass * centerOfMass(0) * centerOfMass(1);
    inertiaTensor(1, 2) = inertiaTensor(2, 1) += mass * centerOfMass(1) * centerOfMass(2);
    inertiaTensor(2, 0) = inertiaTensor(0, 2) += mass * centerOfMass(2) * centerOfMass(0);
}

void InternalInertiaTensorComputer::compGeometryAabb(hkVector4 const * verts, int numVerts, hkVector4 & center, hkVector4 & halfExtents)
{
    center.setZero4();
    halfExtents.setZero4();
    hkVector4 maxV;
    maxV.setAll(3.402820018375656e+38f);
    hkVector4 minV;
    minV.setNeg4(maxV);
    for (int i = 0; i < numVerts; i++)
    {
        maxV.setMin4(verts[i], maxV);
        minV.setMax4(verts[i], minV);
    }
    if (numVerts != 0)
    {
        center.setInterpolate4(maxV, minV, 0.5f);
        halfExtents.setSub4(minV, maxV);
    }
}

void hkpInertiaTensorComputer::computeGeometryVolumeMassProperties(hkGeometry const * geom, float mass, hkpMassProperties & result)
{
#line 1679
    HK_ASSERT2(0x7df8b01c, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        mass = 1.0f;
    }

    hkVector4 aabbCenter;
    hkVector4 widths;
    InternalInertiaTensorComputer::compGeometryAabb(geom->m_vertices.begin(), geom->m_vertices.getSize(), aabbCenter, widths);

    hkpMassProperties aabbProps;
    computeBoxVolumeMassProperties(widths, mass, aabbProps);
    aabbProps.m_centerOfMass = aabbCenter;

    InternalInertiaTensorComputer calculator;
    {
        hkVector4 disp;
        disp.setNeg4(aabbCenter);
        calculator.compVolumeIntegrals(geom, disp);
    }
    float vol = calculator.m_T0;
    if (vol <= 0.0f)
    {
#line 1711
        HK_WARN(0x47b91356, "Cannot calculate mass properties of a hkGeometry with zero volume.");
        result = aabbProps;
        return;
    }

    float density = mass / vol;
    result.m_volume = vol;
    result.m_mass = mass;
    hkMatrix3 & outInertia = result.m_inertiaTensor;
    calculator.computeInertialTensorInternal(mass, density, result.m_centerOfMass, outInertia);
    result.m_centerOfMass.add4(aabbCenter);

    for (int c = 0; c < 3; c++)
    {
        if (outInertia(c, c) < 0.1f * aabbProps.m_inertiaTensor(c, c))
        {
            outInertia(c, c) = 0.1f * aabbProps.m_inertiaTensor(c, c);
            result.m_centerOfMass(c) = aabbCenter(c);
            for (int j = 0; j < 3; j++)
            {
                if (j != c)
                {
                    outInertia(j, c) = outInertia(c, j) = hkMath::max2(0.0f, outInertia(j, c));
                }
            }
        }
    }
}

hkResult hkpInertiaTensorComputer::computeGeometryVolumeMassPropertiesChecked(hkGeometry const * geom, float mass, hkpMassProperties & result)
{
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }

    hkVector4 aabbCenter;
    hkVector4 widths;
    InternalInertiaTensorComputer::compGeometryAabb(geom->m_vertices.begin(), geom->m_vertices.getSize(), aabbCenter, widths);

    hkpMassProperties aabbProps;
    computeBoxVolumeMassProperties(widths, mass, aabbProps);
    aabbProps.m_centerOfMass = aabbCenter;

    InternalInertiaTensorComputer calculator;
    hkVector4 disp;
    disp.setNeg4(aabbCenter);
    calculator.compVolumeIntegrals(geom, disp);
    float vol = calculator.m_T0;
    if (vol <= 0.0f)
    {
        return HK_FAILURE;
    }

    float density = mass / vol;
    result.m_volume = vol;
    result.m_mass = mass;
    hkMatrix3 & outInertia = result.m_inertiaTensor;
    calculator.computeInertialTensorInternal(mass, density, result.m_centerOfMass, outInertia);
    result.m_centerOfMass.add4(aabbCenter);

    for (int c = 0; c < 3; c++)
    {
        if (outInertia(c, c) < 0.1f * aabbProps.m_inertiaTensor(c, c))
        {
            outInertia(c, c) = 0.1f * aabbProps.m_inertiaTensor(c, c);
            result.m_centerOfMass(c) = aabbCenter(c);
            for (int j = 0; j < 3; j++)
            {
                if (j != c)
                {
                    outInertia(j, c) = outInertia(c, j) = hkMath::max2(0.0f, outInertia(j, c));
                }
            }
        }
    }
    return HK_SUCCESS;
}

void hkpInertiaTensorComputer::optimizeInertiasOfConstraintTree(hkpConstraintInstance * const * constraints, int count,
    hkpRigidBody * root, float inertiaFactor)
{
    hkLocalArray<hkpConstraintInstance const *> remaining(count);
    for (int i = 0; i < count; ++i)
    {
        remaining.pushBackUnchecked(constraints[i]);
    }
    hkInertiaTensorComputer_optimizeInertiasOfConstraintTreeInt(remaining, root, inertiaFactor);
}

void hkpInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(hkMatrix3 & inertia, hkRotation & axisOut)
{
    axisOut.setIdentity();
    for (int countK = 5; countK > 0; --countK)
    {
        float bestOff = inertia(1, 0) * inertia(1, 0);
        int qIdx = 1;
        int loIdxRow = 0;
        int cur;
        float curr;
        for (cur = 0; cur < 2; ++cur)
        {
            curr = inertia(2, cur);
            curr *= curr;
            if (curr > bestOff)
            {
                bestOff = curr;
                qIdx = 2;
                loIdxRow = cur;
            }
        }
        if (bestOff < 1.4210854715202004e-14f)
        {
            break;
        }
        float matPQVal = inertia(loIdxRow, qIdx);
        float appVal = inertia(loIdxRow, loIdxRow);
        float iqqCur = inertia(qIdx, qIdx);
        float cosThetaRot = (iqqCur - appVal) / (2.0f * matPQVal);
        float signValDir = cosThetaRot > 0.0f ? 1.0f : -1.0f;
        float cotanPQ = signValDir / (hkMath::fabs(cosThetaRot) + hkMath::sqrt(1.0f + cosThetaRot * cosThetaRot));
        float cRot = hkMath::sqrtInverse(1.0f + cotanPQ * cotanPQ);
        float jacobiSRot = cotanPQ * cRot;

        hkRotation givensRot;
        givensRot.setIdentity();
        givensRot(loIdxRow, loIdxRow) = cRot;
        givensRot(qIdx, qIdx) = cRot;
        givensRot(loIdxRow, qIdx) = -jacobiSRot;
        givensRot(qIdx, loIdxRow) = jacobiSRot;

        hkRotation tempMat;
        tempMat.setMul(givensRot, inertia);
        givensRot(loIdxRow, qIdx) = jacobiSRot;
        givensRot(qIdx, loIdxRow) = -jacobiSRot;
        inertia.setMul(tempMat, givensRot);
        tempMat.setMul(axisOut, givensRot);
        axisOut = tempMat;
    }

    axisOut.getColumn(0).normalize3();
    axisOut.getColumn(1).setCross(axisOut.getColumn(2), axisOut.getColumn(0));
    axisOut.getColumn(1).normalize3();
    axisOut.getColumn(2).setCross(axisOut.getColumn(0), axisOut.getColumn(1));
    axisOut.getColumn(2).normalize3();
}

void hkpInertiaTensorComputer::calculatePrincipalAxis(hkpShape const * shape, hkMatrix3 const & inertiaTensor, hkVector4 & primaryAxis, hkVector4 & secondaryAxis)
{
    hkVector4 axis0;
    hkVector4 v;
    hkVector4 e2;
    hkMatrix3 covMatrix(inertiaTensor);
    hkGeometryUtility::getAxesFromCovariance(covMatrix, axis0, v, e2);
    hkMatrix3 cols;
    cols.setCols(axis0, v, e2);
    hkTransform mat;
    mat.getRotation().setRows(axis0, v, e2);
    mat.getTranslation().setZero4();
    hkAabb bound;
    shape->getAabb(mat, 0.0f, bound);
    hkVector4 diag;
    diag.setSub4(bound.m_max, bound.m_min);
    int majorAxis = diag.getMajorAxis();
    diag(majorAxis) = 0.0f;
    int idx2 = diag.getMajorAxis();
    primaryAxis = mat.getColumn(majorAxis);
    secondaryAxis = mat.getColumn(idx2);
}

hkResult hkpInertiaTensorComputer::computeVertexHullVolumeMassProperties(float const * vertices, int stride, int count,
    float mass, hkpMassProperties & result)
{
#line 393
    HK_ASSERT2(0x24ed5952, mass > 0.0f, "Cannot calculate mass properties with zero mass or less.");
    if (mass <= 0.0f)
    {
        return HK_FAILURE;
    }
    if (count < 1)
    {
        return HK_FAILURE;
    }

    hkStridedVertices input;
    input.m_numVertices = count;
    input.m_striding = stride;
    input.m_vertices = vertices;
    computeConvexHullMassProperties(input, 0.0f, result);
    result.scaleToMass(mass);
    return HK_SUCCESS;
}

void hkpInertiaTensorComputer::computeShapeVolumeMassProperties(hkpShape const * shape, float mass, hkpMassProperties & result)
{
#line 974
    HK_ASSERT2(0x4eaa489f, shape != HK_NULL, "shape is NULL in computeShapeVolumeMassProperties()!");
    hkpMassElement element;
    element.m_properties.m_centerOfMass.setZero4();
    element.m_properties.m_inertiaTensor.setZero();
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_volume = 0.0f;
    element.m_transform.setIdentity();
    float thickness = 0.0f;
    computeRecursiveShapeVolumeMassProperties(shape, element.m_transform, thickness, element.m_properties);
    if (element.m_properties.m_volume == 0.0f)
    {
#line 991
        HK_WARN(0x726807aa, "A shape with zero volume processed. Assuming minimum trinagle thickness of 0.01 and recalculating!");
        thickness = 0.01f;
        computeRecursiveShapeVolumeMassProperties(shape, element.m_transform, thickness, element.m_properties);
        if (element.m_properties.m_volume == 0.0f)
        {
#line 998
            HK_WARN(0x72680769, "Cannot call computeShapeVolumeMassProperties on a shape with no volume!");
            element.m_properties.m_centerOfMass.setZero4();
            element.m_properties.m_inertiaTensor.setZero();
            element.m_properties.m_mass = 0.0f;
            element.m_properties.m_volume = 0.0f;
            return;
        }
    }
    scaleMassProperties(mass / element.m_properties.m_volume, element.m_properties);
    result = element.m_properties;
}

void computeRecursiveShapeVolumeMassProperties(hkpShape const * shape, hkTransform const & transform,
    float thickness, hkpMassProperties & result)
{
    hkpMassProperties localProps;
#line 1024
    HK_ASSERT2(0x3639fff5, shape != HK_NULL, "Error: shape is NULL!");
    switch (shape->getType())
    {
    case HK_SHAPE_SPHERE:
    {
        hkpSphereShape const * sphere = static_cast<hkpSphereShape const *>(shape);
        hkpInertiaTensorComputer::computeSphereVolumeMassProperties(sphere->getRadius(), 1.0f, localProps);
        break;
    }
    case HK_SHAPE_BOX:
    {
        hkpBoxShape const * bPtr = static_cast<hkpBoxShape const *>(shape);
        hkVector4 radV;
        radV.setAll3(bPtr->getRadius());
        hkVector4 halfExtents(bPtr->getHalfExtents());
        halfExtents.add4(radV);
        hkpInertiaTensorComputer::computeBoxVolumeMassProperties(halfExtents, 1.0f, localProps);
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES:
    {
        hkpConvexVerticesShape const * conv = static_cast<hkpConvexVerticesShape const *>(shape);
        hkArray<hkVector4> vertices;
        conv->getOriginalVertices(vertices);
        hkpInertiaTensorComputer::computeConvexHullMassProperties(vertices, conv->getRadius(), localProps);
        if (localProps.m_volume <= 1.1920928955078125e-07f ||
            !localProps.m_centerOfMass.isOk3() || !localProps.m_inertiaTensor.isOk() || !localProps.m_inertiaTensor.isSymmetric(0.001f))
        {
#line 1068
            HK_REPORT("Invalid mass properties:");
#line 1069
            HK_REPORT("\tVolume: " << localProps.m_volume);
            hkStringBuf sbuf;
#line 1071
            HK_REPORT("\tCOM: " << hkVector4Util::toString3(localProps.m_centerOfMass, sbuf, ','));
#line 1072
            HK_REPORT("\tIx0: " << hkVector4Util::toString3(localProps.m_inertiaTensor.getColumn(0), sbuf, ','));
#line 1073
            HK_REPORT("\tIx1: " << hkVector4Util::toString3(localProps.m_inertiaTensor.getColumn(1), sbuf, ','));
#line 1074
            HK_REPORT("\tIx2: " << hkVector4Util::toString3(localProps.m_inertiaTensor.getColumn(2), sbuf, ','));
        }
        break;
    }
    case HK_SHAPE_TRIANGLE:
    {
        hkpTriangleShape const * tri = static_cast<hkpTriangleShape const *>(shape);
        hkVector4 v0(tri->getVertex(0));
        hkVector4 v1(tri->getVertex(1));
        hkVector4 v2(tri->getVertex(2));
        float t = hkMath::max2(tri->getRadius(), thickness);
        hkpInertiaTensorComputer::computeTriangleSurfaceMassProperties(v0, v1, v2, 1.0f, t, localProps);
        break;
    }
    case HK_SHAPE_MULTI_RAY:
    {
#line 1100
        HK_WARN(0x57ca2117, "HK_SHAPE_MULTI_RAY has no volume, mass properties ignored.\n");
        return;
    }
    case HK_SHAPE_BV:
    {
        hkpBvShape const * bv = static_cast<hkpBvShape const *>(shape);
        computeRecursiveShapeVolumeMassProperties(bv->getChildShape(), transform, thickness, result);
        return;
    }
    case HK_SHAPE_CONVEX_TRANSLATE:
    {
        hkpConvexTranslateShape const * tShape = static_cast<hkpConvexTranslateShape const *>(shape);
        hkTransform localTrans;
        localTrans.setIdentity();
        localTrans.setTranslation(tShape->getTranslation());
        hkTransform childTrans;
        childTrans.setMul(transform, localTrans);
        hkpShape const * child = tShape->getChildShape();
        computeRecursiveShapeVolumeMassProperties(child, childTrans, thickness, result);
        return;
    }
    case HK_SHAPE_CONVEX_TRANSFORM:
    {
        hkpConvexTransformShape const * chTr = static_cast<hkpConvexTransformShape const *>(shape);
        hkTransform childTrans;
        childTrans.setMul(transform, chTr->getTransform());
        hkpShape const * child = chTr->getChildShape();
        computeRecursiveShapeVolumeMassProperties(child, childTrans, thickness, result);
        return;
    }
    case HK_SHAPE_TRANSFORM:
    {
        hkpTransformShape const * chTr = static_cast<hkpTransformShape const *>(shape);
        hkTransform childTrans;
        childTrans.setMul(transform, chTr->getTransform());
        hkpShape const * child = chTr->getChildShape();
        computeRecursiveShapeVolumeMassProperties(child, childTrans, thickness, result);
        return;
    }
    case HK_SHAPE_MULTI_SPHERE:
    {
        hkpMultiSphereShape const * mSphere = static_cast<hkpMultiSphereShape const *>(shape);
        for (int i = 0; i < mSphere->getNumSpheres(); ++i)
        {
            hkTransform sphereTrans(transform);
            hkVector4 const & sphere = mSphere->getSpheres()[i];
            sphereTrans.getTranslation().setTransformedPos(sphereTrans, sphere);
            hkpSphereShape tmpSph(sphere(3));
            computeRecursiveShapeVolumeMassProperties(&tmpSph, sphereTrans, thickness, result);
        }
        return;
    }
    case HK_SHAPE_COLLECTION:
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_LIST:
    case HK_SHAPE_MOPP:
    case HK_SHAPE_EXTENDED_MESH:
    case HK_SHAPE_CONVEX_LIST:
    case HK_SHAPE_TRIANGLE_COLLECTION:
    {
        hkpShapeContainer const * container;
        hkpBvTreeShape const * bvt;
        if (shape->getType() == HK_SHAPE_BV_TREE || shape->getType() == HK_SHAPE_MOPP)
        {
            bvt = static_cast<hkpBvTreeShape const *>(shape);
            container = bvt->getContainer();
        }
        else
        {
            container = shape->getContainer();
        }
        hkpShapeBuffer buffer;
        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * child = container->getChildShape(key, buffer);
            if (child != HK_NULL)
            {
                computeRecursiveShapeVolumeMassProperties(child, transform, thickness, result);
            }
        }
        return;
    }
    case HK_SHAPE_PLANE:
    {
#line 1230
        HK_ASSERT2(0x3bfb9e62, 0, "Cannot compute mass properties of HK_SHAPE_PLANE.");
        break;
    }
    case HK_SHAPE_CAPSULE:
    {
        hkpCapsuleShape const * cap = static_cast<hkpCapsuleShape const *>(shape);
        hkpInertiaTensorComputer::computeCapsuleVolumeMassProperties(cap->getVertex(0), cap->getVertex(1), cap->getRadius(), 1.0f, localProps);
        break;
    }
    case HK_SHAPE_CYLINDER:
    {
        hkpCylinderShape const * cShape = static_cast<hkpCylinderShape const *>(shape);
        float radius = cShape->getRadius();
        hkVector4 v0(cShape->getVertex(0));
        hkVector4 v1(cShape->getVertex(1));
        hkVector4 axis;
        axis.setSub4(v1, v0);
        axis.normalize3();
        v0.subMul4(radius, axis);
        v1.addMul4(radius, axis);
        float cylinderRadius = cShape->getCylinderRadius() + radius;
        hkpInertiaTensorComputer::computeCylinderVolumeMassProperties(v0, v1, cylinderRadius, 1.0f, localProps);
        break;
    }
    default:
    {
#line 1266
        HK_WARN(0x7d6a631a, "Unknown shape type to compute mass properties of. Have you implemented a user shape but not yet implemented mass property calculation in hkpInertiaTensorComputer::computeRecursiveShapeVolumeMassProperties()?\n");
        return;
    }
    }

    if (localProps.m_volume == 0.0f)
    {
        return;
    }
    scaleMassProperties(localProps.m_volume / 1.0f, localProps);
    {
        hkInplaceArrayAligned16<hkpMassElement, 2> elements;
        hkpMassElement & elem0 = elements.expandOne();
        elem0.m_properties = result;
        elem0.m_transform.setIdentity();
        hkpMassElement & e0 = elements.expandOne();
        e0.m_properties = localProps;
        e0.m_transform = transform;
        hkpInertiaTensorComputer::combineMassProperties(elements, result);
    }
}

float hkInertiaTensorComputer_optimizeInertiasOfConstraintTreeInt(hkArray<hkpConstraintInstance const *> & constraints,
    hkpRigidBody * root, float inertiaFactor)
{
    hkInplaceArray<hkpConstraintInstance const *, 16> children;
    for (int i = constraints.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintInstance const * childConstraint = constraints[i];
        hkpRigidBody * child = HK_NULL;
        if (childConstraint->getRigidBodyA() == root)
        {
            child = childConstraint->getRigidBodyB();
        }
        else if (childConstraint->getRigidBodyB() == root)
        {
            child = childConstraint->getRigidBodyA();
        }
        if (child)
        {
            constraints.removeAt(i);
            children.pushBack(childConstraint);
        }
    }

    float childInertiaSum = 0.0f;
    float maxChild = 0.0f;
    for (int i = children.getSize() - 1; i >= 0; --i)
    {
        hkpConstraintInstance const * childConstraint = children[i];
        hkpRigidBody * child = childConstraint->getRigidBodyA() == root ? childConstraint->getRigidBodyB() : childConstraint->getRigidBodyA();
        float inertiaOfChild = hkInertiaTensorComputer_optimizeInertiasOfConstraintTreeInt(constraints, child, inertiaFactor);
        childInertiaSum += inertiaOfChild;
        maxChild = hkMath::max2(inertiaOfChild, maxChild);
    }

    if (root->isFixedOrKeyframed())
    {
        return 0.0f;
    }
    hkMatrix3 inertia;
    root->getInertiaLocal(inertia);
    float maxInertia = hkMath::max2(inertia(0, 0), hkMath::max2(inertia(1, 1), inertia(2, 2)));
    if (childInertiaSum == 0.0f)
    {
        return maxInertia;
    }
    float minValue = hkMath::min2(childInertiaSum, maxInertia * inertiaFactor);
    minValue = hkMath::max2(minValue, maxChild);
    inertia(0, 0) = hkMath::max2(inertia(0, 0), minValue);
    inertia(1, 1) = hkMath::max2(inertia(1, 1), minValue);
    inertia(2, 2) = hkMath::max2(inertia(2, 2), minValue);
    root->setInertiaLocal(inertia);
    float sumInertia = hkMath::min2(maxInertia * inertiaFactor, maxInertia + childInertiaSum);
    return hkMath::max2(sumInertia, minValue);
}

float hkMath::min2(float a, float b)
{
    return static_cast<float>(__fsel(a - b, b, a));
}

int hkVector4::getMajorAxis() const
{
    hkVector4 tmp;
    tmp.setAbs4(*this);
    return tmp(0) < tmp(1) ? (tmp(1) < tmp(2) ? 2 : 1) : (tmp(0) < tmp(2) ? 2 : 0);
}

void hkpMassProperties::scaleToMass(float mass)
{
#line 1979
    HK_ASSERT2(0xf032de12, m_mass > 0.0f, "Cannot scale the mass of a zero mass body");
    float factor = mass / m_mass;
    m_mass = mass;
    m_inertiaTensor.mul(factor);
}

void hkpMassProperties::scaleToDensity(float density)
{
    float mass = density * m_volume;
    scaleToMass(mass);
}

hkGeometry::hkGeometry()
{
}

hkQuaternion::hkQuaternion(hkVector4 const & axis, float angle)
{
    setAxisAngle(axis, angle);
}

hkStridedVertices::hkStridedVertices(hkArray<hkVector4> const & vertices)
{
    set(vertices);
}

void hkStridedVertices::set(hkArray<hkVector4> const & vertices)
{
    set(vertices.begin(), vertices.getSize());
}

hkVector4 const * hkpCylinderShape::getVertices() const
{
    return &m_vertexA;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Convex/Cylinder/hkpCylinderShape.inl"
hkVector4 const & hkpCylinderShape::getVertex(int i) const
{
#line 26
    HK_ASSERT2(0x5e57e9fc, i>=0 && i < 2, "A cylinder has only 2 vertices. getVertex() must be passed either 0 or 1. ");
    return getVertices()[i];
}
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Dynamics\\Inertia\\hkpInertiaTensorComputer.cpp"

hkVector4 const & hkTransform::getColumn(int column) const
{
    return reinterpret_cast<hkRotation const &>(m_rotation).getColumn(column);
}

hkVector4 & hkTransform::getColumn(int column)
{
    return reinterpret_cast<hkRotation &>(m_rotation).getColumn(column);
}
