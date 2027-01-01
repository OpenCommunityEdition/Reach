#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxCameraClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxCameraClass_Members[] =
{
    { "from", 0, 0, 12, 0, 0, 0, offsetof(hkxCamera, m_from), 0 },
    { "focus", 0, 0, 12, 0, 0, 0, offsetof(hkxCamera, m_focus), 0 },
    { "up", 0, 0, 12, 0, 0, 0, offsetof(hkxCamera, m_up), 0 },
    { "fov", 0, 0, 11, 0, 0, 0, offsetof(hkxCamera, m_fov), 0 },
    { "far", 0, 0, 11, 0, 0, 0, offsetof(hkxCamera, m_far), 0 },
    { "near", 0, 0, 11, 0, 0, 0, offsetof(hkxCamera, m_near), 0 },
    { "leftHanded", 0, 0, 1, 0, 0, 0, offsetof(hkxCamera, m_leftHanded), 0 }
};

hkClass const hkxCameraClass(
    "hkxCamera", &hkReferencedObjectClass, sizeof(hkxCamera), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxCameraClass_Members), 7,
    0, 0, 0, 1);

hkClass const & hkxCamera::staticClass()
{
    return hkxCameraClass;
}

void finishLoadedObjecthkxCamera(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxCamera(flag);
}

void cleanupLoadedObjecthkxCamera(void * object)
{
    static_cast<hkxCamera *>(object)->~hkxCamera();
}

void const * getVtablehkxCamera()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxCamera)];
    } storage;
    new (storage.bytes) hkxCamera(flag);
    return storage.vtable;
}

hkTypeInfo const hkxCameraTypeInfo("hkxCamera", finishLoadedObjecthkxCamera, cleanupLoadedObjecthkxCamera, getVtablehkxCamera());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxCamera::`RTTI Complete Object Locator'; // "??_R4hkxCamera@@6B@"
// hkxCamera::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxCamera@@8"
// hkxCamera::`RTTI Base Class Array'; // "??_R2hkxCamera@@8"
// hkxCamera::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxCamera@@8"
// class hkxCamera::`RTTI Type Descriptor'; // "??_R0?AVhkxCamera@@@8"
// class hkClass const hkxCameraClass; // "?hkxCameraClass@@3VhkClass@@B"
// class hkTypeInfo const hkxCameraTypeInfo; // "?hkxCameraTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxCamera::staticClass(void);
// void finishLoadedObjecthkxCamera(void *, int);
// void cleanupLoadedObjecthkxCamera(void *);
// void const * getVtablehkxCamera(void);
// public: static void * hkxCamera::operator new(unsigned int, void *);
// public: hkxCamera::hkxCamera(class hkFinishLoadedObjectFlag);
// merged_8484B3A0;
// public: static void hkxCamera::operator delete(void *);
// public: virtual hkxCamera::~hkxCamera(void);

//public: static class hkClass const & hkxCamera::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxCamera@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxCamera(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxCamera@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxCamera(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxCamera@@YAXPAX@Z");
//};

//void const * getVtablehkxCamera(void)
//{
//    mangled_ppc("?getVtablehkxCamera@@YAPBXXZ");
//};

//public: static void * hkxCamera::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxCamera@@SAPAXIPAX@Z");
//};

//public: hkxCamera::hkxCamera(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxCamera@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8484B3A0
//{
//    mangled_ppc("merged_8484B3A0");
//};

//public: static void hkxCamera::operator delete(void *)
//{
//    mangled_ppc("??3hkxCamera@@SAXPAX@Z");
//};

//public: virtual hkxCamera::~hkxCamera(void)
//{
//    mangled_ppc("??1hkxCamera@@UAA@XZ");
//};

