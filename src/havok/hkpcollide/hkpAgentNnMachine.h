#pragma once
#ifndef __HKPAGENTNNMACHINE_H__
#define __HKPAGENTNNMACHINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpCdBody;
class hkpContactMgr;
struct hkpProcessCollisionInput;

struct hkpAgentEntry
{
    unsigned char m_streamCommand;
    unsigned char m_agentType;
    unsigned char m_numContactPoints;
    unsigned char m_size;
};

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpLinkedCollidable;

class hkpContactMgr : public hkReferencedObject
{
public:
    virtual ~hkpContactMgr();
};

struct __declspec(align(16)) hkpAgentNnEntry : hkpAgentEntry
{
    unsigned short m_agentIndexOnCollidable[2];
    hkpContactMgr * m_contactMgr;
    signed char m_collisionQualityIndex;
    unsigned char m_nnTrackType;
    hkpLinkedCollidable * m_collidable[2];
};

struct hkpAgentNnSector
{
    hkpAgentNnEntry * getBegin();
    hkpAgentNnEntry * getEnd();

    __declspec(align(16)) unsigned char m_data[512];
};

struct hkpAgentNnTrack
{
    int getSectorSize(int index) const;

    int m_bytesUsedInLastSector;
    hkArray<hkpAgentNnSector *> m_sectors;
};

struct hkpAgent3Input
{
    hkpAgent3Input();

    hkPadSpu<hkpCdBody const *> m_bodyA;
    hkPadSpu<hkpCdBody const *> m_bodyB;
    hkPadSpu<hkpCdBody const *> m_bodyBInWorld;
    hkPadSpu<hkpProcessCollisionInput const *> m_input;
    hkPadSpu<hkpContactMgr *> m_contactMgr;
    hkTransform m_aTb;
};

struct hkpAgent3ProcessInput : hkpAgent3Input
{
    hkpAgent3ProcessInput();

    hkPadSpu<float> m_distAtT1;
    hkVector4 m_linearTimInfo;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENTNNMACHINE_H__

