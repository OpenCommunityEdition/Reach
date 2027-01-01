/* ---------- headers */

#include "havok/hkpdynamics/hkpMalleableConstraintData.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern "C" void hkSolverBuildJacobianFromAtoms(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);

/* ---------- globals */

/* ---------- public code */

hkpMalleableConstraintData::hkpMalleableConstraintData(hkpConstraintData * constraintData)
    : m_constraintData(constraintData),
      m_strength(0.01f)
{
    m_constraintData->addReference();
    m_atoms.m_bridgeAtom.init(this);
}

hkpMalleableConstraintData::hkpMalleableConstraintData(hkFinishLoadedObjectFlag flag)
    : hkpConstraintData(flag),
      m_atoms(flag)
{
    if (flag.m_finishing)
    {
        m_atoms.m_bridgeAtom.init(this);
    }
}

hkpMalleableConstraintData::~hkpMalleableConstraintData()
{
    m_constraintData->removeReference();
}

void hkpMalleableConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const
{
    m_constraintData->getConstraintInfo(info);
    info.m_atoms = m_atoms.getAtoms();
    info.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
}

void hkpMalleableConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, info);
}

void hkpMalleableConstraintData::buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    hkpConstraintQueryIn inCopy = in;
    inCopy.m_virtualMassFactor = inCopy.m_virtualMassFactor * m_strength;
    ConstraintInfo info;
    m_constraintData->getConstraintInfo(info);
    hkSolverBuildJacobianFromAtoms(info.m_atoms, info.m_sizeOfAllAtoms, inCopy, out);
}

void hkpMalleableConstraintData::setStrength(float strength)
{
    m_strength = strength;
}

float hkpMalleableConstraintData::getStrength() const
{
    return m_strength;
}

hkBool hkpMalleableConstraintData::isValid() const
{
    return m_constraintData->isValid();
}

int hkpMalleableConstraintData::getType() const
{
    return CONSTRAINT_TYPE_MALLEABLE;
}

hkpConstraintData * hkpMalleableConstraintData::getWrappedConstraintData()
{
    return m_constraintData;
}

hkpConstraintData const * hkpMalleableConstraintData::getWrappedConstraintData() const
{
    return m_constraintData;
}
