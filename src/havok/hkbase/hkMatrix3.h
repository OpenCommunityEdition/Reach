#pragma once
#ifndef __HKMATRIX3_H__
#define __HKMATRIX3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"

class hkMatrix3
{
public:
    hkMatrix3();
    hkMatrix3(hkMatrix3 const & other);
    static hkMatrix3 const & getIdentity();
    void operator=(hkMatrix3 const & other);
    void setZero();
    void _setTranspose(hkMatrix3 const & other);
    float & operator()(int row, int column);
    hkVector4 & getColumn(int index);
    hkVector4 const & getColumn(int index) const;
    void _add(hkMatrix3 const & other);
    void _sub(hkMatrix3 const & other);
    void _setMul(hkMatrix3 const & a, hkMatrix3 const & b);
    void setTranspose(hkMatrix3 const & other);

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

