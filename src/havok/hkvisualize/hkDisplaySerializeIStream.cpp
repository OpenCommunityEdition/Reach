#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkvisualize/hkDisplaySerializeIStream.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkvisualize/hkDisplayConvex.h"
#include "havok/hkvisualize/hkDisplaySphere.h"
#include "havok/hkvisualize/hkDisplayCapsule.h"
#include "havok/hkvisualize/hkDisplayCylinder.h"
#include "havok/hkvisualize/hkDisplayBox.h"
#include "havok/hkvisualize/hkDisplayAABB.h"
#include "havok/hkvisualize/hkDisplayCone.h"
#include "havok/hkvisualize/hkDisplaySemiCircle.h"
#include "havok/hkvisualize/hkDisplayPlane.h"

#define __FILE_HAVOK__ ".\\Serialize\\hkDisplaySerializeIStream.cpp"

hkDisplaySerializeIStream::hkDisplaySerializeIStream(hkStreamReader * stream)
    : hkIArchive(stream, true)
{
}

void hkDisplaySerializeIStream::readQuadVector4(hkVector4 & value)
{
    readArrayFloat32(&value(0), 3);
    value(3) = 0.0f;
}

void hkDisplaySerializeIStream::readTransform(hkTransform & objectTransform)
{
    hkVector4 translation;
    readArrayFloat32(&translation(0), 3);
    translation(3) = 1.0f;
    hkQuaternion rotation;
    readArrayFloat32(const_cast<float *>(&rotation(0)), 4);
    objectTransform.setTranslation(translation);
    objectTransform.setRotation(rotation);
}

void hkDisplaySerializeIStream::readTriangle(hkGeometry::Triangle & triangle)
{
    triangle.m_a = read32();
    triangle.m_b = read32();
    triangle.m_c = read32();
}

void hkDisplaySerializeIStream::readGeometry(hkGeometry & geometry)
{
    {
        int numVertices = read32();
        for (int i = 0; i < numVertices; ++i)
            readQuadVector4(*geometry.m_vertices.expandBy(1));
    }
    {
        int numTriangles = read32();
        for (int i = 0; i < numTriangles; ++i)
            readTriangle(*geometry.m_triangles.expandBy(1));
    }
}

void hkDisplaySerializeIStream::readDisplayGeometry(hkDisplayGeometry * & geometry)
{
    signed char type = read8();
    hkDisplayGeometryType geomType = static_cast<hkDisplayGeometryType>(type);
    hkTransform objectTransform;
    switch (geomType)
    {
    case HK_DISPLAY_CONVEX:
    {
        readTransform(objectTransform);
        hkGeometry * mesh = new hkGeometry;
        readGeometry(*mesh);
        geometry = new hkDisplayConvex(mesh);
        geometry->getTransform() = objectTransform;
        break;
    }
    case HK_DISPLAY_SPHERE:
    {
        readTransform(objectTransform);
        float radius = readFloat32();
        hkVector4 center;
        readQuadVector4(center);
        hkSphere sphere(center, radius);
        int xRes = read32();
        int yRes = read32();
        geometry = new hkDisplaySphere(sphere, xRes, yRes);
        geometry->getTransform() = objectTransform;
        break;
    }
    case HK_DISPLAY_CAPSULE:
    {
        readTransform(objectTransform);
        float radius = readFloat32();
        hkVector4 top, bottom;
        readQuadVector4(top);
        readQuadVector4(bottom);
        int numSides = read32();
        int numHeightSamples = read32();
        geometry = new hkDisplayCapsule(top, bottom, radius, numSides, numHeightSamples);
        geometry->getTransform() = objectTransform;
        break;
    }
    case HK_DISPLAY_CYLINDER:
    {
        readTransform(objectTransform);
        float radius = readFloat32();
        hkVector4 top, bottom;
        readQuadVector4(top);
        readQuadVector4(bottom);
        int numSides = read32();
        int numHeightSamples = read32();
        geometry = new hkDisplayCylinder(top, bottom, radius, numSides, numHeightSamples);
        geometry->getTransform() = objectTransform;
        break;
    }
    case HK_DISPLAY_BOX:
    {
        readTransform(objectTransform);
        hkVector4 halfExtents;
        readQuadVector4(halfExtents);
        geometry = new hkDisplayBox(halfExtents);
        geometry->getTransform() = objectTransform;
        break;
    }
    case HK_DISPLAY_AABB:
    {
        hkVector4 minExtent, maxExtent;
        readQuadVector4(minExtent);
        readQuadVector4(maxExtent);
        geometry = new hkDisplayAABB(minExtent, maxExtent);
        break;
    }
    case HK_DISPLAY_CONE:
    {
        hkVector4 position, axis;
        readQuadVector4(position);
        readQuadVector4(axis);
        float angle = readFloat32();
        float height = readFloat32();
        int numSegments = read32();
        geometry = new hkDisplayCone(angle, height, numSegments, axis, position);
        break;
    }
    case HK_DISPLAY_SEMICIRCLE:
    {
        hkVector4 center, normal, perp;
        readQuadVector4(center);
        readQuadVector4(normal);
        readQuadVector4(perp);
        float radius = readFloat32();
        float thetaMin = readFloat32();
        float thetaMax = readFloat32();
        int numSegments = read32();
        geometry = new hkDisplaySemiCircle(center, normal, perp, thetaMin, thetaMax, radius, numSegments);
        break;
    }
    case HK_DISPLAY_PLANE:
    {
        hkVector4 center, normal, tangent;
        readQuadVector4(center);
        readQuadVector4(normal);
        readQuadVector4(tangent);
        float scale = readFloat32();
        hkVector4 extentVector;
        extentVector.setAll3(scale);
        geometry = new hkDisplayPlane(normal, tangent, center, extentVector);
        break;
    }
    default:
#line 246
        HK_ASSERT2(0x4739a00e, 0, "Display stream corrupt or unsupported display geometry revieved!");
    }
}

void hkDisplaySerializeIStream::operator delete(void * pointer)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, object->m_memSizeAndFlags);
}

signed char hkIArchive::read8()
{
    signed char value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}
