#pragma once
#ifndef __HKDISPLAYSEMICIRCLE_H__
#define __HKDISPLAYSEMICIRCLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    hkDisplaySemiCircle();
    hkDisplaySemiCircle(hkVector4 const & center, hkVector4 const & normal, hkVector4 const & perp, float minAngle, float maxAngle, float radius, int segments);
    void setParameters(float radius, float minAngle, float maxAngle, int segments, hkVector4 const & center, hkVector4 const & normal, hkVector4 const & start);
    hkVector4 getCenter();
    hkVector4 getNormal();
    hkVector4 getPerp();
    float getRadius();
    float getThetaMin();
    float getThetaMax();
    int getNumSegments();

    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_center;
    hkVector4 m_normal;
    hkVector4 m_start;
    float m_radius;
    float m_thetaMin;
    float m_thetaMax;
    int m_numSegments;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYSEMICIRCLE_H__

