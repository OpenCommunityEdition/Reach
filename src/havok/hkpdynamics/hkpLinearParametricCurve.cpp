/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"

#include "havok\hkpdynamics\hkpLinearParametricCurve.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Constraint\\Bilateral\\PointToPath\\hkpLinearParametricCurve.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpParametricCurve::hkpParametricCurve()
    : hkReferencedObject()
{
}

void * hkpParametricCurve::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkpParametricCurve * object = static_cast<hkpParametricCurve *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

hkpLinearParametricCurve::hkpLinearParametricCurve()
    : m_smoothingFactor(0.01f), m_closedLoop(false)
{
    m_dirNotParallelToTangentAlongWholePath.set(0.0f, 1.0f, 0.0f, 0.0f);
}

void hkpLinearParametricCurve::getPoint(float t, hkVector4 & point) const
{
    int start;
    if (t < 0.0f)
    {
        start = 0;
    }
    else
    {
        start = hkMath::hkFloatToInt(t);
    }
    int end = start + 1;
    float interpolation = t - start;
    if (end < m_points.getSize())
    {
        point.setInterpolate4(m_points[start], m_points[end], interpolation);
    }
    else
    {
        point = m_points[start];
    }
}

void hkpLinearParametricCurve::setClosedLoop(hkBool closed)
{
    m_closedLoop = closed;
}

hkBool hkpLinearParametricCurve::isClosedLoop() const
{
    return m_closedLoop;
}

float hkpLinearParametricCurve::getNearestPoint(float t, hkVector4 const & point, hkVector4 & nearest) const
{
#line 67
    HK_ASSERT(0x5967b43a, m_points.getSize() > 1);
    if (t < 0.0f)
    {
        t = 0.0f;
    }
    int start = hkMath::hkFloatToInt(t);
    int end = start + 1;
    if (end >= m_points.getSize())
    {
        end = m_points.getSize() - 1;
        start = end - 1;
    }
    float parameter = 0.0f;
    for (;;)
    {
        hkVector4 directionAB;
        hkVector4 offsetFromStart;
        directionAB.setSub4(m_points[end], m_points[start]);
        offsetFromStart.setSub4(point, m_points[start]);
        parameter = directionAB.dot3(offsetFromStart);
        float squaredLen = directionAB.dot3(directionAB);
        parameter /= squaredLen;
        if (parameter < 0.0f)
        {
            if (start == 0)
            {
                break;
            }
            else
            {
                --start;
                --end;
                continue;
            }
        }
        hkVector4 offsetFromEnd;
        offsetFromEnd.setSub4(point, m_points[end]);
        float dot1 = directionAB.dot3(offsetFromEnd);
        if (dot1 <= 0.0f)
        {
            break;
        }
        int nextPoint = end + 1;
        if (nextPoint >= m_points.getSize())
        {
            break;
        }
        hkVector4 nextDir;
        nextDir.setSub4(m_points[nextPoint], m_points[end]);
        float projBCVal = nextDir.dot3(offsetFromEnd);
        if (projBCVal > 0.0f)
        {
            ++start;
            ++end;
            continue;
        }
        directionAB.normalize3();
        nextDir.normalize3();
        float distAB = offsetFromEnd.dot3(directionAB);
        float nextDist = offsetFromEnd.dot3(nextDir);
        if (-nextDist > distAB)
        {
            parameter = 0.99f;
            break;
        }
        else
        {
            ++start;
            ++end;
            directionAB = nextDir;
            parameter = 0.01f;
            break;
        }
    }
    float result = start + parameter;
    nearest.setInterpolate4(m_points[start], m_points[end], parameter);
    if (m_closedLoop)
    {
        float last = static_cast<float>(m_points.getSize() - 1);
        if (result < 0.25f)
        {
            result = last - (1.0f - result);
            result = getNearestPoint(result, point, nearest);
        }
        else if (result > last - 0.25f)
        {
            result = 1.0f - (last - result);
            result = getNearestPoint(result, point, nearest);
        }
    }
    return result;
}

void hkpLinearParametricCurve::getTangent(float t, hkVector4 & tangent) const
{
    float smoothingWidth = m_smoothingFactor;
    float invSmoothingWidth = 1.0f / smoothingWidth;
    int start = hkMath::hkFloatToInt(t);
    int end = start + 1;
    if (end >= m_points.getSize())
    {
        end = m_points.getSize() - 1;
        start = end - 1;
    }
    else if (start < 0)
    {
        start = 0;
        end = 1;
    }
    tangent.setSub4(m_points[end], m_points[start]);
    tangent.normalize3();
    {
        float parameter = t - start;
        if (parameter < smoothingWidth && start > 0)
        {
            --start;
            --end;
            hkVector4 previous;
            previous.setSub4(m_points[end], m_points[start]);
            previous.normalize3();
            float weight = 0.5f * (smoothingWidth - parameter) * invSmoothingWidth;
            tangent.setInterpolate4(tangent, previous, weight);
            tangent.normalize3();
        }
        parameter = end - t;
        if (parameter < smoothingWidth && end < m_points.getSize() - 1)
        {
            ++start;
            ++end;
            hkVector4 next;
            next.setSub4(m_points[end], m_points[start]);
            next.normalize3();
            float blend = 0.5f * (smoothingWidth - parameter) * invSmoothingWidth;
            tangent.setInterpolate4(tangent, next, blend);
            tangent.normalize3();
        }
    }
}

float hkpLinearParametricCurve::getStart() const
{
    return 0.0f;
}

float hkpLinearParametricCurve::getEnd() const
{
    return static_cast<float>(m_points.getSize() - 1);
}

float hkpLinearParametricCurve::getLengthFromStart(float t) const
{
    int index = hkMath::hkFloatToInt(t);
    float length = 0.0f;
    if (index >= m_points.getSize() - 1)
    {
        index = m_points.getSize() - 1;
        length = m_distance[index] - m_distance[index - 1];
    }
    else
    {
        if (index < 0)
        {
            index = 0;
        }
        length = m_distance[index + 1] - m_distance[index];
    }
    float result = m_distance[index] + (t - index) * length;
    return result;
}

void hkpLinearParametricCurve::getBinormal(float t, hkVector4 & binormal) const
{
    hkVector4 tangent;
    getTangent(t, tangent);
    if (tangent.dot3(hkTransform::getIdentity().getColumn(1)) < 0.98f)
    {
        binormal.setCross(tangent, m_dirNotParallelToTangentAlongWholePath);
    }
    else
    {
        hkVector4Util::calculatePerpendicularVector(tangent, binormal);
    }
    binormal.normalize3();
}

void hkpLinearParametricCurve::addPoint(hkVector4 const & point)
{
    m_points.pushBack(point);
    if (m_points.getSize() == 1)
    {
        m_distance.pushBack(0.0f);
    }
    else
    {
        hkVector4 delta;
        __vector4 q = *reinterpret_cast<__vector4 const *>(&m_points[m_points.getSize() - 2]);
        delta.setSub4(point, reinterpret_cast<hkVector4 const &>(q));
        hkSimdReal previousDistance(m_distance[m_distance.getSize() - 1]);
        m_distance.pushBack(delta.length3() + previousDistance);
    }
}

float hkpLinearParametricCurve::getSmoothingFactor() const
{
    return m_smoothingFactor;
}

void hkpLinearParametricCurve::setSmoothingFactor(float smoothingWidth)
{
    m_smoothingFactor = smoothingWidth;
}

void hkpLinearParametricCurve::getPointsToDraw(hkArray<hkVector4> & points) const
{
    points = m_points;
}

void hkpLinearParametricCurve::transformPoints(hkTransform const & transform)
{
    int count = m_points.getSize();
    for (int i = 0; i < count; ++i)
    {
        m_points[i].setTransformedPos(transform, m_points[i]);
    }
}

hkpParametricCurve * hkpLinearParametricCurve::clone()
{
    hkpLinearParametricCurve * newCurve = new hkpLinearParametricCurve();
    {
        int pointCount = m_points.getSize();
        for (int i = 0; i < pointCount; ++i)
        {
            newCurve->addPoint(m_points[i]);
        }
    }
    newCurve->m_closedLoop = m_closedLoop;
    newCurve->m_dirNotParallelToTangentAlongWholePath.set(
        m_dirNotParallelToTangentAlongWholePath.getSimdAt(0),
        m_dirNotParallelToTangentAlongWholePath.getSimdAt(1),
        m_dirNotParallelToTangentAlongWholePath.getSimdAt(2), 0.0f);
    newCurve->m_distance = m_distance;
    newCurve->m_smoothingFactor = m_smoothingFactor;
    return newCurve;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpLinearParametricCurve::hkpLinearParametricCurve(void);
// public: virtual void hkpLinearParametricCurve::getPoint(float, class hkVector4&) const;
// public: void hkpLinearParametricCurve::setClosedLoop(class hkBool);
// public: virtual class hkBool hkpLinearParametricCurve::isClosedLoop(void) const;
// public: virtual float hkpLinearParametricCurve::getNearestPoint(float, class hkVector4const &, class hkVector4&) const;
// public: virtual void hkpLinearParametricCurve::getTangent(float, class hkVector4&) const;
// public: virtual float hkpLinearParametricCurve::getStart(void) const;
// public: virtual float hkpLinearParametricCurve::getEnd(void) const;
// public: virtual float hkpLinearParametricCurve::getLengthFromStart(float) const;
// public: virtual void hkpLinearParametricCurve::getBinormal(float, class hkVector4&) const;
// public: void hkpLinearParametricCurve::addPoint(class hkVector4const &);
// public: float hkpLinearParametricCurve::getSmoothingFactor(void) const;
// public: void hkpLinearParametricCurve::setSmoothingFactor(float);
// public: virtual void hkpLinearParametricCurve::getPointsToDraw(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const;
// public: virtual void hkpLinearParametricCurve::transformPoints(class hkTransform const &);
// public: virtual class hkpParametricCurve * hkpLinearParametricCurve::clone(void);
// protected: hkpParametricCurve::hkpParametricCurve(void);
// public: static void * hkpParametricCurve::operator new(unsigned int);
// public: void hkArray<float, struct hkContainerHeapAllocator>::pushBack(float const &);
// public: void hkArrayBase<float>::_pushBack(class hkMemoryAllocator &, float const &);

//public: hkpLinearParametricCurve::hkpLinearParametricCurve(void)
//{
//    mangled_ppc("??0hkpLinearParametricCurve@@QAA@XZ");
//};

//public: virtual void hkpLinearParametricCurve::getPoint(float, class hkVector4&) const
//{
//    mangled_ppc("?getPoint@hkpLinearParametricCurve@@UBAXMAAVhkVector4@@@Z");
//};

//public: void hkpLinearParametricCurve::setClosedLoop(class hkBool)
//{
//    mangled_ppc("?setClosedLoop@hkpLinearParametricCurve@@QAAXVhkBool@@@Z");
//};

//public: virtual class hkBool hkpLinearParametricCurve::isClosedLoop(void) const
//{
//    mangled_ppc("?isClosedLoop@hkpLinearParametricCurve@@UBA?AVhkBool@@XZ");
//};

//public: virtual float hkpLinearParametricCurve::getNearestPoint(float, class hkVector4const &, class hkVector4&) const
//{
//    mangled_ppc("?getNearestPoint@hkpLinearParametricCurve@@UBAMMABVhkVector4@@AAV2@@Z");
//};

//public: virtual void hkpLinearParametricCurve::getTangent(float, class hkVector4&) const
//{
//    mangled_ppc("?getTangent@hkpLinearParametricCurve@@UBAXMAAVhkVector4@@@Z");
//};

//public: virtual float hkpLinearParametricCurve::getStart(void) const
//{
//    mangled_ppc("?getStart@hkpLinearParametricCurve@@UBAMXZ");
//};

//public: virtual float hkpLinearParametricCurve::getEnd(void) const
//{
//    mangled_ppc("?getEnd@hkpLinearParametricCurve@@UBAMXZ");
//};

//public: virtual float hkpLinearParametricCurve::getLengthFromStart(float) const
//{
//    mangled_ppc("?getLengthFromStart@hkpLinearParametricCurve@@UBAMM@Z");
//};

//public: virtual void hkpLinearParametricCurve::getBinormal(float, class hkVector4&) const
//{
//    mangled_ppc("?getBinormal@hkpLinearParametricCurve@@UBAXMAAVhkVector4@@@Z");
//};

//public: void hkpLinearParametricCurve::addPoint(class hkVector4const &)
//{
//    mangled_ppc("?addPoint@hkpLinearParametricCurve@@QAAXABVhkVector4@@@Z");
//};

//public: float hkpLinearParametricCurve::getSmoothingFactor(void) const
//{
//    mangled_ppc("?getSmoothingFactor@hkpLinearParametricCurve@@QBAMXZ");
//};

//public: void hkpLinearParametricCurve::setSmoothingFactor(float)
//{
//    mangled_ppc("?setSmoothingFactor@hkpLinearParametricCurve@@QAAXM@Z");
//};

//public: virtual void hkpLinearParametricCurve::getPointsToDraw(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?getPointsToDraw@hkpLinearParametricCurve@@UBAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpLinearParametricCurve::transformPoints(class hkTransform const &)
//{
//    mangled_ppc("?transformPoints@hkpLinearParametricCurve@@UAAXABVhkTransform@@@Z");
//};

//public: virtual class hkpParametricCurve * hkpLinearParametricCurve::clone(void)
//{
//    mangled_ppc("?clone@hkpLinearParametricCurve@@UAAPAVhkpParametricCurve@@XZ");
//};

//protected: hkpParametricCurve::hkpParametricCurve(void)
//{
//    mangled_ppc("??0hkpParametricCurve@@IAA@XZ");
//};

//public: static void * hkpParametricCurve::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpParametricCurve@@SAPAXI@Z");
//};

//public: void hkArray<float, struct hkContainerHeapAllocator>::pushBack(float const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@MUhkContainerHeapAllocator@@@@QAAXABM@Z");
//};

//public: void hkArrayBase<float>::_pushBack(class hkMemoryAllocator &, float const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@M@@QAAXAAVhkMemoryAllocator@@ABM@Z");
//};

