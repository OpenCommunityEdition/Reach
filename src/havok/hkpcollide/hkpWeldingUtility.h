#pragma once
#ifndef __HKPWELDINGUTILITY_H__
#define __HKPWELDINGUTILITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkClass;

class hkpWeldingUtility
{
public:
    enum WeldingType
    {
        WELDING_TYPE_ANTICLOCKWISE = 0,
        WELDING_TYPE_CLOCKWISE = 4,
        WELDING_TYPE_TWO_SIDED = 5,
        WELDING_TYPE_NONE = 6
    };

    enum SectorType
    {
        ACCEPT_0 = 1,
        SNAP_0 = 0,
        REJECT = 2,
        SNAP_1 = 4,
        ACCEPT_1 = 3
    };

    enum NumAngles
    {
        NUM_ANGLES = 31
    };

    static hkClass const & staticClass();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWELDINGUTILITY_H__

