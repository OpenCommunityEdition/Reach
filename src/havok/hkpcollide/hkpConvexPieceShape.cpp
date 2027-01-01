/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

#include "havok\hkpcollide\hkpConvexPieceShape.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Deprecated\\ConvexPieceMesh\\hkpConvexPieceShape.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpConvexPieceShape::hkpConvexPieceShape(float radius)
    : hkpConvexShape(HK_SHAPE_CONVEX_PIECE, radius)
{
#line 20
    HK_WARN(0x4d5b8621, "Use of hkpConvexPieceShape is deprecated. Please use an alternate shape.");
}

void hkpConvexPieceShape::getFirstVertex(hkVector4 & vertex) const
{
#line 25
    HK_ASSERT(0x2a5e3059, m_numVertices > 0);
    vertex = m_vertices[0];
}

void hkpConvexPieceShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & out) const
{
    out.m_min.setAll3(3.40282e38f);
    out.m_max.setAll3(-3.40282e38f);
    for (int i = 0; i < m_numVertices; ++i)
    {
        hkVector4 position;
        position._setTransformedPos(transform, m_vertices[i]);
        out.m_min.setMin4(out.m_min, position);
        out.m_max.setMax4(out.m_max, position);
    }
    hkVector4 margin;
    margin.setAll3(tolerance + m_radius);
    out.m_min.sub4(margin);
    out.m_max.add4(margin);
}

int hkpConvexPieceShape::getNumCollisionSpheresImpl() const
{
    return m_numVertices;
}

hkSphere const * hkpConvexPieceShape::getCollisionSpheresImpl(hkSphere * buffer) const
{
    hkSphere * sphere = buffer;
    for (int i = 0; i < m_numVertices; ++i)
    {
        sphere->setPositionAndRadius(m_vertices[i]);
        sphere->setRadius(m_radius);
        ++sphere;
    }
    return buffer;
}

void hkpConvexPieceShape::getSupportingVertexImpl(hkVector4 const & direction, hkpCdVertex & vertex) const
{
    __declspec(align(16)) hkpShapeBuffer buffer;
    {
        float maxDot = -3.40282e38f;
        int vertexId = 0;
        for (int i = 0; i < m_numDisplayShapeKeys; ++i)
        {
            hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(m_displayMesh->getChildShape(m_displayShapeKeys[i], buffer));
            hkpCdVertex support;
            triangle->getSupportingVertex(direction, support);
            float dot = support.dot3(direction);
            if (dot > maxDot)
            {
                maxDot = dot;
                vertex = support;
                vertexId = i * 3 + support.getId() / int(sizeof(hkVector4));
            }
        }
        vertex.setInt24W(vertexId);
    }
}

void hkpConvexPieceShape::convertVertexIdsToVerticesImpl(unsigned short const * ids, int count, hkpCdVertex * vertices) const
{
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (int i = count - 1; i >= 0; --i)
    {
        int vertexId = *ids;
        hkVector4 & vertex = *vertices;
#line 98
        HK_ASSERT(0xf03df445, vertexId < m_numDisplayShapeKeys*3);
        hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(m_displayMesh->getChildShape(m_displayShapeKeys[vertexId / 3], buffer));
        vertex = triangle->getVertex(vertexId % 3);
        vertex.setInt24W(vertexId);
        ++vertices;
        ++ids;
    }
}

hkBool hkpConvexPieceShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    HK_MONITOR_TIMER("TtrcConvxPiece");
    if (!m_numDisplayShapeKeys)
    {
#line 113
        HK_WARN(0x530ccd4f, "You are trying to raycast against a triangulated convex shape with no plane equations. Raycasting will always return no hit in this case.");
    }
    int hit = -1;
    output.changeLevel(1);
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (int i = 0; i < m_numDisplayShapeKeys; ++i)
    {
        if (input.m_rayShapeCollectionFilter &&
            !input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *m_displayMesh, *m_displayMesh, m_displayShapeKeys[i]))
            continue;
        hkpShape const * child = m_displayMesh->getChildShape(m_displayShapeKeys[i], buffer);
        if (child->castRay(input, output))
            hit = i;
    }
    output.changeLevel(-1);
    if (hit != -1)
        output.setKey(hit);
    HK_MONITOR_TIMER("Et");
    return hit != -1;
}

void hkpConvexPieceShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input,
    hkpCdBody const & parent, hkpRayHitCollector & collector) const
{
    HK_MONITOR_TIMER("TtrcConvxPiece");
    if (!m_numDisplayShapeKeys)
    {
#line 155
        HK_WARN(0x530ccd4f, "You are trying to raycast against a triangulated convex shape with no plane equations. Raycasting will always return no hit in this case.");
    }
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (int i = 0; i < m_numDisplayShapeKeys; ++i)
    {
        if (input.m_rayShapeCollectionFilter &&
            !input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *m_displayMesh, *m_displayMesh, m_displayShapeKeys[i]))
            continue;
        hkpShape const * child = m_displayMesh->getChildShape(m_displayShapeKeys[i], buffer);
        hkpCdBody body(&parent);
        body.setShape(child, i);
        child->castRayWithCollector(input, body, collector);
    }
    HK_MONITOR_TIMER("Et");
}

hkpShapeContainer const * hkpConvexPieceShape::getContainer() const
{
    return this;
}

hkpShapeKey hkpConvexPieceShape::getFirstKey() const
{
    return 0;
}

hkpShapeKey hkpConvexPieceShape::getNextKey(hkpShapeKey oldKey) const
{
    int key = oldKey + 1;
    return key < m_numDisplayShapeKeys ? key : HK_INVALID_SHAPE_KEY;
}

hkpShape const * hkpConvexPieceShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
#line 203
    HK_ASSERT(0x27c60c49, hkUlong(key) < hkUlong(m_numDisplayShapeKeys));
    return m_displayMesh->getChildShape(m_displayShapeKeys[key], buffer);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConvexPieceShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpConvexPieceShape@@6BhkpShapeContainer@@@"
// const hkpConvexPieceShape::`vftable'{for `hkpConvexShape'}; // "??_7hkpConvexPieceShape@@6BhkpConvexShape@@@"
// const hkpConvexPieceShape::`RTTI Complete Object Locator'{for `hkpConvexShape'}; // "??_R4hkpConvexPieceShape@@6BhkpConvexShape@@@"
// hkpConvexPieceShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexPieceShape@@8"
// hkpConvexPieceShape::`RTTI Base Class Array'; // "??_R2hkpConvexPieceShape@@8"
// hkpConvexPieceShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexPieceShape@@8"
// hkpShapeContainer::`RTTI Base Class Descriptor at (20, -1, 0, 77)'; // "??_R1BE@?0A@EN@hkpShapeContainer@@8"
// const hkpConvexPieceShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpConvexPieceShape@@6BhkpShapeContainer@@@"
// class hkpConvexPieceShape::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexPieceShape@@@8"

// public: hkpConvexPieceShape::hkpConvexPieceShape(float);
// public: virtual void hkpConvexPieceShape::getFirstVertex(class hkVector4&) const;
// public: virtual void hkpConvexPieceShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual int hkpConvexPieceShape::getNumCollisionSpheresImpl(void) const;
// public: virtual class hkSphere const * hkpConvexPieceShape::getCollisionSpheresImpl(class hkSphere *) const;
// public: virtual void hkpConvexPieceShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const;
// public: virtual void hkpConvexPieceShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const;
// public: virtual class hkBool hkpConvexPieceShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpConvexPieceShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual class hkpShapeContainer const * hkpConvexPieceShape::getContainer(void) const;
// public: virtual unsigned int hkpConvexPieceShape::getFirstKey(void) const;
// public: virtual unsigned int hkpConvexPieceShape::getNextKey(unsigned int) const;
// public: virtual class hkpShape const * hkpConvexPieceShape::getChildShape(unsigned int, char (&)[512]) const;
// merged_84006530;
// public: virtual hkpConvexPieceShape::~hkpConvexPieceShape(void);
// [thunk]: public: virtual void * hkpConvexPieceShape::`vector deleting destructor'(unsigned int);

//public: hkpConvexPieceShape::hkpConvexPieceShape(float)
//{
//    mangled_ppc("??0hkpConvexPieceShape@@QAA@M@Z");
//};

//public: virtual void hkpConvexPieceShape::getFirstVertex(class hkVector4&) const
//{
//    mangled_ppc("?getFirstVertex@hkpConvexPieceShape@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual void hkpConvexPieceShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpConvexPieceShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual int hkpConvexPieceShape::getNumCollisionSpheresImpl(void) const
//{
//    mangled_ppc("?getNumCollisionSpheresImpl@hkpConvexPieceShape@@UBAHXZ");
//};

//public: virtual class hkSphere const * hkpConvexPieceShape::getCollisionSpheresImpl(class hkSphere *) const
//{
//    mangled_ppc("?getCollisionSpheresImpl@hkpConvexPieceShape@@UBAPBVhkSphere@@PAV2@@Z");
//};

//public: virtual void hkpConvexPieceShape::getSupportingVertexImpl(class hkVector4const &, class hkpCdVertex &) const
//{
//    mangled_ppc("?getSupportingVertexImpl@hkpConvexPieceShape@@UBAXABVhkVector4@@AAVhkpCdVertex@@@Z");
//};

//public: virtual void hkpConvexPieceShape::convertVertexIdsToVerticesImpl(unsigned short const *, int, class hkpCdVertex *) const
//{
//    mangled_ppc("?convertVertexIdsToVerticesImpl@hkpConvexPieceShape@@UBAXPBGHPAVhkpCdVertex@@@Z");
//};

//public: virtual class hkBool hkpConvexPieceShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpConvexPieceShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpConvexPieceShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpConvexPieceShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpConvexPieceShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpConvexPieceShape@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: virtual unsigned int hkpConvexPieceShape::getFirstKey(void) const
//{
//    mangled_ppc("?getFirstKey@hkpConvexPieceShape@@UBAIXZ");
//};

//public: virtual unsigned int hkpConvexPieceShape::getNextKey(unsigned int) const
//{
//    mangled_ppc("?getNextKey@hkpConvexPieceShape@@UBAII@Z");
//};

//public: virtual class hkpShape const * hkpConvexPieceShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpConvexPieceShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//merged_84006530
//{
//    mangled_ppc("merged_84006530");
//};

//public: virtual hkpConvexPieceShape::~hkpConvexPieceShape(void)
//{
//    mangled_ppc("??1hkpConvexPieceShape@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpConvexPieceShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexPieceShape@@WBE@AAPAXI@Z");
//};

