/* ---------- headers */

#include "havok\hkpdynamics\hkpGenericConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkpGenericConstraintData::Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpGenericConstraintData, m_atoms), 0 },
    { "scheme", &hkpGenericConstraintDataSchemeClass, 0, 25, 0, 0, 0, offsetof(hkpGenericConstraintData, m_scheme), 0 }
};

hkClass const hkpGenericConstraintDataClass(
    "hkpGenericConstraintData", &hkpConstraintDataClass, sizeof(hkpGenericConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGenericConstraintData::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpGenericConstraintData::staticClass()
{
    return hkpGenericConstraintDataClass;
}

void finishLoadedObjecthkpGenericConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpGenericConstraintData(flag);
}

void cleanupLoadedObjecthkpGenericConstraintData(void * object)
{
    static_cast<hkpGenericConstraintData *>(object)->~hkpGenericConstraintData();
}

void const * getVtablehkpGenericConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpGenericConstraintData)];
    } storage;
    new (storage.bytes) hkpGenericConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpGenericConstraintDataTypeInfo("hkpGenericConstraintData", finishLoadedObjecthkpGenericConstraintData, cleanupLoadedObjecthkpGenericConstraintData, getVtablehkpGenericConstraintData());


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpGenericConstraintData::Members; // "?Members@hkpGenericConstraintData@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpGenericConstraintDataClass; // "?hkpGenericConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpGenericConstraintDataTypeInfo; // "?hkpGenericConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpGenericConstraintData::staticClass(void);
// void finishLoadedObjecthkpGenericConstraintData(void *, int);
// void cleanupLoadedObjecthkpGenericConstraintData(void *);
// void const * getVtablehkpGenericConstraintData(void);

//public: static class hkClass const & hkpGenericConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpGenericConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpGenericConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpGenericConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpGenericConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpGenericConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpGenericConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpGenericConstraintData@@YAPBXXZ");
//};

