/* ---------- headers */

#include "havok\hkputilities\hkpSerializedAgentNnEntryClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSerializedTrack1nInfoClass_Members[] =
{
    { "sectors", &hkpAgent1nSectorClass, 0, 22, 20, 0, 0, offsetof(hkpSerializedTrack1nInfo, m_sectors), 0 },
    { "subTracks", &hkpSerializedSubTrack1nInfoClass, 0, 22, 20, 0, 0, offsetof(hkpSerializedTrack1nInfo, m_subTracks), 0 }
};

hkClass const hkpSerializedTrack1nInfoClass(
    "hkpSerializedTrack1nInfo", 0, sizeof(hkpSerializedTrack1nInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedTrack1nInfoClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSerializedTrack1nInfo::staticClass()
{
    return hkpSerializedTrack1nInfoClass;
}

static hkInternalClassMember const hkpSerializedSubTrack1nInfoClass_Members[] =
{
    { "sectorIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpSerializedSubTrack1nInfo, m_sectorIndex), 0 },
    { "offsetInSector", 0, 0, 7, 0, 0, 0, offsetof(hkpSerializedSubTrack1nInfo, m_offsetInSector), 0 }
};

hkClass const hkpSerializedSubTrack1nInfoClass(
    "hkpSerializedSubTrack1nInfo", &hkpSerializedTrack1nInfoClass, sizeof(hkpSerializedSubTrack1nInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedSubTrack1nInfoClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSerializedSubTrack1nInfo::staticClass()
{
    return hkpSerializedSubTrack1nInfoClass;
}

static hkInternalClassEnumItem const hkpSerializedAgentNnEntrySerializedAgentTypeEnumItems[] =
{
    { 0, "INVALID_AGENT_TYPE" },
    { 1, "BOX_BOX_AGENT3" },
    { 2, "CAPSULE_TRIANGLE_AGENT3" },
    { 3, "PRED_GSK_AGENT3" },
    { 4, "PRED_GSK_CYLINDER_AGENT3" },
    { 5, "CONVEX_LIST_AGENT3" },
    { 6, "LIST_AGENT3" },
    { 7, "BV_TREE_AGENT3" },
    { 8, "COLLECTION_COLLECTION_AGENT3" },
    { 9, "COLLECTION_AGENT3" }
};

static hkInternalClassEnum const hkpSerializedAgentNnEntry_Enums[] =
{
    { "SerializedAgentType", hkpSerializedAgentNnEntrySerializedAgentTypeEnumItems, 10, 0, 0 }
};

extern hkClassEnum const * const hkpSerializedAgentNnEntrySerializedAgentTypeEnum =
    reinterpret_cast<hkClassEnum const *>(&hkpSerializedAgentNnEntry_Enums[0]);

static hkInternalClassMember const hkpSerializedAgentNnEntryClass_Members[] =
{
    { "bodyA", &hkpEntityClass, 0, 20, 25, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_bodyA), 0 },
    { "bodyB", &hkpEntityClass, 0, 20, 25, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_bodyB), 0 },
    { "bodyAId", 0, 0, 30, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_bodyAId), 0 },
    { "bodyBId", 0, 0, 30, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_bodyBId), 0 },
    { "useEntityIds", 0, 0, 1, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_useEntityIds), 0 },
    { "agentType", 0, hkpSerializedAgentNnEntrySerializedAgentTypeEnum, 24, 3, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_agentType), 0 },
    { "atom", &hkpSimpleContactConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_atom), 0 },
    { "propertiesStream", 0, 0, 22, 4, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_propertiesStream), 0 },
    { "contactPoints", &hkContactPointClass, 0, 22, 25, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_contactPoints), 0 },
    { "cpIdMgr", 0, 0, 22, 4, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_cpIdMgr), 0 },
    { "nnEntryData", 0, 0, 4, 0, 128, 0, offsetof(hkpSerializedAgentNnEntry, m_nnEntryData), 0 },
    { "trackInfo", &hkpSerializedTrack1nInfoClass, 0, 25, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_trackInfo), 0 },
    { "endianCheckBuffer", 0, 0, 4, 0, 4, 0, offsetof(hkpSerializedAgentNnEntry, m_endianCheckBuffer), 0 },
    { "version", 0, 0, 8, 0, 0, 0, offsetof(hkpSerializedAgentNnEntry, m_version), 0 }
};

hkClass const hkpSerializedAgentNnEntryClass(
    "hkpSerializedAgentNnEntry", &hkReferencedObjectClass, sizeof(hkpSerializedAgentNnEntry), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpSerializedAgentNnEntry_Enums), 1,
    reinterpret_cast<hkClassMember const *>(hkpSerializedAgentNnEntryClass_Members), 14,
    0, 0, 0, 0);

hkClass const & hkpSerializedAgentNnEntry::staticClass()
{
    return hkpSerializedAgentNnEntryClass;
}

void finishLoadedObjecthkpSerializedTrack1nInfo(void * p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (p) hkpSerializedTrack1nInfo(flag);
}

void cleanupLoadedObjecthkpSerializedTrack1nInfo(void * p)
{
    static_cast<hkpSerializedTrack1nInfo *>(p)->~hkpSerializedTrack1nInfo();
}

hkTypeInfo const hkpSerializedTrack1nInfoTypeInfo(
    "hkpSerializedTrack1nInfo", finishLoadedObjecthkpSerializedTrack1nInfo,
    cleanupLoadedObjecthkpSerializedTrack1nInfo, 0);

void finishLoadedObjecthkpSerializedSubTrack1nInfo(void * p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (p) hkpSerializedSubTrack1nInfo(flag);
}

void cleanupLoadedObjecthkpSerializedSubTrack1nInfo(void * p)
{
    static_cast<hkpSerializedSubTrack1nInfo *>(p)->~hkpSerializedSubTrack1nInfo();
}

hkTypeInfo const hkpSerializedSubTrack1nInfoTypeInfo(
    "hkpSerializedSubTrack1nInfo", finishLoadedObjecthkpSerializedSubTrack1nInfo,
    cleanupLoadedObjecthkpSerializedSubTrack1nInfo, 0);

void finishLoadedObjecthkpSerializedAgentNnEntry(void * p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (p) hkpSerializedAgentNnEntry(flag);
}

void cleanupLoadedObjecthkpSerializedAgentNnEntry(void * p)
{
    static_cast<hkpSerializedAgentNnEntry *>(p)->~hkpSerializedAgentNnEntry();
}

void const * getVtablehkpSerializedAgentNnEntry()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSerializedAgentNnEntry)];
    } storage;
    new (storage.bytes) hkpSerializedAgentNnEntry(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSerializedAgentNnEntryTypeInfo(
    "hkpSerializedAgentNnEntry", finishLoadedObjecthkpSerializedAgentNnEntry,
    cleanupLoadedObjecthkpSerializedAgentNnEntry, getVtablehkpSerializedAgentNnEntry());

/* ---------- private code */
