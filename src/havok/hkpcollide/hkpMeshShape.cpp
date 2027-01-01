/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpTriangleUtil.h"
#include "havok/hkpcollide/hkpMeshMaterialClass.h"

extern float hkDefaultTriangleDegeneracyTolerance;
extern hkClass const hkpShapeCollectionClass;

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Deprecated\\Mesh\\hkpMeshShape.cpp"

hkpMeshShape::hkpMeshShape(float radius, int numBitsForSubpartIndex)
    : hkpShapeCollection(HK_SHAPE_TRIANGLE_COLLECTION, COLLECTION_MESH_SHAPE)
{
#line 27
    HK_WARN(0x1791c2c5, "Use of hkpMeshShape is deprecated. Please use hkpExtendedMeshShape.");
    m_scaling.setAll3(1.0f);
    m_radius = radius;
    m_weldingType = hkpWeldingUtility::WELDING_TYPE_NONE;

#line 35
    HK_ASSERT2(0x16aa7e0a, numBitsForSubpartIndex > 0 && numBitsForSubpartIndex < 32, "cinfo.m_numBitsForSubpartIndex must be greater than zero and less than 32.See comment in construction info for details on how this parameter is used.");
    m_numBitsForSubpartIndex = numBitsForSubpartIndex;
}

hkpMeshShape::hkpMeshShape(hkFinishLoadedObjectFlag flag)
    : hkpShapeCollection(flag), m_subparts(flag), m_weldingInfo(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_subparts.getSize(); ++i)
        {
            if (m_subparts[i].m_materialIndexStridingType == MATERIAL_INDICES_INVALID)
                m_subparts[i].m_materialIndexStridingType = MATERIAL_INDICES_INT8;
        }
        m_type = HK_SHAPE_TRIANGLE_COLLECTION;
        m_collectionType = COLLECTION_MESH_SHAPE;
    }
}

void hkpMeshShape::setWeldingInfo(hkpShapeKey key, short info)
{
    int triangleIndex = key & (0xffffffffu >> m_numBitsForSubpartIndex);
    int subPartIndex = key >> (32 - m_numBitsForSubpartIndex);
    Subpart const & part = m_subparts[subPartIndex];
#line 70
    HK_ASSERT2(0xc2749a04, part.m_indexBase, "Invalid mesh shape. First subpart has no elements/triangles.");
    int index = part.m_triangleOffset + triangleIndex;
#line 74
    HK_ASSERT2(0xa94b20c8, index >= 0 && index < m_weldingInfo.getSize(), "hkpMeshShape does not have a triangle at index" << index);
    m_weldingInfo[index] = info;
}

void hkpMeshShape::initWeldingInfo(hkpWeldingUtility::WeldingType type)
{
#line 80
    HK_ASSERT2(0x897654dd, m_subparts.getSize() != 0, "You must add subparts before calling computeWeldingInfo.");
    m_weldingType = type;
    if (type != hkpWeldingUtility::WELDING_TYPE_NONE)
    {
        if (m_weldingInfo.getSize() != 0)
#line 86
            HK_WARN(0x798d7651, "You are calling computeWeldingInfo more than once on a mesh.");
        int numTriangles = 0;
        for (int i = 0; i < m_subparts.getSize(); ++i)
        {
            m_subparts[i].m_triangleOffset = numTriangles;
            numTriangles += m_subparts[i].m_numTriangles;
        }
        m_weldingInfo.reserveExactly(numTriangles);
        m_weldingInfo.setSize(numTriangles);
    }
    else
        m_weldingInfo.clearAndDeallocate();
}

hkpShapeKey hkpMeshShape::getFirstKey() const
{
    if (m_subparts.getSize() == 0)
        return HK_INVALID_SHAPE_KEY;
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpShape const * shape = getChildShape(0, buffer);
    hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(shape);
    if (hkpTriangleUtil::isDegenerate(triangle->getVertices()[0], triangle->getVertices()[1], triangle->getVertices()[2], hkDefaultTriangleDegeneracyTolerance) == false)
        return 0;
    return getNextKey(0);
}

hkpShapeKey hkpMeshShape::getNextKey(hkpShapeKey oldKey) const
{
    unsigned int subpartIndex = oldKey >> (32 - m_numBitsForSubpartIndex);
    int triangleIndex = oldKey & (0xffffffffu >> m_numBitsForSubpartIndex);
    __declspec(align(16)) hkpShapeBuffer buffer;
    for (;;)
    {
        ++triangleIndex;
        if (triangleIndex >= m_subparts[subpartIndex].m_numTriangles)
        {
            ++subpartIndex;
            if (subpartIndex >= (unsigned int)m_subparts.getSize())
                return HK_INVALID_SHAPE_KEY;
            triangleIndex = 0;
        }
        hkpShapeKey newKey = (subpartIndex << (32 - m_numBitsForSubpartIndex)) | triangleIndex;
        hkpShape const * shape = getChildShape(newKey, buffer);
        hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(shape);
        if (hkpTriangleUtil::isDegenerate(triangle->getVertices()[0], triangle->getVertices()[1], triangle->getVertices()[2], hkDefaultTriangleDegeneracyTolerance) == false)
            return newKey;
    }
}

hkpShape const * hkpMeshShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    int triIndex = key & (0xffffffffu >> m_numBitsForSubpartIndex);
    int subpartId = key >> (32 - m_numBitsForSubpartIndex);
    Subpart const & part = m_subparts[subpartId];
#line 168
    HK_ASSERT2(0xad45bb32, part.m_indexBase, "Invalid mesh shape. First subpart has no elements/triangles.");

    float const * a = HK_NULL;
    float const * b = HK_NULL;
    float const * c = HK_NULL;
#line 175
    HK_ASSERT2(0x0978f756, part.m_flipAlternateTriangles == 0 || part.m_flipAlternateTriangles == 1, "m_flipAlternateTriangles must equal 0 or 1");
    int flip = triIndex & part.m_flipAlternateTriangles;
    if (part.m_stridingType == INDICES_INT16)
    {
        unsigned short const * indices = hkAddByteOffsetConst(static_cast<unsigned short const *>(part.m_indexBase), part.m_indexStriding * triIndex);
        a = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[0]);
        b = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1 + flip]);
        c = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1 + (flip ^ 1)]);
    }
    else
    {
        unsigned int const * indices = hkAddByteOffsetConst(static_cast<unsigned int const *>(part.m_indexBase), part.m_indexStriding * triIndex);
        a = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[0]);
        b = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1 + flip]);
        c = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1 + (flip ^ 1)]);
    }

    hkVector4 vertex0, vertex1, vertex2;
    vertex0.set(m_scaling(0) * a[0], m_scaling(1) * a[1], m_scaling(2) * a[2], 0.0f);
    vertex1.set(m_scaling(0) * b[0], m_scaling(1) * b[1], m_scaling(2) * b[2], 0.0f);
    vertex2.set(m_scaling(0) * c[0], m_scaling(1) * c[1], m_scaling(2) * c[2], 0.0f);
    unsigned short weldingInfo = m_weldingInfo.getSize() == 0 ? 0 : m_weldingInfo[part.m_triangleOffset + triIndex];
    if (!(sizeof( hkpTriangleShape ) <= HK_SHAPE_BUFFER_SIZE))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x73f97fa7, "sizeof( hkpTriangleShape ) <= HK_SHAPE_BUFFER_SIZE", __FILE_HAVOK__, 209))
            __debugbreak();
    }
    hkpTriangleShape * triangleShape = new (&buffer) hkpTriangleShape(m_radius, weldingInfo, m_weldingType);
    triangleShape->setVertex(0, vertex0);
    triangleShape->setVertex(1, vertex1);
    triangleShape->setVertex(2, vertex2);
    return triangleShape;
}

unsigned int hkpMeshShape::getCollisionFilterInfo(hkpShapeKey key) const
{
    hkpMeshMaterial const * material = getMeshMaterial(key);
    if (material)
        return material->m_filterInfo;
    else
        return 0;
}

void meshShape_addToAabb(hkAabb & bounds, hkTransform const & transform, float const * v, hkVector4 const & scaling)
{
    hkVector4 vertex, point;
    vertex.set(scaling(0) * v[0], scaling(1) * v[1], scaling(2) * v[2], 0.0f);
    point.setTransformedPos(transform, vertex);
    bounds.m_min.setMin4(bounds.m_min, point);
    bounds.m_max.setMax4(bounds.m_max, point);
}

void hkpMeshShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
#line 249
    HK_WARN_ONCE(0x1791c2c5, "Use of hkpMeshShape is deprecated. Please use hkpExtendedMeshShape.");
    bounds.m_min.set(3.40282e38f, 3.40282e38f, 3.40282e38f, 0.0f);
    bounds.m_max.set(-3.40282e38f, -3.40282e38f, -3.40282e38f, 0.0f);
    for (int i = 0; i < m_subparts.getSize(); ++i)
    {
        Subpart const & part = m_subparts[i];
#line 262
        HK_ASSERT2(0x6541f816, part.m_indexBase, "No indices provided in a subpart of a hkpMeshShape.");
        HK_ASSERT2(0x6541f817, part.m_vertexBase, "No vertices provided in a subpart of a hkpMeshShape.");
        for (int j = 0; j < part.m_numTriangles; ++j)
        {
            float const * a;
            float const * b;
            float const * c;
            if (part.m_stridingType == INDICES_INT16)
            {
                unsigned short const * indices = hkAddByteOffsetConst(static_cast<unsigned short const *>(part.m_indexBase), part.m_indexStriding * j);
                a = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[0]);
                b = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1]);
                c = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[2]);
            }
            else
            {
                unsigned int const * indices = hkAddByteOffsetConst(static_cast<unsigned int const *>(part.m_indexBase), part.m_indexStriding * j);
                a = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[0]);
                b = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[1]);
                c = hkAddByteOffsetConst(part.m_vertexBase, part.m_vertexStriding * indices[2]);
            }
            meshShape_addToAabb(bounds, transform, a, m_scaling);
            meshShape_addToAabb(bounds, transform, b, m_scaling);
            meshShape_addToAabb(bounds, transform, c, m_scaling);
        }
    }
    hkVector4 extent;
    extent.setAll(tolerance + m_radius);
    bounds.m_min.sub4(extent);
    bounds.m_max.add4(extent);
}

void hkpMeshShape::setScaling(hkVector4 const & scaling)
{
    m_scaling = scaling;
}

void hkpMeshShape::assertSubpartValidity(Subpart const & part)
{
#line 306
    HK_ASSERT2(0x68fb31d4, m_subparts.getSize() < ((1 << m_numBitsForSubpartIndex) - 1 ), "You are adding too many subparts for the mesh shape. You can change the number of bits usable for the subpart index by changing the m_numBitsForSubpartIndex in the mesh construction info.");
#line 308
    HK_ASSERT2(0x6541f716, part.m_vertexBase, "Subpart vertex base pointer is not set or null.");
#line 309
    HK_ASSERT2(0x426c5d43, part.m_vertexStriding >= 4, "Subpart vertex striding is not set or invalid (less than 4 bytes stride).");
#line 310
    HK_ASSERT2(0x2223ecab, part.m_numVertices > 0, "Subpart num vertices is not set or negative.");
#line 311
    HK_ASSERT2(0x5a93ebb6, part.m_indexBase, "Subpart index base pointer is not set or null.");
#line 313
    HK_ASSERT2(0x12131a31, ((part.m_stridingType == INDICES_INT16) || (part.m_stridingType == INDICES_INT32)), "Subpart index type is not set or out of range (16 or 32 bit only).");
#line 315
    HK_ASSERT2(0x492cb07c, part.m_indexStriding >= 2, "Subpart index striding pointer is not set or invalid (less than 2 bytes stride).");
#line 316
    HK_ASSERT2(0x53c3cd4f, part.m_numTriangles > 0, "Subpart num triangles is not set or negative.");
#line 317
    HK_ASSERT2(0xad5aae43, part.m_materialIndexBase == HK_NULL || part.m_materialIndexStridingType == MATERIAL_INDICES_INT8 || part.m_materialIndexStridingType == MATERIAL_INDICES_INT16, "Subpart materialIndexStridingType is not set or out of range (8 or 16 bit only).");
#line 323
    HK_ASSERT2(0x7b8c4c78, part.m_numTriangles-1 < (1<<(32-m_numBitsForSubpartIndex)), "There are only 32 bits available to index the sub-part and triangle in a hkpMeshShape. This subpart has too many triangles, attempts to index a triangle could overflow the available bits. Try decreasing the number of bits reserved for the sub-part index.");
}

void hkpMeshShape::addSubpart(Subpart const & part)
{
    assertSubpartValidity(part);
#line 329
    HK_ASSERT2(0x09fe8645, m_weldingInfo.getSize() == 0, "You must add all subparts prior to building welding information");
    Subpart & subpart = m_subparts.expandOne();
    subpart = part;
    if (!subpart.m_materialIndexBase)
    {
        subpart.m_numMaterials = 1;
        subpart.m_materialBase = reinterpret_cast<hkpMeshMaterial const *>(&hkVector4::getZero());
        subpart.m_materialIndexBase = &hkVector4::getZero();
    }
}

void hkpMeshShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("SubParts", m_subparts);
    hkpShapeCollection::calcContentStatistics(collector, &hkpShapeCollectionClass);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Deprecated/Mesh/hkpMeshShape.inl"

hkpMeshMaterial const * hkpMeshShape::getMeshMaterial(hkpShapeKey key) const
{
    int id = getMaterialIndex(key);
    if (id != -1)
    {
        int subPartIndex = key >> (32 - m_numBitsForSubpartIndex);
        Subpart const & part = m_subparts[subPartIndex];
#line 80
        HK_ASSERT2(0x26d359f1, id < part.m_numMaterials, "Your mesh references a material which does not exist");
        return hkAddByteOffsetConst(part.m_materialBase, part.m_materialStriding * id);
    }
    return HK_NULL;
}

int hkpMeshShape::getMaterialIndex(hkpShapeKey key) const
{
    int subPartIndex = key >> (32 - m_numBitsForSubpartIndex);
    Subpart const & part = m_subparts[subPartIndex];
    if (part.m_materialIndexBase)
    {
        int triangleIndex = key & (0xffffffffu >> m_numBitsForSubpartIndex);
#line 63
        HK_ASSERT2(0xad453fa2, part.m_materialIndexStridingType == MATERIAL_INDICES_INT8 || part.m_materialIndexStridingType == MATERIAL_INDICES_INT16, "Invalid hkpMeshShape::SubPart::m_materialIndexStridingType.");
        void const * ptr = hkAddByteOffsetConst(part.m_materialIndexBase, triangleIndex * part.m_materialIndexStriding);
        int matIndex = part.m_materialIndexStridingType == MATERIAL_INDICES_INT8 ? *static_cast<unsigned char const *>(ptr) : *static_cast<unsigned short const *>(ptr);
        return matIndex;
    }
    return -1;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpMeshShape@@6BhkpShapeContainer@@@"
// const hkpMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpMeshShape@@6BhkpShape@@@"
// const hkpMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpMeshShape@@6BhkpShape@@@"
// const hkpMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpMeshShape@@6BhkpShapeContainer@@@"

// public: hkpMeshShape::hkpMeshShape(float, int);
// public: hkpMeshShape::hkpMeshShape(class hkFinishLoadedObjectFlag);
// public: virtual void hkpMeshShape::setWeldingInfo(unsigned int, short);
// public: virtual void hkpMeshShape::initWeldingInfo(enum hkpWeldingUtility::WeldingType);
// public: virtual unsigned int hkpMeshShape::getFirstKey(void) const;
// public: virtual unsigned int hkpMeshShape::getNextKey(unsigned int) const;
// public: virtual class hkpShape const * hkpMeshShape::getChildShape(unsigned int, char (&)[512]) const;
// public: virtual unsigned int hkpMeshShape::getCollisionFilterInfo(unsigned int) const;
// public: virtual void hkpMeshShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// void meshShape_addToAabb(class hkAabb &, class hkTransform const &, float const *, class hkVector4const &);
// public: void hkpMeshShape::setScaling(class hkVector4const &);
// protected: void hkpMeshShape::assertSubpartValidity(struct hkpMeshShape::Subpart const &);
// public: virtual void hkpMeshShape::addSubpart(struct hkpMeshShape::Subpart const &);
// public: virtual void hkpMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// merged_83FC4060;
// public: class hkpMeshMaterial const * hkpMeshShape::getMeshMaterial(unsigned int) const;
// public: int hkpMeshShape::getMaterialIndex(unsigned int) const;
// public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<unsigned short, struct hkContainerHeapAllocator>::reserveExactly(int);
// public: hkArrayBase<struct hkpMeshShape::Subpart>::hkArrayBase<struct hkpMeshShape::Subpart>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpMeshShape::Subpart>::hkArrayBase<struct hkpMeshShape::Subpart>(void);
// public: void hkArrayBase<unsigned short>::_reserveExactly(class hkMemoryAllocator &, int);
// public: void hkStatisticsCollector::addArray<struct hkpMeshShape::Subpart>(char const *, class hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator> const &);
// public: struct hkpMeshShape::Subpart const * hkArrayBase<struct hkpMeshShape::Subpart>::begin(void) const;
// [thunk]: public: virtual void * hkpMeshShape::`vector deleting destructor'(unsigned int);

//public: hkpMeshShape::hkpMeshShape(float, int)
//{
//    mangled_ppc("??0hkpMeshShape@@QAA@MH@Z");
//};

//public: hkpMeshShape::hkpMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual void hkpMeshShape::setWeldingInfo(unsigned int, short)
//{
//    mangled_ppc("?setWeldingInfo@hkpMeshShape@@UAAXIF@Z");
//};

//public: virtual void hkpMeshShape::initWeldingInfo(enum hkpWeldingUtility::WeldingType)
//{
//    mangled_ppc("?initWeldingInfo@hkpMeshShape@@UAAXW4WeldingType@hkpWeldingUtility@@@Z");
//};

//public: virtual unsigned int hkpMeshShape::getFirstKey(void) const
//{
//    mangled_ppc("?getFirstKey@hkpMeshShape@@UBAIXZ");
//};

//public: virtual unsigned int hkpMeshShape::getNextKey(unsigned int) const
//{
//    mangled_ppc("?getNextKey@hkpMeshShape@@UBAII@Z");
//};

//public: virtual class hkpShape const * hkpMeshShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpMeshShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: virtual unsigned int hkpMeshShape::getCollisionFilterInfo(unsigned int) const
//{
//    mangled_ppc("?getCollisionFilterInfo@hkpMeshShape@@UBAII@Z");
//};

//public: virtual void hkpMeshShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpMeshShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//void meshShape_addToAabb(class hkAabb &, class hkTransform const &, float const *, class hkVector4const &)
//{
//    mangled_ppc("?meshShape_addToAabb@@YAXAAVhkAabb@@ABVhkTransform@@PBMABVhkVector4@@@Z");
//};

//public: void hkpMeshShape::setScaling(class hkVector4const &)
//{
//    mangled_ppc("?setScaling@hkpMeshShape@@QAAXABVhkVector4@@@Z");
//};

//protected: void hkpMeshShape::assertSubpartValidity(struct hkpMeshShape::Subpart const &)
//{
//    mangled_ppc("?assertSubpartValidity@hkpMeshShape@@IAAXABUSubpart@1@@Z");
//};

//public: virtual void hkpMeshShape::addSubpart(struct hkpMeshShape::Subpart const &)
//{
//    mangled_ppc("?addSubpart@hkpMeshShape@@UAAXABUSubpart@1@@Z");
//};

//public: virtual void hkpMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpMeshShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//merged_83FC4060
//{
//    mangled_ppc("merged_83FC4060");
//};

//public: class hkpMeshMaterial const * hkpMeshShape::getMeshMaterial(unsigned int) const
//{
//    mangled_ppc("?getMeshMaterial@hkpMeshShape@@QBAPBVhkpMeshMaterial@@I@Z");
//};

//public: int hkpMeshShape::getMaterialIndex(unsigned int) const
//{
//    mangled_ppc("?getMaterialIndex@hkpMeshShape@@QBAHI@Z");
//};

//public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<unsigned short, struct hkContainerHeapAllocator>::reserveExactly(int)
//{
//    mangled_ppc("?reserveExactly@?$hkArray@GUhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<struct hkpMeshShape::Subpart>::hkArrayBase<struct hkpMeshShape::Subpart>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@USubpart@hkpMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpMeshShape::Subpart>::hkArrayBase<struct hkpMeshShape::Subpart>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@USubpart@hkpMeshShape@@@@QAA@XZ");
//};

//public: void hkArrayBase<unsigned short>::_reserveExactly(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserveExactly@?$hkArrayBase@G@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkStatisticsCollector::addArray<struct hkpMeshShape::Subpart>(char const *, class hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@USubpart@hkpMeshShape@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkpMeshShape::Subpart const * hkArrayBase<struct hkpMeshShape::Subpart>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@USubpart@hkpMeshShape@@@@QBAPBUSubpart@hkpMeshShape@@XZ");
//};

//[thunk]: public: virtual void * hkpMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpMeshShape@@WBA@AAPAXI@Z");
//};

