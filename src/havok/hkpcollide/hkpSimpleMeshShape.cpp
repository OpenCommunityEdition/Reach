/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpSimpleMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpTriangleUtil.h"

extern float hkDefaultTriangleDegeneracyTolerance;

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Compound\\Collection\\SimpleMesh\\hkpSimpleMeshShape.cpp"

hkpSimpleMeshShape::hkpSimpleMeshShape(float radius)
    : hkpShapeCollection(HK_SHAPE_TRIANGLE_COLLECTION, COLLECTION_SIMPLE_MESH), m_radius(radius)
{
    m_weldingType = hkpWeldingUtility::WELDING_TYPE_NONE;
}

void hkpSimpleMeshShape::setWeldingInfo(hkpShapeKey key, short info)
{
    int index = key;
#line 28
    HK_ASSERT2(0x3b082fa1, index >= 0 && index < m_triangles.getSize(), "hkpSimpleMeshShape does not have a triangle at index" << index);
    m_triangles[index].m_weldingInfo = info;
}

void hkpSimpleMeshShape::initWeldingInfo(hkpWeldingUtility::WeldingType type)
{
    m_weldingType = type;
}

void hkpSimpleMeshShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    bounds.m_min.set(3.40282e38f, 3.40282e38f, 3.40282e38f, 0.0f);
    bounds.m_max.set(-3.40282e38f, -3.40282e38f, -3.40282e38f, 0.0f);
    for (int i = 0; i < m_vertices.getSize(); ++i)
    {
        hkVector4 const & vertex = m_vertices[i];
        hkVector4 point;
        point.setTransformedPos(transform, vertex);
        bounds.m_min.setMin4(bounds.m_min, point);
        bounds.m_max.setMax4(bounds.m_max, point);
    }
    hkVector4 extent;
    extent.setAll(tolerance + m_radius);
    bounds.m_min.sub4(extent);
    bounds.m_max.add4(extent);
}

hkpShape const * hkpSimpleMeshShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    int index = key;
#line 65
    HK_ASSERT2(0x593f7a2f, index >= 0 && index < m_triangles.getSize(), "hkpShapeKey invalid");
    hkpTriangleShape * triangleShape = new (&buffer) hkpTriangleShape(m_radius, m_triangles[index].m_weldingInfo, m_weldingType);
    enum { flipWinding = false };
    if (!flipWinding)
    {
        triangleShape->setVertex(0, m_vertices[m_triangles[index].m_a]);
        triangleShape->setVertex(1, m_vertices[m_triangles[index].m_b]);
        triangleShape->setVertex(2, m_vertices[m_triangles[index].m_c]);
    }
    else
    {
        triangleShape->setVertex(2, m_vertices[m_triangles[index].m_a]);
        triangleShape->setVertex(1, m_vertices[m_triangles[index].m_b]);
        triangleShape->setVertex(0, m_vertices[m_triangles[index].m_c]);
    }
    return triangleShape;
}

hkpShapeKey hkpSimpleMeshShape::getFirstKey() const
{
    for (int i = 0; i < m_triangles.getSize(); ++i)
    {
        if (hkpTriangleUtil::isDegenerate(m_vertices[m_triangles[i].m_a], m_vertices[m_triangles[i].m_b],
            m_vertices[m_triangles[i].m_c], hkDefaultTriangleDegeneracyTolerance) == false)
            return i;
    }
    return HK_INVALID_SHAPE_KEY;
}

hkpShapeKey hkpSimpleMeshShape::getNextKey(hkpShapeKey oldKey) const
{
    for (int i = oldKey + 1; i < m_triangles.getSize(); ++i)
    {
        if (hkpTriangleUtil::isDegenerate(m_vertices[m_triangles[i].m_a], m_vertices[m_triangles[i].m_b],
            m_vertices[m_triangles[i].m_c], hkDefaultTriangleDegeneracyTolerance) == false)
            return i;
    }
    return HK_INVALID_SHAPE_KEY;
}

void hkpSimpleMeshShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("Vertices", m_vertices);
    collector->addArray("Triangles", m_triangles);
    collector->addArray("MaterialIds", m_materialIndices);
    hkpShapeCollection::calcContentStatistics(collector, &hkpShapeCollectionClass);
}

hkpTriangleShape::hkpTriangleShape(float radius, unsigned short weldingInfo, hkpWeldingUtility::WeldingType type)
    : hkpConvexShape(HK_SHAPE_TRIANGLE, radius)
{
    setWeldingInfo(weldingInfo);
    setWeldingType(type);
    m_extrusion.setZero4();
    m_isExtruded = 0;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Convex/Triangle/hkpTriangleShape.inl"

void hkpTriangleShape::setVertex(int i, hkVector4 const & value)
{
#line 74
    HK_ASSERT2(0x18d4155c, i>=0 && i < 3, "A triangle has only 3 vertices");
    (&m_vertexA)[i] = value;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpSimpleMeshShape::hkpSimpleMeshShape(float);
// public: virtual void hkpSimpleMeshShape::setWeldingInfo(unsigned int, short);
// public: virtual void hkpSimpleMeshShape::initWeldingInfo(enum hkpWeldingUtility::WeldingType);
// public: virtual void hkpSimpleMeshShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual class hkpShape const * hkpSimpleMeshShape::getChildShape(unsigned int, char (&)[512]) const;
// public: virtual unsigned int hkpSimpleMeshShape::getFirstKey(void) const;
// public: virtual unsigned int hkpSimpleMeshShape::getNextKey(unsigned int) const;
// public: virtual void hkpSimpleMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: hkpTriangleShape::hkpTriangleShape(float, unsigned short, enum hkpWeldingUtility::WeldingType);
// public: void hkpTriangleShape::setVertex(int, class hkVector4const &);
// public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::hkArrayBase<struct hkpSimpleMeshShape::Triangle>(void);
// public: struct hkpSimpleMeshShape::Triangle const & hkArrayBase<struct hkpSimpleMeshShape::Triangle>::operator[](int) const;
// public: struct hkpSimpleMeshShape::Triangle & hkArrayBase<struct hkpSimpleMeshShape::Triangle>::operator[](int);
// public: int hkArrayBase<struct hkpSimpleMeshShape::Triangle>::getSize(void) const;
// public: void hkStatisticsCollector::addArray<class hkVector4>(char const *, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &);
// public: void hkStatisticsCollector::addArray<struct hkpSimpleMeshShape::Triangle>(char const *, class hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator> const &);
// public: void hkStatisticsCollector::addArray<unsigned char>(char const *, class hkArray<unsigned char, struct hkContainerHeapAllocator> const &);
// public: struct hkpSimpleMeshShape::Triangle const * hkArrayBase<struct hkpSimpleMeshShape::Triangle>::begin(void) const;

//public: hkpSimpleMeshShape::hkpSimpleMeshShape(float)
//{
//    mangled_ppc("??0hkpSimpleMeshShape@@QAA@M@Z");
//};

//public: virtual void hkpSimpleMeshShape::setWeldingInfo(unsigned int, short)
//{
//    mangled_ppc("?setWeldingInfo@hkpSimpleMeshShape@@UAAXIF@Z");
//};

//public: virtual void hkpSimpleMeshShape::initWeldingInfo(enum hkpWeldingUtility::WeldingType)
//{
//    mangled_ppc("?initWeldingInfo@hkpSimpleMeshShape@@UAAXW4WeldingType@hkpWeldingUtility@@@Z");
//};

//public: virtual void hkpSimpleMeshShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpSimpleMeshShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual class hkpShape const * hkpSimpleMeshShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpSimpleMeshShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: virtual unsigned int hkpSimpleMeshShape::getFirstKey(void) const
//{
//    mangled_ppc("?getFirstKey@hkpSimpleMeshShape@@UBAIXZ");
//};

//public: virtual unsigned int hkpSimpleMeshShape::getNextKey(unsigned int) const
//{
//    mangled_ppc("?getNextKey@hkpSimpleMeshShape@@UBAII@Z");
//};

//public: virtual void hkpSimpleMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpSimpleMeshShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: hkpTriangleShape::hkpTriangleShape(float, unsigned short, enum hkpWeldingUtility::WeldingType)
//{
//    mangled_ppc("??0hkpTriangleShape@@QAA@MGW4WeldingType@hkpWeldingUtility@@@Z");
//};

//public: void hkpTriangleShape::setVertex(int, class hkVector4const &)
//{
//    mangled_ppc("?setVertex@hkpTriangleShape@@QAAXHABVhkVector4@@@Z");
//};

//public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UTriangle@hkpSimpleMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::hkArrayBase<struct hkpSimpleMeshShape::Triangle>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAA@XZ");
//};

//public: struct hkpSimpleMeshShape::Triangle const & hkArrayBase<struct hkpSimpleMeshShape::Triangle>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QBAABUTriangle@hkpSimpleMeshShape@@H@Z");
//};

//public: struct hkpSimpleMeshShape::Triangle & hkArrayBase<struct hkpSimpleMeshShape::Triangle>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAAAAUTriangle@hkpSimpleMeshShape@@H@Z");
//};

//public: int hkArrayBase<struct hkpSimpleMeshShape::Triangle>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QBAHXZ");
//};

//public: void hkStatisticsCollector::addArray<class hkVector4>(char const *, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@VhkVector4@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkStatisticsCollector::addArray<struct hkpSimpleMeshShape::Triangle>(char const *, class hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@UTriangle@hkpSimpleMeshShape@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@UTriangle@hkpSimpleMeshShape@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkStatisticsCollector::addArray<unsigned char>(char const *, class hkArray<unsigned char, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@E@hkStatisticsCollector@@QAAXPBDABV?$hkArray@EUhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkpSimpleMeshShape::Triangle const * hkArrayBase<struct hkpSimpleMeshShape::Triangle>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QBAPBUTriangle@hkpSimpleMeshShape@@XZ");
//};

