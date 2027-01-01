#pragma once
#ifndef __HKPDEFAULTTOIRESOURCEMGR_H__
#define __HKPDEFAULTTOIRESOURCEMGR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkClass.h"

enum hkResult;
struct hkpToiEvent;

enum hkpToiResourceMgrResponse
{
    TOI_RESPONSE_CONTINUE,
    TOI_RESPONSE_STOP
};

struct hkpToiResources
{
    int m_minPriorityToProcess;
    int m_maxNumEntities;
    int m_maxNumActiveEntities;
    int m_maxNumConstraints;
    int m_numToiSolverIterations;
    int m_numToiSolverMicrosteps;
    char * m_scratchpad;
    int m_scratchpadSize;
};

class hkpToiResourceMgr : public hkReferencedObject
{
public:
    struct ConstraintViolationInfo;

    virtual hkResult beginToiAndSetupResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources & resourcesOut) = 0;
    virtual ~hkpToiResourceMgr() {}
    virtual hkpToiResourceMgrResponse cannotSolve(hkArray<ConstraintViolationInfo> & violations) { return TOI_RESPONSE_CONTINUE; }
    virtual hkpToiResourceMgrResponse resourcesDepleted() { return TOI_RESPONSE_STOP; }
    virtual void endToiAndFreeResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources const & resources) = 0;
};

class hkpDefaultToiResourceMgr : public hkpToiResourceMgr
{
public:
    hkpDefaultToiResourceMgr();
    virtual ~hkpDefaultToiResourceMgr();
    virtual hkResult beginToiAndSetupResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources & resourcesOut);
    virtual void endToiAndFreeResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources const & resources);
    virtual hkClass const * getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpToiResourceMgrResponse resourcesDepleted();
    virtual hkpToiResourceMgrResponse cannotSolve(hkArray<ConstraintViolationInfo> & violations);

private:
    hkBool shouldHandleGivenToi(hkpToiEvent const & event);
    int m_allocatedSize;
    int m_scratchpadSize;
};

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpDefaultToiResourceMgrClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDEFAULTTOIRESOURCEMGR_H__

