#pragma once
#ifndef __HKPSERIALIZEDAGENTNNENTRY_H__
#define __HKPSERIALIZEDAGENTNNENTRY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpEntity.h"

class hkClass;
#define HK_SERIALIZED_AGENT_NN_ENTRY_VERSION 1

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#if defined(HK_SOURCE_ROOT)
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Utilities/Dynamics/SaveContactPoints/hkpSerializedAgentNnEntry.h"
#else
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/Dynamics/SaveContactPoints/hkpSerializedAgentNnEntry.h"
#endif

struct hkpSerializedSubTrack1nInfo;

struct hkpSerializedTrack1nInfo
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int n, void * p)
    {
#line 35
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSerializedTrack1nInfo));
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSerializedTrack1nInfo));
        }
    }
    hkpSerializedTrack1nInfo() {}
    hkpSerializedTrack1nInfo(hkFinishLoadedObjectFlag f) : m_sectors(f), m_subTracks(f) {}
    hkBool isEmpty() const;
    ~hkpSerializedTrack1nInfo();

    hkArray<hkpAgent1nSector *> m_sectors;
    hkArray<hkpSerializedSubTrack1nInfo *> m_subTracks;
};

struct hkpSerializedSubTrack1nInfo : public hkpSerializedTrack1nInfo
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int n, void * p)
    {
#line 52
        HK_ASSERT(0x77bb90a1, n == sizeof(hkpSerializedSubTrack1nInfo));
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpSerializedSubTrack1nInfo));
        }
    }
    hkpSerializedSubTrack1nInfo() : m_sectorIndex(-1) {}
    hkpSerializedSubTrack1nInfo(hkFinishLoadedObjectFlag f) : hkpSerializedTrack1nInfo(f) {}
    int m_sectorIndex;
    int m_offsetInSector;
};

struct hkpSerializedAgentNnEntry : public hkReferencedObject
{
    static hkClass const & staticClass();
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int, void * p)
    {
        return p;
    }
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
    hkpSerializedAgentNnEntry();
    hkpSerializedAgentNnEntry(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_atom(f), m_propertiesStream(f), m_contactPoints(f), m_cpIdMgr(f), m_trackInfo(f)
    {
        if (f.m_finishing)
        {
#line 80
            HK_ASSERT2(0xad8755cc, m_version == HK_SERIALIZED_AGENT_NN_ENTRY_VERSION, "You're trying to load an older version of hkpSerializedAgentNnEntry, which may be not compatible with this build.");
        }
    }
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

#pragma pop_macro("__FILE_HAVOK__")
#undef HK_SERIALIZED_AGENT_NN_ENTRY_VERSION

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSERIALIZEDAGENTNNENTRY_H__

