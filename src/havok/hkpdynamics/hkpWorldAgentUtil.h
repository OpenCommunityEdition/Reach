#pragma once
#ifndef __HKPWORLDAGENTUTIL_H__
#define __HKPWORLDAGENTUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpAgentNnEntry;
class hkpLinkedCollidable;
extern "C" hkpAgentNnEntry * hkAgentNnMachine_FindAgent(hkpLinkedCollidable * a, hkpLinkedCollidable * b);

class hkpWorldAgentUtil
{
public:
    static void warpTime(class hkpSimulationIsland * island, float oldTime, float newTime, struct hkpCollisionInput const & input);
    static hkpAgentNnEntry * addAgent(hkpLinkedCollidable * a, hkpLinkedCollidable * b, struct hkpProcessCollisionInput const & input);
    static void removeAgent(hkpAgentNnEntry * entry);
    static void removeAgentAndItsToiEvents(hkpAgentNnEntry * entry);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDAGENTUTIL_H__

