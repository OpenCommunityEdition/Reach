#pragma once
#ifndef __HKDISPLAYGEOMETRY_H__
#define __HKDISPLAYGEOMETRY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkTransform.h"

struct hkGeometry;

enum hkDisplayGeometryType
{
    HK_DISPLAY_SPHERE = 1,
    HK_DISPLAY_BOX = 2,
    HK_DISPLAY_AABB = 3,
    HK_DISPLAY_CONE = 4,
    HK_DISPLAY_SEMICIRCLE = 5,
    HK_DISPLAY_CONVEX = 6,
    HK_DISPLAY_PLANE = 7,
    HK_DISPLAY_CYLINDER = 9,
    HK_DISPLAY_CAPSULE = 8
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    explicit hkDisplayGeometry(hkDisplayGeometryType type)
        : m_geometry(HK_NULL), m_type(type)
    {
        m_transform.setIdentity();
    }

    static void * operator new(unsigned int size);
    hkTransform & getTransform();
    virtual ~hkDisplayGeometry();
    hkDisplayGeometryType getType() const;
    hkGeometry * getGeometry();
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines) = 0;
    virtual void buildGeometry() = 0;

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    friend class hkpShapeDisplayViewer;
    hkGeometry * m_geometry;
    hkTransform m_transform;
    hkDisplayGeometryType m_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkDisplayGeometryType hkDisplayGeometry::getType() const
{
    return m_type;
}

#endif // __HKDISPLAYGEOMETRY_H__

