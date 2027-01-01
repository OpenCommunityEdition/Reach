/* ---------- headers */

#include "havok\hkputilities\hkpLimitedHingeDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpdynamics/hkpLimitedHingeConstraintData.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

void hkpLimitedHingeDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpLimitedHingeConstraintData const * constraintData = static_cast<hkpLimitedHingeConstraintData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform referenceTransform;
    hkTransform bodyATransform;
    updateCommonParameters(constraint, referenceTransform, bodyATransform);
    m_pivotB.setTransformedPos(referenceTransform, constraintData->m_atoms.m_transforms.m_transformB.getTranslation());
    m_pivotA.setTransformedPos(bodyATransform, constraintData->m_atoms.m_transforms.m_transformA.getTranslation());
    drawBodyFrames(id, tag);
    drawPivots(id, tag);

    hkVector4 hingeAxis;
    hingeAxis.setRotatedDir(m_bodyRotationB, constraintData->m_atoms.m_transforms.m_transformB.getColumn(0));
    hkVector4 perpAxis;
    perpAxis.setRotatedDir(m_bodyRotationB, constraintData->m_atoms.m_transforms.m_transformB.getColumn(2));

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
        hkVector4 hingeAxisA;
        hingeAxisA.setRotatedDir(m_bodyRotationA, constraintData->m_atoms.m_transforms.m_transformA.getColumn(0));
        {
            hkVector4 start, end;
            end.setMul4(0.75f * getLineLengthForDraw(), hingeAxisA);
            end.add4(m_pivotA);
            start.setMul4(-0.75f * getLineLengthForDraw(), hingeAxisA);
            start.add4(m_pivotA);
            displayHandler->displayLine(start, end, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), id, tag);
        }
    }
    if (constraintData->m_atoms.m_angLimit.m_isEnabled)
    {
        float maxLimit = constraintData->getMaxAngularLimit();
        float minLimit = constraintData->getMinAngularLimit();
        if (maxLimit - minLimit < 1e14f)
        {
            m_arc.setParameters(getArcRadiusForDraw(), minLimit, maxLimit, getNumArcSegmentsForDraw(), m_pivotB, hingeAxis, perpAxis);
            hkArray<hkDisplayGeometry *> geometries;
            geometries.setSize(1);
            geometries[0] = &m_arc;
            displayHandler->displayGeometry(geometries, 0xffffffff, id, tag);
        }
    }
    {
        hkVector4 start, end;
        start = m_pivotB;
        end = start;
        end.addMul4(0.5f * getLineLengthForDraw(), perpAxis);
        displayHandler->displayLine(start, end, 0xffffff00, id, tag);
        {
            hkVector4 axisA;
            axisA.setRotatedDir(m_bodyRotationA, constraintData->m_atoms.m_transforms.m_transformA.getColumn(2));
            axisA.normalize3();
            start = m_pivotA;
            end = start;
            end.addMul4(0.75f * getLineLengthForDraw(), axisA);
            displayHandler->displayLine(start, end, 0xffffff00, id, tag);
        }
    }
}

float hkpLimitedHingeConstraintData::getMaxAngularLimit() const
{
    return m_atoms.m_angLimit.m_maxAngle;
}

float hkpLimitedHingeConstraintData::getMinAngularLimit() const
{
    return m_atoms.m_angLimit.m_minAngle;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkpLimitedHingeDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int);
// public: float hkpLimitedHingeConstraintData::getMaxAngularLimit(void) const;
// public: float hkpLimitedHingeConstraintData::getMinAngularLimit(void) const;

//public: void hkpLimitedHingeDrawer::drawConstraint(class hkpConstraintInstance *, class hkDebugDisplayHandler *, int, int)
//{
//    mangled_ppc("?drawConstraint@hkpLimitedHingeDrawer@@QAAXPAVhkpConstraintInstance@@PAVhkDebugDisplayHandler@@HH@Z");
//};

//public: float hkpLimitedHingeConstraintData::getMaxAngularLimit(void) const
//{
//    mangled_ppc("?getMaxAngularLimit@hkpLimitedHingeConstraintData@@QBAMXZ");
//};

//public: float hkpLimitedHingeConstraintData::getMinAngularLimit(void) const
//{
//    mangled_ppc("?getMinAngularLimit@hkpLimitedHingeConstraintData@@QBAMXZ");
//};
