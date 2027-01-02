#pragma once
#ifndef __HKPDEFAULTTOIRESOURCEMGR_H__
#define __HKPDEFAULTTOIRESOURCEMGR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkContactPoint;
struct hkpContactPointProperties;
class hkpConstraintInstance;

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkClass.h"

enum hkResult;
struct hkpToiEvent;

enum hkpToiResourceMgrResponse
{
    TOI_RESPONSE_CONTINUE,
    HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE = 0,
    TOI_RESPONSE_STOP,
    HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP = 2
};

struct hkpToiResources
{
    hkpToiResources()
        : m_minPriorityToProcess(3)
        , m_maxNumEntities(1000)
        , m_maxNumActiveEntities(1000)
        , m_maxNumConstraints(1000)
        , m_numToiSolverIterations(4)
        , m_numToiSolverMicrosteps(4)
        , m_scratchpad(HK_NULL)
        , m_scratchpadSize(0)
    {
    }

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
    struct ConstraintViolationInfo
    {
        // fwd decls checked below
        hkpConstraintInstance * m_constraint;
        hkContactPoint * m_contactPoint;
        hkpContactPointProperties * m_contactPointProperties;
    };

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

