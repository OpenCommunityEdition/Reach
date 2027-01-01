#pragma once
#ifndef __HKPSPRINGACTIONCLASS_H__
#define __HKPSPRINGACTIONCLASS_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkbase/hkAttributesClass.h"
#include "havok/hkputilities/hkpSpringAction.h"

/* ---------- definitions */

struct hkpSpringActionDefaults
{
    int offsets[8];
    float restLength;
    float strength;
    float damping;
    bool onCompression;
    bool onExtension;
};

extern hkClass const hkpSpringActionClass;
extern hkTypeInfo const hkpSpringActionTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSPRINGACTIONCLASS_H__

