#pragma once
#ifndef __HKPBVTREESHAPECLASS_H__
#define __HKPBVTREESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpBvTreeShapeDefaults
{
    int offsets[1];
    unsigned char bvTreeType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpBvTreeShapeBvTreeTypeEnum;
extern hkClass const hkpShapeClass;
extern hkClass const hkpBvTreeShapeClass;

/* ---------- public code */

#endif // __HKPBVTREESHAPECLASS_H__

