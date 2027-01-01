#pragma once
#ifndef __HKPAGENT1NMACHINEPROCESS_H__
#define __HKPAGENT1NMACHINEPROCESS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkSweptTransformUtil.h"

#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgent3Bridge.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkMonitorStream.h"

struct hkpAgent1nMachineTimEntry : hkpAgent1nMachineEntry
{
    hkVector4 m_separatingNormal;
};

bool hkMemoryStateIsOutOfMemory(int id);
extern "C" hkpCdBody const * hkAgentMachine_processTransformedShapes(hkpCdBody const *, hkpCdBody *, hkMotionState *, int, hkPadSpu<unsigned char> &);
extern "C" void hkAgent1nMachine_Weld(hkpAgent3ProcessInput &, hkpShapeContainer const *, hkpProcessCollisionOutput &);

struct hkAgentNmMachineBodyTemp
{
    hkAgentNmMachineBodyTemp();
    hkpCdBody m_bodyA;
    hkpCdBody m_bodyB;
    hkTransform m_transformA;
    hkTransform m_transformB;
};

class hkShapeKeyPairLocal1n
{
public:
    hkShapeKeyPairLocal1n();
    bool operator==(hkShapeKeyPair const & pair);
    bool operator>(hkShapeKeyPair const & pair);
    void operator=(hkShapeKeyPair const & pair);
    void writeTo(hkShapeKeyPair & pair);
    hkPadSpu<hkpShapeKey> m_keyB;
};

class hkShapeKeyPairLocalNm
{
public:
    hkShapeKeyPairLocalNm();
    bool operator==(hkShapeKeyPair const & pair);
    bool operator>(hkShapeKeyPair const & pair);
    void operator=(hkShapeKeyPair const & pair);
    void writeTo(hkShapeKeyPair & pair);
    hkPadSpu<hkpShapeKey> m_keyA;
    hkPadSpu<hkpShapeKey> m_keyB;
};

/* ---------- prototypes */

extern "C" void hkAgentNmMachine_Process(hkpAgent1nTrack * track, hkpAgent3ProcessInput const & inputIn,
    hkpShapeContainer const * containerA, hkpShapeContainer const * containerB, hkShapeKeyPair const * hits, hkpProcessCollisionOutput & output);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENT1NMACHINEPROCESS_H__

