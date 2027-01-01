#pragma once
#ifndef __HKPAGENTREGISTERUTIL_H__
#define __HKPAGENTREGISTERUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpAgentRegisterUtil
{
public:
    static void _registerBvTreeAgents(hkpCollisionDispatcher * dispatcher);
    static void _registerListAgents(hkpCollisionDispatcher * dispatcher);
    static void _registerTerminalAgents(hkpCollisionDispatcher * dispatcher);
    static void registerAllAgents(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENTREGISTERUTIL_H__

