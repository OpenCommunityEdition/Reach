#pragma once
#ifndef __HKPCONVEXLISTAGENT3_H__
#define __HKPCONVEXLISTAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"

class hkpProcessCollisionOutputBackup
{
public:
    explicit hkpProcessCollisionOutputBackup(hkpProcessCollisionOutput const & output);
    void rollbackOutput(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionOutput &, hkpContactMgr *);

private:
    hkpProcessCdPoint * m_firstFreeContactPoint;
    hkpProcessCollisionOutput::PotentialInfo m_potentialInfo;
    hkpProcessCollisionData::ToiInfo m_toi;
};

class hkpMapPointsToSubShapeContactMgr : public hkpContactMgr
{
public:
    explicit hkpMapPointsToSubShapeContactMgr(hkpContactMgr *);
    virtual ~hkpMapPointsToSubShapeContactMgr();
    virtual Type getType() const;
    virtual unsigned short addContactPointImpl(class hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &,
                                               struct hkpProcessCollisionOutput &, class hkpGskCache const *, class hkContactPoint &);
    virtual hkResult reserveContactPointsImpl(int count);
    virtual void removeContactPointImpl(unsigned short id, class hkpConstraintOwner & owner);
    virtual void processContactImpl(class hkpCollidable const &, hkpCollidable const &, hkpProcessCollisionInput const &,
                                    struct hkpProcessCollisionData &);
    virtual ToiAccept addToiImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &, hkpProcessCollisionOutput &,
                                 float, hkContactPoint &, hkpGskCache const *, float &, class hkpContactPointProperties &);
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &);
    virtual void cleanup();
    hkpContactMgr * m_contactMgr;
    hkBool m_invalidPoint;
};

class hkpCollisionDispatcher;

namespace hkConvexListAgent3
{
    void registerAgent3(hkpCollisionDispatcher * dispatcher);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXLISTAGENT3_H__

