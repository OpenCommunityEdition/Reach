#pragma once
#ifndef __HKPSHAPECOLLECTIONCLASS_H__
#define __HKPSHAPECOLLECTIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkbase/hkClassEnum.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpShapeCollectionDefaults
{
    int offsets[2];
    unsigned char collectionType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpShapeCollectionCollectionTypeEnum;
extern hkClass const hkpShapeClass;
extern hkClass const hkpShapeCollectionClass;

/* ---------- public code */

#endif // __HKPSHAPECOLLECTIONCLASS_H__

