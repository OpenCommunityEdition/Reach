/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpResponseModifier.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#define __FILE_HAVOK__ ".\\World\\Util\\hkpWorldConstraintUtil.cpp"

/* ---------- constants */

/* ---------- definitions */

template<>
inline void hkDeallocateChunk<void>(void * data, int count, int memoryClass)
{
    hkMemoryRouter::getInstance().heap().blockFree(data, count);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpConstraintData::removeInstance(hkpConstraintInstance * instance, void * runtime, int size) const
{
}

void hkpWorldConstraintUtil::addConstraint(hkpWorld * world, hkpConstraintInstance * constraint)
{
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        constraint->m_entities[0]->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        constraint->m_entities[1]->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);

#line 35
    HK_ASSERT2(0x312cc775, HK_NULL == constraint->getOwner(), "A constraint cannot be added to the world twice.");
    for (int i = 0; i < 2; ++i)
    {
#line 39
        HK_ASSERT2(0x1158af49, constraint->m_entities[i], "Both entities must be set before adding a constraint to the world.");
        HK_ASSERT2(0x476bb28b, constraint->m_entities[i]->getSimulationIsland(), "Both entities must be added to a world before adding the constraint.");
    }

    constraint->addReference();

    hkpConstraintData::ConstraintInfo info;
    constraint->getData()->getConstraintInfo(info);

    hkConstraintInternal internalConstraint;
    internalConstraint.m_constraint = constraint;
    internalConstraint.m_entities[0] = constraint->m_entities[0];
    internalConstraint.m_entities[1] = constraint->m_entities[1];

    {
        hkpModifierConstraintAtom * modifiers = constraint->m_constraintModifiers;
        internalConstraint.m_atoms = modifiers ? static_cast<hkpConstraintAtom *>(modifiers) : info.m_atoms;
        internalConstraint.m_atomsSize = modifiers ? modifiers->m_modifierAtomSize : hkUint16(info.m_sizeOfAllAtoms);
    }
    internalConstraint.m_priority = constraint->m_priority;

    hkConstraintInternal * intern = &internalConstraint;
#line 61
    HK_ASSERT2(0x77f2af97, intern->m_entities[0]->getWorld() == intern->m_entities[1]->getWorld(), "Both constraints must be added to the same world.");

    hkpWorldOperationUtil::mergeIslandsIfNeeded(intern->m_entities[0], intern->m_entities[1]);

    intern->m_whoIsMaster = intern->m_entities[0]->isFixed();
    hkpEntity * masterEntity = intern->getMasterEntity();
    hkpSimulationIsland * island = masterEntity->getSimulationIsland();
    constraint->setOwner(island);
    island->m_numConstraints += 1;

    {
        hkpConstraintAtom::AtomType atomType = intern->getAtoms()->getType();
        intern->m_isNormalType = true;
        intern->m_callbackRequest = 0;

        if (atomType == hkpConstraintAtom::TYPE_BRIDGE)
        {
            intern->m_callbackRequest |= 0x2;
            if (constraint->getData()->isBuildJacobianCallbackRequired())
            {
                intern->m_callbackRequest |= 0x4;
            }
            intern->m_isNormalType = (constraint->getType() == hkpConstraintInstance::TYPE_NORMAL);
        }

        if (atomType == hkpConstraintAtom::TYPE_PULLEY)
        {
            intern->m_callbackRequest |= 0x2;
        }

        hkUint8 modifierFlags = 0;
        if (constraint->m_constraintModifiers)
        {
            intern->m_callbackRequest |= hkpModifierConstraintAtom::addAllModifierDataToConstraintInfo(constraint->m_constraintModifiers, info, modifierFlags);
        }

        if (atomType == hkpConstraintAtom::TYPE_CONTACT)
        {
            hkUint8 flags = constraint->m_entities[0]->m_responseModifierFlags | constraint->m_entities[1]->m_responseModifierFlags;
            flags -= flags & modifierFlags;
            info.m_sizeOfSchemas += hkpResponseModifier::getAdditionalSchemaSize(flags);
        }
    }

    intern->clearConstraintInfo();
    constraint->m_internal = intern;
    constraint->getOwner()->addConstraintInfo(constraint, info);

    int pos;
    {
        hkSmallArray<hkConstraintInternal> & masters = masterEntity->m_constraintsMaster;
        int numMasters = masters.getSize();
        for (pos = 0; pos < numMasters; ++pos)
        {
            hkConstraintInternal & constraintInternal = masters[pos];
            if (intern->m_priority < constraintInternal.m_priority)
            {
                break;
            }
            if (intern->m_priority > constraintInternal.m_priority)
            {
                continue;
            }
            if (intern->m_constraint->m_uid < constraintInternal.m_constraint->m_uid)
            {
                break;
            }
            if (intern->m_constraint->m_uid > constraintInternal.m_constraint->m_uid)
            {
                continue;
            }
            hkpEntity * slaveA = intern->getOtherEntity(masterEntity);
            hkpEntity * slaveB = constraintInternal.getOtherEntity(masterEntity);
            if (slaveA->getUid() < slaveB->getUid())
            {
                break;
            }
        }

        int rebindStart = (masters.getSize() < masters.getCapacity()) ? pos : 0;
        masters.insertAt(pos, *intern);

        for (int i = rebindStart; i < masters.getSize(); ++i)
        {
            hkConstraintInternal & cur = masters[i];
            cur.m_constraint->m_internal = &cur;
        }
    }

    intern = constraint->m_internal;
    {
        hkSmallArray<hkConstraintInternal> & masterConstraints = masterEntity->m_constraintsMaster;
        hkpConstraintData::RuntimeInfo runtimeInfo;
        intern->m_constraint->getData()->getRuntimeInfo(constraint->m_wantRuntime, runtimeInfo);
        runtimeInfo.m_sizeOfExternalRuntime = (runtimeInfo.m_sizeOfExternalRuntime + 15) & ~15;
        intern->m_runtimeSize = static_cast<hkUint16>(runtimeInfo.m_sizeOfExternalRuntime);

        if (runtimeInfo.m_sizeOfExternalRuntime != 0)
        {
            hkArray<hkUint8> & runtimeBuf = masterEntity->m_constraintRuntime;
            int currentSize = runtimeBuf.getSize();
            hkUint8 * oldPtr = runtimeBuf.begin();
            runtimeBuf.reserveExactly(currentSize + runtimeInfo.m_sizeOfExternalRuntime);
            runtimeBuf.setSizeUnchecked(currentSize + runtimeInfo.m_sizeOfExternalRuntime);
            hkUint8 * newBegin = runtimeBuf.begin();
            hkUint8 * posPtr = newBegin;
            long offset = hkGetByteOffset(oldPtr, newBegin);

            int n;
            for (n = 0; n < pos; ++n)
            {
                hkConstraintInternal & entry = masterConstraints[n];
                if (entry.m_runtime)
                {
                    entry.m_runtime = hkAddByteOffset(entry.m_runtime, offset);
                    posPtr = static_cast<hkUint8 *>(hkAddByteOffset(entry.m_runtime, entry.m_runtimeSize));
                }
            }

            {
                hkUint8 * lastPtr = runtimeBuf.end() - intern->m_runtimeSize;
                long numBytes = hkGetByteOffset(posPtr, lastPtr);
                hkString::memMove(posPtr + intern->m_runtimeSize, posPtr, numBytes);
            }
            intern->m_runtime = posPtr;

            ++n;
            offset += intern->m_runtimeSize;
            for (; n < masterConstraints.getSize(); ++n)
            {
                hkConstraintInternal & cur = masterConstraints[n];
                cur.m_runtime = cur.m_runtime ? hkAddByteOffset(cur.m_runtime, offset) : HK_NULL;
            }
        }
        else
        {
            intern->m_runtime = HK_NULL;
        }
    }

    intern->m_constraint->m_data->addInstance(constraint, intern->m_runtime, intern->m_runtimeSize);

    hkpEntity * slaveEntity = intern->getSlaveEntity();
    intern->m_slaveIndex = static_cast<hkUint16>(slaveEntity->m_constraintsSlave.getSize());
    slaveEntity->m_constraintsSlave.pushBack(constraint);
}

void hkpWorldConstraintUtil::removeConstraint(hkpConstraintInstance * constraint)
{
#line 262
    HK_ASSERT2(0x654d83cc, HK_NULL != constraint->getOwner(), "Trying to remove a constraint that has not been added to a world.");

    hkpWorld * world = constraint->m_entities[0]->getWorld();
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        constraint->m_entities[0]->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        constraint->m_entities[1]->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);

    hkConstraintInternal * intern = constraint->m_internal;
    hkpSimulationIsland * island = static_cast<hkpSimulationIsland *>(constraint->getOwner());
    island->m_splitCheckRequested = 1;
    hkMultiThreadCheck::accessCheckWithParent(
        island->m_world ? &island->m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        island->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RW);

    {
        hkpConstraintInfo info;
        intern->getConstraintInfo(info);
        constraint->getOwner()->subConstraintInfo(constraint, info);
    }
    island->m_numConstraints -= 1;
    constraint->setOwner(HK_NULL);

    {
        hkpEntity * slaveEntity = intern->getSlaveEntity();
        hkUint16 slaveIndex = intern->m_slaveIndex;
        hkArray<hkpConstraintInstance *> & slaves = slaveEntity->m_constraintsSlave;
        hkpConstraintInstance * backConstraint = slaves.back();
#line 298
        HK_ASSERT(0xf0346778, slaves[slaveIndex] == constraint);
        slaves[slaveIndex] = backConstraint;
        slaves.popBack();
        backConstraint->m_internal->m_slaveIndex = slaveIndex;
    }

    hkpEntity * masterEntity = intern->getMasterEntity();
    intern->m_constraint->getData()->removeInstance(constraint, intern->m_runtime, intern->m_runtimeSize);

    long delta = 0;
    if (intern->m_runtime)
    {
        hkConstraintInternal * cInternal = intern;
        delta = -static_cast<long>(cInternal->m_runtimeSize);
        void * dest = cInternal->m_runtime;
        void * next = hkAddByteOffset(cInternal->m_runtime, cInternal->m_runtimeSize);
        void * end = masterEntity->m_constraintRuntime.end();
        long count = hkGetByteOffset(next, end);
        hkString::memMove(dest, next, count);
        masterEntity->m_constraintRuntime.popBack(cInternal->m_runtimeSize);
        cInternal->m_runtime = HK_NULL;
    }

    {
        hkConstraintInternal * current = intern;
        constraint->m_internal = HK_NULL;
        hkConstraintInternal * lastInternal = &masterEntity->m_constraintsMaster.back();
        while (current < lastInternal)
        {
            *current = current[1];
            current->m_constraint->m_internal = current;
            current->m_runtime = current->m_runtime ? hkAddByteOffset(current->m_runtime, delta) : HK_NULL;
            ++current;
        }
    }
    masterEntity->m_constraintsMaster.popBack();
    constraint->removeReference();
}

hkpConstraintInstance * hkpWorldConstraintUtil::getConstraint(hkpEntity const * entityA, hkpEntity const * entityB)
{
    hkpWorld * world = entityA->getWorld();
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE,
        entityA->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE,
        entityB->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);

    hkpEntity const * entities[2] = { entityA, entityB };
    for (int i = 0; i < 2; ++i)
    {
        hkpEntity const * entity = entities[i];
        hkpEntity const * otherEntity = entities[1 - i];
        for (int j = 0; j < entity->m_constraintsMaster.getSize(); ++j)
        {
            if (entity->m_constraintsMaster[j].getOtherEntity(entity) == otherEntity)
            {
                return entity->m_constraintsMaster[j].m_constraint;
            }
        }
    }
    return HK_NULL;
}

void hkpWorldConstraintUtil::addModifier(hkpConstraintInstance * instance, hkpConstraintOwner & constraintOwner, hkpModifierConstraintAtom * newModifier)
{
    constraintOwner.checkAccessRw();
#line 378
    HK_ASSERT2(0x134ef55e, findModifier( instance, newModifier->getType() ) == HK_NULL, "You are trying to add a modifier to a constraint that already has a modifier of that type. Use findModifier() to check this first.");

    hkpModifierConstraintAtom ** head = &instance->m_constraintModifiers;
    hkpModifierConstraintAtom * lastModifier = findLastModifier(instance);
    hkConstraintInternal * intern = instance->m_internal;

    if (newModifier->getType() == hkpConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE && lastModifier != HK_NULL)
    {
        newModifier->m_child = lastModifier->m_child;
        newModifier->m_childSize = lastModifier->m_childSize;
        lastModifier->m_child = newModifier;
        lastModifier->m_childSize = newModifier->m_modifierAtomSize;
    }
    else if (*head != HK_NULL && (*head)->getType() == hkpConstraintAtom::TYPE_MODIFIER_IGNORE)
    {
        newModifier->m_child = (*head)->m_child;
        newModifier->m_childSize = (*head)->m_childSize;
        (*head)->m_child = newModifier;
        (*head)->m_childSize = newModifier->m_modifierAtomSize;
    }
    else
    {
        instance->m_constraintModifiers = newModifier;
        if (intern)
        {
            newModifier->m_child = const_cast<hkpConstraintAtom *>(intern->m_atoms);
            newModifier->m_childSize = intern->m_atomsSize;
            intern->m_atoms = newModifier;
            intern->m_atomsSize = newModifier->m_modifierAtomSize;
        }
        else
        {
            hkpConstraintData::ConstraintInfo info;
            instance->getData()->getConstraintInfo(info);
            newModifier->m_child = const_cast<hkpConstraintAtom *>(info.m_atoms);
            newModifier->m_childSize = static_cast<hkUint16>(info.m_sizeOfAllAtoms);
        }
    }

    if (intern)
    {
        hkpConstraintInfo info;
        info.clear();
        {
            hkUint16 additionalSchemaSize;
            int callbackRequest;
            hkUint8 responseModifierFlags = 0;
            callbackRequest = newModifier->addModifierDataToConstraintInfo(info, responseModifierFlags);
            constraintOwner.addConstraintInfo(instance, info);

            responseModifierFlags &= (instance->m_entities[0]->m_responseModifierFlags | instance->m_entities[1]->m_responseModifierFlags);
            additionalSchemaSize = hkpResponseModifier::getAdditionalSchemaSize(responseModifierFlags);
            constraintOwner.m_constraintInfo.m_sizeOfSchemas -= additionalSchemaSize;
            instance->m_internal->m_sizeOfSchemas = static_cast<hkUint16>(instance->m_internal->m_sizeOfSchemas - additionalSchemaSize);
            if (instance->m_internal)
            {
                instance->m_internal->m_callbackRequest |= callbackRequest;
            }
        }
    }
}

void hkpWorldConstraintUtil::removeAndDeleteModifier(hkpConstraintInstance * instance, hkpConstraintOwner & constraintOwner, hkpConstraintAtom::AtomType type)
{
    constraintOwner.checkAccessRw();
    hkpModifierConstraintAtom * modifier = instance->m_constraintModifiers;
    if (!modifier)
    {
        return;
    }

    hkConstraintInternal * intern = instance->m_internal;
#line 474
    HK_ASSERT(0xf0323454, modifier->isModifierType());
    do
    {
        hkpConstraintAtom::AtomType curType = modifier->getType();
        if (curType == type)
        {
            hkpConstraintAtom * child = modifier->m_child;
            if (intern)
            {
                intern->m_atoms = modifier->m_child;
                intern->m_atomsSize = modifier->m_childSize;
            }
            if (child->isModifierType())
            {
                instance->m_constraintModifiers = static_cast<hkpModifierConstraintAtom *>(child);
            }
            else
            {
                instance->m_constraintModifiers = HK_NULL;
            }
            break;
        }
        else
        {
            hkpModifierConstraintAtom * prev = modifier;
            hkpConstraintAtom * next = modifier->m_child;
            loop:
            if (!next->isModifierType())
            {
                return;
            }
            modifier = static_cast<hkpModifierConstraintAtom *>(next);
            {
                hkpConstraintAtom::AtomType nextType = modifier->getType();
                if (nextType == type)
                {
                    prev->m_child = modifier->m_child;
                    prev->m_childSize = modifier->m_childSize;
                    break;
                }
                else
                {
                    prev = modifier;
                    next = modifier->m_child;
                    goto loop;
                }
            }
            break;
        }
    } while (0);

    if (intern)
    {
        hkpConstraintInfo info;
        info.clear();
        {
            hkUint16 additionalSchemaSize;
            hkUint8 responseModifierFlags = 0;
            modifier->addModifierDataToConstraintInfo(info, responseModifierFlags);

            responseModifierFlags &= (instance->m_entities[0]->m_responseModifierFlags | instance->m_entities[1]->m_responseModifierFlags);
            additionalSchemaSize = hkpResponseModifier::getAdditionalSchemaSize(responseModifierFlags);
            constraintOwner.m_constraintInfo.m_sizeOfSchemas += additionalSchemaSize;
            instance->m_internal->m_sizeOfSchemas = static_cast<hkUint16>(instance->m_internal->m_sizeOfSchemas + additionalSchemaSize);
        }
        constraintOwner.subConstraintInfo(intern->m_constraint, info);
    }

    hkDeallocateChunk<void>(modifier, modifier->m_modifierAtomSize, 44);
}

hkpModifierConstraintAtom * hkpWorldConstraintUtil::findModifier(hkpConstraintInstance * instance, hkpConstraintAtom::AtomType type)
{
    hkpWorld * world = instance->m_entities[0]->getWorld();
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        instance->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);

    hkpModifierConstraintAtom * firstModifier = instance->m_constraintModifiers;
    if (!firstModifier)
    {
        return HK_NULL;
    }

    for (;;)
    {
        hkpConstraintAtom::AtomType curType = firstModifier->getType();
        if (curType == type)
        {
            return firstModifier;
        }
        if (!firstModifier->m_child->isModifierType())
        {
            return HK_NULL;
        }
        firstModifier = static_cast<hkpModifierConstraintAtom *>(firstModifier->m_child);
    }
}

hkpModifierConstraintAtom * hkpWorldConstraintUtil::findLastModifier(hkpConstraintInstance * instance)
{
    hkpWorld * world = instance->getEntityA()->getWorld();
    hkMultiThreadCheck::accessCheckWithParent(
        world ? &world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO,
        instance->getSimulationIsland()->getMultiThreadCheck(),
        hkMultiThreadCheck::HK_ACCESS_RO);

    hkpModifierConstraintAtom * firstModifier = instance->m_constraintModifiers;
    if (!firstModifier)
    {
        return HK_NULL;
    }

    for (;;)
    {
        hkpConstraintAtom * child = firstModifier->m_child;
        if (!child->isModifierType())
        {
            return firstModifier;
        }
        firstModifier = static_cast<hkpModifierConstraintAtom *>(child);
    }
}

void hkpWorldConstraintUtil::updateFatherOfMovedAtom(hkpConstraintInstance * instance, hkpConstraintAtom const * oldAtom, hkpConstraintAtom const * updatedAtom, int updatedSizeOfAtom)
{
#line 615
    HK_ASSERT2(0xaf83fe64, updatedAtom, "Updated atom is invalid.");

    hkConstraintInternal * cInternal = instance->m_internal;
    if (!instance->m_constraintModifiers)
    {
        if (cInternal)
        {
#line 625
            HK_ASSERT(0xf0e3ed45, oldAtom == cInternal->m_atoms);
            cInternal->m_atoms = const_cast<hkpConstraintAtom *>(updatedAtom);
            cInternal->m_atomsSize = static_cast<hkUint16>(updatedSizeOfAtom);
        }
        return;
    }

    if (instance->m_constraintModifiers == oldAtom)
    {
        instance->m_constraintModifiers = const_cast<hkpModifierConstraintAtom *>(static_cast<hkpModifierConstraintAtom const *>(updatedAtom));
        if (cInternal)
        {
            cInternal->m_atoms = const_cast<hkpConstraintAtom *>(updatedAtom);
            cInternal->m_atomsSize = static_cast<hkUint16>(updatedSizeOfAtom);
        }
        return;
    }

    hkpModifierConstraintAtom * father = instance->m_constraintModifiers;
    hkpModifierConstraintAtom * modifier = instance->m_constraintModifiers;
    for (;;)
    {
        father = modifier;
        hkpConstraintAtom * childAtom = father->m_child;
        if (childAtom == oldAtom)
        {
            father->m_child = const_cast<hkpConstraintAtom *>(updatedAtom);
            father->m_childSize = static_cast<hkUint16>(updatedSizeOfAtom);
            return;
        }
#line 680
        HK_ASSERT2(0xf0323454, childAtom->isModifierType(), "Internal inconsistencies with constraint modifiers");
        modifier = static_cast<hkpModifierConstraintAtom *>(childAtom);
    }
}
