#pragma once
#ifndef __HKPCONVEXVERTICESSHAPECLASS_H__
#define __HKPCONVEXVERTICESSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCompressedMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexVerticesConnectivity;

class hkpConvexVerticesShape : public hkpConvexShape
{
public:
    hkArray<hkVector4> const & getPlaneEquations() const;
    void getOriginalVertices(hkArray<hkVector4> & vertices) const;
    struct FourVectors
    {
        static hkClass const & staticClass();

        hkVector4 m_x;
        hkVector4 m_y;
        hkVector4 m_z;
    };

    static hkClass const & staticClass();

    hkpConvexVerticesShape(float radius);
    explicit hkpConvexVerticesShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpConvexVerticesShape();

    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    hkArray<FourVectors> m_rotatedVertices;
    int m_numVertices;
    hkpCompressedMeshShape::ConvexPiece const * m_convexPiece;
    hkArray<hkVector4> m_planeEquations;
    hkpConvexVerticesConnectivity const * m_connectivity;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpConvexShapeClass;
extern hkClass const hkpCompressedMeshShapeConvexPieceClass;
extern hkClass const hkpConvexVerticesConnectivityClass;
extern hkClass const hkpConvexVerticesShapeFourVectorsClass;
extern hkTypeInfo const hkpConvexVerticesShapeFourVectorsTypeInfo;
extern hkClass const hkpConvexVerticesShapeClass;
extern hkTypeInfo const hkpConvexVerticesShapeTypeInfo;

/* ---------- public code */

#endif // __HKPCONVEXVERTICESSHAPECLASS_H__

