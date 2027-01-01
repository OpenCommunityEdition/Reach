/* ---------- headers */

#include "havok\hkpdynamics\hkpPoweredChainDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpPoweredChainDataConstraintInfoClass_Members[] =
{
    { "pivotInA", 0, 0, 12, 0, 0, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_pivotInA), 0 },
    { "pivotInB", 0, 0, 12, 0, 0, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_pivotInB), 0 },
    { "aTc", 0, 0, 13, 0, 0, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_aTc), 0 },
    { "bTc", 0, 0, 13, 0, 0, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_bTc), 0 },
    { "motors", &hkpConstraintMotorClass, 0, 20, 25, 3, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_motors), 0 },
    { "switchBodies", 0, 0, 1, 0, 0, 0, offsetof(hkpPoweredChainData::ConstraintInfo, m_switchBodies), 0 }
};

hkClass const hkpPoweredChainDataConstraintInfoClass(
    "hkpPoweredChainDataConstraintInfo", 0, sizeof(hkpPoweredChainData::ConstraintInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPoweredChainDataConstraintInfoClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpPoweredChainData::ConstraintInfo::staticClass()
{
    return hkpPoweredChainDataConstraintInfoClass;
}

void cleanupLoadedObjecthkpPoweredChainDataConstraintInfo(void * object)
{
    static_cast<hkpPoweredChainData::ConstraintInfo *>(object)->~ConstraintInfo();
}

hkTypeInfo const hkpPoweredChainDataConstraintInfoTypeInfo("hkpPoweredChainDataConstraintInfo", 0, cleanupLoadedObjecthkpPoweredChainDataConstraintInfo, 0);

static hkInternalClassMember const hkpPoweredChainDataClass_Members[] =
{
    { "atoms", &hkpBridgeAtomsClass, 0, 25, 0, 0, 0, offsetof(hkpPoweredChainData, m_atoms), 0 },
    { "infos", &hkpPoweredChainDataConstraintInfoClass, 0, 22, 25, 0, 0, offsetof(hkpPoweredChainData, m_infos), 0 },
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_tau), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_damping), 0 },
    { "cfmLinAdd", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_cfmLinAdd), 0 },
    { "cfmLinMul", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_cfmLinMul), 0 },
    { "cfmAngAdd", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_cfmAngAdd), 0 },
    { "cfmAngMul", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_cfmAngMul), 0 },
    { "maxErrorDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpPoweredChainData, m_maxErrorDistance), 0 }
};

static hkpPoweredChainDataDefaults const PoweredChainDefaults =
{
    {
        -1, -1, -1, -1,
        offsetof(hkpPoweredChainDataDefaults, cfmLinAdd),
        offsetof(hkpPoweredChainDataDefaults, cfmLinMul),
        offsetof(hkpPoweredChainDataDefaults, cfmAngAdd),
        offsetof(hkpPoweredChainDataDefaults, cfmAngMul),
        -1
    },
    1.1920929e-8f, 1.0f, 1.1920929e-8f, 1.0f
};

hkClass const hkpPoweredChainDataClass(
    "hkpPoweredChainData", &hkpConstraintChainDataClass, sizeof(hkpPoweredChainData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPoweredChainDataClass_Members), 9,
    &PoweredChainDefaults, 0, 0, 0);

hkClass const & hkpPoweredChainData::staticClass()
{
    return hkpPoweredChainDataClass;
}

void finishLoadedObjecthkpPoweredChainData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPoweredChainData(flag);
}

void cleanupLoadedObjecthkpPoweredChainData(void * object)
{
    static_cast<hkpPoweredChainData *>(object)->~hkpPoweredChainData();
}

void const * getVtablehkpPoweredChainData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPoweredChainData)];
    } storage;
    new (storage.bytes) hkpPoweredChainData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPoweredChainDataTypeInfo("hkpPoweredChainData", finishLoadedObjecthkpPoweredChainData, cleanupLoadedObjecthkpPoweredChainData, getVtablehkpPoweredChainData());

/* ---------- reverse engineering */

// class hkClass const hkpPoweredChainDataConstraintInfoClass; // "?hkpPoweredChainDataConstraintInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPoweredChainDataConstraintInfoTypeInfo; // "?hkpPoweredChainDataConstraintInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPoweredChainDataClass; // "?hkpPoweredChainDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPoweredChainDataTypeInfo; // "?hkpPoweredChainDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPoweredChainData::ConstraintInfo::staticClass(void);
// public: static class hkClass const & hkpPoweredChainData::staticClass(void);
// void cleanupLoadedObjecthkpPoweredChainDataConstraintInfo(void *);
// void finishLoadedObjecthkpPoweredChainData(void *, int);
// void cleanupLoadedObjecthkpPoweredChainData(void *);
// void const * getVtablehkpPoweredChainData(void);
// public: static void * hkpPoweredChainData::operator new(unsigned int, void *);

//public: static class hkClass const & hkpPoweredChainData::ConstraintInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@ConstraintInfo@hkpPoweredChainData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpPoweredChainData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPoweredChainData@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpPoweredChainDataConstraintInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPoweredChainDataConstraintInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpPoweredChainData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPoweredChainData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPoweredChainData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPoweredChainData@@YAXPAX@Z");
//};

//void const * getVtablehkpPoweredChainData(void)
//{
//    mangled_ppc("?getVtablehkpPoweredChainData@@YAPBXXZ");
//};

//public: static void * hkpPoweredChainData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPoweredChainData@@SAPAXIPAX@Z");
//};

