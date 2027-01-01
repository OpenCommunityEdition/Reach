#pragma once
#ifndef __HKPMESHSHAPECLASS_H__
#define __HKPMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpMeshShape.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMeshShapeSubpartDefaults
{
    int offsets[15];
    int triangleOffset;
};

struct hkpMeshShapeDefaults
{
    int offsets[7];
    unsigned char weldingType;
};

extern hkClassEnum const * hkpMeshShapeMeshShapeIndexStridingTypeEnum;
extern hkClassEnum const * hkpMeshShapeMeshShapeMaterialIndexStridingTypeEnum;
extern hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum;
extern hkClass const hkpMeshShapeSubpartClass;
extern hkClass const hkpMeshShapeClass;
extern hkClass const hkpShapeCollectionClass;
extern hkTypeInfo const hkpMeshShapeSubpartTypeInfo;
extern hkTypeInfo const hkpMeshShapeTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMESHSHAPECLASS_H__

