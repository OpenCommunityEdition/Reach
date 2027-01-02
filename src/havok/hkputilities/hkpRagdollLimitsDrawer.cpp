/* ---------- headers */

#include "havok\hkputilities\hkpRagdollLimitsDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpdynamics/hkpRagdollLimitsData.h"
#include "havok/hkvisualize/hkDebugDisplay.h"

void hkpRagdollLimitsDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpRagdollLimitsData const * constraintData = static_cast<hkpRagdollLimitsData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform bTransform;
    hkTransform aTransform;
    updateCommonParameters(constraint, bTransform, aTransform);
    m_pivotB.setTransformedPos(bTransform, hkVector4::getZero());
    m_pivotA.setTransformedPos(aTransform, hkVector4::getZero());
    drawPivots(id, tag);

    hkVector4 const * cAxesA = &reinterpret_cast<hkRotation const &>(constraintData->m_atoms.m_rotations.m_rotationA).getColumn(0);
    hkVector4 const * cAxesB = &reinterpret_cast<hkRotation const &>(constraintData->m_atoms.m_rotations.m_rotationB).getColumn(0);

    hkVector4 twistAxis;
    twistAxis.setRotatedDir(m_bodyRotationB, cAxesB[0]);

    hkVector4 sideB;
    sideB.setCross(cAxesB[0], cAxesB[1]);
    sideB.normalize3();
    sideB.setRotatedDir(m_bodyRotationB, sideB);

    hkVector4 planeAxisB;
    planeAxisB.setRotatedDir(m_bodyRotationB, cAxesB[1]);

    hkVector4 perpInA;
    perpInA.setCross(cAxesA[1], cAxesA[0]);
    perpInA.normalize3();

    hkVector4 planeADir;
    planeADir.setRotatedDir(m_bodyRotationA, perpInA);

    hkVector4 tDirA;
    tDirA.setRotatedDir(m_bodyRotationA, cAxesA[0]);

    m_primitiveDrawer.displayArrow(m_pivotB, twistAxis, sideB, hkColor::GREEN, getArrowSizeForDraw(), id, tag);
    m_primitiveDrawer.displayArrow(m_pivotA, tDirA, planeADir, hkColor::rgbFromChars(255, 255, 0, 255), getArrowSizeForDraw(), id, tag);

    m_twistCone.setParameters(constraintData->getConeAngularLimit(), getConeSizeForDraw(), getNumArcSegmentsForDraw(), twistAxis, m_pivotB);

    hkVector4 boxExtents;
    boxExtents.setAll3(getPlaneSizeForDraw());
    m_plane.setParameters(planeAxisB, sideB, m_pivotB, boxExtents);

    {
        float planeMax = constraintData->m_atoms.m_planesLimit.m_maxAngle;
        float planeMin = constraintData->m_atoms.m_planesLimit.m_minAngle;

        m_planeCone1.setParameters(1.570796327f - hkMath::fabs(planeMax), getConeSizeForDraw(), getNumArcSegmentsForDraw(), planeAxisB, m_pivotB);
        planeAxisB.setNeg4(planeAxisB);
        m_planeCone2.setParameters(1.570796327f - hkMath::fabs(planeMin), getConeSizeForDraw(), getNumArcSegmentsForDraw(), planeAxisB, m_pivotB);

        {
            hkArray<hkDisplayGeometry *> twistGeometries;
            hkArray<hkDisplayGeometry *> planeConeGeometries;
            hkArray<hkDisplayGeometry *> planeGeometries;

            twistGeometries.setSize(1);
            planeGeometries.setSize(1);
            planeConeGeometries.setSize(2);

            twistGeometries[0] = &m_twistCone;
            planeConeGeometries[0] = &m_planeCone1;
            planeConeGeometries[1] = &m_planeCone2;
            planeGeometries[0] = &m_plane;

            displayHandler->displayGeometry(twistGeometries, hkColor::YELLOW, id, tag);
            displayHandler->displayGeometry(planeConeGeometries, hkColor::RED, id, tag);
            displayHandler->displayGeometry(planeGeometries, hkColor::rgbFromChars(255, 0, 255, 255), id, tag);
        }
    }
}

float hkpConstraintDrawer::getArrowSizeForDraw()
{
    return m_scale * m_arrowSize;
}

float hkpConstraintDrawer::getConeSizeForDraw()
{
    return m_scale * m_coneSize;
}

float hkpConstraintDrawer::getPlaneSizeForDraw()
{
    return m_scale * m_planeSize;
}

int hkpConstraintDrawer::getNumArcSegmentsForDraw()
{
    return m_numArcSegments;
}

float hkpRagdollLimitsData::getConeAngularLimit() const
{
    return m_atoms.m_coneLimit.m_maxAngle;
}

/* ---------- private code */

/* ---------- reverse engineering */
