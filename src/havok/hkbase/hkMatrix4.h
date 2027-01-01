#pragma once
#ifndef __HKMATRIX4_H__
#define __HKMATRIX4_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

class hkMatrix4
{
public:
    static hkMatrix4 const & getIdentity();
    hkVector4 & getColumn(int index);
    void setCols(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d);
    void resetFourthRow();
    void set4x4ColumnMajor(float const * matrix);
    void setMul(hkMatrix4 const & a, hkMatrix4 const & b);
    void setDiagonal(float a, float b, float c, float d);
    hkBool isApproximatelyEqual(hkMatrix4 const & other, float epsilon) const;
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

