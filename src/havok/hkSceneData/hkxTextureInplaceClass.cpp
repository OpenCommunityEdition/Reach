#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxTextureInplaceClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxTextureInplaceClass_Members[] =
{
    { "fileType", 0, 0, 2, 0, 4, 0, offsetof(hkxTextureInplace, m_fileType), 0 },
    { "data", 0, 0, 22, 4, 0, 0, offsetof(hkxTextureInplace, m_data), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxTextureInplace, m_name), 0 },
    { "originalFilename", 0, 0, 33, 0, 0, 0, offsetof(hkxTextureInplace, m_originalFilename), 0 }
};

hkClass const hkxTextureInplaceClass(
    "hkxTextureInplace", &hkReferencedObjectClass, sizeof(hkxTextureInplace), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxTextureInplaceClass_Members), 4,
    0, 0, 0, 1);

hkClass const & hkxTextureInplace::staticClass()
{
    return hkxTextureInplaceClass;
}

void finishLoadedObjecthkxTextureInplace(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxTextureInplace(flag);
}

void cleanupLoadedObjecthkxTextureInplace(void * object)
{
    static_cast<hkxTextureInplace *>(object)->~hkxTextureInplace();
}

void const * getVtablehkxTextureInplace()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxTextureInplace)];
    } storage;
    new (storage.bytes) hkxTextureInplace(flag);
    return storage.vtable;
}

hkTypeInfo const hkxTextureInplaceTypeInfo("hkxTextureInplace", finishLoadedObjecthkxTextureInplace, cleanupLoadedObjecthkxTextureInplace, getVtablehkxTextureInplace());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxTextureInplace::`RTTI Complete Object Locator'; // "??_R4hkxTextureInplace@@6B@"
// hkxTextureInplace::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxTextureInplace@@8"
// hkxTextureInplace::`RTTI Base Class Array'; // "??_R2hkxTextureInplace@@8"
// hkxTextureInplace::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxTextureInplace@@8"
// class hkxTextureInplace::`RTTI Type Descriptor'; // "??_R0?AVhkxTextureInplace@@@8"
// class hkClass const hkxTextureInplaceClass; // "?hkxTextureInplaceClass@@3VhkClass@@B"
// class hkTypeInfo const hkxTextureInplaceTypeInfo; // "?hkxTextureInplaceTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxTextureInplace::staticClass(void);
// void finishLoadedObjecthkxTextureInplace(void *, int);
// void cleanupLoadedObjecthkxTextureInplace(void *);
// void const * getVtablehkxTextureInplace(void);
// public: static void * hkxTextureInplace::operator new(unsigned int, void *);
// public: hkxTextureInplace::hkxTextureInplace(class hkFinishLoadedObjectFlag);
// merged_848476A8;
// public: static void hkxTextureInplace::operator delete(void *);
// public: virtual hkxTextureInplace::~hkxTextureInplace(void);

//public: static class hkClass const & hkxTextureInplace::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxTextureInplace@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxTextureInplace(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxTextureInplace@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxTextureInplace(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxTextureInplace@@YAXPAX@Z");
//};

//void const * getVtablehkxTextureInplace(void)
//{
//    mangled_ppc("?getVtablehkxTextureInplace@@YAPBXXZ");
//};

//public: static void * hkxTextureInplace::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxTextureInplace@@SAPAXIPAX@Z");
//};

//public: hkxTextureInplace::hkxTextureInplace(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxTextureInplace@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_848476A8
//{
//    mangled_ppc("merged_848476A8");
//};

//public: static void hkxTextureInplace::operator delete(void *)
//{
//    mangled_ppc("??3hkxTextureInplace@@SAXPAX@Z");
//};

//public: virtual hkxTextureInplace::~hkxTextureInplace(void)
//{
//    mangled_ppc("??1hkxTextureInplace@@UAA@XZ");
//};

