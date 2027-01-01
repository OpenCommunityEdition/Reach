/* ---------- headers */

#include "havok\hkbase\hkMathUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"

extern hkVector4 hkVector4Zero;
extern hkMatrix4 hkMatrix4Identity;

void hkMathUtil::decomposeMatrix(hkMatrix4 const & matrix, Decomposition & out)
{
    decompose4x4ColTransform(reinterpret_cast<float const *>(&matrix), out);
}

void hkMathUtil::decomposeMatrix(hkMatrix3 const & matrix, Decomposition & out)
{
    hkMatrix4 m;
    m.setCols(matrix.getColumn(0), matrix.getColumn(1), matrix.getColumn(2), hkVector4::getZero());
    m.resetFourthRow();
    decomposeMatrix(m, out);
}

void hkMathUtil::decompose4x4ColTransform(float const * matrix, Decomposition & out)
{
    int const iterationLimit = 30;
    float const eps = 1.192092896e-7f;
    hkTransform transform;
    transform.set4x4ColumnMajor(matrix);
    hkMatrix4 matrix4;
    matrix4.set4x4ColumnMajor(matrix);
    matrix4.resetFourthRow();
    out.m_translation = transform.getTranslation();

    {
        int iterations;
        {
            hkRotation rotation, last, current;
            iterations = 0;
            last = transform.getRotation();
            do
            {
                rotation = last;
                current = rotation;
                current.invert(eps);
                current.transpose();
                hkMatrix3 sum;
                sum = rotation;
                sum.add(current);
                last.setMul(0.5f, sum);
                ++iterations;
            }
            while (iterations < iterationLimit && !last.isApproximatelyEqual(rotation, eps));
            out.m_basis = last;
        }
    }

    {
        hkVector4 axisX = out.m_basis.getColumn(0);
        axisX.normalize3();
        hkVector4 axisY = out.m_basis.getColumn(1);
        axisY.normalize3();
        hkVector4 col2 = out.m_basis.getColumn(2);
        col2.normalize3();
        {
            hkVector4 cross;
            cross.setCross(axisY, col2);
            hkSimdReal determinant = axisX.dot3(cross);
            if (determinant < 0.0f)
            {
                axisX.mul4(-1.0f);
            }
            out.m_flips = determinant < 0.0f;
        }
        {
            hkRotation rotation;
            rotation.setCols(axisX, axisY, col2);
            out.m_rotation = hkQuaternion(rotation);
            out.m_rotation.normalize();
        }
    }

    {
        hkTransform rigid;
        rigid.set(out.m_rotation, out.m_translation);
        hkTransform inverseRigid;
        inverseRigid.setInverse(rigid);
        hkMatrix4 inverseMatrix;
        inverseMatrix.set4x4ColumnMajor(reinterpret_cast<float const *>(&inverseRigid));
        inverseMatrix.resetFourthRow();
        out.m_scaleAndSkew.setMul(inverseMatrix, matrix4);
    }

    out.m_scale.set(out.m_scaleAndSkew(0, 0), out.m_scaleAndSkew(1, 1), out.m_scaleAndSkew(2, 2), 0.0f);
    {
        hkVector4 one;
        one.setAll(1.0f);
        out.m_hasScale = !out.m_scale.equals3(one, 0.001f);
    }
    {
        hkMatrix4 inverseScale;
        inverseScale.setDiagonal(1.0f / out.m_scale(0), 1.0f / out.m_scale(1), 1.0f / out.m_scale(2), 1.0f);
        out.m_skew.setMul(inverseScale, out.m_scaleAndSkew);
        out.m_hasSkew = !out.m_skew.isApproximatelyEqual(hkMatrix4::getIdentity(), 0.001f);
    }
}

hkVector4 const & hkVector4::getZero()
{
    return hkVector4Zero;
}

float & hkMatrix4::operator()(int row, int column)
{
    return getColumn(column)(row);
}

hkVector4 & hkMatrix4::getColumn(int index)
{
    return (&m_col0)[index];
}

void hkMatrix4::setCols(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d)
{
    m_col0 = a;
    m_col1 = b;
    m_col2 = c;
    m_col3 = d;
}

void hkMatrix4::setDiagonal(float a, float b, float c, float d)
{
    setZero();
    (*this)(0, 0) = a;
    (*this)(1, 1) = b;
    (*this)(2, 2) = c;
    (*this)(3, 3) = d;
}

void hkMatrix4::setZero()
{
    getColumn(0).setZero4();
    getColumn(1).setZero4();
    getColumn(2).setZero4();
    getColumn(3).setZero4();
}

hkMatrix4 const & hkMatrix4::getIdentity()
{
    return hkMatrix4Identity;
}

/* ---------- private code */

/* ---------- reverse engineering */

// void hkMathUtil::decomposeMatrix(class hkMatrix4const &, struct hkMathUtil::Decomposition &);
// void hkMathUtil::decomposeMatrix(class hkMatrix3const &, struct hkMathUtil::Decomposition &);
// void hkMathUtil::decompose4x4ColTransform(float const *, struct hkMathUtil::Decomposition &);
// public: static class hkVector4const & hkVector4::getZero(void);
// public: float & hkMatrix4::operator()(int, int);
// public: class hkVector4& hkMatrix4::getColumn(int);
// public: void hkMatrix4::setCols(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &);
// public: void hkMatrix4::setDiagonal(float, float, float, float);
// public: void hkMatrix4::setZero(void);
// public: static class hkMatrix4const & hkMatrix4::getIdentity(void);

//void hkMathUtil::decomposeMatrix(class hkMatrix4const &, struct hkMathUtil::Decomposition &)
//{
//    mangled_ppc("?decomposeMatrix@hkMathUtil@@YAXABVhkMatrix4@@AAUDecomposition@1@@Z");
//};

//void hkMathUtil::decomposeMatrix(class hkMatrix3const &, struct hkMathUtil::Decomposition &)
//{
//    mangled_ppc("?decomposeMatrix@hkMathUtil@@YAXABVhkMatrix3@@AAUDecomposition@1@@Z");
//};

//void hkMathUtil::decompose4x4ColTransform(float const *, struct hkMathUtil::Decomposition &)
//{
//    mangled_ppc("?decompose4x4ColTransform@hkMathUtil@@YAXPBMAAUDecomposition@1@@Z");
//};

//public: static class hkVector4const & hkVector4::getZero(void)
//{
//    mangled_ppc("?getZero@hkVector4@@SAABV1@XZ");
//};

//public: float & hkMatrix4::operator()(int, int)
//{
//    mangled_ppc("??RhkMatrix4@@QAAAAMHH@Z");
//};

//public: class hkVector4& hkMatrix4::getColumn(int)
//{
//    mangled_ppc("?getColumn@hkMatrix4@@QAAAAVhkVector4@@H@Z");
//};

//public: void hkMatrix4::setCols(class hkVector4const &, class hkVector4const &, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setCols@hkMatrix4@@QAAXABVhkVector4@@000@Z");
//};

//public: void hkMatrix4::setDiagonal(float, float, float, float)
//{
//    mangled_ppc("?setDiagonal@hkMatrix4@@QAAXMMMM@Z");
//};

//public: void hkMatrix4::setZero(void)
//{
//    mangled_ppc("?setZero@hkMatrix4@@QAAXXZ");
//};

//public: static class hkMatrix4const & hkMatrix4::getIdentity(void)
//{
//    mangled_ppc("?getIdentity@hkMatrix4@@SAABV1@XZ");
//};

