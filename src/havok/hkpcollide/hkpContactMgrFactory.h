#pragma once

#include "havok/hkbase/hkReferencedObject.h"

class hkpCollidable;
class hkpContactMgr;
struct hkpCollisionInput;

class hkpContactMgrFactory : public hkReferencedObject
{
public:
    virtual hkpContactMgr * createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &) = 0;
};
