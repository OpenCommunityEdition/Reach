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

    hkpPhysicsCommand(TYPE type) : m_type(type) {}

    hkEnum<TYPE, hkUint8> m_type;
};

template<int COMMAND_TYPE, typename OBJECT0>
struct hkpSingleObjectPhysicsCommand : public hkpPhysicsCommand
{
    hkpSingleObjectPhysicsCommand(OBJECT0 obj0)
        : hkpPhysicsCommand(static_cast<TYPE>(COMMAND_TYPE))
        , m_object0(obj0)
    {
    }

    OBJECT0 m_object0;
};

template<int COMMAND_TYPE, typename OBJECT0, typename OBJECT1>
struct hkpDualObjectPhysicsCommand : public hkpPhysicsCommand
{
    hkpDualObjectPhysicsCommand(OBJECT0 obj0, OBJECT1 obj1)
        : hkpPhysicsCommand(static_cast<TYPE>(COMMAND_TYPE))
        , m_object0(obj0)
        , m_object1(obj1)
    {
    }

    OBJECT0 m_object0;
    OBJECT1 m_object1;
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

