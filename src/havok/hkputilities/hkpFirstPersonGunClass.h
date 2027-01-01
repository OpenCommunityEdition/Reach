#pragma once
#ifndef __HKPFIRSTPERSONGUNCLASS_H__
#define __HKPFIRSTPERSONGUNCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkAttributesClass.h"
#include "havok/hkputilities/hkpFirstPersonGun.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpFirstPersonGunDefaults
{
    int offsets[4];
    char const * name;
    unsigned char keyboardKey;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpFirstPersonGunTypeEnum;
extern hkClassEnum const * hkpFirstPersonGunKeyboardKeyEnum;
extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpFirstPersonGunClass;
extern hkTypeInfo const hkpFirstPersonGunTypeInfo;

/* ---------- public code */

#endif // __HKPFIRSTPERSONGUNCLASS_H__

