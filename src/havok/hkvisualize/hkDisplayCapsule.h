#pragma once
#ifndef __HKDISPLAYCAPSULE_H__
#define __HKDISPLAYCAPSULE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayCapsule : public hkDisplayGeometry
{
public:
    hkDisplayCapsule(hkVector4 const & a, hkVector4 const & b, float radius, int heightSegments, int sides);
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_a;
    hkVector4 m_b;
    float m_radius;
    int m_heightSegments;
    int m_sides;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYCAPSULE_H__

