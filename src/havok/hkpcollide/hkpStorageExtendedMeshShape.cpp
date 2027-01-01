/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpStorageExtendedMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkSceneData/hkxIndexBuffer.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpMeshMaterialClass.h"

#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpcollide/hkpNamedMeshMaterialClass.h"
#include "havok/hkpcollide/hkpStorageExtendedMeshShapeClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Compound\\Collection\\StorageExtendedMesh\\hkpStorageExtendedMeshShape.cpp"

hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_vertices(flag), m_indices8(flag), m_indices16(flag), m_indices32(flag),
      m_materialIndices(flag), m_materials(flag), m_namedMaterials(flag), m_materialIndices16(flag)
{
}

hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_materialIndices(flag), m_materials(flag), m_materialIndices16(flag)
{
}

hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(hkFinishLoadedObjectFlag flag)
    : hkpExtendedMeshShape(flag), m_meshstorage(flag), m_shapestorage(flag)
{
    if (flag.m_finishing)
    {
        int i;
        for (i = 0; i < m_trianglesSubparts.getSize(); ++i)
        {
            TrianglesSubpart & part = m_trianglesSubparts[i];
            new (m_meshstorage[i]) MeshSubpartStorage(flag);
            MeshSubpartStorage & data = *m_meshstorage[i];
            part.m_vertexBase = reinterpret_cast<float const *>(data.m_vertices.begin());
            if (part.m_stridingType == INDICES_INT8)
                part.m_indexBase = data.m_indices8.begin();
            else if (part.m_stridingType == INDICES_INT16)
                part.m_indexBase = data.m_indices16.begin();
            else
            {
#line 56
                HK_ASSERT2(0x12131a31, part.m_stridingType == INDICES_INT32, "Subpart index type is not set or out of range (8, 16, or 32 bit only).");
                part.m_indexBase = data.m_indices32.begin();
            }
            if (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
                part.m_materialIndexBase = data.m_materialIndices.begin();
            else
                part.m_materialIndexBase = data.m_materialIndices16.begin();
            if (data.m_namedMaterials.getSize())
                part.m_materialBase = data.m_namedMaterials.begin();
            else
                part.m_materialBase = data.m_materials.begin();
        }
        for (i = 0; i < m_shapesSubparts.getSize(); ++i)
        {
            ShapesSubpart & part = m_shapesSubparts[i];
            new (m_shapestorage[i]) ShapeSubpartStorage(flag);
            ShapeSubpartStorage & data = *m_shapestorage[i];
            if (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
                part.m_materialIndexBase = data.m_materialIndices.begin();
            else
                part.m_materialIndexBase = data.m_materialIndices16.begin();
            part.m_materialBase = data.m_materials.begin();
        }
    }
}

hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(float radius, int numBitsForSubpartIndex)
    : hkpExtendedMeshShape(radius, numBitsForSubpartIndex)
{
}

hkpStorageExtendedMeshShape::~hkpStorageExtendedMeshShape()
{
    for (int i = 0; i < m_meshstorage.getSize(); ++i)
        m_meshstorage[i]->removeReference();
    m_shapesSubparts.clear();
    for (int j = 0; j < m_shapestorage.getSize(); ++j)
        m_shapestorage[j]->removeReference();
}

hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(hkpExtendedMeshShape const * original)
    : hkpExtendedMeshShape(original->getRadius(), original->getNumBitsForSubpartIndex())
{
    m_scaling = original->m_scaling;
    m_userData = original->m_userData;
    m_disableWelding = original->m_disableWelding;
    int i;
    for (i = 0; i < original->getNumTrianglesSubparts(); ++i)
        addTrianglesSubpart(original->getTrianglesSubpartAt(i));
    for (i = 0; i < original->getNumShapesSubparts(); ++i)
        addShapesSubpart(original->getShapesSubpartAt(i));
    m_weldingInfo = original->m_weldingInfo;
    m_weldingType = original->m_weldingType;

    hkpShapeKey korig = original->getFirstKey();
    hkpShapeKey kthis = getFirstKey();
    for (;;)
    {
#line 168
        HK_ASSERT(0x2f720403, korig == kthis);
        if (korig == HK_INVALID_SHAPE_KEY)
            break;
        if (getSubpartType(korig) == SUBPART_TRIANGLES)
        {
            __declspec(align(16)) hkpShapeBuffer borig, bthis;
            hkpTriangleShape const * torig = static_cast<hkpTriangleShape const *>(original->getChildShape(korig, borig));
            hkpTriangleShape const * tthis = static_cast<hkpTriangleShape const *>(getChildShape(kthis, bthis));
            for (int j = 0; j < 3; ++j)
            {
#line 181
                HK_ASSERT(0x7ffdd20a, torig->getVertex(j).equals3( tthis->getVertex(j), 0 ));
            }
        }
        korig = original->getNextKey(korig);
        kthis = original->getNextKey(kthis);
    }
    recalcAabbExtents();
}

int numIndices(int stride, int numTriangles)
{
    switch (stride)
    {
    case 1: return numTriangles + 2;
    case 2: return numTriangles * 2 + 1;
    default: return numTriangles * 4;
    }
}

void hkpStorageExtendedMeshShape::addTrianglesSubpart(TrianglesSubpart const & partIn)
{
    assertTrianglesSubpartValidity(partIn);
    TrianglesSubpart & part = *expandOneTriangleSubparts();
    part = partIn;
    m_meshstorage.pushBack(new MeshSubpartStorage);
    MeshSubpartStorage & data = *m_meshstorage.back();
    {
        hkVector4 * dst = data.m_vertices.expandBy(partIn.m_numVertices);
        float const * src = partIn.m_vertexBase;
        for (int i = 0; i < partIn.m_numVertices; ++i)
        {
            dst->set(src[0], src[1], src[2], 0.0f);
            ++dst;
            src = hkAddByteOffsetConst(src, partIn.m_vertexStriding);
        }
        part.m_vertexBase = reinterpret_cast<float const *>(data.m_vertices.begin());
        part.m_vertexStriding = sizeof(hkVector4);
        part.m_numVertices = partIn.m_numVertices;
    }
    {
        void const * indexBase;
        if (partIn.m_stridingType == INDICES_INT8)
        {
            int stride = partIn.m_indexStriding / sizeof(unsigned char);
            part.m_indexStriding = (stride <= 2 ? stride : 4) * sizeof(unsigned char);
            int numStoredIndices = numIndices(stride, partIn.m_numTriangleShapes);
            unsigned char * dst = data.m_indices8.expandBy(numStoredIndices);
            hkString::memSet(dst, 0, numStoredIndices * sizeof(unsigned char));
            indexBase = dst;
            unsigned char const * src = static_cast<unsigned char const *>(partIn.m_indexBase);
            for (int i = 0; i < partIn.m_numTriangleShapes; ++i)
            {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst = hkAddByteOffset(dst, part.m_indexStriding);
                src = hkAddByteOffsetConst(src, partIn.m_indexStriding);
            }
        }
        else if (partIn.m_stridingType == INDICES_INT16)
        {
            int stride = partIn.m_indexStriding / sizeof(unsigned short);
            part.m_indexStriding = (stride <= 2 ? stride : 4) * sizeof(unsigned short);
            int numStoredIndices = numIndices(stride, partIn.m_numTriangleShapes);
            unsigned short * dst = data.m_indices16.expandBy(numStoredIndices);
            hkString::memSet(dst, 0, numStoredIndices * sizeof(unsigned short));
            indexBase = dst;
            unsigned short const * src = static_cast<unsigned short const *>(partIn.m_indexBase);
            for (int i = 0; i < partIn.m_numTriangleShapes; ++i)
            {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst = hkAddByteOffset(dst, part.m_indexStriding);
                src = hkAddByteOffsetConst(src, partIn.m_indexStriding);
            }
        }
        else
        {
#line 273
            HK_ASSERT2(0x12131a31, part.m_stridingType == INDICES_INT32, "Subpart index type is not set or out of range (8, 16, or 32 bit only).");
            int stride = partIn.m_indexStriding / sizeof(unsigned int);
            part.m_indexStriding = (stride <= 2 ? stride : 4) * sizeof(unsigned int);
            int numStoredIndices = numIndices(stride, partIn.m_numTriangleShapes);
            unsigned int * dst = data.m_indices32.expandBy(numStoredIndices);
            hkString::memSet(dst, 0, numStoredIndices * sizeof(unsigned int));
            indexBase = dst;
            unsigned int const * src = static_cast<unsigned int const *>(partIn.m_indexBase);
            for (int i = 0; i < partIn.m_numTriangleShapes; ++i)
            {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst = hkAddByteOffset(dst, part.m_indexStriding);
                src = hkAddByteOffsetConst(src, partIn.m_indexStriding);
            }
        }
        part.m_stridingType = partIn.m_stridingType;
        part.m_numTriangleShapes = partIn.m_numTriangleShapes;
        part.m_flipAlternateTriangles = partIn.m_flipAlternateTriangles;
        part.m_indexBase = indexBase;
    }

    part.m_materialIndexStridingType = partIn.m_materialIndexStridingType;
    if (partIn.m_materialIndexBase)
    {
        if (partIn.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                data.m_materialIndices.pushBack(*static_cast<unsigned char const *>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &data.m_materialIndices.back();
            }
            else
            {
                unsigned char * dst = data.m_materialIndices.expandBy(partIn.m_numTriangleShapes);
                part.m_materialIndexBase = dst;
                unsigned char const * src = static_cast<unsigned char const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangleShapes; ++i)
                {
                    dst[i] = *src;
                    src = hkAddByteOffsetConst(src, partIn.m_materialIndexStriding);
                }
            }
        }
        else
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                data.m_materialIndices16.pushBack(*static_cast<unsigned short const *>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &data.m_materialIndices16.back();
            }
            else
            {
                unsigned short * dst = data.m_materialIndices16.expandBy(partIn.m_numTriangleShapes);
                part.m_materialIndexBase = dst;
                unsigned short const * src = static_cast<unsigned short const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangleShapes; ++i)
                {
                    dst[i] = *src;
                    src = hkAddByteOffsetConst(src, partIn.m_materialIndexStriding);
                }
            }
        }

        part.m_materialIndexStriding = partIn.m_materialIndexStriding;
        if (part.m_materialIndexStriding)
        {
            switch (part.m_materialIndexStridingType)
            {
            case MATERIAL_INDICES_INT8: part.m_materialIndexStriding = sizeof(unsigned char); break;
            case MATERIAL_INDICES_INT16: part.m_materialIndexStriding = sizeof(unsigned short); break;
            default:
#line 352
                HK_ASSERT2(0xad45f3f3, 0, "hkpMeshShape::m_materialIndexType not properly specified.");
            }
        }
    }
    else
    {
        part.m_materialIndexBase = HK_NULL;
        part.m_materialIndexStriding = 0;
    }
    if (part.m_materialIndexBase)
    {
#line 366
        HK_ASSERT2(0xad87fb7b, partIn.m_materialBase, "Materials not defined for a hkpMeshShape::SubPart.");
        if (partIn.m_materialClass == &hkpNamedMeshMaterialClass)
        {
            hkpNamedMeshMaterial * dst = data.m_namedMaterials.expandBy(partIn.m_numMaterials);
            hkpMeshMaterial const * src = partIn.m_materialBase;
            for (int i = 0; i < partIn.m_numMaterials; ++i)
            {
                hkpNamedMeshMaterial * material = new (&dst[i]) hkpNamedMeshMaterial;
                hkpNamedMeshMaterial const * source = static_cast<hkpNamedMeshMaterial const *>(src);
                *material = *source;
                src = hkAddByteOffsetConst(src, partIn.m_materialStriding);
            }
            part.m_materialBase = data.m_namedMaterials.begin();
            if (partIn.m_materialStriding)
            {
                part.m_materialStriding = sizeof(hkpNamedMeshMaterial);
                part.m_numMaterials = partIn.m_numMaterials;
            }
            else
            {
                part.m_materialStriding = 0;
                part.m_numMaterials = 1;
            }
        }
        else
        {
            Material * dst = data.m_materials.expandBy(partIn.m_numMaterials);
            hkpMeshMaterial const * src = partIn.m_materialBase;
            for (int i = 0; i < partIn.m_numMaterials; ++i)
            {
                Material * material = new (&dst[i]) Material;
                if (partIn.m_materialClass == &hkpStorageExtendedMeshShapeMaterialClass)
                {
                    Material const * source = static_cast<Material const *>(src);
                    *material = *source;
                }
                else
                {
                    material->m_filterInfo = src->m_filterInfo;
                    material->m_friction = 1.0f;
                    material->m_restitution = 0.0f;
#line 415
                    HK_WARN_ONCE(0x75971a9c, "Only the m_filterInfo member is copied from the mesh material.");
                }
                src = hkAddByteOffsetConst(src, partIn.m_materialStriding);
            }
            part.m_materialBase = data.m_materials.begin();
            if (partIn.m_materialStriding)
            {
                part.m_materialStriding = sizeof(Material);
                part.m_numMaterials = partIn.m_numMaterials;
            }
            else
            {
                part.m_materialStriding = 0;
                part.m_numMaterials = 1;
            }
        }
    }
    assertTrianglesSubpartValidity(part);
    recalcAabbExtents();
    m_cachedNumChildShapes += _getNumChildShapesInTrianglesSubpart(part, m_trianglesSubparts.getSize() - 1);
}

int hkpStorageExtendedMeshShape::addShapesSubpart(ShapesSubpart const & partIn)
{
    assertShapesSubpartValidity(partIn);
    ShapesSubpart & part = *expandOneShapesSubparts();
    m_shapestorage.pushBack(new ShapeSubpartStorage);
    ShapeSubpartStorage & data = *m_shapestorage.back();
    part = partIn;
    part.m_materialIndexStridingType = partIn.m_materialIndexStridingType;
    if (partIn.m_materialIndexBase)
    {
        if (partIn.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                data.m_materialIndices.pushBack(*static_cast<unsigned char const *>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &data.m_materialIndices.back();
            }
            else
            {
                int numChildShapes = partIn.m_childShapes.getSize();
                unsigned char * dst = data.m_materialIndices.expandBy(numChildShapes);
                part.m_materialIndexBase = dst;
                unsigned char const * src = static_cast<unsigned char const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < numChildShapes; ++i)
                {
                    dst[i] = *src;
                    src = hkAddByteOffsetConst(src, partIn.m_materialIndexStriding);
                }
            }
        }
        else
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                data.m_materialIndices16.pushBack(*static_cast<unsigned short const *>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &data.m_materialIndices16.back();
            }
            else
            {
                int numChildShapes = partIn.m_childShapes.getSize();
                unsigned short * dst = data.m_materialIndices16.expandBy(numChildShapes);
                part.m_materialIndexBase = dst;
                unsigned short const * src = static_cast<unsigned short const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < numChildShapes; ++i)
                {
                    dst[i] = *src;
                    src = hkAddByteOffsetConst(src, partIn.m_materialIndexStriding);
                }
            }
        }

        part.m_materialIndexStriding = partIn.m_materialIndexStriding;
        if (part.m_materialIndexStriding)
        {
            switch (part.m_materialIndexStridingType)
            {
            case MATERIAL_INDICES_INT8: part.m_materialIndexStriding = sizeof(unsigned char); break;
            case MATERIAL_INDICES_INT16: part.m_materialIndexStriding = sizeof(unsigned short); break;
            default:
#line 513
                HK_ASSERT2(0xad45f3f3, 0, "hkpMeshShape::m_materialIndexType not properly specified.");
            }
        }
    }
    else
    {
        part.m_materialIndexBase = HK_NULL;
        part.m_materialIndexStriding = 0;
    }
    if (part.m_materialIndexBase)
    {
#line 528
        HK_ASSERT2(0xad87fb7b, partIn.m_materialBase, "Materials not defined for a hkpMeshShape::SubPart.");
        Material * dst = data.m_materials.expandBy(partIn.m_numMaterials);
        hkpMeshMaterial const * src = partIn.m_materialBase;
        for (int i = 0; i < partIn.m_numMaterials; ++i)
        {
            Material * material = new (&dst[i]) Material;
            if (partIn.m_materialClass == &hkpStorageExtendedMeshShapeMaterialClass)
            {
                Material const * source = static_cast<Material const *>(src);
                *material = *source;
            }
            else
            {
                material->m_filterInfo = src->m_filterInfo;
                material->m_friction = 1.0f;
                material->m_restitution = 0.0f;
#line 547
                HK_WARN_ONCE(0x75971a9b, "Only the m_filterInfo member is copied from the mesh material.");
            }
            src = hkAddByteOffsetConst(src, partIn.m_materialStriding);
        }
        if (partIn.m_materialStriding)
        {
            part.m_materialStriding = sizeof(Material);
            part.m_numMaterials = partIn.m_numMaterials;
        }
        else
        {
            part.m_materialStriding = 0;
            part.m_numMaterials = 1;
        }
        part.m_materialBase = data.m_materials.begin();
    }
    recalcAabbExtents();
    m_cachedNumChildShapes += _getNumChildShapesInShapesSubpart(part);
    return m_shapesSubparts.getSize() - 1;
}

void * hkpStorageExtendedMeshShape::MeshSubpartStorage::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return object;
}

void hkpStorageExtendedMeshShape::MeshSubpartStorage::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage()
{
}

hkpStorageExtendedMeshShape::MeshSubpartStorage::~MeshSubpartStorage()
{
}

void * hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return object;
}

void hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage()
{
}

hkpStorageExtendedMeshShape::ShapeSubpartStorage::~ShapeSubpartStorage()
{
}

void hkpExtendedMeshShape::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkHalf::hkHalf()
{
}

hkpNamedMeshMaterial::hkpNamedMeshMaterial()
    : m_name("Default")
{
    m_filterInfo = 0;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Compound/Collection/StorageExtendedMesh/hkpStorageExtendedMeshShape.h"

void * hkpStorageExtendedMeshShape::Material::operator new(unsigned int n, void * p)
{
#line 60
    HK_ASSERT(0x77bb90a1, n == sizeof(Material));
    return p;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Compound/Collection/ExtendedMeshShape/hkpExtendedMeshShape.inl"

int hkpExtendedMeshShape::getNumTrianglesSubparts() const
{
    return m_trianglesSubparts.getSize();
}

int hkpExtendedMeshShape::getNumShapesSubparts() const
{
    return m_shapesSubparts.getSize();
}

hkpExtendedMeshShape::TrianglesSubpart const & hkpExtendedMeshShape::getTrianglesSubpartAt(int i) const
{
#line 27
    HK_ASSERT2(0x2bb0d984, i < getNumTrianglesSubparts(), "You are trying to access a triangles-subpart which is not in the triangle subpart array");
    return m_trianglesSubparts[i];
}

hkpExtendedMeshShape::ShapesSubpart const & hkpExtendedMeshShape::getShapesSubpartAt(int i) const
{
#line 39
    HK_ASSERT2(0x2bb05984, i < getNumShapesSubparts(), "You are trying to access a shapes-subpart which is not in the shape subpart array");
    return m_shapesSubparts[i];
}

hkpExtendedMeshShape::SubpartType hkpExtendedMeshShape::getSubpartType(hkpShapeKey key) const
{
    if ((key & 0x80000000) == 0)
        return SUBPART_TRIANGLES;
    else
        return SUBPART_SHAPE;
}

int hkpExtendedMeshShape::getNumBitsForSubpartIndex() const
{
    return m_numBitsForSubpartIndex;
}

float hkpExtendedMeshShape::getRadius() const
{
    return m_triangleRadius;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpStorageExtendedMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpStorageExtendedMeshShape@@6BhkpShapeContainer@@@"
// const hkpStorageExtendedMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpStorageExtendedMeshShape@@6BhkpShape@@@"
// const hkpStorageExtendedMeshShape::MeshSubpartStorage::`RTTI Complete Object Locator'; // "??_R4MeshSubpartStorage@hkpStorageExtendedMeshShape@@6B@"
// hkpStorageExtendedMeshShape::MeshSubpartStorage::`RTTI Class Hierarchy Descriptor'; // "??_R3MeshSubpartStorage@hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::MeshSubpartStorage::`RTTI Base Class Array'; // "??_R2MeshSubpartStorage@hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::MeshSubpartStorage::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@MeshSubpartStorage@hkpStorageExtendedMeshShape@@8"
// const hkpStorageExtendedMeshShape::ShapeSubpartStorage::`RTTI Complete Object Locator'; // "??_R4ShapeSubpartStorage@hkpStorageExtendedMeshShape@@6B@"
// hkpStorageExtendedMeshShape::ShapeSubpartStorage::`RTTI Class Hierarchy Descriptor'; // "??_R3ShapeSubpartStorage@hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::ShapeSubpartStorage::`RTTI Base Class Array'; // "??_R2ShapeSubpartStorage@hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::ShapeSubpartStorage::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@ShapeSubpartStorage@hkpStorageExtendedMeshShape@@8"
// const hkpStorageExtendedMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpStorageExtendedMeshShape@@6BhkpShape@@@"
// hkpStorageExtendedMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::`RTTI Base Class Array'; // "??_R2hkpStorageExtendedMeshShape@@8"
// hkpStorageExtendedMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpStorageExtendedMeshShape@@8"
// hkpExtendedMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpExtendedMeshShape@@8"
// hkpExtendedMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpExtendedMeshShape@@8"
// hkpExtendedMeshShape::`RTTI Base Class Array'; // "??_R2hkpExtendedMeshShape@@8"
// const hkpStorageExtendedMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpStorageExtendedMeshShape@@6BhkpShapeContainer@@@"
// struct hkpStorageExtendedMeshShape::MeshSubpartStorage::`RTTI Type Descriptor'; // "??_R0?AUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@8"
// struct hkpStorageExtendedMeshShape::ShapeSubpartStorage::`RTTI Type Descriptor'; // "??_R0?AUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@8"
// class hkpStorageExtendedMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpStorageExtendedMeshShape@@@8"
// class hkpExtendedMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpExtendedMeshShape@@@8"

// public: hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(class hkFinishLoadedObjectFlag);
// public: hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(class hkFinishLoadedObjectFlag);
// public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(class hkFinishLoadedObjectFlag);
// public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(float, int);
// public: virtual hkpStorageExtendedMeshShape::~hkpStorageExtendedMeshShape(void);
// public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(class hkpExtendedMeshShape const *);
// public: virtual void hkpStorageExtendedMeshShape::addTrianglesSubpart(struct hkpExtendedMeshShape::TrianglesSubpart const &);
// int numIndices(int, int);
// public: virtual int hkpStorageExtendedMeshShape::addShapesSubpart(struct hkpExtendedMeshShape::ShapesSubpart const &);
// merged_83FBA6A0;
// public: static void hkpStorageExtendedMeshShape::MeshSubpartStorage::operator delete(void *);
// public: virtual hkpStorageExtendedMeshShape::MeshSubpartStorage::~MeshSubpartStorage(void);
// merged_83FBA7D8;
// public: static void hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator delete(void *);
// public: virtual hkpStorageExtendedMeshShape::ShapeSubpartStorage::~ShapeSubpartStorage(void);
// merged_83FBA8D8;
// public: static void hkpExtendedMeshShape::operator delete(void *);
// public: int hkpExtendedMeshShape::getNumTrianglesSubparts(void) const;
// public: int hkpExtendedMeshShape::getNumShapesSubparts(void) const;
// public: struct hkpExtendedMeshShape::TrianglesSubpart const & hkpExtendedMeshShape::getTrianglesSubpartAt(int) const;
// public: struct hkpExtendedMeshShape::ShapesSubpart const & hkpExtendedMeshShape::getShapesSubpartAt(int) const;
// public: enum hkpExtendedMeshShape::SubpartType hkpExtendedMeshShape::getSubpartType(unsigned int) const;
// public: int hkpExtendedMeshShape::getNumBitsForSubpartIndex(void) const;
// public: float hkpExtendedMeshShape::getRadius(void) const;
// public: hkpNamedMeshMaterial::hkpNamedMeshMaterial(void);
// public: static void * hkpStorageExtendedMeshShape::Material::operator new(unsigned int, void *);
// public: static void * hkpStorageExtendedMeshShape::MeshSubpartStorage::operator new(unsigned int);
// public: hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(void);
// public: struct hkpExtendedMeshShape::TrianglesSubpart & hkpExtendedMeshShape::TrianglesSubpart::operator=(struct hkpExtendedMeshShape::TrianglesSubpart const &);
// public: class hkpNamedMeshMaterial & hkpNamedMeshMaterial::operator=(class hkpNamedMeshMaterial const &);
// public: hkpStorageExtendedMeshShape::Material::Material(void);
// public: hkHalf::hkHalf(void);
// public: static void * hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator new(unsigned int);
// public: hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(void);
// public: struct hkpExtendedMeshShape::ShapesSubpart & hkpExtendedMeshShape::ShapesSubpart::operator=(struct hkpExtendedMeshShape::ShapesSubpart const &);
// public: enum hkpExtendedMeshShape::MaterialIndexStridingType hkEnum<enum hkpExtendedMeshShape::MaterialIndexStridingType, signed char>::operator enum hkpExtendedMeshShape::MaterialIndexStridingType(void) const;
// public: class hkBool hkEnum<enum hkpExtendedMeshShape::MaterialIndexStridingType, signed char>::operator==(enum hkpExtendedMeshShape::MaterialIndexStridingType) const;
// public: class hkBool hkEnum<enum hkpExtendedMeshShape::IndexStridingType, signed char>::operator==(enum hkpExtendedMeshShape::IndexStridingType) const;
// public: unsigned short * hkArray<unsigned short, struct hkContainerHeapAllocator>::expandBy(int);
// public: void hkArray<unsigned char, struct hkContainerHeapAllocator>::pushBack(unsigned char const &);
// public: unsigned char * hkArray<unsigned char, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArray<unsigned int, struct hkContainerHeapAllocator>::hkArray<unsigned int, struct hkContainerHeapAllocator>(void);
// public: unsigned int * hkArray<unsigned int, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: struct hkpStorageExtendedMeshShape::Material * hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: class hkpNamedMeshMaterial * hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &);
// public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpNamedMeshMaterial>::hkArrayBase<class hkpNamedMeshMaterial>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(class hkFinishLoadedObjectFlag);
// public: int hkArrayBase<class hkRefPtr<class hkpConvexShape> >::getSize(void) const;
// public: class hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator> & hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator> const &);
// public: struct hkpExtendedMeshShape::TrianglesSubpart const & hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::operator[](int) const;
// public: struct hkpExtendedMeshShape::TrianglesSubpart & hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::operator[](int);
// public: int hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::getSize(void) const;
// public: struct hkpExtendedMeshShape::ShapesSubpart const & hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::operator[](int) const;
// public: struct hkpExtendedMeshShape::ShapesSubpart & hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::operator[](int);
// public: int hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::getSize(void) const;
// public: void hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::clear(void);
// public: unsigned short & hkArrayBase<unsigned short>::back(void);
// public: unsigned short * hkArrayBase<unsigned short>::_expandBy(class hkMemoryAllocator &, int);
// public: class hkArray<unsigned short, struct hkContainerHeapAllocator> & hkArray<unsigned short, struct hkContainerHeapAllocator>::operator=(class hkArray<unsigned short, struct hkContainerHeapAllocator> const &);
// public: unsigned char & hkArrayBase<unsigned char>::back(void);
// public: void hkArrayBase<unsigned char>::_pushBack(class hkMemoryAllocator &, unsigned char const &);
// public: unsigned char * hkArrayBase<unsigned char>::_expandBy(class hkMemoryAllocator &, int);
// public: hkArrayBase<unsigned int>::hkArrayBase<unsigned int>(void);
// public: unsigned int * hkArrayBase<unsigned int>::_expandBy(class hkMemoryAllocator &, int);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(void);
// public: struct hkpStorageExtendedMeshShape::Material * hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_expandBy(class hkMemoryAllocator &, int);
// public: struct hkpStorageExtendedMeshShape::Material * hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::begin(void);
// public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::~hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(void);
// public: hkArrayBase<class hkpNamedMeshMaterial>::hkArrayBase<class hkpNamedMeshMaterial>(void);
// public: int hkArrayBase<class hkpNamedMeshMaterial>::getSize(void) const;
// public: class hkpNamedMeshMaterial * hkArrayBase<class hkpNamedMeshMaterial>::_expandBy(class hkMemoryAllocator &, int);
// public: class hkpNamedMeshMaterial * hkArrayBase<class hkpNamedMeshMaterial>::begin(void);
// public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::~hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpNamedMeshMaterial>::~hkArrayBase<class hkpNamedMeshMaterial>(void);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(void);
// public: struct hkpStorageExtendedMeshShape::MeshSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::operator[](int);
// public: struct hkpStorageExtendedMeshShape::MeshSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::back(void);
// public: int hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::getSize(void) const;
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &);
// public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::~hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(void);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(void);
// public: struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::operator[](int);
// public: struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::back(void);
// public: int hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::getSize(void) const;
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &);
// public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::~hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(void);
// unsigned char const * hkAddByteOffsetConst<unsigned char>(unsigned char const *, long);
// unsigned short const * hkAddByteOffsetConst<unsigned short>(unsigned short const *, long);
// unsigned int * hkAddByteOffset<unsigned int>(unsigned int *, long);
// unsigned int const * hkAddByteOffsetConst<unsigned int>(unsigned int const *, long);
// class hkpMeshMaterial const * hkAddByteOffsetConst<class hkpMeshMaterial>(class hkpMeshMaterial const *, long);
// public: void hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// protected: class hkArrayBase<class hkRefPtr<class hkpConvexShape> > & hkArrayBase<class hkRefPtr<class hkpConvexShape> >::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefPtr<class hkpConvexShape> > const &, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<struct hkpExtendedMeshShape::ShapesSubpart>(struct hkpExtendedMeshShape::ShapesSubpart *, int, struct hkTraitBool<0>);
// protected: class hkArrayBase<unsigned short> & hkArrayBase<unsigned short>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<unsigned short> const &, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<unsigned char>(unsigned char *, int, unsigned char const &, struct hkTraitBool<1>);
// public: void hkArrayBase<unsigned int>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<unsigned int>(unsigned int *, int, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<struct hkpStorageExtendedMeshShape::Material>(struct hkpStorageExtendedMeshShape::Material *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<class hkpNamedMeshMaterial>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkpNamedMeshMaterial>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<class hkpNamedMeshMaterial>(class hkpNamedMeshMaterial *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::constructWithCopy<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(struct hkpStorageExtendedMeshShape::MeshSubpartStorage **, int, struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &, struct hkTraitBool<1>);
// public: int hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::constructWithCopy<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage **, int, struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<class hkRefPtr<class hkpConvexShape> >::_reserve(class hkMemoryAllocator &, int);
// public: int hkArrayBase<class hkRefPtr<class hkpConvexShape> >::getCapacity(void) const;
// public: static void hkArrayBase<class hkRefPtr<class hkpConvexShape> >::copy(class hkRefPtr<class hkpConvexShape> *, class hkRefPtr<class hkpConvexShape> const *, int);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkpConvexShape> >(class hkRefPtr<class hkpConvexShape> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithArray<class hkRefPtr<class hkpConvexShape> >(class hkRefPtr<class hkpConvexShape> *, int, class hkRefPtr<class hkpConvexShape> const *, struct hkTraitBool<0>);
// public: static void hkArrayBase<unsigned short>::copy(unsigned short *, unsigned short const *, int);
// public: int hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::clear(void);
// public: int hkArrayBase<class hkpNamedMeshMaterial>::getCapacity(void) const;
// public: void hkArrayBase<class hkpNamedMeshMaterial>::clear(void);
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::clear(void);
// public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::clear(void);
// public: void * hkRefPtr<class hkpConvexShape>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<class hkpConvexShape>::operator delete(void *);
// public: hkRefPtr<class hkpConvexShape>::hkRefPtr<class hkpConvexShape>(class hkRefPtr<class hkpConvexShape> const &);
// public: hkRefPtr<class hkpConvexShape>::~hkRefPtr<class hkpConvexShape>(void);
// public: void hkRefPtr<class hkpConvexShape>::operator=(class hkRefPtr<class hkpConvexShape> const &);
// public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::Material>(struct hkpStorageExtendedMeshShape::Material *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkpNamedMeshMaterial>(class hkpNamedMeshMaterial *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(struct hkpStorageExtendedMeshShape::MeshSubpartStorage **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage **, int, struct hkTraitBool<1>);
// [thunk]: public: virtual void * hkpStorageExtendedMeshShape::`vector deleting destructor'(unsigned int);

//public: hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0MeshSubpartStorage@hkpStorageExtendedMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0ShapeSubpartStorage@hkpStorageExtendedMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpStorageExtendedMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(float, int)
//{
//    mangled_ppc("??0hkpStorageExtendedMeshShape@@QAA@MH@Z");
//};

//public: virtual hkpStorageExtendedMeshShape::~hkpStorageExtendedMeshShape(void)
//{
//    mangled_ppc("??1hkpStorageExtendedMeshShape@@UAA@XZ");
//};

//public: hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(class hkpExtendedMeshShape const *)
//{
//    mangled_ppc("??0hkpStorageExtendedMeshShape@@QAA@PBVhkpExtendedMeshShape@@@Z");
//};

//public: virtual void hkpStorageExtendedMeshShape::addTrianglesSubpart(struct hkpExtendedMeshShape::TrianglesSubpart const &)
//{
//    mangled_ppc("?addTrianglesSubpart@hkpStorageExtendedMeshShape@@UAAXABUTrianglesSubpart@hkpExtendedMeshShape@@@Z");
//};

//int numIndices(int, int)
//{
//    mangled_ppc("?numIndices@@YAHHH@Z");
//};

//public: virtual int hkpStorageExtendedMeshShape::addShapesSubpart(struct hkpExtendedMeshShape::ShapesSubpart const &)
//{
//    mangled_ppc("?addShapesSubpart@hkpStorageExtendedMeshShape@@UAAHABUShapesSubpart@hkpExtendedMeshShape@@@Z");
//};

//merged_83FBA6A0
//{
//    mangled_ppc("merged_83FBA6A0");
//};

//public: static void hkpStorageExtendedMeshShape::MeshSubpartStorage::operator delete(void *)
//{
//    mangled_ppc("??3MeshSubpartStorage@hkpStorageExtendedMeshShape@@SAXPAX@Z");
//};

//public: virtual hkpStorageExtendedMeshShape::MeshSubpartStorage::~MeshSubpartStorage(void)
//{
//    mangled_ppc("??1MeshSubpartStorage@hkpStorageExtendedMeshShape@@UAA@XZ");
//};

//merged_83FBA7D8
//{
//    mangled_ppc("merged_83FBA7D8");
//};

//public: static void hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator delete(void *)
//{
//    mangled_ppc("??3ShapeSubpartStorage@hkpStorageExtendedMeshShape@@SAXPAX@Z");
//};

//public: virtual hkpStorageExtendedMeshShape::ShapeSubpartStorage::~ShapeSubpartStorage(void)
//{
//    mangled_ppc("??1ShapeSubpartStorage@hkpStorageExtendedMeshShape@@UAA@XZ");
//};

//merged_83FBA8D8
//{
//    mangled_ppc("merged_83FBA8D8");
//};

//public: static void hkpExtendedMeshShape::operator delete(void *)
//{
//    mangled_ppc("??3hkpExtendedMeshShape@@SAXPAX@Z");
//};

//public: int hkpExtendedMeshShape::getNumTrianglesSubparts(void) const
//{
//    mangled_ppc("?getNumTrianglesSubparts@hkpExtendedMeshShape@@QBAHXZ");
//};

//public: int hkpExtendedMeshShape::getNumShapesSubparts(void) const
//{
//    mangled_ppc("?getNumShapesSubparts@hkpExtendedMeshShape@@QBAHXZ");
//};

//public: struct hkpExtendedMeshShape::TrianglesSubpart const & hkpExtendedMeshShape::getTrianglesSubpartAt(int) const
//{
//    mangled_ppc("?getTrianglesSubpartAt@hkpExtendedMeshShape@@QBAABUTrianglesSubpart@1@H@Z");
//};

//public: struct hkpExtendedMeshShape::ShapesSubpart const & hkpExtendedMeshShape::getShapesSubpartAt(int) const
//{
//    mangled_ppc("?getShapesSubpartAt@hkpExtendedMeshShape@@QBAABUShapesSubpart@1@H@Z");
//};

//public: enum hkpExtendedMeshShape::SubpartType hkpExtendedMeshShape::getSubpartType(unsigned int) const
//{
//    mangled_ppc("?getSubpartType@hkpExtendedMeshShape@@QBA?AW4SubpartType@1@I@Z");
//};

//public: int hkpExtendedMeshShape::getNumBitsForSubpartIndex(void) const
//{
//    mangled_ppc("?getNumBitsForSubpartIndex@hkpExtendedMeshShape@@QBAHXZ");
//};

//public: float hkpExtendedMeshShape::getRadius(void) const
//{
//    mangled_ppc("?getRadius@hkpExtendedMeshShape@@QBAMXZ");
//};

//public: hkpNamedMeshMaterial::hkpNamedMeshMaterial(void)
//{
//    mangled_ppc("??0hkpNamedMeshMaterial@@QAA@XZ");
//};

//public: static void * hkpStorageExtendedMeshShape::Material::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Material@hkpStorageExtendedMeshShape@@SAPAXIPAX@Z");
//};

//public: static void * hkpStorageExtendedMeshShape::MeshSubpartStorage::operator new(unsigned int)
//{
//    mangled_ppc("??2MeshSubpartStorage@hkpStorageExtendedMeshShape@@SAPAXI@Z");
//};

//public: hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(void)
//{
//    mangled_ppc("??0MeshSubpartStorage@hkpStorageExtendedMeshShape@@QAA@XZ");
//};

//public: struct hkpExtendedMeshShape::TrianglesSubpart & hkpExtendedMeshShape::TrianglesSubpart::operator=(struct hkpExtendedMeshShape::TrianglesSubpart const &)
//{
//    mangled_ppc("??4TrianglesSubpart@hkpExtendedMeshShape@@QAAAAU01@ABU01@@Z");
//};

//public: class hkpNamedMeshMaterial & hkpNamedMeshMaterial::operator=(class hkpNamedMeshMaterial const &)
//{
//    mangled_ppc("??4hkpNamedMeshMaterial@@QAAAAV0@ABV0@@Z");
//};

//public: hkpStorageExtendedMeshShape::Material::Material(void)
//{
//    mangled_ppc("??0Material@hkpStorageExtendedMeshShape@@QAA@XZ");
//};

//public: hkHalf::hkHalf(void)
//{
//    mangled_ppc("??0hkHalf@@QAA@XZ");
//};

//public: static void * hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator new(unsigned int)
//{
//    mangled_ppc("??2ShapeSubpartStorage@hkpStorageExtendedMeshShape@@SAPAXI@Z");
//};

//public: hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(void)
//{
//    mangled_ppc("??0ShapeSubpartStorage@hkpStorageExtendedMeshShape@@QAA@XZ");
//};

//public: struct hkpExtendedMeshShape::ShapesSubpart & hkpExtendedMeshShape::ShapesSubpart::operator=(struct hkpExtendedMeshShape::ShapesSubpart const &)
//{
//    mangled_ppc("??4ShapesSubpart@hkpExtendedMeshShape@@QAAAAU01@ABU01@@Z");
//};

//public: enum hkpExtendedMeshShape::MaterialIndexStridingType hkEnum<enum hkpExtendedMeshShape::MaterialIndexStridingType, signed char>::operator enum hkpExtendedMeshShape::MaterialIndexStridingType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4MaterialIndexStridingType@hkpExtendedMeshShape@@C@@QBA?AW4MaterialIndexStridingType@hkpExtendedMeshShape@@XZ");
//};

//public: class hkBool hkEnum<enum hkpExtendedMeshShape::MaterialIndexStridingType, signed char>::operator==(enum hkpExtendedMeshShape::MaterialIndexStridingType) const
//{
//    mangled_ppc("??8?$hkEnum@W4MaterialIndexStridingType@hkpExtendedMeshShape@@C@@QBA?AVhkBool@@W4MaterialIndexStridingType@hkpExtendedMeshShape@@@Z");
//};

//public: class hkBool hkEnum<enum hkpExtendedMeshShape::IndexStridingType, signed char>::operator==(enum hkpExtendedMeshShape::IndexStridingType) const
//{
//    mangled_ppc("??8?$hkEnum@W4IndexStridingType@hkpExtendedMeshShape@@C@@QBA?AVhkBool@@W4IndexStridingType@hkpExtendedMeshShape@@@Z");
//};

//public: unsigned short * hkArray<unsigned short, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@GUhkContainerHeapAllocator@@@@QAAPAGH@Z");
//};

//public: void hkArray<unsigned char, struct hkContainerHeapAllocator>::pushBack(unsigned char const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@EUhkContainerHeapAllocator@@@@QAAXABE@Z");
//};

//public: unsigned char * hkArray<unsigned char, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@EUhkContainerHeapAllocator@@@@QAAPAEH@Z");
//};

//public: hkArray<unsigned int, struct hkContainerHeapAllocator>::hkArray<unsigned int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@IUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: unsigned int * hkArray<unsigned int, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@IUhkContainerHeapAllocator@@@@QAAPAIH@Z");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UMaterial@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UMaterial@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: struct hkpStorageExtendedMeshShape::Material * hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@UMaterial@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAPAUMaterial@hkpStorageExtendedMeshShape@@H@Z");
//};

//public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkpNamedMeshMaterial@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@VhkpNamedMeshMaterial@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: class hkpNamedMeshMaterial * hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@VhkpNamedMeshMaterial@@UhkContainerHeapAllocator@@@@QAAPAVhkpNamedMeshMaterial@@H@Z");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAXABQAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@Z");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAXABQAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@Z");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpNamedMeshMaterial>::hkArrayBase<class hkpNamedMeshMaterial>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkpConvexShape> >::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@V?$hkRefPtr@VhkpConvexShape@@@@@@QBAHXZ");
//};

//public: class hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator> & hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefPtr<class hkpConvexShape>, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@V?$hkRefPtr@VhkpConvexShape@@@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: struct hkpExtendedMeshShape::TrianglesSubpart const & hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UTrianglesSubpart@hkpExtendedMeshShape@@@@QBAABUTrianglesSubpart@hkpExtendedMeshShape@@H@Z");
//};

//public: struct hkpExtendedMeshShape::TrianglesSubpart & hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UTrianglesSubpart@hkpExtendedMeshShape@@@@QAAAAUTrianglesSubpart@hkpExtendedMeshShape@@H@Z");
//};

//public: int hkArrayBase<struct hkpExtendedMeshShape::TrianglesSubpart>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UTrianglesSubpart@hkpExtendedMeshShape@@@@QBAHXZ");
//};

//public: struct hkpExtendedMeshShape::ShapesSubpart const & hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UShapesSubpart@hkpExtendedMeshShape@@@@QBAABUShapesSubpart@hkpExtendedMeshShape@@H@Z");
//};

//public: struct hkpExtendedMeshShape::ShapesSubpart & hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UShapesSubpart@hkpExtendedMeshShape@@@@QAAAAUShapesSubpart@hkpExtendedMeshShape@@H@Z");
//};

//public: int hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UShapesSubpart@hkpExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpExtendedMeshShape::ShapesSubpart>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UShapesSubpart@hkpExtendedMeshShape@@@@QAAXXZ");
//};

//public: unsigned short & hkArrayBase<unsigned short>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@G@@QAAAAGXZ");
//};

//public: unsigned short * hkArrayBase<unsigned short>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@G@@QAAPAGAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkArray<unsigned short, struct hkContainerHeapAllocator> & hkArray<unsigned short, struct hkContainerHeapAllocator>::operator=(class hkArray<unsigned short, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@GUhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: unsigned char & hkArrayBase<unsigned char>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@E@@QAAAAEXZ");
//};

//public: void hkArrayBase<unsigned char>::_pushBack(class hkMemoryAllocator &, unsigned char const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@E@@QAAXAAVhkMemoryAllocator@@ABE@Z");
//};

//public: unsigned char * hkArrayBase<unsigned char>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@E@@QAAPAEAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArrayBase<unsigned int>::hkArrayBase<unsigned int>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@I@@QAA@XZ");
//};

//public: unsigned int * hkArrayBase<unsigned int>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@I@@QAAPAIAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//public: struct hkpStorageExtendedMeshShape::Material * hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAAPAUMaterial@hkpStorageExtendedMeshShape@@AAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkpStorageExtendedMeshShape::Material * hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAAPAUMaterial@hkpStorageExtendedMeshShape@@XZ");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UMaterial@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::~hkArrayBase<struct hkpStorageExtendedMeshShape::Material>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpNamedMeshMaterial>::hkArrayBase<class hkpNamedMeshMaterial>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAA@XZ");
//};

//public: int hkArrayBase<class hkpNamedMeshMaterial>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QBAHXZ");
//};

//public: class hkpNamedMeshMaterial * hkArrayBase<class hkpNamedMeshMaterial>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAAPAVhkpNamedMeshMaterial@@AAVhkMemoryAllocator@@H@Z");
//};

//public: class hkpNamedMeshMaterial * hkArrayBase<class hkpNamedMeshMaterial>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAAPAVhkpNamedMeshMaterial@@XZ");
//};

//public: hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::~hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkpNamedMeshMaterial@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpNamedMeshMaterial>::~hkArrayBase<class hkpNamedMeshMaterial>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//public: struct hkpStorageExtendedMeshShape::MeshSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAAAPAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@H@Z");
//};

//public: struct hkpStorageExtendedMeshShape::MeshSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAAAPAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@XZ");
//};

//public: int hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@ABQAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@Z");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::~hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//public: struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAAAPAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@H@Z");
//};

//public: struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *& hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAAAPAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@XZ");
//};

//public: int hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@ABQAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@Z");
//};

//public: hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::~hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAA@XZ");
//};

//unsigned char const * hkAddByteOffsetConst<unsigned char>(unsigned char const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@E@@YAPBEPBEJ@Z");
//};

//unsigned short const * hkAddByteOffsetConst<unsigned short>(unsigned short const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@G@@YAPBGPBGJ@Z");
//};

//unsigned int * hkAddByteOffset<unsigned int>(unsigned int *, long)
//{
//    mangled_ppc("??$hkAddByteOffset@I@@YAPAIPAIJ@Z");
//};

//unsigned int const * hkAddByteOffsetConst<unsigned int>(unsigned int const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@I@@YAPBIPBIJ@Z");
//};

//class hkpMeshMaterial const * hkAddByteOffsetConst<class hkpMeshMaterial>(class hkpMeshMaterial const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@VhkpMeshMaterial@@@@YAPBVhkpMeshMaterial@@PBV0@J@Z");
//};

//public: void hkArray<struct hkpStorageExtendedMeshShape::Material, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UMaterial@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkpNamedMeshMaterial, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkpNamedMeshMaterial@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//protected: class hkArrayBase<class hkRefPtr<class hkpConvexShape> > & hkArrayBase<class hkRefPtr<class hkpConvexShape> >::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefPtr<class hkpConvexShape> > const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@V?$hkRefPtr@VhkpConvexShape@@@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpExtendedMeshShape::ShapesSubpart>(struct hkpExtendedMeshShape::ShapesSubpart *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UShapesSubpart@hkpExtendedMeshShape@@@hkArrayUtil@@SAXPAUShapesSubpart@hkpExtendedMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//protected: class hkArrayBase<unsigned short> & hkArrayBase<unsigned short>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<unsigned short> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@G@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<unsigned char>(unsigned char *, int, unsigned char const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@E@hkArrayUtil@@SAXPAEHABEU?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<unsigned int>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@I@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<unsigned int>(unsigned int *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@I@hkArrayUtil@@SAXPAIHU?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpStorageExtendedMeshShape::Material>(struct hkpStorageExtendedMeshShape::Material *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UMaterial@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAUMaterial@hkpStorageExtendedMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<class hkpNamedMeshMaterial>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkpNamedMeshMaterial>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<class hkpNamedMeshMaterial>(class hkpNamedMeshMaterial *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@VhkpNamedMeshMaterial@@@hkArrayUtil@@SAXPAVhkpNamedMeshMaterial@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(struct hkpStorageExtendedMeshShape::MeshSubpartStorage **, int, struct hkpStorageExtendedMeshShape::MeshSubpartStorage *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAPAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage **, int, struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAPAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkpConvexShape> >::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@V?$hkRefPtr@VhkpConvexShape@@@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkpConvexShape> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkpConvexShape@@@@@@QBAHXZ");
//};

//public: static void hkArrayBase<class hkRefPtr<class hkpConvexShape> >::copy(class hkRefPtr<class hkpConvexShape> *, class hkRefPtr<class hkpConvexShape> const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@V?$hkRefPtr@VhkpConvexShape@@@@@@SAXPAV?$hkRefPtr@VhkpConvexShape@@@@PBV2@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkpConvexShape> >(class hkRefPtr<class hkpConvexShape> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkpConvexShape@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkpConvexShape@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithArray<class hkRefPtr<class hkpConvexShape> >(class hkRefPtr<class hkpConvexShape> *, int, class hkRefPtr<class hkpConvexShape> const *, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithArray@V?$hkRefPtr@VhkpConvexShape@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkpConvexShape@@@@HPBV1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayBase<unsigned short>::copy(unsigned short *, unsigned short const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@G@@SAXPAGPBGH@Z");
//};

//public: int hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::Material>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UMaterial@hkpStorageExtendedMeshShape@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkpNamedMeshMaterial>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpNamedMeshMaterial>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkpNamedMeshMaterial@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@@QAAXXZ");
//};

//public: void * hkRefPtr<class hkpConvexShape>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkpConvexShape@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<class hkpConvexShape>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkpConvexShape@@@@SAXPAX@Z");
//};

//public: hkRefPtr<class hkpConvexShape>::hkRefPtr<class hkpConvexShape>(class hkRefPtr<class hkpConvexShape> const &)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkpConvexShape@@@@QAA@ABV0@@Z");
//};

//public: hkRefPtr<class hkpConvexShape>::~hkRefPtr<class hkpConvexShape>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkpConvexShape@@@@QAA@XZ");
//};

//public: void hkRefPtr<class hkpConvexShape>::operator=(class hkRefPtr<class hkpConvexShape> const &)
//{
//    mangled_ppc("??4?$hkRefPtr@VhkpConvexShape@@@@QAAXABV0@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::Material>(struct hkpStorageExtendedMeshShape::Material *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UMaterial@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAUMaterial@hkpStorageExtendedMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkpNamedMeshMaterial>(class hkpNamedMeshMaterial *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@VhkpNamedMeshMaterial@@@hkArrayUtil@@SAXPAVhkpNamedMeshMaterial@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::MeshSubpartStorage *>(struct hkpStorageExtendedMeshShape::MeshSubpartStorage **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAPAUMeshSubpartStorage@hkpStorageExtendedMeshShape@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(struct hkpStorageExtendedMeshShape::ShapeSubpartStorage **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@@hkArrayUtil@@SAXPAPAUShapeSubpartStorage@hkpStorageExtendedMeshShape@@HU?$hkTraitBool@$00@@@Z");
//};

//[thunk]: public: virtual void * hkpStorageExtendedMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpStorageExtendedMeshShape@@WBA@AAPAXI@Z");
//};

