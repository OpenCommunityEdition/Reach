/* ---------- headers */

#include "havok\hkpcollide\hkpNamedMeshMaterialClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpNamedMeshMaterialClass_Members[] =
{
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkpNamedMeshMaterial, m_name), 0 }
};

hkClass const hkpNamedMeshMaterialClass(
    "hkpNamedMeshMaterial", &hkpMeshMaterialClass, sizeof(hkpNamedMeshMaterial), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpNamedMeshMaterialClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpNamedMeshMaterial::staticClass()
{
    return hkpNamedMeshMaterialClass;
}

void finishLoadedObjecthkpNamedMeshMaterial(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpNamedMeshMaterial(flag);
}

void cleanupLoadedObjecthkpNamedMeshMaterial(void * object)
{
    static_cast<hkpNamedMeshMaterial *>(object)->~hkpNamedMeshMaterial();
}

hkTypeInfo const hkpNamedMeshMaterialTypeInfo("hkpNamedMeshMaterial", finishLoadedObjecthkpNamedMeshMaterial, cleanupLoadedObjecthkpNamedMeshMaterial, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpNamedMeshMaterialClass; // "?hkpNamedMeshMaterialClass@@3VhkClass@@B"
// class hkTypeInfo const hkpNamedMeshMaterialTypeInfo; // "?hkpNamedMeshMaterialTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpNamedMeshMaterial::staticClass(void);
// void finishLoadedObjecthkpNamedMeshMaterial(void *, int);
// void cleanupLoadedObjecthkpNamedMeshMaterial(void *);
// public: static void * hkpNamedMeshMaterial::operator new(unsigned int, void *);
// public: hkpNamedMeshMaterial::hkpNamedMeshMaterial(class hkFinishLoadedObjectFlag);
// public: void * hkpNamedMeshMaterial::`scalar deleting destructor'(unsigned int);
// public: static void hkpNamedMeshMaterial::operator delete(void *);
// public: hkpNamedMeshMaterial::~hkpNamedMeshMaterial(void);

//public: static class hkClass const & hkpNamedMeshMaterial::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpNamedMeshMaterial@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpNamedMeshMaterial(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpNamedMeshMaterial@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpNamedMeshMaterial(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpNamedMeshMaterial@@YAXPAX@Z");
//};

//public: static void * hkpNamedMeshMaterial::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpNamedMeshMaterial@@SAPAXIPAX@Z");
//};

//public: hkpNamedMeshMaterial::hkpNamedMeshMaterial(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpNamedMeshMaterial@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkpNamedMeshMaterial::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkpNamedMeshMaterial@@QAAPAXI@Z");
//};

//public: static void hkpNamedMeshMaterial::operator delete(void *)
//{
//    mangled_ppc("??3hkpNamedMeshMaterial@@SAXPAX@Z");
//};

//public: hkpNamedMeshMaterial::~hkpNamedMeshMaterial(void)
//{
//    mangled_ppc("??1hkpNamedMeshMaterial@@QAA@XZ");
//};

