/* ---------- headers */

#include "havok\hkpcollide\hkpConvexPieceMeshShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkpConvexPieceMeshShape::Members[] =
{
    { "convexPieceStream", &hkpConvexPieceStreamDataClass, 0, 20, 25, 0, 0, offsetof(hkpConvexPieceMeshShape, m_convexPieceStream), 0 },
    { "displayMesh", &hkpShapeCollectionClass, 0, 20, 25, 0, 0, offsetof(hkpConvexPieceMeshShape, m_displayMesh), 0 },
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpConvexPieceMeshShape, m_radius), 0 }
};

hkClass const hkpConvexPieceMeshShapeClass(
    "hkpConvexPieceMeshShape", &hkpShapeCollectionClass, sizeof(hkpConvexPieceMeshShape), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpConvexPieceMeshShape::Members), 3, 0, 0, 0, 0);

hkClass const & hkpConvexPieceMeshShape::staticClass()
{
    return hkpConvexPieceMeshShapeClass;
}

void finishLoadedObjecthkpConvexPieceMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexPieceMeshShape(flag);
}

void cleanupLoadedObjecthkpConvexPieceMeshShape(void * object)
{
    static_cast<hkpConvexPieceMeshShape *>(object)->~hkpConvexPieceMeshShape();
}

void const * getVtablehkpConvexPieceMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpConvexPieceMeshShape)];
    } storage;
    new (storage.bytes) hkpConvexPieceMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexPieceMeshShapeTypeInfo("hkpConvexPieceMeshShape", finishLoadedObjecthkpConvexPieceMeshShape, cleanupLoadedObjecthkpConvexPieceMeshShape, getVtablehkpConvexPieceMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConvexPieceMeshShape::Members; // "?Members@hkpConvexPieceMeshShape@@2QBUhkInternalClassMember@@B"
// const hkpConvexPieceMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpConvexPieceMeshShape@@6BhkpShapeContainer@@@"
// const hkpConvexPieceMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpConvexPieceMeshShape@@6BhkpShape@@@"
// const hkpConvexPieceMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpConvexPieceMeshShape@@6BhkpShape@@@"
// hkpConvexPieceMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexPieceMeshShape@@8"
// hkpConvexPieceMeshShape::`RTTI Base Class Array'; // "??_R2hkpConvexPieceMeshShape@@8"
// hkpConvexPieceMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexPieceMeshShape@@8"
// const hkpConvexPieceMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpConvexPieceMeshShape@@6BhkpShapeContainer@@@"
// class hkpConvexPieceMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexPieceMeshShape@@@8"
// class hkClass const hkpConvexPieceMeshShapeClass; // "?hkpConvexPieceMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexPieceMeshShapeTypeInfo; // "?hkpConvexPieceMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexPieceMeshShape::staticClass(void);
// void finishLoadedObjecthkpConvexPieceMeshShape(void *, int);
// void cleanupLoadedObjecthkpConvexPieceMeshShape(void *);
// void const * getVtablehkpConvexPieceMeshShape(void);
// public: static void * hkpConvexPieceMeshShape::operator new(unsigned int, void *);
// public: hkpConvexPieceMeshShape::hkpConvexPieceMeshShape(class hkFinishLoadedObjectFlag);
// merged_83F78580;
// public: static void hkpConvexPieceMeshShape::operator delete(void *);
// [thunk]: public: virtual void * hkpConvexPieceMeshShape::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpConvexPieceMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexPieceMeshShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConvexPieceMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexPieceMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexPieceMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexPieceMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexPieceMeshShape(void)
//{
//    mangled_ppc("?getVtablehkpConvexPieceMeshShape@@YAPBXXZ");
//};

//public: static void * hkpConvexPieceMeshShape::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConvexPieceMeshShape@@SAPAXIPAX@Z");
//};

//public: hkpConvexPieceMeshShape::hkpConvexPieceMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConvexPieceMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F78580
//{
//    mangled_ppc("merged_83F78580");
//};

//public: static void hkpConvexPieceMeshShape::operator delete(void *)
//{
//    mangled_ppc("??3hkpConvexPieceMeshShape@@SAXPAX@Z");
//};

//[thunk]: public: virtual void * hkpConvexPieceMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConvexPieceMeshShape@@WBA@AAPAXI@Z");
//};

