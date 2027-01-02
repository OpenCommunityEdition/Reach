#pragma once
#ifndef __HKDISPLAYCONE_H__
#define __HKDISPLAYCONE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayCone : public hkDisplayGeometry
{
public:
    hkDisplayCone();
    hkDisplayCone(float angle, float height, int segments, hkVector4 const & axis, hkVector4 const & position);
    void setParameters(float angle, float height, int segments, hkVector4 const & axis, hkVector4 const & position);
    hkVector4 getPosition();
    hkVector4 getAxis();
    float getAngle();
    float getHeight();
    int getNumSegments();
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_position;
    hkVector4 m_axis;
    int m_numSegments;
    float m_angle;
    float m_height;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYCONE_H__

