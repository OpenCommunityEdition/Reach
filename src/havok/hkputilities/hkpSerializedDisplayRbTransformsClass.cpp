/* ---------- headers */

#include "havok\hkputilities\hkpSerializedDisplayRbTransformsClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSerializedDisplayRbTransformsDisplayTransformPairClass_Members[] =
{
    { "rb", &hkpRigidBodyClass, 0, 20, 25, 0, 0, offsetof(hkpSerializedDisplayRbTransforms::DisplayTransformPair, m_rb), 0 },
    { "localToDisplay", 0, 0, 18, 0, 0, 0, offsetof(hkpSerializedDisplayRbTransforms::DisplayTransformPair, m_localToDisplay), 0 }
};

hkClass const hkpSerializedDisplayRbTransformsDisplayTransformPairClass(
    "hkpSerializedDisplayRbTransformsDisplayTransformPair", 0,
    sizeof(hkpSerializedDisplayRbTransforms::DisplayTransformPair), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedDisplayRbTransformsDisplayTransformPairClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSerializedDisplayRbTransforms::DisplayTransformPair::staticClass()
{
    return hkpSerializedDisplayRbTransformsDisplayTransformPairClass;
}

void cleanupLoadedObjecthkpSerializedDisplayRbTransformsDisplayTransformPair(void * object)
{
    static_cast<hkpSerializedDisplayRbTransforms::DisplayTransformPair *>(object)->~DisplayTransformPair();
}

hkTypeInfo const hkpSerializedDisplayRbTransformsDisplayTransformPairTypeInfo(
    "hkpSerializedDisplayRbTransformsDisplayTransformPair", 0,
    cleanupLoadedObjecthkpSerializedDisplayRbTransformsDisplayTransformPair, 0);

static hkInternalClassMember const hkpSerializedDisplayRbTransformsClass_Members[] =
{
    { "transforms", &hkpSerializedDisplayRbTransformsDisplayTransformPairClass, 0, 22, 25, 0, 0, offsetof(hkpSerializedDisplayRbTransforms, m_transforms), 0 }
};

hkClass const hkpSerializedDisplayRbTransformsClass(
    "hkpSerializedDisplayRbTransforms", &hkReferencedObjectClass, sizeof(hkpSerializedDisplayRbTransforms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedDisplayRbTransformsClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpSerializedDisplayRbTransforms::staticClass()
{
    return hkpSerializedDisplayRbTransformsClass;
}

void finishLoadedObjecthkpSerializedDisplayRbTransforms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSerializedDisplayRbTransforms(flag);
}

void cleanupLoadedObjecthkpSerializedDisplayRbTransforms(void * object)
{
    static_cast<hkpSerializedDisplayRbTransforms *>(object)->~hkpSerializedDisplayRbTransforms();
}

void const * getVtablehkpSerializedDisplayRbTransforms()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSerializedDisplayRbTransforms)];
    } storage;
    new (storage.bytes) hkpSerializedDisplayRbTransforms(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSerializedDisplayRbTransformsTypeInfo(
    "hkpSerializedDisplayRbTransforms", finishLoadedObjecthkpSerializedDisplayRbTransforms,
    cleanupLoadedObjecthkpSerializedDisplayRbTransforms, getVtablehkpSerializedDisplayRbTransforms());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSerializedDisplayRbTransforms::`RTTI Complete Object Locator'; // "??_R4hkpSerializedDisplayRbTransforms@@6B@"
// hkpSerializedDisplayRbTransforms::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSerializedDisplayRbTransforms@@8"
// hkpSerializedDisplayRbTransforms::`RTTI Base Class Array'; // "??_R2hkpSerializedDisplayRbTransforms@@8"
// hkpSerializedDisplayRbTransforms::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSerializedDisplayRbTransforms@@8"
// class hkpSerializedDisplayRbTransforms::`RTTI Type Descriptor'; // "??_R0?AVhkpSerializedDisplayRbTransforms@@@8"
// class hkClass const hkpSerializedDisplayRbTransformsClass; // "?hkpSerializedDisplayRbTransformsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSerializedDisplayRbTransformsTypeInfo; // "?hkpSerializedDisplayRbTransformsTypeInfo@@3VhkTypeInfo@@B"
// class hkTypeInfo const hkpSerializedDisplayRbTransformsDisplayTransformPairTypeInfo; // "?hkpSerializedDisplayRbTransformsDisplayTransformPairTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpSerializedDisplayRbTransformsDisplayTransformPairClass; // "?hkpSerializedDisplayRbTransformsDisplayTransformPairClass@@3VhkClass@@B"

// public: static class hkClass const & hkpSerializedDisplayRbTransforms::DisplayTransformPair::staticClass(void);
// public: static class hkClass const & hkpSerializedDisplayRbTransforms::staticClass(void);
// void cleanupLoadedObjecthkpSerializedDisplayRbTransformsDisplayTransformPair(void *);
// void finishLoadedObjecthkpSerializedDisplayRbTransforms(void *, int);
// void cleanupLoadedObjecthkpSerializedDisplayRbTransforms(void *);
// void const * getVtablehkpSerializedDisplayRbTransforms(void);
// public: static void * hkpSerializedDisplayRbTransforms::operator new(unsigned int, void *);
// public: hkpSerializedDisplayRbTransforms::hkpSerializedDisplayRbTransforms(class hkFinishLoadedObjectFlag);
// merged_83F13B98;
// public: static void hkpSerializedDisplayRbTransforms::operator delete(void *);
// public: hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpSerializedDisplayRbTransforms::DisplayTransformPair::staticClass(void)
//{
//    mangled_ppc("?staticClass@DisplayTransformPair@hkpSerializedDisplayRbTransforms@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpSerializedDisplayRbTransforms::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSerializedDisplayRbTransforms@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpSerializedDisplayRbTransformsDisplayTransformPair(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSerializedDisplayRbTransformsDisplayTransformPair@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpSerializedDisplayRbTransforms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSerializedDisplayRbTransforms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSerializedDisplayRbTransforms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSerializedDisplayRbTransforms@@YAXPAX@Z");
//};

//void const * getVtablehkpSerializedDisplayRbTransforms(void)
//{
//    mangled_ppc("?getVtablehkpSerializedDisplayRbTransforms@@YAPBXXZ");
//};

//public: static void * hkpSerializedDisplayRbTransforms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpSerializedDisplayRbTransforms@@SAPAXIPAX@Z");
//};

//public: hkpSerializedDisplayRbTransforms::hkpSerializedDisplayRbTransforms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSerializedDisplayRbTransforms@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F13B98
//{
//    mangled_ppc("merged_83F13B98");
//};

//public: static void hkpSerializedDisplayRbTransforms::operator delete(void *)
//{
//    mangled_ppc("??3hkpSerializedDisplayRbTransforms@@SAXPAX@Z");
//};

//public: hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>::hkArray<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>::hkArrayBase<struct hkpSerializedDisplayRbTransforms::DisplayTransformPair>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UDisplayTransformPair@hkpSerializedDisplayRbTransforms@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

