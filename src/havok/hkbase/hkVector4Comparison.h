#pragma once

/* ---------- definitions */

#include <vectorintrinsics.h>

class hkVector4Comparison
{
public:
    enum Mask
    {
        MASK_X = 8,
        MASK_Y = 4,
        MASK_Z = 2,
        MASK_W = 1,
        MASK_XYZ = MASK_X | MASK_Y | MASK_Z
    };

    int anyIsSet(Mask mask) const;

private:
    __vector4 m_mask;
};
