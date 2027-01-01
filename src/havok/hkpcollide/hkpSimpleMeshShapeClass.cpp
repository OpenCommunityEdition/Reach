/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpSimpleMeshShapeClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkpSimpleMeshShapeDefaults const hkpSimpleMeshShapeDefaultValues =
{
    { -1, -1, -1, -1, offsetof(hkpSimpleMeshShapeDefaults, weldingType) },
    hkpWeldingUtility::WELDING_TYPE_NONE
};

static hkInternalClassMember const hkpSimpleMeshShapeTriangleClass_Members[] =
{
    { "a", 0, 0, 7, 0, 0, 0, offsetof(hkpSimpleMeshShape::Triangle, m_a), 0 },
    { "b", 0, 0, 7, 0, 0, 0, offsetof(hkpSimpleMeshShape::Triangle, m_b), 0 },
    { "c", 0, 0, 7, 0, 0, 0, offsetof(hkpSimpleMeshShape::Triangle, m_c), 0 },
    { "weldingInfo", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleMeshShape::Triangle, m_weldingInfo), 0 },
};

hkClass const hkpSimpleMeshShapeTriangleClass(
    "hkpSimpleMeshShapeTriangle", 0, sizeof(hkpSimpleMeshShape::Triangle), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleMeshShapeTriangleClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpSimpleMeshShape::Triangle::staticClass()
{
    return hkpSimpleMeshShapeTriangleClass;
}

void cleanupLoadedObjecthkpSimpleMeshShapeTriangle(void * object)
{
    static_cast<hkpSimpleMeshShape::Triangle *>(object)->~Triangle();
}

hkTypeInfo const hkpSimpleMeshShapeTriangleTypeInfo(
    "hkpSimpleMeshShapeTriangle", 0, cleanupLoadedObjecthkpSimpleMeshShapeTriangle, 0);

static hkInternalClassMember hkpSimpleMeshShapeClass_Members[] =
{
    { "vertices", 0, 0, 22, 12, 0, 0, offsetof(hkpSimpleMeshShape, m_vertices), 0 },
    { "triangles", &hkpSimpleMeshShapeTriangleClass, 0, 22, 25, 0, 0, offsetof(hkpSimpleMeshShape, m_triangles), 0 },
    { "materialIndices", 0, 0, 22, 4, 0, 0, offsetof(hkpSimpleMeshShape, m_materialIndices), 0 },
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpSimpleMeshShape, m_radius), 0 },
    { "weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, 24, 4, 0, 0, offsetof(hkpSimpleMeshShape, m_weldingType), 0 },
};

hkClass const hkpSimpleMeshShapeClass(
    "hkpSimpleMeshShape", &hkpShapeCollectionClass, sizeof(hkpSimpleMeshShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleMeshShapeClass_Members), 5,
    &hkpSimpleMeshShapeDefaultValues, 0, 0, 0);

hkClass const & hkpSimpleMeshShape::staticClass()
{
    return hkpSimpleMeshShapeClass;
}

void finishLoadedObjecthkpSimpleMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSimpleMeshShape(flag);
}

void cleanupLoadedObjecthkpSimpleMeshShape(void * object)
{
    static_cast<hkpSimpleMeshShape *>(object)->~hkpSimpleMeshShape();
}

void const * getVtablehkpSimpleMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSimpleMeshShape)];
    } storage;
    new (storage.bytes) hkpSimpleMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSimpleMeshShapeTypeInfo(
    "hkpSimpleMeshShape", finishLoadedObjecthkpSimpleMeshShape, cleanupLoadedObjecthkpSimpleMeshShape, getVtablehkpSimpleMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSimpleMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpSimpleMeshShape@@6BhkpShapeContainer@@@"
// const hkpSimpleMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpSimpleMeshShape@@6BhkpShape@@@"
// const hkpShapeCollection::`vftable'{for `hkpShapeContainer'}; // "??_7hkpShapeCollection@@6BhkpShapeContainer@@@"
// const hkpShapeCollection::`vftable'{for `hkpShape'}; // "??_7hkpShapeCollection@@6BhkpShape@@@"
// const hkpSimpleMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpSimpleMeshShape@@6BhkpShape@@@"
// hkpSimpleMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSimpleMeshShape@@8"
// hkpSimpleMeshShape::`RTTI Base Class Array'; // "??_R2hkpSimpleMeshShape@@8"
// hkpSimpleMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSimpleMeshShape@@8"
// hkpShapeCollection::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpShapeCollection@@8"
// hkpShapeCollection::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpShapeCollection@@8"
// hkpShapeCollection::`RTTI Base Class Array'; // "??_R2hkpShapeCollection@@8"
// hkpShapeContainer::`RTTI Base Class Descriptor at (16, -1, 0, 64)'; // "??_R1BA@?0A@EA@hkpShapeContainer@@8"
// const hkpSimpleMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpSimpleMeshShape@@6BhkpShapeContainer@@@"
// const hkpShapeCollection::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpShapeCollection@@6BhkpShape@@@"
// const hkpShapeCollection::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpShapeCollection@@6BhkpShapeContainer@@@"
// class hkpSimpleMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpSimpleMeshShape@@@8"
// class hkpShapeCollection::`RTTI Type Descriptor'; // "??_R0?AVhkpShapeCollection@@@8"
// class hkClass const hkpSimpleMeshShapeTriangleClass; // "?hkpSimpleMeshShapeTriangleClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSimpleMeshShapeTriangleTypeInfo; // "?hkpSimpleMeshShapeTriangleTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpSimpleMeshShapeClass; // "?hkpSimpleMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSimpleMeshShapeTypeInfo; // "?hkpSimpleMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSimpleMeshShape::Triangle::staticClass(void);
// public: static class hkClass const & hkpSimpleMeshShape::staticClass(void);
// void cleanupLoadedObjecthkpSimpleMeshShapeTriangle(void *);
// void finishLoadedObjecthkpSimpleMeshShape(void *, int);
// void cleanupLoadedObjecthkpSimpleMeshShape(void *);
// void const * getVtablehkpSimpleMeshShape(void);
// public: hkpSimpleMeshShape::hkpSimpleMeshShape(class hkFinishLoadedObjectFlag);
// merged_83F72AB0;
// public: virtual hkpSimpleMeshShape::~hkpSimpleMeshShape(void);
// public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::hkArrayBase<struct hkpSimpleMeshShape::Triangle>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::~hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::~hkArrayBase<struct hkpSimpleMeshShape::Triangle>(void);
// public: void hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpSimpleMeshShape::Triangle>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpSimpleMeshShape::Triangle>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpSimpleMeshShape::Triangle>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpSimpleMeshShape::Triangle>(struct hkpSimpleMeshShape::Triangle *, int, struct hkTraitBool<0>);
// [thunk]: public: virtual void * hkpSimpleMeshShape::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpSimpleMeshShape::Triangle::staticClass(void)
//{
//    mangled_ppc("?staticClass@Triangle@hkpSimpleMeshShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpSimpleMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSimpleMeshShape@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpSimpleMeshShapeTriangle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSimpleMeshShapeTriangle@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpSimpleMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSimpleMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSimpleMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSimpleMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkpSimpleMeshShape(void)
//{
//    mangled_ppc("?getVtablehkpSimpleMeshShape@@YAPBXXZ");
//};

//public: hkpSimpleMeshShape::hkpSimpleMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSimpleMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F72AB0
//{
//    mangled_ppc("merged_83F72AB0");
//};

//public: virtual hkpSimpleMeshShape::~hkpSimpleMeshShape(void)
//{
//    mangled_ppc("??1hkpSimpleMeshShape@@UAA@XZ");
//};

//public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UTriangle@hkpSimpleMeshShape@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::hkArrayBase<struct hkpSimpleMeshShape::Triangle>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::~hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UTriangle@hkpSimpleMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpSimpleMeshShape::Triangle>::~hkArrayBase<struct hkpSimpleMeshShape::Triangle>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpSimpleMeshShape::Triangle, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UTriangle@hkpSimpleMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpSimpleMeshShape::Triangle>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpSimpleMeshShape::Triangle>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpSimpleMeshShape::Triangle>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UTriangle@hkpSimpleMeshShape@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpSimpleMeshShape::Triangle>(struct hkpSimpleMeshShape::Triangle *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UTriangle@hkpSimpleMeshShape@@@hkArrayUtil@@SAXPAUTriangle@hkpSimpleMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//[thunk]: public: virtual void * hkpSimpleMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpSimpleMeshShape@@WBA@AAPAXI@Z");
//};

