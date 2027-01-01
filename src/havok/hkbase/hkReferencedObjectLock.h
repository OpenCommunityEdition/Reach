#pragma once

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkMultiThreadCheck.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

class hkReferencedObjectLock : public hkReferencedObject, public hkSingleton<hkReferencedObjectLock>
{
public:
    hkReferencedObjectLock();
    static void * operator new(unsigned int size);
    static void operator delete(void * p);
    void lock();
    void unlock();

    LockMode m_lockMode;
    int m_lockCount;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection m_criticalSection;
};
