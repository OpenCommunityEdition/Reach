/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpConstraintChainInstanceAction.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkpdynamics/hkpBallSocketChainData.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Chain\\BallSocket\\hkpBallSocketChainData.cpp"

/* ---------- public code */

hkpBallSocketChainData::hkpBallSocketChainData()
{
    m_tau = 0.6f;
    m_damping = 1.0f;
    m_cfm = 0.1f * 1.192092896e-7f;
    m_maxErrorDistance = 0.1f;
    m_atoms.m_bridgeAtom.init(this);
}

hkpBallSocketChainData::hkpBallSocketChainData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintChainData(flag), m_atoms(flag), m_infos(flag)
{
    if (flag.m_finishing)
    {
        m_atoms.m_bridgeAtom.init(this);
    }
}

hkpBallSocketChainData::~hkpBallSocketChainData()
{
}

int hkpBallSocketChainData::getType() const
{
    return BEGIN_CONSTRAINT_CHAIN_TYPES + 1;
}

void hkpBallSocketChainData::addConstraintInfoInBodySpace(hkVector4 const & pivotInA, hkVector4 const & pivotInB)
{
    ConstraintInfo & info = m_infos.expandOne();
    info.m_pivotInA = pivotInA;
    info.m_pivotInB = pivotInB;
}

void hkpBallSocketChainData::getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const
{
    info.m_atoms = m_atoms.getAtoms();
    info.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
    info.clear();
    info.addHeader();

    int numConstraints = m_infos.getSize();
    int sizeOfSchemas = sizeof(hkpJacobianBallSocketChainSchema)
        + numConstraints * 3 * sizeof(hkp1Lin2AngJacobian)
        + numConstraints * sizeof(hkpConstraintChainMatrixTriple)
        + (numConstraints + 1) * sizeof(hkVector4)
        + (numConstraints + 1) * sizeof(hkpVelocityAccumulatorOffset);
    sizeOfSchemas = (sizeOfSchemas + 15) & ~15;
    int numSolverResults = numConstraints * 3;
    info.add(sizeOfSchemas, numSolverResults, numSolverResults);
}

void hkpBallSocketChainData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    if (wantRuntime)
    {
        int resultsPerConstraint = 3;
        info.m_numSolverResults = m_infos.getSize() * resultsPerConstraint;
        info.m_sizeOfExternalRuntime = info.m_numSolverResults * sizeof(hkpSolverResults);
    }
    else
    {
        info.m_numSolverResults = 0;
        info.m_sizeOfExternalRuntime = 0;
    }
}

void hkpBallSocketChainData::buildJacobian(hkpConstraintQueryIn const & inChain, hkpConstraintQueryOut & out)
{
    hkpSolverResults * solverResults = static_cast<hkpSolverResults *>(inChain.m_constraintRuntime.val());
    hkBeginConstraints(inChain, out, solverResults, sizeof(hkpSolverResults));
    hkpConstraintQueryIn newIn = inChain;
    newIn.m_constraintInstance = HK_NULL;
    newIn.m_constraintRuntime = HK_NULL;
    hkInplaceArray<hkpVelocityAccumulatorOffset, 32> accumulators;

    {
        hkp1Lin2AngJacobian * jac;
        hkpConstraintChainInstance * chainInstance;
        {
#line 129
            HK_ASSERT2(0xad677d6d, inChain.m_constraintInstance, "internal error");
            chainInstance = reinterpret_cast<hkpConstraintChainInstance *>(inChain.m_constraintInstance.val());
            hkpEntity * accumulatorBase = chainInstance->getEntityA();
            hkpVelocityAccumulator const * base = hkAddByteOffsetConst(inChain.m_bodyA.val(), -accumulatorBase->m_solverData);
#line 137
            HK_ASSERT2(0xad5677dd, chainInstance->m_action->getWorld() == static_cast<hkpSimulationIsland*>(reinterpret_cast<hkpConstraintChainInstance*>(inChain.m_constraintInstance.val())->getOwner())->getWorld(), "The action and the chain instance must be both added to the world before running simulation.");
            hkArray<hkpEntity *> const & entities = chainInstance->m_chainedEntities;
            int numConstraints = entities.getSize() - 1;
#line 142
            HK_ASSERT2(0xad567755, numConstraints <= m_infos.getSize(), "Not enough pivot sets are specified in the hkChainConstraintData to handle all entities referenced by the hkpConstraintChainInstance.");

            hkpEntity * rB = entities[0];
            hkpMotion * motionB = rB->getMotion();
            newIn.m_bodyB = hkAddByteOffsetConst(base, rB->m_solverData);
            accumulators.pushBackUnchecked(hkpVelocityAccumulatorOffset(base, newIn.m_bodyB));
            newIn.m_transformB = &motionB->getTransform();
#line 152
            HK_ASSERT(0xf0140201, &rB->getCollidable()->getTransform() == newIn.m_transformB);
            newIn.m_rhsFactor = newIn.m_invMicroStepDeltaTime;
            newIn.m_virtualMassFactor = 1.0f;
            hkp1Lin2AngJacobian * jacobiansStart = hkJacobianBallSocketChainSchema_getJacobians(out.m_jacobianSchemas.val());
            jac = jacobiansStart;
            for (int i = 0; i < numConstraints; ++i)
            {
                newIn.m_bodyA = newIn.m_bodyB;
                newIn.m_transformA = newIn.m_transformB;
                rB = entities[i + 1];
                motionB = rB->getMotion();
                newIn.m_bodyB = hkAddByteOffsetConst(base, rB->m_solverData);
                accumulators.pushBack(hkpVelocityAccumulatorOffset(base, newIn.m_bodyB));
                newIn.m_transformB = &motionB->getTransform();
#line 174
                HK_ASSERT(0xf0140201, &rB->getCollidable()->getTransform() == newIn.m_transformB);

                hkVector4 pivotAWorld, pivotBWorld;
                pivotAWorld._setTransformedPos(*newIn.m_transformA, m_infos[i].m_pivotInA);
                pivotBWorld._setTransformedPos(*newIn.m_transformB, m_infos[i].m_pivotInB);
                hkLoadVelocityAccumulators(newIn);
                hkStabilizedBallSocketConstraintBuildJacobian_noSchema(pivotAWorld, pivotBWorld, m_maxErrorDistance, newIn, jac);
                jac += 3;
            }

#line 190
            HK_ASSERT2(0xad674d4d, numConstraints == accumulators.getSize() - 1, "Number of chained constraints and number of velocity accumulators don't match.");
            hkBallSocketChainBuildJacobian(numConstraints, m_tau, m_damping, m_cfm, accumulators.begin(), base, jac, inChain, out);
        }
    }
    hkEndConstraints();
}

hkBool hkpBallSocketChainData::isValid() const
{
    return true;
}

int hkpBallSocketChainData::getNumConstraintInfos()
{
    return m_infos.getSize();
}
