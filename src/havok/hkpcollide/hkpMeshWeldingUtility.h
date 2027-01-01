#pragma once
#ifndef __HKPMESHWELDINGUTILITY_H__
#define __HKPMESHWELDINGUTILITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkpMeshWeldingUtility
{
public:
    static void calcAntiClockwiseTriangleNormal(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 & normal);
    static int calcSingleEdgeBitcode(unsigned short info, int edge);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMESHWELDINGUTILITY_H__

