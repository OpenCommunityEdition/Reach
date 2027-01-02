#pragma once

#include "havok/hkbase/hkReferencedObject.h"

class hkpCollidable;
class hkpContactMgr;
struct hkpCollisionInput;

class hkpContactMgrFactory : public hkReferencedObject
{
public:
    hkpContactMgrFactory();
    virtual ~hkpContactMgrFactory();
    virtual void calcContentStatistics(class hkStatisticsCollector * collector, class hkClass const * cls) const;
    static void operator delete(void * p);
    virtual hkpContactMgr * createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &) = 0;
};
