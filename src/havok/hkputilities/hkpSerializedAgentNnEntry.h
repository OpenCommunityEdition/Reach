#pragma once
#ifndef __HKPSERIALIZEDAGENTNNENTRY_H__
#define __HKPSERIALIZEDAGENTNNENTRY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpEntity.h"

struct hkpSerializedSubTrack1nInfo;

struct hkpSerializedTrack1nInfo
{
    ~hkpSerializedTrack1nInfo();

    hkArray<hkpAgent1nSector *> m_sectors;
    hkArray<hkpSerializedSubTrack1nInfo *> m_subTracks;
};

struct hkpSerializedSubTrack1nInfo : public hkpSerializedTrack1nInfo
{
    int m_sectorIndex;
    int m_offsetInSector;
};

struct hkpSerializedAgentNnEntry : public hkReferencedObject
{
    enum SerializedAgentType
    {
        INVALID_AGENT_TYPE,
        BOX_BOX_AGENT3,
        CAPSULE_TRIANGLE_AGENT3,
        PRED_GSK_AGENT3,
        PRED_GSK_CYLINDER_AGENT3,
        CONVEX_LIST_AGENT3,
        LIST_AGENT3,
        BV_TREE_AGENT3,
        COLLECTION_COLLECTION_AGENT3,
        COLLECTION_AGENT3
    };

    unsigned int & endianCheckUint32();
    virtual ~hkpSerializedAgentNnEntry();

    hkpEntity * m_bodyA;
    hkpEntity * m_bodyB;
    unsigned long m_bodyAId;
    unsigned long m_bodyBId;
    hkBool m_useEntityIds;
    hkEnum<SerializedAgentType, signed char> m_agentType;
    hkpSimpleContactConstraintAtom m_atom;
    hkArray<unsigned char> m_propertiesStream;
    hkArray<hkContactPoint> m_contactPoints;
    hkArray<unsigned char> m_cpIdMgr;
    unsigned char m_nnEntryData[128];
    hkpSerializedTrack1nInfo m_trackInfo;
    unsigned char m_endianCheckBuffer[4];
    unsigned int m_version;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSERIALIZEDAGENTNNENTRY_H__

