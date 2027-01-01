/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpStorageMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpMeshMaterialClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Deprecated\\StorageMesh\\hkpStorageMeshShape.cpp"

hkpStorageMeshShape::SubpartStorage::SubpartStorage(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_vertices(flag), m_indices16(flag), m_indices32(flag),
      m_materialIndices(flag), m_materials(flag), m_materialIndices16(flag)
{
}

hkpStorageMeshShape::hkpStorageMeshShape(hkFinishLoadedObjectFlag flag)
    : hkpMeshShape(flag), m_storage(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_subparts.getSize(); ++i)
        {
            Subpart & part = m_subparts[i];
            SubpartStorage & data = *m_storage[i];
            part.m_vertexBase = data.m_vertices.begin();
            if (part.m_stridingType == INDICES_INT16)
                part.m_indexBase = data.m_indices16.begin();
            else
                part.m_indexBase = data.m_indices32.begin();
            if (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
                part.m_materialIndexBase = data.m_materialIndices.begin();
            else
                part.m_materialIndexBase = data.m_materialIndices16.begin();
            part.m_materialBase = reinterpret_cast<hkpMeshMaterial const *>(data.m_materials.begin());
        }
    }
}

hkpStorageMeshShape::hkpStorageMeshShape(float radius, int numBitsForSubpartIndex)
    : hkpMeshShape(radius, numBitsForSubpartIndex)
{
}

hkpStorageMeshShape::~hkpStorageMeshShape()
{
    for (int i = 0; i < m_storage.getSize(); ++i)
        m_storage[i]->removeReference();
}

hkpStorageMeshShape::hkpStorageMeshShape(hkpMeshShape const * original)
    : hkpMeshShape(original->getRadius(), original->getNumBitsForSubpartIndex())
{
    m_scaling = original->m_scaling;
    m_userData = original->m_userData;
    m_disableWelding = original->m_disableWelding;
    for (int i = 0; i < original->getNumSubparts(); ++i)
        addSubpart(original->getSubpartAt(i));
    m_weldingInfo = original->m_weldingInfo;
    m_weldingType = original->m_weldingType;

    hkpShapeKey korig = original->getFirstKey();
    hkpShapeKey kthis = getFirstKey();
    for (;;)
    {
#line 94
        HK_ASSERT(0x30fa7b46, korig == kthis);
        if (korig == HK_INVALID_SHAPE_KEY)
            break;
        __declspec(align(16)) hkpShapeBuffer borig, bthis;
        hkpTriangleShape const * torig = static_cast<hkpTriangleShape const *>(original->getChildShape(korig, borig));
        hkpTriangleShape const * tthis = static_cast<hkpTriangleShape const *>(getChildShape(kthis, bthis));
        for (int j = 0; j < 3; ++j)
        {
#line 105
            HK_ASSERT(0x55c9ebfc, torig->getVertex(j).equals3( tthis->getVertex(j), 0 ));
        }
        korig = original->getNextKey(korig);
        kthis = original->getNextKey(kthis);
    }
}

int storageMeshShape_numIndices(int stride, int numTriangles)
{
    switch (stride)
    {
    case 1: return numTriangles + 2;
    case 2: return numTriangles * 2 + 1;
    default: return numTriangles * 3;
    }
}

void hkpStorageMeshShape::addSubpart(Subpart const & partIn)
{
    assertSubpartValidity(partIn);
    Subpart & part = m_subparts.expandOne();
    m_storage.pushBack(new SubpartStorage);
    SubpartStorage & data = *m_storage.back();
    {
        float * dst = data.m_vertices.expandBy(partIn.m_numVertices * 3);
        float const * src = partIn.m_vertexBase;
        for (int i = 0; i < partIn.m_numVertices; ++i)
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst += 3;
            src = hkAddByteOffsetConst(src, partIn.m_vertexStriding);
        }
        part.m_vertexBase = data.m_vertices.begin();
        part.m_vertexStriding = 3 * sizeof(float);
        part.m_numVertices = partIn.m_numVertices;
    }
    {
        void const * indexBase;
        if (partIn.m_stridingType == INDICES_INT16)
        {
            int stride = partIn.m_indexStriding / sizeof(unsigned short);
            part.m_indexStriding = (stride <= 2 ? stride : 3) * sizeof(unsigned short);
            int numStoredIndices = storageMeshShape_numIndices(stride, partIn.m_numTriangles);
            unsigned short * dst = data.m_indices16.expandBy(numStoredIndices);
            indexBase = dst;
            unsigned short const * src = static_cast<unsigned short const *>(partIn.m_indexBase);
            for (int i = 0; i < partIn.m_numTriangles; ++i)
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
            int stride = partIn.m_indexStriding / sizeof(unsigned int);
            part.m_indexStriding = (stride <= 2 ? stride : 3) * sizeof(unsigned int);
            int numStoredIndices = storageMeshShape_numIndices(stride, partIn.m_numTriangles);
            unsigned int * dst = data.m_indices32.expandBy(numStoredIndices);
            indexBase = dst;
            unsigned int const * src = static_cast<unsigned int const *>(partIn.m_indexBase);
            for (int i = 0; i < partIn.m_numTriangles; ++i)
            {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst = hkAddByteOffset(dst, part.m_indexStriding);
                src = hkAddByteOffsetConst(src, partIn.m_indexStriding);
            }
        }
        part.m_stridingType = partIn.m_stridingType;
        part.m_numTriangles = partIn.m_numTriangles;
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
                unsigned char * dst = data.m_materialIndices.expandBy(partIn.m_numTriangles);
                part.m_materialIndexBase = dst;
                unsigned char const * src = static_cast<unsigned char const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangles; ++i)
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
                unsigned short * dst = data.m_materialIndices16.expandBy(partIn.m_numTriangles);
                part.m_materialIndexBase = dst;
                unsigned short const * src = static_cast<unsigned short const *>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangles; ++i)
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
#line 240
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
#line 255
        HK_ASSERT2(0xad87fb7b, partIn.m_materialBase, "Materials not defined for a hkpMeshShape::SubPart.");
        if (partIn.m_materialStriding == 0)
        {
            data.m_materials.pushBack(partIn.m_materialBase->m_filterInfo);
            part.m_materialStriding = 0;
            part.m_numMaterials = 1;
        }
        else
        {
            hkUint32 * dst = data.m_materials.expandBy(partIn.m_numMaterials);
            hkUint32 const * src = &partIn.m_materialBase->m_filterInfo;
            for (int i = 0; i < partIn.m_numMaterials; ++i)
            {
                dst[i] = *src;
                src = hkAddByteOffsetConst(src, partIn.m_materialStriding);
            }
            part.m_materialStriding = sizeof(hkUint32);
            part.m_numMaterials = partIn.m_numMaterials;
        }
        part.m_materialBase = reinterpret_cast<hkpMeshMaterial const *>(data.m_materials.begin());
    }
    else
    {
        part.m_numMaterials = 1;
        part.m_materialBase = reinterpret_cast<hkpMeshMaterial const *>(&hkVector4::getZero());
        part.m_materialStriding = 0;
        part.m_materialIndexBase = &hkVector4::getZero();
    }
    part.m_triangleOffset = partIn.m_triangleOffset;
#line 287
    HK_ASSERT2(0x75971a9b, partIn.m_materialStriding==0 || partIn.m_materialStriding==sizeof(hkUint32), "Only the m_filterInfo member is copied from the mesh material.");
}

void * hkpStorageMeshShape::SubpartStorage::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return object;
}

void hkpStorageMeshShape::SubpartStorage::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkpStorageMeshShape::SubpartStorage::SubpartStorage()
{
}

hkpStorageMeshShape::SubpartStorage::~SubpartStorage()
{
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Deprecated/Mesh/hkpMeshShape.inl"

int hkpMeshShape::getNumSubparts() const
{
    return m_subparts.getSize();
}

hkpMeshShape::Subpart const & hkpMeshShape::getSubpartAt(int i) const
{
#line 22
    HK_ASSERT2(0x2bb0d984, i < m_subparts.getSize(), "You are trying to access a subpart which is not in the subpart array");
    return m_subparts[i];
}

int hkpMeshShape::getNumBitsForSubpartIndex() const
{
    return m_numBitsForSubpartIndex;
}

float hkpMeshShape::getRadius() const
{
    return m_radius;
}

hkpMeshShape::Subpart::Subpart()
{
    m_materialIndexStridingType = MATERIAL_INDICES_INT8;
    m_materialIndexStriding = 0;
    m_materialStriding = 0;
    m_numMaterials = 1;
    m_materialBase = HK_NULL;
    m_materialIndexBase = HK_NULL;
    m_triangleOffset = -1;
    m_flipAlternateTriangles = 0;
    m_vertexBase = HK_NULL;
    m_vertexStriding = -1;
    m_numVertices = -1;
    m_indexBase = HK_NULL;
    m_stridingType = INDICES_INVALID;
    m_indexStriding = -1;
    m_numTriangles = -1;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpStorageMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpStorageMeshShape@@6BhkpShapeContainer@@@"
// const hkpStorageMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpStorageMeshShape@@6BhkpShape@@@"
// const hkpStorageMeshShape::SubpartStorage::`RTTI Complete Object Locator'; // "??_R4SubpartStorage@hkpStorageMeshShape@@6B@"
// hkpStorageMeshShape::SubpartStorage::`RTTI Class Hierarchy Descriptor'; // "??_R3SubpartStorage@hkpStorageMeshShape@@8"
// hkpStorageMeshShape::SubpartStorage::`RTTI Base Class Array'; // "??_R2SubpartStorage@hkpStorageMeshShape@@8"
// hkpStorageMeshShape::SubpartStorage::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@SubpartStorage@hkpStorageMeshShape@@8"
// const hkpStorageMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpStorageMeshShape@@6BhkpShape@@@"
// hkpStorageMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpStorageMeshShape@@8"
// hkpStorageMeshShape::`RTTI Base Class Array'; // "??_R2hkpStorageMeshShape@@8"
// hkpStorageMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpStorageMeshShape@@8"
// const hkpStorageMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpStorageMeshShape@@6BhkpShapeContainer@@@"
// struct hkpStorageMeshShape::SubpartStorage::`RTTI Type Descriptor'; // "??_R0?AUSubpartStorage@hkpStorageMeshShape@@@8"
// class hkpStorageMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpStorageMeshShape@@@8"

// public: hkpStorageMeshShape::SubpartStorage::SubpartStorage(class hkFinishLoadedObjectFlag);
// public: hkpStorageMeshShape::hkpStorageMeshShape(class hkFinishLoadedObjectFlag);
// public: hkpStorageMeshShape::hkpStorageMeshShape(float, int);
// public: virtual hkpStorageMeshShape::~hkpStorageMeshShape(void);
// public: hkpStorageMeshShape::hkpStorageMeshShape(class hkpMeshShape const *);
// public: virtual void hkpStorageMeshShape::addSubpart(struct hkpMeshShape::Subpart const &);
// int storageMeshShape_numIndices(int, int);
// merged_83FBF0D0;
// public: static void hkpStorageMeshShape::SubpartStorage::operator delete(void *);
// public: virtual hkpStorageMeshShape::SubpartStorage::~SubpartStorage(void);
// merged_83FBF1F0;
// public: int hkpMeshShape::getNumSubparts(void) const;
// public: struct hkpMeshShape::Subpart const & hkpMeshShape::getSubpartAt(int) const;
// public: int hkpMeshShape::getNumBitsForSubpartIndex(void) const;
// public: float hkpMeshShape::getRadius(void) const;
// public: static void * hkpStorageMeshShape::SubpartStorage::operator new(unsigned int);
// public: hkpStorageMeshShape::SubpartStorage::SubpartStorage(void);
// public: class hkBool hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::operator==(enum hkpMeshShape::MeshShapeIndexStridingType) const;
// public: enum hkpMeshShape::MeshShapeMaterialIndexStridingType hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator enum hkpMeshShape::MeshShapeMaterialIndexStridingType(void) const;
// public: class hkBool hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator==(enum hkpMeshShape::MeshShapeMaterialIndexStridingType) const;
// public: struct hkpMeshShape::Subpart & hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::expandOne(void);
// public: float * hkArray<float, struct hkContainerHeapAllocator>::expandBy(int);
// public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::pushBack(unsigned int const &);
// public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageMeshShape::SubpartStorage *const &);
// public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(class hkFinishLoadedObjectFlag);
// public: struct hkpMeshShape::Subpart const & hkArrayBase<struct hkpMeshShape::Subpart>::operator[](int) const;
// public: struct hkpMeshShape::Subpart & hkArrayBase<struct hkpMeshShape::Subpart>::operator[](int);
// public: int hkArrayBase<struct hkpMeshShape::Subpart>::getSize(void) const;
// public: struct hkpMeshShape::Subpart & hkArrayBase<struct hkpMeshShape::Subpart>::_expandOne(class hkMemoryAllocator &);
// public: float * hkArrayBase<float>::_expandBy(class hkMemoryAllocator &, int);
// public: float * hkArrayBase<float>::begin(void);
// public: void hkArrayBase<unsigned int>::_pushBack(class hkMemoryAllocator &, unsigned int const &);
// public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(void);
// public: struct hkpStorageMeshShape::SubpartStorage *& hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::operator[](int);
// public: struct hkpStorageMeshShape::SubpartStorage *& hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::back(void);
// public: int hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::getSize(void) const;
// public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageMeshShape::SubpartStorage *const &);
// public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::~hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(void);
// public: void hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: static void hkArrayUtil::construct<struct hkpMeshShape::Subpart>(struct hkpMeshShape::Subpart *, int, struct hkTraitBool<0>);
// public: hkpMeshShape::Subpart::Subpart(void);
// public: hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>(void);
// public: void hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::operator=(enum hkpMeshShape::MeshShapeIndexStridingType);
// public: hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>(void);
// public: void hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator=(enum hkpMeshShape::MeshShapeMaterialIndexStridingType);
// public: static void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, struct hkTraitBool<1>);
// public: int hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::constructWithCopy<struct hkpStorageMeshShape::SubpartStorage *>(struct hkpStorageMeshShape::SubpartStorage **, int, struct hkpStorageMeshShape::SubpartStorage *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpStorageMeshShape::SubpartStorage *>(struct hkpStorageMeshShape::SubpartStorage **, int, struct hkTraitBool<1>);
// [thunk]: public: virtual void * hkpStorageMeshShape::`vector deleting destructor'(unsigned int);

//public: hkpStorageMeshShape::SubpartStorage::SubpartStorage(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0SubpartStorage@hkpStorageMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStorageMeshShape::hkpStorageMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpStorageMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpStorageMeshShape::hkpStorageMeshShape(float, int)
//{
//    mangled_ppc("??0hkpStorageMeshShape@@QAA@MH@Z");
//};

//public: virtual hkpStorageMeshShape::~hkpStorageMeshShape(void)
//{
//    mangled_ppc("??1hkpStorageMeshShape@@UAA@XZ");
//};

//public: hkpStorageMeshShape::hkpStorageMeshShape(class hkpMeshShape const *)
//{
//    mangled_ppc("??0hkpStorageMeshShape@@QAA@PBVhkpMeshShape@@@Z");
//};

//public: virtual void hkpStorageMeshShape::addSubpart(struct hkpMeshShape::Subpart const &)
//{
//    mangled_ppc("?addSubpart@hkpStorageMeshShape@@UAAXABUSubpart@hkpMeshShape@@@Z");
//};

//int storageMeshShape_numIndices(int, int)
//{
//    mangled_ppc("?storageMeshShape_numIndices@@YAHHH@Z");
//};

//merged_83FBF0D0
//{
//    mangled_ppc("merged_83FBF0D0");
//};

//public: static void hkpStorageMeshShape::SubpartStorage::operator delete(void *)
//{
//    mangled_ppc("??3SubpartStorage@hkpStorageMeshShape@@SAXPAX@Z");
//};

//public: virtual hkpStorageMeshShape::SubpartStorage::~SubpartStorage(void)
//{
//    mangled_ppc("??1SubpartStorage@hkpStorageMeshShape@@UAA@XZ");
//};

//merged_83FBF1F0
//{
//    mangled_ppc("merged_83FBF1F0");
//};

//public: int hkpMeshShape::getNumSubparts(void) const
//{
//    mangled_ppc("?getNumSubparts@hkpMeshShape@@QBAHXZ");
//};

//public: struct hkpMeshShape::Subpart const & hkpMeshShape::getSubpartAt(int) const
//{
//    mangled_ppc("?getSubpartAt@hkpMeshShape@@QBAABUSubpart@1@H@Z");
//};

//public: int hkpMeshShape::getNumBitsForSubpartIndex(void) const
//{
//    mangled_ppc("?getNumBitsForSubpartIndex@hkpMeshShape@@QBAHXZ");
//};

//public: float hkpMeshShape::getRadius(void) const
//{
//    mangled_ppc("?getRadius@hkpMeshShape@@QBAMXZ");
//};

//public: static void * hkpStorageMeshShape::SubpartStorage::operator new(unsigned int)
//{
//    mangled_ppc("??2SubpartStorage@hkpStorageMeshShape@@SAPAXI@Z");
//};

//public: hkpStorageMeshShape::SubpartStorage::SubpartStorage(void)
//{
//    mangled_ppc("??0SubpartStorage@hkpStorageMeshShape@@QAA@XZ");
//};

//public: class hkBool hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::operator==(enum hkpMeshShape::MeshShapeIndexStridingType) const
//{
//    mangled_ppc("??8?$hkEnum@W4MeshShapeIndexStridingType@hkpMeshShape@@C@@QBA?AVhkBool@@W4MeshShapeIndexStridingType@hkpMeshShape@@@Z");
//};

//public: enum hkpMeshShape::MeshShapeMaterialIndexStridingType hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator enum hkpMeshShape::MeshShapeMaterialIndexStridingType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4MeshShapeMaterialIndexStridingType@hkpMeshShape@@C@@QBA?AW4MeshShapeMaterialIndexStridingType@hkpMeshShape@@XZ");
//};

//public: class hkBool hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator==(enum hkpMeshShape::MeshShapeMaterialIndexStridingType) const
//{
//    mangled_ppc("??8?$hkEnum@W4MeshShapeMaterialIndexStridingType@hkpMeshShape@@C@@QBA?AVhkBool@@W4MeshShapeMaterialIndexStridingType@hkpMeshShape@@@Z");
//};

//public: struct hkpMeshShape::Subpart & hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@QAAAAUSubpart@hkpMeshShape@@XZ");
//};

//public: float * hkArray<float, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@MUhkContainerHeapAllocator@@@@QAAPAMH@Z");
//};

//public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::pushBack(unsigned int const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@IUhkContainerHeapAllocator@@@@QAAXABI@Z");
//};

//public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUSubpartStorage@hkpStorageMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAUSubpartStorage@hkpStorageMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::pushBack(struct hkpStorageMeshShape::SubpartStorage *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUSubpartStorage@hkpStorageMeshShape@@UhkContainerHeapAllocator@@@@QAAXABQAUSubpartStorage@hkpStorageMeshShape@@@Z");
//};

//public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: struct hkpMeshShape::Subpart const & hkArrayBase<struct hkpMeshShape::Subpart>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@USubpart@hkpMeshShape@@@@QBAABUSubpart@hkpMeshShape@@H@Z");
//};

//public: struct hkpMeshShape::Subpart & hkArrayBase<struct hkpMeshShape::Subpart>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@USubpart@hkpMeshShape@@@@QAAAAUSubpart@hkpMeshShape@@H@Z");
//};

//public: int hkArrayBase<struct hkpMeshShape::Subpart>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@USubpart@hkpMeshShape@@@@QBAHXZ");
//};

//public: struct hkpMeshShape::Subpart & hkArrayBase<struct hkpMeshShape::Subpart>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@USubpart@hkpMeshShape@@@@QAAAAUSubpart@hkpMeshShape@@AAVhkMemoryAllocator@@@Z");
//};

//public: float * hkArrayBase<float>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@M@@QAAPAMAAVhkMemoryAllocator@@H@Z");
//};

//public: float * hkArrayBase<float>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@M@@QAAPAMXZ");
//};

//public: void hkArrayBase<unsigned int>::_pushBack(class hkMemoryAllocator &, unsigned int const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@I@@QAAXAAVhkMemoryAllocator@@ABI@Z");
//};

//public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAA@XZ");
//};

//public: struct hkpStorageMeshShape::SubpartStorage *& hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAAAAPAUSubpartStorage@hkpStorageMeshShape@@H@Z");
//};

//public: struct hkpStorageMeshShape::SubpartStorage *& hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAAAAPAUSubpartStorage@hkpStorageMeshShape@@XZ");
//};

//public: int hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::_pushBack(class hkMemoryAllocator &, struct hkpStorageMeshShape::SubpartStorage *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAAXAAVhkMemoryAllocator@@ABQAUSubpartStorage@hkpStorageMeshShape@@@Z");
//};

//public: hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::~hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUSubpartStorage@hkpStorageMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::~hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpStorageMeshShape::SubpartStorage *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUSubpartStorage@hkpStorageMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::construct<struct hkpMeshShape::Subpart>(struct hkpMeshShape::Subpart *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@USubpart@hkpMeshShape@@@hkArrayUtil@@SAXPAUSubpart@hkpMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkpMeshShape::Subpart::Subpart(void)
//{
//    mangled_ppc("??0Subpart@hkpMeshShape@@QAA@XZ");
//};

//public: hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4MeshShapeIndexStridingType@hkpMeshShape@@C@@QAA@XZ");
//};

//public: void hkEnum<enum hkpMeshShape::MeshShapeIndexStridingType, signed char>::operator=(enum hkpMeshShape::MeshShapeIndexStridingType)
//{
//    mangled_ppc("??4?$hkEnum@W4MeshShapeIndexStridingType@hkpMeshShape@@C@@QAAXW4MeshShapeIndexStridingType@hkpMeshShape@@@Z");
//};

//public: hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4MeshShapeMaterialIndexStridingType@hkpMeshShape@@C@@QAA@XZ");
//};

//public: void hkEnum<enum hkpMeshShape::MeshShapeMaterialIndexStridingType, signed char>::operator=(enum hkpMeshShape::MeshShapeMaterialIndexStridingType)
//{
//    mangled_ppc("??4?$hkEnum@W4MeshShapeMaterialIndexStridingType@hkpMeshShape@@C@@QAAXW4MeshShapeMaterialIndexStridingType@hkpMeshShape@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@I@hkArrayUtil@@SAXPAIHABIU?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpStorageMeshShape::SubpartStorage *>(struct hkpStorageMeshShape::SubpartStorage **, int, struct hkpStorageMeshShape::SubpartStorage *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUSubpartStorage@hkpStorageMeshShape@@@hkArrayUtil@@SAXPAPAUSubpartStorage@hkpStorageMeshShape@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkpStorageMeshShape::SubpartStorage *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUSubpartStorage@hkpStorageMeshShape@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpStorageMeshShape::SubpartStorage *>(struct hkpStorageMeshShape::SubpartStorage **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUSubpartStorage@hkpStorageMeshShape@@@hkArrayUtil@@SAXPAPAUSubpartStorage@hkpStorageMeshShape@@HU?$hkTraitBool@$00@@@Z");
//};

//[thunk]: public: virtual void * hkpStorageMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpStorageMeshShape@@WBA@AAPAXI@Z");
//};

