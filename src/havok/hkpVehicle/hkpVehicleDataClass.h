#pragma once
#ifndef __HKPVEHICLEDATACLASS_H__
#define __HKPVEHICLEDATACLASS_H__

/* ---------- headers */

struct hkpVehicleDataDefaults
{
    int offsets[19];
    float maxFrictionSolverMassRatio;
};

#include "havok/hkpVehicle/hkpVehicleData.h"

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpVehicleFrictionDescriptionClass;
extern hkClass const hkpVehicleDataWheelComponentParamsClass;
extern hkClass const hkpVehicleDataClass;
extern hkTypeInfo const hkpVehicleDataWheelComponentParamsTypeInfo;
extern hkTypeInfo const hkpVehicleDataTypeInfo;

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPVEHICLEDATACLASS_H__

