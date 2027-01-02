/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpdynamics/hkpConstraintInstance.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpdynamics/hkpConstraintCallbackUtil.h"
#include "havok/hkpdynamics/hkpConstraintDataCloningUtil.h"
#include "havok/hkpdynamics/hkpConstraintPivotsUtil.h"
#include "havok/hkpdynamics/hkpResponseModifier.h"
#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpdynamics/hkpBallAndSocketConstraintData.h"
#include "havok/hkpdynamics/hkpBreakableConstraintData.h"
#include "havok/hkpdynamics/hkpHingeConstraintData.h"
#include "havok/hkpdynamics/hkpLimitedHingeConstraintData.h"
#include "havok/hkpdynamics/hkpMalleableConstraintData.h"
#include "havok/hkpdynamics/hkpPointToPlaneConstraintData.h"
#include "havok/hkpdynamics/hkpPrismaticConstraintData.h"
#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkpdynamics/hkpStiffSpringConstraintData.h"
#include "havok/hkpdynamics/hkpWheelConstraintData.h"
#include "havok/hkpcollide/hkpCollidable.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\hkpConstraintInstance.cpp"

/* ---------- definitions */

/* ---------- prototypes */

template<>
void hkDeallocateChunk<void>(void * data, int count, int memoryClass);

/* ---------- globals */

/* ---------- public code */

#line 35 ".\\Constraint\\hkpConstraintInstance.cpp"
hkpConstraintInstance::hkpConstraintInstance(hkpEntity * entityA, hkpEntity * entityB, hkpConstraintData * data, ConstraintPriority priority)
    : m_owner(HK_NULL),
      m_data(data),
      m_priority(priority),
      m_wantRuntime(true),
      m_destructionRemapInfo(ON_DESTRUCTION_REMAP),
      m_listeners(),
      m_name(),
      m_userData(0),
      m_internal(HK_NULL),
      m_uid(0xfffffff0)
{
    m_entities[0] = entityA;
    m_entities[1] = entityB;
    m_constraintModifiers = HK_NULL;
#line 51
    HK_ASSERT2(0xf0fe4356, entityA, "EntityA not set.");

    hkReferencedObject::lockAll();
    m_entities[0]->addReference();
    if (m_entities[1])
    {
        m_entities[1]->addReference();
    }
    m_data->addReference();
    hkReferencedObject::unlockAll();
}

hkpConstraintInstance::hkpConstraintInstance(ConstraintPriority priority)
    : m_owner(HK_NULL),
      m_constraintModifiers(HK_NULL),
      m_priority(priority),
      m_wantRuntime(true),
      m_destructionRemapInfo(ON_DESTRUCTION_REMAP),
      m_listeners(),
      m_name(),
      m_userData(0),
      m_internal(HK_NULL),
      m_uid(0xfffffff0)
{
}

void hkpConstraintInstance::setPriority(ConstraintPriority priority)
{
    m_priority = priority;
    if (m_internal)
    {
        m_internal->m_priority = priority;
    }
}

hkpSimulationIsland * hkpConstraintInstance::getSimulationIsland()
{
    if (!m_entities[0]->isFixed())
    {
        return m_entities[0]->getSimulationIsland();
    }
    return m_entities[1]->getSimulationIsland();
}

void hkpConstraintInstance::entityAddedCallback(hkpEntity * entity)
{
#line 108
    HK_ASSERT2(0x11f2a0b1, 0, "Internal Error");
}

void hkpConstraintInstance::entityDeletedCallback(hkpEntity * entity)
{
#line 113
    HK_ASSERT2(0x11f2a0b1, 0, "Internal Error: the constraint should be holding a reference to its bodies.");
}

void hkpConstraintInstance::entityRemovedCallback(hkpEntity * entity)
{
    if (m_owner)
    {
#line 122
        HK_ASSERT2(0xad4bd4d3, entity->getWorld(), "Internal error: entity passed in hkpConstraintInstance::entityRemovedCallback is already removed from the world (Constraints must be removed first).");
        hkpWorldOperationUtil::removeConstraintImmediately(entity->getWorld(), this, hkpWorldOperationUtil::FIRE_CALLBACKS);
    }
}

hkpConstraintInstance * hkpConstraintInstance::clone(hkpEntity * newEntityA, hkpEntity * newEntityB, CloningMode mode) const
{
#line 129
    HK_ASSERT2(0xad67888a, getType() == hkpConstraintInstance::TYPE_NORMAL, "Cloning only works for normal constraints, not for constraint chains, for example.");

    hkpConstraintInstance * newConstraint;
    if (mode == CLONE_INSTANCES_ONLY)
    {
        if (isConstrainedToWorld())
        {
            hkpConstraintData * newData = hkpConstraintDataCloningUtil::deepClone(getData());
            newConstraint = new hkpConstraintInstance(newEntityA, HK_NULL, newData, m_priority);
            newData->removeReference();
        }
        else
        {
            newConstraint = new hkpConstraintInstance(newEntityA, newEntityB, getDataRw(), m_priority);
        }
    }
    else if (mode == CLONE_DATAS_WITH_MOTORS)
    {
        hkpConstraintData * newData = hkpConstraintDataCloningUtil::cloneIfCanHaveMotors(getData());
        if (!newData)
        {
            newData = getDataRw();
            newData->addReference();
        }
        newConstraint = new hkpConstraintInstance(newEntityA, newEntityB, newData, m_priority);
        newData->removeReference();
    }
    else
    {
        newConstraint = new hkpConstraintInstance(newEntityA, newEntityB, getDataRw(), m_priority);
    }

    newConstraint->setName(getName());
    return newConstraint;
}

hkpConstraintInstance::~hkpConstraintInstance()
{
#line 176
    HK_ASSERT2(0x733aae9d, HK_NULL == m_owner, "hkpConstraintInstance has an owner and should not be deleted.");

    hkpConstraintCallbackUtil::fireConstraintDeleted(this);

    if (m_entities[0])
    {
        m_entities[0]->removeReference();
    }
    if (m_entities[1])
    {
        m_entities[1]->removeReference();
    }

    if (m_constraintModifiers)
    {
        hkpModifierConstraintAtom * mod = m_constraintModifiers;
        while (mod->isModifierType())
        {
            hkpModifierConstraintAtom * toDelete = mod;
            mod = static_cast<hkpModifierConstraintAtom *>(toDelete->m_child);
            hkDeallocateChunk<void>(toDelete, toDelete->m_modifierAtomSize, 44);
        }
    }

    if (m_data)
    {
        m_data->removeReference();
    }
}

void hkpConstraintInstance::addConstraintListener(hkpConstraintListener * listener)
{
    hkSmallArray<hkpConstraintListener *> & arr = m_listeners;
#line 217
    HK_ASSERT2(0xf0a5ad5d, arr.indexOf( listener ) < 0, "You tried to add an entity listener twice");

    int i = arr.indexOf(HK_NULL);
    if (i >= 0)
    {
        arr[i] = listener;
    }
    else
    {
        arr.pushBack(listener);
    }
}

void hkpConstraintInstance::removeConstraintListener(hkpConstraintListener * listener)
{
    hkSmallArray<hkpConstraintListener *> & arr = m_listeners;
    int i = arr.indexOf(listener);
#line 233
    HK_ASSERT2(0x79e1d7d7, i >= 0, "You tried to remove an entity listener, which was never added");
    arr[i] = HK_NULL;
}

void hkpConstraintInstance::transform(hkTransform const & transformation)
{
    if (!isConstrainedToWorld())
    {
        return;
    }

    hkpConstraintData * data = getDataRw();
retry:
#line 249
    HK_ASSERT2(0x0606a178, data, "Constraint data in instance not initialized.");
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_BALL_AND_SOCKET:
        {
            hkpBallAndSocketConstraintData * basData = static_cast<hkpBallAndSocketConstraintData *>(data);
            hkVector4 & pivotA = basData->m_atoms.m_pivots.m_translationA;
            hkVector4 & pivotB = basData->m_atoms.m_pivots.m_translationB;
            pivotB.setTransformedPos(transformation, pivotB);
            basData->setInBodySpace(pivotA, pivotB);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        {
            hkpBreakableConstraintData * brkData = static_cast<hkpBreakableConstraintData *>(data);
            data = brkData->getWrappedConstraintData();
            goto retry;
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        {
            hkpHingeConstraintData * hingeData = static_cast<hkpHingeConstraintData *>(data);
            hkTransform tA = hingeData->m_atoms.m_transforms.m_transformA;
            hkTransform tB = hingeData->m_atoms.m_transforms.m_transformB;
            hkVector4 & pivotA = tA.getTranslation();
            hkVector4 & pivotB = tB.getTranslation();
            hkVector4 axleA;
            reinterpret_cast<__vector4 &>(axleA) = static_cast<__vector4>(reinterpret_cast<__vector4 const &>(tA.getColumn(0)));
            hkVector4 axleB;
            reinterpret_cast<__vector4 &>(axleB) = static_cast<__vector4>(reinterpret_cast<__vector4 const &>(tB.getColumn(0)));
            pivotB.setTransformedPos(transformation, pivotB);
            axleB.setRotatedDir(transformation.getRotation(), axleB);
            hingeData->setInBodySpace(pivotA, pivotB, axleA, axleB);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITED_HINGE:
        {
            hkpLimitedHingeConstraintData * hingeData = static_cast<hkpLimitedHingeConstraintData *>(data);
            hkTransform tA = hingeData->m_atoms.m_transforms.m_transformA;
            hkTransform tB = hingeData->m_atoms.m_transforms.m_transformB;
            hkVector4 axleA;
            reinterpret_cast<__vector4 &>(axleA) = static_cast<__vector4>(reinterpret_cast<__vector4 const &>(tA.getColumn(0)));
            hkVector4 axleB;
            reinterpret_cast<__vector4 &>(axleB) = static_cast<__vector4>(reinterpret_cast<__vector4 const &>(tB.getColumn(0)));
            hkVector4 axisAPerp;
            reinterpret_cast<__vector4 &>(axisAPerp) = reinterpret_cast<__vector4 const &>(tA.getColumn(1));
            hkVector4 axisBPerp;
            reinterpret_cast<__vector4 &>(axisBPerp) = reinterpret_cast<__vector4 const &>(tB.getColumn(1));
            hkVector4 & pivotA = tA.getColumn(3);
            hkVector4 & pivotB = tB.getColumn(3);
            pivotB.setTransformedPos(transformation, pivotB);
            axleB.setRotatedDir(transformation.getRotation(), axleB);
            axisBPerp.setRotatedDir(transformation.getRotation(), axisBPerp);
            hingeData->setInBodySpace(pivotA, pivotB, axleA, axleB, axisAPerp, axisBPerp);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            hkpMalleableConstraintData * malData = static_cast<hkpMalleableConstraintData *>(data);
            data = malData->getWrappedConstraintData();
            goto retry;
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_POINT_TO_PLANE:
        {
            hkpPointToPlaneConstraintData * planeData = static_cast<hkpPointToPlaneConstraintData *>(data);
            hkVector4 pivotA;
            reinterpret_cast<__vector4 &>(pivotA) = reinterpret_cast<__vector4 const &>(planeData->m_atoms.m_transforms.m_transformA.getTranslation());
            hkVector4 pivotB;
            reinterpret_cast<__vector4 &>(pivotB) = reinterpret_cast<__vector4 const &>(planeData->m_atoms.m_transforms.m_transformB.getTranslation());
            int axis = planeData->m_atoms.m_lin.m_axisIndex;
            hkVector4 normalB;
            reinterpret_cast<__vector4 &>(normalB) = reinterpret_cast<__vector4 const &>(planeData->m_atoms.m_transforms.m_transformB.getColumn(axis));
            pivotB.setTransformedPos(transformation, pivotB);
            normalB.setRotatedDir(transformation.getRotation(), normalB);
            planeData->setInBodySpace(pivotA, pivotB, normalB);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        {
            hkpPrismaticConstraintData * prismData = static_cast<hkpPrismaticConstraintData *>(data);
            hkTransform tA = prismData->m_atoms.m_transforms.m_transformA;
            hkTransform tB = prismData->m_atoms.m_transforms.m_transformB;
            hkVector4 axleA;
            reinterpret_cast<__vector4 &>(axleA) = reinterpret_cast<__vector4 const &>(tA.getColumn(0));
            hkVector4 axisPerpA;
            reinterpret_cast<__vector4 &>(axisPerpA) = reinterpret_cast<__vector4 const &>(tA.getColumn(1));
            hkVector4 pivotA;
            reinterpret_cast<__vector4 &>(pivotA) = reinterpret_cast<__vector4 const &>(tA.getTranslation());
            hkVector4 axleB;
            reinterpret_cast<__vector4 &>(axleB) = reinterpret_cast<__vector4 const &>(tB.getColumn(0));
            hkVector4 axisPerpB;
            reinterpret_cast<__vector4 &>(axisPerpB) = reinterpret_cast<__vector4 const &>(tB.getColumn(1));
            hkVector4 pivotB;
            reinterpret_cast<__vector4 &>(pivotB) = reinterpret_cast<__vector4 const &>(tB.getTranslation());
            pivotB.setTransformedPos(transformation, pivotB);
            axleB.setRotatedDir(transformation.getRotation(), axleB);
            axisPerpB.setRotatedDir(transformation.getRotation(), axisPerpB);
            prismData->setInBodySpace(pivotA, pivotB, axleA, axleB, axisPerpA, axisPerpB);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData * rd = static_cast<hkpRagdollConstraintData *>(data);
            hkTransform tA = rd->m_atoms.m_transforms.m_transformA;
            hkTransform tB = rd->m_atoms.m_transforms.m_transformB;
            hkVector4 * baseA = &rd->m_atoms.m_transforms.m_transformA.getColumn(0);
            hkVector4 & twistAxisA = baseA[0];
            hkVector4 & planeAxisA = baseA[1];
            hkVector4 * baseB = &rd->m_atoms.m_transforms.m_transformB.getColumn(0);
            hkVector4 & twistAxisB = baseB[0];
            hkVector4 & planeAxisB = baseB[1];
            hkVector4 & pivotA = tA.getTranslation();
            hkVector4 & pivotB = tB.getTranslation();
            pivotB.setTransformedPos(transformation, pivotB);
            planeAxisB.setRotatedDir(transformation.getRotation(), planeAxisB);
            twistAxisB.setRotatedDir(transformation.getRotation(), twistAxisB);
            rd->setInBodySpace(pivotA, pivotB, planeAxisA, planeAxisB, twistAxisA, twistAxisB);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFF_SPRING:
        {
            hkpStiffSpringConstraintData * ssData = static_cast<hkpStiffSpringConstraintData *>(data);
            hkVector4 pivotA;
            reinterpret_cast<__vector4 &>(pivotA) = reinterpret_cast<__vector4 const &>(ssData->m_atoms.m_pivots.m_translationA);
            hkVector4 pivotB;
            reinterpret_cast<__vector4 &>(pivotB) = reinterpret_cast<__vector4 const &>(ssData->m_atoms.m_pivots.m_translationB);
            float length = ssData->m_atoms.m_spring.m_length;
            pivotB.setTransformedPos(transformation, pivotB);
            ssData->setInBodySpace(pivotA, pivotB, length);
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        {
            hkpWheelConstraintData * wheelData = static_cast<hkpWheelConstraintData *>(data);
            hkTransform tA = wheelData->m_atoms.m_suspensionBase.m_transformA;
            hkTransform tB = wheelData->m_atoms.m_suspensionBase.m_transformB;
            hkVector4 pivotA;
            reinterpret_cast<__vector4 &>(pivotA) = reinterpret_cast<__vector4 const &>(tA.getTranslation());
            hkVector4 pivotB;
            reinterpret_cast<__vector4 &>(pivotB) = reinterpret_cast<__vector4 const &>(tB.getTranslation());
            hkVector4 suspensionAxisB;
            reinterpret_cast<__vector4 &>(suspensionAxisB) = reinterpret_cast<__vector4 const &>(wheelData->m_atoms.m_suspensionBase.m_transformB.getColumn(0));
            hkVector4 axleA;
            reinterpret_cast<__vector4 &>(axleA) = reinterpret_cast<__vector4 const &>(wheelData->m_atoms.m_steeringBase.m_rotationA.getColumn(0));
            hkVector4 axleB;
            reinterpret_cast<__vector4 &>(axleB) = reinterpret_cast<__vector4 const &>(wheelData->m_atoms.m_steeringBase.m_rotationB.getColumn(0));
            pivotB.setTransformedPos(transformation, pivotB);
            hkVector4 steeringAxisB;
            reinterpret_cast<__vector4 &>(steeringAxisB) = reinterpret_cast<__vector4 const &>(wheelData->m_atoms.m_steeringBase.m_rotationB.getColumn(1));
            suspensionAxisB.setRotatedDir(transformation.getRotation(), suspensionAxisB);
            axleB.setRotatedDir(transformation.getRotation(), axleB);
            steeringAxisB.setRotatedDir(transformation.getRotation(), steeringAxisB);
            wheelData->setInBodySpace(pivotA, pivotB, axleA, axleB, suspensionAxisB, steeringAxisB);
            break;
        }
        default:
        {
#line 396
            HK_WARN(0x0606a378, "Transforming this constraint is not supported");
            break;
        }
    }
}

void hkpConstraintInstance::pointNullsToFixedRigidBody()
{
#line 404
    HK_ASSERT(0x225ef5d3, m_owner == HK_NULL);
    for (int i = 0; i < 2; ++i)
    {
        if (m_entities[i] == HK_NULL)
        {
            hkpEntity * other = getOtherEntity(m_entities[i]);
            if (other && other->getWorld())
            {
                m_entities[i] = other->getWorld()->getFixedRigidBody();
                m_entities[i]->addReference();
            }
        }
    }
}

hkBool hkpConstraintInstance::isConstrainedToWorld() const
{
    return (m_entities[1] == HK_NULL || (m_entities[0]->getWorld() && m_entities[1] == m_entities[0]->getWorld()->getFixedRigidBody()));
}

void hkpConstraintInstance::getPivotsInWorld(hkVector4 & pivotAinW, hkVector4 & pivotBinW) const
{
    hkVector4 pivotA;
    pivotA = hkpConstraintPivotsUtil::getPivotA(m_data);
    hkVector4 pivotB;
    pivotB = hkpConstraintPivotsUtil::getPivotB(m_data);
    hkTransform const * transforms[2];
    transforms[0] = &getEntityA()->getCollidable()->getTransform();
    transforms[1] = &getEntityB()->getCollidable()->getTransform();
    pivotAinW.setTransformedPos(*transforms[0], pivotA);
    pivotBinW.setTransformedPos(*transforms[1], pivotB);
}

void hkpConstraintInstance::setVirtualMassInverse(hkVector4 const & invMassA, hkVector4 const & invMassB)
{
#line 440
    HK_ASSERT2(0xdbc91737, getOwner(), "hkpConstraintInstance::setVirtualMassInverse can only be called after the constraint has been added to a world.");
    if (hkpModifierConstraintAtom * mod = hkpWorldConstraintUtil::findModifier(this, hkpConstraintAtom::TYPE_MODIFIER_MASS_CHANGER))
    {
        hkpMassChangerModifierConstraintAtom * massChanger = static_cast<hkpMassChangerModifierConstraintAtom *>(mod);
        massChanger->m_factorA = invMassA;
        massChanger->m_factorB = invMassB;
    }
    else
    {
        hkpMassChangerModifierConstraintAtom * massChanger = new hkpMassChangerModifierConstraintAtom();
        massChanger->m_factorA = invMassA;
        massChanger->m_factorB = invMassB;
        hkpWorldConstraintUtil::addModifier(this, *getOwner(), massChanger);
    }
}

void hkpConstraintInstance::enable()
{
#line 459
    HK_ASSERT2(0xdbc91737, getOwner(), "hkpConstraintInstance::enable can only be called after the constraint has been added to a world.");
    hkpResponseModifier::enableConstraint(this, *getOwner());
}

void hkpConstraintInstance::disable()
{
#line 465
    HK_ASSERT2(0xdbc91737, getOwner(), "hkpConstraintInstance::disable can only be called after the constraint has been added to a world.");
    hkpResponseModifier::disableConstraint(this, *getOwner());
}

void hkpConstraintInstance::setEnabled(hkBool state)
{
    if (state)
    {
        enable();
    }
    else
    {
        disable();
    }
}

hkBool hkpConstraintInstance::isEnabled()
{
    return hkpWorldConstraintUtil::findModifier(this, hkpConstraintAtom::TYPE_MODIFIER_IGNORE) == HK_NULL;
}

void hkpConstraintInstance::replaceEntity(hkpEntity * oldEntity, hkpEntity * newEntity)
{
#line 488
    HK_ASSERT2(0x0ad63291, getOwner() == HK_NULL, "This only works when the constraint is not in a world.");
    int bodyIndex = (oldEntity == m_entities[0]) ? 0 : 1;
#line 492
    HK_ASSERT2(0xad831134, m_entities[bodyIndex] == oldEntity, "Entity not found in the constraint.");
    newEntity->addReference();
    if (oldEntity)
    {
        oldEntity->removeReference();
    }
    m_entities[bodyIndex] = newEntity;
}

void hkpConstraintInstance::setFixedRigidBodyPointersToZero(hkpWorld * world)
{
#line 504
    HK_ASSERT2(0xf0342342, getOwner() == HK_NULL, "You can only call this function if the constraint is already removed from the world");
    for (int i = 0; i < 2; ++i)
    {
        if (m_entities[i] == world->getFixedRigidBody())
        {
            m_entities[i]->removeReference();
            m_entities[i] = HK_NULL;
        }
    }
}

void hkpStiffSpringConstraintData::setInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB, float restLength)
{
    m_atoms.m_pivots.m_translationA = pivotA;
    m_atoms.m_pivots.m_translationB = pivotB;
    m_atoms.m_spring.m_length = restLength;
}

/* ---------- private code */
