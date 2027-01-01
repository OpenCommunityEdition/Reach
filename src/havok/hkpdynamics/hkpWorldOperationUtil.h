#pragma once
#ifndef __HKPWORLDOPERATIONUTIL_H__
#define __HKPWORLDOPERATIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpWorld;
class hkpConstraintInstance;

class hkpWorldOperationUtil
{
public:
    static void removeConstraintFromCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * instance);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONUTIL_H__

