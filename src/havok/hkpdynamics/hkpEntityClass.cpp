/* ---------- headers */

#include "havok\hkpdynamics\hkpEntityClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const eventFilterItems[] =
{
    { hkpEntity::SPU_SEND_NONE, "SPU_SEND_NONE" },
    { hkpEntity::SPU_SEND_CONTACT_POINT_ADDED, "SPU_SEND_CONTACT_POINT_ADDED" },
    { hkpEntity::SPU_SEND_CONTACT_POINT_PROCESS, "SPU_SEND_CONTACT_POINT_PROCESS" },
    { hkpEntity::SPU_SEND_CONTACT_POINT_REMOVED, "SPU_SEND_CONTACT_POINT_REMOVED" },
    { hkpEntity::SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS, "SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS" }
};

static hkInternalClassEnum const hkpEntityEnums[] =
{
    { "SpuCollisionCallbackEventFilter", eventFilterItems, 5, 0, 0 }
};

hkClassEnum const * const hkpEntitySpuCollisionCallbackEventFilterEnum = reinterpret_cast<hkClassEnum const *>(hkpEntityEnums);

static hkInternalClassMember const hkpEntitySmallArraySerializeOverrideTypeMembers[] =
{
    { "data", 0, 0, 20, 0, 0, 1024, offsetof(hkpEntity::SmallArraySerializeOverrideType, m_data), 0 },
    { "size", 0, 0, 6, 0, 0, 0, offsetof(hkpEntity::SmallArraySerializeOverrideType, m_size), 0 },
    { "capacityAndFlags", 0, 0, 6, 0, 0, 0, offsetof(hkpEntity::SmallArraySerializeOverrideType, m_capacityAndFlags), 0 },
};

hkClass const hkpEntitySmallArraySerializeOverrideTypeClass(
    "hkpEntitySmallArraySerializeOverrideType", 0, sizeof(hkpEntity::SmallArraySerializeOverrideType), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpEntitySmallArraySerializeOverrideTypeMembers), 3, 0, 0, 0, 1);

hkClass const & hkpEntity::SmallArraySerializeOverrideType::staticClass()
{
    return hkpEntitySmallArraySerializeOverrideTypeClass;
}

void cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType(void * object)
{
    static_cast<hkpEntity::SmallArraySerializeOverrideType *>(object)->~SmallArraySerializeOverrideType();
}

hkTypeInfo const hkpEntitySmallArraySerializeOverrideTypeTypeInfo(
    "hkpEntitySmallArraySerializeOverrideType", 0, cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType, 0);

static hkInternalClassMember const hkpEntitySpuCollisionCallbackMembers[] =
{
    { "util", 0, 0, 20, 0, 0, 1024, offsetof(hkpEntity::SpuCollisionCallback, m_util), 0 },
    { "capacity", 0, 0, 6, 0, 0, 1024, offsetof(hkpEntity::SpuCollisionCallback, m_capacity), 0 },
    { "eventFilter", 0, 0, 4, 0, 0, 0, offsetof(hkpEntity::SpuCollisionCallback, m_eventFilter), 0 },
    { "userFilter", 0, 0, 4, 0, 0, 0, offsetof(hkpEntity::SpuCollisionCallback, m_userFilter), 0 },
};

hkClass const hkpEntitySpuCollisionCallbackClass(
    "hkpEntitySpuCollisionCallback", 0, sizeof(hkpEntity::SpuCollisionCallback), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpEntitySpuCollisionCallbackMembers), 4, 0, 0, 0, 0);

hkClass const & hkpEntity::SpuCollisionCallback::staticClass()
{
    return hkpEntitySpuCollisionCallbackClass;
}

void finishLoadedObjecthkpEntitySpuCollisionCallback(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpEntity::SpuCollisionCallback(flag);
}

void cleanupLoadedObjecthkpEntitySpuCollisionCallback(void * object)
{
    static_cast<hkpEntity::SpuCollisionCallback *>(object)->~SpuCollisionCallback();
}

hkTypeInfo const hkpEntitySpuCollisionCallbackTypeInfo(
    "hkpEntitySpuCollisionCallback", finishLoadedObjecthkpEntitySpuCollisionCallback, cleanupLoadedObjecthkpEntitySpuCollisionCallback, 0);

static hkInternalClassMember const hkpEntityExtendedListenersMembers[] =
{
    { "activationListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpEntity::ExtendedListeners, m_activationListeners), 0 },
    { "entityListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpEntity::ExtendedListeners, m_entityListeners), 0 },
};

hkClass const hkpEntityExtendedListenersClass(
    "hkpEntityExtendedListeners", 0, sizeof(hkpEntity::ExtendedListeners), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpEntityExtendedListenersMembers), 2, 0, 0, 0, 0);

hkClass const & hkpEntity::ExtendedListeners::staticClass()
{
    return hkpEntityExtendedListenersClass;
}

void cleanupLoadedObjecthkpEntityExtendedListeners(void * object)
{
    static_cast<hkpEntity::ExtendedListeners *>(object)->~ExtendedListeners();
}

hkTypeInfo const hkpEntityExtendedListenersTypeInfo(
    "hkpEntityExtendedListeners", 0, cleanupLoadedObjecthkpEntityExtendedListeners, 0);

static hkDataObjectTypeAttribute const motionType = { "hkpMotion" };
static hkCustomAttributes::Attribute const motionAttributes[] =
{
    { "hk.DataObjectType", &motionType, &hkDataObjectTypeAttributeClass }
};
static hkCustomAttributes const motionAttributeList = { motionAttributes, 1 };

static hkpEntityDefaultStruct const hkpEntityDefaults =
{
    { -1, -1, offsetof(hkpEntityDefaultStruct, damageMultiplier), -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, offsetof(hkpEntityDefaultStruct, uid), -1, -1, -1, -1, -1, -1 },
    1.0f, 0xffffffff
};

hkInternalClassMember const hkpEntity::Members[] =
{
    { "material", &hkpMaterialClass, 0, 25, 0, 0, 0, offsetof(hkpEntity, m_material), 0 },
    { "limitContactImpulseUtil", 0, 0, 20, 0, 0, 1024, offsetof(hkpEntity, m_limitContactImpulseUtil), 0 },
    { "damageMultiplier", 0, 0, 11, 0, 0, 0, offsetof(hkpEntity, m_damageMultiplier), 0 },
    { "breakableBody", 0, 0, 20, 0, 0, 1024, offsetof(hkpEntity, m_breakableBody), 0 },
    { "solverData", 0, 0, 8, 0, 0, 1024, offsetof(hkpEntity, m_solverData), 0 },
    { "storageIndex", 0, 0, 6, 0, 0, 0, offsetof(hkpEntity, m_storageIndex), 0 },
    { "contactPointCallbackDelay", 0, 0, 6, 0, 0, 0, offsetof(hkpEntity, m_contactPointCallbackDelay), 0 },
    { "constraintsMaster", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpEntity, m_constraintsMaster), 0 },
    { "constraintsSlave", &hkpConstraintInstanceClass, 0, 22, 20, 0, 1536, offsetof(hkpEntity, m_constraintsSlave), 0 },
    { "constraintRuntime", 0, 0, 22, 4, 0, 1024, offsetof(hkpEntity, m_constraintRuntime), 0 },
    { "simulationIsland", 0, 0, 20, 0, 0, 1024, offsetof(hkpEntity, m_simulationIsland), 0 },
    { "autoRemoveLevel", 0, 0, 3, 0, 0, 0, offsetof(hkpEntity, m_autoRemoveLevel), 0 },
    { "numShapeKeysInContactPointProperties", 0, 0, 4, 0, 0, 0, offsetof(hkpEntity, m_numShapeKeysInContactPointProperties), 0 },
    { "responseModifierFlags", 0, 0, 4, 0, 0, 0, offsetof(hkpEntity, m_responseModifierFlags), 0 },
    { "uid", 0, 0, 8, 0, 0, 0, offsetof(hkpEntity, m_uid), 0 },
    { "spuCollisionCallback", &hkpEntitySpuCollisionCallbackClass, 0, 25, 0, 0, 0, offsetof(hkpEntity, m_spuCollisionCallback), 0 },
    { "motion", &hkpMaxSizeMotionClass, 0, 25, 0, 0, 0, offsetof(hkpEntity, m_motion), &motionAttributeList },
    { "contactListeners", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpEntity, m_contactListeners), 0 },
    { "actions", &hkpEntitySmallArraySerializeOverrideTypeClass, 0, 25, 0, 0, 1024, offsetof(hkpEntity, m_actions), 0 },
    { "localFrame", &hkLocalFrameClass, 0, 20, 25, 0, 0, offsetof(hkpEntity, m_localFrame), 0 },
    { "extendedListeners", &hkpEntityExtendedListenersClass, 0, 20, 25, 0, 1024, offsetof(hkpEntity, m_extendedListeners), 0 },
};

hkClass const hkpEntityClass(
    "hkpEntity", &hkpWorldObjectClass, sizeof(hkpEntity), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpEntityEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpEntity::Members), 21, &hkpEntityDefaults, 0, 0, 2);

hkClass const & hkpEntity::staticClass()
{
    return hkpEntityClass;
}

void finishLoadedObjecthkpEntity(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpEntity(flag);
}

void cleanupLoadedObjecthkpEntity(void * object)
{
    static_cast<hkpEntity *>(object)->~hkpEntity();
}

void const * getVtablehkpEntity()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpEntity)];
    } storage;
    new (storage.bytes) hkpEntity(flag);
    return storage.vtable;
}

hkTypeInfo const hkpEntityTypeInfo(
    "hkpEntity", finishLoadedObjecthkpEntity,
    cleanupLoadedObjecthkpEntity, getVtablehkpEntity());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpEntity::Members; // "?Members@hkpEntity@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkpEntitySpuCollisionCallbackEventFilterEnum; // "?hkpEntitySpuCollisionCallbackEventFilterEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpEntitySmallArraySerializeOverrideTypeClass; // "?hkpEntitySmallArraySerializeOverrideTypeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpEntitySmallArraySerializeOverrideTypeTypeInfo; // "?hkpEntitySmallArraySerializeOverrideTypeTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpEntitySpuCollisionCallbackClass; // "?hkpEntitySpuCollisionCallbackClass@@3VhkClass@@B"
// class hkTypeInfo const hkpEntitySpuCollisionCallbackTypeInfo; // "?hkpEntitySpuCollisionCallbackTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpEntityExtendedListenersClass; // "?hkpEntityExtendedListenersClass@@3VhkClass@@B"
// class hkTypeInfo const hkpEntityExtendedListenersTypeInfo; // "?hkpEntityExtendedListenersTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpEntityClass; // "?hkpEntityClass@@3VhkClass@@B"
// class hkTypeInfo const hkpEntityTypeInfo; // "?hkpEntityTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpEntity::SmallArraySerializeOverrideType::staticClass(void);
// public: static class hkClass const & hkpEntity::SpuCollisionCallback::staticClass(void);
// public: static class hkClass const & hkpEntity::ExtendedListeners::staticClass(void);
// public: static class hkClass const & hkpEntity::staticClass(void);
// void cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType(void *);
// void finishLoadedObjecthkpEntitySpuCollisionCallback(void *, int);
// void cleanupLoadedObjecthkpEntitySpuCollisionCallback(void *);
// void cleanupLoadedObjecthkpEntityExtendedListeners(void *);
// void finishLoadedObjecthkpEntity(void *, int);
// void cleanupLoadedObjecthkpEntity(void *);
// void const * getVtablehkpEntity(void);
// public: static void * hkpEntity::SpuCollisionCallback::operator new(unsigned int, void *);
// public: hkpEntity::SpuCollisionCallback::SpuCollisionCallback(class hkFinishLoadedObjectFlag);
// public: void * hkpEntity::ExtendedListeners::`scalar deleting destructor'(unsigned int);
// public: hkpEntity::ExtendedListeners::~ExtendedListeners(void);
// public: static void hkpEntity::ExtendedListeners::operator delete(void *);
// public: hkSmallArray<class hkpEntityActivationListener *>::~hkSmallArray<class hkpEntityActivationListener *>(void);
// public: hkSmallArray<class hkpEntityListener *>::~hkSmallArray<class hkpEntityListener *>(void);
// protected: void hkSmallArray<class hkpEntityActivationListener *>::releaseMemory(void);
// protected: void hkSmallArray<class hkpEntityListener *>::releaseMemory(void);
// public: int hkSmallArray<class hkpEntityActivationListener *>::getCapacity(void) const;
// void hkDeallocateChunk<class hkpEntityActivationListener *>(class hkpEntityActivationListener **, int, int);
// public: int hkSmallArray<class hkpEntityListener *>::getCapacity(void) const;
// void hkDeallocateChunk<class hkpEntityListener *>(class hkpEntityListener **, int, int);
// public: static void * hkpEntity::operator new(unsigned int, void *);

//public: static class hkClass const & hkpEntity::SmallArraySerializeOverrideType::staticClass(void)
//{
//    mangled_ppc("?staticClass@SmallArraySerializeOverrideType@hkpEntity@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpEntity::SpuCollisionCallback::staticClass(void)
//{
//    mangled_ppc("?staticClass@SpuCollisionCallback@hkpEntity@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpEntity::ExtendedListeners::staticClass(void)
//{
//    mangled_ppc("?staticClass@ExtendedListeners@hkpEntity@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpEntity::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpEntity@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpEntitySmallArraySerializeOverrideType@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpEntitySpuCollisionCallback(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpEntitySpuCollisionCallback@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpEntitySpuCollisionCallback(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpEntitySpuCollisionCallback@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkpEntityExtendedListeners(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpEntityExtendedListeners@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpEntity(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpEntity@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpEntity(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpEntity@@YAXPAX@Z");
//};

//void const * getVtablehkpEntity(void)
//{
//    mangled_ppc("?getVtablehkpEntity@@YAPBXXZ");
//};

//public: static void * hkpEntity::SpuCollisionCallback::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2SpuCollisionCallback@hkpEntity@@SAPAXIPAX@Z");
//};

//public: hkpEntity::SpuCollisionCallback::SpuCollisionCallback(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0SpuCollisionCallback@hkpEntity@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkpEntity::ExtendedListeners::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GExtendedListeners@hkpEntity@@QAAPAXI@Z");
//};

//public: hkpEntity::ExtendedListeners::~ExtendedListeners(void)
//{
//    mangled_ppc("??1ExtendedListeners@hkpEntity@@QAA@XZ");
//};

//public: static void hkpEntity::ExtendedListeners::operator delete(void *)
//{
//    mangled_ppc("??3ExtendedListeners@hkpEntity@@SAXPAX@Z");
//};

//public: hkSmallArray<class hkpEntityActivationListener *>::~hkSmallArray<class hkpEntityActivationListener *>(void)
//{
//    mangled_ppc("??1?$hkSmallArray@PAVhkpEntityActivationListener@@@@QAA@XZ");
//};

//public: hkSmallArray<class hkpEntityListener *>::~hkSmallArray<class hkpEntityListener *>(void)
//{
//    mangled_ppc("??1?$hkSmallArray@PAVhkpEntityListener@@@@QAA@XZ");
//};

//protected: void hkSmallArray<class hkpEntityActivationListener *>::releaseMemory(void)
//{
//    mangled_ppc("?releaseMemory@?$hkSmallArray@PAVhkpEntityActivationListener@@@@IAAXXZ");
//};

//protected: void hkSmallArray<class hkpEntityListener *>::releaseMemory(void)
//{
//    mangled_ppc("?releaseMemory@?$hkSmallArray@PAVhkpEntityListener@@@@IAAXXZ");
//};

//public: int hkSmallArray<class hkpEntityActivationListener *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkSmallArray@PAVhkpEntityActivationListener@@@@QBAHXZ");
//};

//void hkDeallocateChunk<class hkpEntityActivationListener *>(class hkpEntityActivationListener **, int, int)
//{
//    mangled_ppc("??$hkDeallocateChunk@PAVhkpEntityActivationListener@@@@YAXPAPAVhkpEntityActivationListener@@HH@Z");
//};

//public: int hkSmallArray<class hkpEntityListener *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkSmallArray@PAVhkpEntityListener@@@@QBAHXZ");
//};

//void hkDeallocateChunk<class hkpEntityListener *>(class hkpEntityListener **, int, int)
//{
//    mangled_ppc("??$hkDeallocateChunk@PAVhkpEntityListener@@@@YAXPAPAVhkpEntityListener@@HH@Z");
//};

//public: static void * hkpEntity::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpEntity@@SAPAXIPAX@Z");
//};

