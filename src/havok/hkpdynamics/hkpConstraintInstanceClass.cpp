/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintInstanceClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassEnumItem const ConstraintPriorityItems[] =
{
    { hkpConstraintInstance::PRIORITY_INVALID, "PRIORITY_INVALID" },
    { hkpConstraintInstance::PRIORITY_PSI, "PRIORITY_PSI" },
    { hkpConstraintInstance::PRIORITY_SIMPLIFIED_TOI_UNUSED, "PRIORITY_SIMPLIFIED_TOI_UNUSED" },
    { hkpConstraintInstance::PRIORITY_TOI, "PRIORITY_TOI" },
    { hkpConstraintInstance::PRIORITY_TOI_HIGHER, "PRIORITY_TOI_HIGHER" },
    { hkpConstraintInstance::PRIORITY_TOI_FORCED, "PRIORITY_TOI_FORCED" }
};

static hkInternalClassEnumItem const InstanceTypeItems[] =
{
    { hkpConstraintInstance::TYPE_NORMAL, "TYPE_NORMAL" },
    { hkpConstraintInstance::TYPE_CHAIN, "TYPE_CHAIN" }
};

static hkInternalClassEnumItem const AddReferencesItems[] =
{
    { hkpConstraintInstance::DO_NOT_ADD_REFERENCES, "DO_NOT_ADD_REFERENCES" },
    { hkpConstraintInstance::DO_ADD_REFERENCES, "DO_ADD_REFERENCES" }
};

static hkInternalClassEnumItem const CloningModeItems[] =
{
    { hkpConstraintInstance::CLONE_INSTANCES_ONLY, "CLONE_INSTANCES_ONLY" },
    { hkpConstraintInstance::CLONE_DATAS_WITH_MOTORS, "CLONE_DATAS_WITH_MOTORS" },
    { hkpConstraintInstance::CLONE_FORCE_SHALLOW, "CLONE_FORCE_SHALLOW" }
};

static hkInternalClassEnumItem const OnDestructionRemapInfoItems[] =
{
    { hkpConstraintInstance::ON_DESTRUCTION_REMAP, "ON_DESTRUCTION_REMAP" },
    { hkpConstraintInstance::ON_DESTRUCTION_REMOVE, "ON_DESTRUCTION_REMOVE" },
    { hkpConstraintInstance::ON_DESTRUCTION_RESET_REMOVE, "ON_DESTRUCTION_RESET_REMOVE" }
};

static hkInternalClassEnum const hkpConstraintInstanceEnums[] =
{
    { "ConstraintPriority", ConstraintPriorityItems, 6, 0, 0 },
    { "InstanceType", InstanceTypeItems, 2, 0, 0 },
    { "AddReferences", AddReferencesItems, 2, 0, 0 },
    { "CloningMode", CloningModeItems, 3, 0, 0 },
    { "OnDestructionRemapInfo", OnDestructionRemapInfoItems, 3, 0, 0 }
};

hkClassEnum const * hkpConstraintInstanceConstraintPriorityEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintInstanceEnums[0]);
hkClassEnum const * hkpConstraintInstanceInstanceTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintInstanceEnums[1]);
hkClassEnum const * hkpConstraintInstanceAddReferencesEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintInstanceEnums[2]);
hkClassEnum const * hkpConstraintInstanceCloningModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintInstanceEnums[3]);
hkClassEnum const * hkpConstraintInstanceOnDestructionRemapInfoEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintInstanceEnums[4]);

static hkInternalClassMember const SmallArrayMembers[] =
{
    { "data", 0, 0, 20, 0, 0, 1024, offsetof(hkpConstraintInstance::SmallArraySerializeOverrideType, m_data), 0 },
    { "size", 0, 0, 6, 0, 0, 0, offsetof(hkpConstraintInstance::SmallArraySerializeOverrideType, m_size), 0 },
    { "capacityAndFlags", 0, 0, 6, 0, 0, 0, offsetof(hkpConstraintInstance::SmallArraySerializeOverrideType, m_capacityAndFlags), 0 }
};

hkClass const hkpConstraintInstanceSmallArraySerializeOverrideTypeClass(
    "hkpConstraintInstanceSmallArraySerializeOverrideType", 0, sizeof(hkpConstraintInstance::SmallArraySerializeOverrideType), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(SmallArrayMembers), 3,
    0, 0, 0, 1);

hkClass const & hkpConstraintInstance::SmallArraySerializeOverrideType::staticClass()
{
    return hkpConstraintInstanceSmallArraySerializeOverrideTypeClass;
}

void cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType(void * object)
{
    static_cast<hkpConstraintInstance::SmallArraySerializeOverrideType *>(object)->~SmallArraySerializeOverrideType();
}

hkTypeInfo const hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo(
    "hkpConstraintInstanceSmallArraySerializeOverrideType", 0, cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType, 0);

hkInternalClassMember const hkpConstraintInstance::Members[] =
{
    { "owner", 0, 0, 20, 0, 0, 1024, offsetof(hkpConstraintInstance, m_owner), 0 },
    { "data", &hkpConstraintDataClass, 0, 20, 25, 0, 0, offsetof(hkpConstraintInstance, m_data), 0 },
    { "constraintModifiers", &hkpModifierConstraintAtomClass, 0, 20, 25, 0, 0, offsetof(hkpConstraintInstance, m_constraintModifiers), 0 },
    { "entities", &hkpEntityClass, 0, 20, 25, 2, 0, offsetof(hkpConstraintInstance, m_entities), 0 },
    { "priority", 0, hkpConstraintInstanceConstraintPriorityEnum, 24, 4, 0, 0, offsetof(hkpConstraintInstance, m_priority), 0 },
    { "wantRuntime", 0, 0, 1, 0, 0, 0, offsetof(hkpConstraintInstance, m_wantRuntime), 0 },
    { "destructionRemapInfo", 0, hkpConstraintInstanceOnDestructionRemapInfoEnum, 24, 4, 0, 0, offsetof(hkpConstraintInstance, m_destructionRemapInfo), 0 },
    { "listeners", &hkpConstraintInstanceSmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpConstraintInstance, m_listeners), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkpConstraintInstance, m_name), 0 },
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkpConstraintInstance, m_userData), 0 },
    { "internal", 0, 0, 20, 0, 0, 1024, offsetof(hkpConstraintInstance, m_internal), 0 },
    { "uid", 0, 0, 8, 0, 0, 1024, offsetof(hkpConstraintInstance, m_uid), 0 }
};

hkClass const hkpConstraintInstanceClass(
    "hkpConstraintInstance", &hkReferencedObjectClass, sizeof(hkpConstraintInstance), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpConstraintInstanceEnums), 5,
    reinterpret_cast<hkClassMember const *>(hkpConstraintInstance::Members), 12,
    0, 0, 0, 1);

hkClass const & hkpConstraintInstance::staticClass()
{
    return hkpConstraintInstanceClass;
}

void finishLoadedObjecthkpConstraintInstance(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConstraintInstance(flag);
}

void cleanupLoadedObjecthkpConstraintInstance(void * object)
{
    static_cast<hkpConstraintInstance *>(object)->~hkpConstraintInstance();
}

void const * getVtablehkpConstraintInstance()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConstraintInstance)];
    } storage;
    new (storage.bytes) hkpConstraintInstance(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConstraintInstanceTypeInfo("hkpConstraintInstance", finishLoadedObjecthkpConstraintInstance, cleanupLoadedObjecthkpConstraintInstance, getVtablehkpConstraintInstance());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConstraintInstance::`RTTI Complete Object Locator'; // "??_R4hkpConstraintInstance@@6B@"
// hkpConstraintInstance::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintInstance@@8"
// hkpConstraintInstance::`RTTI Base Class Array'; // "??_R2hkpConstraintInstance@@8"
// hkpConstraintInstance::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintInstance@@8"
// class hkClassEnum const *const hkpConstraintInstanceConstraintPriorityEnum; // "?hkpConstraintInstanceConstraintPriorityEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpConstraintInstanceInstanceTypeEnum; // "?hkpConstraintInstanceInstanceTypeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpConstraintInstanceAddReferencesEnum; // "?hkpConstraintInstanceAddReferencesEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpConstraintInstanceCloningModeEnum; // "?hkpConstraintInstanceCloningModeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpConstraintInstanceOnDestructionRemapInfoEnum; // "?hkpConstraintInstanceOnDestructionRemapInfoEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkpConstraintInstance::Members; // "?Members@hkpConstraintInstance@@2QBUhkInternalClassMember@@B"
// class hkpConstraintInstance::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintInstance@@@8"
// class hkClass const hkpConstraintInstanceSmallArraySerializeOverrideTypeClass; // "?hkpConstraintInstanceSmallArraySerializeOverrideTypeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo; // "?hkpConstraintInstanceSmallArraySerializeOverrideTypeTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpConstraintInstanceClass; // "?hkpConstraintInstanceClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConstraintInstanceTypeInfo; // "?hkpConstraintInstanceTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConstraintInstance::SmallArraySerializeOverrideType::staticClass(void);
// public: static class hkClass const & hkpConstraintInstance::staticClass(void);
// void cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType(void *);
// void finishLoadedObjecthkpConstraintInstance(void *, int);
// void cleanupLoadedObjecthkpConstraintInstance(void *);
// void const * getVtablehkpConstraintInstance(void);
// public: static void * hkpConstraintInstance::operator new(unsigned int, void *);
// public: hkpConstraintInstance::hkpConstraintInstance(class hkFinishLoadedObjectFlag);
// public: virtual enum hkpConstraintInstance::InstanceType hkpConstraintInstance::getType(void) const;
// merged_8400FAA8;
// public: static void hkpConstraintInstance::operator delete(void *);
// public: hkEnum<enum hkpConstraintInstance::ConstraintPriority, unsigned char>::hkEnum<enum hkpConstraintInstance::ConstraintPriority, unsigned char>(void);
// public: hkEnum<enum hkpConstraintInstance::OnDestructionRemapInfo, unsigned char>::hkEnum<enum hkpConstraintInstance::OnDestructionRemapInfo, unsigned char>(void);
// public: hkSmallArray<class hkpConstraintListener *>::hkSmallArray<class hkpConstraintListener *>(void);

//public: static class hkClass const & hkpConstraintInstance::SmallArraySerializeOverrideType::staticClass(void)
//{
//    mangled_ppc("?staticClass@SmallArraySerializeOverrideType@hkpConstraintInstance@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpConstraintInstance::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConstraintInstance@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConstraintInstanceSmallArraySerializeOverrideType@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpConstraintInstance(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConstraintInstance@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConstraintInstance(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConstraintInstance@@YAXPAX@Z");
//};

//void const * getVtablehkpConstraintInstance(void)
//{
//    mangled_ppc("?getVtablehkpConstraintInstance@@YAPBXXZ");
//};

//public: static void * hkpConstraintInstance::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConstraintInstance@@SAPAXIPAX@Z");
//};

//public: hkpConstraintInstance::hkpConstraintInstance(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConstraintInstance@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual enum hkpConstraintInstance::InstanceType hkpConstraintInstance::getType(void) const
//{
//    mangled_ppc("?getType@hkpConstraintInstance@@UBA?AW4InstanceType@1@XZ");
//};

//merged_8400FAA8
//{
//    mangled_ppc("merged_8400FAA8");
//};

//public: static void hkpConstraintInstance::operator delete(void *)
//{
//    mangled_ppc("??3hkpConstraintInstance@@SAXPAX@Z");
//};

//public: hkEnum<enum hkpConstraintInstance::ConstraintPriority, unsigned char>::hkEnum<enum hkpConstraintInstance::ConstraintPriority, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4ConstraintPriority@hkpConstraintInstance@@E@@QAA@XZ");
//};

//public: hkEnum<enum hkpConstraintInstance::OnDestructionRemapInfo, unsigned char>::hkEnum<enum hkpConstraintInstance::OnDestructionRemapInfo, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4OnDestructionRemapInfo@hkpConstraintInstance@@E@@QAA@XZ");
//};

//public: hkSmallArray<class hkpConstraintListener *>::hkSmallArray<class hkpConstraintListener *>(void)
//{
//    mangled_ppc("??0?$hkSmallArray@PAVhkpConstraintListener@@@@QAA@XZ");
//};

