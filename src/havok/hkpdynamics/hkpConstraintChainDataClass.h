#pragma once
#ifndef __HKPCONSTRAINTCHAINDATACLASS_H__
#define __HKPCONSTRAINTCHAINDATACLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpConstraintData.h"

class hkpConstraintChainData : public hkpConstraintData
{
public:
    hkpConstraintChainData();
    explicit hkpConstraintChainData(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConstraintChainData();
    virtual int getNumConstraintInfos() = 0;
};

extern hkClass const hkpConstraintChainDataClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCHAINDATACLASS_H__

