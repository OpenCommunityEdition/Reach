/* ---------- headers */

#include "havok\hkputilities\hkpPrimitiveDrawer.h"

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPrimitiveDrawer::hkpPrimitiveDrawer()
    : m_displayHandler(HK_NULL)
{
}

void hkpPrimitiveDrawer::setDisplayHandler(hkDebugDisplayHandler * handler)
{
    m_displayHandler = handler;
}

void hkpPrimitiveDrawer::displayArrow(hkVector4 const & start, hkVector4 const & direction, hkVector4 const & axis, int color, float length, int id, int tag)
{
    hkVector4 tip(start);
    tip.addMul4(length, direction);
    m_displayHandler->displayLine(start, tip, color, id, tag);

    hkQuaternion rotationA(axis, 0.785398163f);
    hkQuaternion rotation(axis, -1.570796327f);
    hkVector4 headDirection(direction);
    headDirection.setRotatedDir(rotationA, headDirection);
    hkVector4 headOffset(tip);
    headOffset.addMul4(-length * 0.333f, headDirection);
    m_displayHandler->displayLine(tip, headOffset, color, id, tag);

    headDirection.setRotatedDir(rotation, headDirection);
    headOffset = tip;
    headOffset.addMul4(-length * 0.333f, headDirection);
    m_displayHandler->displayLine(tip, headOffset, color, id, tag);
}

void hkpPrimitiveDrawer::drawSemiCircle(hkVector4 const & center, hkVector4 & axis, hkVector4 & direction, float start, float end, float radius, int segments, int color, int id, int tag)
{
    float angleStep = (end - start) / segments;
    hkVector4 arcStart;
    direction.normalize3();
    axis.normalize3();

    hkRotation rot;
    rot.setAxisAngle(axis, start);
    arcStart.setMul4(radius, direction);
    arcStart.setRotatedDir(rot, arcStart);
    arcStart.add4(center);

    rot.setAxisAngle(axis, angleStep);
    for (int i = 0; i < segments; ++i)
    {
        hkVector4 endPoint;
        endPoint = arcStart;
        endPoint.sub4(center);
        endPoint.setRotatedDir(rot, endPoint);
        endPoint.add4(center);
        m_displayHandler->displayLine(arcStart, endPoint, color, id, tag);
        arcStart = endPoint;
    }
}

void hkpPrimitiveDrawer::displayOrientedPoint(hkVector4 const & position, hkRotation const & rotation, float size, int color, int id, int tag)
{
    hkVector4 start, end, x, y, z, offset;
    x = rotation.getColumn(0);
    y = rotation.getColumn(1);
    z = rotation.getColumn(2);

    offset.setMul4(size, x);
    start.setSub4(position, offset);
    offset.setMul4(-size, x);
    end.setSub4(position, offset);
    m_displayHandler->displayLine(start, end, color, id, tag);

    offset.setMul4(size, y);
    start.setSub4(position, offset);
    offset.setMul4(-size, y);
    end.setSub4(position, offset);
    m_displayHandler->displayLine(start, end, color, id, tag);

    offset.setMul4(size, z);
    start.setSub4(position, offset);
    offset.setMul4(-size, z);
    end.setSub4(position, offset);
    m_displayHandler->displayLine(start, end, color, id, tag);
}

void hkpPrimitiveDrawer::displayCone(float angle, hkVector4 const & apex, hkVector4 const & axis, hkVector4 const & perpendicular, int segments, int color, float size, int id, int tag)
{
    hkVector4 * points = hkAllocate<hkVector4>(segments, 18);
    float scale = size / angle;
    hkQuaternion q1(perpendicular, angle);
    hkQuaternion spin(axis, 6.283185307f / segments);
    hkVector4 dir;
    dir.setRotatedDir(q1, axis);

    int i;
    for (i = 0; i < segments; ++i)
    {
        points[i] = apex;
        points[i].addMul4(scale, dir);
        dir.setRotatedDir(spin, dir);
    }

    for (i = 0; i < segments; ++i)
    {
        int next = (i + 1) % segments;
        m_displayHandler->displayLine(apex, points[i], color, id, tag);
        m_displayHandler->displayLine(points[i], points[next], color, id, tag);
    }
    hkDeallocate(points);
}

void hkpPrimitiveDrawer::displayPlane(hkVector4 const & center, hkVector4 const & normal, hkVector4 const & tangent, int color, float size, int id, int tag)
{
    hkVector4 planePoints[4];
    float const factor = 0.70711f;
    hkVector4 diagonal;
    diagonal.setMul4(size * factor, tangent);
    hkQuaternion rotationB(normal, 1.570796327f);
    hkQuaternion rotationA(normal, 0.785398163f);
    diagonal.setRotatedDir(rotationA, diagonal);
    for (int i = 0; i < 4; ++i)
    {
        planePoints[i] = center;
        planePoints[i].add4(diagonal);
        diagonal.setRotatedDir(rotationB, diagonal);
    }

    m_displayHandler->displayLine(planePoints[0], planePoints[1], color, id, tag);
    m_displayHandler->displayLine(planePoints[1], planePoints[2], color, id, tag);
    m_displayHandler->displayLine(planePoints[2], planePoints[3], color, id, tag);
    m_displayHandler->displayLine(planePoints[3], planePoints[0], color, id, tag);
    m_displayHandler->displayLine(planePoints[0], planePoints[2], color, id, tag);
    m_displayHandler->displayLine(planePoints[1], planePoints[3], color, id, tag);
    diagonal.normalize3();
    displayArrow(center, normal, diagonal, color, size, id, tag);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpPrimitiveDrawer::hkpPrimitiveDrawer(void);
// public: void hkpPrimitiveDrawer::setDisplayHandler(class hkDebugDisplayHandler *);
// public: void hkpPrimitiveDrawer::displayArrow(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, float, int, int);
// public: void hkpPrimitiveDrawer::drawSemiCircle(class hkVector4const &, class hkVector4&, class hkVector4&, float, float, float, int, int, int, int);
// public: void hkpPrimitiveDrawer::displayOrientedPoint(class hkVector4const &, class hkRotation const &, float, int, int, int);
// public: void hkpPrimitiveDrawer::displayCone(float, class hkVector4const &, class hkVector4const &, class hkVector4const &, int, int, float, int, int);
// public: void hkpPrimitiveDrawer::displayPlane(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, float, int, int);
// class hkVector4* hkAllocate<class hkVector4>(int, int);
// void hkDeallocate<class hkVector4>(class hkVector4*);

//public: hkpPrimitiveDrawer::hkpPrimitiveDrawer(void)
//{
//    mangled_ppc("??0hkpPrimitiveDrawer@@QAA@XZ");
//};

//public: void hkpPrimitiveDrawer::setDisplayHandler(class hkDebugDisplayHandler *)
//{
//    mangled_ppc("?setDisplayHandler@hkpPrimitiveDrawer@@QAAXPAVhkDebugDisplayHandler@@@Z");
//};

//public: void hkpPrimitiveDrawer::displayArrow(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, float, int, int)
//{
//    mangled_ppc("?displayArrow@hkpPrimitiveDrawer@@QAAXABVhkVector4@@00HMHH@Z");
//};

//public: void hkpPrimitiveDrawer::drawSemiCircle(class hkVector4const &, class hkVector4&, class hkVector4&, float, float, float, int, int, int, int)
//{
//    mangled_ppc("?drawSemiCircle@hkpPrimitiveDrawer@@QAAXABVhkVector4@@AAV2@1MMMHHHH@Z");
//};

//public: void hkpPrimitiveDrawer::displayOrientedPoint(class hkVector4const &, class hkRotation const &, float, int, int, int)
//{
//    mangled_ppc("?displayOrientedPoint@hkpPrimitiveDrawer@@QAAXABVhkVector4@@ABVhkRotation@@MHHH@Z");
//};

//public: void hkpPrimitiveDrawer::displayCone(float, class hkVector4const &, class hkVector4const &, class hkVector4const &, int, int, float, int, int)
//{
//    mangled_ppc("?displayCone@hkpPrimitiveDrawer@@QAAXMABVhkVector4@@00HHMHH@Z");
//};

//public: void hkpPrimitiveDrawer::displayPlane(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, float, int, int)
//{
//    mangled_ppc("?displayPlane@hkpPrimitiveDrawer@@QAAXABVhkVector4@@00HMHH@Z");
//};

//class hkVector4* hkAllocate<class hkVector4>(int, int)
//{
//    mangled_ppc("??$hkAllocate@VhkVector4@@@@YAPAVhkVector4@@HH@Z");
//};

//void hkDeallocate<class hkVector4>(class hkVector4*)
//{
//    mangled_ppc("??$hkDeallocate@VhkVector4@@@@YAXPAVhkVector4@@@Z");
//};

