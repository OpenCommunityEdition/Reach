#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxTextureFileClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxTextureFileClass_Members[] =
{
    { "filename", 0, 0, 33, 0, 0, 0, offsetof(hkxTextureFile, m_filename), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkxTextureFile, m_name), 0 },
    { "originalFilename", 0, 0, 33, 0, 0, 0, offsetof(hkxTextureFile, m_originalFilename), 0 }
};

hkClass const hkxTextureFileClass(
    "hkxTextureFile", &hkReferencedObjectClass, sizeof(hkxTextureFile), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxTextureFileClass_Members), 3,
    0, 0, 0, 1);

hkClass const & hkxTextureFile::staticClass()
{
    return hkxTextureFileClass;
}

void finishLoadedObjecthkxTextureFile(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxTextureFile(flag);
}

void cleanupLoadedObjecthkxTextureFile(void * object)
{
    static_cast<hkxTextureFile *>(object)->~hkxTextureFile();
}

void const * getVtablehkxTextureFile()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxTextureFile)];
    } storage;
    new (storage.bytes) hkxTextureFile(flag);
    return storage.vtable;
}

hkTypeInfo const hkxTextureFileTypeInfo("hkxTextureFile", finishLoadedObjecthkxTextureFile, cleanupLoadedObjecthkxTextureFile, getVtablehkxTextureFile());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxTextureFile::`RTTI Complete Object Locator'; // "??_R4hkxTextureFile@@6B@"
// hkxTextureFile::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxTextureFile@@8"
// hkxTextureFile::`RTTI Base Class Array'; // "??_R2hkxTextureFile@@8"
// hkxTextureFile::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxTextureFile@@8"
// class hkxTextureFile::`RTTI Type Descriptor'; // "??_R0?AVhkxTextureFile@@@8"
// class hkClass const hkxTextureFileClass; // "?hkxTextureFileClass@@3VhkClass@@B"
// class hkTypeInfo const hkxTextureFileTypeInfo; // "?hkxTextureFileTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxTextureFile::staticClass(void);
// void finishLoadedObjecthkxTextureFile(void *, int);
// void cleanupLoadedObjecthkxTextureFile(void *);
// void const * getVtablehkxTextureFile(void);
// public: static void * hkxTextureFile::operator new(unsigned int, void *);
// public: hkxTextureFile::hkxTextureFile(class hkFinishLoadedObjectFlag);
// merged_84847940;
// public: static void hkxTextureFile::operator delete(void *);
// public: virtual hkxTextureFile::~hkxTextureFile(void);

//public: static class hkClass const & hkxTextureFile::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxTextureFile@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxTextureFile(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxTextureFile@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxTextureFile(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxTextureFile@@YAXPAX@Z");
//};

//void const * getVtablehkxTextureFile(void)
//{
//    mangled_ppc("?getVtablehkxTextureFile@@YAPBXXZ");
//};

//public: static void * hkxTextureFile::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxTextureFile@@SAPAXIPAX@Z");
//};

//public: hkxTextureFile::hkxTextureFile(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxTextureFile@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84847940
//{
//    mangled_ppc("merged_84847940");
//};

//public: static void hkxTextureFile::operator delete(void *)
//{
//    mangled_ppc("??3hkxTextureFile@@SAXPAX@Z");
//};

//public: virtual hkxTextureFile::~hkxTextureFile(void)
//{
//    mangled_ppc("??1hkxTextureFile@@UAA@XZ");
//};

