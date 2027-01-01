#pragma once
#ifndef __HKPSIMPLECONTACTCONSTRAINTDATA_H__
#define __HKPSIMPLECONTACTCONSTRAINTDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintAtom.h"
#include "havok/hkpconstraintsolver/hkpSimpleContactConstraintInfo.h"

struct hkpSimpleContactConstraintAtom : public hkpConstraintAtom
{
    unsigned short m_sizeOfAllAtoms;
    unsigned short m_numContactPoints;
    unsigned short m_numReservedContactPoints;
    unsigned char m_numUserDatasForBodyA;
    unsigned char m_numUserDatasForBodyB;
    unsigned char m_contactPointPropertiesStriding;
    unsigned short m_maxNumContactPoints;
    __declspec(align(16)) hkpSimpleContactConstraintDataInfo m_info;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECONTACTCONSTRAINTDATA_H__

