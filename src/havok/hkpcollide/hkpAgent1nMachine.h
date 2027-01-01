#pragma once
#ifndef __HKPAGENT1NMACHINE_H__
#define __HKPAGENT1NMACHINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"

struct __declspec(align(16)) hkpAgent1nMachineEntry : hkpAgentEntry
{
    unsigned int m_shapeKey;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENT1NMACHINE_H__

