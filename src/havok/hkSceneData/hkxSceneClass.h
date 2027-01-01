#pragma once
#ifndef __HKXSCENECLASS_H__
#define __HKXSCENECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkSceneData/hkxScene.h"

struct hkxSceneDefaults
{
    int offsets[13];
    float appliedTransform[3][4];
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkxNodeClass;
extern hkClass const hkxNodeSelectionSetClass;
extern hkClass const hkxCameraClass;
extern hkClass const hkxLightClass;
extern hkClass const hkxMeshClass;
extern hkClass const hkxMaterialClass;
extern hkClass const hkxTextureInplaceClass;
extern hkClass const hkxTextureFileClass;
extern hkClass const hkxSkinBindingClass;
extern hkClass const hkxSceneClass;
extern hkTypeInfo const hkxSceneTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXSCENECLASS_H__

