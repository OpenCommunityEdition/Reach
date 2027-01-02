#pragma once
#ifndef __HKPBOXBOXMANIFOLD_H__
#define __HKPBOXBOXMANIFOLD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkError.h"

class hkpCdBody;

class hkpFeatureContactPoint
{
public:
    hkpFeatureContactPoint() : m_contactPointId(0) {}

    unsigned char m_featureA;
    unsigned char m_featureB;
    unsigned short m_contactPointId;
};

class hkpBoxBoxManifold
{
public:
    enum { MAX_POINTS = 8 };

    static void * operator new(unsigned int n, void * p)
    {
        if (n != sizeof(hkpBoxBoxManifold) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpBoxBoxManifold)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/BoxBox/hkpBoxBoxManifold.h", 26))
        {
            __debugbreak();
        }
        return p;
    }

    hkpBoxBoxManifold();
    int addPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpFeatureContactPoint & point);
    void removePoint(int index);
    hkBool findInManifold(hkpFeatureContactPoint const & point);

    hkpFeatureContactPoint m_contactPoints[MAX_POINTS];
    unsigned char m_numFaceVertexPoints;
    unsigned char m_numPoints;
    hkBool m_isComplete;
    hkBool m_normalInitialized;
    unsigned int m_packedNormal;
    hkVector4 m_normal;

    int getNumPoints();
    hkpFeatureContactPoint & operator[](int index);
    hkBool isComplete();
    void setComplete(hkBool complete);
    hkBool hasNoPointsLeft();
};

inline int hkpBoxBoxManifold::getNumPoints()
{
    return m_numPoints;
}

inline hkBool hkpBoxBoxManifold::isComplete()
{
    return m_isComplete;
}

inline void hkpBoxBoxManifold::setComplete(hkBool complete)
{
    m_isComplete = complete;
}

inline hkBool hkpBoxBoxManifold::hasNoPointsLeft()
{
    return (m_numPoints >= MAX_POINTS);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBOXBOXMANIFOLD_H__

