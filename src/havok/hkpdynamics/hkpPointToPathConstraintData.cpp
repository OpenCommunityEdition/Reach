#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpconstraintsolver/hkp1dBilateralConstraintBuildJacobian.h"
#include "havok/hkpdynamics/hkpParametricCurve.h"
#include "havok/hkpdynamics/hkpPointToPathConstraintData.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\PointToPath\\hkpPointToPathConstraintData.cpp"

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

hkpPointToPathConstraintData::hkpPointToPathConstraintData()
    : m_path(0)
    , m_maxFrictionForce(0.0f)
    , m_angularConstrainedDOF(CONSTRAIN_ORIENTATION_NONE)
{
    m_transform_OS_KS[0].setIdentity();
    m_transform_OS_KS[1].setIdentity();
    m_atoms.m_bridgeAtom.init(this);
}

hkpPointToPathConstraintData::~hkpPointToPathConstraintData()
{
    if (m_path)
    {
        m_path->removeReference();
    }
}

void hkpPointToPathConstraintData::setPath(hkpParametricCurve * path)
{
    if (path)
    {
        path->addReference();
    }
    if (m_path)
    {
        m_path->removeReference();
    }
    m_path = path;
}

void hkpPointToPathConstraintData::getConstraintInfo(hkpConstraintData::ConstraintInfo & info) const
{
    info.m_atoms = m_atoms.getAtoms();
    info.m_sizeOfAllAtoms = m_atoms.getSizeOfAllAtoms();
    info.clear();
    info.addHeader();

    info.add(48, 1, 1);
    info.add(48, 1, 1);
    info.add(48, 1, 1);
    info.add(48, 1, 1);
    info.add(48, 1, 1);
    info.add(64, 1, 1);
    info.add(64, 1, 2);
}

void hkpPointToPathConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo & info) const
{
    info.m_numSolverResults = 7;
    info.m_sizeOfExternalRuntime = 60;
}

void hkpPointToPathConstraintData::calcPivot(hkTransform const & transform, hkVector4 & pivotOut) const
{
    pivotOut.setTransformedPos(transform, m_transform_OS_KS[0].getTranslation());
}

void hkpPointToPathConstraintData::buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out)
{
    Runtime * pSolverResults = getRuntime(in.m_constraintRuntime);
    hkBeginConstraints(in, out, pSolverResults->m_solverResults, 8);

    hkTransform frameB;
    frameB.setMul(*in.m_transformB, m_transform_OS_KS[1]);

    hkTransform bodyAFrame;
    bodyAFrame.setMul(*in.m_transformA, m_transform_OS_KS[0]);

    hkVector4 & axis0A = bodyAFrame.getColumn(0);
    hkVector4 & bodyAy = bodyAFrame.getColumn(1);
    hkVector4 & axis2A = bodyAFrame.getColumn(2);
    hkVector4 & posPivotA = bodyAFrame.getTranslation();

    Runtime * pInstRt = getRuntime(in.m_constraintRuntime);

    hkVector4 closestLocal;
    closestLocal.setTransformedInversePos(frameB, posPivotA);
    pInstRt->m_parametricPosition = m_path->getNearestPoint(pInstRt->m_parametricPosition, closestLocal, closestLocal);

    hkVector4 pivotB_w;
    pivotB_w.setTransformedPos(frameB, closestLocal);

    hkVector4 tanOS;
    m_path->getTangent(pInstRt->m_parametricPosition, tanOS);
    hkVector4 tangentPath;
    tangentPath.setRotatedDir(frameB.getRotation(), tanOS);

    hkVector4 dirPerp1;
    hkVector4Util::calculatePerpendicularVector(tangentPath, dirPerp1);
    dirPerp1.normalize3();

    hkVector4 normal2;
    normal2.setCross(tangentPath, dirPerp1);

    float length = m_path->getLengthFromStart(pInstRt->m_parametricPosition);
    hkVector4 worldOrigin;
    worldOrigin.setAddMul4(posPivotA, tangentPath, -length);

    if (m_maxFrictionForce > 0.0f)
    {
        hkp1dLinearFrictionInfo fricData;
        fricData.m_direction = tangentPath;
        fricData.m_pivot = worldOrigin;
        fricData.m_maxFrictionForce = m_maxFrictionForce;
        fricData.m_results = pInstRt->m_solverResults;
        hk1dLinearFrictionBuildJacobian(fricData, in, out);
    }

    hkp1dLinearBilateralConstraintInfo linCi;
    linCi.m_pivotA = posPivotA;
    linCi.m_pivotB = pivotB_w;
    linCi.m_direction = dirPerp1;
    hk1dLinearBilateralConstraintBuildJacobian(linCi, in, out);

    linCi.m_direction = normal2;
    hk1dLinearBilateralConstraintBuildJacobian(linCi, in, out);

    if (m_angularConstrainedDOF > CONSTRAIN_ORIENTATION_NONE)
    {
        hkp1dAngularBilateralConstraintInfo angBilateral;
        angBilateral.m_axisA = tangentPath;
        angBilateral.m_axisB = axis2A;
        angBilateral.m_constrainedAxis = bodyAy;
        hk1dAngularBilateralConstraintBuildJacobian(angBilateral, in, out);

        angBilateral.m_axisB = bodyAy;
        angBilateral.m_constrainedAxis.setNeg4(axis2A);
        hk1dAngularBilateralConstraintBuildJacobian(angBilateral, in, out);

        if (m_angularConstrainedDOF == CONSTRAIN_ORIENTATION_TO_PATH)
        {
            hkVector4 curveBinDir;
            m_path->getBinormal(pInstRt->m_parametricPosition, curveBinDir);
            hkVector4 binormalVec;
            binormalVec.setRotatedDir(frameB.getRotation(), curveBinDir);

            angBilateral.m_axisA = axis2A;
            angBilateral.m_axisB.setNeg4(binormalVec);
            angBilateral.m_constrainedAxis = axis0A;
            hk1dAngularBilateralConstraintBuildJacobian(angBilateral, in, out);
        }
    }

    if (!m_path->isClosedLoop())
    {
        hkp1dLinearLimitInfo linearLimitDesc;
        linearLimitDesc.m_pivotA = posPivotA;
        linearLimitDesc.m_pivotB = worldOrigin;
        linearLimitDesc.m_min = m_path->getLengthFromStart(m_path->getStart());
        linearLimitDesc.m_max = m_path->getLengthFromStart(m_path->getEnd());
        linearLimitDesc.m_direction = tangentPath;
        hk1dLinearLimitBuildJacobian(reinterpret_cast<hkp1dLinearLimitConstraintInfo const &>(linearLimitDesc), in, out);
    }

    hkEndConstraints();
}

hkBool hkpPointToPathConstraintData::isValid() const
{
    return (m_path != 0) && (m_angularConstrainedDOF != CONSTRAIN_ORIENTATION_INVALID);
}

int hkpPointToPathConstraintData::getType() const
{
    return CONSTRAINT_TYPE_POINT_TO_PATH;
}

void hkpPointToPathConstraintData::setInWorldSpace(
    hkTransform const & bodyATransform,
    hkTransform const & bodyBTransform,
    hkVector4 const & pivotW,
    hkpParametricCurve * path,
    hkTransform const & os_T_Rks)
{
    if (path)
    {
        path->addReference();
    }
    if (m_path)
    {
        m_path->removeReference();
    }
    m_path = path;

    m_transform_OS_KS[1] = os_T_Rks;

    hkTransform ks_in_b;
    hkTransform world_T_os;
    world_T_os.setMul(bodyBTransform, os_T_Rks);

    float pathParam = 0.0f;
    hkVector4 closestPoint;
    closestPoint.setTransformedInversePos(world_T_os, pivotW);
    pathParam = m_path->getNearestPoint(pathParam, closestPoint, closestPoint);

    hkVector4 worldTangent;
    m_path->getTangent(pathParam, worldTangent);
    hkVector4 binormalPath;
    m_path->getBinormal(pathParam, binormalPath);
    hkVector4 normalOS;
    normalOS.setCross(worldTangent, binormalPath);

    hkTransform localFrame;
    localFrame.getRotation().setCols(worldTangent, binormalPath, normalOS);
    localFrame.setTranslation(closestPoint);

#line 252
    HK_ASSERT(0xf0ef5421, os_T_Rks.getRotation().isOrthonormal());
    ks_in_b.setMul(os_T_Rks, localFrame);

    hkTransform transformA;
    hkTransform ws_T_ks;
    ws_T_ks.setMul(bodyBTransform, ks_in_b);
    transformA.setMulInverseMul(bodyATransform, ws_T_ks);
    m_transform_OS_KS[0] = transformA;
}

void hkpPointToPathConstraintData::setInBodySpace(
    hkVector4 const & pivotA,
    hkVector4 const & pivotB,
    hkpParametricCurve * path)
{
#line 269
    HK_ASSERT2(0xf03421de, 0, "Warning: Contact Havok support if you want to use this function and if you are not a constraint expert");

    if (path)
    {
        path->addReference();
    }
    if (m_path)
    {
        m_path->removeReference();
    }
    m_path = path;

    m_transform_OS_KS[0].setIdentity();
    m_transform_OS_KS[1].setIdentity();
    m_transform_OS_KS[0].setTranslation(pivotA);
    m_transform_OS_KS[1].setTranslation(pivotB);
}
