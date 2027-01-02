#pragma once
#ifndef __HKDISPLAYCYLINDER_H__
#define __HKDISPLAYCYLINDER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayCylinder : public hkDisplayGeometry
{
public:
    hkDisplayCylinder(hkVector4 const & a, hkVector4 const & b, float radius, int sides, int heightSegments);
    hkVector4 const & getTop() { return m_a; }
    hkVector4 const & getBottom() { return m_b; }
    float getRadius() { return m_radius; }
    int getNumHeightSamples() { return m_heightSegments; }
    int getNumSides() { return m_sides; }
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_a;
    hkVector4 m_b;
    float m_radius;
    int m_sides;
    int m_heightSegments;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYCYLINDER_H__

