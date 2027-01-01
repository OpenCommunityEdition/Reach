#pragma once
#ifndef __HKPTRIANGLESHAPECLASS_H__
#define __HKPTRIANGLESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpTriangleShape.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpTriangleShapeDefaultValues
{
    int offsets[7];
    unsigned char weldingType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum;
extern hkClass const hkpTriangleShapeClass;
extern hkTypeInfo const hkpTriangleShapeTypeInfo;

/* ---------- public code */

#endif // __HKPTRIANGLESHAPECLASS_H__

