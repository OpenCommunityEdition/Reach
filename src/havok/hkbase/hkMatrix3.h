#pragma once
#ifndef __HKMATRIX3_H__
#define __HKMATRIX3_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"

class hkMatrix3
{
    friend class hkRotation;
public:
    void mul(hkSimdReal const & scale);
    hkResult invert(float epsilon);
    void transpose();
    void add(hkMatrix3 const & other);
    void setMul(hkSimdReal const & scale, hkMatrix3 const & matrix);
    hkBool isOk() const;
    bool isSymmetric(float epsilon) const;
    hkBool isApproximatelyEqual(hkMatrix3 const & other, float epsilon) const;
    void setCols(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c);
    void setRows(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c);
    hkMatrix3();
    void setMul(hkMatrix3 const & a, hkMatrix3 const & b);
    void setIdentity();
    void setMulInverseMul(class hkRotation const & a, hkMatrix3 const & b);

    hkMatrix3(hkMatrix3 const & other);
    static hkMatrix3 const & getIdentity();
    void operator=(hkMatrix3 const & other);
    void setDiagonal(float x, float y, float z);
    float const & operator()(int row, int column) const;
    void setMulInverse(hkMatrix3 const & matrix, class hkRotation const & rotation);
    void changeBasis(hkRotation const & rotation);
    void setZero();
    void _setTranspose(hkMatrix3 const & other);
    float & operator()(int row, int column);
    hkVector4 & getColumn(int index);
    hkVector4 const & getColumn(int index) const;
    void _add(hkMatrix3 const & other);
    void setCrossSkewSymmetric(hkVector4 const & v);
    void sub(hkMatrix3 const & other);
    void _sub(hkMatrix3 const & other);
    void _setMul(hkMatrix3 const & a, hkMatrix3 const & b);
    void setTranspose(hkMatrix3 const & other);
    void addMul(hkSimdReal const & scale, hkMatrix3 const & a);
    void invertSymmetric();
    void mul(hkMatrix3 const & other);
    hkSimdReal getDeterminant();
    hkResult diagonalizeSymmetric(hkMatrix3 & vectors, hkVector4 & values, int maxIterations, float epsilon) const;
    void getRows(hkVector4 & row0, hkVector4 & row1, hkVector4 & row2) const;
    void multiplyVector(hkVector4 const & v, hkVector4 & out) const;
    void getCols(hkVector4 & x, hkVector4 & y, hkVector4 & z) const;
    void getRow(int row, hkVector4 & r) const;

private:
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
};

/* ---------- prototypes */

extern "C" void hkMatrix3_setMulMat3Mat3(hkMatrix3 * result, hkMatrix3 const * a, hkMatrix3 const * b);
extern "C" void hkMatrix3_invertSymmetric(hkMatrix3 * matrix);

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATRIX3_H__

