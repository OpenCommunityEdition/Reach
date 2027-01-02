/* ---------- headers */

#include "havok\hkbase\hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkQsTransform.h"

#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

typedef float hkReal;

extern __vector4 const hkQuadReal0000;
extern __vector4 const hkQuadRealMinusHalf;

hkVector4 hkVector4Zero(*reinterpret_cast<hkVector4 const *>(&hkQuadReal0000));

void hkVector4::setTransformedPos(hkTransform const & transform, hkVector4 const & position)
{
    _setTransformedPos(transform, position);
}

void hkVector4::setTransformedInversePos(hkTransform const & transform, hkVector4 const & position)
{
    _setTransformedInversePos(transform, position);
}

void hkVector4::setTransformedPos(hkQsTransform const & transform, hkVector4 const & position)
{
    _setTransformedPos(transform, position);
}

void hkVector4::setTransformedInversePos(hkQsTransform const & transform, hkVector4 const & position)
{
    _setTransformedInversePos(transform, position);
}

void hkVector4::setRotatedDir(hkRotation const & rotation, hkVector4 const & dir)
{
    _setRotatedDir(rotation, dir);
}

hkBool hkVector4isOk(float const * v, int n)
{
    for (int i = 0; i < n; ++i)
    {
        if (hkMath::isFinite(v[i]) == false)
        {
            return false;
        }
    }
    return true;
}

hkBool hkVector4::isOk3() const
{
    float const * v = m_quad;
    return hkVector4isOk(v, 3);
}

hkBool hkVector4::isOk4() const
{
    float const * v = m_quad;
    return hkVector4isOk(v, 4);
}

hkBool hkVector4::isNormalized3(float epsilon) const
{
    if (isOk3())
    {
        float lengthSquared = lengthSquared3();
        return hkMath::fabs(lengthSquared - 1.0f) < epsilon;
    }
    return false;
}

hkBool hkVector4::isNormalized4(float epsilon) const
{
    if (isOk4())
    {
        float lengthSquared = lengthSquared4();
        return hkMath::fabs(lengthSquared - 1.0f) < epsilon;
    }
    return false;
}

void hkVector4::setMul3(hkMatrix3 const & matrix, hkVector4 const & v)
{
    _setMul3(matrix, v);
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Functions/hkFpuMathFuncs.inl"

hkBool hkMath::isFinite(float x)
{
#line 182
    HK_ASSERT(0x2d910c70, sizeof(hkReal) == sizeof(int));
    union
    {
        hkReal f;
        unsigned int i;
    } value;
    value.f = x;
    return (value.i & 0x7f800000) != 0x7f800000;
}

void hkVector4::_setTransformedInversePos(hkTransform const & transform, hkVector4 const & position)
{
    hkVector4 temp;
    temp.setSub4(position, transform.getTranslation());
    _setRotatedInverseDir(transform.getRotation(), temp);
}

void hkVector4::_setTransformedPos(hkQsTransform const & transform, hkVector4 const & position)
{
    hkVector4 temp(position);
    temp.mul4(transform.m_scale);
    setRotatedDir(transform.m_rotation, temp);
    add4(transform.m_translation);
}

void hkVector4::_setTransformedInversePos(hkQsTransform const & a, hkVector4 const & b)
{
    hkVector4 temp(b);
    temp.sub4(a.m_translation);
    setRotatedInverseDir(a.m_rotation, temp);

    hkVector4 invScale;
    invScale.setReciprocal4(a.m_scale);
    mul4(invScale);
}

void hkVector4::setRotatedInverseDir(hkQuaternion const & quat, hkVector4 const & direction)
{
    hkVector4 minusHalf;
    minusHalf.getQuad() = hkQuadRealMinusHalf;
    hkVector4 qreal;
    qreal.setBroadcast(quat.m_vec, 3);
    hkVector4 q2minus1;
    q2minus1.setAddMul4(minusHalf, qreal, qreal);

    hkVector4 ret;
    ret.setMul4(direction, q2minus1);

    hkVector4 imagDotDir;
    imagDotDir.getQuad() = quat.getImag().dot3(direction).getQuad();
    imagDotDir.broadcast(0);
    ret.addMul4(imagDotDir, quat.getImag());

    hkVector4 imagCrossDir;
    imagCrossDir.setCross(direction, quat.getImag());
    ret.addMul4(qreal, imagCrossDir);

    this->setAdd4(ret, ret);
}

/* ---------- private code */

/* ---------- reverse engineering */

// class hkVector4hkVector4Zero; // "?hkVector4Zero@@3VhkVector4@@A"

// public: void hkVector4::setTransformedPos(class hkTransform const &, class hkVector4const &);
// public: void hkVector4::setTransformedInversePos(class hkTransform const &, class hkVector4const &);
// public: void hkVector4::setTransformedPos(class hkQsTransform const &, class hkVector4const &);
// public: void hkVector4::setTransformedInversePos(class hkQsTransform const &, class hkVector4const &);
// public: void hkVector4::setRotatedDir(class hkRotation const &, class hkVector4const &);
// public: class hkBool hkVector4::isOk3(void) const;
// class hkBool hkVector4isOk(float const *, int);
// public: class hkBool hkVector4::isOk4(void) const;
// public: class hkBool hkVector4::isNormalized3(float) const;
// public: class hkBool hkVector4::isNormalized4(float) const;
// public: void hkVector4::setMul3(class hkMatrix3const &, class hkVector4const &);
// class hkBool hkMath::isFinite(float);
// public: void hkVector4::_setTransformedInversePos(class hkTransform const &, class hkVector4const &);
// public: void hkVector4::_setTransformedPos(class hkQsTransform const &, class hkVector4const &);
// public: void hkVector4::_setTransformedInversePos(class hkQsTransform const &, class hkVector4const &);
// public: void hkVector4::setRotatedInverseDir(class hkQuaternion const &, class hkVector4const &);

//public: void hkVector4::setTransformedPos(class hkTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setTransformedPos@hkVector4@@QAAXABVhkTransform@@ABV1@@Z");
//};

//public: void hkVector4::setTransformedInversePos(class hkTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setTransformedInversePos@hkVector4@@QAAXABVhkTransform@@ABV1@@Z");
//};

//public: void hkVector4::setTransformedPos(class hkQsTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setTransformedPos@hkVector4@@QAAXABVhkQsTransform@@ABV1@@Z");
//};

//public: void hkVector4::setTransformedInversePos(class hkQsTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?setTransformedInversePos@hkVector4@@QAAXABVhkQsTransform@@ABV1@@Z");
//};

//public: void hkVector4::setRotatedDir(class hkRotation const &, class hkVector4const &)
//{
//    mangled_ppc("?setRotatedDir@hkVector4@@QAAXABVhkRotation@@ABV1@@Z");
//};

//public: class hkBool hkVector4::isOk3(void) const
//{
//    mangled_ppc("?isOk3@hkVector4@@QBA?AVhkBool@@XZ");
//};

//class hkBool hkVector4isOk(float const *, int)
//{
//    mangled_ppc("?hkVector4isOk@@YA?AVhkBool@@PBMH@Z");
//};

//public: class hkBool hkVector4::isOk4(void) const
//{
//    mangled_ppc("?isOk4@hkVector4@@QBA?AVhkBool@@XZ");
//};

//public: class hkBool hkVector4::isNormalized3(float) const
//{
//    mangled_ppc("?isNormalized3@hkVector4@@QBA?AVhkBool@@M@Z");
//};

//public: class hkBool hkVector4::isNormalized4(float) const
//{
//    mangled_ppc("?isNormalized4@hkVector4@@QBA?AVhkBool@@M@Z");
//};

//public: void hkVector4::setMul3(class hkMatrix3const &, class hkVector4const &)
//{
//    mangled_ppc("?setMul3@hkVector4@@QAAXABVhkMatrix3@@ABV1@@Z");
//};

//class hkBool hkMath::isFinite(float)
//{
//    mangled_ppc("?isFinite@hkMath@@YA?AVhkBool@@M@Z");
//};

//public: void hkVector4::_setTransformedInversePos(class hkTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?_setTransformedInversePos@hkVector4@@QAAXABVhkTransform@@ABV1@@Z");
//};

//public: void hkVector4::_setTransformedPos(class hkQsTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?_setTransformedPos@hkVector4@@QAAXABVhkQsTransform@@ABV1@@Z");
//};

//public: void hkVector4::_setTransformedInversePos(class hkQsTransform const &, class hkVector4const &)
//{
//    mangled_ppc("?_setTransformedInversePos@hkVector4@@QAAXABVhkQsTransform@@ABV1@@Z");
//};

//public: void hkVector4::setRotatedInverseDir(class hkQuaternion const &, class hkVector4const &)
//{
//    mangled_ppc("?setRotatedInverseDir@hkVector4@@QAAXABVhkQuaternion@@ABV1@@Z");
//};
