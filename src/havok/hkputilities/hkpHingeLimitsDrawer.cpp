/* ---------- headers */

#include "havok\hkputilities\hkpHingeLimitsDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpdynamics/hkpHingeLimitsData.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

void hkpHingeLimitsDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpHingeLimitsData const * constraintData = static_cast<hkpHingeLimitsData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform referenceTransform;
    hkTransform bodyATransform;
    updateCommonParameters(constraint, referenceTransform, bodyATransform);
    m_pivotB.setTransformedPos(referenceTransform, hkVector4::getZero());
    m_pivotA.setTransformedPos(bodyATransform, hkVector4::getZero());
    drawBodyFrames(id, tag);
    drawPivots(id, tag);

    hkVector4 const * axesA = &reinterpret_cast<hkRotation const &>(constraintData->m_atoms.m_rotations.m_rotationA).getColumn(0);
    hkVector4 const * basisB = &reinterpret_cast<hkRotation const &>(constraintData->m_atoms.m_rotations.m_rotationB).getColumn(0);
    hkVector4 hingeAxis;
    hingeAxis.setRotatedDir(m_bodyRotationB, basisB[0]);
    hkVector4 perpAxis;
    perpAxis.setRotatedDir(m_bodyRotationB, basisB[2]);

    displayHandler->displayLine(m_pivotA, m_pivotB, 0xffff0000, id, tag);
    {
        hkVector4 start, end;
        end.setMul4(0.75f * getLineLengthForDraw(), hingeAxis);
        end.add4(m_pivotB);
        start.setMul4(-0.75f * getLineLengthForDraw(), hingeAxis);
        start.add4(m_pivotB);
        displayHandler->displayLine(start, end, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), id, tag);
    }
    {
        float maxLimit = constraintData->getMaxAngularLimit();
        float minLimit = constraintData->getMinAngularLimit();
        m_arc.setParameters(getArcRadiusForDraw(), minLimit, maxLimit, getNumArcSegmentsForDraw(), m_pivotB, hingeAxis, perpAxis);
        hkArray<hkDisplayGeometry *> geometries;
        geometries.setSize(1);
        geometries[0] = &m_arc;
        displayHandler->displayGeometry(geometries, 0xffffffff, id, tag);
    }
    {
        hkVector4 start, end;
        start = m_pivotB;
        end = start;
        end.addMul4(0.75f * getLineLengthForDraw(), perpAxis);
        displayHandler->displayLine(start, end, 0xffffff00, id, tag);

        {
            hkVector4 axisA;
            axisA.setRotatedDir(m_bodyRotationA, axesA[2]);
            axisA.normalize3();
            start = m_pivotA;
            end = start;
            end.addMul4(0.5f * getLineLengthForDraw(), axisA);
            displayHandler->displayLine(start, end, 0xffffff00, id, tag);
        }
    }
}

float hkpConstraintDrawer::getLineLengthForDraw()
{
    return m_scale * m_lineLength;
}

float hkpConstraintDrawer::getArcRadiusForDraw()
{
    return m_scale * m_arcRadius;
}

float hkpHingeLimitsData::getMaxAngularLimit() const
{
    return m_atoms.m_angLimit.m_maxAngle;
}

float hkpHingeLimitsData::getMinAngularLimit() const
{
    return m_atoms.m_angLimit.m_minAngle;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpHingeLimitsDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int);
// protected: float hkpConstraintDrawer::getLineLengthForDraw(void);
// protected: float hkpConstraintDrawer::getArcRadiusForDraw(void);
// public: float hkpHingeLimitsData::getMaxAngularLimit(void) const;
// public: float hkpHingeLimitsData::getMinAngularLimit(void) const;

//public: void hkpHingeLimitsDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int)
//{
//    mangled_ppc("?drawConstraint@hkpHingeLimitsDrawer@@QAAXPAVhkpConstraintInstance@@PAVhkDebugDisplayHandler@@HH@Z");
//};

//protected: float hkpConstraintDrawer::getLineLengthForDraw(void)
//{
//    mangled_ppc("?getLineLengthForDraw@hkpConstraintDrawer@@IAAMXZ");
//};

//protected: float hkpConstraintDrawer::getArcRadiusForDraw(void)
//{
//    mangled_ppc("?getArcRadiusForDraw@hkpConstraintDrawer@@IAAMXZ");
//};

//public: float hkpHingeLimitsData::getMaxAngularLimit(void) const
//{
//    mangled_ppc("?getMaxAngularLimit@hkpHingeLimitsData@@QBAMXZ");
//};

//public: float hkpHingeLimitsData::getMinAngularLimit(void) const
//{
//    mangled_ppc("?getMinAngularLimit@hkpHingeLimitsData@@QBAMXZ");
//};

