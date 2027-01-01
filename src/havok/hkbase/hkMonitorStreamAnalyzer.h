#pragma once
#ifndef __HKMONITORSTREAMANALYZER_H__
#define __HKMONITORSTREAMANALYZER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMonitorStreamAnalyzerClass.h"

class hkMonitorStreamAnalyzer
{
public:
    static void extractStringMap(char const * begin, char const * end, hkPointerMap<void const *, char const *> & strings);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMONITORSTREAMANALYZER_H__

