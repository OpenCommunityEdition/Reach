/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpinternal\hkp26Dop.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float const hkp26Dop::ROOT2 = 1.41421366f;
float const hkp26Dop::ROOT3 = 1.73205078f;

__declspec(align(16)) float HK_DOP_AXIS[] =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.7071067f, 0.7071067f, 0.0f,
    0.0f, 0.7071067f, -0.7071067f, 0.0f,
    0.7071067f, 0.0f, 0.7071067f, 0.0f,
    0.7071067f, 0.0f, -0.7071067f, 0.0f,
    0.7071067f, 0.7071067f, 0.0f, 0.0f,
    0.7071067f, -0.7071067f, 0.0f, 0.0f,
    0.57735026f, 0.57735026f, 0.57735026f, 0.0f,
    0.57735026f, 0.57735026f, -0.57735026f, 0.0f,
    0.57735026f, -0.57735026f, 0.57735026f, 0.0f,
    0.57735026f, -0.57735026f, -0.57735026f, 0.0f,
};

void hkp26Dop::getPlaneEquations(hkTransform const & transform, hkVector4 * planes)
{
    hkVector4 up, forward;
    up.set(0.0f, 1.0f, 0.0f, 0.0f);
    forward.set(0.0f, 0.0f, 1.0f, 0.0f);
    hkVector4 * dst = planes;
    int i;
    for (i = 0; i < 13; ++i)
    {
        hkVector4 & highPlane = *dst++;
        hkVector4 & lowPlane = *dst++;
        highPlane.setRotatedDir(transform.getRotation(), getAxis(i));
        highPlane.normalize3();
        lowPlane.setNeg4(highPlane);

        float low = getLowDistance(i);
        float maxDistance = getHighDistance(i);
        hkVector4 lowPoint, highPoint;
        highPoint.setMul4(maxDistance, highPlane);
        lowPoint.setMul4(low, highPlane);
        highPoint.add4(transform.getTranslation());
        lowPoint.add4(transform.getTranslation());

        hkVector4 highDir, tangentA;
        highDir.setCross(highPlane, up);
        if (highDir.lengthSquared3() < 0.001f)
            highDir.setCross(highPlane, forward);
        highDir.setCross(highDir, highPlane);
        highDir.fastNormalize3();
        tangentA.setCross(lowPlane, up);
        if (tangentA.lengthSquared3() < 0.001f)
            tangentA.setCross(lowPlane, forward);
        tangentA.setCross(tangentA, lowPlane);
        tangentA.fastNormalize3();
        highDir.add4(highPoint);
        tangentA.add4(lowPoint);

        highPlane(3) = -maxDistance;
        lowPlane(3) = low;
    }
}

void hkp26Dop::translate(hkVector4 const & translation)
{
    __vector4 const & v = translation.getQuad();
    m_distances[0] += v.x;
    m_distances[2] += v.y;
    m_distances[4] += v.z;
    m_distances[1] += v.x;
    m_distances[3] += v.y;
    m_distances[5] += v.z;
    float delta = v.y + v.z;
    m_distances[6] += delta;
    m_distances[7] += delta;
    delta = v.y - v.z;
    m_distances[8] += delta;
    m_distances[9] += delta;
    delta = v.x + v.z;
    m_distances[10] += delta;
    m_distances[11] += delta;
    delta = v.x - v.z;
    m_distances[12] += delta;
    m_distances[13] += delta;
    delta = v.x + v.y;
    m_distances[14] += delta;
    m_distances[15] += delta;
    delta = v.x - v.y;
    m_distances[16] += delta;
    m_distances[17] += delta;
    delta = v.x + v.y + v.z;
    m_distances[18] += delta;
    m_distances[19] += delta;
    delta = v.x + v.y - v.z;
    m_distances[20] += delta;
    m_distances[21] += delta;
    delta = v.x - v.y + v.z;
    m_distances[22] += delta;
    m_distances[23] += delta;
    delta = v.x - v.y - v.z;
    m_distances[24] += delta;
    m_distances[25] += delta;
}

float hkp26Dop::getLowDistance(int index) const
{
    if (index < 3)
        return m_distances[2 * index];
    else if (index < 9)
        return m_distances[2 * index] / ROOT2;
    else
        return m_distances[2 * index] / ROOT3;
}

float hkp26Dop::getHighDistance(int index) const
{
    if (index < 3)
        return (m_distances + 1)[2 * index];
    else if (index < 9)
        return (m_distances + 1)[2 * index] / ROOT2;
    else
        return (m_distances + 1)[2 * index] / ROOT3;
}

hkVector4 const & hkp26Dop::getAxis(int index)
{
    return *reinterpret_cast<hkVector4 const *>(&HK_DOP_AXIS[index * 4]);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static float const hkp26Dop::ROOT2; // "?ROOT2@hkp26Dop@@2MB"
// public: static float const hkp26Dop::ROOT3; // "?ROOT3@hkp26Dop@@2MB"
// float *HK_DOP_AXIS; // "?HK_DOP_AXIS@@3PAMA"

// public: void hkp26Dop::getPlaneEquations(class hkTransform const &, class hkVector4*);
// public: void hkp26Dop::translate(class hkVector4const &);
// public: float hkp26Dop::getLowDistance(int) const;
// public: float hkp26Dop::getHighDistance(int) const;
// public: static class hkVector4const & hkp26Dop::getAxis(int);

//public: void hkp26Dop::getPlaneEquations(class hkTransform const &, class hkVector4*)
//{
//    mangled_ppc("?getPlaneEquations@hkp26Dop@@QAAXABVhkTransform@@PAVhkVector4@@@Z");
//};

//public: void hkp26Dop::translate(class hkVector4const &)
//{
//    mangled_ppc("?translate@hkp26Dop@@QAAXABVhkVector4@@@Z");
//};

//public: float hkp26Dop::getLowDistance(int) const
//{
//    mangled_ppc("?getLowDistance@hkp26Dop@@QBAMH@Z");
//};

//public: float hkp26Dop::getHighDistance(int) const
//{
//    mangled_ppc("?getHighDistance@hkp26Dop@@QBAMH@Z");
//};

//public: static class hkVector4const & hkp26Dop::getAxis(int)
//{
//    mangled_ppc("?getAxis@hkp26Dop@@SAABVhkVector4@@H@Z");
//};

