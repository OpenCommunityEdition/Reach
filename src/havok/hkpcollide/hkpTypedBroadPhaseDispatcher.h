#pragma once
#ifndef __HKPTYPEDBROADPHASEDISPATCHER_H__
#define __HKPTYPEDBROADPHASEDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpNullBroadPhaseListener.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"
#include "havok/hkbase/hkArrayUtil.h"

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

#endif // __HKPTYPEDBROADPHASEDISPATCHER_H__

