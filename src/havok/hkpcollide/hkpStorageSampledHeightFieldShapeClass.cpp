#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpStorageSampledHeightFieldShapeClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpHeightFieldShape::hkpHeightFieldShape(hkFinishLoadedObjectFlag flag)
    : hkpShape(flag)
{
    m_type = HK_SHAPE_HEIGHT_FIELD;
}

hkpSampledHeightFieldShape::hkpSampledHeightFieldShape(hkFinishLoadedObjectFlag flag)
    : hkpHeightFieldShape(flag)
{
    if (flag.m_finishing)
    {
        m_type = HK_SHAPE_SAMPLED_HEIGHT_FIELD;
    }
}

static hkInternalClassMember const hkpStorageSampledHeightFieldShapeClass_Members[] =
{
    { "storage", 0, 0, 22, 11, 0, 0, offsetof(hkpStorageSampledHeightFieldShape, m_storage), 0 },
    { "triangleFlip", 0, 0, 1, 0, 0, 0, offsetof(hkpStorageSampledHeightFieldShape, m_triangleFlip), 0 },
};

hkClass const hkpStorageSampledHeightFieldShapeClass(
    "hkpStorageSampledHeightFieldShape", &hkpSampledHeightFieldShapeClass, sizeof(hkpStorageSampledHeightFieldShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageSampledHeightFieldShapeClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpStorageSampledHeightFieldShape::staticClass()
{
    return hkpStorageSampledHeightFieldShapeClass;
}

void finishLoadedObjecthkpStorageSampledHeightFieldShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageSampledHeightFieldShape(flag);
}

void cleanupLoadedObjecthkpStorageSampledHeightFieldShape(void * object)
{
    static_cast<hkpStorageSampledHeightFieldShape *>(object)->~hkpStorageSampledHeightFieldShape();
}

void const * getVtablehkpStorageSampledHeightFieldShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpStorageSampledHeightFieldShape)];
    } storage;
    new (storage.bytes) hkpStorageSampledHeightFieldShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageSampledHeightFieldShapeTypeInfo(
    "hkpStorageSampledHeightFieldShape", finishLoadedObjecthkpStorageSampledHeightFieldShape, cleanupLoadedObjecthkpStorageSampledHeightFieldShape, getVtablehkpStorageSampledHeightFieldShape());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpStorageSampledHeightFieldShape::`RTTI Complete Object Locator'; // "??_R4hkpStorageSampledHeightFieldShape@@6B@"
// hkpStorageSampledHeightFieldShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpStorageSampledHeightFieldShape@@8"
// hkpStorageSampledHeightFieldShape::`RTTI Base Class Array'; // "??_R2hkpStorageSampledHeightFieldShape@@8"
// hkpStorageSampledHeightFieldShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpStorageSampledHeightFieldShape@@8"
// hkpSampledHeightFieldShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSampledHeightFieldShape@@8"
// hkpSampledHeightFieldShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSampledHeightFieldShape@@8"
// hkpSampledHeightFieldShape::`RTTI Base Class Array'; // "??_R2hkpSampledHeightFieldShape@@8"
// hkpHeightFieldShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpHeightFieldShape@@8"
// hkpHeightFieldShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpHeightFieldShape@@8"
// hkpHeightFieldShape::`RTTI Base Class Array'; // "??_R2hkpHeightFieldShape@@8"
// const hkpSampledHeightFieldShape::`RTTI Complete Object Locator'; // "??_R4hkpSampledHeightFieldShape@@6B@"
// const hkpHeightFieldShape::`RTTI Complete Object Locator'; // "??_R4hkpHeightFieldShape@@6B@"
// class hkpStorageSampledHeightFieldShape::`RTTI Type Descriptor'; // "??_R0?AVhkpStorageSampledHeightFieldShape@@@8"
// class hkpSampledHeightFieldShape::`RTTI Type Descriptor'; // "??_R0?AVhkpSampledHeightFieldShape@@@8"
// class hkpHeightFieldShape::`RTTI Type Descriptor'; // "??_R0?AVhkpHeightFieldShape@@@8"
// class hkClass const hkpStorageSampledHeightFieldShapeClass; // "?hkpStorageSampledHeightFieldShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageSampledHeightFieldShapeTypeInfo; // "?hkpStorageSampledHeightFieldShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpStorageSampledHeightFieldShape::staticClass(void);
// void finishLoadedObjecthkpStorageSampledHeightFieldShape(void *, int);
// void cleanupLoadedObjecthkpStorageSampledHeightFieldShape(void *);
// void const * getVtablehkpStorageSampledHeightFieldShape(void);
// public: hkpStorageSampledHeightFieldShape::hkpStorageSampledHeightFieldShape(class hkFinishLoadedObjectFlag);
// public: hkpSampledHeightFieldShape::hkpSampledHeightFieldShape(class hkFinishLoadedObjectFlag);
// public: hkpHeightFieldShape::hkpHeightFieldShape(class hkFinishLoadedObjectFlag);
// merged_83F759E0;
// public: virtual hkpHeightFieldShape::~hkpHeightFieldShape(void);
// merged_83F75A50;
// merged_83F75A98;
// public: virtual hkpStorageSampledHeightFieldShape::~hkpStorageSampledHeightFieldShape(void);
// public: virtual float hkpStorageSampledHeightFieldShape::getHeightAtImpl(int, int) const;
// public: virtual class hkBool hkpStorageSampledHeightFieldShape::getTriangleFlipImpl(void) const;
// public: hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>(void);
// public: void hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::operator=(enum hkpSampledHeightFieldShape::HeightFieldType);
// public: hkArray<float, struct hkContainerHeapAllocator>::hkArray<float, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<float>::hkArrayBase<float>(class hkFinishLoadedObjectFlag);
// public: float const & hkArrayBase<float>::operator[](int) const;

//public: static class hkClass const & hkpStorageSampledHeightFieldShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpStorageSampledHeightFieldShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpStorageSampledHeightFieldShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageSampledHeightFieldShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageSampledHeightFieldShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageSampledHeightFieldShape@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageSampledHeightFieldShape(void)
//{
//    mangled_ppc("?getVtablehkpStorageSampledHeightFieldShape@@YAPBXXZ");
//};

//public: hkpStorageSampledHeightFieldShape::hkpStorageSampledHeightFieldShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpStorageSampledHeightFieldShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpSampledHeightFieldShape::hkpSampledHeightFieldShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSampledHeightFieldShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpHeightFieldShape::hkpHeightFieldShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpHeightFieldShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F759E0
//{
//    mangled_ppc("merged_83F759E0");
//};

//public: virtual hkpHeightFieldShape::~hkpHeightFieldShape(void)
//{
//    mangled_ppc("??1hkpHeightFieldShape@@UAA@XZ");
//};

//merged_83F75A50
//{
//    mangled_ppc("merged_83F75A50");
//};

//merged_83F75A98
//{
//    mangled_ppc("merged_83F75A98");
//};

//public: virtual hkpStorageSampledHeightFieldShape::~hkpStorageSampledHeightFieldShape(void)
//{
//    mangled_ppc("??1hkpStorageSampledHeightFieldShape@@UAA@XZ");
//};

//public: virtual float hkpStorageSampledHeightFieldShape::getHeightAtImpl(int, int) const
//{
//    mangled_ppc("?getHeightAtImpl@hkpStorageSampledHeightFieldShape@@UBAMHH@Z");
//};

//public: virtual class hkBool hkpStorageSampledHeightFieldShape::getTriangleFlipImpl(void) const
//{
//    mangled_ppc("?getTriangleFlipImpl@hkpStorageSampledHeightFieldShape@@UBA?AVhkBool@@XZ");
//};

//public: hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4HeightFieldType@hkpSampledHeightFieldShape@@E@@QAA@XZ");
//};

//public: void hkEnum<enum hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::operator=(enum hkpSampledHeightFieldShape::HeightFieldType)
//{
//    mangled_ppc("??4?$hkEnum@W4HeightFieldType@hkpSampledHeightFieldShape@@E@@QAAXW4HeightFieldType@hkpSampledHeightFieldShape@@@Z");
//};

//public: hkArray<float, struct hkContainerHeapAllocator>::hkArray<float, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@MUhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<float>::hkArrayBase<float>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@M@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: float const & hkArrayBase<float>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@M@@QBAABMH@Z");
//};

