#pragma once
#ifndef __HKVECTOR4_H__
#define __HKVECTOR4_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkTransform;

class hkSimdReal;

__declspec(align(16)) class hkVector4
{
public:

    float const & operator()(int index) const;
#if !defined(HK_DISABLE_MATH_CONSTRUCTORS)
    hkVector4(hkVector4 const & other);
    hkVector4();
#endif
    hkSimdReal length3() const;
    hkSimdReal distanceTo3(hkVector4 const & v) const;
    void setAddMul4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & scale);
    void setSub4(hkVector4 const & a, hkVector4 const & b);
    void setTransformedPos(hkTransform const & transform, hkVector4 const & position);
    void setTransformedInversePos(hkTransform const & transform, hkVector4 const & position);
    void setXYZ0(hkVector4 const & value);
    void setZero4();
    void sub4(hkVector4 const & other);
    void operator=(hkVector4 const & other);

    void add4(hkVector4 const & other);
    void mul4(class hkSimdReal const & scale);
    void addMul4(hkSimdReal const & scale, hkVector4 const & value);

private:
    float m_quad[4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVECTOR4_H__

