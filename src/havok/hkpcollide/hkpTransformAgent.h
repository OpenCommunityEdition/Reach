#pragma once
#ifndef __HKPTRANSFORMAGENT_H__
#define __HKPTRANSFORMAGENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;

class hkpTransformAgent
{
public:
    static void registerAgent(hkpCollisionDispatcher * dispatcher);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRANSFORMAGENT_H__

