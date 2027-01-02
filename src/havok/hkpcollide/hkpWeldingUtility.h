#pragma once
#ifndef __HKPWELDINGUTILITY_H__
#define __HKPWELDINGUTILITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkClass;
class hkBool;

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

    struct SinCosTableEntry
    {
        float m_values[6];
    };
    static SinCosTableEntry m_sinCosTable[];
    static void calcSnapVectorOneSided(hkVector4 const & normal, hkVector4 const & edge, int code, WeldingType type, hkVector4 & result);
    static void initWeldingTable(float snapCollisionToConvexEdgeThreshold, float snapCollisionToConcaveEdgeThreshold);
    static void calcSnapVector(hkVector4 const & normal, hkVector4 const & edge, int code, SectorType sector, hkVector4 & result);
    static SectorType getSector(hkVector4 const & triangleNormal, hkVector4 const & collisionNormal, int edgeBitcode);
    static hkBool shouldSnapOneSided(WeldingType weldingType, hkVector4 const & triangleNormal, hkVector4 const & collisionNormal, int edgeBitcode);
    static void snapCollisionNormal(hkVector4 const & triangleNormal, hkVector4 const & edge, int edgeBitcode, SectorType sector, hkVector4 & collisionNormalInOut);

    static hkClass const & staticClass();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWELDINGUTILITY_H__

