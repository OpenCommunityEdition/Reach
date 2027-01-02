#pragma once
#ifndef __HKPAGENTNNMACHINE_H__
#define __HKPAGENTNNMACHINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpCdBody;
#include "havok/hkbase/hkResult.h"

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
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpLinkedCollidable;

class hkpContactMgr : public hkReferencedObject
{
public:
    enum Type;
    static void * operator new(unsigned int size);
    static void operator delete(void * p);
    explicit hkpContactMgr(Type type);
    Type m_type;

    enum ToiAccept { TOI_ACCEPT, TOI_REJECT };
    enum Type { TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR, TYPE_REPORT_CONTACT_MGR, TYPE_NULL_CONTACT_MGR };
    virtual unsigned short addContactPointImpl(class hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &,
                                               struct hkpProcessCollisionOutput &, class hkpGskCache const *, class hkContactPoint &) = 0;
    virtual hkResult reserveContactPointsImpl(int count) = 0;
    virtual void removeContactPointImpl(unsigned short id, class hkpConstraintOwner & owner) = 0;
    virtual void processContactImpl(class hkpCollidable const &, hkpCollidable const &, hkpProcessCollisionInput const &,
                                    struct hkpProcessCollisionData &) = 0;
    virtual ToiAccept addToiImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &,
                                 float, hkContactPoint &, hkpGskCache const *, float &, class hkpContactPointProperties &) = 0;
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &) = 0;
    virtual void cleanup();
    unsigned short addContactPoint(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
                                   struct hkpProcessCollisionOutput & output, class hkpGskCache const * cache, class hkContactPoint & point);
    void processContact(hkpCollidable const &, hkpCollidable const &, hkpProcessCollisionInput const &, hkpProcessCollisionData &);
    hkResult reserveContactPoints(int count);
    void removeContactPoint(unsigned short id, class hkpConstraintOwner & owner);
    ToiAccept addToi(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionOutput & output, float toi, hkContactPoint & cp, hkpGskCache const * cache,
        float & projectedVelocity, class hkpContactPointProperties & propertiesOut);
    void removeToi(class hkpConstraintOwner & owner, class hkpContactPointProperties & properties);
};

struct __declspec(align(16)) hkpAgentNnEntry : hkpAgentEntry
{
    unsigned short m_agentIndexOnCollidable[2];
    hkpContactMgr * m_contactMgr;
    unsigned char m_collisionQualityIndex;
    unsigned char m_nnTrackType;
    hkpLinkedCollidable * m_collidable[2];
    float m_timeOfSeparatingNormal;
    hkpCollidable * getCollidableA();
    hkpCollidable * getCollidableB();
};

struct hkpAgentNnTimEntry : hkpAgentNnEntry
{
    hkVector4 m_separatingNormal;
};

struct hkpAgentNnSector
{
    hkpAgentNnEntry * getBegin();
    hkpAgentNnEntry * getEnd();

    __declspec(align(16)) unsigned char m_data[512];
};

struct hkpAgentNnTrack
{
    hkpAgentNnTrack();
    ~hkpAgentNnTrack();
    int getSectorSize(int index) const;

    unsigned int m_bytesUsedInLastSector;
    hkInplaceArray<hkpAgentNnSector *, 1> m_sectors;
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
    hkpAgent3ProcessInput(hkpAgent3ProcessInput const & input);
    hkpAgent3ProcessInput();

    hkPadSpu<float> m_distAtT1;
    hkVector4 m_linearTimInfo;
};

#include "havok/hkpcollide/hkpCdBodyClass.h"

struct hkAgentNnMachineBodyTemp
{
    hkAgentNnMachineBodyTemp();
    hkpCdBody m_bodyA;
    hkpCdBody m_bodyB;
    hkTransform m_transformA;
    hkTransform m_transformB;
};

/* ---------- prototypes */

extern "C" hkpCdBody const * hkAgentMachine_processTransformedShapes(hkpCdBody const * body,
    hkpCdBody * bodies, class hkMotionState * motions, int capacity, hkPadSpu<hkUint8> & command);
extern "C" void hkAgentNnMachine_GetAgentType(hkpCdBody const & a, hkpCdBody const & b,
    struct hkpCollisionInput const & input, int & agentType, int & flip);
extern "C" hkpAgentNnEntry * hkAgentNnMachine_CreateAgent(hkpAgentNnTrack & track, hkpLinkedCollidable * a,
    hkpCdBody const * bodyA, hkpLinkedCollidable * b, hkpCdBody const * bodyB, hkUint8 command, int agentType,
    hkpProcessCollisionInput & input, hkpContactMgr * mgr);
extern "C" void hkAgentNnMachine_AppendTrack(hkpAgentNnTrack & dst, hkpAgentNnTrack & src);
extern "C" hkpAgentNnEntry * hkAgentNnMachine_CopyAndRelinkAgentEntry(hkpAgentNnTrack & dst, hkpAgentNnEntry * entry);
extern "C" void hkAgentNnMachine_InternalDeallocateEntry(hkpAgentNnTrack & track, hkpAgentNnEntry * entry);
extern "C" void hkAgentNnMachine_DestroyAgent(hkpAgentNnTrack & track, hkpAgentNnEntry * entry,
    class hkpCollisionDispatcher * dispatcher, class hkpConstraintOwner & owner);
extern "C" void hkAgentNnMachine_InvalidateTimInAgent(hkpAgentNnEntry * entry, struct hkpCollisionInput const & input);
extern "C" void hkAgentNnMachine_WarpTimeInAgent(hkpAgentNnEntry * entry, float oldTime, float newTime,
    struct hkpCollisionInput const & input);
extern "C" void hkAgentNnMachine_ProcessAgent(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & input,
    hkpProcessCollisionOutput & output, hkpContactMgr * mgr);
extern "C" bool hkAgentNnMachine_IsEntryOnTrack(hkpAgentNnTrack & track, hkpAgentNnEntry * entry);
extern "C" void hkAgentNnMachine_UpdateShapeCollectionFilter(hkpAgentNnEntry * entry, hkpCollisionInput const & input, class hkpConstraintOwner & owner);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENTNNMACHINE_H__

