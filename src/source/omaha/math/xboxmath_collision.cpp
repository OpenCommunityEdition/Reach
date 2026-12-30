/* ---------- headers */


#include "omaha\math\xboxmath_collision.h"
#undef XMASSERT
#define XMASSERT(Expression) ((VOID)((Expression) || (XMAssert(#Expression, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\xboxmath_collision.cpp", __LINE__), 0)))

#include <float.h>
#include <math.h>
#include <string.h>

/* ---------- constants */

static const XMVECTOR g_UnitVectorEpsilon = { 1.0e-4f, 1.0e-4f, 1.0e-4f, 1.0e-4f };
static const XMVECTOR g_UnitQuaternionEpsilon = { 1.0e-4f, 1.0e-4f, 1.0e-4f, 1.0e-4f };
static const XMVECTOR g_UnitPlaneEpsilon = { 1.0e-4f, 1.0e-4f, 1.0e-4f, 1.0e-4f };

static const XMVECTOR g_BoxOffset[8] =
{
    { -1.0f, -1.0f, -1.0f, 0.0f },
    { -1.0f, -1.0f,  1.0f, 0.0f },
    { -1.0f,  1.0f, -1.0f, 0.0f },
    { -1.0f,  1.0f,  1.0f, 0.0f },
    {  1.0f, -1.0f, -1.0f, 0.0f },
    {  1.0f, -1.0f,  1.0f, 0.0f },
    {  1.0f,  1.0f, -1.0f, 0.0f },
    {  1.0f,  1.0f,  1.0f, 0.0f },
};

static const XMVECTORI32 g_Permute0X0X0Y0W = { XM_PERMUTE_0X, XM_PERMUTE_0X, XM_PERMUTE_0Y, XM_PERMUTE_0W };
static const XMVECTORI32 g_Permute0Y0Z0Z0W = { XM_PERMUTE_0Y, XM_PERMUTE_0Z, XM_PERMUTE_0Z, XM_PERMUTE_0W };

/* ---------- inline helpers */

/* ---------- aligned TU body */
/* ---------- aligned TU body */
/* ---------- aligned TU body */
static inline BOOL XMVector3AnyTrue(FXMVECTOR V)
{
    XMVECTOR C = XMVectorSwizzle(V, 0, 1, 2, 0);
    return XMComparisonAnyTrue(XMVector4EqualIntR(C, XMVectorTrueInt()));
}

static inline BOOL XMVector3AllTrue(FXMVECTOR V)
{
    XMVECTOR C = XMVectorSwizzle(V, 0, 1, 2, 0);
    return XMComparisonAllTrue(XMVector4EqualIntR(C, XMVectorTrueInt()));
}

static inline BOOL XMVector3IsUnit(FXMVECTOR V)
{
    XMVECTOR Difference = XMVector3Length(V) - XMVectorSplatOne();
    return XMVector4Less(XMVectorAbs(Difference), g_UnitVectorEpsilon);
}

static inline BOOL XMQuaternionIsUnit(FXMVECTOR Q)
{
    XMVECTOR Difference = XMVector4Length(Q) - XMVectorSplatOne();
    return XMVector4Less(XMVectorAbs(Difference), g_UnitQuaternionEpsilon);
}

static inline BOOL XMPlaneIsUnit(FXMVECTOR Plane)
{
    XMVECTOR Difference = XMVector3Length(Plane) - XMVectorSplatOne();
    return XMVector4Less(XMVectorAbs(Difference), g_UnitPlaneEpsilon);
}

static inline XMVECTOR TransformPlane(FXMVECTOR Plane, FXMVECTOR Rotation, FXMVECTOR Translation)
{
    XMVECTOR Normal = XMVector3Rotate(Plane, Rotation);
    XMVECTOR D = XMVectorSplatW(Plane) - XMVector3Dot(Normal, Translation);
    return XMVectorInsert(Normal, D, 0, 0, 0, 0, 1);
}

static inline XMVECTOR PointOnLineSegmentNearestPoint(FXMVECTOR S1, FXMVECTOR S2, FXMVECTOR P)
{
    XMVECTOR Dir = S2 - S1;
    XMVECTOR Projection = (XMVector3Dot(P, Dir) - XMVector3Dot(S1, Dir));
    XMVECTOR LengthSq = XMVector3Dot(Dir, Dir);

    XMVECTOR t = Projection * XMVectorReciprocal(LengthSq);
    XMVECTOR Point = S1 + t * Dir;

    XMVECTOR SelectS1 = XMVectorLess(Projection, XMVectorZero());
    Point = XMVectorSelect(Point, S1, SelectS1);

    XMVECTOR SelectS2 = XMVectorGreater(Projection, LengthSq);
    Point = XMVectorSelect(Point, S2, SelectS2);

    return Point;
}

static inline XMVECTOR PointOnPlaneInsideTriangle(FXMVECTOR P, FXMVECTOR V0, FXMVECTOR V1, CXMVECTOR V2)
{
    XMVECTOR N = XMVector3Cross(V2 - V0, V1 - V0);
    XMVECTOR C0 = XMVector3Cross(P - V0, V1 - V0);
    XMVECTOR C1 = XMVector3Cross(P - V1, V2 - V1);
    XMVECTOR C2 = XMVector3Cross(P - V2, V0 - V2);

    XMVECTOR Zero = XMVectorZero();
    XMVECTOR Inside0 = XMVectorGreaterOrEqual(XMVector3Dot(C0, N), Zero);
    XMVECTOR Inside1 = XMVectorGreaterOrEqual(XMVector3Dot(C1, N), Zero);
    XMVECTOR Inside2 = XMVectorGreaterOrEqual(XMVector3Dot(C2, N), Zero);

    return XMVectorAndInt(XMVectorAndInt(Inside0, Inside1), Inside2);
}

/* ---------- forward declarations for internal helpers */

static BOOL CalculateEigenVectorsFromCovarianceMatrix(
    FLOAT Cxx, FLOAT Cyy, FLOAT Czz,
    FLOAT Cxy, FLOAT Cxz, FLOAT Cyz,
    XMVECTOR * pV1, XMVECTOR * pV2, XMVECTOR * pV3);
static BOOL SolveCubic(FLOAT e, FLOAT f, FLOAT g, FLOAT * t, FLOAT * u, FLOAT * v);
static BOOL CalculateEigenVectors(
    FLOAT m11, FLOAT m12, FLOAT m13,
    FLOAT m22, FLOAT m23, FLOAT m33,
    FLOAT e1, FLOAT e2, FLOAT e3,
    XMVECTOR * pV1, XMVECTOR * pV2, XMVECTOR * pV3);
static XMVECTOR CalculateEigenVector(
    FLOAT m11, FLOAT m12, FLOAT m13,
    FLOAT m22, FLOAT m23, FLOAT m33,
    FLOAT e);



















































void ComputeBoundingSphereFromPoints(Sphere * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride)
{
    XMASSERT( pOut );
    XMASSERT( Count > 0 );
    XMASSERT( pPoints );

    XMVECTOR MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    MinX = MaxX = MinY = MaxY = MinZ = MaxZ = XMLoadFloat3(pPoints);

    for (UINT i = 1; i < Count; i++)
    {
        XMVECTOR Point = XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride));

        float px = XMVectorGetX(Point);
        float py = XMVectorGetY(Point);
        float pz = XMVectorGetZ(Point);

        if (px < XMVectorGetX(MinX))
            MinX = Point;

        if (px > XMVectorGetX(MaxX))
            MaxX = Point;

        if (py < XMVectorGetY(MinY))
            MinY = Point;

        if (py > XMVectorGetY(MaxY))
            MaxY = Point;

        if (pz < XMVectorGetZ(MinZ))
            MinZ = Point;

        if (pz > XMVectorGetZ(MaxZ))
            MaxZ = Point;
    }

    XMVECTOR DeltaX = MaxX - MinX;
    XMVECTOR DistX = XMVector3Length(DeltaX);

    XMVECTOR DeltaY = MaxY - MinY;
    XMVECTOR DistY = XMVector3Length(DeltaY);

    XMVECTOR DeltaZ = MaxZ - MinZ;
    XMVECTOR DistZ = XMVector3Length(DeltaZ);

    XMVECTOR Center;
    XMVECTOR Radius;

    if (XMVector3Greater(DistX, DistY))
    {
        if (XMVector3Greater(DistX, DistZ))
        {
            Center = (MaxX + MinX) * 0.5f;
            Radius = DistX * 0.5f;
        }
        else
        {
            Center = (MaxZ + MinZ) * 0.5f;
            Radius = DistZ * 0.5f;
        }
    }
    else
    {
        if (XMVector3Greater(DistY, DistZ))
        {
            Center = (MaxY + MinY) * 0.5f;
            Radius = DistY * 0.5f;
        }
        else
        {
            Center = (MaxZ + MinZ) * 0.5f;
            Radius = DistZ * 0.5f;
        }
    }

    for (UINT i = 0; i < Count; i++)
    {
        XMVECTOR Point = XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride));
        XMVECTOR Delta = Point - Center;
        XMVECTOR Dist = XMVector3Length(Delta);

        if (XMVector3Greater(Dist, Radius))
        {
            Radius = (Radius + Dist) * 0.5f;
            Center += (XMVectorReplicate(1.0f) - Radius * XMVectorReciprocal(Dist)) * Delta;
        }
    }

    XMStoreFloat3(&pOut->Center, Center);
    XMStoreFloat(&pOut->Radius, Radius);
}



















void ComputeBoundingAxisAlignedBoxFromPoints(AxisAlignedBox * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride)
{
    XMASSERT( pOut );
    XMASSERT( Count > 0 );
    XMASSERT( pPoints );

    XMVECTOR vMin, vMax;
    vMin = vMax = XMLoadFloat3(pPoints);

    for (UINT i = 1; i < Count; i++)
    {
        XMVECTOR Point = XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride));
        vMin = XMVectorMin(vMin, Point);
        vMax = XMVectorMax(vMax, Point);
    }

    XMStoreFloat3(&pOut->Center, (vMin + vMax) * 0.5f);
    XMStoreFloat3(&pOut->Extents, (vMax - vMin) * 0.5f);
}

static BOOL SolveCubic(FLOAT e, FLOAT f, FLOAT g, FLOAT * t, FLOAT * u, FLOAT * v)
{
    FLOAT p, q, h, rc, d, theta, cos_a, sin_a;

    p = f - e * e / 3.0f;
    q = g - e * f / 3.0f + e * e * e * 2.0f / 27.0f;
    h = q * q / 4.0f + p * p * p / 27.0f;

    if (h > 0.0)
        return FALSE;

    if ((h == 0.0) && (q == 0.0))
    {
        *t = -e / 3.0f;
        *u = -e / 3.0f;
        *v = -e / 3.0f;
        return TRUE;
    }

    d = sqrtf(q * q / 4.0f - h);
    if (d < 0)
        rc = -powf(-d, 1.0f / 3.0f);
    else
        rc = powf(d, 1.0f / 3.0f);

    theta = acosf(-q / (2.0f * d));
    cos_a = cosf(theta / 3.0f);
    sin_a = sqrtf(3.0f) * sinf(theta / 3.0f);

    *t = 2.0f * rc * cos_a - e / 3.0f;
    *u = -rc * (cos_a + sin_a) - e / 3.0f;
    *v = -rc * (cos_a - sin_a) - e / 3.0f;

    return TRUE;
}

static XMVECTOR CalculateEigenVector(
    FLOAT m11, FLOAT m12, FLOAT m13,
    FLOAT m22, FLOAT m23, FLOAT m33,
    FLOAT e)
{
    FLOAT f1, f2, f3;
    FLOAT temp[3];

    temp[0] = (m12 * m23 - m13 * (m22 - e));
    temp[1] = (m13 * m12 - m23 * (m11 - e));
    temp[2] = ((m11 - e) * (m22 - e) - m12 * m12);

    XMVECTOR result = XMLoadFloat3((XMFLOAT3 *)temp);

    if (XMVector3Equal(result, XMVectorZero()))
    {
        if ((m11 - e != 0.0) || (m12 != 0.0) || (m13 != 0.0))
        {
            f1 = m11 - e;
            f2 = m12;
            f3 = m13;
        }
        else if ((m12 != 0.0) || (m22 - e != 0.0) || (m23 != 0.0))
        {
            f1 = m12;
            f2 = m22 - e;
            f3 = m23;
        }
        else if ((m13 != 0.0) || (m23 != 0.0) || (m33 - e != 0.0))
        {
            f1 = m13;
            f2 = m23;
            f3 = m33 - e;
        }
        else
        {
            f1 = 1.0f;
            f2 = 0.0f;
            f3 = 0.0f;
        }

        if (f1 == 0.0)
            result = XMVectorSetX(result, 0.0f);
        else
            result = XMVectorSetX(result, 1.0f);

        if (f2 == 0.0)
            result = XMVectorSetY(result, 0.0f);
        else
            result = XMVectorSetY(result, 1.0f);

        if (f3 == 0.0) {
            result = XMVectorSetZ(result, 0.0f);
            if (m12 != 0.0)
                result = XMVectorSetY(result, -f1 / f2);
        } else {
            result = XMVectorSetZ(result, (f2 - f1) / f3);
        }
    }

    if (XMVectorGetX(XMVector3LengthSq(result)) > 1.0e-5f)
        return XMVector3Normalize(result);
    else
    {
        result *= 1.0e5f;
        return XMVector3Normalize(result);
    }
}

static BOOL CalculateEigenVectors(
    FLOAT m11, FLOAT m12, FLOAT m13,
    FLOAT m22, FLOAT m23, FLOAT m33,
    FLOAT e1, FLOAT e2, FLOAT e3,
    XMVECTOR * pV1, XMVECTOR * pV2, XMVECTOR * pV3)
{
    XMVECTOR vTmp, vUp, vRight;
    BOOL v1z, v2z, v3z, e12, e13, e23;

    vUp = XMVectorSetBinaryConstant(0, 1, 0, 0);
    vRight = XMVectorSetBinaryConstant(1, 0, 0, 0);

    *pV1 = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e1);
    *pV2 = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e2);
    *pV3 = CalculateEigenVector(m11, m12, m13, m22, m23, m33, e3);

    v1z = v2z = v3z = FALSE;

    XMVECTOR Zero = XMVectorZero();
    if (XMVector3Equal(*pV1, Zero))
        v1z = TRUE;
    if (XMVector3Equal(*pV2, Zero))
        v2z = TRUE;
    if (XMVector3Equal(*pV3, Zero))
        v3z = TRUE;

    e12 = (fabsf(XMVectorGetX(XMVector3Dot(*pV1, *pV2))) > 0.1f);
    e13 = (fabsf(XMVectorGetX(XMVector3Dot(*pV1, *pV3))) > 0.1f);
    e23 = (fabsf(XMVectorGetX(XMVector3Dot(*pV2, *pV3))) > 0.1f);

    if ((v1z && v2z && v3z) || (e12 && e13 && e23) || (e12 && v3z) || (e13 && v2z) || (e23 && v1z))
    {
        *pV1 = XMVectorSetBinaryConstant(1, 0, 0, 0);
        *pV2 = XMVectorSetBinaryConstant(0, 1, 0, 0);
        *pV3 = XMVectorSetBinaryConstant(0, 0, 1, 0);
        return TRUE;
    }

    if (v1z && v2z)
    {
        vTmp = XMVector3Cross(vUp, *pV3);
        if (XMVectorGetX(XMVector3LengthSq(vTmp)) < 1.0e-5f)
            vTmp = XMVector3Cross(vRight, *pV3);
        *pV1 = XMVector3Normalize(vTmp);
        *pV2 = XMVector3Cross(*pV3, *pV1);
        return TRUE;
    }

    if (v3z && v1z)
    {
        vTmp = XMVector3Cross(vUp, *pV2);
        if (XMVectorGetX(XMVector3LengthSq(vTmp)) < 1.0e-5f)
            vTmp = XMVector3Cross(vRight, *pV2);
        *pV3 = XMVector3Normalize(vTmp);
        *pV1 = XMVector3Cross(*pV2, *pV3);
        return TRUE;
    }

    if (v2z && v3z)
    {
        vTmp = XMVector3Cross(vUp, *pV1);
        if (XMVectorGetX(XMVector3LengthSq(vTmp)) < 1.0e-5f)
            vTmp = XMVector3Cross(vRight, *pV1);
        *pV2 = XMVector3Normalize(vTmp);
        *pV3 = XMVector3Cross(*pV1, *pV2);
        return TRUE;
    }

    if ((v1z) || (e12))
    {
        *pV1 = XMVector3Cross(*pV2, *pV3);
        return TRUE;
    }

    if ((v2z) || (e23))
    {
        *pV2 = XMVector3Cross(*pV3, *pV1);
        return TRUE;
    }

    if ((v3z) || (e13))
    {
        *pV3 = XMVector3Cross(*pV1, *pV2);
        return TRUE;
    }

    return TRUE;
}

static BOOL CalculateEigenVectorsFromCovarianceMatrix(
    FLOAT Cxx, FLOAT Cyy, FLOAT Czz,
    FLOAT Cxy, FLOAT Cxz, FLOAT Cyz,
    XMVECTOR * pV1, XMVECTOR * pV2, XMVECTOR * pV3)
{
    FLOAT e, f, g, ev1, ev2, ev3;

    e = -(Cxx + Cyy + Czz);
    f = Cxx * Cyy + Cyy * Czz + Czz * Cxx - Cxy * Cxy - Cxz * Cxz - Cyz * Cyz;
    g = Cxy * Cxy * Czz + Cxz * Cxz * Cyy + Cyz * Cyz * Cxx - Cxy * Cyz * Cxz * 2.0f - Cxx * Cyy * Czz;

    if (!SolveCubic(e, f, g, &ev1, &ev2, &ev3))
    {
        *pV1 = XMVectorSetBinaryConstant(1, 0, 0, 0);
        *pV2 = XMVectorSetBinaryConstant(0, 1, 0, 0);
        *pV3 = XMVectorSetBinaryConstant(0, 0, 1, 0);
        return FALSE;
    }

    return CalculateEigenVectors(Cxx, Cxy, Cxz, Cyy, Cyz, Czz, ev1, ev2, ev3, pV1, pV2, pV3);
}

























































void ComputeBoundingOrientedBoxFromPoints(OrientedBox * pOut, UINT Count, XMFLOAT3 const * pPoints, UINT Stride)
{
    XMASSERT( pOut );
    XMASSERT( Count > 0 );
    XMASSERT( pPoints );

    static const XMVECTORI32 PermuteXXY = { XM_PERMUTE_0X, XM_PERMUTE_0X, XM_PERMUTE_0Y, XM_PERMUTE_0W };
    static const XMVECTORI32 PermuteYZZ = { XM_PERMUTE_0Y, XM_PERMUTE_0Z, XM_PERMUTE_0Z, XM_PERMUTE_0W };

    XMVECTOR CenterOfMass = XMVectorZero();
    for (UINT i = 0; i < Count; i++)
    {
        XMVECTOR Point = XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride));
        CenterOfMass += Point;
    }
    CenterOfMass *= XMVectorReciprocal(XMVectorReplicate((FLOAT)Count));

    XMVECTOR XX_YY_ZZ = XMVectorZero();
    XMVECTOR XY_XZ_YZ = XMVectorZero();
    for (UINT i = 0; i < Count; i++)
    {
        XMVECTOR Point = XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride)) - CenterOfMass;
        XX_YY_ZZ += Point * Point;
        XMVECTOR XXY = XMVectorPermute(Point, Point, PermuteXXY);
        XMVECTOR YZZ = XMVectorPermute(Point, Point, PermuteYZZ);
        XY_XZ_YZ += XXY * YZZ;
    }

    XMVECTOR evec1, v2, basis3;
    CalculateEigenVectorsFromCovarianceMatrix(
        XMVectorGetX(XX_YY_ZZ), XMVectorGetY(XX_YY_ZZ), XMVectorGetZ(XX_YY_ZZ),
        XMVectorGetX(XY_XZ_YZ), XMVectorGetY(XY_XZ_YZ), XMVectorGetZ(XY_XZ_YZ),
        &evec1, &v2, &basis3);

    XMMATRIX R;
    R.r[0] = XMVectorSetW(evec1, 0.0f);
    R.r[1] = XMVectorSetW(v2, 0.0f);
    R.r[2] = XMVectorSetW(basis3, 0.0f);
    R.r[3] = XMVectorSetBinaryConstant(0, 0, 0, 1);

    XMVECTOR determinant = XMMatrixDeterminant(R);
    if (XMVector4Less(determinant, XMVectorZero()))
    {
        const XMVECTORF32 VectorNegativeOne = { -1.0f, -1.0f, -1.0f, -1.0f };
        R.r[0] *= VectorNegativeOne;
        R.r[1] *= VectorNegativeOne;
        R.r[2] *= VectorNegativeOne;
    }

    XMVECTOR Orientation = XMQuaternionRotationMatrix(R);
    Orientation = XMQuaternionNormalize(Orientation);
    R = XMMatrixRotationQuaternion(Orientation);

    XMMATRIX InvR = XMMatrixTranspose(R);

    XMVECTOR vMin, vMax;
    vMin = vMax = XMVector3TransformNormal(XMLoadFloat3(pPoints), InvR);

    for (UINT i = 1; i < Count; i++)
    {
        XMVECTOR Point = XMVector3TransformNormal(XMLoadFloat3((XMFLOAT3 const *)((BYTE const *)pPoints + i * Stride)), InvR);
        vMin = XMVectorMin(vMin, Point);
        vMax = XMVectorMax(vMax, Point);
    }

    XMVECTOR vCenter = (vMin + vMax) * 0.5f; vCenter = XMVector3TransformNormal(vCenter, R);
    XMStoreFloat3(&pOut->Center, vCenter);
    XMStoreFloat3(&pOut->Extents, (vMax - vMin) * 0.5f);
    XMStoreFloat4(&pOut->Orientation, Orientation);
}














































void ComputeFrustumFromProjection(Frustum * pOut, XMMATRIX * pProjection)
{
    XMASSERT( pOut );
    XMASSERT( pProjection );

    static XMVECTOR HomogenousPoints[6] =
    {
        {  1.0f,  0.0f, 1.0f, 1.0f },
        { -1.0f,  0.0f, 1.0f, 1.0f },
        {  0.0f,  1.0f, 1.0f, 1.0f },
        {  0.0f, -1.0f, 1.0f, 1.0f },
        {  0.0f,  0.0f, 0.0f, 1.0f },
        {  0.0f,  0.0f, 1.0f, 1.0f },
    };

    XMVECTOR Determinant;
    XMMATRIX matInverse = XMMatrixInverse(&Determinant, *pProjection);

    XMVECTOR Points[6];
    for (INT i = 0; i < 6; i++)
    {
        Points[i] = XMVector4Transform(HomogenousPoints[i], matInverse);
    }

    pOut->Origin = XMFLOAT3(0.0f, 0.0f, 0.0f);
    pOut->Orientation = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);

    Points[0] = Points[0] * XMVectorReciprocal(XMVectorSplatZ(Points[0]));
    Points[1] = Points[1] * XMVectorReciprocal(XMVectorSplatZ(Points[1]));
    Points[2] = Points[2] * XMVectorReciprocal(XMVectorSplatZ(Points[2]));
    Points[3] = Points[3] * XMVectorReciprocal(XMVectorSplatZ(Points[3]));

    pOut->RightSlope = XMVectorGetX(Points[0]);
    pOut->LeftSlope = XMVectorGetX(Points[1]);
    pOut->TopSlope = XMVectorGetY(Points[2]);
    pOut->BottomSlope = XMVectorGetY(Points[3]);

    Points[4] = Points[4] * XMVectorReciprocal(XMVectorSplatW(Points[4]));
    Points[5] = Points[5] * XMVectorReciprocal(XMVectorSplatW(Points[5]));

    pOut->Near = XMVectorGetZ(Points[4]);
    pOut->Far = XMVectorGetZ(Points[5]);
}
















void ComputePlanesFromFrustum(Frustum const * pVolume, XMVECTOR * pPlane0, XMVECTOR * pPlane1, XMVECTOR * pPlane2, XMVECTOR * pPlane3, XMVECTOR * pPlane4, XMVECTOR * pPlane5)
{
    XMASSERT( pVolume );
    XMASSERT( pPlane0 );
    XMASSERT( pPlane1 );
    XMASSERT( pPlane2 );
    XMASSERT( pPlane3 );
    XMASSERT( pPlane4 );
    XMASSERT( pPlane5 );

    XMVECTOR Origin = XMLoadFloat3(&pVolume->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);

    XMVECTOR NearPlane = XMVectorSet(0.0f, 0.0f, -1.0f, pVolume->Near);
    XMVECTOR FarPlane = XMVectorSet(0.0f, 0.0f, 1.0f, -pVolume->Far);
    XMVECTOR right_p = XMVectorSet(1.0f, 0.0f, -pVolume->RightSlope, 0.0f);
    XMVECTOR left_p = XMVectorSet(-1.0f, 0.0f, pVolume->LeftSlope, 0.0f);
    XMVECTOR TopP = XMVectorSet(0.0f, 1.0f, -pVolume->TopSlope, 0.0f);
    XMVECTOR BottomPlane = XMVectorSet(0.0f, -1.0f, pVolume->BottomSlope, 0.0f);

    NearPlane = TransformPlane(NearPlane, Orientation, Origin);
    FarPlane = TransformPlane(FarPlane, Orientation, Origin);
    right_p = TransformPlane(right_p, Orientation, Origin);
    left_p = TransformPlane(left_p, Orientation, Origin);
    TopP = TransformPlane(TopP, Orientation, Origin);
    BottomPlane = TransformPlane(BottomPlane, Orientation, Origin);

    *pPlane0 = XMPlaneNormalize(NearPlane);
    *pPlane1 = XMPlaneNormalize(FarPlane);
    *pPlane2 = XMPlaneNormalize(right_p);
    *pPlane3 = XMPlaneNormalize(left_p);
    *pPlane4 = XMPlaneNormalize(TopP);
    *pPlane5 = XMPlaneNormalize(BottomPlane);
}








void TransformSphere(Sphere * pOut, Sphere const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation)
{
    XMASSERT( pOut );
    XMASSERT( pIn );
    XMASSERT( XMQuaternionIsUnit( Rotation ) );

    XMVECTOR Center = XMLoadFloat3(&pIn->Center);
    Center = XMVector3Rotate(Center * XMVectorReplicate(Scale), Rotation) + Translation;
    XMStoreFloat3(&pOut->Center, Center);
    pOut->Radius = pIn->Radius * Scale;
}
















void TransformAxisAlignedBox(AxisAlignedBox * pOut, AxisAlignedBox const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation)
{
    XMASSERT( pOut );
    XMASSERT( pIn );
    XMASSERT( XMQuaternionIsUnit( Rotation ) );

    XMVECTOR Center = XMLoadFloat3(&pIn->Center);
    XMVECTOR Extents = XMLoadFloat3(&pIn->Extents);
    XMVECTOR VectorScale = XMVectorReplicate(Scale);

    XMVECTOR Corner = Center + Extents * g_BoxOffset[0];
    Corner = XMVector3Rotate(Corner * VectorScale, Rotation) + Translation;
    XMVECTOR Min, Max;
    Min = Max = Corner;

    for (INT i = 1; i < 8; i++)
    {
        Corner = Center + Extents * g_BoxOffset[i];
        Corner = XMVector3Rotate(Corner * VectorScale, Rotation) + Translation;
        Min = XMVectorMin(Min, Corner);
        Max = XMVectorMax(Max, Corner);
    }

    XMStoreFloat3(&pOut->Center, (Min + Max) * 0.5f);
    XMStoreFloat3(&pOut->Extents, (Max - Min) * 0.5f);
}



























void TransformOrientedBox(OrientedBox * pOut, OrientedBox const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation)
{
    XMASSERT( pOut );
    XMASSERT( pIn );
    XMASSERT( XMQuaternionIsUnit( Rotation ) );

    XMVECTOR Center = XMLoadFloat3(&pIn->Center);
    XMVECTOR Extents = XMLoadFloat3(&pIn->Extents);
    XMVECTOR Orientation = XMLoadFloat4(&pIn->Orientation);


    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    Orientation = XMQuaternionMultiply(Orientation, Rotation);
    XMVECTOR VectorScale = XMVectorReplicate(Scale);
    Center = XMVector3Rotate(Center * VectorScale, Rotation) + Translation;
    Extents = Extents * VectorScale;

    XMStoreFloat3(&pOut->Center, Center);
    XMStoreFloat3(&pOut->Extents, Extents);
    XMStoreFloat4(&pOut->Orientation, Orientation);
}














void TransformFrustum(Frustum * pOut, Frustum const * pIn, FLOAT Scale, FXMVECTOR Rotation, FXMVECTOR Translation)
{
    XMASSERT( pOut );
    XMASSERT( pIn );
    XMASSERT( XMQuaternionIsUnit( Rotation ) );

    XMVECTOR Origin = XMLoadFloat3(&pIn->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pIn->Orientation);


    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    Orientation = XMQuaternionMultiply(Orientation, Rotation);
    Origin = XMVector3Rotate(Origin * XMVectorReplicate(Scale), Rotation) + Translation;

    XMStoreFloat3(&pOut->Origin, Origin);
    XMStoreFloat4(&pOut->Orientation, Orientation);

    pOut->Near = pIn->Near * Scale;
    pOut->Far = pIn->Far * Scale;
    pOut->RightSlope = pIn->RightSlope;
    pOut->LeftSlope = pIn->LeftSlope;
    pOut->TopSlope = pIn->TopSlope;
    pOut->BottomSlope = pIn->BottomSlope;
}















INT IntersectPointSphere(FXMVECTOR Point, Sphere const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolume->Radius);

    XMVECTOR DistanceSquared = XMVector3LengthSq(Point - Center);
    XMVECTOR RadiusSquared = Radius * Radius;

    return XMVector4LessOrEqual(DistanceSquared, RadiusSquared);
}






INT IntersectPointAxisAlignedBox(FXMVECTOR Point, AxisAlignedBox const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);

    return XMVector3InBounds(Point - Center, Extents);
}






INT IntersectPointOrientedBox(FXMVECTOR Point, OrientedBox const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);

    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMVECTOR TPoint = XMVector3InverseRotate(Point - Center, Orientation);
    return XMVector3InBounds(TPoint, Extents);
}









INT IntersectPointFrustum(FXMVECTOR Point, Frustum const * pVolume)
{
    static const XMVECTORU32 SelectW = { XM_SELECT_0, XM_SELECT_0, XM_SELECT_0, XM_SELECT_1 };
    static const XMVECTORU32 SelectZ = { XM_SELECT_0, XM_SELECT_0, XM_SELECT_1, XM_SELECT_0 };
    static const XMVECTOR BasePlanes[6] =
    {
        {  0.0f,  0.0f, -1.0f, 0.0f },
        {  0.0f,  0.0f,  1.0f, 0.0f },
        {  1.0f,  0.0f,  0.0f, 0.0f },
        { -1.0f,  0.0f,  0.0f, 0.0f },
        {  0.0f,  1.0f,  0.0f, 0.0f },
        {  0.0f, -1.0f,  0.0f, 0.0f },
    };

    XMASSERT( pVolume );

    XMVECTOR Planes[6];
    Planes[0] = XMVectorSelect(BasePlanes[0], XMVectorSplatX(XMLoadFloat(&pVolume->Near)), SelectW);
    Planes[1] = XMVectorSelect(BasePlanes[1], XMVectorSplatX(-XMLoadFloat(&pVolume->Far)), SelectW);
    Planes[2] = XMVectorSelect(BasePlanes[2], XMVectorSplatX(-XMLoadFloat(&pVolume->RightSlope)), SelectZ);
    Planes[3] = XMVectorSelect(BasePlanes[3], XMVectorSplatX(XMLoadFloat(&pVolume->LeftSlope)), SelectZ);
    Planes[4] = XMVectorSelect(BasePlanes[4], XMVectorSplatX(-XMLoadFloat(&pVolume->TopSlope)), SelectZ);
    Planes[5] = XMVectorSelect(BasePlanes[5], XMVectorSplatX(XMLoadFloat(&pVolume->BottomSlope)), SelectZ);

    XMVECTOR Origin = XMLoadFloat3(&pVolume->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);









    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMVECTOR TPoint = XMVector3InverseRotate(Point - Origin, Orientation);
    TPoint = XMVectorInsert(TPoint, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Zero = XMVectorZero();
    XMVECTOR Outside = Zero;
    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR Dot = XMVector4Dot(TPoint, Planes[i]);
        Outside = XMVectorOrInt(Outside, XMVectorGreater(Dot, Zero));
    }

    return XMVector4NotEqualInt(Outside, XMVectorTrueInt());
}
















INT IntersectRayTriangle(FXMVECTOR Origin, FXMVECTOR Direction, FXMVECTOR V0, CXMVECTOR V1, CXMVECTOR V2, FLOAT * pDist)
{
    static const XMVECTOR Epsilon = { 1e-20f, 1e-20f, 1e-20f, 1e-20f };

    XMASSERT( pDist );
    XMASSERT( XMVector3IsUnit( Direction ) );

    XMVECTOR Zero = XMVectorZero();

    XMVECTOR e1 = V1 - V0;
    XMVECTOR e2 = V2 - V0;

    XMVECTOR p = XMVector3Cross(Direction, e2);
    XMVECTOR det = XMVector3Dot(e1, p);

    XMVECTOR u, v, t, inv_det;

    if (XMVector3GreaterOrEqual(det, Epsilon))
    {
        XMVECTOR s = Origin - V0;
        u = XMVector3Dot(s, p);

        XMVECTOR NoIntersection = XMVectorLess(u, Zero);
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(u, det));

        XMVECTOR q = XMVector3Cross(s, e1);
        v = XMVector3Dot(Direction, q);

        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(v, Zero));
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(u + v, det));

        t = XMVector3Dot(e2, q);
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(t, Zero));

        if (XMVector4EqualInt(NoIntersection, XMVectorTrueInt()))
            return FALSE;
    }
    else if (XMVector3LessOrEqual(det, -Epsilon))
    {
        XMVECTOR s = Origin - V0;
        u = XMVector3Dot(s, p);

        XMVECTOR NoIntersection = XMVectorGreater(u, Zero);
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(u, det));

        XMVECTOR q = XMVector3Cross(s, e1);
        v = XMVector3Dot(Direction, q);

        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(v, Zero));
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(u + v, det));

        t = XMVector3Dot(e2, q);
        NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(t, Zero));

        if (XMVector4EqualInt(NoIntersection, XMVectorTrueInt()))
            return FALSE;
    }
    else
    {
        return FALSE;
    }

    inv_det = XMVectorReciprocal(det);
    t *= inv_det;
    XMStoreFloat(pDist, t);

    return TRUE;
}




































INT IntersectRaySphere(FXMVECTOR Origin, FXMVECTOR Direction, Sphere const * pVolume, FLOAT * pDist)
{
    XMASSERT( pVolume );
    XMASSERT( pDist );
    XMASSERT( XMVector3IsUnit( Direction ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolume->Radius);

    XMVECTOR l = Center - Origin;
    XMVECTOR s = XMVector3Dot(l, Direction);
    XMVECTOR l2 = XMVector3Dot(l, l);
    XMVECTOR r2 = Radius * Radius;

    XMVECTOR m2 = l2 - s * s;

    XMVECTOR NoIntersection;
    NoIntersection = XMVectorAndInt(XMVectorLess(s, XMVectorZero()), XMVectorGreater(l2, r2));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(m2, r2));

    XMVECTOR q = XMVectorSqrt(r2 - m2);
    XMVECTOR t1 = s - q;
    XMVECTOR t2 = s + q;

    XMVECTOR OriginInside = XMVectorLessOrEqual(l2, r2);
    XMVECTOR t = XMVectorSelect(t1, t2, OriginInside);

    if (XMVector4NotEqualInt(NoIntersection, XMVectorTrueInt()))
    {
        XMStoreFloat(pDist, t);
        return TRUE;
    }

    return FALSE;
}

















INT IntersectRayAxisAlignedBox(FXMVECTOR Origin, FXMVECTOR Direction, AxisAlignedBox const * pVolume, FLOAT * pDist)
{
    static const XMVECTOR Epsilon = { 1e-20f, 1e-20f, 1e-20f, 1e-20f };
    static const XMVECTOR FltMin = { -FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX };
    static const XMVECTOR FltMax = {  FLT_MAX,  FLT_MAX,  FLT_MAX,  FLT_MAX };

    XMASSERT( pVolume );
    XMASSERT( pDist );
    XMASSERT( XMVector3IsUnit( Direction ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);

    XMVECTOR Min = Center - Origin;
    XMVECTOR Max = Min;

    XMVECTOR unit_dir = Direction; XMVECTOR IsParallel = XMVectorLessOrEqual(XMVectorAbs(unit_dir), Epsilon);

    XMVECTOR RcpDir = XMVectorReciprocal(unit_dir);

    XMVECTOR t_first = (Max - Extents) * RcpDir;
    XMVECTOR tEnd = (Max + Extents) * RcpDir;

    XMVECTOR t_near = XMVectorSelect(XMVectorMin(t_first, tEnd), FltMin, IsParallel);
    XMVECTOR t_slab_max = XMVectorSelect(XMVectorMax(t_first, tEnd), FltMax, IsParallel);

    t_near = XMVectorMax(t_near, XMVectorSplatY(t_near));
    t_near = XMVectorMax(t_near, XMVectorSplatZ(t_near));

    t_slab_max = XMVectorMin(t_slab_max, XMVectorSplatY(t_slab_max));
    t_slab_max = XMVectorMin(t_slab_max, XMVectorSplatZ(t_slab_max));

    XMVECTOR NoIntersection = XMVectorGreater(XMVectorSplatX(t_near), XMVectorSplatX(t_slab_max));

    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(XMVectorSplatX(t_slab_max), XMVectorZero()));

    XMVECTOR ParallelOverlap = XMVectorInBounds(Max, Extents);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorAndCInt(IsParallel, ParallelOverlap));

    if (!XMVector3AnyTrue(NoIntersection))
    {
        XMStoreFloat(pDist, t_near);
        return TRUE;
    }

    return FALSE;
}




























INT IntersectRayOrientedBox(FXMVECTOR Origin, FXMVECTOR Direction, OrientedBox const * pVolume, FLOAT * pDist)
{
    static const XMVECTOR Epsilon = { 1e-20f, 1e-20f, 1e-20f, 1e-20f };
    static const XMVECTOR FltMin = { -FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX };
    static const XMVECTOR FltMax = {  FLT_MAX,  FLT_MAX,  FLT_MAX,  FLT_MAX };
    static const XMVECTORI32 SelectY = { XM_SELECT_0, XM_SELECT_1, XM_SELECT_0, XM_SELECT_0 };
    static const XMVECTORI32 SelectZ = { XM_SELECT_0, XM_SELECT_0, XM_SELECT_1, XM_SELECT_0 };

    XMASSERT( pVolume );
    XMASSERT( pDist );
    XMASSERT( XMVector3IsUnit( Direction ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);























    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMMATRIX R = XMMatrixRotationQuaternion(Orientation);

    XMVECTOR TOrigin = Center - Origin;

    XMVECTOR AxisDotOrigin = XMVector3Dot(R.r[0], TOrigin);
    AxisDotOrigin = XMVectorSelect(AxisDotOrigin, XMVector3Dot(R.r[1], TOrigin), SelectY);
    AxisDotOrigin = XMVectorSelect(AxisDotOrigin, XMVector3Dot(R.r[2], TOrigin), SelectZ);

    XMVECTOR AxisDotDirection = XMVector3Dot(R.r[0], Direction);
    AxisDotDirection = XMVectorSelect(AxisDotDirection, XMVector3Dot(R.r[1], Direction), SelectY);
    AxisDotDirection = XMVectorSelect(AxisDotDirection, XMVector3Dot(R.r[2], Direction), SelectZ);

    XMVECTOR IsParallel = XMVectorLessOrEqual(XMVectorAbs(AxisDotDirection), Epsilon);

    XMVECTOR InvAxisDotDirection = XMVectorReciprocal(AxisDotDirection);

    XMVECTOR t1 = (AxisDotOrigin - Extents) * InvAxisDotDirection;
    XMVECTOR t2 = (AxisDotOrigin + Extents) * InvAxisDotDirection;

    XMVECTOR t_min = XMVectorSelect(XMVectorMin(t1, t2), FltMin, IsParallel);
    XMVECTOR t_max = XMVectorSelect(XMVectorMax(t1, t2), FltMax, IsParallel);

    t_min = XMVectorMax(t_min, XMVectorSplatY(t_min));
    t_min = XMVectorMax(t_min, XMVectorSplatZ(t_min));

    t_max = XMVectorMin(t_max, XMVectorSplatY(t_max));
    t_max = XMVectorMin(t_max, XMVectorSplatZ(t_max));

    XMVECTOR NoIntersection = XMVectorGreater(XMVectorSplatX(t_min), XMVectorSplatX(t_max));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(XMVectorSplatX(t_max), XMVectorZero()));

    XMVECTOR ParallelOverlap = XMVectorInBounds(AxisDotOrigin, Extents);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorAndCInt(IsParallel, ParallelOverlap));

    if (!XMVector3AnyTrue(NoIntersection))
    {
        XMStoreFloat(pDist, t_min);
        return TRUE;
    }

    return FALSE;
}

















































INT IntersectTriangleTriangle(FXMVECTOR A0, FXMVECTOR A1, FXMVECTOR A2, CXMVECTOR B0, CXMVECTOR B1, CXMVECTOR B2)
{
    static const XMVECTOR Epsilon = { 1e-20f, 1e-20f, 1e-20f, 1e-20f };
    static const XMVECTORI32 SelectY = { XM_SELECT_0, XM_SELECT_1, XM_SELECT_0, XM_SELECT_0 };
    static const XMVECTORI32 SelectZ = { XM_SELECT_0, XM_SELECT_0, XM_SELECT_1, XM_SELECT_0 };
    static const XMVECTORI32 MaskX = { XM_SELECT_0, XM_SELECT_1, XM_SELECT_1, XM_SELECT_1 };
    static const XMVECTORI32 MaskY = { XM_SELECT_1, XM_SELECT_0, XM_SELECT_1, XM_SELECT_1 };
    static const XMVECTORI32 MaskZ = { XM_SELECT_1, XM_SELECT_1, XM_SELECT_0, XM_SELECT_1 };

    XMVECTOR Zero = XMVectorZero();

    XMVECTOR N1 = XMVector3Cross(A1 - A0, A2 - A0);
    XMASSERT( !XMVector3Equal( N1, Zero ) );

    XMVECTOR dist_b = XMVector3Dot(N1, B0 - A0);
    dist_b = XMVectorSelect(dist_b, XMVector3Dot(N1, B1 - A0), SelectY);
    dist_b = XMVectorSelect(dist_b, XMVector3Dot(N1, B2 - A0), SelectZ);

    static UINT CR_B_eps, CR_B_pos, CR_B_neg;
    XMVECTOR b_zero = XMVectorGreaterR(&CR_B_eps, Epsilon, XMVectorAbs(dist_b));
    dist_b = XMVectorSelect(dist_b, Zero, b_zero);

    XMVECTOR PosB = XMVectorGreaterR(&CR_B_pos, Zero, dist_b);
    XMVECTOR b_negative = XMVectorGreaterR(&CR_B_neg, dist_b, Zero);
    if (XMComparisonAllTrue(CR_B_pos) || XMComparisonAllTrue(CR_B_neg))
        return FALSE;

    XMVECTOR N2 = XMVector3Cross(B1 - B0, B2 - B0);










    XMASSERT( !XMVector3Equal( N2, Zero ) );

    XMVECTOR ADist = XMVector3Dot(N2, A0 - B0);
    ADist = XMVectorSelect(ADist, XMVector3Dot(N2, A1 - B0), SelectY);
    ADist = XMVectorSelect(ADist, XMVector3Dot(N2, A2 - B0), SelectZ);

    static UINT CR_A_eps, CR_A_pos, CR_A_neg;
    XMVECTOR EqualA = XMVectorGreaterR(&CR_A_eps, Epsilon, XMVectorAbs(dist_b));
    ADist = XMVectorSelect(ADist, Zero, EqualA);

    XMVECTOR a_pos = XMVectorGreaterR(&CR_A_pos, Zero, ADist);
    XMVECTOR NegA = XMVectorGreaterR(&CR_A_neg, ADist, Zero);
    if (XMComparisonAllTrue(CR_A_pos) || XMComparisonAllTrue(CR_A_neg))
        return FALSE;

    if (XMComparisonAllTrue(CR_A_eps) || XMComparisonAllTrue(CR_B_eps))
    {
        XMVECTOR Axis, MinB, MinA;

        Axis = XMVector3Cross(N1, A1 - A0);
        MinA = XMVector3Dot(Axis, A0);
        MinB = XMVector3Dot(B0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(B1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(B2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        Axis = XMVector3Cross(N1, A2 - A1);
        MinA = XMVector3Dot(Axis, A1);
        MinB = XMVector3Dot(B0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(B1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(B2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        Axis = XMVector3Cross(N1, A0 - A2);
        MinA = XMVector3Dot(Axis, A2);
        MinB = XMVector3Dot(B0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(B1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(B2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        Axis = XMVector3Cross(N2, B1 - B0);
        MinA = XMVector3Dot(Axis, B0);
        MinB = XMVector3Dot(A0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(A1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(A2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        Axis = XMVector3Cross(N2, B2 - B1);
        MinA = XMVector3Dot(Axis, B1);
        MinB = XMVector3Dot(A0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(A1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(A2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        Axis = XMVector3Cross(N2, B0 - B2);
        MinA = XMVector3Dot(Axis, B2);
        MinB = XMVector3Dot(A0, Axis);
        MinB = XMVectorMin(MinB, XMVector3Dot(A1, Axis));
        MinB = XMVectorMin(MinB, XMVector3Dot(A2, Axis));
        if (XMVector4GreaterOrEqual(MinB, MinA))
            return FALSE;

        return TRUE;
    }

    // PE first block: classifies A (PosA/NegA/EqualA) -> sets P0,P1,P2, InsideA
    XMVECTOR a_pos_or_zero = XMVectorOrInt(a_pos, EqualA);
    XMVECTOR not_pos_a = XMVectorOrInt(NegA, EqualA);
    XMVECTOR P_0, p1, v_a2;
    bool InsideA;
    if (XMVector3AllTrue(XMVectorSelect(not_pos_a, a_pos, MaskX)) ||
        XMVector3AllTrue(XMVectorSelect(NegA, a_pos_or_zero, MaskX)))
    {
        P_0 = A0; p1 = A1; v_a2 = A2; InsideA = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(a_pos_or_zero, NegA, MaskX)) ||
             XMVector3AllTrue(XMVectorSelect(a_pos, not_pos_a, MaskX)))
    {
        P_0 = A0; p1 = A2; v_a2 = A1; InsideA = false;
    }
    else if (XMVector3AllTrue(XMVectorSelect(not_pos_a, a_pos, MaskY)) ||
             XMVector3AllTrue(XMVectorSelect(NegA, a_pos_or_zero, MaskY)))
    {
        P_0 = A1; p1 = A2; v_a2 = A0; InsideA = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(a_pos_or_zero, NegA, MaskY)) ||
             XMVector3AllTrue(XMVectorSelect(a_pos, not_pos_a, MaskY)))
    {
        P_0 = A1; p1 = A0; v_a2 = A2; InsideA = false;
    }
    else if (XMVector3AllTrue(XMVectorSelect(not_pos_a, a_pos, MaskZ)) ||
             XMVector3AllTrue(XMVectorSelect(NegA, a_pos_or_zero, MaskZ)))
    {
        P_0 = A2; p1 = A0; v_a2 = A1; InsideA = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(a_pos_or_zero, NegA, MaskZ)) ||
             XMVector3AllTrue(XMVectorSelect(a_pos, not_pos_a, MaskZ)))
    {
        P_0 = A2; p1 = A1; v_a2 = A0; InsideA = false;
    }
    else
    {
















































        XMASSERT( FALSE );
        return FALSE;
    }

    // PE second block: classifies B (PosB/NegB/EqualB) -> sets Q0,Q1,Q2, InsideB
    XMVECTOR B_ge = XMVectorOrInt(PosB, b_zero);
    XMVECTOR le_b = XMVectorOrInt(b_negative, b_zero);
    XMVECTOR v_b0, QB1, tri_b2;
    bool inside_b;
    if (XMVector3AllTrue(XMVectorSelect(le_b, PosB, MaskX)) ||
        XMVector3AllTrue(XMVectorSelect(b_negative, B_ge, MaskX)))
    {
        v_b0 = B0; QB1 = B1; tri_b2 = B2; inside_b = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(B_ge, b_negative, MaskX)) ||
             XMVector3AllTrue(XMVectorSelect(PosB, le_b, MaskX)))
    {
        v_b0 = B0; QB1 = B2; tri_b2 = B1; inside_b = false;
    }
    else if (XMVector3AllTrue(XMVectorSelect(le_b, PosB, MaskY)) ||
             XMVector3AllTrue(XMVectorSelect(b_negative, B_ge, MaskY)))
    {
        v_b0 = B1; QB1 = B2; tri_b2 = B0; inside_b = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(B_ge, b_negative, MaskY)) ||
             XMVector3AllTrue(XMVectorSelect(PosB, le_b, MaskY)))
    {
        v_b0 = B1; QB1 = B0; tri_b2 = B2; inside_b = false;
    }
    else if (XMVector3AllTrue(XMVectorSelect(le_b, PosB, MaskZ)) ||
             XMVector3AllTrue(XMVectorSelect(b_negative, B_ge, MaskZ)))
    {
        v_b0 = B2; QB1 = B0; tri_b2 = B1; inside_b = true;
    }
    else if (XMVector3AllTrue(XMVectorSelect(B_ge, b_negative, MaskZ)) ||
             XMVector3AllTrue(XMVectorSelect(PosB, le_b, MaskZ)))
    {
        v_b0 = B2; QB1 = B1; tri_b2 = B0; inside_b = false;
    }
    else
    {













        XMASSERT( FALSE );
        return FALSE;
    }

    XMVECTOR Edge0, sep1;
    if (InsideA ^ inside_b) { Edge0 = v_b0 - P_0; sep1 = P_0 - v_b0; }
    else { Edge0 = P_0 - v_b0; sep1 = v_b0 - P_0; }
    XMVECTOR cross0 = XMVector3Dot(Edge0, XMVector3Cross(tri_b2 - v_b0, v_a2 - P_0));
    if (XMVector4Greater(cross0, Zero)) return FALSE;
    XMVECTOR c1 = XMVector3Dot(sep1, XMVector3Cross(QB1 - v_b0, p1 - P_0));
    if (XMVector4Greater(c1, Zero)) return FALSE;
    return TRUE;






}
















INT IntersectTriangleSphere(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, Sphere const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolume->Radius);

    XMVECTOR N = XMVector3Normalize(XMVector3Cross(V1 - V0, V2 - V0));




    XMASSERT( !XMVector3Equal( N, XMVectorZero() ) );

    XMVECTOR Dist = XMVector3Dot(Center - V0, N);

    XMVECTOR NoIntersection = XMVectorLess(Dist, -Radius);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(Dist, Radius));

    XMVECTOR Point = Center - N * Dist;
    XMVECTOR Inside = PointOnPlaneInsideTriangle(Point, V0, V1, V2);

    XMVECTOR RadiusSq = Radius * Radius;

    Point = PointOnLineSegmentNearestPoint(V0, V1, Center);
    Inside = XMVectorOrInt(Inside, XMVectorLessOrEqual(XMVector3LengthSq(Center - Point), RadiusSq));
    Point = PointOnLineSegmentNearestPoint(V1, V2, Center);
    Inside = XMVectorOrInt(Inside, XMVectorLessOrEqual(XMVector3LengthSq(Center - Point), RadiusSq));
    Point = PointOnLineSegmentNearestPoint(V2, V0, Center);
    Inside = XMVectorOrInt(Inside, XMVectorLessOrEqual(XMVector3LengthSq(Center - Point), RadiusSq));

    return XMVector4EqualInt(XMVectorAndCInt(Inside, NoIntersection), XMVectorTrueInt());
}






















INT IntersectTriangleAxisAlignedBox(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, AxisAlignedBox const * pVolume)
{
    static const XMVECTORI32 Permute0W1Z0Y0X = { XM_PERMUTE_0W, XM_PERMUTE_1Z, XM_PERMUTE_0Y, XM_PERMUTE_0X };
    static const XMVECTORI32 Permute0Z0W1X0Y = { XM_PERMUTE_0Z, XM_PERMUTE_0W, XM_PERMUTE_1X, XM_PERMUTE_0Y };
    static const XMVECTORI32 Permute1Y0X0W0Z = { XM_PERMUTE_1Y, XM_PERMUTE_0X, XM_PERMUTE_0W, XM_PERMUTE_0Z };

    XMASSERT( pVolume );

    XMVECTOR Zero = XMVectorZero();

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);

    XMVECTOR BoxMin = Center - Extents;
    XMVECTOR BoxMax = Center + Extents;

    XMVECTOR TriMin = XMVectorMin(XMVectorMin(V0, V1), V2);
    XMVECTOR TriMax = XMVectorMax(XMVectorMax(V0, V1), V2);

    XMVECTOR Disjoint = XMVectorOrInt(XMVectorGreater(TriMin, BoxMax), XMVectorGreater(BoxMin, TriMax));
    if (XMVector3AnyTrue(Disjoint))
        return FALSE;

    XMVECTOR Normal = XMVector3Cross(V1 - V0, V2 - V0);
    XMVECTOR dot = XMVector3Dot(Normal, V0);




















    XMASSERT( !XMVector3Equal( Normal, Zero ) );

    XMVECTOR dir_mask = XMVectorGreater(Normal, Zero);
    XMVECTOR MinCorner = XMVectorSelect(BoxMax, BoxMin, dir_mask);
    XMVECTOR MaxCorner = XMVectorSelect(BoxMin, BoxMax, dir_mask);

    XMVECTOR MinDist = XMVector3Dot(MinCorner, Normal);
    XMVECTOR MaxDist = XMVector3Dot(MaxCorner, Normal);

    XMVECTOR NoIntersection = XMVectorGreater(MinDist, dot); NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(MaxDist, dot));

    XMVECTOR TV0 = V0 - Center;
    XMVECTOR v1 = V1 - Center;
    XMVECTOR TV2 = V2 - Center;

    XMVECTOR e0 = v1 - TV0;
    XMVECTOR e1 = TV2 - v1;
    XMVECTOR e2 = TV0 - TV2;

    e0 = XMVectorInsert(e0, Zero, 0, 0, 0, 0, 1);
    e1 = XMVectorInsert(e1, Zero, 0, 0, 0, 0, 1);
    e2 = XMVectorInsert(e2, Zero, 0, 0, 0, 0, 1);

    XMVECTOR Axis, p0, p1, p2, p_min, proj_max, Radius;

    // Cross product of (1, 0, 0) with e0, e1, e2
    Axis = XMVectorPermute(e0, -e0, Permute0W1Z0Y0X);
    p0 = XMVector3Dot(TV0, Axis); p2 = XMVector3Dot(TV2, Axis);
    p_min = XMVectorMin(p0, p2); proj_max = XMVectorMax(p0, p2);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e1, -e1, Permute0W1Z0Y0X);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e2, -e2, Permute0W1Z0Y0X);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    // Cross product of (0, 1, 0) with e0, e1, e2
    Axis = XMVectorPermute(e0, -e0, Permute0Z0W1X0Y);
    p0 = XMVector3Dot(TV0, Axis); p2 = XMVector3Dot(TV2, Axis);
    p_min = XMVectorMin(p0, p2); proj_max = XMVectorMax(p0, p2);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e1, -e1, Permute0Z0W1X0Y);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e2, -e2, Permute0Z0W1X0Y);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    // Cross product of (0, 0, 1) with e0, e1, e2
    Axis = XMVectorPermute(e0, -e0, Permute1Y0X0W0Z);
    p0 = XMVector3Dot(TV0, Axis); p2 = XMVector3Dot(TV2, Axis);
    p_min = XMVectorMin(p0, p2); proj_max = XMVectorMax(p0, p2);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e1, -e1, Permute1Y0X0W0Z);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    Axis = XMVectorPermute(e2, -e2, Permute1Y0X0W0Z);
    p0 = XMVector3Dot(TV0, Axis); p1 = XMVector3Dot(v1, Axis);
    p_min = XMVectorMin(p0, p1); proj_max = XMVectorMax(p0, p1);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Axis));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(p_min, Radius));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorLess(proj_max, -Radius));

    return XMVector4NotEqualInt(NoIntersection, XMVectorTrueInt());
}















































INT IntersectTriangleOrientedBox(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, OrientedBox const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);


    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMVECTOR TV0 = XMVector3InverseRotate(V0 - Center, Orientation);
    XMVECTOR TV1 = XMVector3InverseRotate(V1 - Center, Orientation);
    XMVECTOR TV2 = XMVector3InverseRotate(V2 - Center, Orientation);

    AxisAlignedBox Box;
    Box.Center = XMFLOAT3(0.0f, 0.0f, 0.0f);
    Box.Extents = pVolume->Extents;

    return IntersectTriangleAxisAlignedBox(TV0, TV1, TV2, &Box);
}






INT IntersectSphereSphere(Sphere const * pVolumeA, Sphere const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR CenterA = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR RadiusA = XMVectorReplicatePtr(&pVolumeA->Radius);

    XMVECTOR CenterB = XMLoadFloat3(&pVolumeB->Center);
    XMVECTOR RadiusB = XMVectorReplicatePtr(&pVolumeB->Radius);

    XMVECTOR Delta = CenterB - CenterA;
    XMVECTOR DistanceSquared = XMVector3LengthSq(Delta);
    XMVECTOR RadiusSquared = RadiusA + RadiusB;
    RadiusSquared = RadiusSquared * RadiusSquared;

    return XMVector4LessOrEqual(DistanceSquared, RadiusSquared);
}









INT IntersectSphereAxisAlignedBox(Sphere const * pVolumeA, AxisAlignedBox const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR SphereCenter = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR SphereRadius = XMVectorReplicatePtr(&pVolumeA->Radius);

    XMVECTOR BoxCenter = XMLoadFloat3(&pVolumeB->Center);
    XMVECTOR BoxExtents = XMLoadFloat3(&pVolumeB->Extents);

    XMVECTOR BoxMin = BoxCenter - BoxExtents;
    XMVECTOR BoxMax = BoxCenter + BoxExtents;

    XMVECTOR d = XMVectorZero();
    XMVECTOR min_bound = XMVectorLess(SphereCenter, BoxMin);
    XMVECTOR max_gap = XMVectorGreater(SphereCenter, BoxMax);
    XMVECTOR min_dist = SphereCenter - BoxMin; XMVECTOR MaxDelta = SphereCenter - BoxMax;
    d = XMVectorSelect(d, min_dist, min_bound); d = XMVectorSelect(d, MaxDelta, max_gap);
    XMVECTOR dist_gap = XMVector3Dot(d, d);

    return XMVector4LessOrEqual(dist_gap, XMVectorMultiply(SphereRadius, SphereRadius));

}

















INT IntersectSphereOrientedBox(Sphere const * pVolumeA, OrientedBox const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR SphereCenter = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR SphereRadius = XMVectorReplicatePtr(&pVolumeA->Radius);

    XMVECTOR BoxCenter = XMLoadFloat3(&pVolumeB->Center);
    XMVECTOR BoxExtents = XMLoadFloat3(&pVolumeB->Extents);
    XMVECTOR BoxOrientation = XMLoadFloat4(&pVolumeB->Orientation);

    XMASSERT( XMQuaternionIsUnit( BoxOrientation ) );

    SphereCenter = XMVector3InverseRotate(SphereCenter - BoxCenter, BoxOrientation);

    XMVECTOR d = XMVectorZero();
    XMVECTOR min_bound = XMVectorLess(SphereCenter, -BoxExtents);
    XMVECTOR max_gap = XMVectorGreater(SphereCenter, BoxExtents);

    XMVECTOR min_dist = SphereCenter + BoxExtents;
    XMVECTOR MaxDelta = SphereCenter - BoxExtents;
    d = XMVectorSelect(d, min_dist, min_bound);
    d = XMVectorSelect(d, MaxDelta, max_gap);

    XMVECTOR dist_gap = XMVector3Dot(d, d);


    return XMVector4LessOrEqual(dist_gap, XMVectorMultiply(SphereRadius, SphereRadius));
}
















INT IntersectAxisAlignedBoxAxisAlignedBox(AxisAlignedBox const * pVolumeA, AxisAlignedBox const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR CenterA = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR ExtentsA = XMLoadFloat3(&pVolumeA->Extents);

    XMVECTOR CenterB = XMLoadFloat3(&pVolumeB->Center);
    XMVECTOR ExtentsB = XMLoadFloat3(&pVolumeB->Extents);

    XMVECTOR MinA = CenterA - ExtentsA;
    XMVECTOR MaxA = CenterA + ExtentsA;

    XMVECTOR MinB = CenterB - ExtentsB;
    XMVECTOR MaxB = CenterB + ExtentsB;

    XMVECTOR Disjoint = XMVectorOrInt(XMVectorGreater(MinA, MaxB), XMVectorGreater(MinB, MaxA));
    return !XMVector3AnyTrue(Disjoint);
}






INT IntersectAxisAlignedBoxOrientedBox(AxisAlignedBox const * pVolumeA, OrientedBox const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    OrientedBox boxA;
    boxA.Center = pVolumeA->Center;
    boxA.Extents = pVolumeA->Extents;
    boxA.Orientation.x = 0.0f;
    boxA.Orientation.y = 0.0f;
    boxA.Orientation.z = 0.0f;
    boxA.Orientation.w = 1.0f;

    return IntersectOrientedBoxOrientedBox(&boxA, pVolumeB);
}



























INT IntersectOrientedBoxOrientedBox(OrientedBox const * pVolumeA, OrientedBox const * pVolumeB)
{
    static const XMVECTORI32 Permute0W1Z0Y0X = { XM_PERMUTE_0W, XM_PERMUTE_1Z, XM_PERMUTE_0Y, XM_PERMUTE_0X };
    static const XMVECTORI32 Permute0W0Z0Y0X = { XM_PERMUTE_0W, XM_PERMUTE_0Z, XM_PERMUTE_0Y, XM_PERMUTE_0X };
    static const XMVECTORI32 Permute0Z0W0X0Y = { XM_PERMUTE_0Z, XM_PERMUTE_0W, XM_PERMUTE_0X, XM_PERMUTE_0Y };
    static const XMVECTORI32 Permute0Y0X0W0Z = { XM_PERMUTE_0Y, XM_PERMUTE_0X, XM_PERMUTE_0W, XM_PERMUTE_0Z };
    static const XMVECTORI32 Permute0Z0W1X0Y = { XM_PERMUTE_0Z, XM_PERMUTE_0W, XM_PERMUTE_1X, XM_PERMUTE_0Y };
    static const XMVECTORI32 Permute1Y0X0W0Z = { XM_PERMUTE_1Y, XM_PERMUTE_0X, XM_PERMUTE_0W, XM_PERMUTE_0Z };

    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR A_quat = XMLoadFloat4(&pVolumeA->Orientation);
    XMVECTOR B_quat = XMLoadFloat4(&pVolumeB->Orientation);


    XMASSERT( XMQuaternionIsUnit( A_quat ) );
    XMASSERT( XMQuaternionIsUnit( B_quat ) );

    XMVECTOR Q = XMQuaternionMultiply(A_quat, XMQuaternionConjugate(B_quat));
    XMMATRIX R = XMMatrixRotationQuaternion(Q);

    XMVECTOR a_pos = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR PosB = XMLoadFloat3(&pVolumeB->Center);
    XMVECTOR Translation = XMVector3InverseRotate(PosB - a_pos, A_quat);

    XMVECTOR h_A = XMLoadFloat3(&pVolumeA->Extents);
    XMVECTOR ext_B = XMLoadFloat3(&pVolumeB->Extents);

    XMVECTOR R0 = R.r[0];
    XMVECTOR R1 = R.r[1];
    XMVECTOR R2 = R.r[2];

    R = XMMatrixTranspose(R);

    XMVECTOR B0 = R.r[0]; XMVECTOR RT1 = R.r[1]; XMVECTOR c2 = R.r[2];
    XMVECTOR AbsR0 = XMVectorAbs(R0);
    XMVECTOR R1Abs = XMVectorAbs(R1); XMVECTOR abs_basis_z = XMVectorAbs(R2);

    XMVECTOR ar0t = XMVectorAbs(B0);
    XMVECTOR col1_abs = XMVectorAbs(RT1);
    XMVECTOR ar2t = XMVectorAbs(c2);

    XMVECTOR NoIntersection;
    XMVECTOR DA, d_B, d;

    // A.x
    d = XMVectorSplatX(Translation);
    DA = XMVectorSplatX(h_A);
    d_B = XMVector3Dot(ext_B, AbsR0);
    NoIntersection = XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B));

    // A.y
    d = XMVectorSplatY(Translation);
    DA = XMVectorSplatY(h_A);
    d_B = XMVector3Dot(ext_B, R1Abs);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // A.z
    d = XMVectorSplatZ(Translation);
    DA = XMVectorSplatZ(h_A);
    d_B = XMVector3Dot(ext_B, abs_basis_z);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // B.x
    d = XMVector3Dot(Translation, B0);
    DA = XMVector3Dot(h_A, ar0t);
    d_B = XMVectorSplatX(ext_B);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // B.y
    d = XMVector3Dot(Translation, RT1);
    DA = XMVector3Dot(h_A, col1_abs);
    d_B = XMVectorSplatY(ext_B);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // B.z
    d = XMVector3Dot(Translation, c2);
    DA = XMVector3Dot(h_A, ar2t);
    d_B = XMVectorSplatZ(ext_B);
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // A.x x B.0
    d = XMVector3Dot(Translation, XMVectorPermute(B0, -B0, Permute0W1Z0Y0X));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar0t, ar0t, Permute0W0Z0Y0X));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(AbsR0, AbsR0, Permute0W0Z0Y0X));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.x x B.1
    d = XMVector3Dot(Translation, XMVectorPermute(RT1, -RT1, Permute0W1Z0Y0X));
    DA = XMVector3Dot(h_A, XMVectorPermute(col1_abs, col1_abs, Permute0W0Z0Y0X));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(AbsR0, AbsR0, Permute0Z0W0X0Y));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.x x B.2
    d = XMVector3Dot(Translation, XMVectorPermute(c2, -c2, Permute0W1Z0Y0X));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar2t, ar2t, Permute0W0Z0Y0X));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(AbsR0, AbsR0, Permute0Y0X0W0Z));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // A.y x B.0
    d = XMVector3Dot(Translation, XMVectorPermute(B0, -B0, Permute0Z0W1X0Y));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar0t, ar0t, Permute0Z0W0X0Y));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(R1Abs, R1Abs, Permute0W0Z0Y0X));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.y x B.1
    d = XMVector3Dot(Translation, XMVectorPermute(RT1, -RT1, Permute0Z0W1X0Y));
    DA = XMVector3Dot(h_A, XMVectorPermute(col1_abs, col1_abs, Permute0Z0W0X0Y));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(R1Abs, R1Abs, Permute0Z0W0X0Y));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.y x B.2
    d = XMVector3Dot(Translation, XMVectorPermute(c2, -c2, Permute0Z0W1X0Y));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar2t, ar2t, Permute0Z0W0X0Y));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(R1Abs, R1Abs, Permute0Y0X0W0Z));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    // A.z x B.0
    d = XMVector3Dot(Translation, XMVectorPermute(B0, -B0, Permute1Y0X0W0Z));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar0t, ar0t, Permute0Y0X0W0Z));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(abs_basis_z, abs_basis_z, Permute0W0Z0Y0X));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.z x B.1
    d = XMVector3Dot(Translation, XMVectorPermute(RT1, -RT1, Permute1Y0X0W0Z));
    DA = XMVector3Dot(h_A, XMVectorPermute(col1_abs, col1_abs, Permute0Y0X0W0Z));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(abs_basis_z, abs_basis_z, Permute0Z0W0X0Y));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));
    // A.z x B.2
    d = XMVector3Dot(Translation, XMVectorPermute(c2, -c2, Permute1Y0X0W0Z));
    DA = XMVector3Dot(h_A, XMVectorPermute(ar2t, ar2t, Permute0Y0X0W0Z));
    d_B = XMVector3Dot(ext_B, XMVectorPermute(abs_basis_z, abs_basis_z, Permute0Y0X0W0Z));
    NoIntersection = XMVectorOrInt(NoIntersection, XMVectorGreater(XMVectorAbs(d), XMVectorAdd(DA, d_B)));

    return XMVector4NotEqualInt(NoIntersection, XMVectorTrueInt());
}






















































































INT IntersectTriangleFrustum(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, Frustum const * pVolume)
{
    XMASSERT( pVolume );

    XMVECTOR Planes[6];
    Planes[0] = XMVectorSet(0.0f, 0.0f, -1.0f, -pVolume->Near);
    Planes[1] = XMVectorSet(0.0f, 0.0f, 1.0f, pVolume->Far);
    Planes[2] = XMVectorSet(1.0f, 0.0f, -pVolume->RightSlope, 0.0f);
    Planes[3] = XMVectorSet(-1.0f, 0.0f, pVolume->LeftSlope, 0.0f);
    Planes[4] = XMVectorSet(0.0f, 1.0f, -pVolume->TopSlope, 0.0f);
    Planes[5] = XMVectorSet(0.0f, -1.0f, pVolume->BottomSlope, 0.0f);

    XMVECTOR Origin = XMLoadFloat3(&pVolume->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);



    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMVECTOR T0 = XMVector3InverseRotate(V0 - Origin, Orientation);
    XMVECTOR TV1 = XMVector3InverseRotate(V1 - Origin, Orientation);
    XMVECTOR TV2 = XMVector3InverseRotate(V2 - Origin, Orientation);

    XMVECTOR Outside = XMVectorFalseInt();
    XMVECTOR InsideAll = XMVectorTrueInt();

    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR d0 = XMVector3Dot(T0, Planes[i]);
        XMVECTOR Dot1 = XMVector3Dot(TV1, Planes[i]);
        XMVECTOR d2 = XMVector3Dot(TV2, Planes[i]);

        XMVECTOR tri_min = XMVectorMin(d0, Dot1); tri_min = XMVectorMin(tri_min, d2);
        XMVECTOR Max = XMVectorMax(d0, Dot1); Max = XMVectorMax(Max, d2);

        XMVECTOR dist = XMVectorSplatW(Planes[i]);

        Outside = XMVectorOrInt(Outside, XMVectorGreater(tri_min, dist));
        InsideAll = XMVectorAndInt(InsideAll, XMVectorLessOrEqual(Max, dist));
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(InsideAll, XMVectorTrueInt()))
        return 2;

    // Test triangle normal
    XMVECTOR RightTop = XMVectorSet(pVolume->RightSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottom = XMVectorSet(pVolume->RightSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTop = XMVectorSet(pVolume->LeftSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottom = XMVectorSet(pVolume->LeftSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR Near = XMVectorReplicatePtr(&pVolume->Near);
    XMVECTOR Far = XMVectorReplicatePtr(&pVolume->Far);

    XMVECTOR f_corners[8];
    f_corners[0] = RightTop * Near;
    f_corners[1] = RightBottom * Near;
    f_corners[2] = LeftTop * Near;
    f_corners[3] = LeftBottom * Near;
    f_corners[4] = RightTop * Far;
    f_corners[5] = RightBottom * Far;
    f_corners[6] = LeftTop * Far;
    f_corners[7] = LeftBottom * Far;

    XMVECTOR Normal = XMVector3Cross(V1 - V0, V2 - V0);
    XMVECTOR normal_dist = XMVector3Dot(Normal, V0);

    XMVECTOR Max = XMVector3Dot(f_corners[0], Normal);
    XMVECTOR proj_min = Max;
    for (INT i = 1; i < 8; i++)
    {
        XMVECTOR Temp = XMVector3Dot(f_corners[i], Normal);
        proj_min = XMVectorMin(proj_min, Temp);
        Max = XMVectorMax(Max, Temp);
    }

    Outside = XMVectorOrInt(XMVectorGreater(proj_min, normal_dist), XMVectorLess(Max, normal_dist));
    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    // Test edge cross products
    XMVECTOR tri_sides[3] = { V1 - V0, V2 - V1, V0 - V2 };
    XMVECTOR cone_edges[6];
    cone_edges[0] = RightTop;
    cone_edges[1] = RightBottom;
    cone_edges[2] = LeftTop;
    cone_edges[3] = LeftBottom;
    cone_edges[4] = RightTop - LeftTop;
    cone_edges[5] = LeftBottom - LeftTop;

    for (INT i = 0; i < 3; i++)
    {
        for (INT j = 0; j < 6; j++)
        {
            XMVECTOR Axis = XMVector3Cross(tri_sides[i], cone_edges[j]);
            XMVECTOR t0 = XMVector3Dot(V0, Axis);
            XMVECTOR dot_v1 = XMVector3Dot(V1, Axis);
            XMVECTOR t2 = XMVector3Dot(V2, Axis);
            XMVECTOR MinT = XMVectorMin(t0, dot_v1); MinT = XMVectorMin(MinT, t2);
            XMVECTOR tri_max = XMVectorMax(t0, dot_v1); tri_max = XMVectorMax(tri_max, t2);

            XMVECTOR min_f;
            XMVECTOR MaxF = XMVector3Dot(Axis, f_corners[0]);
            min_f = MaxF;
            for (INT k = 1; k < 8; k++)
            {
                XMVECTOR Temp = XMVector3Dot(Axis, f_corners[k]);
                min_f = XMVectorMin(min_f, Temp);
                MaxF = XMVectorMax(MaxF, Temp);
            }

            Outside = XMVectorOrInt(Outside, XMVectorGreater(MinT, MaxF));
            Outside = XMVectorOrInt(Outside, XMVectorGreater(min_f, tri_max));
        }
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    return 1;
}







































INT IntersectSphereFrustum(Sphere const * pVolumeA, Frustum const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR Zero = XMVectorZero();

    XMVECTOR Planes[6];
    Planes[0] = XMVectorSet(0.0f, 0.0f, -1.0f, pVolumeB->Near);
    Planes[1] = XMVectorSet(0.0f, 0.0f, 1.0f, -pVolumeB->Far);
    Planes[2] = XMVectorSet(1.0f, 0.0f, -pVolumeB->RightSlope, 0.0f);
    Planes[3] = XMVectorSet(-1.0f, 0.0f, pVolumeB->LeftSlope, 0.0f);
    Planes[4] = XMVectorSet(0.0f, 1.0f, -pVolumeB->TopSlope, 0.0f);
    Planes[5] = XMVectorSet(0.0f, -1.0f, pVolumeB->BottomSlope, 0.0f);

    Planes[2] = XMVector3Normalize(Planes[2]);
    Planes[3] = XMVector3Normalize(Planes[3]);
    Planes[4] = XMVector3Normalize(Planes[4]);
    Planes[5] = XMVector3Normalize(Planes[5]);

    XMVECTOR Origin = XMLoadFloat3(&pVolumeB->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolumeB->Orientation);




    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    XMVECTOR Center = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolumeA->Radius);

    Center = XMVector3InverseRotate(Center - Origin, Orientation);
    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Outside = XMVectorFalseInt();
    XMVECTOR InsideAll = XMVectorTrueInt();
    XMVECTOR CenterInsideAll = XMVectorTrueInt();
    XMVECTOR Dist[6];

    for (INT i = 0; i < 6; i++)
    {
        Dist[i] = XMVector4Dot(Center, Planes[i]);
        Outside = XMVectorOrInt(Outside, XMVectorGreater(Dist[i], Radius));
        InsideAll = XMVectorAndInt(InsideAll, XMVectorLessOrEqual(Dist[i], -Radius));
        CenterInsideAll = XMVectorAndInt(CenterInsideAll, XMVectorLessOrEqual(Dist[i], Zero));
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(InsideAll, XMVectorTrueInt()))
        return 2;

    if (XMVector4EqualInt(CenterInsideAll, XMVectorTrueInt()))
        return 1;

    static const INT PlaneNeighbors[6][4] =
    {
        { 2, 3, 4, 5 },
        { 2, 3, 4, 5 },
        { 0, 1, 4, 5 },
        { 0, 1, 4, 5 },
        { 0, 1, 2, 3 },
        { 0, 1, 2, 3 },
    };

    XMVECTOR Intersects = XMVectorFalseInt();
    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR ClosestPoint = Center - Planes[i] * Dist[i];
        ClosestPoint = XMVectorInsert(ClosestPoint, XMVectorSplatOne(), 0, 0, 0, 0, 1);

        XMVECTOR inside_quad = XMVectorTrueInt();
        for (INT j = 0; j < 4; j++)
        {
            INT idx = PlaneNeighbors[i][j];
            inside_quad = XMVectorAndInt(inside_quad, XMVectorLessOrEqual(XMVector4Dot(ClosestPoint, Planes[idx]), Zero));
        }

        Intersects = XMVectorOrInt(Intersects, XMVectorAndInt(XMVectorGreater(Dist[i], Zero), inside_quad));
    }

    if (XMVector4EqualInt(Intersects, XMVectorTrueInt()))
        return 1;

    XMVECTOR RightTop = XMVectorSet(pVolumeB->RightSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottom = XMVectorSet(pVolumeB->RightSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTop = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottom = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR Near = XMVectorReplicatePtr(&pVolumeB->Near);
    XMVECTOR Far = XMVectorReplicatePtr(&pVolumeB->Far);

    XMVECTOR Corners[8];
    Corners[0] = RightTop * Near;
    Corners[1] = RightBottom * Near;
    Corners[2] = LeftTop * Near;
    Corners[3] = LeftBottom * Near;
    Corners[4] = RightTop * Far;
    Corners[5] = RightBottom * Far;
    Corners[6] = LeftTop * Far;
    Corners[7] = LeftBottom * Far;

    static const INT EdgeIndices[12][2] =
    {
        { 0, 1 }, { 2, 3 }, { 0, 2 }, { 1, 3 },
        { 4, 5 }, { 6, 7 }, { 4, 6 }, { 5, 7 },
        { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 },
    };

    XMVECTOR RadiusSq = Radius * Radius;
    for (INT i = 0; i < 12; i++)
    {
        INT pt_a = EdgeIndices[i][0];
        INT pt_b = EdgeIndices[i][1];
        XMVECTOR Point = PointOnLineSegmentNearestPoint(Corners[pt_a], Corners[pt_b], Center);
        XMVECTOR Difference = Center - Point;
        XMVECTOR d2 = XMVector3Dot(Difference, Difference);
        Intersects = XMVectorOrInt(Intersects, XMVectorLessOrEqual(d2, RadiusSq));
    }

    if (XMVector4EqualInt(Intersects, XMVectorTrueInt()))
        return 1;

    return 0;
}


























































INT IntersectAxisAlignedBoxFrustum(AxisAlignedBox const * pVolumeA, Frustum const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    OrientedBox boxA;
    boxA.Center = pVolumeA->Center;
    boxA.Extents = pVolumeA->Extents;
    boxA.Orientation.x = 0.0f;
    boxA.Orientation.y = 0.0f;
    boxA.Orientation.z = 0.0f;
    boxA.Orientation.w = 1.0f;

    return IntersectOrientedBoxFrustum(&boxA, pVolumeB);
}







INT IntersectOrientedBoxFrustum(OrientedBox const * pVolumeA, Frustum const * pVolumeB)
{
    static const XMVECTORI32 SelectY = { XM_SELECT_0, XM_SELECT_1, XM_SELECT_0, XM_SELECT_0 };
    static const XMVECTORI32 SelectZ = { XM_SELECT_0, XM_SELECT_0, XM_SELECT_1, XM_SELECT_0 };

    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR Zero = XMVectorZero();

    XMVECTOR Planes[6];
    Planes[0] = XMVectorSet(0.0f, 0.0f, -1.0f, pVolumeB->Near);
    Planes[1] = XMVectorSet(0.0f, 0.0f, 1.0f, -pVolumeB->Far);
    Planes[2] = XMVectorSet(1.0f, 0.0f, -pVolumeB->RightSlope, 0.0f);
    Planes[3] = XMVectorSet(-1.0f, 0.0f, pVolumeB->LeftSlope, 0.0f);
    Planes[4] = XMVectorSet(0.0f, 1.0f, -pVolumeB->TopSlope, 0.0f);
    Planes[5] = XMVectorSet(0.0f, -1.0f, pVolumeB->BottomSlope, 0.0f);

    XMVECTOR Origin = XMLoadFloat3(&pVolumeB->Origin);
    XMVECTOR FrustumOrientation = XMLoadFloat4(&pVolumeB->Orientation);












    XMASSERT( XMQuaternionIsUnit( FrustumOrientation ) );

    XMVECTOR Center = XMLoadFloat3(&pVolumeA->Center);
    XMVECTOR BoxExtents = XMLoadFloat3(&pVolumeA->Extents);
    XMVECTOR BoxOrientation = XMLoadFloat4(&pVolumeA->Orientation);


    XMASSERT( XMQuaternionIsUnit( BoxOrientation ) );

    Center = XMVector3InverseRotate(Center - Origin, FrustumOrientation);
    BoxOrientation = XMQuaternionMultiply(BoxOrientation, XMQuaternionConjugate(FrustumOrientation));
    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMMATRIX R = XMMatrixRotationQuaternion(BoxOrientation);

    XMVECTOR Outside = XMVectorFalseInt();
    XMVECTOR InsideAll = XMVectorTrueInt();
    XMVECTOR CenterInsideAll = XMVectorTrueInt();

    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR Dist = XMVector4Dot(Center, Planes[i]);
        XMVECTOR d = XMVector3Dot(Planes[i], R.r[0]);
        d = XMVectorSelect(d, XMVector3Dot(Planes[i], R.r[1]), SelectY);
        d = XMVectorSelect(d, XMVector3Dot(Planes[i], R.r[2]), SelectZ);
        d = XMVector3Dot(BoxExtents, XMVectorAbs(d));

        Outside = XMVectorOrInt(Outside, XMVectorGreater(Dist, d));
        InsideAll = XMVectorAndInt(InsideAll, XMVectorLessOrEqual(Dist, -d));
        CenterInsideAll = XMVectorAndInt(CenterInsideAll, XMVectorLessOrEqual(Dist, Zero));
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(InsideAll, XMVectorTrueInt()))
        return 2;

    if (XMVector4EqualInt(CenterInsideAll, XMVectorTrueInt()))
        return 1;

    XMVECTOR RightTop = XMVectorSet(pVolumeB->RightSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottom = XMVectorSet(pVolumeB->RightSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTop = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottom = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR Near = XMVectorReplicatePtr(&pVolumeB->Near);
    XMVECTOR Far = XMVectorReplicatePtr(&pVolumeB->Far);

    XMVECTOR Corners[8];
    Corners[0] = RightTop * Near;
    Corners[1] = RightBottom * Near;
    Corners[2] = LeftTop * Near;
    Corners[3] = LeftBottom * Near;
    Corners[4] = RightTop * Far;
    Corners[5] = RightBottom * Far;
    Corners[6] = LeftTop * Far;
    Corners[7] = LeftBottom * Far;

    {
        XMVECTOR Min = XMVector3Dot(Corners[0], R.r[0]);
        Min = XMVectorSelect(Min, XMVector3Dot(Corners[0], R.r[1]), SelectY);
        Min = XMVectorSelect(Min, XMVector3Dot(Corners[0], R.r[2]), SelectZ);
        XMVECTOR MaxV = Min;
        for (INT i = 1; i < 8; i++)
        {
            XMVECTOR Temp = XMVector3Dot(Corners[i], R.r[0]);
            Temp = XMVectorSelect(Temp, XMVector3Dot(Corners[i], R.r[1]), SelectY);
            Temp = XMVectorSelect(Temp, XMVector3Dot(Corners[i], R.r[2]), SelectZ);
            Min = XMVectorMin(Min, Temp);
            MaxV = XMVectorMax(MaxV, Temp);
        }

        XMVECTOR local_center = XMVector3Dot(Center, R.r[0]);
        local_center = XMVectorSelect(local_center, XMVector3Dot(Center, R.r[1]), SelectY);
        local_center = XMVectorSelect(local_center, XMVector3Dot(Center, R.r[2]), SelectZ);

        XMVECTOR NoIntersection = XMVectorOrInt(
            XMVectorGreater(Min, local_center + BoxExtents),
            XMVectorLess(MaxV, local_center - BoxExtents));
        if (XMVector3AnyTrue(NoIntersection))
            return 0;
    }

    XMVECTOR FEdges[6];
    FEdges[0] = RightTop;
    FEdges[1] = RightBottom;
    FEdges[2] = LeftTop;
    FEdges[3] = LeftBottom;
    FEdges[4] = RightTop - LeftTop;
    FEdges[5] = LeftBottom - LeftTop;

    for (INT i = 0; i < 3; i++)
    {
        for (INT j = 0; j < 6; j++)
        {
            XMVECTOR Axis = XMVector3Cross(R.r[i], FEdges[j]);
            XMVECTOR MaxProj = XMVector3Dot(Axis, Corners[0]);
            XMVECTOR MinF = MaxProj;
            for (INT k = 1; k < 8; k++)
            {
                XMVECTOR Temp = XMVector3Dot(Axis, Corners[k]);
                MinF = XMVectorMin(MinF, Temp);
                MaxProj = XMVectorMax(MaxProj, Temp);
            }

            XMVECTOR d;
            XMVECTOR c = XMVector3Dot(Center, Axis);
            d = XMVector3Dot(Axis, R.r[0]);
            d = XMVectorSelect(d, XMVector3Dot(Axis, R.r[1]), SelectY);
            d = XMVectorSelect(d, XMVector3Dot(Axis, R.r[2]), SelectZ);
            d = XMVector3Dot(BoxExtents, XMVectorAbs(d));

            Outside = XMVectorOrInt(Outside, XMVectorGreater(c, MaxProj + d));
            Outside = XMVectorOrInt(Outside, XMVectorLess(c, MinF - d));
        }
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    return 1;
}




















































INT IntersectFrustumFrustum(Frustum const * pVolumeA, Frustum const * pVolumeB)
{
    XMASSERT( pVolumeA );
    XMASSERT( pVolumeB );

    XMVECTOR BOrigin = XMLoadFloat3(&pVolumeB->Origin);
    XMVECTOR OrientationB = XMLoadFloat4(&pVolumeB->Orientation);


    XMASSERT( XMQuaternionIsUnit( OrientationB ) );

    XMVECTOR b_normals[6];
    b_normals[0] = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
    b_normals[1] = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
    b_normals[2] = XMVectorSet(1.0f, 0.0f, -pVolumeB->RightSlope, 0.0f);
    b_normals[3] = XMVectorSet(-1.0f, 0.0f, pVolumeB->LeftSlope, 0.0f);
    b_normals[4] = XMVectorSet(0.0f, 1.0f, -pVolumeB->TopSlope, 0.0f);
    b_normals[5] = XMVectorSet(0.0f, -1.0f, pVolumeB->BottomSlope, 0.0f);

    XMVECTOR PlaneDistB[6];
    PlaneDistB[0] = -XMVectorReplicatePtr(&pVolumeB->Near);
    PlaneDistB[1] = XMVectorReplicatePtr(&pVolumeB->Far);
    PlaneDistB[2] = XMVectorZero();
    PlaneDistB[3] = XMVectorZero();
    PlaneDistB[4] = XMVectorZero();
    PlaneDistB[5] = XMVectorZero();

    XMVECTOR OriginA = XMLoadFloat3(&pVolumeA->Origin);
    XMVECTOR OrientationA = XMLoadFloat4(&pVolumeA->Orientation);



    XMASSERT( XMQuaternionIsUnit( OrientationA ) );

    OriginA = XMVector3InverseRotate(OriginA - BOrigin, OrientationB);
    OrientationA = XMQuaternionMultiply(OrientationA, XMQuaternionConjugate(OrientationB));

    XMVECTOR RightTopA = XMVectorSet(pVolumeA->RightSlope, pVolumeA->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottomA = XMVectorSet(pVolumeA->RightSlope, pVolumeA->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTopA = XMVectorSet(pVolumeA->LeftSlope, pVolumeA->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottomA = XMVectorSet(pVolumeA->LeftSlope, pVolumeA->BottomSlope, 1.0f, 0.0f);
    XMVECTOR NearA = XMVectorReplicatePtr(&pVolumeA->Near);
    XMVECTOR FarA = XMVectorReplicatePtr(&pVolumeA->Far);

    RightTopA = XMVector3Rotate(RightTopA, OrientationA);
    RightBottomA = XMVector3Rotate(RightBottomA, OrientationA);
    LeftTopA = XMVector3Rotate(LeftTopA, OrientationA);
    LeftBottomA = XMVector3Rotate(LeftBottomA, OrientationA);

    XMVECTOR CornersA[8];
    CornersA[0] = OriginA + RightTopA * NearA;
    CornersA[1] = OriginA + RightBottomA * NearA;
    CornersA[2] = OriginA + LeftTopA * NearA;
    CornersA[3] = OriginA + LeftBottomA * NearA;
    CornersA[4] = OriginA + RightTopA * FarA;
    CornersA[5] = OriginA + RightBottomA * FarA;
    CornersA[6] = OriginA + LeftTopA * FarA;
    CornersA[7] = OriginA + LeftBottomA * FarA;

    XMVECTOR Outside = XMVectorFalseInt();
    XMVECTOR InsideAll = XMVectorTrueInt();

    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR Min;
        XMVECTOR Max = XMVector3Dot(b_normals[i], CornersA[0]);
        Min = Max;
        for (INT j = 1; j < 8; j++)
        {
            XMVECTOR Temp = XMVector3Dot(b_normals[i], CornersA[j]);
            Min = XMVectorMin(Min, Temp);
            Max = XMVectorMax(Max, Temp);
        }

        Outside = XMVectorOrInt(Outside, XMVectorGreater(Min, PlaneDistB[i]));
        InsideAll = XMVectorAndInt(InsideAll, XMVectorLessOrEqual(Max, PlaneDistB[i]));
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(InsideAll, XMVectorTrueInt()))
        return 2;

    XMVECTOR RightTopB = XMVectorSet(pVolumeB->RightSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottomB = XMVectorSet(pVolumeB->RightSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTopB = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottomB = XMVectorSet(pVolumeB->LeftSlope, pVolumeB->BottomSlope, 1.0f, 0.0f);
    XMVECTOR NearB = XMVectorReplicatePtr(&pVolumeB->Near);
    XMVECTOR FarB = XMVectorReplicatePtr(&pVolumeB->Far);

    XMVECTOR CornersB[8];
    CornersB[0] = RightTopB * NearB;
    CornersB[1] = RightBottomB * NearB;
    CornersB[2] = LeftTopB * NearB;
    CornersB[3] = LeftBottomB * NearB;
    CornersB[4] = RightTopB * FarB;
    CornersB[5] = RightBottomB * FarB;
    CornersB[6] = LeftTopB * FarB;
    CornersB[7] = LeftBottomB * FarB;

    XMVECTOR PlaneA[6];
    PlaneA[0] = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
    PlaneA[1] = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
    PlaneA[2] = XMVectorSet(1.0f, 0.0f, -pVolumeA->RightSlope, 0.0f);
    PlaneA[3] = XMVectorSet(-1.0f, 0.0f, pVolumeA->LeftSlope, 0.0f);
    PlaneA[4] = XMVectorSet(0.0f, 1.0f, -pVolumeA->TopSlope, 0.0f);
    PlaneA[5] = XMVectorSet(0.0f, -1.0f, pVolumeA->BottomSlope, 0.0f);

    PlaneA[0] = XMVector3Rotate(PlaneA[0], OrientationA);
    PlaneA[1] = -PlaneA[0];
    PlaneA[2] = XMVector3Rotate(PlaneA[2], OrientationA);
    PlaneA[3] = XMVector3Rotate(PlaneA[3], OrientationA);
    PlaneA[4] = XMVector3Rotate(PlaneA[4], OrientationA);
    PlaneA[5] = XMVector3Rotate(PlaneA[5], OrientationA);

    XMVECTOR PlaneDistA[6];
    PlaneDistA[0] = XMVector3Dot(PlaneA[0], CornersA[0]);
    PlaneDistA[1] = XMVector3Dot(PlaneA[1], CornersA[4]);
    PlaneDistA[2] = XMVector3Dot(PlaneA[2], OriginA);
    PlaneDistA[3] = XMVector3Dot(PlaneA[3], OriginA);
    PlaneDistA[4] = XMVector3Dot(PlaneA[4], OriginA);
    PlaneDistA[5] = XMVector3Dot(PlaneA[5], OriginA);

    for (INT i = 0; i < 6; i++)
    {
        XMVECTOR Min = XMVector3Dot(PlaneA[i], CornersB[0]);
        for (INT j = 1; j < 8; j++)
        {
            XMVECTOR Temp = XMVector3Dot(PlaneA[i], CornersB[j]);
            Min = XMVectorMin(Min, Temp);
        }
        Outside = XMVectorOrInt(Outside, XMVectorGreater(Min, PlaneDistA[i]));
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    XMVECTOR axis_a[6];
    axis_a[0] = RightTopA;
    axis_a[1] = RightBottomA;
    axis_a[2] = LeftTopA;
    axis_a[3] = LeftBottomA;
    axis_a[4] = RightTopA - LeftTopA;
    axis_a[5] = LeftBottomA - LeftTopA;

    XMVECTOR EdgesB[6];
    EdgesB[0] = RightTopB;
    EdgesB[1] = RightBottomB;
    EdgesB[2] = LeftTopB;
    EdgesB[3] = LeftBottomB;
    EdgesB[4] = RightTopB - LeftTopB;
    EdgesB[5] = LeftBottomB - LeftTopB;

    for (INT i = 0; i < 6; i++)
    {
        for (INT j = 0; j < 6; j++)
        {
            XMVECTOR Axis = XMVector3Cross(axis_a[i], EdgesB[j]);
            XMVECTOR MaxA = XMVector3Dot(Axis, CornersA[0]);
            XMVECTOR MinA = MaxA;
            XMVECTOR MaxB = XMVector3Dot(Axis, CornersB[0]);
            XMVECTOR MinB = MaxB;
            for (INT k = 1; k < 8; k++)
            {
                XMVECTOR TempA = XMVector3Dot(Axis, CornersA[k]);
                MinA = XMVectorMin(MinA, TempA);
                MaxA = XMVectorMax(MaxA, TempA);
                XMVECTOR TempB = XMVector3Dot(Axis, CornersB[k]);
                MinB = XMVectorMin(MinB, TempB);
                MaxB = XMVectorMax(MaxB, TempB);
            }
            Outside = XMVectorOrInt(Outside, XMVectorGreater(MinA, MaxB));
            Outside = XMVectorOrInt(Outside, XMVectorGreater(MinB, MaxA));
        }
    }

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    return 1;
}
static inline void FastIntersectTrianglePlane(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, CXMVECTOR Plane, XMVECTOR & Outside, XMVECTOR & Inside)
{
    XMVECTOR Dist0 = XMVector4Dot(V0, Plane);
    XMVECTOR Dist1 = XMVector4Dot(V1, Plane);
    XMVECTOR Dist2 = XMVector4Dot(V2, Plane);

    XMVECTOR MinDist = XMVectorMin(Dist0, Dist1);
    MinDist = XMVectorMin(MinDist, Dist2);

    XMVECTOR MaxDist = XMVectorMax(Dist0, Dist1);
    MaxDist = XMVectorMax(MaxDist, Dist2);

    XMVECTOR Zero = XMVectorZero();
    Outside = XMVectorGreater(MinDist, Zero);
    Inside = XMVectorLess(MaxDist, Zero);
}

INT IntersectTriangle6Planes(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, CXMVECTOR Plane0, CXMVECTOR Plane1, CXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5)
{
    XMVECTOR One = XMVectorSplatOne();
    XMVECTOR TV0 = XMVectorInsert(V0, One, 0, 0, 0, 0, 1);
    XMVECTOR TV1 = XMVectorInsert(V1, One, 0, 0, 0, 0, 1);
    XMVECTOR TV2 = XMVectorInsert(V2, One, 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane0, Outside, Inside);
    XMVECTOR AnyOutside = Outside;
    XMVECTOR AllInside = Inside;

    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane1, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane2, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane3, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane4, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane5, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    if (XMVector4EqualInt(AnyOutside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(AllInside, XMVectorTrueInt()))
        return 2;

    return 1;
}

void FastIntersectSpherePlane(FXMVECTOR Center, FXMVECTOR Radius, FXMVECTOR Plane, XMVECTOR & Outside, XMVECTOR & Inside)
{
    XMVECTOR Dist = XMVector4Dot(Center, Plane);
    Outside = XMVectorGreater(Dist, Radius);
    Inside = XMVectorLess(Dist, -Radius);
}
































































INT IntersectSphere6Planes(Sphere const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolume->Radius);

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectSpherePlane(Center, Radius, Plane0, Outside, Inside);
    XMVECTOR AnyOutside = Outside;
    XMVECTOR AllInside = Inside;

    FastIntersectSpherePlane(Center, Radius, Plane1, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectSpherePlane(Center, Radius, Plane2, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectSpherePlane(Center, Radius, Plane3, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectSpherePlane(Center, Radius, Plane4, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectSpherePlane(Center, Radius, Plane5, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    if (XMVector4EqualInt(AnyOutside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(AllInside, XMVectorTrueInt()))
        return 2;

    return 1;
}

static inline void FastIntersectAxisAlignedBoxPlane(FXMVECTOR Center, FXMVECTOR Extents, FXMVECTOR Plane, XMVECTOR & Outside, XMVECTOR & Inside)
{
    XMVECTOR Dist = XMVector4Dot(Center, Plane);
    XMVECTOR Radius = XMVector3Dot(Extents, XMVectorAbs(Plane));
    Outside = XMVectorGreater(Dist, Radius);
    Inside = XMVectorLess(Dist, -Radius);
}


































INT IntersectAxisAlignedBox6Planes(AxisAlignedBox const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane0, Outside, Inside);
    XMVECTOR AnyOutside = Outside;
    XMVECTOR AllInside = Inside;

    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane1, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane2, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane3, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane4, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane5, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    if (XMVector4EqualInt(AnyOutside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(AllInside, XMVectorTrueInt()))
        return 2;

    return 1;
}

static inline void FastIntersectOrientedBoxPlane(FXMVECTOR Center, FXMVECTOR Extents, FXMVECTOR Axis0, CXMVECTOR Axis1, CXMVECTOR Axis2, CXMVECTOR Plane, XMVECTOR & Outside, XMVECTOR & Inside)
{
    XMVECTOR Dist = XMVector4Dot(Center, Plane);
    XMVECTOR Radius = XMVector3Dot(Plane, Axis0);
    Radius = XMVectorInsert(Radius, XMVector3Dot(Plane, Axis1), 0, 0, 1, 0, 0);
    Radius = XMVectorInsert(Radius, XMVector3Dot(Plane, Axis2), 0, 0, 0, 1, 0);
    Radius = XMVector3Dot(Extents, XMVectorAbs(Radius));
    Outside = XMVectorGreater(Dist, Radius);
    Inside = XMVectorLess(Dist, -Radius);
}


































INT IntersectOrientedBox6Planes(OrientedBox const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5)
{
    XMASSERT( pVolume );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);
    XMVECTOR BoxOrientation = XMLoadFloat4(&pVolume->Orientation);


    XMASSERT( XMQuaternionIsUnit( BoxOrientation ) );

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMMATRIX R = XMMatrixRotationQuaternion(BoxOrientation);
    XMVECTOR Outside, Inside;
    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane0, Outside, Inside);
    XMVECTOR AnyOutside = Outside;
    XMVECTOR AllInside = Inside;

    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane1, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane2, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane3, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane4, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane5, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    if (XMVector4EqualInt(AnyOutside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(AllInside, XMVectorTrueInt()))
        return 2;

    return 1;
}

static inline void FastIntersectFrustumPlane(
    FXMVECTOR Point0, FXMVECTOR Point1, FXMVECTOR Point2,
    CXMVECTOR Point3, CXMVECTOR Point4, CXMVECTOR Point5,
    CXMVECTOR Point6, CXMVECTOR Point7, CXMVECTOR Plane,
    XMVECTOR & Outside, XMVECTOR & Inside)
{
    XMVECTOR Min, Max, Dist;
    Min = Max = XMVector3Dot(Plane, Point0);

    Dist = XMVector3Dot(Plane, Point1);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point2);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point3);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point4);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point5);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point6);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    Dist = XMVector3Dot(Plane, Point7);
    Min = XMVectorMin(Min, Dist);
    Max = XMVectorMax(Max, Dist);

    XMVECTOR PlaneDist = -XMVectorSplatW(Plane);
    Outside = XMVectorGreater(Min, PlaneDist);
    Inside = XMVectorLess(Max, PlaneDist);
}



























INT IntersectFrustum6Planes(Frustum const * pVolume, FXMVECTOR Plane0, FXMVECTOR Plane1, FXMVECTOR Plane2, CXMVECTOR Plane3, CXMVECTOR Plane4, CXMVECTOR Plane5)
{
    XMASSERT( pVolume );

    XMVECTOR Origin = XMLoadFloat3(&pVolume->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);


    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    Origin = XMVectorInsert(Origin, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR RightTop = XMVectorSet(pVolume->RightSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottom = XMVectorSet(pVolume->RightSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTop = XMVectorSet(pVolume->LeftSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottom = XMVectorSet(pVolume->LeftSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR Near = XMVectorSet(pVolume->Near, pVolume->Near, pVolume->Near, 0.0f);
    XMVECTOR Far = XMVectorSet(pVolume->Far, pVolume->Far, pVolume->Far, 0.0f);

    RightTop = XMVector3Rotate(RightTop, Orientation);
    RightBottom = XMVector3Rotate(RightBottom, Orientation);
    LeftTop = XMVector3Rotate(LeftTop, Orientation);
    LeftBottom = XMVector3Rotate(LeftBottom, Orientation);

    XMVECTOR Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7;
    Corners0 = Origin + RightTop * Near;
    Corners1 = Origin + RightBottom * Near;
    Corners2 = Origin + LeftTop * Near;
    Corners3 = Origin + LeftBottom * Near;
    Corners4 = Origin + RightTop * Far;
    Corners5 = Origin + RightBottom * Far;
    Corners6 = Origin + LeftTop * Far;
    Corners7 = Origin + LeftBottom * Far;

    XMVECTOR Outside, Inside;
    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane0, Outside, Inside);
    XMVECTOR AnyOutside = Outside;
    XMVECTOR AllInside = Inside;

    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane1, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane2, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane3, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane4, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane5, Outside, Inside);
    AnyOutside = XMVectorOrInt(AnyOutside, Outside);
    AllInside = XMVectorAndInt(AllInside, Inside);

    if (XMVector4EqualInt(AnyOutside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(AllInside, XMVectorTrueInt()))
        return 2;

    return 1;
}




























INT IntersectTrianglePlane(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR V2, CXMVECTOR Plane)
{
    XMVECTOR One = XMVectorSplatOne();

    XMASSERT( XMPlaneIsUnit( Plane ) );

    XMVECTOR TV0 = XMVectorInsert(V0, One, 0, 0, 0, 0, 1);
    XMVECTOR TV1 = XMVectorInsert(V1, One, 0, 0, 0, 0, 1);
    XMVECTOR TV2 = XMVectorInsert(V2, One, 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectTrianglePlane(TV0, TV1, TV2, Plane, Outside, Inside);

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(Inside, XMVectorTrueInt()))
        return 2;

    return 1;
}








INT IntersectSpherePlane(Sphere const * pVolume, FXMVECTOR Plane)
{
    XMASSERT( pVolume );
    XMASSERT( XMPlaneIsUnit( Plane ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Radius = XMVectorReplicatePtr(&pVolume->Radius);

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectSpherePlane(Center, Radius, Plane, Outside, Inside);

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(Inside, XMVectorTrueInt()))
        return 2;

    return 1;
}









INT IntersectAxisAlignedBoxPlane(AxisAlignedBox const * pVolume, FXMVECTOR Plane)
{
    XMASSERT( pVolume );
    XMASSERT( XMPlaneIsUnit( Plane ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR Outside, Inside;
    FastIntersectAxisAlignedBoxPlane(Center, Extents, Plane, Outside, Inside);

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(Inside, XMVectorTrueInt()))
        return 2;

    return 1;
}









INT IntersectOrientedBoxPlane(OrientedBox const * pVolume, FXMVECTOR Plane)
{
    XMASSERT( pVolume );
    XMASSERT( XMPlaneIsUnit( Plane ) );

    XMVECTOR Center = XMLoadFloat3(&pVolume->Center);
    XMVECTOR Extents = XMLoadFloat3(&pVolume->Extents);
    XMVECTOR BoxOrientation = XMLoadFloat4(&pVolume->Orientation);


    XMASSERT( XMQuaternionIsUnit( BoxOrientation ) );

    Center = XMVectorInsert(Center, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMMATRIX R = XMMatrixRotationQuaternion(BoxOrientation);
    XMVECTOR Outside, Inside;
    FastIntersectOrientedBoxPlane(Center, Extents, R.r[0], R.r[1], R.r[2], Plane, Outside, Inside);

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(Inside, XMVectorTrueInt()))
        return 2;

    return 1;
}










INT IntersectFrustumPlane(Frustum const * pVolume, FXMVECTOR Plane)
{
    XMASSERT( pVolume );
    XMASSERT( XMPlaneIsUnit( Plane ) );

    XMVECTOR Origin = XMLoadFloat3(&pVolume->Origin);
    XMVECTOR Orientation = XMLoadFloat4(&pVolume->Orientation);


    XMASSERT( XMQuaternionIsUnit( Orientation ) );

    Origin = XMVectorInsert(Origin, XMVectorSplatOne(), 0, 0, 0, 0, 1);

    XMVECTOR RightTop = XMVectorSet(pVolume->RightSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR RightBottom = XMVectorSet(pVolume->RightSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR LeftTop = XMVectorSet(pVolume->LeftSlope, pVolume->TopSlope, 1.0f, 0.0f);
    XMVECTOR LeftBottom = XMVectorSet(pVolume->LeftSlope, pVolume->BottomSlope, 1.0f, 0.0f);
    XMVECTOR Near = XMVectorSet(pVolume->Near, pVolume->Near, pVolume->Near, 0.0f);
    XMVECTOR Far = XMVectorSet(pVolume->Far, pVolume->Far, pVolume->Far, 0.0f);

    RightTop = XMVector3Rotate(RightTop, Orientation);
    RightBottom = XMVector3Rotate(RightBottom, Orientation);
    LeftTop = XMVector3Rotate(LeftTop, Orientation);
    LeftBottom = XMVector3Rotate(LeftBottom, Orientation);

    XMVECTOR Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7;
    Corners0 = Origin + RightTop * Near;
    Corners1 = Origin + RightBottom * Near;
    Corners2 = Origin + LeftTop * Near;
    Corners3 = Origin + LeftBottom * Near;
    Corners4 = Origin + RightTop * Far;
    Corners5 = Origin + RightBottom * Far;
    Corners6 = Origin + LeftTop * Far;
    Corners7 = Origin + LeftBottom * Far;

    XMVECTOR Outside, Inside;
    FastIntersectFrustumPlane(Corners0, Corners1, Corners2, Corners3, Corners4, Corners5, Corners6, Corners7, Plane, Outside, Inside);

    if (XMVector4EqualInt(Outside, XMVectorTrueInt()))
        return 0;

    if (XMVector4EqualInt(Inside, XMVectorTrueInt()))
        return 2;

    return 1;
}

