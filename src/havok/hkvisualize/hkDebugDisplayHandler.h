#pragma once

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkResult.h"

class hkVector4;
class hkTransform;
class hkQsTransform;
class hkDisplayGeometry;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}
    virtual hkResult addGeometry(hkArray<hkDisplayGeometry *> const & geometries, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId) = 0;
    virtual hkResult addGeometryInstance(unsigned long originalId, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId) = 0;
    virtual hkResult setGeometryColor(int color, unsigned long id, int tag) = 0;
    virtual hkResult updateGeometry(hkTransform const & transform, unsigned long id, int tag) = 0;
    virtual hkResult removeGeometry(unsigned long id, int tag, unsigned long shapeId) = 0;
    virtual hkResult updateCamera(hkVector4 const & from, hkVector4 const & to, hkVector4 const & up, float nearPlane, float farPlane, float fov, char const * name) = 0;
    virtual hkResult updateBehavior(hkArray<int> & wordIndices, hkArray<int> & wordValues, hkArray<int> & quadIndices, hkArray<hkVector4> & quadValues, hkArray<char *> & names, hkArray<int> & activeNodes, hkArray<int> & activeTransitions, hkArray<hkQsTransform> & transforms) = 0;
    virtual hkResult displayPoint(hkVector4 const & position, int color, int id, int tag) = 0;
    virtual hkResult displayLine(hkVector4 const & start, hkVector4 const & end, int color, int id, int tag) = 0;
    virtual hkResult displayTriangle(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, int color, int id, int tag) = 0;
    virtual hkResult displayText(char const * text, int color, int id, int tag) = 0;
    virtual hkResult display3dText(char const * text, hkVector4 const & position, int color, int id, int tag) = 0;
    virtual hkResult displayAnnotation(char const * text, int id, int tag) { return HK_SUCCESS; }
    virtual hkResult displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, hkTransform const & transform, int color, int id, int tag) = 0;
    virtual hkResult displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, int color, int id, int tag) = 0;
    virtual hkResult sendMemStatsDump(char const * data, int size) = 0;
    virtual hkResult holdImmediate() = 0;

    // Implementations that share a display may override the update hooks.
    virtual void lockForUpdate() {}
    virtual void unlockForUpdate() {}
};

