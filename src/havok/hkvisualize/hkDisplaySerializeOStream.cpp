#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkvisualize\hkDisplaySerializeOStream.h"

#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkvisualize/hkDisplaySphere.h"
#include "havok/hkvisualize/hkDisplayCapsule.h"
#include "havok/hkvisualize/hkDisplayCylinder.h"
#include "havok/hkvisualize/hkDisplayBox.h"
#include "havok/hkvisualize/hkDisplayAABB.h"
#include "havok/hkvisualize/hkDisplayCone.h"
#include "havok/hkvisualize/hkDisplaySemiCircle.h"
#include "havok/hkvisualize/hkDisplayPlane.h"

#define __FILE_HAVOK__ ".\\Serialize\\hkDisplaySerializeOStream.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkStreamWriter * stream)
    : hkOArchive(new hkBufferedStreamWriter(stream, 8192), true)
{
    m_stream->removeReference();
}

hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkArray<char> & buffer)
    : hkOArchive(buffer, true)
{
}

void hkDisplaySerializeOStream::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

void hkDisplaySerializeOStream::writeQuadVector4(hkVector4 const & value)
{
    writeArrayFloat32(&value(0), 3);
}

void hkDisplaySerializeOStream::writeTransform(hkTransform const & transform)
{
    hkVector4 position;
    reinterpret_cast<__vector4 &>(position) = reinterpret_cast<__vector4 const &>(transform.getTranslation());
    hkRotation rotation = transform.getRotation();
    hkQuaternion quaternion(rotation);
    writeArrayFloat32(&position(0), 3);
    writeArrayFloat32(&quaternion(0), 4);
}

void hkDisplaySerializeOStream::writeTriangle(hkGeometry::Triangle const & triangle)
{
    write32(triangle.m_a);
    write32(triangle.m_b);
    write32(triangle.m_c);
}

void hkDisplaySerializeOStream::writeGeometry(hkGeometry const & geometry)
{
    {
        int numVertices = geometry.m_vertices.getSize();
        write32(numVertices);
        for (int i = 0; i < numVertices; ++i)
            writeQuadVector4(geometry.m_vertices[i]);
    }
    {
        int numTriangles = geometry.m_triangles.getSize();
        write32(numTriangles);
        for (int i = 0; i < numTriangles; ++i)
            writeTriangle(geometry.m_triangles[i]);
    }
}

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkGeometry const & geometry)
{
    unsigned int vertexSize = 4 + 12 * geometry.m_vertices.getSize();
    unsigned int triangleSize = 4 + 12 * geometry.m_triangles.getSize();
    return vertexSize + triangleSize;
}

void hkDisplaySerializeOStream::writeDisplayGeometry(hkDisplayGeometry * dg)
{
    hkDisplayGeometryType type = dg->getType();
    write8(static_cast<signed char>(type));
    switch (type)
    {
    case HK_DISPLAY_CONVEX:
    {
        writeTransform(dg->getTransform());
#line 113
        HK_ASSERT2(0x65e14373, dg->getGeometry(), "A display geometry must have a valid geometry pointer!");
        hkGeometry * geometry = dg->getGeometry();
        writeGeometry(*geometry);
        break;
    }
    case HK_DISPLAY_SPHERE:
    {
        writeTransform(dg->getTransform());
        hkDisplaySphere * sphere = static_cast<hkDisplaySphere *>(dg);
        hkSphere shape;
        sphere->getSphere(shape);
        writeFloat32(shape.getRadius());
        writeQuadVector4(shape.getPosition());
        write32(sphere->getXRes());
        write32(sphere->getYRes());
        break;
    }
    case HK_DISPLAY_CAPSULE:
    {
        writeTransform(dg->getTransform());
        hkDisplayCapsule * shape = static_cast<hkDisplayCapsule *>(dg);
        writeFloat32(shape->getRadius());
        writeQuadVector4(shape->getTop());
        writeQuadVector4(shape->getBottom());
        write32(shape->getNumSides());
        write32(shape->getNumHeightSamples());
        break;
    }
    case HK_DISPLAY_CYLINDER:
    {
        writeTransform(dg->getTransform());
        hkDisplayCylinder * shape = static_cast<hkDisplayCylinder *>(dg);
        writeFloat32(shape->getRadius());
        writeQuadVector4(shape->getTop());
        writeQuadVector4(shape->getBottom());
        write32(shape->getNumSides());
        write32(shape->getNumHeightSamples());
        break;
    }
    case HK_DISPLAY_BOX:
    {
        writeTransform(dg->getTransform());
        hkDisplayBox * box = static_cast<hkDisplayBox *>(dg);
        writeQuadVector4(box->getHalfExtents());
        break;
    }
    case HK_DISPLAY_AABB:
    {
        hkDisplayAABB * bounds = static_cast<hkDisplayAABB *>(dg);
        writeQuadVector4(bounds->getMinExtent());
        writeQuadVector4(bounds->getMaxExtent());
        break;
    }
    case HK_DISPLAY_CONE:
    {
        hkDisplayCone * cone = static_cast<hkDisplayCone *>(dg);
        writeQuadVector4(cone->getPosition());
        writeQuadVector4(cone->getAxis());
        writeFloat32(cone->getAngle());
        writeFloat32(cone->getHeight());
        write32(cone->getNumSegments());
        break;
    }
    case HK_DISPLAY_SEMICIRCLE:
    {
        hkDisplaySemiCircle * arc = static_cast<hkDisplaySemiCircle *>(dg);
        writeQuadVector4(arc->getCenter());
        writeQuadVector4(arc->getNormal());
        writeQuadVector4(arc->getPerp());
        writeFloat32(arc->getRadius());
        writeFloat32(arc->getThetaMin());
        writeFloat32(arc->getThetaMax());
        write32(arc->getNumSegments());
        break;
    }
    case HK_DISPLAY_PLANE:
    {
        hkDisplayPlane * plane = static_cast<hkDisplayPlane *>(dg);
        writeQuadVector4(plane->getCenter());
        writeQuadVector4(plane->getNormal());
        writeQuadVector4(plane->getPerpToNormal());
        writeFloat32(plane->getExtents()(0));
        break;
    }
    default:
#line 207
        HK_ASSERT2(0x71315d69, 0, "Display stream corrupt or unsupported display geometry cannot serialize!");
    }
}

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkDisplayGeometry * dg)
{
    hkDisplayGeometryType type = dg->getType();
    unsigned int totalSize = 1;
    switch (type)
    {
    case HK_DISPLAY_CONVEX:
    {
        totalSize += 28;
        hkGeometry * geometry = dg->getGeometry();
        totalSize += computeBytesRequired(*geometry);
        break;
    }
    case HK_DISPLAY_SPHERE:
        totalSize += 28;
        totalSize += 24;
        break;
    case HK_DISPLAY_CAPSULE:
        totalSize += 28;
        totalSize += 36;
        break;
    case HK_DISPLAY_CYLINDER:
        totalSize += 28;
        totalSize += 36;
        break;
    case HK_DISPLAY_BOX:
        totalSize += 28;
        totalSize += 12;
        break;
    case HK_DISPLAY_AABB:
        totalSize += 24;
        break;
    case HK_DISPLAY_CONE:
        totalSize += 36;
        break;
    case HK_DISPLAY_SEMICIRCLE:
        totalSize += 52;
        break;
    case HK_DISPLAY_PLANE:
        totalSize += 40;
        break;
    default:
#line 322
        HK_ASSERT2(0x71315d69, 0, "Display stream corrupt or unsupported display geometry cannot serialize!");
    }
    return totalSize;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDisplaySerializeOStream::`RTTI Complete Object Locator'; // "??_R4hkDisplaySerializeOStream@@6B@"
// hkDisplaySerializeOStream::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplaySerializeOStream@@8"
// hkDisplaySerializeOStream::`RTTI Base Class Array'; // "??_R2hkDisplaySerializeOStream@@8"
// hkDisplaySerializeOStream::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplaySerializeOStream@@8"
// class hkDisplaySerializeOStream::`RTTI Type Descriptor'; // "??_R0?AVhkDisplaySerializeOStream@@@8"

// public: hkDisplaySerializeOStream::hkDisplaySerializeOStream(class hkStreamWriter *);
// public: hkDisplaySerializeOStream::hkDisplaySerializeOStream(class hkArray<char, struct hkContainerHeapAllocator> &);
// public: void hkDisplaySerializeOStream::writeQuadVector4(class hkVector4const &);
// public: void hkDisplaySerializeOStream::writeTransform(class hkTransform const &);
// public: void hkDisplaySerializeOStream::writeTriangle(struct hkGeometry::Triangle const &);
// public: void hkDisplaySerializeOStream::writeGeometry(struct hkGeometry const &);
// public: static unsigned int hkDisplaySerializeOStream::computeBytesRequired(struct hkGeometry const &);
// public: void hkDisplaySerializeOStream::writeDisplayGeometry(class hkDisplayGeometry *);
// public: static unsigned int hkDisplaySerializeOStream::computeBytesRequired(class hkDisplayGeometry *);
// merged_84827020;
// public: static void hkDisplaySerializeOStream::operator delete(void *);
// public: void hkDisplaySphere::getSphere(class hkSphere &);
// public: int hkDisplaySphere::getXRes(void);
// public: int hkDisplaySphere::getYRes(void);
// public: class hkVector4const & hkDisplayBox::getHalfExtents(void);
// public: class hkVector4const & hkDisplayCapsule::getTop(void);
// public: class hkVector4const & hkDisplayCapsule::getBottom(void);
// public: float hkDisplayCapsule::getRadius(void);
// public: int hkDisplayCapsule::getNumHeightSamples(void);
// public: int hkDisplayCapsule::getNumSides(void);
// public: class hkVector4const & hkDisplayCylinder::getTop(void);
// public: class hkVector4const & hkDisplayCylinder::getBottom(void);
// public: float hkDisplayCylinder::getRadius(void);
// public: int hkDisplayCylinder::getNumHeightSamples(void);
// public: int hkDisplayCylinder::getNumSides(void);

//public: hkDisplaySerializeOStream::hkDisplaySerializeOStream(class hkStreamWriter *)
//{
//    mangled_ppc("??0hkDisplaySerializeOStream@@QAA@PAVhkStreamWriter@@@Z");
//};

//public: hkDisplaySerializeOStream::hkDisplaySerializeOStream(class hkArray<char, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("??0hkDisplaySerializeOStream@@QAA@AAV?$hkArray@DUhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkDisplaySerializeOStream::writeQuadVector4(class hkVector4const &)
//{
//    mangled_ppc("?writeQuadVector4@hkDisplaySerializeOStream@@QAAXABVhkVector4@@@Z");
//};

//public: void hkDisplaySerializeOStream::writeTransform(class hkTransform const &)
//{
//    mangled_ppc("?writeTransform@hkDisplaySerializeOStream@@QAAXABVhkTransform@@@Z");
//};

//public: void hkDisplaySerializeOStream::writeTriangle(struct hkGeometry::Triangle const &)
//{
//    mangled_ppc("?writeTriangle@hkDisplaySerializeOStream@@QAAXABUTriangle@hkGeometry@@@Z");
//};

//public: void hkDisplaySerializeOStream::writeGeometry(struct hkGeometry const &)
//{
//    mangled_ppc("?writeGeometry@hkDisplaySerializeOStream@@QAAXABUhkGeometry@@@Z");
//};

//public: static unsigned int hkDisplaySerializeOStream::computeBytesRequired(struct hkGeometry const &)
//{
//    mangled_ppc("?computeBytesRequired@hkDisplaySerializeOStream@@SAIABUhkGeometry@@@Z");
//};

//public: void hkDisplaySerializeOStream::writeDisplayGeometry(class hkDisplayGeometry *)
//{
//    mangled_ppc("?writeDisplayGeometry@hkDisplaySerializeOStream@@QAAXPAVhkDisplayGeometry@@@Z");
//};

//public: static unsigned int hkDisplaySerializeOStream::computeBytesRequired(class hkDisplayGeometry *)
//{
//    mangled_ppc("?computeBytesRequired@hkDisplaySerializeOStream@@SAIPAVhkDisplayGeometry@@@Z");
//};

//merged_84827020
//{
//    mangled_ppc("merged_84827020");
//};

//public: static void hkDisplaySerializeOStream::operator delete(void *)
//{
//    mangled_ppc("??3hkDisplaySerializeOStream@@SAXPAX@Z");
//};

//public: void hkDisplaySphere::getSphere(class hkSphere &)
//{
//    mangled_ppc("?getSphere@hkDisplaySphere@@QAAXAAVhkSphere@@@Z");
//};

//public: int hkDisplaySphere::getXRes(void)
//{
//    mangled_ppc("?getXRes@hkDisplaySphere@@QAAHXZ");
//};

//public: int hkDisplaySphere::getYRes(void)
//{
//    mangled_ppc("?getYRes@hkDisplaySphere@@QAAHXZ");
//};

//public: class hkVector4const & hkDisplayBox::getHalfExtents(void)
//{
//    mangled_ppc("?getHalfExtents@hkDisplayBox@@QAAABVhkVector4@@XZ");
//};

//public: class hkVector4const & hkDisplayCapsule::getTop(void)
//{
//    mangled_ppc("?getTop@hkDisplayCapsule@@QAAABVhkVector4@@XZ");
//};

//public: class hkVector4const & hkDisplayCapsule::getBottom(void)
//{
//    mangled_ppc("?getBottom@hkDisplayCapsule@@QAAABVhkVector4@@XZ");
//};

//public: float hkDisplayCapsule::getRadius(void)
//{
//    mangled_ppc("?getRadius@hkDisplayCapsule@@QAAMXZ");
//};

//public: int hkDisplayCapsule::getNumHeightSamples(void)
//{
//    mangled_ppc("?getNumHeightSamples@hkDisplayCapsule@@QAAHXZ");
//};

//public: int hkDisplayCapsule::getNumSides(void)
//{
//    mangled_ppc("?getNumSides@hkDisplayCapsule@@QAAHXZ");
//};

//public: class hkVector4const & hkDisplayCylinder::getTop(void)
//{
//    mangled_ppc("?getTop@hkDisplayCylinder@@QAAABVhkVector4@@XZ");
//};

//public: class hkVector4const & hkDisplayCylinder::getBottom(void)
//{
//    mangled_ppc("?getBottom@hkDisplayCylinder@@QAAABVhkVector4@@XZ");
//};

//public: float hkDisplayCylinder::getRadius(void)
//{
//    mangled_ppc("?getRadius@hkDisplayCylinder@@QAAMXZ");
//};

//public: int hkDisplayCylinder::getNumHeightSamples(void)
//{
//    mangled_ppc("?getNumHeightSamples@hkDisplayCylinder@@QAAHXZ");
//};

//public: int hkDisplayCylinder::getNumSides(void)
//{
//    mangled_ppc("?getNumSides@hkDisplayCylinder@@QAAHXZ");
//};
