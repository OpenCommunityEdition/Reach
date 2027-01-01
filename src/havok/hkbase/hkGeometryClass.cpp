/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkGeometryClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkGeometryTriangleClass_Members[] =
{
    { "a", 0, 0, 7, 0, 0, 0, offsetof(hkGeometry::Triangle, m_a), 0 },
    { "b", 0, 0, 7, 0, 0, 0, offsetof(hkGeometry::Triangle, m_b), 0 },
    { "c", 0, 0, 7, 0, 0, 0, offsetof(hkGeometry::Triangle, m_c), 0 },
    { "material", 0, 0, 7, 0, 0, 0, offsetof(hkGeometry::Triangle, m_material), 0 },
};

hkClass const hkGeometryTriangleClass(
    "hkGeometryTriangle", 0, sizeof(hkGeometry::Triangle), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkGeometryTriangleClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkGeometry::Triangle::staticClass()
{
    return hkGeometryTriangleClass;
}

void cleanupLoadedObjecthkGeometryTriangle(void * object)
{
    static_cast<hkGeometry::Triangle *>(object)->~Triangle();
}

hkTypeInfo const hkGeometryTriangleTypeInfo(
    "hkGeometryTriangle", 0, cleanupLoadedObjecthkGeometryTriangle, 0);

static hkInternalClassMember const hkGeometryClass_Members[] =
{
    { "vertices", 0, 0, 22, 12, 0, 0, offsetof(hkGeometry, m_vertices), 0 },
    { "triangles", &hkGeometryTriangleClass, 0, 22, 25, 0, 0, offsetof(hkGeometry, m_triangles), 0 },
};

hkClass const hkGeometryClass(
    "hkGeometry", 0, sizeof(hkGeometry), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkGeometryClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkGeometry::staticClass()
{
    return hkGeometryClass;
}

void finishLoadedObjecthkGeometry(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkGeometry(flag);
}

void cleanupLoadedObjecthkGeometry(void * object)
{
    static_cast<hkGeometry *>(object)->~hkGeometry();
}

hkTypeInfo const hkGeometryTypeInfo(
    "hkGeometry", finishLoadedObjecthkGeometry, cleanupLoadedObjecthkGeometry, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkGeometryTriangleClass; // "?hkGeometryTriangleClass@@3VhkClass@@B"
// class hkTypeInfo const hkGeometryTriangleTypeInfo; // "?hkGeometryTriangleTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkGeometryClass; // "?hkGeometryClass@@3VhkClass@@B"
// class hkTypeInfo const hkGeometryTypeInfo; // "?hkGeometryTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkGeometry::Triangle::staticClass(void);
// public: static class hkClass const & hkGeometry::staticClass(void);
// void cleanupLoadedObjecthkGeometryTriangle(void *);
// void finishLoadedObjecthkGeometry(void *, int);
// void cleanupLoadedObjecthkGeometry(void *);
// public: static void * hkGeometry::operator new(unsigned int, void *);
// public: hkGeometry::hkGeometry(class hkFinishLoadedObjectFlag);
// public: void * hkGeometry::`scalar deleting destructor'(unsigned int);
// public: static void hkGeometry::operator delete(void *);
// public: hkGeometry::~hkGeometry(void);
// public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::hkArray<class hkVector4, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkVector4>::hkArrayBase<class hkVector4>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkGeometry::Triangle>::hkArrayBase<struct hkGeometry::Triangle>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::~hkArray<class hkVector4, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkVector4>::~hkArrayBase<class hkVector4>(void);
// public: hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::~hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkGeometry::Triangle>::~hkArrayBase<struct hkGeometry::Triangle>(void);
// public: void hkArray<class hkVector4, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkVector4>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkGeometry::Triangle>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkVector4>::clear(void);
// public: void hkArrayBase<struct hkGeometry::Triangle>::clear(void);
// public: static void hkArrayUtil::destruct<class hkVector4>(class hkVector4*, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<struct hkGeometry::Triangle>(struct hkGeometry::Triangle *, int, struct hkTraitBool<1>);

//public: static class hkClass const & hkGeometry::Triangle::staticClass(void)
//{
//    mangled_ppc("?staticClass@Triangle@hkGeometry@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkGeometry::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkGeometry@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkGeometryTriangle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkGeometryTriangle@@YAXPAX@Z");
//};

//void finishLoadedObjecthkGeometry(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkGeometry@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkGeometry(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkGeometry@@YAXPAX@Z");
//};

//public: static void * hkGeometry::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkGeometry@@SAPAXIPAX@Z");
//};

//public: hkGeometry::hkGeometry(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkGeometry@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkGeometry::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkGeometry@@QAAPAXI@Z");
//};

//public: static void hkGeometry::operator delete(void *)
//{
//    mangled_ppc("??3hkGeometry@@SAXPAX@Z");
//};

//public: hkGeometry::~hkGeometry(void)
//{
//    mangled_ppc("??1hkGeometry@@QAA@XZ");
//};

//public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::hkArray<class hkVector4, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UTriangle@hkGeometry@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkVector4>::hkArrayBase<class hkVector4>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkVector4@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkGeometry::Triangle>::hkArrayBase<struct hkGeometry::Triangle>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UTriangle@hkGeometry@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkVector4, struct hkContainerHeapAllocator>::~hkArray<class hkVector4, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkVector4>::~hkArrayBase<class hkVector4>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@VhkVector4@@@@QAA@XZ");
//};

//public: hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::~hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UTriangle@hkGeometry@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkGeometry::Triangle>::~hkArrayBase<struct hkGeometry::Triangle>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UTriangle@hkGeometry@@@@QAA@XZ");
//};

//public: void hkArray<class hkVector4, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UTriangle@hkGeometry@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkVector4>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@VhkVector4@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkGeometry::Triangle>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UTriangle@hkGeometry@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkVector4>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@VhkVector4@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkGeometry::Triangle>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UTriangle@hkGeometry@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkVector4>(class hkVector4*, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@VhkVector4@@@hkArrayUtil@@SAXPAVhkVector4@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkGeometry::Triangle>(struct hkGeometry::Triangle *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@UTriangle@hkGeometry@@@hkArrayUtil@@SAXPAUTriangle@hkGeometry@@HU?$hkTraitBool@$00@@@Z");
//};

