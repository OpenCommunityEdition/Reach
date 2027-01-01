#pragma once
#ifndef __HKPAGENTMACHINEUTIL_H__
#define __HKPAGENTMACHINEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkStatisticsCollector;
struct hkpAgent1nTrack;
struct hkpAgentNnTrack;
struct hkpCollisionInput;

class hkpAgentMachineUtil
{
public:
    static void calc1nStatistics(hkpAgent1nTrack const &, hkpCollisionInput const &, hkStatisticsCollector *);
    static void calcNnStatistics(hkpAgentNnTrack const &, hkpCollisionInput const &, hkStatisticsCollector *);
    static void calcNnStatisticsContactMgrsOnly(hkpAgentNnTrack const &, hkStatisticsCollector *);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAGENTMACHINEUTIL_H__

