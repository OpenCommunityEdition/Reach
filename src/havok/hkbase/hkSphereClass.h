#pragma once
#ifndef __HKSPHERECLASS_H__
#define __HKSPHERECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"



class hkSphere
{
public:

    hkSphere(hkVector4 const & center, float radius);
    hkSphere();
#ifdef HK_GEOMETRY_UTILITY_INTERNAL
    hkSphere & operator=(hkSphere const & sphere);
#endif
    hkVector4 const & getPosition() const;
    hkVector4 & getPositionAndRadius();
    hkVector4 const & getPositionAndRadius() const;
    float getRadius() const;
    void setPositionAndRadius(hkVector4 const & value);
    void setPosition(hkVector4 const & value);
    void setRadius(float radius);
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkVector4 m_pos;
};

extern hkClass const hkSphereClass;
extern hkTypeInfo const hkSphereTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSPHERECLASS_H__

