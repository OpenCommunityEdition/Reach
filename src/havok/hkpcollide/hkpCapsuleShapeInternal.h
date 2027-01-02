#pragma once
#ifndef __HKPCAPSULESHAPEINTERNAL_H__
#define __HKPCAPSULESHAPEINTERNAL_H__

#ifdef HK_CAPSULE_SHAPE_INTERNAL

#include "havok/hkbase/hkBaseTypes.h"

struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpSphereUtil
{
public:
    static hkBool castRayUtil(float radius, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results);
};

#endif // HK_CAPSULE_SHAPE_INTERNAL

#endif // __HKPCAPSULESHAPEINTERNAL_H__
