#pragma once
#ifndef __HKPMOTIONCLASS_H__
#define __HKPMOTIONCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkpdynamics/hkpMotion.h"

/* ---------- constants */

/* ---------- definitions */

class hkCustomAttributes
{
public:
    struct Attribute
    {
        char const * name;
        void const * object;
        hkClass const * klass;
    };

    Attribute const * attributes;
    int numAttributes;
};

struct hkDataObjectTypeAttribute
{
    char const * typeName;
};

extern hkClass const hkDataObjectTypeAttributeClass;
extern hkClass const hkMotionStateClass;
extern hkClass const hkpMaxSizeMotionClass;
extern hkClass const hkReferencedObjectClass;
extern hkClassEnum const * const hkpMotionMotionTypeEnum;
extern hkClass const hkpMotionClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOTIONCLASS_H__

