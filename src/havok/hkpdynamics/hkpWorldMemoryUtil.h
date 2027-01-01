#pragma once
#ifndef __HKPWORLDMEMORYUTIL_H__
#define __HKPWORLDMEMORYUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryAllocator.h"

class hkpWorld;

hkMemoryAllocator::MemoryState hkGetOutOfMemoryState();
void hkSetOutOfMemoryState(hkMemoryAllocator::MemoryState state);

enum hkpStepResult
{
    HK_STEP_RESULT_SUCCESS,
    HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION,
    HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE,
    HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE
};

class hkpWorldMemoryUtil
{
public:
    static void watchHeapMemory(hkpWorld * world);
    static void checkMemoryForIntegration(hkpWorld * world);
    static void tryToRecoverFromMemoryErrors(hkpWorld * world);

private:
    static void repeatCollideAndToiHandling(hkpWorld * world);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDMEMORYUTIL_H__

