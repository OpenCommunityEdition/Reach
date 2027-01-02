#pragma once

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpCollidable;
class hkpContactMgr;
struct hkpCollisionInput;

#ifndef __HKPCONTACTMGRFACTORY_DEFINED__
#define __HKPCONTACTMGRFACTORY_DEFINED__
class hkpContactMgrFactory : public hkReferencedObject
{
public:
    virtual void calcContentStatistics(class hkStatisticsCollector * collector, class hkClass const * cls) const;
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * obj = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
        return obj;
    }
    static void operator delete(void * p)
    {
        hkReferencedObject * obj = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
    }
    virtual hkpContactMgr * createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &) = 0;
};
#endif
