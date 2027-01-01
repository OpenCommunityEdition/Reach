#pragma once
#ifndef __HKPBVTREESTREAMAGENT_H__
#define __HKPBVTREESTREAMAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpBvTreeStreamAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
    static void registerMultiRayAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREESTREAMAGENT_H__

