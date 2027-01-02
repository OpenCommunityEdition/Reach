#pragma once
#ifndef __HKMATRIX6_H__
#define __HKMATRIX6_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMathTypes.h"

class hkMatrix6
{
public:
    hkMatrix6();
    void operator=(hkMatrix6 const & other);
    void setZero();
    void setIdentity();
    void setInvert(hkMatrix6 const & other);
    void add(hkMatrix6 const & other);
    void sub(hkMatrix6 const & other);
    void setMul(hkMatrix6 const & a, hkMatrix6 const & b);
    void setTranspose(hkMatrix6 const & other);

    hkMatrix3 m_m[2][2];
};

class hkVector8
{
public:
    void _setMul6(hkMatrix6 const & matrix, hkVector8 const & vector);
    void setZero8();
    void setSub8(hkVector8 const & a, hkVector8 const & b);
    void add8(hkVector8 const & other);
    hkVector8 & operator=(hkVector8 const & other);

    hkVector4 m_lin;
    hkVector4 m_ang;
};

/* ---------- prototypes */

extern "C" void hkMatrix6Add(hkMatrix6 & result, hkMatrix6 const & other);
extern "C" void hkMatrix6Sub(hkMatrix6 & result, hkMatrix6 const & other);
extern "C" void hkMatrix6SetMul(hkMatrix6 & result, hkMatrix6 const & a, hkMatrix6 const & b);
extern "C" void hkMatrix6SetMulV(hkVector8 & result, hkMatrix6 const & matrix, hkVector8 const & vector);
extern "C" void hkMatrix6SetTranspose(hkMatrix6 & result, hkMatrix6 const & matrix);
extern "C" void hkMatrix6SetInvert(hkMatrix6 & result, hkMatrix6 const & matrix);

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATRIX6_H__

