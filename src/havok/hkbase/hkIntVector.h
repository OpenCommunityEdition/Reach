#pragma once
#ifndef __HKINTVECTOR_H__
#define __HKINTVECTOR_H__

/* ---------- headers */

#include <ppcintrinsics.h>
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkIntVector
{
public:
    __vector4 & getQuad();
    __vector4 const & getQuad() const;
    operator __vector4() const;

    void setZero();
    void loadAligned(unsigned int const * p);
    void loadUnaligned4(unsigned int const * p);
    void setAddSaturateU16(hkIntVector a, hkIntVector b);
    void setAddSaturateU32(hkIntVector a, hkIntVector b);
    void setSubSaturateU32(hkIntVector a, hkIntVector b);
    void setPackModuloU32(hkIntVector a, hkIntVector b);
    void setMergeHigh32(hkIntVector a, hkIntVector b);
    void setMergeHigh16(hkIntVector a, hkIntVector b);
    void setMergeLow16(hkIntVector a, hkIntVector b);
    void select32(hkIntVector a, hkIntVector b, hkVector4Comparison const & selectMask);
    void setShiftRight32(hkIntVector a, hkIntVector shift);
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

inline __vector4 & hkIntVector::getQuad()
{
    return m_quad;
}

inline __vector4 const & hkIntVector::getQuad() const
{
    return m_quad;
}

inline hkIntVector::operator __vector4() const
{
    return m_quad;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "d:\\build\\20090926_024535\\Source\\Common/Base/Math/Vector/Xbox360/hkXbox360IntVector.inl"

inline void hkIntVector::loadUnaligned4(unsigned int const * p)
{
#line 20
    HK_ASSERT2(0x18da6ae0, ((hkUlong)p & 3) == 0, "pointer for hkIntVector::loadUnaligned4 must be 4-byte aligned");
    m_quad = __vector4(__vor(__vector4(__lvlx(p, 0)), __vector4(__lvrx(p, 16))));
}

inline void hkIntVector::loadAligned(unsigned int const * p)
{
#line 197
    HK_ASSERT2(0x4222072c, ((hkUlong)p & 0xf) == 0, "pointer for hkIntVector::loadAligned must be 16-byte aligned");
    m_quad = *reinterpret_cast<__vector4 const *>(p);
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

inline void hkIntVector::setAddSaturateU16(hkIntVector a, hkIntVector b)
{
    m_quad = __vadduhs(a.m_quad, b.m_quad);
}

inline void hkIntVector::setAddSaturateU32(hkIntVector a, hkIntVector b)
{
    m_quad = __vadduws(a.m_quad, b.m_quad);
}

inline void hkIntVector::setSubSaturateU32(hkIntVector a, hkIntVector b)
{
    m_quad = __vsubuws(a.m_quad, b.m_quad);
}

inline void hkIntVector::setPackModuloU32(hkIntVector a, hkIntVector b)
{
    m_quad = __vpkuwum(a.m_quad, b.m_quad);
}

inline void hkIntVector::setMergeHigh32(hkIntVector a, hkIntVector b)
{
    m_quad = __vmrghw(a.m_quad, b.m_quad);
}

inline void hkIntVector::select32(hkIntVector a, hkIntVector b, hkVector4Comparison const & selectMask)
{
    reinterpret_cast<hkVector4 *>(this)->select32(*reinterpret_cast<hkVector4 *>(&a), *reinterpret_cast<hkVector4 *>(&b), selectMask);
}

inline void hkIntVector::setShiftRight32(hkIntVector a, hkIntVector shift)
{
    m_quad = __vsrw(a, shift);
}

inline void hkIntVector::convertFromF32toU32(hkVector4 const & vIn)
{
    m_quad = __vctuxs(vIn.getQuad(), 0);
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
