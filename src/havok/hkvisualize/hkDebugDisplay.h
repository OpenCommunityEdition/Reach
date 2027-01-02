#pragma once
#ifndef __HKDEBUGDISPLAY_H__
#define __HKDEBUGDISPLAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkDebugDisplayHandler;
class hkDisplayGeometry;
class hkTransform;
class hkCriticalSection;
class hkVector4;
class hkQsTransform;
class hkAabb;

class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
public:
    static void * operator new(unsigned int nbytes)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkDebugDisplay * object = static_cast<hkDebugDisplay *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        object->m_memSizeAndFlags = static_cast<hkUint16>(nbytes);
        return object;
    }
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }
    hkDebugDisplay();
    virtual ~hkDebugDisplay();
    void addGeometry(hkArray<hkDisplayGeometry *> const & geometries, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId);
    void addDebugDisplayHandler(hkDebugDisplayHandler * handler);
    void removeDebugDisplayHandler(hkDebugDisplayHandler * handler);
    void clear();
    void addGeometryInstance(unsigned long originalGeomId, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeIdHint);
    void setGeometryColor(int color, unsigned long id, int tag);
    void updateGeometry(hkTransform const & transform, unsigned long id, int tag);
    void removeGeometry(unsigned long id, int tag, unsigned long shapeIdHint);
    void updateCamera(hkVector4 const & from, hkVector4 const & to, hkVector4 const & up, float nearPlane, float farPlane, float fov, char const * name);
    void updateBehavior(hkArray<int> & wordVarIdx, hkArray<int> & wordStack, hkArray<int> & quadVarIdx, hkArray<hkVector4> & quadStack, hkArray<char *> & activeNodes, hkArray<int> & activeStateIds, hkArray<int> & activeTransitions, hkArray<hkQsTransform> & transforms);
    void displayPoint(hkVector4 const & position, int color, int id, int tag);
    void displayLine(hkVector4 const & start, hkVector4 const & end, int color, int id, int tag);
    void displayTriangle(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, int color, int id, int tag);
    void displayLineModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & end, int color, int id, int tag);
    void displayLineModelSpace(hkTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & end, int color, int id, int tag);
    void displayRay(hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag);
    void displayRayModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag);
    void displayRayModelSpace(hkTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag);
    void displayFrame(hkQsTransform const & worldFromLocal, float size, int id, int tag);
    void displayFrame(hkTransform const & worldFromLocal, float size, int id, int tag);
    void displayArrow(hkVector4 const & start, hkVector4 const & dir, int color, int id, int tag);
    void displayStar(hkVector4 const & position, float scale, int color, int id, int tag);
    void displayStarModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & position, float scale, int color, int id, int tag);
    void displayStarModelSpace(hkTransform const & worldFromModel, hkVector4 const & position, float scale, int color, int id, int tag);
    void displayAabb(hkAabb const & aabb, int color, int id, int tag);
    void displayPlane(hkVector4 const & plane, hkVector4 const & offset, float scale, int color, int id, int tag);
    void displayModelSpacePose(int numTransforms, hkInt16 const * parentIndices, hkQsTransform const * modelSpacePose, hkQsTransform const & worldFromModel, int id, int tag, int color = 0x7fffffff, float boneAxisSize = 0.25f, hkBool showRootTranslation = false);
    void displayLocalSpacePose(int numTransforms, hkInt16 const * parentIndices, hkQsTransform const * localSpacePose, hkQsTransform const & worldFromModel, int id, int tag, int color = 0x7fffffff, float boneAxisSize = 0.25f, hkBool showRootTranslation = false);
    void displayText(char const * text, int color, int id, int tag);
    void display3dText(char const * text, hkVector4 const & pos, int color, int id, int tag);
    void displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, hkTransform const & transform, int color, int id, int tag);
    void displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, int color, int id, int tag);

private:
    hkArray<hkDebugDisplayHandler *> m_handlers;
    hkCriticalSection * m_lock;
};


#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEBUGDISPLAY_H__

