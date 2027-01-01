#pragma once
#ifndef __HKPBVAGENT_H__
#define __HKPBVAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpBvAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVAGENT_H__

