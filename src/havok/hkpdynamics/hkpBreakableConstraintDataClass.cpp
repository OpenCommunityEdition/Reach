/* ---------- headers */

#include "havok\hkpdynamics\hkpBreakableConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpBreakableConstraintDataClass_Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_atoms), 0 },
    { "constraintData", &hkpConstraintDataClass, 0, 20, 25, 0, 0, offsetof(hkpBreakableConstraintData, m_constraintData), 0 },
    { "childRuntimeSize", 0, 0, 6, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_childRuntimeSize), 0 },
    { "childNumSolverResults", 0, 0, 6, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_childNumSolverResults), 0 },
    { "solverResultLimit", 0, 0, 11, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_solverResultLimit), 0 },
    { "removeWhenBroken", 0, 0, 1, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_removeWhenBroken), 0 },
    { "revertBackVelocityOnBreak", 0, 0, 1, 0, 0, 0, offsetof(hkpBreakableConstraintData, m_revertBackVelocityOnBreak), 0 }
};

hkClass const hkpBreakableConstraintDataClass(
    "hkpBreakableConstraintData", &hkpConstraintDataClass, sizeof(hkpBreakableConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBreakableConstraintDataClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkpBreakableConstraintData::staticClass()
{
    return hkpBreakableConstraintDataClass;
}

void finishLoadedObjecthkpBreakableConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBreakableConstraintData(flag);
}

void cleanupLoadedObjecthkpBreakableConstraintData(void * object)
{
    static_cast<hkpBreakableConstraintData *>(object)->~hkpBreakableConstraintData();
}

void const * getVtablehkpBreakableConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpBreakableConstraintData)];
    } storage;
    new (storage.bytes) hkpBreakableConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBreakableConstraintDataTypeInfo("hkpBreakableConstraintData", finishLoadedObjecthkpBreakableConstraintData, cleanupLoadedObjecthkpBreakableConstraintData, getVtablehkpBreakableConstraintData());


/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpBreakableConstraintDataClass; // "?hkpBreakableConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBreakableConstraintDataTypeInfo; // "?hkpBreakableConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBreakableConstraintData::staticClass(void);
// void finishLoadedObjecthkpBreakableConstraintData(void *, int);
// void cleanupLoadedObjecthkpBreakableConstraintData(void *);
// void const * getVtablehkpBreakableConstraintData(void);

//public: static class hkClass const & hkpBreakableConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBreakableConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBreakableConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBreakableConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBreakableConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBreakableConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpBreakableConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpBreakableConstraintData@@YAPBXXZ");
//};

