#pragma once
#ifndef __HKPEXTENDEDMESHSHAPECLASS_H__
#define __HKPEXTENDEDMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpExtendedMeshShape.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkpShapeCollectionClass;
extern hkClass const hkpConvexShapeClass;
extern hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum;

struct hkpExtendedMeshShapeTrianglesSubpartDefaults
{
    int offsets[11];
    int triangleOffset;
};

struct hkpExtendedMeshShapeDefaults
{
    int offsets[13];
    hkUint8 weldingType;
    int cachedNumChildShapes;
};

extern hkClassEnum const * const hkpExtendedMeshShapeIndexStridingTypeEnum;
extern hkClassEnum const * const hkpExtendedMeshShapeMaterialIndexStridingTypeEnum;
extern hkClassEnum const * const hkpExtendedMeshShapeSubpartTypeEnum;

extern hkClass const hkpExtendedMeshShapeSubpartClass;
extern hkTypeInfo const hkpExtendedMeshShapeSubpartTypeInfo;
extern hkClass const hkpExtendedMeshShapeTrianglesSubpartClass;
extern hkTypeInfo const hkpExtendedMeshShapeTrianglesSubpartTypeInfo;
extern hkClass const hkpExtendedMeshShapeShapesSubpartClass;
extern hkTypeInfo const hkpExtendedMeshShapeShapesSubpartTypeInfo;
extern hkClass const hkpExtendedMeshShapeClass;
extern hkTypeInfo const hkpExtendedMeshShapeTypeInfo;

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPEXTENDEDMESHSHAPECLASS_H__

