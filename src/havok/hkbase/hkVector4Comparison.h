#pragma once

/* ---------- definitions */

#include <vectorintrinsics.h>

class hkVector4Comparison
{
    friend class hkVector4;
public:
    enum Mask
    {
        MASK_NONE = 0,
        MASK_XY = 12,
        MASK_XYZW = 15,
        MASK_X = 8,
        MASK_Y = 4,
        MASK_Z = 2,
        MASK_W = 1,
        MASK_XZ = MASK_X | MASK_Z,
        MASK_XYZ = MASK_X | MASK_Y | MASK_Z
    };

    static Mask const s_components[4];
    static __vector4 const s_maskFromBits[16];
    static __vector4 const s_invMaskFromBits[16];

    void set(Mask mask);
    int anyIsSet(Mask mask) const;
    int allAreSet(Mask mask) const;
    int allAreSet() const
    {
        unsigned int condition;
        __vcmpequwR(m_mask, __vspltisw(-1), &condition);
        return condition & 0x80;
    }
    void setAnd(hkVector4Comparison const & a, hkVector4Comparison const & b);
    int getMask() const;
    void setNot(hkVector4Comparison const & a);
    void setOr(hkVector4Comparison const & a, hkVector4Comparison const & b);
    int anyIsSet() const;
    int getMask(Mask mask) const
    {
        return getMask() & mask;
    }

private:
    __vector4 m_mask;
};
