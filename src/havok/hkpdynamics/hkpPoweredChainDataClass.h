#pragma once
#ifndef __HKPPOWEREDCHAINDATACLASS_H__
#define __HKPPOWEREDCHAINDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPoweredChainData.h"
#include "havok/hkbase/hkClass.h"

struct hkpPoweredChainDataDefaults
{
    int offsets[9];
    float cfmLinAdd;
    float cfmLinMul;
    float cfmAngAdd;
    float cfmAngMul;
};

extern hkClass const hkpConstraintMotorClass;
extern hkClass const hkpBridgeAtomsClass;
extern hkClass const hkpPoweredChainDataConstraintInfoClass;
extern hkTypeInfo const hkpPoweredChainDataConstraintInfoTypeInfo;
extern hkClass const hkpPoweredChainDataClass;
extern hkTypeInfo const hkpPoweredChainDataTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPOWEREDCHAINDATACLASS_H__

