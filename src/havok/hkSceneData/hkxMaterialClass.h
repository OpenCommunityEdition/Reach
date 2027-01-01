#pragma once
#ifndef __HKXMATERIALCLASS_H__
#define __HKXMATERIALCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxMaterial.h"
#include "havok/hkbase/hkClassEnum.h"

struct hkxMaterialTextureStageDefaults
{
    int offsets[3];
    int tcoordChannel;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxAttributeHolderClass;
extern hkClass const hkxMaterialTextureStageClass;
extern hkTypeInfo const hkxMaterialTextureStageTypeInfo;
extern hkClass const hkxMaterialClass;
extern hkTypeInfo const hkxMaterialTypeInfo;
extern hkClassEnum const * hkxMaterialTextureTypeEnum;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMATERIALCLASS_H__

