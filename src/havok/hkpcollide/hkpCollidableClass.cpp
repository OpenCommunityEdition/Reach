/* ---------- headers */

#include "havok\hkpcollide\hkpCollidableClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassEnumItem const ForceCollideOntoPpuReasonsItems[] =
{
    { hkpCollidable::FORCE_PPU_USER_REQUEST, "FORCE_PPU_USER_REQUEST" },
    { hkpCollidable::FORCE_PPU_SHAPE_REQUEST, "FORCE_PPU_SHAPE_REQUEST" },
    { hkpCollidable::FORCE_PPU_MODIFIER_REQUEST, "FORCE_PPU_MODIFIER_REQUEST" }
};

static hkInternalClassEnum const hkpCollidableEnums[] =
{
    { "ForceCollideOntoPpuReasons", ForceCollideOntoPpuReasonsItems, 3, 0, 0 }
};

hkClassEnum const * hkpCollidableForceCollideOntoPpuReasonsEnum = reinterpret_cast<hkClassEnum const *>(&hkpCollidableEnums[0]);

static hkInternalClassMember const BoundingVolumeDataMembers[] =
{
    { "min", 0, 0, 8, 0, 3, 0, offsetof(hkpCollidable::BoundingVolumeData, m_min), 0 },
    { "expansionMin", 0, 0, 4, 0, 3, 0, offsetof(hkpCollidable::BoundingVolumeData, m_expansionMin), 0 },
    { "expansionShift", 0, 0, 4, 0, 0, 0, offsetof(hkpCollidable::BoundingVolumeData, m_expansionShift), 0 },
    { "max", 0, 0, 8, 0, 3, 0, offsetof(hkpCollidable::BoundingVolumeData, m_max), 0 },
    { "expansionMax", 0, 0, 4, 0, 3, 0, offsetof(hkpCollidable::BoundingVolumeData, m_expansionMax), 0 },
    { "padding", 0, 0, 4, 0, 0, 0, offsetof(hkpCollidable::BoundingVolumeData, m_padding), 0 },
    { "numChildShapeAabbs", 0, 0, 6, 0, 0, 1024, offsetof(hkpCollidable::BoundingVolumeData, m_numChildShapeAabbs), 0 },
    { "capacityChildShapeAabbs", 0, 0, 6, 0, 0, 1024, offsetof(hkpCollidable::BoundingVolumeData, m_capacityChildShapeAabbs), 0 },
    { "childShapeAabbs", 0, 0, 20, 0, 0, 1024, offsetof(hkpCollidable::BoundingVolumeData, m_childShapeAabbs), 0 },
    { "childShapeKeys", 0, 0, 20, 0, 0, 1024, offsetof(hkpCollidable::BoundingVolumeData, m_childShapeKeys), 0 }
};

hkClass const hkpCollidableBoundingVolumeDataClass(
    "hkpCollidableBoundingVolumeData", 0, sizeof(hkpCollidable::BoundingVolumeData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(BoundingVolumeDataMembers), 10,
    0, 0, 0, 0);

hkClass const & hkpCollidable::BoundingVolumeData::staticClass()
{
    return hkpCollidableBoundingVolumeDataClass;
}

void finishLoadedObjecthkpCollidableBoundingVolumeData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCollidable::BoundingVolumeData(flag);
}

void cleanupLoadedObjecthkpCollidableBoundingVolumeData(void * object)
{
    static_cast<hkpCollidable::BoundingVolumeData *>(object)->~BoundingVolumeData();
}

hkTypeInfo const hkpCollidableBoundingVolumeDataTypeInfo(
    "hkpCollidableBoundingVolumeData", finishLoadedObjecthkpCollidableBoundingVolumeData, cleanupLoadedObjecthkpCollidableBoundingVolumeData, 0);

hkInternalClassMember const hkpCollidable::Members[] =
{
    { "ownerOffset", 0, 0, 3, 0, 0, 1024, offsetof(hkpCollidable, m_ownerOffset), 0 },
    { "forceCollideOntoPpu", 0, 0, 4, 0, 0, 0, offsetof(hkpCollidable, m_forceCollideOntoPpu), 0 },
    { "shapeSizeOnSpu", 0, 0, 6, 0, 0, 1024, offsetof(hkpCollidable, m_shapeSizeOnSpu), 0 },
    { "broadPhaseHandle", &hkpTypedBroadPhaseHandleClass, 0, 25, 0, 0, 0, offsetof(hkpCollidable, m_broadPhaseHandle), 0 },
    { "boundingVolumeData", &hkpCollidableBoundingVolumeDataClass, 0, 25, 0, 0, 1024, offsetof(hkpCollidable, m_boundingVolumeData), 0 },
    { "allowedPenetrationDepth", 0, 0, 11, 0, 0, 0, offsetof(hkpCollidable, m_allowedPenetrationDepth), 0 }
};

hkClass const hkpCollidableClass(
    "hkpCollidable", &hkpCdBodyClass, sizeof(hkpCollidable), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpCollidableEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCollidable::Members), 6,
    0, 0, 0, 0);

hkClass const & hkpCollidable::staticClass()
{
    return hkpCollidableClass;
}

void finishLoadedObjecthkpCollidable(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCollidable(flag);
}

void cleanupLoadedObjecthkpCollidable(void * object)
{
    static_cast<hkpCollidable *>(object)->~hkpCollidable();
}

hkTypeInfo const hkpCollidableTypeInfo("hkpCollidable", finishLoadedObjecthkpCollidable, cleanupLoadedObjecthkpCollidable, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpCollidable::Members; // "?Members@hkpCollidable@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkpCollidableForceCollideOntoPpuReasonsEnum; // "?hkpCollidableForceCollideOntoPpuReasonsEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpCollidableBoundingVolumeDataClass; // "?hkpCollidableBoundingVolumeDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCollidableBoundingVolumeDataTypeInfo; // "?hkpCollidableBoundingVolumeDataTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpCollidableClass; // "?hkpCollidableClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCollidableTypeInfo; // "?hkpCollidableTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCollidable::BoundingVolumeData::staticClass(void);
// public: static class hkClass const & hkpCollidable::staticClass(void);
// void finishLoadedObjecthkpCollidableBoundingVolumeData(void *, int);
// void cleanupLoadedObjecthkpCollidableBoundingVolumeData(void *);
// void finishLoadedObjecthkpCollidable(void *, int);
// void cleanupLoadedObjecthkpCollidable(void *);
// public: static void * hkpCollidable::BoundingVolumeData::operator new(unsigned int, void *);
// public: void * hkpCollidable::`scalar deleting destructor'(unsigned int);
// public: static void hkpCollidable::operator delete(void *);
// public: static void * hkpCollidable::operator new(unsigned int, void *);

//public: static class hkClass const & hkpCollidable::BoundingVolumeData::staticClass(void)
//{
//    mangled_ppc("?staticClass@BoundingVolumeData@hkpCollidable@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpCollidable::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCollidable@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpCollidableBoundingVolumeData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCollidableBoundingVolumeData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCollidableBoundingVolumeData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCollidableBoundingVolumeData@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpCollidable(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpCollidable@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpCollidable(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCollidable@@YAXPAX@Z");
//};

//public: static void * hkpCollidable::BoundingVolumeData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2BoundingVolumeData@hkpCollidable@@SAPAXIPAX@Z");
//};

//public: void * hkpCollidable::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkpCollidable@@QAAPAXI@Z");
//};

//public: static void hkpCollidable::operator delete(void *)
//{
//    mangled_ppc("??3hkpCollidable@@SAXPAX@Z");
//};

//public: static void * hkpCollidable::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpCollidable@@SAPAXIPAX@Z");
//};

