#pragma once
#ifndef __HKPNULLCONTACTMGRFACTORY_H__
#define __HKPNULLCONTACTMGRFACTORY_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpContactMgrFactory.h"
#include "havok/hkpdynamics/hkpNullContactMgr.h"

/* ---------- constants */

/* ---------- definitions */

class hkpNullContactMgrFactory : public hkpContactMgrFactory
{
public:
    static void * operator new(unsigned int size);
    static void operator delete(void * p);

    hkpNullContactMgrFactory();

    virtual hkpContactMgr * createContactMgr(hkpCollidable const & a, hkpCollidable const & b, hkpCollisionInput const & input);

    hkpNullContactMgr m_contactMgr;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPNULLCONTACTMGRFACTORY_H__
