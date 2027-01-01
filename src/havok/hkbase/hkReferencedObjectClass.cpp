/* ---------- headers */

#include "havok\hkbase\hkReferencedObjectClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkReferencedObjectClass_Members[] =
{
    { "memSizeAndFlags", 0, 0, 6, 0, 0, 1024, offsetof(hkReferencedObject, m_memSizeAndFlags), 0 },
    { "referenceCount", 0, 0, 5, 0, 0, 1024, offsetof(hkReferencedObject, m_referenceCount), 0 }
};

hkClass const hkReferencedObjectClass(
    "hkReferencedObject", &hkBaseObjectClass, sizeof(hkReferencedObject), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkReferencedObjectClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkReferencedObject::staticClass()
{
    return hkReferencedObjectClass;
}

void finishLoadedObjecthkReferencedObject(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkReferencedObject(flag);
}

void cleanupLoadedObjecthkReferencedObject(void * object)
{
    static_cast<hkReferencedObject *>(object)->~hkReferencedObject();
}

void const * getVtablehkReferencedObject()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkReferencedObject)];
    } storage;
    new (storage.bytes) hkReferencedObject(flag);
    return storage.vtable;
}

hkTypeInfo const hkReferencedObjectTypeInfo("hkReferencedObject", finishLoadedObjecthkReferencedObject, cleanupLoadedObjecthkReferencedObject, getVtablehkReferencedObject());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkReferencedObjectClass; // "?hkReferencedObjectClass@@3VhkClass@@B"
// class hkTypeInfo const hkReferencedObjectTypeInfo; // "?hkReferencedObjectTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkReferencedObject::staticClass(void);
// void finishLoadedObjecthkReferencedObject(void *, int);
// void cleanupLoadedObjecthkReferencedObject(void *);
// void const * getVtablehkReferencedObject(void);

//public: static class hkClass const & hkReferencedObject::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkReferencedObject@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkReferencedObject(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkReferencedObject@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkReferencedObject(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkReferencedObject@@YAXPAX@Z");
//};

//void const * getVtablehkReferencedObject(void)
//{
//    mangled_ppc("?getVtablehkReferencedObject@@YAPBXXZ");
//};

