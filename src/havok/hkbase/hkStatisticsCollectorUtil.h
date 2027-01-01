#pragma once
#ifndef __HKSTATISTICSCOLLECTORUTIL_H__
#define __HKSTATISTICSCOLLECTORUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkClassMember;

class hkStatisticsCollectorUtil
{
public:
    static hkBool hasContents(hkClass const & cls);
    static void addClassContentsAll(void const * object, hkClass const & cls, hkStatisticsCollector * collector);

    static hkBool isMemberSimple(hkClassMember const & member);
    static hkBool isClassSimple(hkClass const & cls);
    static void addClassContents(void const * object, hkClass const & cls, hkStatisticsCollector * collector);
    static void addClassContentsAll(hkReferencedObject const * object, hkStatisticsCollector * collector);
    static void defaultCalcStatistics(void const * object, hkClass const & cls, hkStatisticsCollector * collector);
    static void defaultCalcStatistics(hkReferencedObject const * object, hkStatisticsCollector * collector);

protected:
    static void _addCstring(hkClassMember const & member, char const * string, hkStatisticsCollector * collector);
    static void _addObject(char const * name, void const * object, hkClass const & cls, hkStatisticsCollector * collector);
    static int _getArrayElementSize(hkClassMember const & member);
    static void _addArrayData(char const * name, void * data, int size, int capacity, int elementSize, hkStatisticsCollector * collector);
    static void _addHomogeneousArrayContents(char const * name, hkClass const & cls, void * data, int size, hkStatisticsCollector * collector);
    static void _addArrayContents(hkClassMember const & member, void * data, int size, hkStatisticsCollector * collector);
    static void _addObjectContents(char const * name, void const * object, hkClass const & cls, hkStatisticsCollector * collector);
    static hkBool _isClassSimple(hkClass const & cls);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTATISTICSCOLLECTORUTIL_H__

