/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkinternal\hkPlaneEquationUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkinternal/hkgpConvexHull.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMath.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\ConvexHull\\hkPlaneEquationUtil.cpp"

hkResult hkPlaneEquationUtil::findTriPlaneIntersectionPoint(hkArray<hkVector4> const & planes, int a, int b, int c, IntersectionPoint & point)
{
    hkMatrix3 matrix;
    hkVector4 & col0 = matrix.getColumn(0);
    hkVector4 & c1 = matrix.getColumn(1);
    hkVector4 & c2 = matrix.getColumn(2);
    col0.setCross(planes[b], planes[c]);
    c1.setCross(planes[c], planes[a]);
    c2.setCross(planes[a], planes[b]);
    float det = col0.dot3(planes[a]);
    if (hkMath::fabs(det) < 1.192092896e-7f)
        return HK_FAILURE;

    hkVector4 rhs;
    rhs.set(-planes[a](3), -planes[b](3), -planes[c](3), 0.0f);
    point.m_position._setMul3(matrix, rhs);
    point.m_position.mul4(1.0f / det);
    point.m_a = a;
    point.m_b = b;
    point.m_c = c;
    point.sort();
    return HK_SUCCESS;
}

hkResult hkPlaneEquationUtil::findPlanarIntersections(hkVector4 const & direction, hkArray<hkVector4> const & planes, int a, int b, IntersectionPoint & start, IntersectionPoint & end)
{
    start.m_a = -1;
    start.m_b = -1;
    start.m_c = -1;
    end.m_a = -1;
    end.m_b = -1;
    end.m_c = -1;
    bool initialized = false;
    for (int i = 0; i < planes.getSize(); ++i)
    {
        if (i != a && i != b)
        {
            IntersectionPoint hit;
            if (findTriPlaneIntersectionPoint(planes, a, b, i, hit) == HK_SUCCESS)
            {
                if (!initialized)
                {
                    end.m_position.setAddMul4(hit.m_position, direction, -100000.0f);
                    start.m_position.setNeg4(end.m_position);
                    initialized = true;
                }
                {
                    hkVector4 diff;
                    diff.setSub4(end.m_position, hit.m_position);
                    float dot = planes[i].dot3(diff);
                    if (dot > -1.192092896e-7f)
                        end = hit;
                }
                {
                    hkVector4 offset;
                    offset.setSub4(start.m_position, hit.m_position);
                    {
                        float distance = planes[i].dot3(offset);
                        if (distance > -1.192092896e-7f)
                            start = hit;
                    }
                }
            }
        }
    }
    if (start.m_a == -1)
    {
        if (end.m_a != -1)
        {
            start.m_a = end.m_a;
            start.m_b = end.m_b;
            start.m_c = end.m_c;
        }
        else
            return HK_FAILURE;
    }
    if (end.m_a == -1)
    {
        if (start.m_a != -1)
        {
            end.m_a = start.m_a;
            end.m_b = start.m_b;
            end.m_c = start.m_c;
        }
        else
            return HK_FAILURE;
    }
    return HK_SUCCESS;
}

hkBool hkPlaneEquationUtil::isNextIntersectionPoint(hkVector4 const & direction, hkArray<hkVector4> const & planes, int a, int b, hkVector4 & point, hkArray<IntersectionPoint> & hits)
{
    bool found = false;
    float minDistance = 3.40282e38f;
    for (int i = 0; i < planes.getSize(); ++i)
    {
        if (i != a && i != b)
        {
            float dot = planes[i].dot3(direction);
            if (dot > 1.0e-8f)
            {
                point(3) = 1.0f;
                float distance = -planes[i].dot4(point);
                distance /= hkMath::fabs(dot);
                float tolerance = 1.0e-4f;
                if (distance < minDistance + tolerance)
                {
                    IntersectionPoint hit;
                    if (findTriPlaneIntersectionPoint(planes, a, b, i, hit) == HK_SUCCESS)
                    {
                        found = true;
                        if (hkMath::fabs(distance - minDistance) < tolerance)
                        {
                            hits.pushBack(hit);
                        }
                        else
                        {
                            hits.clear();
                            hits.pushBack(hit);
                            minDistance = distance;
                        }
                    }
                }
            }
        }
    }
    return found;
}

hkResult hkPlaneEquationUtil::getStartingPoint(hkArray<hkVector4> const & planes, int & a, int & b, IntersectionPoint & start, IntersectionPoint & end)
{
    bool foundPointOnHull = false;
    hkInplaceArray<hkpPlaneEqnIndexPair, 32> visited;
    while (!foundPointOnHull)
    {
        hkpPlaneEqnIndexPair best;
        best.m_a = -1;
        best.m_b = -1;
        {
            float bestDot = -3.40282e38f;
            for (int i = 0; i < planes.getSize(); ++i)
            {
                for (int j = i + 1; j < planes.getSize(); ++j)
                {
                    float dot = planes[i].dot3(planes[j]);
                    if (dot > bestDot && dot < 0.9f)
                    {
                        hkpPlaneEqnIndexPair pair;
                        pair.m_a = i;
                        pair.m_b = j;
                        if (visited.indexOf(pair) == -1)
                        {
                            bestDot = dot;
                            a = i;
                            b = j;
                            best.m_a = i;
                            best.m_b = j;
                        }
                    }
                }
            }
            if (best.m_a == -1)
                return HK_FAILURE;
            visited.pushBack(best);
            hkVector4 direction;
            direction.setCross(planes[a], planes[b]);
            if (findPlanarIntersections(direction, planes, a, b, end, start) == HK_FAILURE)
                return HK_FAILURE;
            {
                hkVector4 diff;
                diff.setSub4(end.m_position, start.m_position);
                float dot = direction.dot3(diff);
                if (dot > -1.192092896e-7f)
                    foundPointOnHull = true;
            }
        }
    }
#line 359
    HK_ASSERT2(0xadbee333, foundPointOnHull, "Must be true");
    return HK_SUCCESS;
}

hkResult hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(hkArray<hkVector4> const & planes, hkArray<hkVector4> & vertices)
{
    if (planes.getSize() >= 4)
    {
        hkgpConvexHull hull;
        if (hull.buildFromPlanes(&planes[0], planes.getSize(), hkgpConvexHull::BuildConfig()) != -1)
        {
            hull.fetchPositions(hkgpConvexHull::SOURCE, vertices);
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

void hkPlaneEquationUtil::calculateIntersectionLine(hkArray<hkVector4> const & planes, int a, int b, int c, hkVector4 & direction)
{
    direction.setCross(planes[a], planes[b]);
    float dot = direction.dot3(planes[c]);
    if (dot > 0.0f)
        direction.setNeg4(direction);
}

void hkPlaneEquationUtil::walkAlongEdge(VisitedEdge & edge, hkArray<hkVector4> const & planes, hkArray<VisitedEdge> & visited, hkArray<hkVector4> & vertices)
{
    if (visited.indexOf(edge) == -1)
    {
        visited.pushBack(edge);
        hkArray<IntersectionPoint> hits;
        if (isNextIntersectionPoint(edge.m_direction, planes, edge.m_a, edge.m_b, *edge.m_point, hits))
        {
            vertices.pushBack(hits[0].m_position);
            for (int i = 0; i < hits.getSize(); ++i)
            {
                VisitedEdge edgeAC;
                edgeAC.m_a = hits[i].m_a;
                edgeAC.m_b = hits[i].m_c;
                edgeAC.m_point = &hits[i].m_position;
                calculateIntersectionLine(planes, hits[i].m_a, hits[i].m_c, hits[i].m_b, edgeAC.m_direction);
                walkAlongEdge(edgeAC, planes, visited, vertices);
                VisitedEdge edgeBC;
                edgeBC.m_a = hits[i].m_b;
                edgeBC.m_b = hits[i].m_c;
                edgeBC.m_point = &hits[i].m_position;
                calculateIntersectionLine(planes, hits[i].m_b, hits[i].m_c, hits[i].m_a, edgeBC.m_direction);
                walkAlongEdge(edgeBC, planes, visited, vertices);
            }
        }
    }
}

void hkPlaneEquationUtil::weldXsortedVertices(float tolerance, hkArray<hkVector4> & vertices, int & count)
{
    hkVector4 * current = vertices.begin();
    hkVector4 * output = vertices.begin();
    for (int i = vertices.getSize() - 1; i >= 0; --i)
    {
        for (hkVector4 * p = output - 1; ; --p)
        {
            if (p < vertices.begin() || (*p)(0) < (*current)(0) - 0.01f)
            {
                *output++ = *current;
                break;
            }
            hkVector4 diff;
            diff.setSub4(*p, *current);
            if (diff.lengthSquared3() < tolerance)
            {
                for (int j = i - 1; j >= 0; --j)
                {
                    hkVector4 next;
                    next.setSub4(*p, current[1]);
                    if (next.lengthSquared3() < tolerance)
                    {
                        ++current;
                        --i;
                    }
                    else
                        break;
                }
                break;
            }
        }
        ++current;
    }
    count = output - vertices.begin();
    vertices.setSize(count);
}

void hkPlaneEquationUtil::IntersectionPoint::sort()
{
    if (m_a > m_b)
        hkAlgorithm::swap(m_a, m_b);
}

hkBool hkPlaneEquationUtil::hkpPlaneEqnIndexPair::operator==(hkpPlaneEqnIndexPair const & other)
{
    return m_a == other.m_a && m_b == other.m_b;
}

hkBool hkPlaneEquationUtil::VisitedEdge::operator==(VisitedEdge const & other)
{
    return (m_a == other.m_a && m_b == other.m_b) || (m_b == other.m_a && m_a == other.m_b);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static enum hkResult hkPlaneEquationUtil::findTriPlaneIntersectionPoint(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, int, struct hkPlaneEquationUtil::IntersectionPoint &);
// public: static enum hkResult hkPlaneEquationUtil::findPlanarIntersections(class hkVector4const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, struct hkPlaneEquationUtil::IntersectionPoint &, struct hkPlaneEquationUtil::IntersectionPoint &);
// public: static class hkBool hkPlaneEquationUtil::isNextIntersectionPoint(class hkVector4const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, class hkVector4&, class hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator> &);
// public: static enum hkResult hkPlaneEquationUtil::getStartingPoint(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int &, int &, struct hkPlaneEquationUtil::IntersectionPoint &, struct hkPlaneEquationUtil::IntersectionPoint &);
// public: static enum hkResult hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// public: static void hkPlaneEquationUtil::calculateIntersectionLine(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, int, class hkVector4&);
// public: static void hkPlaneEquationUtil::walkAlongEdge(struct hkPlaneEquationUtil::VisitedEdge &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkArray<struct hkPlaneEquationUtil::VisitedEdge, struct hkContainerHeapAllocator> &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// private: static void hkPlaneEquationUtil::weldXsortedVertices(float, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &, int &);
// public: void hkPlaneEquationUtil::IntersectionPoint::sort(void);
// public: struct hkPlaneEquationUtil::IntersectionPoint & hkPlaneEquationUtil::IntersectionPoint::operator=(struct hkPlaneEquationUtil::IntersectionPoint const &);
// public: hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::IntersectionPoint const &);
// public: hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &);
// public: void hkArray<struct hkPlaneEquationUtil::VisitedEdge, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::VisitedEdge const &);
// public: hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>(void);
// public: struct hkPlaneEquationUtil::IntersectionPoint & hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::operator[](int);
// public: int hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::getSize(void) const;
// public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::clear(void);
// public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::IntersectionPoint const &);
// public: hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::~hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::~hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>(void);
// public: int hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::indexOf(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, int, int) const;
// public: class hkBool hkPlaneEquationUtil::hkpPlaneEqnIndexPair::operator==(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &);
// public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &);
// public: hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::~hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>(void);
// public: hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>(int);
// public: int hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::indexOf(struct hkPlaneEquationUtil::VisitedEdge const &, int, int) const;
// public: class hkBool hkPlaneEquationUtil::VisitedEdge::operator==(struct hkPlaneEquationUtil::VisitedEdge const &);
// public: void hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::VisitedEdge const &);
// public: void hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int);
// public: void hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::getCapacity(void) const;
// public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkPlaneEquationUtil::IntersectionPoint>(struct hkPlaneEquationUtil::IntersectionPoint *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::IntersectionPoint>(struct hkPlaneEquationUtil::IntersectionPoint *, int, struct hkPlaneEquationUtil::IntersectionPoint const &, struct hkTraitBool<0>);
// public: hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int);
// public: hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::~hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(void);
// public: int hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::getCapacity(void) const;
// public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::getCapacity(void) const;
// public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::VisitedEdge>(struct hkPlaneEquationUtil::VisitedEdge *, int, struct hkPlaneEquationUtil::VisitedEdge const &, struct hkTraitBool<0>);
// public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, struct hkTraitBool<0>);

//public: static enum hkResult hkPlaneEquationUtil::findTriPlaneIntersectionPoint(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, int, struct hkPlaneEquationUtil::IntersectionPoint &)
//{
//    mangled_ppc("?findTriPlaneIntersectionPoint@hkPlaneEquationUtil@@SA?AW4hkResult@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@HHHAAUIntersectionPoint@1@@Z");
//};

//public: static enum hkResult hkPlaneEquationUtil::findPlanarIntersections(class hkVector4const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, struct hkPlaneEquationUtil::IntersectionPoint &, struct hkPlaneEquationUtil::IntersectionPoint &)
//{
//    mangled_ppc("?findPlanarIntersections@hkPlaneEquationUtil@@SA?AW4hkResult@@ABVhkVector4@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@HHAAUIntersectionPoint@1@2@Z");
//};

//public: static class hkBool hkPlaneEquationUtil::isNextIntersectionPoint(class hkVector4const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, class hkVector4&, class hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?isNextIntersectionPoint@hkPlaneEquationUtil@@SA?AVhkBool@@ABVhkVector4@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@HHAAV3@AAV?$hkArray@UIntersectionPoint@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static enum hkResult hkPlaneEquationUtil::getStartingPoint(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int &, int &, struct hkPlaneEquationUtil::IntersectionPoint &, struct hkPlaneEquationUtil::IntersectionPoint &)
//{
//    mangled_ppc("?getStartingPoint@hkPlaneEquationUtil@@SA?AW4hkResult@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@AAH1AAUIntersectionPoint@1@2@Z");
//};

//public: static enum hkResult hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getConvexVerticesFromPlaneEquations@hkPlaneEquationUtil@@SA?AW4hkResult@@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@AAV3@@Z");
//};

//public: static void hkPlaneEquationUtil::calculateIntersectionLine(class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, int, int, int, class hkVector4&)
//{
//    mangled_ppc("?calculateIntersectionLine@hkPlaneEquationUtil@@SAXABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@HHHAAVhkVector4@@@Z");
//};

//public: static void hkPlaneEquationUtil::walkAlongEdge(struct hkPlaneEquationUtil::VisitedEdge &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> const &, class hkArray<struct hkPlaneEquationUtil::VisitedEdge, struct hkContainerHeapAllocator> &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?walkAlongEdge@hkPlaneEquationUtil@@SAXAAUVisitedEdge@1@ABV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@AAV?$hkArray@UVisitedEdge@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@AAV3@@Z");
//};

//private: static void hkPlaneEquationUtil::weldXsortedVertices(float, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &, int &)
//{
//    mangled_ppc("?weldXsortedVertices@hkPlaneEquationUtil@@CAXMAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@AAH@Z");
//};

//public: void hkPlaneEquationUtil::IntersectionPoint::sort(void)
//{
//    mangled_ppc("?sort@IntersectionPoint@hkPlaneEquationUtil@@QAAXXZ");
//};

//public: struct hkPlaneEquationUtil::IntersectionPoint & hkPlaneEquationUtil::IntersectionPoint::operator=(struct hkPlaneEquationUtil::IntersectionPoint const &)
//{
//    mangled_ppc("??4IntersectionPoint@hkPlaneEquationUtil@@QAAAAU01@ABU01@@Z");
//};

//public: hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UIntersectionPoint@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::IntersectionPoint const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@UIntersectionPoint@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAAXABUIntersectionPoint@hkPlaneEquationUtil@@@Z");
//};

//public: hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@$0CA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAAXABUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@Z");
//};

//public: void hkArray<struct hkPlaneEquationUtil::VisitedEdge, struct hkContainerHeapAllocator>::pushBack(struct hkPlaneEquationUtil::VisitedEdge const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@UVisitedEdge@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAAXABUVisitedEdge@hkPlaneEquationUtil@@@Z");
//};

//public: hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAA@XZ");
//};

//public: struct hkPlaneEquationUtil::IntersectionPoint & hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAAAAUIntersectionPoint@hkPlaneEquationUtil@@H@Z");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::IntersectionPoint const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAAXAAVhkMemoryAllocator@@ABUIntersectionPoint@hkPlaneEquationUtil@@@Z");
//};

//public: hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::~hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UIntersectionPoint@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::~hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::indexOf(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QBAHABUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@HH@Z");
//};

//public: class hkBool hkPlaneEquationUtil::hkpPlaneEqnIndexPair::operator==(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &)
//{
//    mangled_ppc("??8hkpPlaneEqnIndexPair@hkPlaneEquationUtil@@QAA?AVhkBool@@ABU01@@Z");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QAAXAAVhkMemoryAllocator@@ABUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@Z");
//};

//public: hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::~hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@$0CA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::indexOf(struct hkPlaneEquationUtil::VisitedEdge const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@UVisitedEdge@hkPlaneEquationUtil@@@@QBAHABUVisitedEdge@hkPlaneEquationUtil@@HH@Z");
//};

//public: class hkBool hkPlaneEquationUtil::VisitedEdge::operator==(struct hkPlaneEquationUtil::VisitedEdge const &)
//{
//    mangled_ppc("??8VisitedEdge@hkPlaneEquationUtil@@QAA?AVhkBool@@ABU01@@Z");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::_pushBack(class hkMemoryAllocator &, struct hkPlaneEquationUtil::VisitedEdge const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@UVisitedEdge@hkPlaneEquationUtil@@@@QAAXAAVhkMemoryAllocator@@ABUVisitedEdge@hkPlaneEquationUtil@@@Z");
//};

//public: void hkArray<struct hkPlaneEquationUtil::IntersectionPoint, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UIntersectionPoint@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int)
//{
//    mangled_ppc("??0?$hkArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAA@PAUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@HH@Z");
//};

//public: void hkArray<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::IntersectionPoint>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UIntersectionPoint@hkPlaneEquationUtil@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkPlaneEquationUtil::IntersectionPoint>(struct hkPlaneEquationUtil::IntersectionPoint *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UIntersectionPoint@hkPlaneEquationUtil@@@hkArrayUtil@@SAXPAUIntersectionPoint@hkPlaneEquationUtil@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::IntersectionPoint>(struct hkPlaneEquationUtil::IntersectionPoint *, int, struct hkPlaneEquationUtil::IntersectionPoint const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@UIntersectionPoint@hkPlaneEquationUtil@@@hkArrayUtil@@SAXPAUIntersectionPoint@hkPlaneEquationUtil@@HABU12@U?$hkTraitBool@$0A@@@@Z");
//};

//public: hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QAA@PAUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@HH@Z");
//};

//public: hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::~hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@hkArrayUtil@@SAXPAUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@HABU12@U?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkPlaneEquationUtil::VisitedEdge>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UVisitedEdge@hkPlaneEquationUtil@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkPlaneEquationUtil::VisitedEdge>(struct hkPlaneEquationUtil::VisitedEdge *, int, struct hkPlaneEquationUtil::VisitedEdge const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@UVisitedEdge@hkPlaneEquationUtil@@@hkArrayUtil@@SAXPAUVisitedEdge@hkPlaneEquationUtil@@HABU12@U?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(struct hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@@hkArrayUtil@@SAXPAUhkpPlaneEqnIndexPair@hkPlaneEquationUtil@@HU?$hkTraitBool@$0A@@@@Z");
//};

