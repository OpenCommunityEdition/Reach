/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#define HK_GEOMETRY_PROCESSING_INTERNAL
#include "havok/hkinternal/hkGeometryProcessingInternal.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool hkGeometryProcessing::intersectPlanes(
    hkVector4 const & p0,
    hkVector4 const & p1,
    hkVector4 const & p2,
    hkVector4 & intersection)
{
    hkMatrix3 m;
    hkVector4 b;
    b.set(-p0.getSimdAt(3), -p1.getSimdAt(3), -p2.getSimdAt(3), 0.0f);
    m.setRows(p0, p1, p2);
    if (m.invert(HK_REAL_EPSILON) == HK_SUCCESS)
    {
        m.multiplyVector(b, intersection);
        return true;
    }
    return false;
}

bool hkGeometryProcessing::intersectLineWithPlane(
    hkVector4 const & x0,
    hkVector4 const & x1,
    hkVector4 const & plane,
    float & toi)
{
    hkVector4 d;
    d.setSub4(x1, x0);
    hkSimdReal denom = plane.dot3(d);
    if (denom * denom > HK_REAL_EPSILON)
    {
        toi = -(plane.dot3(x0) + plane.getSimdAt(3)) / denom;
        return true;
    }
    return false;
}

float hkGeometryProcessing::squaredDistanceFromPointToLine(
    hkVector4 const & p,
    hkVector4 const & p0,
    hkVector4 const & p1,
    float & toi)
{
    hkVector4 x;
    x.setSub4(p0, p);
    hkVector4 d;
    d.setSub4(p1, p0);
    toi = -d.dot3(x) / d.lengthSquared3();
    if (toi < 0.0f)
    {
        toi = 0.0f;
    }
    else if (toi > 1.0f)
    {
        toi = 1.0f;
    }
    hkVector4 closest;
    closest.setAddMul4(x, d, toi);
    return closest.lengthSquared3();
}

float hkGeometryProcessing::squaredDistanceFromPointToLine(
    hkVector4 const & p,
    hkVector4 const & p0,
    hkVector4 const & p1,
    hkVector4 & normalOut,
    float * baryOut)
{
    hkVector4 x;
    x.setSub4(p0, p);
    hkVector4 d;
    d.setSub4(p1, p0);
    float v = hkMath::clamp<float>(-d.dot3(x) / d.lengthSquared3(), 0.0f, 1.0f);
    hkVector4 closest;
    closest.setAddMul4(x, d, v);
    normalOut.setMul4(-1.0f, closest);
    if (baryOut)
    {
        *baryOut = v;
    }
    return closest.lengthSquared3();
}

float hkGeometryProcessing::squaredDistanceFromPointToTriangle(
    hkVector4 const & p,
    hkVector4 const & p0,
    hkVector4 const & p1,
    hkVector4 const & p2,
    hkVector4 & normalOut,
    hkVector4 * baryOut)
{
    hkVector4 plane = planeEquation(p0, p1, p2, true);
    float dist = plane.dot3(p) + plane.getSimdAt(3);
    hkVector4 proj;
    proj.setAddMul4(p, plane, -dist);
    if (crossOffset(proj, p0, p1).dot3(plane) > 0.0f &&
        crossOffset(proj, p1, p2).dot3(plane) > 0.0f &&
        crossOffset(proj, p2, p0).dot3(plane) > 0.0f)
    {
        normalOut = plane;
        if (baryOut)
        {
            baryOut->set(1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f, 0.0f);
        }
        if (dist < 0.0f)
        {
            normalOut.mul4(-1.0f);
        }
        return dist * dist;
    }
    else
    {
        float bary[3];
        float distances[3];
        int best;
        hkVector4 normals[3];
        distances[0] = squaredDistanceFromPointToLine(p, p0, p1, normals[0], &bary[0]);
        distances[1] = squaredDistanceFromPointToLine(p, p1, p2, normals[1], &bary[1]);
        distances[2] = squaredDistanceFromPointToLine(p, p2, p0, normals[2], &bary[2]);
        best = (distances[0] < distances[1]) ? (distances[0] < distances[2] ? 0 : 2) : (distances[1] < distances[2] ? 1 : 2);
        normalOut = normals[best];
        if (baryOut)
        {
            switch (best)
            {
            case 0:
                baryOut->set(1.0f - bary[0], bary[0], 0.0f, 0.0f);
                break;
            case 1:
                baryOut->set(0.0f, 1.0f - bary[1], bary[1], 0.0f);
                break;
            case 2:
                baryOut->set(bary[2], 0.0f, 1.0f - bary[2], 0.0f);
                break;
            }
        }
        return distances[best];
    }
}

float hkGeometryProcessing::nearestDistanceBetweenLines(
    hkVector4 const & a0,
    hkVector4 const & a1,
    hkVector4 const & b0,
    hkVector4 const & b1,
    float & u,
    float & v)
{
    hkVector4 da;
    da.setSub4(a1, a0);
    hkVector4 ab;
    ab.setSub4(b0, a0);
    hkVector4 db;
    db.setSub4(b1, b0);
    float l2a = da.dot3(db);
    float dbab = da.dot3(ab);
    float l2b = db.dot3(ab);
    float dab = da.lengthSquared3();
    float daab = db.lengthSquared3();
    float denom = -(l2a * l2a) + dab * daab;
    if (hkMath::fabs(denom) > HK_REAL_EPSILON)
    {
        float num = -l2a * dbab + dab * l2b;
        v = hkMath::clamp<float>(-num / denom, 0.0f, 1.0f);
        hkVector4 a;
        a.setAddMul4(b0, db, v);
        hkVector4 pb_a0;
        pb_a0.setSub4(a0, a);
        u = hkMath::clamp<float>(-(pb_a0.dot3(da) / da.lengthSquared3()), 0.0f, 1.0f);
        hkVector4 pa;
        pa.setAddMul4(a0, da, u);
        return pa.distanceTo3(a);
    }
    else
    {
        v = 0.0f;
        u = 0.0f;
        return HK_REAL_MAX;
    }
}

bool hkGeometryProcessing::checkPointInsideTriangle(
    hkVector4 const & p,
    hkVector4 const & a,
    hkVector4 const & b,
    hkVector4 const & c,
    float epsilon)
{
    hkVector4 n = crossOffset(a, b, c);
    if (crossOffset(p, a, b).dot3(n) < epsilon)
    {
        return false;
    }
    if (crossOffset(p, b, c).dot3(n) < epsilon)
    {
        return false;
    }
    if (crossOffset(p, c, a).dot3(n) < epsilon)
    {
        return false;
    }
    return true;
}

void hkGeometryProcessing::buildTransposedArray(
    hkArray<hkVector4> const & vertices,
    hkArray<TransposedVectors> & output)
{
    hkVector4 batch[4];
    reinterpret_cast<__vector4 &>(batch[0]) = reinterpret_cast<__vector4 const &>(hkVector4::getZero());
    reinterpret_cast<__vector4 &>(batch[1]) = reinterpret_cast<__vector4 const &>(hkVector4::getZero());
    reinterpret_cast<__vector4 &>(batch[2]) = reinterpret_cast<__vector4 const &>(hkVector4::getZero());
    reinterpret_cast<__vector4 &>(batch[3]) = reinterpret_cast<__vector4 const &>(hkVector4::getZero());
    TransposedVectors * p;
    int count = 0;
    p = output.expandBy(((vertices.getSize() + 3) & ~3) >> 2);
    for (int i = 0, ni = vertices.getSize(); i < ni; ++i)
    {
        batch[count++] = vertices[i];
        if (count == 4)
        {
            p->m_x.set(batch[0](0), batch[1](0), batch[2](0), batch[3](0));
            p->m_y.set(batch[0](1), batch[1](1), batch[2](1), batch[3](1));
            p->m_z.set(batch[0](2), batch[1](2), batch[2](2), batch[3](2));
            count = 0;
            ++p;
        }
    }
    if (count)
    {
        while (count < 4)
        {
            batch[count++] = batch[0];
        }
        p->m_x.set(batch[0](0), batch[1](0), batch[2](0), batch[3](0));
        p->m_y.set(batch[0](1), batch[1](1), batch[2](1), batch[3](1));
        p->m_z.set(batch[0](2), batch[1](2), batch[2](2), batch[3](2));
    }
}

void hkGeometryProcessing::getSupportingVertex(
    hkArray<TransposedVectors> const & transposedVertices,
    hkVector4 const & direction,
    hkVector4 & vertexOut)
{
    static __vector4 const s_inc = { 4.0f, 4.0f, 4.0f, 4.0f };
    static __vector4 const s_idx = { 0.5f, 1.5f, 2.5f, 3.5f };
    unsigned int idx;
    hkVector4 norm;
    norm.set(-HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX);
    hkVector4 lo;
    lo = s_idx;
    hkVector4 ny;
    ny = s_inc;
    hkVector4 prev;
    prev.setZero4();
    TransposedVectors const * ib = &transposedVertices[0];
    int pEnd = transposedVertices.getSize() * 4;
    hkVector4 fc;
    fc.setBroadcast(direction, 0);
    hkVector4 size4;
    size4.setBroadcast(direction, 1);
    hkVector4 bestM;
    bestM.setBroadcast(direction, 2);
    for (int ya = 0; ya < pEnd; ++ib, ya += 4)
    {
        hkVector4 mid;
        mid.setMul4(fc, ib->m_x);
        hkVector4 iVec;
        iVec.setMul4(size4, ib->m_y);
        hkVector4 axis;
        axis.setAdd4(mid, iVec);
        hkVector4 sd;
        sd.setMul4(bestM, ib->m_z);
        axis.add4(sd);
        hkVector4Comparison dy = norm.compareLessThan4(axis);
        norm.select32(norm, axis, dy);
        prev.select32(prev, lo, dy);
        lo.setAdd4(lo, ny);
    }
    int topDot = norm(0) > norm(1) ? 0 : 1;
    int maxK = norm(2) > norm(3) ? 2 : 3;
    int next = norm(topDot) > norm(maxK) ? topDot : maxK;
    idx = static_cast<unsigned int>(static_cast<int>(prev(next)));
    int pVal = idx & 3;
    ib = &transposedVertices[idx >> 2];
    vertexOut.set(ib->m_x(pVal), ib->m_y(pVal), ib->m_z(pVal), 0.0f);
    vertexOut.setInt24W(idx);
}

bool hkGeometryProcessingInternals::generateRandomDistribution(
    hkgpMesh const & mesh,
    int numPoints,
    hkArray<hkVector4> & points,
    hkPseudoRandomGenerator & prng)
{
    hkAabb const box = mesh.getBoundingBox();
    hkVector4 origin;
    reinterpret_cast<__vector4 &>(origin) = reinterpret_cast<__vector4 const &>(box.m_min);
    hkVector4 extents;
    extents.setSub4(box.m_max, box.m_min);
    int trials = 0;
    int maxFails = numPoints * 8;
    while (numPoints != 0)
    {
        hkVector4 p;
        reinterpret_cast<__vector4 &>(p) = reinterpret_cast<__vector4 const &>(hkVector4::getZero());
        bool inVolume = true;
        prng.getRandomVector01(p);
        p.setAddMul4(origin, extents, p);
        hkVector4 closest;
        mesh.squaredDistanceToPoint(p, closest, &inVolume);
        if (inVolume)
        {
            p(3) = 1.0f;
            points.pushBack(p);
            --numPoints;
            trials = 0;
        }
        else if (++trials > maxFails)
        {
            break;
        }
    }
    return numPoints == 0;
}

bool hkGeometryProcessing::generateRandomDistribution(
    hkGeometry const & geometry,
    int numPoints,
    hkArray<hkVector4> & points,
    int seed)
{
    return generateUniformDistribution(geometry, numPoints, points, seed, 0, 0);
}

bool hkGeometryProcessing::generateUniformDistribution(
    hkGeometry const & geometry,
    int numPoints,
    hkArray<hkVector4> & points,
    int maxIterations,
    int seed,
    IFunction_4_1 const * densityFunction)
{
    static ConstFunction<IFunction_4_1> const unityFunction(1.0f);
    hkPseudoRandomGenerator generator(seed);
    if (!densityFunction)
    {
        densityFunction = &unityFunction;
    }
    hkgpMesh mesh;
    mesh.appendFromGeometry(geometry);
    mesh.assignVertexNormals();
    mesh.rebuildTrianglesTree();
    int base = points.getSize();
    if (!hkGeometryProcessingInternals::generateRandomDistribution(mesh, numPoints, points, generator))
    {
        return false;
    }
    if (maxIterations > 0)
    {
        hkVector4 * pts = &points[base];
        hkArray<unsigned int> boxes;
        hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int> tree;
        boxes.setSize(numPoints);
        hkArray<hkAabb> indices;
        hkArray<void *> userData;
        for (int i = 0; i < numPoints; ++i)
        {
            hkAabb aabb;
            hkAabbUtil::calcAabb(pts[i], 0.0f, aabb);
            indices.pushBack(aabb);
            userData.pushBack(&pts[i]);
            float d = densityFunction->evaluate(pts[i]);
            pts[i].mul4(d);
            pts[i](3) = d;
        }
        tree.build(indices.begin(), userData.begin(), indices.getSize(), boxes);
        hkArray<hkVector4> samples;
        int batchSize = hkMath::clamp(numPoints * 2, 256, 8192);
        samples.reserveExactly(batchSize);
        for (int iter = 0; iter < maxIterations; ++iter)
        {
            samples.clear();
            if (!hkGeometryProcessingInternals::generateRandomDistribution(mesh, batchSize, samples, generator))
            {
                return false;
            }
            for (int i = 0; i < samples.getSize(); ++i)
            {
                hkGeometryProcessingInternals::NearestFeaturePolicy policy(samples[i], HK_REAL_MAX);
                hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::queryClosestPoint(&tree, samples[i], &policy);
                if (policy.m_leaf)
                {
                    hkVector4 * site = policy.m_leaf->getLeafData<hkVector4 *>();
                    float d = densityFunction->evaluate(samples[i]);
                    samples[i].mul4(d);
                    samples[i](3) = d;
                    site->add4(samples[i]);
                }
            }
            for (int i = 0; i < numPoints; ++i)
            {
                pts[i].mul4(1.0f / pts[i](3));
                hkAabb aabb;
                hkAabbUtil::calcAabb(pts[i], 0.0f, aabb);
                tree.update(boxes[i], aabb);
                float d = densityFunction->evaluate(pts[i]);
                pts[i].mul4(d);
                pts[i](3) = d;
            }
        }
    }
    return true;
}

void hkGeometryProcessing::normalizeAspectRatio(hkAabb & box)
{
    hkVector4 halfExtents;
    box.getHalfExtents(halfExtents);
    hkVector4 center;
    box.getCenter(center);
    float maxSize = halfExtents(halfExtents.getMajorAxis());
    halfExtents.set(maxSize, maxSize, maxSize, 0.0f);
    box.m_min.setSub4(center, halfExtents);
    box.m_max.setAdd4(center, halfExtents);
}

void hkAabbUtil::calcAabb(hkVector4 const & center, float radius, hkAabb & bounds)
{
    hkVector4 r;
    r.setAll(radius);
    bounds.m_min.setSub4(center, r);
    bounds.m_max.setAdd4(center, r);
    bounds.m_min(3) = 0.0f;
    bounds.m_max(3) = 0.0f;
}

/* ---------- private code */
