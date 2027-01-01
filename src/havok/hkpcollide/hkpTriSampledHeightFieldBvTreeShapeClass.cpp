/* ---------- headers */

#include "havok\hkpcollide\hkpTriSampledHeightFieldBvTreeShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkpTriSampledHeightFieldBvTreeShape::Members[] =
{
    { "childContainer", &hkpSingleShapeContainerClass, 0, 25, 0, 0, 0, offsetof(hkpTriSampledHeightFieldBvTreeShape, m_childContainer), 0 },
    { "childSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpTriSampledHeightFieldBvTreeShape, m_childSize), 0 },
    { "wantAabbRejectionTest", 0, 0, 1, 0, 0, 0, offsetof(hkpTriSampledHeightFieldBvTreeShape, m_wantAabbRejectionTest), 0 },
    { "padding", 0, 0, 4, 0, 12, 0, offsetof(hkpTriSampledHeightFieldBvTreeShape, m_padding), 0 }
};

hkClass const hkpTriSampledHeightFieldBvTreeShapeClass(
    "hkpTriSampledHeightFieldBvTreeShape", &hkpBvTreeShapeClass, sizeof(hkpTriSampledHeightFieldBvTreeShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTriSampledHeightFieldBvTreeShape::Members), 4,
    0, 0, 0, 0);

hkClass const & hkpTriSampledHeightFieldBvTreeShape::staticClass()
{
    return hkpTriSampledHeightFieldBvTreeShapeClass;
}

void finishLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTriSampledHeightFieldBvTreeShape(flag);
}

void cleanupLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void * object)
{
    static_cast<hkpTriSampledHeightFieldBvTreeShape *>(object)->~hkpTriSampledHeightFieldBvTreeShape();
}

void const * getVtablehkpTriSampledHeightFieldBvTreeShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpTriSampledHeightFieldBvTreeShape)];
    } storage;
    new (storage.bytes) hkpTriSampledHeightFieldBvTreeShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTriSampledHeightFieldBvTreeShapeTypeInfo("hkpTriSampledHeightFieldBvTreeShape", finishLoadedObjecthkpTriSampledHeightFieldBvTreeShape, cleanupLoadedObjecthkpTriSampledHeightFieldBvTreeShape, getVtablehkpTriSampledHeightFieldBvTreeShape());


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpTriSampledHeightFieldBvTreeShape::Members; // "?Members@hkpTriSampledHeightFieldBvTreeShape@@2QBUhkInternalClassMember@@B"
// const hkpTriSampledHeightFieldBvTreeShape::`RTTI Complete Object Locator'; // "??_R4hkpTriSampledHeightFieldBvTreeShape@@6B@"
// hkpTriSampledHeightFieldBvTreeShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpTriSampledHeightFieldBvTreeShape@@8"
// hkpTriSampledHeightFieldBvTreeShape::`RTTI Base Class Array'; // "??_R2hkpTriSampledHeightFieldBvTreeShape@@8"
// hkpTriSampledHeightFieldBvTreeShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpTriSampledHeightFieldBvTreeShape@@8"
// class hkpTriSampledHeightFieldBvTreeShape::`RTTI Type Descriptor'; // "??_R0?AVhkpTriSampledHeightFieldBvTreeShape@@@8"
// class hkClass const hkpTriSampledHeightFieldBvTreeShapeClass; // "?hkpTriSampledHeightFieldBvTreeShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTriSampledHeightFieldBvTreeShapeTypeInfo; // "?hkpTriSampledHeightFieldBvTreeShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpTriSampledHeightFieldBvTreeShape::staticClass(void);
// void finishLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void *, int);
// void cleanupLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void *);
// void const * getVtablehkpTriSampledHeightFieldBvTreeShape(void);
// public: hkpTriSampledHeightFieldBvTreeShape::hkpTriSampledHeightFieldBvTreeShape(class hkFinishLoadedObjectFlag);
// merged_83F754D8;
// public: virtual hkpTriSampledHeightFieldBvTreeShape::~hkpTriSampledHeightFieldBvTreeShape(void);
// public: virtual class hkpShapeContainer const * hkpTriSampledHeightFieldBvTreeShape::getContainer(void) const;
// public: class hkpTriSampledHeightFieldCollection const * hkpTriSampledHeightFieldBvTreeShape::getShapeCollection(void) const;

//public: static class hkClass const & hkpTriSampledHeightFieldBvTreeShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTriSampledHeightFieldBvTreeShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTriSampledHeightFieldBvTreeShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTriSampledHeightFieldBvTreeShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTriSampledHeightFieldBvTreeShape@@YAXPAX@Z");
//};

//void const * getVtablehkpTriSampledHeightFieldBvTreeShape(void)
//{
//    mangled_ppc("?getVtablehkpTriSampledHeightFieldBvTreeShape@@YAPBXXZ");
//};

//public: hkpTriSampledHeightFieldBvTreeShape::hkpTriSampledHeightFieldBvTreeShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTriSampledHeightFieldBvTreeShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F754D8
//{
//    mangled_ppc("merged_83F754D8");
//};

//public: virtual hkpTriSampledHeightFieldBvTreeShape::~hkpTriSampledHeightFieldBvTreeShape(void)
//{
//    mangled_ppc("??1hkpTriSampledHeightFieldBvTreeShape@@UAA@XZ");
//};

//public: virtual class hkpShapeContainer const * hkpTriSampledHeightFieldBvTreeShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpTriSampledHeightFieldBvTreeShape@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: class hkpTriSampledHeightFieldCollection const * hkpTriSampledHeightFieldBvTreeShape::getShapeCollection(void) const
//{
//    mangled_ppc("?getShapeCollection@hkpTriSampledHeightFieldBvTreeShape@@QBAPBVhkpTriSampledHeightFieldCollection@@XZ");
//};

