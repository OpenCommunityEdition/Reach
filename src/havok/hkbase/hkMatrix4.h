#pragma once
#ifndef __HKMATRIX4_H__
#define __HKMATRIX4_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

#include "havok/hkbase/hkResult.h"

class hkMatrix4
{
public:
    static hkMatrix4 const & getIdentity();

    hkMatrix4(hkMatrix4 const & other);
    hkBool isOk() const;
    void transpose();
    void setTranspose(hkMatrix4 const & a);
    void setMul(hkSimdReal const & scale, hkMatrix4 const & a);
    void setMulInverseAffine(hkMatrix4 const & a, hkMatrix4 const & b);
    void setMulInverse(hkMatrix4 const & a, hkMatrix4 const & b);
    hkResult invert(float epsilon);
    hkResult setInverse(hkMatrix4 const & a, float epsilon);
    void add(hkMatrix4 const & a);
    void sub(hkMatrix4 const & a);
    void mul(hkSimdReal const & scale);
    int isAffineTransformation() const;
    void get4x4RowMajor(float * data) const;
    void set4x4RowMajor(float const * data);
    void get4x4ColumnMajor(float * data) const;
    void set(hkTransform const & transform);
    void get(hkTransform & transform) const;
    hkVector4 & getColumn(int index);
    void setCols(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d);
    void resetFourthRow();
    void set4x4ColumnMajor(float const * matrix);
    void setMul(hkMatrix4 const & a, hkMatrix4 const & b);
    void setDiagonal(float a, float b, float c, float d);
    hkBool isApproximatelyEqual(hkMatrix4 const & other, float epsilon) const;
    hkVector4 const & getColumn(int index) const;
    float const & operator()(int row, int column) const;
    void operator=(hkMatrix4 const & other);
    void getRow(int row, hkVector4 & result) const;
    void setMulAffine(hkMatrix4 const & a, hkMatrix4 const & b);
    void transformPosition(hkVector4 const & position, hkVector4 & result) const;
    void transformDirection(hkVector4 const & direction, hkVector4 & result) const;
    hkMatrix4();

    void setZero();
    void setIdentity();
    void mul(hkMatrix4 const & other);
    float & operator()(int row, int column);

    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;
};

template<>
struct hkIsPodType<hkMatrix4> : public hkTraitBool<true>
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATRIX4_H__

