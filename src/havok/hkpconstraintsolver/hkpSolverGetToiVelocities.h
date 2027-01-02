#pragma once
#ifndef __HKPSOLVERGETTOIVELOCITIES_H__
#define __HKPSOLVERGETTOIVELOCITIES_H__

/* ---------- headers */

#ifndef HK_LIBRARY_BUILD
#define HK_LIBRARY_BUILD
#endif
#include "havok/hkpconstraintsolver/hkpSimpleContactConstraintInfo.h"
#include "havok/hkbase/hkRadixSort.h"

/* ---------- constants */

/* ---------- definitions */

class hkpJacobianGotoSchema
{
public:
    void initOffset(int offset);

    int m_typeAndFlags;
    int m_offset;
    int m_unused[2];
};

struct hkpSolverInfo;

/* ---------- prototypes */

namespace hkMath
{
    float min2(float a, float b);
}

namespace hkSolver
{
    void loadVelocityAccumulators(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b);
    hkReal calcVelocity(hkpVelocityAccumulator const & a, hkpVelocityAccumulator const & b, hkp1Lin2AngJacobian const * jacobian);
}

extern "C" int hkSolveGetToiViolatingConstraintVelocity(hkpSolverInfo const & info, hkpJacobianSchema const * schemas,
    hkpVelocityAccumulator const * accumulators, int maxVelocities, hkReal * velocities);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSOLVERGETTOIVELOCITIES_H__

