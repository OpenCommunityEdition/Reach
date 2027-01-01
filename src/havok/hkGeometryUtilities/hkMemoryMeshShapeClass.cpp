/* ---------- headers */

#include "havok\hkGeometryUtilities\hkMemoryMeshShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const * hkMemoryMeshShape::getClassType() const
{
    return &hkMemoryMeshShapeClass;
}

hkInternalClassMember const hkMemoryMeshShape::Members[] =
{
    { "sections", &hkMeshSectionCinfoClass, 0, 22, 25, 0, 0, offsetof(hkMemoryMeshShape, m_sections), 0 },
    { "indices16", 0, 0, 22, 6, 0, 0, offsetof(hkMemoryMeshShape, m_indices16), 0 },
    { "indices32", 0, 0, 22, 8, 0, 0, offsetof(hkMemoryMeshShape, m_indices32), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkMemoryMeshShape, m_name), 0 },
};

hkClass const hkMemoryMeshShapeClass(
    "hkMemoryMeshShape", &hkMeshShapeClass, sizeof(hkMemoryMeshShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMemoryMeshShape::Members), 4,
    0, 0, 0, 0);

hkClass const & hkMemoryMeshShape::staticClass()
{
    return hkMemoryMeshShapeClass;
}

void finishLoadedObjecthkMemoryMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMemoryMeshShape(flag);
}

void cleanupLoadedObjecthkMemoryMeshShape(void * object)
{
    static_cast<hkMemoryMeshShape *>(object)->~hkMemoryMeshShape();
}

void const * getVtablehkMemoryMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkMemoryMeshShape)];
    } storage;
    new (storage.bytes) hkMemoryMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkMemoryMeshShapeTypeInfo(
    "hkMemoryMeshShape", finishLoadedObjecthkMemoryMeshShape, cleanupLoadedObjecthkMemoryMeshShape, getVtablehkMemoryMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkMemoryMeshShape::Members; // "?Members@hkMemoryMeshShape@@2QBUhkInternalClassMember@@B"
// const hkMemoryMeshShape::`RTTI Complete Object Locator'; // "??_R4hkMemoryMeshShape@@6B@"
// hkMemoryMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMemoryMeshShape@@8"
// hkMemoryMeshShape::`RTTI Base Class Array'; // "??_R2hkMemoryMeshShape@@8"
// hkMemoryMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMemoryMeshShape@@8"
// hkMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMeshShape@@8"
// hkMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMeshShape@@8"
// hkMeshShape::`RTTI Base Class Array'; // "??_R2hkMeshShape@@8"
// const hkMeshShape::`RTTI Complete Object Locator'; // "??_R4hkMeshShape@@6B@"
// class hkMemoryMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkMemoryMeshShape@@@8"
// class hkMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkMeshShape@@@8"
// class hkClass const hkMemoryMeshShapeClass; // "?hkMemoryMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkMemoryMeshShapeTypeInfo; // "?hkMemoryMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkMemoryMeshShape::staticClass(void);
// void finishLoadedObjecthkMemoryMeshShape(void *, int);
// void cleanupLoadedObjecthkMemoryMeshShape(void *);
// void const * getVtablehkMemoryMeshShape(void);
// public: static void * hkMemoryMeshShape::operator new(unsigned int, void *);
// public: hkMemoryMeshShape::hkMemoryMeshShape(class hkFinishLoadedObjectFlag);
// public: hkMeshShape::hkMeshShape(class hkFinishLoadedObjectFlag);
// public: virtual char const * hkMeshShape::getName(void) const;
// public: virtual void hkMeshShape::setName(char const *) const;
// merged_84828E00;
// public: static void hkMeshShape::operator delete(void *);
// public: virtual hkMeshShape::~hkMeshShape(void);
// public: virtual class hkClass const * hkMemoryMeshShape::getClassType(void) const;
// public: virtual char const * hkMemoryMeshShape::getName(void) const;
// merged_84828F08;
// public: static void hkMemoryMeshShape::operator delete(void *);
// public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkMeshSectionCinfo>::hkArrayBase<struct hkMeshSectionCinfo>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkMemoryMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMemoryMeshShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkMemoryMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMemoryMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMemoryMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMemoryMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkMemoryMeshShape(void)
//{
//    mangled_ppc("?getVtablehkMemoryMeshShape@@YAPBXXZ");
//};

//public: static void * hkMemoryMeshShape::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMemoryMeshShape@@SAPAXIPAX@Z");
//};

//public: hkMemoryMeshShape::hkMemoryMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkMemoryMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkMeshShape::hkMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual char const * hkMeshShape::getName(void) const
//{
//    mangled_ppc("?getName@hkMeshShape@@UBAPBDXZ");
//};

//public: virtual void hkMeshShape::setName(char const *) const
//{
//    mangled_ppc("?setName@hkMeshShape@@UBAXPBD@Z");
//};

//merged_84828E00
//{
//    mangled_ppc("merged_84828E00");
//};

//public: static void hkMeshShape::operator delete(void *)
//{
//    mangled_ppc("??3hkMeshShape@@SAXPAX@Z");
//};

//public: virtual hkMeshShape::~hkMeshShape(void)
//{
//    mangled_ppc("??1hkMeshShape@@UAA@XZ");
//};

//public: virtual class hkClass const * hkMemoryMeshShape::getClassType(void) const
//{
//    mangled_ppc("?getClassType@hkMemoryMeshShape@@UBAPBVhkClass@@XZ");
//};

//public: virtual char const * hkMemoryMeshShape::getName(void) const
//{
//    mangled_ppc("?getName@hkMemoryMeshShape@@UBAPBDXZ");
//};

//merged_84828F08
//{
//    mangled_ppc("merged_84828F08");
//};

//public: static void hkMemoryMeshShape::operator delete(void *)
//{
//    mangled_ppc("??3hkMemoryMeshShape@@SAXPAX@Z");
//};

//public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkMeshSectionCinfo>::hkArrayBase<struct hkMeshSectionCinfo>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkMeshSectionCinfo@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

