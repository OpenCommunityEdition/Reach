#pragma once
#ifndef __HKINTVECTOR_H__
#define __HKINTVECTOR_H__

/* ---------- headers */

#include <ppcintrinsics.h>

/* ---------- constants */

/* ---------- definitions */

class hkIntVector
{
public:
    __vector4 & getQuad();
    __vector4 const & getQuad() const;
    operator __vector4() const;

    void setAddSaturateU16(hkIntVector a, hkIntVector b);
    void setPackModuloU32(hkIntVector a, hkIntVector b);
    template<int shift> void setShiftRight32(hkIntVector a);
    template<int shift> void setShiftLeft32(hkIntVector a);
    template<int val> void splatImmediate16();
    template<int val> void splatImmediate32();

    void convertFromF32toU32(class hkVector4 const & v);
    void convertToF32fromU32(class hkVector4 & v) const;
    __vector4 m_quad;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkIntVector::setAddSaturateU16(hkIntVector a, hkIntVector b)
{
    m_quad = __vadduhs(a.m_quad, b.m_quad);
}

inline void hkIntVector::setPackModuloU32(hkIntVector a, hkIntVector b)
{
    m_quad = __vpkuwum(a.m_quad, b.m_quad);
}

template<int shift>
inline void hkIntVector::setShiftRight32(hkIntVector a)
{
    hkIntVector s;
    s.splatImmediate32<shift>();
    m_quad = __vsrw(a, s);
}

template<int shift>
inline void hkIntVector::setShiftLeft32(hkIntVector a)
{
    hkIntVector s;
    s.splatImmediate32<shift>();
    m_quad = __vslw(a, s);
}

template<int val>
inline void hkIntVector::splatImmediate16()
{
    m_quad = __vspltish(val);
}

template<int val>
inline void hkIntVector::splatImmediate32()
{
    m_quad = __vspltisw(val);
}

#endif // __HKINTVECTOR_H__
