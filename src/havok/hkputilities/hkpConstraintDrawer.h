#pragma once
#ifndef __HKPCONSTRAINTDRAWER_H__
#define __HKPCONSTRAINTDRAWER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkputilities/hkpPrimitiveDrawer.h"

class hkpConstraintDrawer
{
public:
    hkpConstraintDrawer();
    void setLineLength(float length);
    void setArcRadius(float radius);
    void setNumArcSegments(int numSegments);
    void setPivotSize(float size);
    void setArrowSize(float size);
    void setScale(float scale);

protected:
    void drawPivots(int id, int tag);
    void drawBodyFrames(int id, int tag);
    void updateCommonParameters(hkpConstraintInstance const * constraint, hkTransform & transformB, hkTransform & transformA);
    float getPivotSizeForDraw();
    float getArrowSizeForDraw();
    float getLineLengthForDraw();
    float getArcRadiusForDraw();
    int getNumArcSegmentsForDraw();
    float getConeSizeForDraw();
    float getPlaneSizeForDraw();

    float m_lineLength;
    float m_arcRadius;
    float m_pivotSize;
    float m_arrowSize;
    float m_coneSize;
    float m_planeSize;
    int m_numArcSegments;
    float m_scale;
    hkVector4 m_bodyPositionA;
    hkVector4 m_bodyPositionB;
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkRotation m_bodyRotationA;
    hkRotation m_bodyRotationB;
    hkpPrimitiveDrawer m_primitiveDrawer;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTDRAWER_H__

