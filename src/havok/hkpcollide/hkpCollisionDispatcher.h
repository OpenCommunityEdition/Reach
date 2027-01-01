#pragma once
#ifndef __HKPCOLLISIONDISPATCHER_H__
#define __HKPCOLLISIONDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpCollisionAgent;
class hkpCdBody;
class hkpContactMgr;
class hkpContactMgrFactory;
struct hkpCollisionInput;

class hkpCollisionDispatcher : public hkReferencedObject
{
public:
    void setEnableChecks(hkBool enable);

    void registerAlternateShapeType(hkpShapeType type, hkpShapeType alternate);
    int hasAlternateType(hkpShapeType type, hkpShapeType alternateType);

private:
    hkpCollisionAgent * (*m_createNullAgent)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    hkpContactMgrFactory * m_contactMgrFactories[8][8];
    __declspec(align(16)) unsigned int m_hasAlternateType[32];
};

#include "havok/hkbase/hkMemoryRouter.h"

struct hkpCollisionInput
{
    hkPadSpu<hkpCollisionDispatcher *> m_dispatcher;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONDISPATCHER_H__

