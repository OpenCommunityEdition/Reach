#pragma once
#ifndef __HKPPRIMITIVEDRAWER_H__
#define __HKPPRIMITIVEDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkDebugDisplayHandler;
class hkRotation;
class hkVector4;

class hkpPrimitiveDrawer
{
public:
    hkpPrimitiveDrawer();
    void setDisplayHandler(hkDebugDisplayHandler * handler);
    void displayArrow(hkVector4 const & start, hkVector4 const & direction, hkVector4 const & axis, int color, float length, int id, int tag);
    void drawSemiCircle(hkVector4 const & center, hkVector4 & axis, hkVector4 & direction, float start, float end, float radius, int segments, int color, int id, int tag);
    void displayOrientedPoint(hkVector4 const & position, hkRotation const & rotation, float size, int color, int id, int tag);
    void displayCone(float angle, hkVector4 const & apex, hkVector4 const & axis, hkVector4 const & perpendicular, int segments, int color, float size, int id, int tag);
    void displayPlane(hkVector4 const & center, hkVector4 const & normal, hkVector4 const & tangent, int color, float size, int id, int tag);

private:
    hkDebugDisplayHandler * m_displayHandler;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPRIMITIVEDRAWER_H__

