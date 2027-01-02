/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkputilities/hkpConstraintChainUtil.h"
#include "havok/hkputilities/hkpConstraintUtils.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpBallSocketChainData.h"
#include "havok/hkpdynamics/hkpPoweredChainData.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpConstraintChainUtil.cpp"

/* ---------- definitions */

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

namespace
{
    struct hkEntityInfo
    {
        int m_side;
        int m_prevEntityIndex;
        hkpConstraintInstance * m_prevConstraint;
        int m_distance;
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpConstraintChainUtil::addConstraintToBallSocketChain(
    hkpConstraintChainInstance * instance,
    hkpEntity * entityToAppend,
    hkVector4 const & pivotWs)
{
#line 46
    HK_ASSERT2(0x4c040392, instance->getNumConstraints() == instance->getData()->getNumConstraintInfos(), "Warning: Number of constraints and constraint info in a chain should be equal when calling hkpConstraintChainUtil::addConstraintToBallSocketChain().");
#line 47
    HK_ASSERT2(0xad6788d5, instance->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_BALL_SOCKET_CHAIN, "Incompatible constraint passed to hkpConstraintChainUtil::addConstraintToBallSocketChain().");

    hkpBallSocketChainData * data = static_cast<hkpBallSocketChainData *>(instance->getData());
    hkpBallSocketChainData::ConstraintInfo info;
    hkpRigidBody * body[2];
    body[0] = hkGetRigidBody(instance->m_chainedEntities.back()->getCollidable());
    body[1] = hkGetRigidBody(entityToAppend->getCollidable());
#line 55
    HK_ASSERT2(0xad67888d, body[0] && body[1], "Only rigid bodies can be processed by hkpConstraintChainUtil::addConstraintToBallSocketChain.");

    info.m_pivotInA.setTransformedInversePos(body[0]->getTransform(), pivotWs);
    info.m_pivotInB.setTransformedInversePos(body[1]->getTransform(), pivotWs);

    data->addConstraintInfoInBodySpace(info.m_pivotInA, info.m_pivotInB);
    instance->addEntity(entityToAppend);
}

void hkpConstraintChainUtil::addConstraintToPoweredChain(
    hkpConstraintChainInstance * instance,
    hkpEntity * entityToAppend,
    hkVector4 const & pivotWs,
    hkpConstraintMotor * motor0,
    hkpConstraintMotor * motor1,
    hkpConstraintMotor * motor2)
{
#line 66
    HK_ASSERT2(0x73776c0b, instance->getNumConstraints() == instance->getData()->getNumConstraintInfos(), "Warning: Number of constraints and constraint info in a chain should be equal when calling hkpConstraintChainUtil::addConstraintToBallSocketChain().");
#line 67
    HK_ASSERT2(0xad6788d5, instance->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN, "Incompatible constraint passed to hkpConstraintChainUtil::addConstraintToPoweredChain().");

    hkpPoweredChainData * data = static_cast<hkpPoweredChainData *>(instance->getData());
    hkpPoweredChainData::ConstraintInfo info;
    hkpRigidBody * body[2];
    body[0] = hkGetRigidBody(instance->m_chainedEntities.back()->getCollidable());
    body[1] = hkGetRigidBody(entityToAppend->getCollidable());
#line 75
    HK_ASSERT2(0xad67888e, body[0] && body[1], "Only rigid bodies can be processed by hkpConstraintChainUtil::addConstraintToPoweredChain.");

    info.m_pivotInA.setTransformedInversePos(body[0]->getTransform(), pivotWs);
    info.m_pivotInB.setTransformedInversePos(body[1]->getTransform(), pivotWs);
    info.m_aTc.setMulInverse(body[1]->getRotation(), body[0]->getRotation());
#line 81
    HK_ASSERT2(0xad67db88, motor0 && motor1 && motor2, "Powered chain requires non-null motors.");

    info.m_motors[0] = motor0;
    info.m_motors[1] = motor1;
    info.m_motors[2] = motor2;

    data->addConstraintInfoInBodySpace(info.m_pivotInA, info.m_pivotInB, info.m_aTc, info.m_motors[0], info.m_motors[1], info.m_motors[2]);
    instance->addEntity(entityToAppend);
}

hkResult hkpConstraintChainUtil::addConstraintToChain(
    hkpConstraintInstance * newChildInstance,
    hkpConstraintChainInstance * chainInstance,
    hkpBallSocketChainData * chainData)
{
    hkArray<hkpEntity *> & chainedEntities = chainInstance->m_chainedEntities;
    hkVector4 pivotA;
    hkVector4 pivotB;
    if (hkpConstraintUtils::getConstraintPivots(newChildInstance, pivotA, pivotB) != HK_SUCCESS)
    {
#line 101
        HK_ASSERT2(0xad677788, false, "Cannot extract pivots from the supplied constraint.");
        return HK_FAILURE;
    }

    if (chainedEntities.getSize() == 0)
    {
        chainInstance->addEntity(newChildInstance->getEntityA());
    }
#line 110
    HK_ASSERT2(0xad7877de, chainedEntities.getSize() == 1 + chainData->getNumConstraintInfos(), "Error constructing a constraint chain. Pivot count not in synch with entity count.");

    if (chainedEntities.back() == newChildInstance->getEntityA())
    {
        chainData->addConstraintInfoInBodySpace(pivotA, pivotB);
        chainInstance->addEntity(newChildInstance->getEntityB());
    }
    else if (chainedEntities.back() == newChildInstance->getEntityB())
    {
        chainData->addConstraintInfoInBodySpace(pivotB, pivotA);
        chainInstance->addEntity(newChildInstance->getEntityA());
    }
    else if (chainedEntities[0] == newChildInstance->getEntityA())
    {
        hkpBallSocketChainData::ConstraintInfo newInfo;
        newInfo.m_pivotInA = pivotB;
        newInfo.m_pivotInB = pivotA;
        chainData->m_infos.insertAt(0, newInfo);
        chainInstance->insertEntityAtFront(newChildInstance->getEntityB());
    }
    else if (chainedEntities[0] == newChildInstance->getEntityB())
    {
        hkpBallSocketChainData::ConstraintInfo newInfo;
        newInfo.m_pivotInA = pivotA;
        newInfo.m_pivotInB = pivotB;
        chainData->m_infos.insertAt(0, newInfo);
        chainInstance->insertEntityAtFront(newChildInstance->getEntityA());
    }
    else
    {
#line 144
        HK_ASSERT2(0xad675555, false, "Neither of the new child hkpConstraintInstance's entities is the last or first element of the chain. Cannot add.");
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}

hkpConstraintChainInstance * hkpConstraintChainUtil::buildPoweredChain(
    hkArray<hkpConstraintInstance *> & constraints,
    hkBool cloneMotors)
{
    hkpPoweredChainData * chainData = new hkpPoweredChainData();
    hkpConstraintChainInstance * chainInstance = new hkpConstraintChainInstance(chainData);

    hkpEntity * firstEntity = constraints[0]->getEntityA();
    if (constraints.getSize() > 1 && (firstEntity == constraints[1]->getEntityA() || firstEntity == constraints[1]->getEntityB()))
    {
        firstEntity = constraints[0]->getEntityB();
    }
    chainInstance->addEntity(firstEntity);

    for (int i = 0; i < constraints.getSize(); ++i)
    {
        hkVector4 pivotA;
        hkVector4 pivotB;
        if (hkpConstraintUtils::getConstraintPivots(constraints[i], pivotA, pivotB) == HK_FAILURE)
        {
#line 183
            HK_WARN(0xabbad88d, "Not supported types of constraints used to build a chain!");
            chainData->removeReference();
            chainInstance->removeReference();
            return HK_NULL;
        }

        if (constraints[i]->getEntityA() != chainInstance->m_chainedEntities.back())
        {
            hkAlgorithm::swap(pivotA, pivotB);
            if (constraints[i]->getEntityB() != chainInstance->m_chainedEntities.back())
            {
#line 194
                HK_WARN(0xabbad88d, "Constraints are not ordered properly ! Two consecutive constraint share no common hkpEntity.");
                chainData->removeReference();
                chainInstance->removeReference();
                return HK_NULL;
            }
        }

        {
            hkQuaternion aTb;
            aTb.setInverseMul(
                static_cast<hkpRigidBody *>(constraints[i]->getEntityA())->getRotation(),
                static_cast<hkpRigidBody *>(constraints[i]->getEntityB())->getRotation());

            hkpConstraintMotor * motors[3];
            hkpConstraintUtils::getConstraintMotors(constraints[i]->getData(), motors[0], motors[1], motors[2]);
            if (motors[0] == HK_NULL)
            {
#line 207
                HK_WARN(0xabba88d3, "No motors extracted from the original constraint.");
                chainData->removeReference();
                chainInstance->removeReference();
                return HK_NULL;
            }
            if (motors[1] == HK_NULL)
            {
                motors[1] = motors[0];
            }
            if (motors[2] == HK_NULL)
            {
                motors[2] = motors[0];
            }

            if (cloneMotors)
            {
                motors[0] = motors[0]->clone();
                motors[1] = motors[1]->clone();
                motors[2] = motors[2]->clone();
            }

            chainData->addConstraintInfoInBodySpace(pivotA, pivotB, aTb, motors[0], motors[1], motors[2]);

            if (constraints[i]->getEntityA() == chainInstance->m_chainedEntities.back())
            {
                chainData->m_infos.back().m_switchBodies = true;
                chainInstance->addEntity(constraints[i]->getEntityB());
            }
            else
            {
                chainInstance->addEntity(constraints[i]->getEntityA());
            }
        }
    }

    chainData->removeReference();
    return chainInstance;
}

hkResult hkpConstraintChainUtil::findConstraintLinkBetweenEntities(
    hkArray<hkpConstraintInstance *> const & allConstraints,
    hkpEntity * entityA,
    hkpEntity * entityB,
    hkArray<hkpEntity *> & entitiesOut,
    hkArray<hkpConstraintInstance *> & constraintsOut)
{
    if (entityA == entityB)
    {
#line 250
        HK_WARN(0xabba3bb3, "Specify two different end bodies.");
        return HK_FAILURE;
    }

    hkArray<hkpEntity *> allEntities;
    hkPointerMap<hkpEntity *, int> entityIdxMap;
    for (int i = 0; i < allConstraints.getSize(); ++i)
    {
        hkpConstraintInstance * c = allConstraints[i];
        hkPointerMap<hkpEntity *, int>::Iterator itA = entityIdxMap.findKey(c->getEntityA());
        if (!entityIdxMap.isValid(itA))
        {
            entityIdxMap.insert(c->getEntityA(), allEntities.getSize());
            allEntities.pushBack(c->getEntityA());
        }
        hkPointerMap<hkpEntity *, int>::Iterator itB = entityIdxMap.findKey(c->getEntityB());
        if (!entityIdxMap.isValid(itB))
        {
            entityIdxMap.insert(c->getEntityB(), allEntities.getSize());
            allEntities.pushBack(c->getEntityB());
        }
    }

    hkInplaceArray<hkEntityInfo, 32> infos;
    infos.setSize(allEntities.getSize());
    for (int i = 0; i < infos.getSize(); ++i)
    {
        infos[i].m_side = -1;
    }

    hkInplaceArray<int, 32> searchQueue[2];
    int qPos[2];
    qPos[0] = -1;
    qPos[1] = -1;

    {
    int startIdx = entityIdxMap.getValue(entityIdxMap.findKey(entityA));
    int endIdx = entityIdxMap.getValue(entityIdxMap.findKey(entityB));

    infos[startIdx].m_side = 0;
    infos[startIdx].m_prevEntityIndex = -1;
    infos[startIdx].m_prevConstraint = HK_NULL;
    infos[startIdx].m_distance = 0;

    infos[endIdx].m_side = 1;
    infos[endIdx].m_prevEntityIndex = -1;
    infos[endIdx].m_prevConstraint = HK_NULL;
    infos[endIdx].m_distance = 0;

    searchQueue[0].pushBack(startIdx);
    searchQueue[1].pushBack(endIdx);

    }

    hkpConstraintInstance * middleConstraint = HK_NULL;
    int joiningIndex[2];
    int depths[2];
    int side = 0;
    hkInplaceArray<hkpEntity *, 32> connectedEntities;
    hkInplaceArray<hkpConstraintInstance *, 32> adjConstraints;
    int linkFound = 0;

    for (; !linkFound; side = 1 - side)
    {
        int otherQueue = 1 - side;
        int curPos = ++qPos[side];
        if (curPos >= searchQueue[side].getSize())
        {
            return HK_FAILURE;
        }

        int curEntityIdx = searchQueue[side][curPos];
        hkpEntity * entity = allEntities[curEntityIdx];

        connectedEntities.clear();
        adjConstraints.clear();
        getAdjointEntities(allConstraints, entity, connectedEntities, adjConstraints);

        for (int i = 0; i < connectedEntities.getSize() && !linkFound; ++i)
        {
            int adjEntityIdx = entityIdxMap.getValue(entityIdxMap.findKey(connectedEntities[i]));
            int status = infos[adjEntityIdx].m_side;
            if (status == side)
            {
                continue;
            }
            if (status == otherQueue)
            {
                linkFound = 1;
                depths[side] = infos[curEntityIdx].m_distance + 1;
                depths[otherQueue] = infos[adjEntityIdx].m_distance + 1;
                joiningIndex[side] = curEntityIdx;
                joiningIndex[otherQueue] = adjEntityIdx;
                middleConstraint = adjConstraints[i];
                break;
            }
            searchQueue[side].pushBack(adjEntityIdx);
            infos[adjEntityIdx].m_side = side;
            infos[adjEntityIdx].m_prevEntityIndex = searchQueue[side][qPos[side]];
            infos[adjEntityIdx].m_prevConstraint = adjConstraints[i];
            infos[adjEntityIdx].m_distance = infos[curEntityIdx].m_distance + 1;
        }
    }

    entitiesOut.clear();
    entitiesOut.setSize(depths[0] + depths[1]);
    constraintsOut.clear();
    constraintsOut.setSize(depths[0] + depths[1] - 1 + 1);

    int idx = joiningIndex[0];
    for (int i = depths[0] - 1; i > 0; --i)
    {
        entitiesOut[i] = allEntities[idx];
        constraintsOut[i - 1] = infos[idx].m_prevConstraint;
        idx = infos[idx].m_prevEntityIndex;
    }
    entitiesOut[0] = allEntities[idx];
#line 391
    HK_ASSERT2(0xad6777dd, infos[idx].m_prevEntityIndex == -1, "error.");
    constraintsOut[depths[0] - 1] = middleConstraint;

    idx = joiningIndex[1];
    {
    int offset = depths[0];
    for (int i = 0; i < depths[1]; ++i)
    {
        entitiesOut[offset + i] = allEntities[idx];
        constraintsOut[offset + i] = infos[idx].m_prevConstraint;
        idx = infos[idx].m_prevEntityIndex;
    }
#line 406
    HK_ASSERT2(0xad6777dd, idx == -1 && constraintsOut.back() == HK_NULL, "error.");
    constraintsOut.popBack();
    }

    return HK_SUCCESS;
}

void hkpConstraintChainUtil::getAdjointEntities(
    hkArray<hkpConstraintInstance *> const & allConstraints,
    hkpEntity const * entity,
    hkArray<hkpEntity *> & entitiesOut,
    hkArray<hkpConstraintInstance *> & constraintsOut)
{
    for (int i = 0; i < allConstraints.getSize(); ++i)
    {
        hkpConstraintInstance * c = allConstraints[i];
        if (c->getEntityA() == entity || c->getEntityB() == entity)
        {
            hkpEntity * other = c->getOtherEntity(entity);
            entitiesOut.pushBack(other);
            constraintsOut.pushBack(c);
        }
    }
}

/* ---------- private code */
