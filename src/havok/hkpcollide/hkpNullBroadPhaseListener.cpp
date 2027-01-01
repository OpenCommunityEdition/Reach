/* ---------- headers */

#include "havok\hkpcollide\hkpNullBroadPhaseListener.h"
#include "havok\hkbase\hkError.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Dispatch\\BroadPhase\\hkpNullBroadPhaseListener.cpp"

/* ---------- public code */


void hkpNullBroadPhaseListener::addCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    HK_ASSERT2(0x39058a90, 0, "A broadphase pair has been created for which no handler has been registered");
}

void hkpNullBroadPhaseListener::removeCollisionPair(hkpTypedBroadPhaseHandlePair & pair)
{
    HK_ASSERT2(0x1cb5bb15, 0, "A broadphase pair has been deleted for which no handler has been registered");
}
