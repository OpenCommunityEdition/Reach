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

/* ---------- globals */

/* ---------- public code */

#endif // __HKMATRIX3_H__

