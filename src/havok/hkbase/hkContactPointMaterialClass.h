#pragma once
#ifndef __HKCONTACTPOINTMATERIALCLASS_H__
#define __HKCONTACTPOINTMATERIALCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkContactPointMaterialClass;
extern hkTypeInfo const hkContactPointMaterialTypeInfo;

class hkContactPointMaterial
{
public:
    enum FlagEnum
    {
        CONTACT_IS_NEW = 1,
        CONTACT_USES_SOLVER_PATH2 = 2,
        CONTACT_BREAKOFF_OBJECT_ID = 4,
        CONTACT_IS_DISABLED = 8
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    void reset();
    float getFriction() const;
    void setFriction(float friction);
    float getRestitution() const;
    void setRestitution(float restitution);
    void setUserData(unsigned long userData);
    float getMaxImpulsePerStep();

    unsigned int m_userData;
    hkUFloat8 m_friction;
    unsigned char m_restitution;
    hkUFloat8 m_maxImpulse;
    unsigned char m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline float hkContactPointMaterial::getFriction() const
{
    return m_friction;
}

inline float hkContactPointMaterial::getRestitution() const
{
    return float(m_restitution) * (1.0f / 128.0f);
}

#endif // __HKCONTACTPOINTMATERIALCLASS_H__

