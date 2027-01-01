#pragma once
#ifndef __HKPTRIANGLESHAPE_H__
#define __HKPTRIANGLESHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#ifdef HK_LIBRARY_BUILD
#include "havok/hkpcollide/hkpConvexShape.h"
#else
#include "omaha/physics/havok.h"
#endif

/* ---------- constants */

/* ---------- definitions */

class hkpTriangleShape : public hkpConvexShape
{
public:
    bool isExtruded() const { return m_isExtruded != 0; }
    hkVector4 const * getVertices() const;
    hkpTriangleShape(hkFinishLoadedObjectFlag flag);
    hkVector4 const & getVertex(int index) const;

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    unsigned short m_weldingInfo;
    unsigned char m_weldingType;
    unsigned char m_isExtruded;
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
    hkVector4 m_extrusion;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRIANGLESHAPE_H__

