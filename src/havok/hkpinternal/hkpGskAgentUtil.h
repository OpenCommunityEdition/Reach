#pragma once
#ifndef __HKPGSKAGENTUTIL_H__
#define __HKPGSKAGENTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"

class hkpGskCache;
struct hkpGskManifold;
struct hkpProcessCollisionOutput;

void hkGskAgentUtil_processCollisionNoTim(hkpAgent3Input const &, hkpAgentEntry *, void *, hkpGskCache &, hkpGskManifold &, hkVector4 &, hkpProcessCollisionOutput &);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKAGENTUTIL_H__

