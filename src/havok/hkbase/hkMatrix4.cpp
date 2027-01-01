/* ---------- headers */

#include "havok\hkbase\hkMatrix4.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkRotation.h"

#define __FILE_HAVOK__ ".\\Math\\Matrix\\hkMatrix4.cpp"

__declspec(align(16)) float hkMatrix4Identity_storage[16] =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};
hkMatrix4 hkMatrix4Identity(*reinterpret_cast<hkMatrix4 const *>(hkMatrix4Identity_storage));

hkBool hkMatrix4::isOk() const
{
    float const * data = reinterpret_cast<float const *>(this);
    for (int i = 0; i < 16; ++i)
    {
        if (hkMath::isFinite(data[i]) == false)
            return false;
    }
    return true;
}

void hkMatrix4::transpose()
{
    hkMatrix4 & m = *this;
    hkAlgorithm::swap(m(0, 1), m(1, 0));
    hkAlgorithm::swap(m(0, 2), m(2, 0));
    hkAlgorithm::swap(m(0, 3), m(3, 0));
    hkAlgorithm::swap(m(1, 2), m(2, 1));
    hkAlgorithm::swap(m(1, 3), m(3, 1));
    hkAlgorithm::swap(m(2, 3), m(3, 2));

}

void hkMatrix4::setTranspose(hkMatrix4 const & a)
{
    hkMatrix4 & m = *this;
    m(0, 0) = a(0, 0);
    m(1, 1) = a(1, 1);
    m(2, 2) = a(2, 2);
    m(3, 3) = a(3, 3);
    m(1, 0) = a(0, 1);
    m(0, 1) = a(1, 0);
    m(2, 0) = a(0, 2);
    m(0, 2) = a(2, 0);
    m(3, 0) = a(0, 3);
    m(0, 3) = a(3, 0);
    m(2, 1) = a(1, 2);
    m(1, 2) = a(2, 1);
    m(3, 1) = a(1, 3);
    m(1, 3) = a(3, 1);
    m(3, 2) = a(2, 3);
    m(2, 3) = a(3, 2);
}

void hkMatrix4::setMul(hkSimdReal const & scale, hkMatrix4 const & a)
{
#line 71
    HK_ASSERT(0x53e345d4, this != &a);
    getColumn(0).setMul4(scale, a.getColumn(0));
    getColumn(1).setMul4(scale, a.getColumn(1));
    getColumn(2).setMul4(scale, a.getColumn(2));
    getColumn(3).setMul4(scale, a.getColumn(3));
}

void hkMatrix4::setMulInverseAffine(hkMatrix4 const & a, hkMatrix4 const & b)
{
    hkMatrix4 inverse(b);
    inverse.invert(1.192092896e-7f);
    setMulAffine(a, inverse);
}

void hkMatrix4::setMulInverse(hkMatrix4 const & a, hkMatrix4 const & b)
{
    hkMatrix4 inverse(b);
    inverse.invert(1.192092896e-7f);
    setMul(a, inverse);
}

hkBool hkMatrix4::isApproximatelyEqual(hkMatrix4 const & other, float tolerance) const
{
    return m_col0.equals4(other.getColumn(0), tolerance) &&
           m_col1.equals4(other.getColumn(1), tolerance) &&
           m_col2.equals4(other.getColumn(2), tolerance) &&
           m_col3.equals4(other.getColumn(3), tolerance);
}

hkResult hkMatrix4::invert(float epsilon)
{
    hkMatrix4 & m = *this;
    float fA0 = m(0, 0) * m(1, 1) - m(0, 1) * m(1, 0);
    float fA1 = m(0, 0) * m(1, 2) - m(0, 2) * m(1, 0);
    float fA2 = m(0, 0) * m(1, 3) - m(0, 3) * m(1, 0);
    float fA3 = m(0, 1) * m(1, 2) - m(0, 2) * m(1, 1);
    float fA4 = m(0, 1) * m(1, 3) - m(0, 3) * m(1, 1);
    float fA5 = m(0, 2) * m(1, 3) - m(0, 3) * m(1, 2);
    float fB0 = m(2, 0) * m(3, 1) - m(2, 1) * m(3, 0);
    float fB1 = m(2, 0) * m(3, 2) - m(2, 2) * m(3, 0);
    float fB2 = m(2, 0) * m(3, 3) - m(2, 3) * m(3, 0);
    float fB3 = m(2, 1) * m(3, 2) - m(2, 2) * m(3, 1);
    float fB4 = m(2, 1) * m(3, 3) - m(2, 3) * m(3, 1);
    float fB5 = m(2, 2) * m(3, 3) - m(2, 3) * m(3, 2);

    float fDet = fA0 * fB5 - fA1 * fB4 + fA2 * fB3 + fA3 * fB2 - fA4 * fB1 + fA5 * fB0;
    hkSimdReal invDet(1.0f / fDet);
    if (hkMath::fabs(fDet) <= epsilon)
        return HK_FAILURE;

    hkMatrix4 adjointM;
    adjointM(0, 0) = m(1, 1) * fB5 - m(1, 2) * fB4 + m(1, 3) * fB3;
    adjointM(1, 0) = -m(1, 0) * fB5 + m(1, 2) * fB2 - m(1, 3) * fB1;
    adjointM(2, 0) = m(1, 0) * fB4 - m(1, 1) * fB2 + m(1, 3) * fB0;
    adjointM(3, 0) = -m(1, 0) * fB3 + m(1, 1) * fB1 - m(1, 2) * fB0;
    adjointM(0, 1) = -m(0, 1) * fB5 + m(0, 2) * fB4 - m(0, 3) * fB3;
    adjointM(1, 1) = m(0, 0) * fB5 - m(0, 2) * fB2 + m(0, 3) * fB1;
    adjointM(2, 1) = -m(0, 0) * fB4 + m(0, 1) * fB2 - m(0, 3) * fB0;
    adjointM(3, 1) = m(0, 0) * fB3 - m(0, 1) * fB1 + m(0, 2) * fB0;
    adjointM(0, 2) = m(3, 1) * fA5 - m(3, 2) * fA4 + m(3, 3) * fA3;
    adjointM(1, 2) = -m(3, 0) * fA5 + m(3, 2) * fA2 - m(3, 3) * fA1;
    adjointM(2, 2) = m(3, 0) * fA4 - m(3, 1) * fA2 + m(3, 3) * fA0;
    adjointM(3, 2) = -m(3, 0) * fA3 + m(3, 1) * fA1 - m(3, 2) * fA0;
    adjointM(0, 3) = -m(2, 1) * fA5 + m(2, 2) * fA4 - m(2, 3) * fA3;
    adjointM(1, 3) = m(2, 0) * fA5 - m(2, 2) * fA2 + m(2, 3) * fA1;
    adjointM(2, 3) = -m(2, 0) * fA4 + m(2, 1) * fA2 - m(2, 3) * fA0;
    adjointM(3, 3) = m(2, 0) * fA3 - m(2, 1) * fA1 + m(2, 2) * fA0;
    setMul(invDet, adjointM);
    return HK_SUCCESS;
}

hkResult hkMatrix4::setInverse(hkMatrix4 const & a, float epsilon)
{
    *this = a;
    return invert(epsilon);
}

void hkMatrix4::add(hkMatrix4 const & a)
{
    getColumn(0).add4(a.getColumn(0));
    getColumn(1).add4(a.getColumn(1));
    getColumn(2).add4(a.getColumn(2));
    getColumn(3).add4(a.getColumn(3));
}

void hkMatrix4::sub(hkMatrix4 const & a)
{
    getColumn(0).sub4(a.getColumn(0));
    getColumn(1).sub4(a.getColumn(1));
    getColumn(2).sub4(a.getColumn(2));
    getColumn(3).sub4(a.getColumn(3));
}

void hkMatrix4::mul(hkSimdReal const & scale)
{
    getColumn(0).mul4(scale);
    getColumn(1).mul4(scale);
    getColumn(2).mul4(scale);
    getColumn(3).mul4(scale);
}

void hkMatrix4::setMul(hkMatrix4 const & a, hkMatrix4 const & b)
{
#line 186
    HK_ASSERT(0x6d9d1d43, this != &a);
    HK_ASSERT(0x64a8df81, this != &b);
    hkMatrix4 transposed(a);
    transposed.transpose();
    hkMatrix4 & m = *this;
    for (int column = 0; column < 4; ++column)
    {
        for (int row = 0; row < 4; ++row)
        {
            m(row, column) = transposed.getColumn(row).dot4(b.getColumn(column));
        }
    }
}

void hkMatrix4::mul(hkMatrix4 const & other)
{
    hkMatrix4 result;
    result.setMul(*this, other);
    *this = result;
}

int hkMatrix4::isAffineTransformation() const
{
    hkVector4 row;
    getRow(3, row);
    hkVector4 expected;
    expected.set(0.0f, 0.0f, 0.0f, 1.0f);
    if (row.equals3(expected, 0.0f))
        return 1;
    return 0;
}

void hkMatrix4::resetFourthRow()
{
    m_col0(3) = m_col1(3) = m_col2(3) = 0.0f;
    m_col3(3) = 1.0f;
}

void hkMatrix4::get4x4RowMajor(float * data) const
{
    float const * values = &m_col0(0);
    for (int i = 0; i < 4; ++i)
    {
        data[0] = values[0];
        data[4] = values[1];
        data[8] = values[2];
        data[12] = values[3];
        ++data;
        values += 4;
    }
}

void hkMatrix4::set4x4RowMajor(float const * data)
{
    float * values = &m_col0(0);
    for (int i = 0; i < 4; ++i)
    {
        values[0] = data[0];
        values[1] = data[4];
        values[2] = data[8];
        values[3] = data[12];
        ++data;
        values += 4;
    }
}

void hkMatrix4::get4x4ColumnMajor(float * data) const
{
    float const * values = &m_col0(0);
    for (int i = 0; i < 4; ++i)
    {
        data[0] = values[0];
        data[1] = values[1];
        data[2] = values[2];
        data[3] = values[3];
        data += 4;
        values += 4;
    }
}

void hkMatrix4::set4x4ColumnMajor(float const * data)
{
    float * values = &m_col0(0);
    for (int i = 0; i < 4; ++i)
    {
        values[0] = data[0];
        values[1] = data[1];
        values[2] = data[2];
        values[3] = data[3];
        values += 4;
        data += 4;
    }
}

void hkMatrix4::set(hkTransform const & transform)
{
    hkRotation const & rotation = transform.getRotation();
    m_col0 = rotation.getColumn(0);
    m_col1 = rotation.getColumn(1);
    m_col2 = rotation.getColumn(2);
    m_col3 = transform.getTranslation();
    m_col0(3) = 0.0f;
    m_col1(3) = 0.0f;
    m_col2(3) = 0.0f;
    m_col3(3) = 1.0f;
}

void hkMatrix4::get(hkTransform & transform) const
{
    transform.set4x4ColumnMajor(&m_col0(0));
}

hkMatrix4::hkMatrix4(hkMatrix4 const & other)
    : m_col0(other.m_col0), m_col1(other.m_col1), m_col2(other.m_col2), m_col3(other.m_col3)
{
}

hkVector4 const & hkMatrix4::getColumn(int index) const
{
    return (&m_col0)[index];
}

float const & hkMatrix4::operator()(int row, int column) const
{
    return getColumn(column)(row);
}

void hkMatrix4::operator=(hkMatrix4 const & other)
{
    m_col0 = other.getColumn(0);
    m_col1 = other.getColumn(1);
    m_col2 = other.getColumn(2);
    m_col3 = other.getColumn(3);
}

void hkMatrix4::getRow(int row, hkVector4 & result) const
{
    result.set(getColumn(0)(row), getColumn(1)(row), getColumn(2)(row), getColumn(3)(row));
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Matrix/hkMatrix4.inl"

void hkMatrix4::setMulAffine(hkMatrix4 const & a, hkMatrix4 const & b)
{
    if (!a.isAffineTransformation())
#line 166
        HK_WARN(0x872bbf1d, "Matrix A in setMulAffine() is not an affine transformation");
    if (!b.isAffineTransformation())
#line 167
        HK_WARN(0x872bbf1e, "Matrix B in setMulAffine() is not an affine transformation");
    hkVector4 col0;
    a.transformDirection(b.m_col0, col0);
    hkVector4 col1;
    a.transformDirection(b.m_col1, col1);
    hkVector4 col2;
    a.transformDirection(b.m_col2, col2);
    hkVector4 col3;
    a.transformPosition(b.m_col3, col3);
    m_col0 = col0;
    m_col1 = col1;
    m_col2 = col2;
    m_col3 = col3;
}

void hkMatrix4::transformPosition(hkVector4 const & position, hkVector4 & result) const
{
    if (!isAffineTransformation())
#line 117
        HK_WARN(0x872bbf1a, "Trying to transform a position by a 4x4 matrix not representing an affine transformation");
    hkVector4 x;
    x.setBroadcast(position, 0);
    hkVector4 vy;
    vy.setBroadcast(position, 1);
    hkVector4 zBroadcast;
    zBroadcast.setBroadcast(position, 2);
    hkVector4 product;
    product.setMul4(x, m_col0);
    product.addMul4(vy, m_col1);
    product.addMul4(zBroadcast, m_col2);
    product.add4(m_col3);
    result = product;
}

void hkMatrix4::transformDirection(hkVector4 const & direction, hkVector4 & result) const
{
    if (!isAffineTransformation())
#line 150
        HK_WARN(0x872bbf1c, "Trying to transform a direction by a 4x4 matrix not representing an affine transformation");
    hkVector4 x;
    x.setBroadcast(direction, 0);
    hkVector4 vy;
    vy.setBroadcast(direction, 1);
    hkVector4 zBroadcast;
    zBroadcast.setBroadcast(direction, 2);
    hkVector4 product;
    product.setMul4(x, m_col0);
    product.addMul4(vy, m_col1);
    product.addMul4(zBroadcast, m_col2);
    result = product;
}

/* ---------- private code */

/* ---------- reverse engineering */

// float *hkMatrix4Identity_storage; // "?hkMatrix4Identity_storage@@3PAMA"
// class hkMatrix4hkMatrix4Identity; // "?hkMatrix4Identity@@3VhkMatrix4@@A"

// public: class hkBool hkMatrix4::isOk(void) const;
// public: void hkMatrix4::transpose(void);
// public: void hkMatrix4::setTranspose(class hkMatrix4const &);
// public: void hkMatrix4::setMul(class hkSimdReal const &, class hkMatrix4const &);
// public: void hkMatrix4::setMulInverseAffine(class hkMatrix4const &, class hkMatrix4const &);
// public: void hkMatrix4::setMulInverse(class hkMatrix4const &, class hkMatrix4const &);
// public: class hkBool hkMatrix4::isApproximatelyEqual(class hkMatrix4const &, float) const;
// public: enum hkResult hkMatrix4::invert(float);
// public: enum hkResult hkMatrix4::setInverse(class hkMatrix4const &, float);
// public: void hkMatrix4::add(class hkMatrix4const &);
// public: void hkMatrix4::sub(class hkMatrix4const &);
// public: void hkMatrix4::mul(class hkSimdReal const &);
// public: void hkMatrix4::setMul(class hkMatrix4const &, class hkMatrix4const &);
// public: void hkMatrix4::mul(class hkMatrix4const &);
// public: int hkMatrix4::isAffineTransformation(void) const;
// public: void hkMatrix4::resetFourthRow(void);
// public: void hkMatrix4::get4x4RowMajor(float *) const;
// public: void hkMatrix4::set4x4RowMajor(float const *);
// public: void hkMatrix4::get4x4ColumnMajor(float *) const;
// public: void hkMatrix4::set4x4ColumnMajor(float const *);
// public: void hkMatrix4::set(class hkTransform const &);
// public: void hkMatrix4::get(class hkTransform &) const;
// public: hkMatrix4::hkMatrix4(class hkMatrix4const &);
// public: class hkVector4const & hkMatrix4::getColumn(int) const;
// public: float const & hkMatrix4::operator()(int, int) const;
// public: void hkMatrix4::operator=(class hkMatrix4const &);
// public: void hkMatrix4::getRow(int, class hkVector4&) const;
// public: void hkMatrix4::setMulAffine(class hkMatrix4const &, class hkMatrix4const &);
// public: void hkMatrix4::transformPosition(class hkVector4const &, class hkVector4&) const;
// public: void hkMatrix4::transformDirection(class hkVector4const &, class hkVector4&) const;

//public: class hkBool hkMatrix4::isOk(void) const
//{
//    mangled_ppc("?isOk@hkMatrix4@@QBA?AVhkBool@@XZ");
//};

//public: void hkMatrix4::transpose(void)
//{
//    mangled_ppc("?transpose@hkMatrix4@@QAAXXZ");
//};

//public: void hkMatrix4::setTranspose(class hkMatrix4const &)
//{
//    mangled_ppc("?setTranspose@hkMatrix4@@QAAXABV1@@Z");
//};

//public: void hkMatrix4::setMul(class hkSimdReal const &, class hkMatrix4const &)
//{
//    mangled_ppc("?setMul@hkMatrix4@@QAAXABVhkSimdReal@@ABV1@@Z");
//};

//public: void hkMatrix4::setMulInverseAffine(class hkMatrix4const &, class hkMatrix4const &)
//{
//    mangled_ppc("?setMulInverseAffine@hkMatrix4@@QAAXABV1@0@Z");
//};

//public: void hkMatrix4::setMulInverse(class hkMatrix4const &, class hkMatrix4const &)
//{
//    mangled_ppc("?setMulInverse@hkMatrix4@@QAAXABV1@0@Z");
//};

//public: class hkBool hkMatrix4::isApproximatelyEqual(class hkMatrix4const &, float) const
//{
//    mangled_ppc("?isApproximatelyEqual@hkMatrix4@@QBA?AVhkBool@@ABV1@M@Z");
//};

//public: enum hkResult hkMatrix4::invert(float)
//{
//    mangled_ppc("?invert@hkMatrix4@@QAA?AW4hkResult@@M@Z");
//};

//public: enum hkResult hkMatrix4::setInverse(class hkMatrix4const &, float)
//{
//    mangled_ppc("?setInverse@hkMatrix4@@QAA?AW4hkResult@@ABV1@M@Z");
//};

//public: void hkMatrix4::add(class hkMatrix4const &)
//{
//    mangled_ppc("?add@hkMatrix4@@QAAXABV1@@Z");
//};

//public: void hkMatrix4::sub(class hkMatrix4const &)
//{
//    mangled_ppc("?sub@hkMatrix4@@QAAXABV1@@Z");
//};

//public: void hkMatrix4::mul(class hkSimdReal const &)
//{
//    mangled_ppc("?mul@hkMatrix4@@QAAXABVhkSimdReal@@@Z");
//};

//public: void hkMatrix4::setMul(class hkMatrix4const &, class hkMatrix4const &)
//{
//    mangled_ppc("?setMul@hkMatrix4@@QAAXABV1@0@Z");
//};

//public: void hkMatrix4::mul(class hkMatrix4const &)
//{
//    mangled_ppc("?mul@hkMatrix4@@QAAXABV1@@Z");
//};

//public: int hkMatrix4::isAffineTransformation(void) const
//{
//    mangled_ppc("?isAffineTransformation@hkMatrix4@@QBAHXZ");
//};

//public: void hkMatrix4::resetFourthRow(void)
//{
//    mangled_ppc("?resetFourthRow@hkMatrix4@@QAAXXZ");
//};

//public: void hkMatrix4::get4x4RowMajor(float *) const
//{
//    mangled_ppc("?get4x4RowMajor@hkMatrix4@@QBAXPAM@Z");
//};

//public: void hkMatrix4::set4x4RowMajor(float const *)
//{
//    mangled_ppc("?set4x4RowMajor@hkMatrix4@@QAAXPBM@Z");
//};

//public: void hkMatrix4::get4x4ColumnMajor(float *) const
//{
//    mangled_ppc("?get4x4ColumnMajor@hkMatrix4@@QBAXPAM@Z");
//};

//public: void hkMatrix4::set4x4ColumnMajor(float const *)
//{
//    mangled_ppc("?set4x4ColumnMajor@hkMatrix4@@QAAXPBM@Z");
//};

//public: void hkMatrix4::set(class hkTransform const &)
//{
//    mangled_ppc("?set@hkMatrix4@@QAAXABVhkTransform@@@Z");
//};

//public: void hkMatrix4::get(class hkTransform &) const
//{
//    mangled_ppc("?get@hkMatrix4@@QBAXAAVhkTransform@@@Z");
//};

//public: hkMatrix4::hkMatrix4(class hkMatrix4const &)
//{
//    mangled_ppc("??0hkMatrix4@@QAA@ABV0@@Z");
//};

//public: class hkVector4const & hkMatrix4::getColumn(int) const
//{
//    mangled_ppc("?getColumn@hkMatrix4@@QBAABVhkVector4@@H@Z");
//};

//public: float const & hkMatrix4::operator()(int, int) const
//{
//    mangled_ppc("??RhkMatrix4@@QBAABMHH@Z");
//};

//public: void hkMatrix4::operator=(class hkMatrix4const &)
//{
//    mangled_ppc("??4hkMatrix4@@QAAXABV0@@Z");
//};

//public: void hkMatrix4::getRow(int, class hkVector4&) const
//{
//    mangled_ppc("?getRow@hkMatrix4@@QBAXHAAVhkVector4@@@Z");
//};

//public: void hkMatrix4::setMulAffine(class hkMatrix4const &, class hkMatrix4const &)
//{
//    mangled_ppc("?setMulAffine@hkMatrix4@@QAAXABV1@0@Z");
//};

//public: void hkMatrix4::transformPosition(class hkVector4const &, class hkVector4&) const
//{
//    mangled_ppc("?transformPosition@hkMatrix4@@QBAXABVhkVector4@@AAV2@@Z");
//};

//public: void hkMatrix4::transformDirection(class hkVector4const &, class hkVector4&) const
//{
//    mangled_ppc("?transformDirection@hkMatrix4@@QBAXABVhkVector4@@AAV2@@Z");
//};

