#pragma once
#ifndef __HKPTYPEDBROADPHASEDISPATCHER_H__
#define __HKPTYPEDBROADPHASEDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpNullBroadPhaseListener.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"

class hkpCollidableCollidableFilter;

class hkpBroadPhaseHandlePair
{
public:
    hkpBroadPhaseHandle * m_a;
    hkpBroadPhaseHandle * m_b;
};

template<>
struct hkIsPodType<hkpBroadPhaseHandlePair> : public hkTraitBool<false>
{
};

class hkpTypedBroadPhaseDispatcher
{
public:
    enum { HK_MAX_BROADPHASE_TYPE = 8 };

    void setBroadPhaseListener(hkpBroadPhaseListener * listener, int a, int b);
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpTypedBroadPhaseDispatcher) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpTypedBroadPhaseDispatcher)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/BroadPhase/hkpTypedBroadPhaseDispatcher.h", 25))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpTypedBroadPhaseDispatcher));
        }
    }
    hkpTypedBroadPhaseDispatcher();
    ~hkpTypedBroadPhaseDispatcher();
    void addPairs(hkpTypedBroadPhaseHandlePair * pairs, int count, hkpCollidableCollidableFilter const * filter) const;
    void removePairs(hkpTypedBroadPhaseHandlePair * pairs, int count) const;
    static void removeDuplicates(hkArray<hkpBroadPhaseHandlePair> & newPairs, hkArray<hkpBroadPhaseHandlePair> & deletedPairs);

private:
    hkpBroadPhaseListener * m_listeners[HK_MAX_BROADPHASE_TYPE][HK_MAX_BROADPHASE_TYPE];
    hkpNullBroadPhaseListener m_nullListener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkpTypedBroadPhaseDispatcher::setBroadPhaseListener(hkpBroadPhaseListener * listener, int a, int b)
{
    if (!(a < HK_MAX_BROADPHASE_TYPE && b < HK_MAX_BROADPHASE_TYPE))
    {
        char buf[512];
        hkErrStream stream(buf, sizeof(buf));
        stream << "a < HK_MAX_BROADPHASE_TYPE && b < HK_MAX_BROADPHASE_TYPE" << "\n";
        stream << "A broadphase listener which has not been set is being called";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x7e237c69, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/BroadPhase/hkpTypedBroadPhaseDispatcher.inl", 17))
        {
            __debugbreak();
        }
    }
    m_listeners[a][b] = listener;
}

#endif // __HKPTYPEDBROADPHASEDISPATCHER_H__

