/* ---------- headers */

#include "havok\hkpdynamics\hkpMalleableConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkInternalClassMember const hkpMalleableConstraintData::Members[] =
{
    { "constraintData", &hkpConstraintDataClass, 0, 20, 25, 0, 0, offsetof(hkpMalleableConstraintData, m_constraintData), 0 },
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpMalleableConstraintData, m_atoms), 0 },
    { "strength", 0, 0, 11, 0, 0, 0, offsetof(hkpMalleableConstraintData, m_strength), 0 }
};

hkClass const hkpMalleableConstraintDataClass(
    "hkpMalleableConstraintData", &hkpConstraintDataClass, sizeof(hkpMalleableConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMalleableConstraintData::Members), 3,
    0, 0, 0, 0);

hkClass const & hkpMalleableConstraintData::staticClass()
{
    return hkpMalleableConstraintDataClass;
}

void finishLoadedObjecthkpMalleableConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMalleableConstraintData(flag);
}

void cleanupLoadedObjecthkpMalleableConstraintData(void * object)
{
    static_cast<hkpMalleableConstraintData *>(object)->~hkpMalleableConstraintData();
}

void const * getVtablehkpMalleableConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMalleableConstraintData)];
    } storage;
    new (storage.bytes) hkpMalleableConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMalleableConstraintDataTypeInfo("hkpMalleableConstraintData", finishLoadedObjecthkpMalleableConstraintData, cleanupLoadedObjecthkpMalleableConstraintData, getVtablehkpMalleableConstraintData());


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpMalleableConstraintData::Members; // "?Members@hkpMalleableConstraintData@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpMalleableConstraintDataClass; // "?hkpMalleableConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMalleableConstraintDataTypeInfo; // "?hkpMalleableConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMalleableConstraintData::staticClass(void);
// void finishLoadedObjecthkpMalleableConstraintData(void *, int);
// void cleanupLoadedObjecthkpMalleableConstraintData(void *);
// void const * getVtablehkpMalleableConstraintData(void);

//public: static class hkClass const & hkpMalleableConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMalleableConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMalleableConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMalleableConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMalleableConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMalleableConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpMalleableConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpMalleableConstraintData@@YAPBXXZ");
//};

