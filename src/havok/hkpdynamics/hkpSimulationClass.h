#pragma once
#ifndef __HKPSIMULATIONCLASS_H__
#define __HKPSIMULATIONCLASS_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpWorldClass;
extern hkClass const hkpSimulationClass;
extern hkTypeInfo const hkpSimulationTypeInfo;
extern hkClassEnum const * hkpSimulationFindContactsEnum;
extern hkClassEnum const * hkpSimulationResetCollisionInformationEnum;
extern hkClassEnum const * hkpSimulationLastProcessingStepEnum;

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONCLASS_H__

