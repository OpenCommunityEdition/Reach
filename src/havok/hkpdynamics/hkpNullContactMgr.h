#pragma once
#ifndef __HKPNULLCONTACTMGR_H__
#define __HKPNULLCONTACTMGR_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpAgentNnMachine.h"

/* ---------- constants */

/* ---------- definitions */

class hkpNullContactMgr : public hkpContactMgr
{
public:
    hkpNullContactMgr();

    virtual unsigned short addContactPointImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionOutput & output, hkpGskCache const * cache, hkContactPoint & point);
    virtual hkResult reserveContactPointsImpl(int count);
    virtual void removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner);
    virtual void processContactImpl(hkpCollidable const & a, hkpCollidable const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionData & data);
    virtual ToiAccept addToiImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
        hkpProcessCollisionOutput & output, float toi, hkContactPoint & cp, hkpGskCache const * gskCache,
        float & projectedVelocity, hkpContactPointProperties & properties);
    virtual void removeToiImpl(hkpConstraintOwner & owner, hkpContactPointProperties & properties);
    virtual void cleanup();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPNULLCONTACTMGR_H__
