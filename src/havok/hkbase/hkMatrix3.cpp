/* ---------- headers */

#define HK_MATRIX3_INTERNAL
#include "havok\hkbase\hkMatrix3.h"
#include "havok/hkbase/hkMatrix3Internal.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include <ppcintrinsics.h>

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Math\\Matrix\\hkMatrix3.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

namespace hkAlgorithm
{
    template<typename T>
    void swap(T & a, T & b)
    {
        T temp = a;
        a = b;
        b = temp;
    }
}

namespace hkMath
{
    __vector4 quadReciprocal(__vector4 value);

    float max2(float x, float y)
    {
        return static_cast<float>(__fsel(x - y, x, y));
    }
}

hkSimdReal const operator/(hkSimdReal a, hkSimdReal b)
{
    __vector4 bInv = hkMath::quadReciprocal(b.getQuad());
    hkSimdReal ret;
    ret.getQuad() = __vmulfp(a.getQuad(), bInv);
    return ret;
}

hkBool hkMatrix3::isOk() const
{
    return getColumn(0).isOk3() && getColumn(1).isOk3() && getColumn(2).isOk3();
}

hkMatrix3 const & hkMatrix3::getIdentity()
{
    return hkTransform::getIdentity().getRotation();
}

void hkMatrix3::transpose()
{
    hkMatrix3 & m = *this;
    hkAlgorithm::swap(m(0, 1), m(1, 0));
    hkAlgorithm::swap(m(0, 2), m(2, 0));
    hkAlgorithm::swap(m(1, 2), m(2, 1));
}

extern "C" void hkMatrix3_setMulMat3Mat3(hkMatrix3 * THIS, hkMatrix3 const * aTb, hkMatrix3 const * bTc)
{
    if (THIS == aTb && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x6d9d1d43, "THIS != &aTb", __FILE_HAVOK__, 39))
    {
        __debugbreak();
    }
    hkVector4Util::rotatePoints(*aTb, &bTc->getColumn(0), 3, &THIS->getColumn(0));
}

extern "C" void hkMatrix3_invertSymmetric(hkMatrix3 * matrix)
{
    matrix->invertSymmetric();
}

void hkMatrix3::setTranspose(hkMatrix3 const & a)
{
    hkMatrix3 & m = *this;
    m(0, 0) = a(0, 0);
    m(1, 1) = a(1, 1);
    m(2, 2) = a(2, 2);
    m(3, 0) = 0.0f;
    m(3, 1) = 0.0f;
    m(3, 2) = 0.0f;
    m(1, 0) = a(0, 1);
    m(0, 1) = a(1, 0);
    m(2, 0) = a(0, 2);
    m(0, 2) = a(2, 0);
    m(2, 1) = a(1, 2);
    m(1, 2) = a(2, 1);
}

void hkMatrix3::setMul(hkMatrix3 const & aTb, hkMatrix3 const & bTc)
{
#line 70
    HK_ASSERT(0x6d9d1d43, this != &aTb);
    hkVector4Util::rotatePoints(aTb, &bTc.getColumn(0), 3, &getColumn(0));
}

void hkMatrix3::changeBasis(hkRotation const & rotation)
{
    hkRotation tmp;
    tmp.setMulInverse(*this, rotation);
    setMul(rotation, tmp);
}

void hkMatrix3::setMulInverse(hkMatrix3 const & aTb, hkRotation const & cTb)
{
#line 83
    HK_ASSERT(0xf032e412, this != &aTb);
    hkRotation bTc;
    bTc.setTranspose(cTb);
    hkVector4Util::rotatePoints(aTb, &bTc.getColumn(0), 3, &getColumn(0));
}

void hkMatrix3::setMulInverseMul(hkRotation const & bTa, hkMatrix3 const & bTc)
{
#line 90
    HK_ASSERT(0xf032e412, this != (hkMatrix3*)&bTa);
    hkVector4Util::rotateInversePoints(bTa, &bTc.getColumn(0), 3, &getColumn(0));
}

void hkMatrix3::mul(hkSimdReal const & scale)
{
    getColumn(0).mul4(scale);
    getColumn(1).mul4(scale);
    getColumn(2).mul4(scale);
}

void hkMatrix3::setCrossSkewSymmetric(hkVector4 const & v)
{
    getColumn(0).set(0.0f, v(2), -v(1), 0.0f);
    getColumn(1).set(-v(2), 0.0f, v(0), 0.0f);
    getColumn(2).set(v(1), -v(0), 0.0f, 0.0f);
}

void hkMatrix3::setMul(hkSimdReal const & scale, hkMatrix3 const & a)
{
    getColumn(0).setMul4(scale, a.getColumn(0));
    getColumn(1).setMul4(scale, a.getColumn(1));
    getColumn(2).setMul4(scale, a.getColumn(2));
}

void hkMatrix3::addMul(hkSimdReal const & scale, hkMatrix3 const & a)
{
#line 118
    HK_ASSERT(0x53e345d4, this != &a);
    getColumn(0).addMul4(scale, a.getColumn(0));
    getColumn(1).addMul4(scale, a.getColumn(1));
    getColumn(2).addMul4(scale, a.getColumn(2));
}

hkBool hkMatrix3::isApproximatelyEqual(hkMatrix3 const & other, float epsilon) const
{
    return m_col0.equals3(other.getColumn(0), epsilon)
        && m_col1.equals3(other.getColumn(1), epsilon)
        && m_col2.equals3(other.getColumn(2), epsilon);
}

bool hkMatrix3::isSymmetric(float epsilon) const
{
    hkMatrix3 transposed;
    transposed._setTranspose(*this);
    return isApproximatelyEqual(transposed, epsilon);
}

hkResult hkMatrix3::invert(float epsilon)
{
    hkVector4 r0;
    r0.setCross(getColumn(1), getColumn(2));
    hkVector4 r1;
    r1.setCross(getColumn(2), getColumn(0));
    hkVector4 r2;
    r2.setCross(getColumn(0), getColumn(1));
    hkSimdReal determinant = getColumn(0).dot3(r0);
    if (hkMath::fabs(determinant) > epsilon * epsilon * epsilon)
    {
        hkSimdReal reciprocal = hkSimdReal(1.0f) / determinant;
        getColumn(0).setMul4(reciprocal, r0);
        getColumn(1).setMul4(reciprocal, r1);
        getColumn(2).setMul4(reciprocal, r2);
        hkMatrix3 & m = *this;
        hkAlgorithm::swap(m(0, 1), m(1, 0));
        hkAlgorithm::swap(m(0, 2), m(2, 0));
        hkAlgorithm::swap(m(1, 2), m(2, 1));
        return HK_SUCCESS;
    }
    else
        return HK_FAILURE;
}

void hkMatrix3::invertSymmetric()
{
    hkVector4 r0;
    r0.setCross(getColumn(1), getColumn(2));
    hkVector4 r1;
    r1.setCross(getColumn(2), getColumn(0));
    hkVector4 r2;
    r2.setCross(getColumn(0), getColumn(1));
    float determinant = getColumn(0).dot3(r0);
    float eps = 1.69406589e-21f;
    determinant = hkMath::max2(eps, determinant);
    hkSimdReal invdet(1.0f / determinant);
    getColumn(0).setMul4(invdet, r0);
    getColumn(1).setMul4(invdet, r1);
    getColumn(2).setMul4(invdet, r2);
}

void hkMatrix3::add(hkMatrix3 const & other)
{
    getColumn(0).add4(other.getColumn(0));
    getColumn(1).add4(other.getColumn(1));
    getColumn(2).add4(other.getColumn(2));
}

void hkMatrix3::sub(hkMatrix3 const & other)
{
    getColumn(0).sub4(other.getColumn(0));
    getColumn(1).sub4(other.getColumn(1));
    getColumn(2).sub4(other.getColumn(2));
}

void hkMatrix3::mul(hkMatrix3 const & other)
{
    hkMatrix3 product;
    product.setMul(*this, other);
    *this = product;
}

hkSimdReal hkMatrix3::getDeterminant()
{
    hkVector4 r0, r1, r2;
    getRows(r0, r1, r2);
    hkVector4 tmp;
    tmp.setCross(r1, r2);
    return r0.dot3(tmp);
}

void _constructSchurMatrix(hkMatrix3 const & a, int p, int q, SchurMatrix & result)
{
    result.p = p;
    result.q = q;
    if (a(p, q) != 0.0f)
    {
        float tau = (a(q, q) - a(p, p)) / (2.0f * a(p, q));
        float t = hkMath::sqrt(1.0f + tau * tau);
        if (tau >= 0.0f)
            t = 1.0f / (tau + t);
        else
            t = 1.0f / (tau - t);
        result.c = 1.0f / hkMath::sqrt(1.0f + t * t);
        result.s = t * result.c;
    }
    else
    {
        result.c = 1.0f;
        result.s = 0.0f;
    }
}

float _frobeniusNorm(hkMatrix3 const & a)
{
    float sum = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            sum += a(i, j) * a(i, j);
    return hkMath::sqrt(sum);
}

float _offDiagNorm(hkMatrix3 const & a)
{
    float sum = 0.0f;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (j != i)
                sum += a(i, j) * a(i, j);
    return hkMath::sqrt(sum);
}

void _findLargestOffDiagEntry(hkMatrix3 const & a, int & p, int & q)
{
    float largest = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (j > i)
            {
                float value = hkMath::fabs(a(i, j));
                if (value >= largest)
                {
                    p = i;
                    q = j;
                    largest = value;
                }
            }
        }
    }
}

void _constructJacobiRotation(hkMatrix3 & a, SchurMatrix const & schur)
{
    a.setIdentity();
    a(schur.p, schur.p) = schur.c;
    a(schur.p, schur.q) = schur.s;
    a(schur.q, schur.p) = -schur.s;
    a(schur.q, schur.q) = schur.c;
}

hkResult hkMatrix3::diagonalizeSymmetric(hkMatrix3 & vectors, hkVector4 & values, int maxIterations, float epsilon) const
{
    if (!isSymmetric(epsilon))
    {
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "Attempted to diagonalize an unsymmetric matrix in hkMatrix3::diagonalizeSymmetric";
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x15e84635, buf, __FILE_HAVOK__, 326);
        }
        return HK_FAILURE;
    }

    hkMatrix3 S(*this);
    vectors.setIdentity();
    float eps = epsilon * _frobeniusNorm(*this);
    int step = 0;
    float offDiag;
    for (;;)
    {
        offDiag = _offDiagNorm(S);
        if (offDiag < eps || step >= maxIterations)
            break;

        int p = 0, j = 0;
        _findLargestOffDiagEntry(S, p, j);
        SchurMatrix rotationParams;
        _constructSchurMatrix(S, p, j, rotationParams);
        hkMatrix3 rotation;
        _constructJacobiRotation(rotation, rotationParams);
        hkMatrix3 transpose(rotation);
        transpose.transpose();
        S.mul(rotation);
        S.setMul(transpose, S);
        vectors.mul(rotation);
        ++step;
    }

    values.set(S(0, 0), S(1, 1), S(2, 2), 0.0f);
    if (offDiag > eps)
        return HK_FAILURE;
    return HK_SUCCESS;
}

void hkMatrix3::getRows(hkVector4 & row0, hkVector4 & row1, hkVector4 & row2) const
{
    row0.set(getColumn(0)(0), getColumn(1)(0), getColumn(2)(0), 0.0f);
    row1.set(getColumn(0)(1), getColumn(1)(1), getColumn(2)(1), 0.0f);
    row2.set(getColumn(0)(2), getColumn(1)(2), getColumn(2)(2), 0.0f);
}

void hkMatrix3::_setTranspose(hkMatrix3 const & a)
{
    hkMatrix3 & m = *this;
    m(0, 0) = a(0, 0);
    m(1, 1) = a(1, 1);
    m(2, 2) = a(2, 2);
    m(3, 0) = 0.0f;
    m(3, 1) = 0.0f;
    m(3, 2) = 0.0f;
    m(1, 0) = a(0, 1);
    m(0, 1) = a(1, 0);
    m(2, 0) = a(0, 2);
    m(0, 2) = a(2, 0);
    m(2, 1) = a(1, 2);
    m(1, 2) = a(2, 1);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: class hkBool hkMatrix3::isOk(void) const;
// public: static class hkMatrix3const & hkMatrix3::getIdentity(void);
// public: void hkMatrix3::transpose(void);
// hkMatrix3_setMulMat3Mat3;
// hkMatrix3_invertSymmetric;
// public: void hkMatrix3::setTranspose(class hkMatrix3const &);
// public: void hkMatrix3::setMul(class hkMatrix3const &, class hkMatrix3const &);
// public: void hkMatrix3::changeBasis(class hkRotation const &);
// public: void hkMatrix3::setMulInverse(class hkMatrix3const &, class hkRotation const &);
// public: void hkMatrix3::setMulInverseMul(class hkRotation const &, class hkMatrix3const &);
// public: void hkMatrix3::mul(class hkSimdReal const &);
// public: void hkMatrix3::setCrossSkewSymmetric(class hkVector4const &);
// public: void hkMatrix3::setMul(class hkSimdReal const &, class hkMatrix3const &);
// public: void hkMatrix3::addMul(class hkSimdReal const &, class hkMatrix3const &);
// public: class hkBool hkMatrix3::isApproximatelyEqual(class hkMatrix3const &, float) const;
// public: bool hkMatrix3::isSymmetric(float) const;
// public: enum hkResult hkMatrix3::invert(float);
// public: void hkMatrix3::invertSymmetric(void);
// public: void hkMatrix3::add(class hkMatrix3const &);
// public: void hkMatrix3::sub(class hkMatrix3const &);
// public: void hkMatrix3::mul(class hkMatrix3const &);
// public: class hkSimdReal hkMatrix3::getDeterminant(void);
// public: enum hkResult hkMatrix3::diagonalizeSymmetric(class hkMatrix3&, class hkVector4&, int, float) const;
// void _constructSchurMatrix(class hkMatrix3const &, int, int, struct SchurMatrix &);
// float _frobeniusNorm(class hkMatrix3const &);
// float _offDiagNorm(class hkMatrix3const &);
// void _findLargestOffDiagEntry(class hkMatrix3const &, int &, int &);
// void _constructJacobiRotation(class hkMatrix3&, struct SchurMatrix const &);
// void hkAlgorithm::swap<float>(float &, float &);
// class hkSimdReal const operator/(class hkSimdReal, class hkSimdReal);
// float hkMath::max2(float, float);
// public: void hkMatrix3::getRows(class hkVector4&, class hkVector4&, class hkVector4&) const;
// public: void hkMatrix3::_setTranspose(class hkMatrix3const &);

//public: class hkBool hkMatrix3::isOk(void) const
//{
//    mangled_ppc("?isOk@hkMatrix3@@QBA?AVhkBool@@XZ");
//};

//public: static class hkMatrix3const & hkMatrix3::getIdentity(void)
//{
//    mangled_ppc("?getIdentity@hkMatrix3@@SAABV1@XZ");
//};

//public: void hkMatrix3::transpose(void)
//{
//    mangled_ppc("?transpose@hkMatrix3@@QAAXXZ");
//};

//hkMatrix3_setMulMat3Mat3
//{
//    mangled_ppc("hkMatrix3_setMulMat3Mat3");
//};

//hkMatrix3_invertSymmetric
//{
//    mangled_ppc("hkMatrix3_invertSymmetric");
//};

//public: void hkMatrix3::setTranspose(class hkMatrix3const &)
//{
//    mangled_ppc("?setTranspose@hkMatrix3@@QAAXABV1@@Z");
//};

//public: void hkMatrix3::setMul(class hkMatrix3const &, class hkMatrix3const &)
//{
//    mangled_ppc("?setMul@hkMatrix3@@QAAXABV1@0@Z");
//};

//public: void hkMatrix3::changeBasis(class hkRotation const &)
//{
//    mangled_ppc("?changeBasis@hkMatrix3@@QAAXABVhkRotation@@@Z");
//};

//public: void hkMatrix3::setMulInverse(class hkMatrix3const &, class hkRotation const &)
//{
//    mangled_ppc("?setMulInverse@hkMatrix3@@QAAXABV1@ABVhkRotation@@@Z");
//};

//public: void hkMatrix3::setMulInverseMul(class hkRotation const &, class hkMatrix3const &)
//{
//    mangled_ppc("?setMulInverseMul@hkMatrix3@@QAAXABVhkRotation@@ABV1@@Z");
//};

//public: void hkMatrix3::mul(class hkSimdReal const &)
//{
//    mangled_ppc("?mul@hkMatrix3@@QAAXABVhkSimdReal@@@Z");
//};

//public: void hkMatrix3::setCrossSkewSymmetric(class hkVector4const &)
//{
//    mangled_ppc("?setCrossSkewSymmetric@hkMatrix3@@QAAXABVhkVector4@@@Z");
//};

//public: void hkMatrix3::setMul(class hkSimdReal const &, class hkMatrix3const &)
//{
//    mangled_ppc("?setMul@hkMatrix3@@QAAXABVhkSimdReal@@ABV1@@Z");
//};

//public: void hkMatrix3::addMul(class hkSimdReal const &, class hkMatrix3const &)
//{
//    mangled_ppc("?addMul@hkMatrix3@@QAAXABVhkSimdReal@@ABV1@@Z");
//};

//public: class hkBool hkMatrix3::isApproximatelyEqual(class hkMatrix3const &, float) const
//{
//    mangled_ppc("?isApproximatelyEqual@hkMatrix3@@QBA?AVhkBool@@ABV1@M@Z");
//};

//public: bool hkMatrix3::isSymmetric(float) const
//{
//    mangled_ppc("?isSymmetric@hkMatrix3@@QBA_NM@Z");
//};

//public: enum hkResult hkMatrix3::invert(float)
//{
//    mangled_ppc("?invert@hkMatrix3@@QAA?AW4hkResult@@M@Z");
//};

//public: void hkMatrix3::invertSymmetric(void)
//{
//    mangled_ppc("?invertSymmetric@hkMatrix3@@QAAXXZ");
//};

//public: void hkMatrix3::add(class hkMatrix3const &)
//{
//    mangled_ppc("?add@hkMatrix3@@QAAXABV1@@Z");
//};

//public: void hkMatrix3::sub(class hkMatrix3const &)
//{
//    mangled_ppc("?sub@hkMatrix3@@QAAXABV1@@Z");
//};

//public: void hkMatrix3::mul(class hkMatrix3const &)
//{
//    mangled_ppc("?mul@hkMatrix3@@QAAXABV1@@Z");
//};

//public: class hkSimdReal hkMatrix3::getDeterminant(void)
//{
//    mangled_ppc("?getDeterminant@hkMatrix3@@QAA?AVhkSimdReal@@XZ");
//};

//public: enum hkResult hkMatrix3::diagonalizeSymmetric(class hkMatrix3&, class hkVector4&, int, float) const
//{
//    mangled_ppc("?diagonalizeSymmetric@hkMatrix3@@QBA?AW4hkResult@@AAV1@AAVhkVector4@@HM@Z");
//};

//void _constructSchurMatrix(class hkMatrix3const &, int, int, struct SchurMatrix &)
//{
//    mangled_ppc("?_constructSchurMatrix@@YAXABVhkMatrix3@@HHAAUSchurMatrix@@@Z");
//};

//float _frobeniusNorm(class hkMatrix3const &)
//{
//    mangled_ppc("?_frobeniusNorm@@YAMABVhkMatrix3@@@Z");
//};

//float _offDiagNorm(class hkMatrix3const &)
//{
//    mangled_ppc("?_offDiagNorm@@YAMABVhkMatrix3@@@Z");
//};

//void _findLargestOffDiagEntry(class hkMatrix3const &, int &, int &)
//{
//    mangled_ppc("?_findLargestOffDiagEntry@@YAXABVhkMatrix3@@AAH1@Z");
//};

//void _constructJacobiRotation(class hkMatrix3&, struct SchurMatrix const &)
//{
//    mangled_ppc("?_constructJacobiRotation@@YAXAAVhkMatrix3@@ABUSchurMatrix@@@Z");
//};

//void hkAlgorithm::swap<float>(float &, float &)
//{
//    mangled_ppc("??$swap@M@hkAlgorithm@@YAXAAM0@Z");
//};

//class hkSimdReal const operator/(class hkSimdReal, class hkSimdReal)
//{
//    mangled_ppc("??K@YA?BVhkSimdReal@@V0@0@Z");
//};

//float hkMath::max2(float, float)
//{
//    mangled_ppc("?max2@hkMath@@YAMMM@Z");
//};

//public: void hkMatrix3::getRows(class hkVector4&, class hkVector4&, class hkVector4&) const
//{
//    mangled_ppc("?getRows@hkMatrix3@@QBAXAAVhkVector4@@00@Z");
//};

//public: void hkMatrix3::_setTranspose(class hkMatrix3const &)
//{
//    mangled_ppc("?_setTranspose@hkMatrix3@@QAAXABV1@@Z");
//};

