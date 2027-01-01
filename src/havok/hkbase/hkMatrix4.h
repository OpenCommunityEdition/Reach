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

