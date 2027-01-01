#pragma once
#ifndef __HKPPHYSICSCOMMANDMACHINE_H__
#define __HKPPHYSICSCOMMANDMACHINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

class hkpWorld;
class hkpConstraintInstance;

struct hkpPhysicsCommand
{
    enum TYPE
    {
        TYPE_ADD_CONSTRAINT,
        TYPE_REMOVE_CONSTRAINT
    };

    hkEnum<TYPE, hkUint8> m_type;
};

struct hkpAddConstraintCommand : hkpPhysicsCommand
{
    hkpConstraintInstance * m_constraint;
    int m_callbackRequest;
};

struct hkpRemoveConstraintCommand : hkpPhysicsCommand
{
    hkpConstraintInstance * m_constraint;
};

void hkPhysicsCommandMachineProcess(hkpWorld * world, hkpPhysicsCommand * command, int size);
void addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint, int callbackRequest);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSCOMMANDMACHINE_H__

