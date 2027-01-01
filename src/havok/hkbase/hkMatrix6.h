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
    hkMatrix6(hkMatrix6 const & other);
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

    hkVector4 m_lin;
    hkVector4 m_ang;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATRIX6_H__

