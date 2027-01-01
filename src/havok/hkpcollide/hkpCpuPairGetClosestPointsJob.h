#pragma once
#ifndef __HKPCPUPAIRGETCLOSESTPOINTSJOB_H__
#define __HKPCPUPAIRGETCLOSESTPOINTSJOB_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpPairGetClosestPointsJob;
struct hkpProcessCollisionInput;
struct hkpPairGetClosestPointsCommand;

/* ---------- prototypes */

void hkCpuPairGetClosestPointsImplementation(
    hkpPairGetClosestPointsJob const & job,
    hkpProcessCollisionInput const & input,
    hkpPairGetClosestPointsCommand * commands,
    int numCommands);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCPUPAIRGETCLOSESTPOINTSJOB_H__

