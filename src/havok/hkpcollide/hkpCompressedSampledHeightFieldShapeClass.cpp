#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkpcollide\hkpCompressedSampledHeightFieldShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpCompressedSampledHeightFieldShapeClass_Members[] =
{
    { "storage", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedSampledHeightFieldShape, m_storage), 0 },
    { "triangleFlip", 0, 0, 1, 0, 0, 0, offsetof(hkpCompressedSampledHeightFieldShape, m_triangleFlip), 0 },
    { "offset", 0, 0, 11, 0, 0, 0, offsetof(hkpCompressedSampledHeightFieldShape, m_offset), 0 },
    { "scale", 0, 0, 11, 0, 0, 0, offsetof(hkpCompressedSampledHeightFieldShape, m_scale), 0 }
};

hkClass const hkpCompressedSampledHeightFieldShapeClass(
    "hkpCompressedSampledHeightFieldShape", &hkpSampledHeightFieldShapeClass, sizeof(hkpCompressedSampledHeightFieldShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCompressedSampledHeightFieldShapeClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpCompressedSampledHeightFieldShape::staticClass()
{
    return hkpCompressedSampledHeightFieldShapeClass;
}

void finishLoadedObjecthkpCompressedSampledHeightFieldShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCompressedSampledHeightFieldShape(flag);
}

void cleanupLoadedObjecthkpCompressedSampledHeightFieldShape(void * object)
{
    static_cast<hkpCompressedSampledHeightFieldShape *>(object)->~hkpCompressedSampledHeightFieldShape();
}

void const * getVtablehkpCompressedSampledHeightFieldShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpCompressedSampledHeightFieldShape)];
    } storage;
    new (storage.bytes) hkpCompressedSampledHeightFieldShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCompressedSampledHeightFieldShapeTypeInfo("hkpCompressedSampledHeightFieldShape", finishLoadedObjecthkpCompressedSampledHeightFieldShape, cleanupLoadedObjecthkpCompressedSampledHeightFieldShape, getVtablehkpCompressedSampledHeightFieldShape());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpCompressedSampledHeightFieldShape::`RTTI Complete Object Locator'; // "??_R4hkpCompressedSampledHeightFieldShape@@6B@"
// hkpCompressedSampledHeightFieldShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpCompressedSampledHeightFieldShape@@8"
// hkpCompressedSampledHeightFieldShape::`RTTI Base Class Array'; // "??_R2hkpCompressedSampledHeightFieldShape@@8"
// hkpCompressedSampledHeightFieldShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpCompressedSampledHeightFieldShape@@8"
// class hkpCompressedSampledHeightFieldShape::`RTTI Type Descriptor'; // "??_R0?AVhkpCompressedSampledHeightFieldShape@@@8"
// class hkClass const hkpCompressedSampledHeightFieldShapeClass; // "?hkpCompressedSampledHeightFieldShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCompressedSampledHeightFieldShapeTypeInfo; // "?hkpCompressedSampledHeightFieldShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCompressedSampledHeightFieldShape::staticClass(void);
// void finishLoadedObjecthkpCompressedSampledHeightFieldShape(void *, int);
// void cleanupLoadedObjecthkpCompressedSampledHeightFieldShape(void *);
// void const * getVtablehkpCompressedSampledHeightFieldShape(void);
// public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkFinishLoadedObjectFlag);
// merged_83F78A00;
// public: virtual hkpCompressedSampledHeightFieldShape::~hkpCompressedSampledHeightFieldShape(void);
// public: virtual float hkpCompressedSampledHeightFieldShape::getHeightAtImpl(int, int) const;
// protected: float hkpCompressedSampledHeightFieldShape::_decompress(unsigned short) const;
// public: virtual class hkBool hkpCompressedSampledHeightFieldShape::getTriangleFlipImpl(void) const;

//public: static class hkClass const & hkpCompressedSampledHeightFieldShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCompressedSampledHeightFieldShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCompressedSampledHeightFieldShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCompressedSampledHeightFieldShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCompressedSampledHeightFieldShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCompressedSampledHeightFieldShape@@YAXPAX@Z");
//};

//void const * getVtablehkpCompressedSampledHeightFieldShape(void)
//{
//    mangled_ppc("?getVtablehkpCompressedSampledHeightFieldShape@@YAPBXXZ");
//};

//public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpCompressedSampledHeightFieldShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F78A00
//{
//    mangled_ppc("merged_83F78A00");
//};

//public: virtual hkpCompressedSampledHeightFieldShape::~hkpCompressedSampledHeightFieldShape(void)
//{
//    mangled_ppc("??1hkpCompressedSampledHeightFieldShape@@UAA@XZ");
//};

//public: virtual float hkpCompressedSampledHeightFieldShape::getHeightAtImpl(int, int) const
//{
//    mangled_ppc("?getHeightAtImpl@hkpCompressedSampledHeightFieldShape@@UBAMHH@Z");
//};

//protected: float hkpCompressedSampledHeightFieldShape::_decompress(unsigned short) const
//{
//    mangled_ppc("?_decompress@hkpCompressedSampledHeightFieldShape@@IBAMG@Z");
//};

//public: virtual class hkBool hkpCompressedSampledHeightFieldShape::getTriangleFlipImpl(void) const
//{
//    mangled_ppc("?getTriangleFlipImpl@hkpCompressedSampledHeightFieldShape@@UBA?AVhkBool@@XZ");
//};

