#pragma once
#ifndef __HKPCONSTRAINTATOM_H__
#define __HKPCONSTRAINTATOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"

struct hkpConstraintAtom
{
    unsigned short m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    explicit hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkVector4 m_translationA;
    hkVector4 m_translationB;
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    explicit hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_bodiesToNotify;
    unsigned char m_stabilizationFactor;
    float m_maxImpulse;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    explicit hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag flag);

    hkTransform m_transformA;
    hkTransform m_transformB;
};

struct hkpLinConstraintAtom : public hkpConstraintAtom
{
    explicit hkpLinConstraintAtom(hkFinishLoadedObjectFlag flag);

    unsigned char m_axisIndex;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTATOM_H__

