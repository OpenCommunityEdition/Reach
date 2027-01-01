#pragma once
#ifndef __HKPSOLVEREXPORT_H__
#define __HKPSOLVEREXPORT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpSolverInfo;
struct hkpSolverElemTemp;
class hkpJacobianSchema;
class hkpVelocityAccumulator;

/* ---------- prototypes */

extern "C" void hkExportImpulsesAndRhs(hkpSolverInfo const & info, hkpSolverElemTemp const * elemTemp,
    hkpJacobianSchema const * schemas, hkpVelocityAccumulator const * accumulators);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSOLVEREXPORT_H__

