#define HK_GEOMETRY_UTILITY_INTERNAL
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkinternal/hkgpConvexHull.h"
#include "havok/hkinternal/hkPlaneEquationUtil.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\ConvexHull\\hkGeometryUtility.cpp"
#define hkSizeOf(T) static_cast<int>(sizeof(T))
#define HK_REAL_MAX 3.40282e38f
#define HK_REAL_EPSILON 1.192092896e-07f

#include "havok/hkinternal/hkGeometryUtility.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

hkBool makeEigenvectors(hkMatrix3 & mat, int maxIter);
void getMeanAndCovariance(float const * verts, int numVerts, int stride, hkMatrix3 & covariance, hkVector4 & mean, hkBool useMean);
bool getIsBoxGeometry(hkArray<hkVector4> const & planes, hkVector4 & halfExtents, hkTransform & transform, float tolerance);
bool approxEquals(float const & a, float const & b, float eps);
bool isMultOfXYorZ(hkVector4 const & v, float eps);
void makeOBBUsingAxes(float const * verts, int numVerts, int stride, hkVector4 & halfExtents, hkVector4 const * axes, hkVector4 & center);
float doSteepestDescent(float const * verts, int numVerts, int stride, hkVector4 const * axes, hkVector4 * newAxes, int numIterations);
float getVolumeFromAxes(float const * verts, int numVerts, int stride, hkVector4 const * axes);
void getVolumeGradient(float const * verts, int numVerts, int stride, hkVector4 const * axes, float eps, hkVector4 * grad);
void takeStepAxes(hkVector4 const * axes, hkVector4 * grad, float step, hkVector4 * newAxes);
float lineMinimize(float const * verts, int numVerts, int stride, hkVector4 const * axes, float eps, hkVector4 * grad, int numIterations);
hkSphere miniSphereRecurseCall(hkVector4 * points, int count, int boundarySize, float epsilon);
hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, float epsilon);
hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, float epsilon);
hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d, float epsilon);

/* ---------- globals */

/* ---------- public code */

void hkGeometryUtility::createConvexGeometry(hkStridedVertices const & stridedVertsIn, hkGeometry & geometryOut)
{
    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;
    if (hull.build(stridedVertsIn, config) != -1)
    {
        hull.generateGeometry(hkgpConvexHull::INTERNAL, geometryOut);
    }
}

void hkGeometryUtility::createConvexGeometry(hkStridedVertices const & stridedVertsIn, hkGeometry & geometryOut, hkArray<hkVector4> & planeEquationsOut)
{
    if (planeEquationsOut.getSize() != 0)
    {
#line 44
        HK_WARN(0x6be5c50e, "planeEquationsOut is not empty");
    }
    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;
    if (hull.build(stridedVertsIn, config) != -1)
    {
        hull.generateGeometry(hkgpConvexHull::INTERNAL, geometryOut);
        hull.buildIndices(0.999899983f, false);
        hull.fetchPlanes(planeEquationsOut);
    }
}

void hkGeometryUtility::createVerticesFromPlaneEquations(hkArray<hkVector4> const & planeEquationsIn, hkArray<hkVector4> & vertsOut)
{
    hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(planeEquationsIn, vertsOut);
}

void hkGeometryUtility::createGeometryFromPlaneEquations(hkArray<hkVector4> const & planeEquationsIn, hkGeometry & geometryOut)
{
    hkArray<hkVector4> verts;
    hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(planeEquationsIn, verts);
    if (verts.getSize() > 0)
    {
        hkStridedVertices strided;
        strided.m_vertices = &verts[0](0);
        strided.m_striding = 16;
        strided.m_numVertices = verts.getSize();
        createConvexGeometry(strided, geometryOut);
    }
    else
    {
        geometryOut.m_triangles.clear();
        geometryOut.m_vertices.clear();
    }
}

void hkGeometryUtility::expandPlanes(hkArray<hkVector4> & planeEquations, float byDistance)
{
    for (int i = 0; i < planeEquations.getSize(); ++i)
    {
        planeEquations[i](3) -= byDistance;
    }
}

hkBool hkGeometryUtility::getAxesFromCovariance(hkMatrix3 & covariance, hkVector4 & axis0, hkVector4 & axis1, hkVector4 & axis2)
{
    hkBool ok = makeEigenvectors(covariance, 30);
    float det;
    if (!ok)
    {
        axis0.set(1.0f, 0.0f, 0.0f, 0.0f);
        axis1.set(0.0f, 1.0f, 0.0f, 0.0f);
        axis2.set(0.0f, 0.0f, 1.0f, 0.0f);
    }
    else
    {
        covariance.getCols(axis0, axis1, axis2);
        hkVector4 cross;
        cross.setCross(axis0, axis1);
        det = cross.dot3(axis2);
        if (det < 0.0f)
        {
            axis2.setNeg4(axis2);
        }
    }
    return ok;
}

hkBool makeEigenvectors(hkMatrix3 & a, int maxIter)
{
    float maxColumnLength = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        float len = a.getColumn(i).length3();
        if (len > maxColumnLength)
        {
            maxColumnLength = len;
        }
    }
#line 284
    HK_ASSERT2(0x66ccbd37, maxColumnLength > 0.0f, "Zero matrix passed to makeEigenvectors.");
    if (maxColumnLength != 0.0f)
    {
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                a(i, j) = a(i, j) / maxColumnLength;
            }
        }
    }

    float d[3];
    float e[3];
    if (a(0, 2) != 0.0f)
    {
        d[0] = a(0, 0);
        e[2] = 0.0f;
        float h1 = hkMath::sqrt(a(0, 1) * a(0, 1) + a(0, 2) * a(0, 2));
        float c1 = a(0, 1) / h1;
        float s1 = a(0, 2) / h1;
        float p1 = 2.0f * c1 * a(1, 2) + s1 * (a(2, 2) - a(1, 1));
        d[1] = a(1, 1) + s1 * p1;
        d[2] = a(2, 2) - s1 * p1;
        e[0] = h1;
        e[1] = a(1, 2) - c1 * p1;

        a(0, 0) = 1.0f;
        a(0, 1) = 0.0f;
        a(0, 2) = 0.0f;
        a(1, 0) = 0.0f;
        a(1, 1) = c1;
        a(1, 2) = s1;
        a(2, 0) = 0.0f;
        a(2, 1) = s1;
        a(2, 2) = -c1;
    }
    else
    {
        d[0] = a(0, 0);
        d[1] = a(1, 1);
        d[2] = a(2, 2);
        e[0] = a(0, 1);
        e[1] = a(1, 2);
        e[2] = 0.0f;
        a.setIdentity();
    }

    const int n = 3;
    for (int l = 0; l < n; ++l)
    {
        int iter;
        for (iter = 0; iter < maxIter; ++iter)
        {
            int m0;
            for (m0 = l; m0 <= 1; ++m0)
            {
                if (hkMath::fabs(e[m0]) < 1e-6f)
                {
                    break;
                }
            }
            if (m0 == l)
            {
                break;
            }
            float g0 = (d[l + 1] - d[l]) / (2.0f * e[l]);
            float r2 = hkMath::sqrt(g0 * g0 + 1.0f);
            if (g0 < 0.0f)
            {
                g0 = (d[m0] - d[l]) + e[l] / (g0 - r2);
            }
            else
            {
                g0 = (d[m0] - d[l]) + e[l] / (g0 + r2);
            }
            float s = 1.0f;
            float c = 1.0f;
            float p = 0.0f;
            for (int i = m0 - 1; i >= l; --i)
            {
                float f = s * e[i];
                float b = c * e[i];
                float t, t2;
                if (hkMath::fabs(f) > hkMath::fabs(g0))
                {
                    t = -g0 / f;
                    s = -1.0f / hkMath::sqrt(1.0f + t * t);
                    c = s * t;
                    s = -s;
                    e[i + 1] = f / s;
                }
                else
                {
                    t2 = -f / g0;
                    c = -1.0f / hkMath::sqrt(1.0f + t2 * t2);
                    s = c * t2;
                    c = -c;
                    e[i + 1] = g0 / c;
                }
                g0 = d[i + 1] - p;
                r2 = (d[i] - g0) * s + 2.0f * b * c;
                p = s * r2;
                d[i + 1] = g0 + p;
                g0 = c * r2 - b;
                for (int k = 0; k < 3; ++k)
                {
                    r2 = a(k, i + 1);
                    a(k, i + 1) = s * a(k, i) + c * r2;
                    a(k, i) = c * a(k, i) - s * r2;
                }
            }
            d[l] -= p;
            e[l] = g0;
            e[m0] = 0.0f;
        }
        if (iter == maxIter)
        {
            return hkBool(false);
        }
    }
    return hkBool(true);
}

void hkGeometryUtility::calcObb(hkStridedVertices const & stridedVertsIn, hkVector4 & halfExtents, hkTransform & transform, hkGeomObbMode mode)
{
#line 1048
    HK_ASSERT2(0x4c74ccaf, stridedVertsIn.m_striding % hkSizeOf(float) == 0, "stridedVertsIn.m_striding is not a multiple of hkSizeOf(float).");
    hkGeometry o1;
    createConvexGeometry(stridedVertsIn, o1);

    hkLocalArray<hkVector4> fx(o1.m_triangles.getSize() * 3);
    fx.setSize(o1.m_triangles.getSize() * 3);
    for (int i = 0; i < o1.m_triangles.getSize(); ++i)
    {
        fx[i * 3] = o1.m_vertices[o1.m_triangles[i].m_a];
        fx[i * 3 + 1] = o1.m_vertices[o1.m_triangles[i].m_b];
        fx[i * 3 + 2] = o1.m_vertices[o1.m_triangles[i].m_c];
    }

    bool x = getIsBoxGeometry(o1.m_vertices, halfExtents, transform, 0.01f);
    if (x)
    {
        return;
    }

    int a00;
    float const * gval = reinterpret_cast<float const *>(fx.begin());
    int verts = fx.getSize();
    a00 = 16;

    hkVector4 st[3];
    st[0].set(1.0f, 0.0f, 0.0f, 0.0f);
    st[1].set(0.0f, 1.0f, 0.0f, 0.0f);
    st[2].set(0.0f, 0.0f, 1.0f, 0.0f);

    hkVector4 sq;
    hkVector4 u2;
    makeOBBUsingAxes(gval, verts, a00, sq, st, u2);
    float rad = sq(0) * sq(1) * sq(2);

    hkMatrix3 ss;
    hkVector4 ct;
    hkBool extB(false);
    getMeanAndCovariance(gval, verts, a00, ss, ct, extB);

    hkVector4 ca[3];
    getAxesFromCovariance(ss, ca[0], ca[1], ca[2]);

    hkVector4 p2;
    hkVector4 h2;
    makeOBBUsingAxes(gval, verts, a00, p2, ca, h2);
    float pos = p2(0) * p2(1) * p2(2);

    if (mode == HK_GEOM_OBB_MODE_BETTER_FIT_BUT_SLOWER)
    {
        rad = doSteepestDescent(gval, verts, a00, st, st, 20);
        makeOBBUsingAxes(gval, verts, a00, sq, st, u2);
        pos = doSteepestDescent(gval, verts, a00, ca, ca, 20);
        makeOBBUsingAxes(gval, verts, a00, p2, ca, h2);
    }

    hkVector4 const * grad0;
    hkVector4 fval;
    if (rad < pos)
    {
        grad0 = st;
        halfExtents = sq;
        fval = u2;
    }
    else
    {
        grad0 = ca;
        halfExtents = p2;
        fval = h2;
    }

    hkRotation acc;
    acc.setCols(grad0[0], grad0[1], grad0[2]);
    transform = hkTransform(acc, fval);
}

void getMeanAndCovariance(float const * verts, int numVertices, int stride, hkMatrix3 & covariance, hkVector4 & mean, hkBool jitter)
{
    hkVector4 idx3, acSq, wx;
    float d0;
    float ph = 0.0f;
    int totalArea = numVertices / 3;
#line 123
    HK_ASSERT(0x76fc5cc6, numVertices!=0);
    hkVector4 rightD;
    rightD.setZero4();
    hkArray<hkVector4> d;
    hkVector4 * baseAxes = d.expandBy(totalArea);
    covariance.setZero();

    float const * maxB = verts;
    for (int i = 0; i < totalArea; ++i)
    {
        idx3.set(maxB[0], maxB[1], maxB[2], 0.0f);
        maxB = hkAddByteOffset(const_cast<float *>(maxB), stride);
        acSq.set(maxB[0], maxB[1], maxB[2], 0.0f);
        maxB = hkAddByteOffset(const_cast<float *>(maxB), stride);
        wx.set(maxB[0], maxB[1], maxB[2], 0.0f);
        maxB = hkAddByteOffset(const_cast<float *>(maxB), stride);

        if (jitter)
        {
            hkPseudoRandomGenerator dot(numVertices);
            hkVector4 a2;
            dot.getRandomVector01(a2);
            hkVector4 px;
            px.setMul4(0.01f, a2);
            px.add4(idx3);
            px.sub4(acSq);
            hkVector4 oz;
            oz.setSub4(idx3, wx);
            hkVector4 bc2;
            bc2.setCross(px, oz);
            d0 = static_cast<float>(bc2.length3()) * 0.5f;
        }
        else
        {
            hkVector4 ey;
            ey.setSub4(idx3, acSq);
            hkVector4 bc;
            bc.setSub4(idx3, wx);
            hkVector4 points;
            points.setCross(ey, bc);
            d0 = static_cast<float>(points.length3()) * 0.5f;
        }

        if (d0 > 0.0f)
        {
            ph += d0;
            hkVector4 dr;
            dr.setAdd4(idx3, acSq);
            dr.add4(wx);
            dr.mul4(1.0f / 3.0f);
            baseAxes[i] = dr;
            hkVector4 k0;
            k0.setMul4(d0, baseAxes[i]);
            rightD.add4(k0);

            for (int r = 0; r < 3; ++r)
            {
                for (int col = 0; col < 3; ++col)
                {
                    covariance(r, col) += d0 * (9.0f * baseAxes[i](r) * baseAxes[i](col) + idx3(r) * idx3(col) + acSq(r) * acSq(col) + wx(r) * wx(col));
                }
            }
        }
        else
        {
            baseAxes[i].setAdd4(idx3, acSq);
            baseAxes[i].add4(wx);
            baseAxes[i].mul4(1.0f / 3.0f);

            for (int r = 0; r < 3; ++r)
            {
                for (int col = 0; col < 3; ++col)
                {
                    covariance(r, col) += idx3(r) * idx3(col) + acSq(r) * acSq(col) + wx(r) * wx(col);
                }
            }
        }
    }

    if (ph <= 0.0f)
    {
        mean.setZero4();
        covariance.setIdentity();
    }
    else
    {
        rightD.mul4(1.0f / ph);
        for (int r = 0; r < 3; ++r)
        {
            for (int col = 0; col < 3; ++col)
            {
                covariance(r, col) = covariance(r, col) / 12.0f - rightD(r) * rightD(col) * ph;
            }
        }
        mean = rightD;
    }
}

bool getIsBoxGeometry(hkArray<hkVector4> const & vertsIn, hkVector4 & halfExtents, hkTransform & transform, float tolerance)
{
    hkVector4 o1;
    float g0 = 0.0f;
    hkSphere cc2;
    {
        hkArray<hkVector4> lenSq;
        hkArray<hkVector4> cov;
        hkStridedVertices ey;
        ey.m_numVertices = vertsIn.getSize();
        ey.m_striding = 16;
        ey.m_vertices = &vertsIn[0](0);
        cc2 = hkGeometryUtility::createMinBoundingSphere(ey, 1e-5f);
    }

    hkVector4 mag;
    reinterpret_cast<__vector4 &>(mag) = reinterpret_cast<__vector4 const &>(cc2.getPosition());
    float a00 = cc2.getRadius();

    hkArray<hkVector4> ct(8);
    hkArray<hkVector4> sq;
    int fb = 0;
    int py = vertsIn.getSize();
    for (fb = 0; fb < py; ++fb)
    {
        o1.setSub4(vertsIn[fb], mag);
        g0 = hkMath::fabs(static_cast<float>(o1.length3()) - a00);
        if (g0 < tolerance)
        {
            sq.pushBack(vertsIn[fb]);
        }
    }

    if (sq.getSize() != 8)
    {
        return false;
    }
    else
    {
        for (fb = 0; fb < 8; ++fb)
        {
            ct[fb] = sq[fb];
        }
    }

    hkVector4 p2;
    reinterpret_cast<__vector4 &>(p2) = reinterpret_cast<__vector4 const &>(ct[0]);
    p2.sub4(reinterpret_cast<hkVector4 const &>(static_cast<__vector4>(reinterpret_cast<__vector4 const &>(ct[1]))));

    hkVector4 ret;
    reinterpret_cast<__vector4 &>(ret) = reinterpret_cast<__vector4 const &>(ct[0]);
    ret.sub4(reinterpret_cast<hkVector4 const &>(static_cast<__vector4>(reinterpret_cast<__vector4 const &>(ct[2]))));

    for (fb = 3; fb < 8; ++fb)
    {
        hkVector4 e;
        reinterpret_cast<__vector4 &>(e) = reinterpret_cast<__vector4 const &>(ct[0]);
        e.sub4(ct[fb]);
        if (e.dot3(e) < p2.dot3(p2))
        {
            if (p2.dot3(p2) < ret.dot3(ret))
            {
                ret = p2;
            }
            p2 = e;
        }
        else if (e.dot3(e) < ret.dot3(ret))
        {
            ret = e;
        }
    }

    if (p2.dot3(ret) > 1e-5f)
    {
        return false;
    }

    hkVector4 acc;
    acc.setCross(p2, ret);
    p2.normalize3();
    ret.normalize3();
    acc.normalize3();

    hkRotation cross3;
    cross3.setCols(p2, ret, acc);
    cross3.invert(0.01f);

    for (fb = 0; fb < 8; ++fb)
    {
        ct[fb].setRotatedDir(cross3, ct[fb]);
    }

    float m0 = ct[0](0);
    float ss = ct[0](0);
    float diff = ct[0](1);
    float mn = ct[0](1);
    float d3 = ct[0](2);
    float candAxes = ct[0](2);

    for (fb = 1; fb < 8; ++fb)
    {
        if (m0 > ct[fb](0))
        {
            m0 = ct[fb](0);
        }
        else if (ss < ct[fb](0))
        {
            ss = ct[fb](0);
        }

        if (diff > ct[fb](1))
        {
            diff = ct[fb](1);
        }
        else if (mn < ct[fb](1))
        {
            mn = ct[fb](1);
        }

        if (d3 > ct[fb](2))
        {
            d3 = ct[fb](2);
        }
        else if (candAxes < ct[fb](2))
        {
            candAxes = ct[fb](2);
        }
    }

    for (fb = 0; fb < 8; ++fb)
    {
        if ((approxEquals(ct[fb](0), m0, 0.001f) || approxEquals(ct[fb](0), ss, 0.001f)) &&
            (approxEquals(ct[fb](1), diff, 0.001f) || approxEquals(ct[fb](1), mn, 0.001f)) &&
            (approxEquals(ct[fb](2), d3, 0.001f) || approxEquals(ct[fb](2), candAxes, 0.001f)))
        {
            continue;
        }
        else
        {
            return false;
        }
    }

    halfExtents(0) = ss - m0;
    halfExtents(1) = mn - diff;
    halfExtents(2) = candAxes - d3;
    halfExtents.mul4(0.5f);

    hkVector4 verts;
    verts.set((ss + m0) * 0.5f, (mn + diff) * 0.5f, (candAxes + d3) * 0.5f, 0.0f);
    verts.mul4(-1.0f);
    transform.setInverse(hkTransform(cross3, verts));

    if (isMultOfXYorZ(cross3.getColumn(0), tolerance) &&
        isMultOfXYorZ(cross3.getColumn(1), tolerance) &&
        isMultOfXYorZ(cross3.getColumn(2), tolerance))
    {
        halfExtents.setRotatedDir(transform.getRotation(), halfExtents);
        halfExtents(3) = 0.0f;
        halfExtents.setAbs4(halfExtents);
        cross3.setIdentity();
        transform.setRotation(cross3);
    }

    {
        hkTransform invTrans;
        invTrans.setInverse(transform);
        for (fb = 0; fb < vertsIn.getSize(); ++fb)
        {
            hkVector4 v;
            v.setTransformedPos(invTrans, vertsIn[fb]);
            for (int j = 0; j < 3; ++j)
            {
                if (hkMath::fabs(v(j)) > halfExtents(j) * 1.001f)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

bool approxEquals(float const & a, float const & b, float eps)
{
    if (hkMath::fabs(a - b) < eps)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isMultOfXYorZ(hkVector4 const & v, float eps)
{
    hkVector4 vAbs;
    vAbs.set(hkMath::fabs(v(0)), hkMath::fabs(v(1)), hkMath::fabs(v(2)), 0.0f);
    float maxElem = hkMath::max2(vAbs(0), vAbs(1));
    maxElem = hkMath::max2(vAbs(2), maxElem);
    return hkMath::fabs(maxElem - 1.0f) < eps;
}

void makeOBBUsingAxes(float const * verts, int numVerts, int stride, hkVector4 & halfExtents, hkVector4 const * axes, hkVector4 & center)
{
    hkVector4 vert;
    float const * ptr;
    hkVector4 ctr;
    hkVector4 mins;
    hkVector4 hi;
    mins.setAll(HK_REAL_MAX * 0.4f);
    hi.setAll(-HK_REAL_MAX * 0.4f);

    ptr = verts;
    for (int tri = 0; tri < numVerts / 3; ++tri)
    {
        vert.set(ptr[0], ptr[1], ptr[2], 0.0f);
        ptr = hkAddByteOffset(const_cast<float *>(ptr), stride);
        for (int j = 0; j < 3; ++j)
        {
            float d = axes[j].dot3(vert);
            if (d < mins(j))
            {
                mins(j) = d;
            }
            if (d > hi(j))
            {
                hi(j) = d;
            }
        }

        vert.set(ptr[0], ptr[1], ptr[2], 0.0f);
        ptr = hkAddByteOffset(const_cast<float *>(ptr), stride);
        for (int j = 0; j < 3; ++j)
        {
            float d = axes[j].dot3(vert);
            if (d < mins(j))
            {
                mins(j) = d;
            }
            if (d > hi(j))
            {
                hi(j) = d;
            }
        }

        vert.set(ptr[0], ptr[1], ptr[2], 0.0f);
        ptr = hkAddByteOffset(const_cast<float *>(ptr), stride);
        for (int j = 0; j < 3; ++j)
        {
            float d = axes[j].dot3(vert);
            if (d < mins(j))
            {
                mins(j) = d;
            }
            if (d > hi(j))
            {
                hi(j) = d;
            }
        }
    }

    ctr.setAdd4(hi, mins);
    ctr.mul4(0.5f);

    halfExtents.setSub4(hi, mins);
    halfExtents.mul4(0.5f);

    center.setMul4(ctr(0), axes[0]);
    center.addMul4(ctr(1), axes[1]);
    center.addMul4(ctr(2), axes[2]);
}

float doSteepestDescent(float const * verts, int numVerts, int stride, hkVector4 const * axes, hkVector4 * newAxes, int numIterations)
{
    hkVector4 oldAxes[3];
    hkVector4 gradient[2];
    float scale = 1e-4f;
    float eps = 1e-3f;
    float oldVol;
    float curVol = getVolumeFromAxes(verts, numVerts, stride, axes);
    newAxes[0] = axes[0];
    newAxes[1] = axes[1];
    newAxes[2] = axes[2];

    for (int k = 0; k < numIterations; ++k)
    {
        oldAxes[0] = newAxes[0];
        oldAxes[1] = newAxes[1];
        oldAxes[2] = newAxes[2];

        getVolumeGradient(verts, numVerts, stride, newAxes, scale, gradient);
        eps = lineMinimize(verts, numVerts, stride, newAxes, eps, gradient, numIterations);
        if (eps < 0.0f)
        {
            break;
        }
        takeStepAxes(newAxes, gradient, eps, newAxes);

        oldVol = curVol;
        curVol = getVolumeFromAxes(verts, numVerts, stride, newAxes);
        if (oldVol < curVol)
        {
            curVol = oldVol;
            newAxes[0] = oldAxes[0];
            newAxes[1] = oldAxes[1];
            newAxes[2] = oldAxes[2];
            break;
        }
        if (eps < HK_REAL_EPSILON * 10.0f)
        {
            break;
        }
    }
    return curVol;
}

float getVolumeFromAxes(float const * verts, int numVerts, int stride, hkVector4 const * axes)
{
    float scale;
    hkVector4 tempAxes[3];
    tempAxes[0] = axes[0];
    tempAxes[1] = axes[1];
    tempAxes[0].normalize3();
    scale = axes[0].dot3(axes[1]);
    tempAxes[1].subMul4(scale, axes[0]);
    tempAxes[1].normalize3();
    tempAxes[2].setCross(axes[0], axes[1]);
    tempAxes[2].normalize3();
    hkVector4 halfExtents, mid;
    makeOBBUsingAxes(verts, numVerts, stride, halfExtents, tempAxes, mid);
    return halfExtents(0) * halfExtents(1) * halfExtents(2);
}

void getVolumeGradient(float const * verts, int numVerts, int stride, hkVector4 const * axes, float eps, hkVector4 * grad)
{
    float vol;
    float aa;
    hkVector4 oldAxes[3];
    float scale;
    float sq;
    oldAxes[0] = axes[0];
    oldAxes[1] = axes[1];
    vol = getVolumeFromAxes(verts, numVerts, stride, axes);
    scale = 1.0f / eps;

    for (int row = 0; row < 2; ++row)
    {
        for (int b = 0; b < 3; ++b)
        {
            oldAxes[row](b) += eps;
            aa = getVolumeFromAxes(verts, numVerts, stride, oldAxes);
            grad[row](b) = scale * (aa - vol);
            oldAxes[row](b) = axes[row](b);
        }
        grad[row].mul4(-1.0f);
    }

    sq = grad[0].lengthSquared3() + grad[1].lengthSquared3();
    if (sq > 1.0f)
    {
        float mag = hkMath::sqrtInverse(sq);
        grad[0].mul4(mag);
        grad[1].mul4(mag);
    }
}

void takeStepAxes(hkVector4 const * axes, hkVector4 * grad, float step, hkVector4 * newAxes)
{
    for (int i = 0; i < 2; ++i)
    {
        newAxes[i] = axes[i];
        newAxes[i].addMul4(step, grad[i]);
    }
    newAxes[0].normalize3();
    float d = newAxes[0].dot3(newAxes[1]);
    newAxes[1].subMul4(d, newAxes[0]);
    newAxes[1].normalize3();
    newAxes[2].setCross(newAxes[0], newAxes[1]);
    newAxes[2].normalize3();
}

float lineMinimize(float const * verts, int numVerts, int stride, hkVector4 const * axes, float eps, hkVector4 * grad, int numIterations)
{
    float center, minExt, pt, coeff;
    float d2 = 0.0f;
    float minStep = 0.0f;
    float eightVerts = 0.0f;
    float halfExtA;
    float a0;
    hkVector4 dist[3];

    float a00 = getVolumeFromAxes(verts, numVerts, stride, axes);
    takeStepAxes(axes, grad, eps, dist);
    float uy = getVolumeFromAxes(verts, numVerts, stride, dist);

    if (uy < a00)
    {
        halfExtA = eps;
        d2 = uy;
        a0 = halfExtA;
        for (int i = 0; i < numIterations; ++i)
        {
            a0 = 1.2f * a0;
            takeStepAxes(axes, grad, a0, dist);
            minStep = getVolumeFromAxes(verts, numVerts, stride, dist);
            if (d2 < minStep)
            {
                break;
            }
            else
            {
                halfExtA = a0;
                d2 = minStep;
            }
            if (i == numIterations - 1)
            {
                return a0;
            }
        }
    }
    else
    {
        a0 = eps;
        minStep = uy;
        halfExtA = a0;
        for (int i = 0; i < numIterations; ++i)
        {
            halfExtA = 0.5f * (eightVerts + halfExtA);
            takeStepAxes(axes, grad, halfExtA, dist);
            d2 = getVolumeFromAxes(verts, numVerts, stride, dist);
            if (d2 < a00 && d2 < minStep)
            {
                break;
            }
            if (i == numIterations - 1)
            {
                return -1.0f;
            }
        }
    }

    if (eightVerts > halfExtA || halfExtA > a0 || a00 < d2 || minStep < d2)
    {
        return -1.0f;
    }

    float d0 = 0.5f * (3.0f - hkMath::sqrt(5.0f));
    for (int i = 0; i < numIterations; ++i)
    {
        center = halfExtA - eightVerts;
        minExt = a0 - halfExtA;
        if (center > minExt)
        {
            pt = halfExtA - d0 * center;
            takeStepAxes(axes, grad, pt, dist);
            coeff = getVolumeFromAxes(verts, numVerts, stride, dist);
            if (coeff < d2)
            {
                a0 = halfExtA;
                minStep = d2;
                halfExtA = pt;
                d2 = coeff;
            }
            else
            {
                eightVerts = pt;
                a00 = coeff;
            }
        }
        else
        {
            pt = halfExtA + d0 * minExt;
            takeStepAxes(axes, grad, pt, dist);
            coeff = getVolumeFromAxes(verts, numVerts, stride, dist);
            if (coeff < d2)
            {
                eightVerts = halfExtA;
                a00 = d2;
                halfExtA = pt;
                d2 = coeff;
            }
            else
            {
                a0 = pt;
                minStep = coeff;
            }
        }
    }
    return halfExtA;
}

hkSphere hkGeometryUtility::createMinBoundingSphere(hkStridedVertices const & stridedVertsIn, float epsilon)
{
#line 1280
    HK_ASSERT2(0x76a6940d, stridedVertsIn.m_striding % hkSizeOf(float) == 0, "stridedVertsIn.m_striding is not a multiple of hkSizeOf(float).");
    hkVector4 * points = hkAllocate<hkVector4>(stridedVertsIn.m_numVertices, 7);
    int stride = stridedVertsIn.m_striding / hkSizeOf(float);
    for (int i = 0; i < stridedVertsIn.m_numVertices; ++i)
    {
        points[i](0) = stridedVertsIn.m_vertices[i * stride];
        points[i](1) = stridedVertsIn.m_vertices[i * stride + 1];
        points[i](2) = stridedVertsIn.m_vertices[i * stride + 2];
    }
    hkSphere result = miniSphereRecurseCall(points, stridedVertsIn.m_numVertices, 0, epsilon);
    hkDeallocate(points);
    return result;
}

hkSphere miniSphereRecurseCall(hkVector4 * points, int count, int boundarySize, float epsilon)
{
    hkSphere sphere;
    switch (boundarySize)
    {
    case 0:
        {
            hkVector4 origin;
            origin.setZero4();
            sphere = hkSphere(origin, -1.0f);
        }
        break;
    case 1:
        sphere = hkSphere(points[-1], epsilon);
        break;
    case 2:
        sphere = makeSphere(points[-1], points[-2], epsilon);
        break;
    case 3:
        sphere = makeSphere(points[-1], points[-2], points[-3], epsilon);
        break;
    default:
        sphere = makeSphere(points[-1], points[-2], points[-3], points[-4], epsilon);
        return sphere;
    }
    for (int i = 0; i < count; ++i)
    {
        hkVector4 offset;
        offset.setSub4(points[i], sphere.getPosition());
        float dist = offset.length3();
        if (dist > sphere.getRadius())
        {
            for (int j = i; j > 0; --j)
            {
                hkVector4 tmp;
                reinterpret_cast<__vector4 &>(tmp) = reinterpret_cast<__vector4 const &>(points[j]);
                points[j] = points[j - 1];
                points[j - 1] = tmp;
            }
            sphere = miniSphereRecurseCall(points + 1, i, boundarySize + 1, epsilon);
        }
    }
    return sphere;
}

hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, float epsilon)
{
    hkVector4 u, v, w;
    u.setSub4(b, a);
    v.setMul4(0.5f, u);
    w.setAdd4(a, v);
    float radius = v.length3();
    return hkSphere(w, radius + epsilon);
}

hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, float epsilon)
{
    hkVector4 p1, a2, dir1;
    p1.setSub4(b, a);
    a2.setSub4(c, a);
    dir1.setCross(p1, a2);
    float div = dir1.dot3(dir1);
    hkVector4 v, c0;
    v.setZero4();
    c0.setCross(dir1, p1);
    v.addMul4(a2.lengthSquared3(), c0);
    c0.setCross(a2, dir1);
    v.addMul4(p1.lengthSquared3(), c0);
    hkVector4 pos;
    reinterpret_cast<__vector4 &>(pos) = reinterpret_cast<__vector4 const &>(a);
    v.setMul4(0.5f / div, v);
    pos.add4(v);
    float rad = v.length3();
    return hkSphere(pos, rad + epsilon);
}

hkSphere makeSphere(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d, float epsilon)
{
    hkVector4 a1, a2, dir1;
    a1.setSub4(b, a);
    a2.setSub4(c, a);
    dir1.setSub4(d, a);
    float v = a1(0) * (a2(1) * dir1(2) - a2(2) * dir1(1))
            - a1(1) * (a2(0) * dir1(2) - a2(2) * dir1(0))
            + a1(2) * (a2(0) * dir1(1) - a2(1) * dir1(0));
    hkVector4 c0, p1;
    c0.setZero4();
    p1.setCross(a1, a2);
    c0.addMul4(dir1.lengthSquared3(), p1);
    p1.setCross(dir1, a1);
    c0.addMul4(a2.lengthSquared3(), p1);
    p1.setCross(a2, dir1);
    c0.addMul4(a1.lengthSquared3(), p1);
    c0.setMul4(0.5f / v, c0);
    hkVector4 pos;
    pos.setAdd4(a, c0);
    float div = c0.length3();
    return hkSphere(pos, div + epsilon);
}

void hkPseudoRandomGenerator::getRandomVector01(hkVector4 & v)
{
    v(0) = getRandReal01();
    v(1) = getRandReal01();
    v(2) = getRandReal01();
    v(3) = getRandReal01();
}

float hkPseudoRandomGenerator::getRandReal01()
{
    float result = static_cast<float>(getRand32()) * (1.0f / 4294967296.0f);
    return result;
}

void hkMatrix3::getCols(hkVector4 & x, hkVector4 & y, hkVector4 & z) const
{
    x = getColumn(0);
    y = getColumn(1);
    z = getColumn(2);
}

/* ---------- private code */
