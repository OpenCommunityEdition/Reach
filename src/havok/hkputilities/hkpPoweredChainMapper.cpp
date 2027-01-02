#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok/hkputilities/hkpPoweredChainMapper.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpConstraintMotor.h"
#include "havok/hkpdynamics/hkpPoweredChainData.h"
#include "havok/hkputilities/hkpConstraintChainUtil.h"
#include "havok/hkputilities/hkpConstraintUtils.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Chain\\hkpPoweredChainMapper.cpp"

/* ---------- definitions */

namespace
{
    struct hkMapperTargetInfo
    {
        hkpPoweredChainMapper::Target m_target;
        int m_linkIndex;
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPoweredChainMapper * hkpPoweredChainMapper::buildChainMapper(
    Config config,
    hkArray<hkpConstraintInstance *> const & allConstraints,
    hkArray<ChainEndpoints> const & pairs,
    hkArray<hkpConstraintInstance *> * unusedConstraints)
{
    hkpPoweredChainMapper * mapper = new hkpPoweredChainMapper();
    hkArray<hkMapperTargetInfo> targetInfos;
    hkArray<int> numTargetsPerLink;
    numTargetsPerLink.setSize(allConstraints.getSize());
    hkString::memSet(numTargetsPerLink.begin(), 0, numTargetsPerLink.getSize() * sizeof(int));

    hkPointerMap<hkpConstraintInstance *, int> constraintToLink;
    for (int i = 0; i < allConstraints.getSize(); i++)
    {
        constraintToLink.insert(allConstraints[i], i);
    }

    mapper->m_links.setSize(allConstraints.getSize());
    hkString::memSet(mapper->m_links.begin(), 0, mapper->m_links.getSize() * sizeof(LinkInfo));

    for (int pairIdx = 0; pairIdx < pairs.getSize(); pairIdx++)
    {
        hkArray<hkpEntity *> entitiesOut;
        hkArray<hkpConstraintInstance *> constraintsOut;
        if (hkpConstraintChainUtil::findConstraintLinkBetweenEntities(
                allConstraints,
                pairs[pairIdx].m_start,
                pairs[pairIdx].m_end,
                entitiesOut,
                constraintsOut) == HK_FAILURE)
        {
#line 68
            HK_WARN(0xabbaaa88, "Cannot find a chain of constraints linking one of the entity pairs.");
            mapper->removeReference();
            return HK_NULL;
        }

        hkpConstraintChainInstance * curChain = hkpConstraintChainUtil::buildPoweredChain(constraintsOut, config.m_cloneMotors);
        if (curChain == HK_NULL)
        {
#line 78
            HK_WARN(0xabbaddaa, "Failed to build a chain.");
            mapper->removeReference();
            return HK_NULL;
        }

        mapper->m_chains.pushBack(curChain);

        for (int cIdx = 0; cIdx < constraintsOut.getSize(); cIdx++)
        {
            hkPointerMap<hkpConstraintInstance *, int>::Iterator it = constraintToLink.findKey(constraintsOut[cIdx]);
            if (!constraintToLink.isValid(it))
            {
#line 93
                HK_WARN(0xabba99dd, "Internal error.");
                curChain->removeReference();
                mapper->removeReference();
                return HK_NULL;
            }

            int linkIndex = constraintToLink.getValue(it);
            LinkInfo & info = mapper->m_links[linkIndex];
            hkMapperTargetInfo & newTargetInfo = targetInfos.expandOne();
            Target * target = &newTargetInfo.m_target;
            newTargetInfo.m_linkIndex = linkIndex;
            numTargetsPerLink[linkIndex]++;

            if (curChain->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN)
            {
#line 108
                HK_WARN(0xabba9d6d, "Internal error; invalid chain type.");
                curChain->removeReference();
                mapper->removeReference();
                return HK_NULL;
            }

            target->m_chain = static_cast<hkpPoweredChainData *>(curChain->getData());
            target->m_infoIndex = cIdx;

            if (config.m_createLimitConstraints && info.m_limitConstraint == HK_NULL)
            {
                info.m_limitConstraint = hkpConstraintUtils::convertToLimits(constraintsOut[cIdx]);
            }
        }
    }

    {
        int numAllLinksTillThisLink = 0;
        for (int lnk = 0; lnk < mapper->m_links.getSize(); lnk++)
        {
            mapper->m_links[lnk].m_firstTargetIdx = numAllLinksTillThisLink;
            numAllLinksTillThisLink += numTargetsPerLink[lnk];
            mapper->m_links[lnk].m_numTargets = 0;
        }

        mapper->m_targets.setSize(numAllLinksTillThisLink);
#line 137
        HK_ASSERT2(0xad789d65, numAllLinksTillThisLink == targetInfos.getSize(), "Internal error.");
    }

    for (int ti = 0; ti < targetInfos.getSize(); ti++)
    {
        hkMapperTargetInfo & targetInfo = targetInfos[ti];
        LinkInfo & linkInfo = mapper->m_links[targetInfo.m_linkIndex];
        int targetIndex = linkInfo.m_firstTargetIdx + linkInfo.m_numTargets;
        mapper->m_targets[targetIndex] = targetInfo.m_target;
        linkInfo.m_numTargets++;
    }

    for (int lnk = 0; lnk < mapper->m_links.getSize() - 1; lnk++)
    {
#line 155
        HK_ASSERT2(0xad77d854, mapper->m_links[lnk].m_firstTargetIdx + mapper->m_links[lnk].m_numTargets == mapper->m_links[lnk+1].m_firstTargetIdx, "Internal error.");
    }

    if (unusedConstraints != HK_NULL)
    {
        for (int lnk = 0; lnk < mapper->m_links.getSize(); lnk++)
        {
            if (mapper->m_links[lnk].m_numTargets == 0)
            {
                unusedConstraints->pushBack(allConstraints[lnk]);
            }
        }
    }

    return mapper;
}

hkpPoweredChainMapper::~hkpPoweredChainMapper()
{
    for (int i = 0; i < m_links.getSize(); i++)
    {
        if (m_links[i].m_limitConstraint != HK_NULL)
        {
            m_links[i].m_limitConstraint->removeReference();
        }
    }
    for (int i = 0; i < m_chains.getSize(); i++)
    {
        m_chains[i]->removeReference();
    }
}

void hkpPoweredChainMapper::setForceLimits(int linkIndex, int coordinateIndex, float minForce, float maxForce)
{
    hkArray<hkpConstraintMotor *> motors;
    getMotors(linkIndex, coordinateIndex, motors);
    if (motors.getSize() != 0)
    {
        minForce /= motors.getSize();
        maxForce /= motors.getSize();
        for (int i = 0; i < motors.getSize(); i++)
        {
            hkpConstraintMotor::MotorType type = motors[i]->getType();
#line 212
            HK_ASSERT2(0xad67d9a1, type == hkpConstraintMotor::TYPE_POSITION || type == hkpConstraintMotor::TYPE_VELOCITY || type == hkpConstraintMotor::TYPE_SPRING_DAMPER, "Unsupported motor type. If your custom motor derives from the hkpLimitedForceConstraintMotor class, you can safely ignore this assert.");
            hkpLimitedForceConstraintMotor * motor = static_cast<hkpLimitedForceConstraintMotor *>(motors[i]);
            motor->m_minForce = minForce;
            motor->m_maxForce = maxForce;
        }
    }
}

void hkpPoweredChainMapper::getMotors(int linkIndex, int coordinateIndex, hkArray<hkpConstraintMotor *> & motorsOut)
{
    LinkInfo & link = m_links[linkIndex];
    for (int i = 0; i < link.m_numTargets; i++)
    {
        Target & target = m_targets[link.m_firstTargetIdx + i];
#line 230
        HK_ASSERT2(0x79c0f6a2, target.m_chain->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN, "Illegal chain type in the mapper. Attempting to extract motors from a non-powered chain.");
        hkpPoweredChainData * poweredChainData = static_cast<hkpPoweredChainData *>(target.m_chain);
        hkpConstraintMotor * motor = poweredChainData->m_infos[target.m_infoIndex].m_motors[coordinateIndex];
        if (motor != HK_NULL)
        {
            motorsOut.pushBack(motor);
        }
        else
        {
#line 240
            HK_WARN(0xad67885d, "Attempting to extract motors from a powered chain's link/coordinate that has no motor assigned.");
        }
    }
}

void hkpPoweredChainMapper::setMotors(int linkIndex, int coordinateIndex, hkpConstraintMotor * newMotor)
{
    LinkInfo & link = m_links[linkIndex];
    for (int i = 0; i < link.m_numTargets; i++)
    {
        Target & target = m_targets[link.m_firstTargetIdx + i];
#line 254
        HK_ASSERT2(0x4e035480, target.m_chain->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN, "Illegal chain type in the mapper. Attempting to extract motors from a non-powered chain.");
        hkpPoweredChainData * poweredChainData = static_cast<hkpPoweredChainData *>(target.m_chain);
        hkpConstraintMotor * motor = poweredChainData->m_infos[target.m_infoIndex].m_motors[coordinateIndex];
        if (motor != HK_NULL)
        {
            motor->removeReference();
        }
        poweredChainData->m_infos[target.m_infoIndex].m_motors[coordinateIndex] = newMotor;
        if (newMotor != HK_NULL)
        {
            newMotor->addReference();
        }
    }
}

void hkpPoweredChainMapper::setTargetOrientation(int linkIndex, hkQuaternion const & newTarget)
{
    LinkInfo & link = m_links[linkIndex];
    for (int i = 0; i < link.m_numTargets; i++)
    {
        Target & target = m_targets[link.m_firstTargetIdx + i];
#line 279
        HK_ASSERT2(0x7ccc1cad, target.m_chain->getType() == hkpConstraintData::CONSTRAINT_TYPE_POWERED_CHAIN, "Illegal chain type in the mapper. Attempting to extract motors from a non-powered chain.");
        hkpPoweredChainData * poweredChainData = static_cast<hkpPoweredChainData *>(target.m_chain);
        poweredChainData->m_infos[target.m_infoIndex].m_aTc = newTarget;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */
