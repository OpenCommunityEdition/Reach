/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpTriangleUtil.h"

#include "havok/hkbase/hkMathTypes.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkpTriangleUtil::rayIntersect(float & t, float & u, float & v, hkVector4 const & origin, hkVector4 const & direction,
                                     hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkBool cull)
{
    hkVector4 edge1, edge2, pvec;

    edge1.setSub4(b, a);
    edge2.setSub4(c, a);
    pvec.setCross(direction, edge2);
    float det = edge1.dot3(pvec);

    if (cull)
    {
        if (det < 0.0001f)
            return false;
    }
    else if (det > -0.0001f && det < 0.0001f)
        return false;

    float inv_det = 1.0f / det;
    hkVector4 tvec;
    tvec.setSub4(origin, a);
    u = tvec.dot3(pvec);
    if (u < 0.0f || u > det)
        return false;

    hkVector4 qvec;
    qvec.setCross(tvec, edge1);
    v = direction.dot3(qvec);
    if (v < 0.0f || u + v > det)
        return false;

    t = edge2.dot3(qvec);
    t *= inv_det;
    u *= inv_det;
    v *= inv_det;
    return true;
}

hkBool hkpTriangleUtil::isDegenerate(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, float tolerance)
{
    hkVector4 crossB;
    {
        hkVector4 edgeAB, edgeAC, crossA;
        edgeAB.setSub4(a, b);
        edgeAC.setSub4(a, c);
        crossA.setCross(edgeAB, edgeAC);

        hkVector4 edgeBA, bc;
        edgeBA.setSub4(b, a);
        bc.setSub4(b, c);
        crossB.setCross(edgeBA, bc);

        if (crossA.lengthSquared3() < tolerance || crossB.lengthSquared3() < tolerance)
            return true;
    }

    {
        hkVector4 Q, R;
        Q.setSub4(a, b);
        R.setSub4(c, b);
        float QQ = Q.lengthSquared3();
        float RR = R.lengthSquared3();
        float QR = R.dot3(Q);
        float QQRR = QQ * RR;
        float QRQR = QR * QR;
        float determinant = QQRR - QRQR;
        if (determinant == 0.0f)
            return true;
    }
    return false;
}

/* ---------- private code */

/* ---------- reverse engineering */

// float hkDefaultTriangleDegeneracyTolerance; // "?hkDefaultTriangleDegeneracyTolerance@@3MA"

// public: static class hkBool hkpTriangleUtil::rayIntersect(float &, float &, float &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkBool);
// public: static class hkBool hkpTriangleUtil::isDegenerate(class hkVector4const &, class hkVector4const &, class hkVector4const &, float);

//public: static class hkBool hkpTriangleUtil::rayIntersect(float &, float &, float &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkBool)
//{
//    mangled_ppc("?rayIntersect@hkpTriangleUtil@@SA?AVhkBool@@AAM00ABVhkVector4@@1111V2@@Z");
//};

//public: static class hkBool hkpTriangleUtil::isDegenerate(class hkVector4const &, class hkVector4const &, class hkVector4const &, float)
//{
//    mangled_ppc("?isDegenerate@hkpTriangleUtil@@SA?AVhkBool@@ABVhkVector4@@00M@Z");
//};

