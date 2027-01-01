/* ---------- headers */

#include "havok\hkpdynamics\hkpPhysicsCommandMachine.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#define __FILE_HAVOK__ ".\\World\\CommandQueue\\hkpPhysicsCommandMachine.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkPhysicsCommandMachineProcess(hkpWorld * world, hkpPhysicsCommand * command, int size)
{
    hkpPhysicsCommand * end = hkAddByteOffset(command, size);
    while (command < end)
    {
        switch (command->m_type)
        {
        case hkpPhysicsCommand::TYPE_ADD_CONSTRAINT:
        {
            hkpAddConstraintCommand * add = static_cast<hkpAddConstraintCommand *>(command);
            addConstraintToCriticalLockedIsland(world, add->m_constraint, add->m_callbackRequest);
            const int commandSize = (sizeof(hkpAddConstraintCommand) + 15) & ~15;
            command = hkAddByteOffset(command, commandSize);
            break;
        }
        case hkpPhysicsCommand::TYPE_REMOVE_CONSTRAINT:
        {
            hkpRemoveConstraintCommand * remove = static_cast<hkpRemoveConstraintCommand *>(command);
            hkpWorldOperationUtil::removeConstraintFromCriticalLockedIsland(world, remove->m_constraint);
            const int commandSize = (sizeof(hkpRemoveConstraintCommand) + 15) & ~15;
            command = hkAddByteOffset(command, commandSize);
            break;
        }
        default:
#line 45
            HK_ASSERT2(0xf02ddd12, false, "Unknown hkpPhysicsCommand type");
            return;
        }
    }
}

void addConstraintToCriticalLockedIsland(hkpWorld * world, hkpConstraintInstance * constraint, int callbackRequest)
{
    hkpWorldOperationUtil::addConstraintToCriticalLockedIsland(world, constraint);
    constraint->m_internal->m_callbackRequest |= callbackRequest;
}

/* ---------- private code */

/* ---------- reverse engineering */

// void hkPhysicsCommandMachineProcess(class hkpWorld *, struct hkpPhysicsCommand *, int);
// void addConstraintToCriticalLockedIsland(class hkpWorld *, class hkpConstraintInstance *, int);
// public: enum hkpPhysicsCommand::TYPE hkEnum<enum hkpPhysicsCommand::TYPE, unsigned char>::operator enum hkpPhysicsCommand::TYPE(void) const;

//void hkPhysicsCommandMachineProcess(class hkpWorld *, struct hkpPhysicsCommand *, int)
//{
//    mangled_ppc("?hkPhysicsCommandMachineProcess@@YAXPAVhkpWorld@@PAUhkpPhysicsCommand@@H@Z");
//};

//void addConstraintToCriticalLockedIsland(class hkpWorld *, class hkpConstraintInstance *, int)
//{
//    mangled_ppc("?addConstraintToCriticalLockedIsland@@YAXPAVhkpWorld@@PAVhkpConstraintInstance@@H@Z");
//};

//public: enum hkpPhysicsCommand::TYPE hkEnum<enum hkpPhysicsCommand::TYPE, unsigned char>::operator enum hkpPhysicsCommand::TYPE(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4TYPE@hkpPhysicsCommand@@E@@QBA?AW4TYPE@hkpPhysicsCommand@@XZ");
//};

