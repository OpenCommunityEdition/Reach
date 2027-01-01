#pragma once
#ifndef __HKPCOMPRESSEDMESHSHAPECLASS_H__
#define __HKPCOMPRESSEDMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCompressedMeshShape.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

extern hkClass const hkpShapeCollectionClass;
extern hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum;
extern hkClass const hkAabbClass;
extern hkClass const hkpNamedMeshMaterialClass;

struct hkpCompressedMeshShapeDefaults
{
    int offsets[21];
    hkUint8 weldingType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * const hkpCompressedMeshShapeMaterialTypeEnum;

extern hkClass const hkpCompressedMeshShapeChunkClass;
extern hkTypeInfo const hkpCompressedMeshShapeChunkTypeInfo;
extern hkClass const hkpCompressedMeshShapeBigTriangleClass;
extern hkTypeInfo const hkpCompressedMeshShapeBigTriangleTypeInfo;
extern hkClass const hkpCompressedMeshShapeConvexPieceClass;
extern hkTypeInfo const hkpCompressedMeshShapeConvexPieceTypeInfo;
extern hkClass const hkpCompressedMeshShapeClass;
extern hkTypeInfo const hkpCompressedMeshShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCOMPRESSEDMESHSHAPECLASS_H__

