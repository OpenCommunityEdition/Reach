#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpcollide\hkpTriSampledHeightFieldCollectionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpTriSampledHeightFieldCollection::Members[] =
{
    { "heightfield", &hkpSampledHeightFieldShapeClass, 0, 20, 25, 0, 0, offsetof(hkpTriSampledHeightFieldCollection, m_heightfield), 0 },
    { "childSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpTriSampledHeightFieldCollection, m_childSize), 0 },
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpTriSampledHeightFieldCollection, m_radius), 0 },
    { "weldingInfo", 0, 0, 22, 6, 0, 0, offsetof(hkpTriSampledHeightFieldCollection, m_weldingInfo), 0 },
    { "triangleExtrusion", 0, 0, 12, 0, 0, 0, offsetof(hkpTriSampledHeightFieldCollection, m_triangleExtrusion), 0 },
};

hkClass const hkpTriSampledHeightFieldCollectionClass(
    "hkpTriSampledHeightFieldCollection", &hkpShapeCollectionClass, sizeof(hkpTriSampledHeightFieldCollection), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTriSampledHeightFieldCollection::Members), 5,
    0, 0, 0, 0);

hkClass const & hkpTriSampledHeightFieldCollection::staticClass()
{
    return hkpTriSampledHeightFieldCollectionClass;
}

void finishLoadedObjecthkpTriSampledHeightFieldCollection(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTriSampledHeightFieldCollection(flag);
}

void cleanupLoadedObjecthkpTriSampledHeightFieldCollection(void * object)
{
    static_cast<hkpTriSampledHeightFieldCollection *>(object)->~hkpTriSampledHeightFieldCollection();
}

void const * getVtablehkpTriSampledHeightFieldCollection()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpTriSampledHeightFieldCollection)];
    } storage;
    new (storage.bytes) hkpTriSampledHeightFieldCollection(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTriSampledHeightFieldCollectionTypeInfo(
    "hkpTriSampledHeightFieldCollection", finishLoadedObjecthkpTriSampledHeightFieldCollection, cleanupLoadedObjecthkpTriSampledHeightFieldCollection, getVtablehkpTriSampledHeightFieldCollection());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpTriSampledHeightFieldCollection::Members; // "?Members@hkpTriSampledHeightFieldCollection@@2QBUhkInternalClassMember@@B"
// const hkpTriSampledHeightFieldCollection::`vftable'{for `hkpShapeContainer'}; // "??_7hkpTriSampledHeightFieldCollection@@6BhkpShapeContainer@@@"
// const hkpTriSampledHeightFieldCollection::`vftable'{for `hkpShape'}; // "??_7hkpTriSampledHeightFieldCollection@@6BhkpShape@@@"
// const hkpTriSampledHeightFieldCollection::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpTriSampledHeightFieldCollection@@6BhkpShape@@@"
// hkpTriSampledHeightFieldCollection::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpTriSampledHeightFieldCollection@@8"
// hkpTriSampledHeightFieldCollection::`RTTI Base Class Array'; // "??_R2hkpTriSampledHeightFieldCollection@@8"
// hkpTriSampledHeightFieldCollection::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpTriSampledHeightFieldCollection@@8"
// const hkpTriSampledHeightFieldCollection::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpTriSampledHeightFieldCollection@@6BhkpShapeContainer@@@"
// class hkpTriSampledHeightFieldCollection::`RTTI Type Descriptor'; // "??_R0?AVhkpTriSampledHeightFieldCollection@@@8"
// class hkClass const hkpTriSampledHeightFieldCollectionClass; // "?hkpTriSampledHeightFieldCollectionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTriSampledHeightFieldCollectionTypeInfo; // "?hkpTriSampledHeightFieldCollectionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpTriSampledHeightFieldCollection::staticClass(void);
// void finishLoadedObjecthkpTriSampledHeightFieldCollection(void *, int);
// void cleanupLoadedObjecthkpTriSampledHeightFieldCollection(void *);
// void const * getVtablehkpTriSampledHeightFieldCollection(void);
// public: hkpTriSampledHeightFieldCollection::hkpTriSampledHeightFieldCollection(class hkFinishLoadedObjectFlag);
// merged_83F752D8;
// [thunk]: public: virtual void * hkpTriSampledHeightFieldCollection::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpTriSampledHeightFieldCollection::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTriSampledHeightFieldCollection@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpTriSampledHeightFieldCollection(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTriSampledHeightFieldCollection@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTriSampledHeightFieldCollection(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTriSampledHeightFieldCollection@@YAXPAX@Z");
//};

//void const * getVtablehkpTriSampledHeightFieldCollection(void)
//{
//    mangled_ppc("?getVtablehkpTriSampledHeightFieldCollection@@YAPBXXZ");
//};

//public: hkpTriSampledHeightFieldCollection::hkpTriSampledHeightFieldCollection(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTriSampledHeightFieldCollection@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F752D8
//{
//    mangled_ppc("merged_83F752D8");
//};

//[thunk]: public: virtual void * hkpTriSampledHeightFieldCollection::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpTriSampledHeightFieldCollection@@WBA@AAPAXI@Z");
//};

