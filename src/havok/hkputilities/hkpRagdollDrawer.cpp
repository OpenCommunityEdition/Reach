/* ---------- headers */

#include "havok\hkputilities\hkpRagdollDrawer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpdynamics/hkpRagdollConstraintData.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

void hkpRagdollDrawer::drawConstraint(hkpConstraintInstance * constraint, hkDebugDisplayHandler * displayHandler, int id, int tag)
{
    hkpRagdollConstraintData const * constraintData = static_cast<hkpRagdollConstraintData const *>(constraint->getData());
    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform bTransform;
    hkTransform raTransform;
    updateCommonParameters(constraint, bTransform, raTransform);
    m_pivotB.setTransformedPos(bTransform, constraintData->m_atoms.m_transforms.m_transformB.getTranslation());
    m_pivotA.setTransformedPos(raTransform, constraintData->m_atoms.m_transforms.m_transformA.getTranslation());

    drawPivots(id, tag);

    hkpRagdollConstraintData::Atoms const & atoms = constraintData->m_atoms;
    hkTransform const & frameA = atoms.m_transforms.m_transformA;
    hkTransform const & xfB = atoms.m_transforms.m_transformB;

    hkVector4 axisTwistB;
    axisTwistB.setRotatedDir(m_bodyRotationB, atoms.m_transforms.m_transformB.getColumn(atoms.m_twistLimit.m_twistAxis));

    hkVector4 sideB;
    sideB.setCross(xfB.getColumn(atoms.m_planesLimit.m_twistAxisInA), xfB.getColumn(atoms.m_planesLimit.m_refAxisInB));
    sideB.normalize3();
    sideB.setRotatedDir(m_bodyRotationB, sideB);

    hkVector4 planeAxisB;
    planeAxisB.setRotatedDir(m_bodyRotationB, xfB.getColumn(atoms.m_planesLimit.m_refAxisInB));

    hkVector4 perpInA;
    perpInA.setCross(frameA.getColumn(atoms.m_planesLimit.m_refAxisInB), frameA.getColumn(atoms.m_planesLimit.m_twistAxisInA));
    perpInA.normalize3();

    hkVector4 planeADir;
    planeADir.setRotatedDir(m_bodyRotationA, perpInA);

    hkVector4 tDirA;
    tDirA.setRotatedDir(m_bodyRotationA, frameA.getColumn(atoms.m_twistLimit.m_twistAxis));

    m_primitiveDrawer.displayArrow(m_pivotB, axisTwistB, sideB, hkColor::GREEN, getArrowSizeForDraw(), id, tag);
    m_primitiveDrawer.displayArrow(m_pivotA, tDirA, planeADir, hkColor::rgbFromChars(255, 255, 0, 255), getArrowSizeForDraw(), id, tag);

    m_twistCone.setParameters(constraintData->getConeAngularLimit(), getConeSizeForDraw(), getNumArcSegmentsForDraw(), axisTwistB, m_pivotB);

    hkVector4 boxExtents;
    boxExtents.setAll3(getPlaneSizeForDraw());
    m_plane.setParameters(planeAxisB, sideB, m_pivotB, boxExtents);

    float maxPlaneAngle = atoms.m_planesLimit.m_maxAngle;
    float planeMin = atoms.m_planesLimit.m_minAngle;

    m_planeCone1.setParameters(1.57079637f - hkMath::fabs(maxPlaneAngle), getConeSizeForDraw(), getNumArcSegmentsForDraw(), planeAxisB, m_pivotB);
    planeAxisB.setNeg4(planeAxisB);
    m_planeCone2.setParameters(1.57079637f - hkMath::fabs(planeMin), getConeSizeForDraw(), getNumArcSegmentsForDraw(), planeAxisB, m_pivotB);

    hkArray<hkDisplayGeometry *> twistConeBuf;
    hkArray<hkDisplayGeometry *> planeConesGeom;
    hkArray<hkDisplayGeometry *> planeGeomArray;

    twistConeBuf.setSize(1);
    planeGeomArray.setSize(1);
    planeConesGeom.setSize(2);

    twistConeBuf[0] = &m_twistCone;
    planeConesGeom[0] = &m_planeCone1;
    planeConesGeom[1] = &m_planeCone2;
    planeGeomArray[0] = &m_plane;

    displayHandler->displayGeometry(twistConeBuf, hkColor::YELLOW, id, tag);
    displayHandler->displayGeometry(planeConesGeom, hkColor::RED, id, tag);
    displayHandler->displayGeometry(planeGeomArray, hkColor::rgbFromChars(255, 0, 255, 255), id, tag);
}

float hkpRagdollConstraintData::getConeAngularLimit() const
{
    return m_atoms.m_coneLimit.m_maxAngle;
}
