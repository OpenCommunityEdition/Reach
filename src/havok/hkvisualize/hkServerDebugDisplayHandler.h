#pragma once
#ifndef __HKSERVERDEBUGDISPLAYHANDLER_H__
#define __HKSERVERDEBUGDISPLAYHANDLER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDebugDisplayHandler.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkCriticalSection;
class hkDisplaySerializeOStream;

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkDebugDisplayHandler
{
public:
    explicit hkServerDebugDisplayHandler(hkDisplaySerializeOStream * stream);
    virtual ~hkServerDebugDisplayHandler();

    virtual hkResult addGeometry(hkArray<hkDisplayGeometry *> const & geometries, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId);
    virtual hkResult addGeometryInstance(unsigned long originalId, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId);
    virtual hkResult setGeometryColor(int color, unsigned long id, int tag);
    virtual hkResult updateGeometry(hkTransform const & transform, unsigned long id, int tag);
    virtual hkResult removeGeometry(unsigned long id, int tag, unsigned long shapeId);
    virtual hkResult updateCamera(hkVector4 const & from, hkVector4 const & to, hkVector4 const & up, float nearPlane, float farPlane, float fov, char const * name);
    virtual hkResult updateBehavior(hkArray<int> & wordIndices, hkArray<int> & wordValues, hkArray<int> & quadIndices, hkArray<hkVector4> & quadValues, hkArray<char *> & names, hkArray<int> & activeNodes, hkArray<int> & activeTransitions, hkArray<hkQsTransform> & transforms);
    virtual hkResult displayPoint(hkVector4 const & position, int color, int id, int tag);
    virtual hkResult displayLine(hkVector4 const & start, hkVector4 const & end, int color, int id, int tag);
    virtual hkResult displayTriangle(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, int color, int id, int tag);
    virtual hkResult displayText(char const * text, int color, int id, int tag);
    virtual hkResult display3dText(char const * text, hkVector4 const & position, int color, int id, int tag);
    virtual hkResult displayAnnotation(char const * text, int id, int tag);
    virtual hkResult displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, hkTransform const & transform, int color, int id, int tag);
    virtual hkResult displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, int color, int id, int tag);
    virtual hkResult sendMemStatsDump(char const * data, int size);
    virtual hkResult holdImmediate();

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    void sendGeometryData(hkArrayBase<hkDisplayGeometry *> const & geometries);
    hkDisplaySerializeOStream * m_stream;
    hkCriticalSection * m_lock;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSERVERDEBUGDISPLAYHANDLER_H__

