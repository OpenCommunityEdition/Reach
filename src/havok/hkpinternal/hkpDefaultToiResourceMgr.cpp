/* ---------- headers */

#include "havok\hkpinternal\hkpDefaultToiResourceMgr.h"

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkStatisticsCollector.h"

#define __FILE_HAVOK__ ".\\Dynamics\\World\\Simulation\\Continuous\\ToiResourceMgr\\Default\\hkpDefaultToiResourceMgr.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpDefaultToiResourceMgrClass(
    "hkpDefaultToiResourceMgr", &hkReferencedObjectClass, sizeof(hkpDefaultToiResourceMgr),
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

hkpDefaultToiResourceMgr::hkpDefaultToiResourceMgr()
    : m_scratchpadSize(128 * 1024)
{
}

hkResult hkpDefaultToiResourceMgr::beginToiAndSetupResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources & resourcesOut)
{
    if (shouldHandleGivenToi(event))
    {
        resourcesOut.m_scratchpadSize = m_scratchpadSize;
#line 38
        HK_ASSERT2(0xf032dede, hkMemoryRouter::getInstance().solver().canAllocSingleBlock(resourcesOut.m_scratchpadSize), "Your solver buffer is too small, minimum size " << resourcesOut.m_scratchpadSize);
        m_allocatedSize = resourcesOut.m_scratchpadSize;
        resourcesOut.m_scratchpad = hkMemSolverBufAlloc<char>(m_allocatedSize);
        resourcesOut.m_numToiSolverIterations = 3;
        resourcesOut.m_numToiSolverMicrosteps = 4;
        resourcesOut.m_maxNumActiveEntities = 1000;
        resourcesOut.m_maxNumConstraints = 1000;
        resourcesOut.m_maxNumEntities = 1000;
        resourcesOut.m_minPriorityToProcess = 3;
        return static_cast<hkResult>(0);
    }
    else
    {
        return static_cast<hkResult>(1);
    }
}

void hkpDefaultToiResourceMgr::endToiAndFreeResources(hkpToiEvent const & event, hkArray<hkpToiEvent> const & events, hkpToiResources const & resources)
{
    hkMemSolverBufFree(resources.m_scratchpad, m_allocatedSize);
}

hkpDefaultToiResourceMgr::~hkpDefaultToiResourceMgr()
{
}

hkBool hkpDefaultToiResourceMgr::shouldHandleGivenToi(hkpToiEvent const & event)
{
    // The default manager accepts all time-of-impact events.
    return true;
}

void hkpDefaultToiResourceMgr::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->pushDir("hkpDefaultToiResourceMgr");
    collector->popDir();
}

hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::resourcesDepleted()
{
    {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "Toi Resources depleted!";
#line 84
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xad000302, buffer, __FILE_HAVOK__, __LINE__);
    }
    return TOI_RESPONSE_STOP;
}

hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::cannotSolve(hkArray<ConstraintViolationInfo> & violations)
{
    return TOI_RESPONSE_CONTINUE;
}

hkClass const * hkpDefaultToiResourceMgr::getClassType() const
{
    return &hkpDefaultToiResourceMgrClass;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpDefaultToiResourceMgr::`RTTI Complete Object Locator'; // "??_R4hkpDefaultToiResourceMgr@@6B@"
// hkpDefaultToiResourceMgr::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDefaultToiResourceMgr@@8"
// hkpDefaultToiResourceMgr::`RTTI Base Class Array'; // "??_R2hkpDefaultToiResourceMgr@@8"
// hkpDefaultToiResourceMgr::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDefaultToiResourceMgr@@8"
// hkpToiResourceMgr::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpToiResourceMgr@@8"
// hkpToiResourceMgr::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpToiResourceMgr@@8"
// hkpToiResourceMgr::`RTTI Base Class Array'; // "??_R2hkpToiResourceMgr@@8"
// const hkpToiResourceMgr::`RTTI Complete Object Locator'; // "??_R4hkpToiResourceMgr@@6B@"
// class hkpDefaultToiResourceMgr::`RTTI Type Descriptor'; // "??_R0?AVhkpDefaultToiResourceMgr@@@8"
// class hkpToiResourceMgr::`RTTI Type Descriptor'; // "??_R0?AVhkpToiResourceMgr@@@8"
// class hkClass const hkpDefaultToiResourceMgrClass; // "?hkpDefaultToiResourceMgrClass@@3VhkClass@@B"

// public: hkpDefaultToiResourceMgr::hkpDefaultToiResourceMgr(void);
// public: virtual enum hkResult hkpDefaultToiResourceMgr::beginToiAndSetupResources(struct hkpToiEvent const &, class hkArray<struct hkpToiEvent, struct hkContainerHeapAllocator> const &, struct hkpToiResources &);
// public: virtual void hkpDefaultToiResourceMgr::endToiAndFreeResources(struct hkpToiEvent const &, class hkArray<struct hkpToiEvent, struct hkContainerHeapAllocator> const &, struct hkpToiResources const &);
// public: virtual hkpDefaultToiResourceMgr::~hkpDefaultToiResourceMgr(void);
// private: class hkBool hkpDefaultToiResourceMgr::shouldHandleGivenToi(struct hkpToiEvent const &);
// public: virtual void hkpDefaultToiResourceMgr::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual enum hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::resourcesDepleted(void);
// public: virtual enum hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::cannotSolve(class hkArray<struct hkpToiResourceMgr::ConstraintViolationInfo, struct hkContainerHeapAllocator> &);
// public: virtual class hkClass const * hkpDefaultToiResourceMgr::getClassType(void) const;
// merged_847FCBC0;
// public: hkpToiResourceMgr::hkpToiResourceMgr(void);
// public: virtual enum hkpToiResourceMgrResponse hkpToiResourceMgr::cannotSolve(class hkArray<struct hkpToiResourceMgr::ConstraintViolationInfo, struct hkContainerHeapAllocator> &);
// public: virtual enum hkpToiResourceMgrResponse hkpToiResourceMgr::resourcesDepleted(void);
// merged_847FCC68;
// public: virtual hkpToiResourceMgr::~hkpToiResourceMgr(void);

//public: hkpDefaultToiResourceMgr::hkpDefaultToiResourceMgr(void)
//{
//    mangled_ppc("??0hkpDefaultToiResourceMgr@@QAA@XZ");
//};

//public: virtual enum hkResult hkpDefaultToiResourceMgr::beginToiAndSetupResources(struct hkpToiEvent const &, class hkArray<struct hkpToiEvent, struct hkContainerHeapAllocator> const &, struct hkpToiResources &)
//{
//    mangled_ppc("?beginToiAndSetupResources@hkpDefaultToiResourceMgr@@UAA?AW4hkResult@@ABUhkpToiEvent@@ABV?$hkArray@UhkpToiEvent@@UhkContainerHeapAllocator@@@@AAUhkpToiResources@@@Z");
//};

//public: virtual void hkpDefaultToiResourceMgr::endToiAndFreeResources(struct hkpToiEvent const &, class hkArray<struct hkpToiEvent, struct hkContainerHeapAllocator> const &, struct hkpToiResources const &)
//{
//    mangled_ppc("?endToiAndFreeResources@hkpDefaultToiResourceMgr@@UAAXABUhkpToiEvent@@ABV?$hkArray@UhkpToiEvent@@UhkContainerHeapAllocator@@@@ABUhkpToiResources@@@Z");
//};

//public: virtual hkpDefaultToiResourceMgr::~hkpDefaultToiResourceMgr(void)
//{
//    mangled_ppc("??1hkpDefaultToiResourceMgr@@UAA@XZ");
//};

//private: class hkBool hkpDefaultToiResourceMgr::shouldHandleGivenToi(struct hkpToiEvent const &)
//{
//    mangled_ppc("?shouldHandleGivenToi@hkpDefaultToiResourceMgr@@AAA?AVhkBool@@ABUhkpToiEvent@@@Z");
//};

//public: virtual void hkpDefaultToiResourceMgr::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpDefaultToiResourceMgr@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual enum hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::resourcesDepleted(void)
//{
//    mangled_ppc("?resourcesDepleted@hkpDefaultToiResourceMgr@@UAA?AW4hkpToiResourceMgrResponse@@XZ");
//};

//public: virtual enum hkpToiResourceMgrResponse hkpDefaultToiResourceMgr::cannotSolve(class hkArray<struct hkpToiResourceMgr::ConstraintViolationInfo, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?cannotSolve@hkpDefaultToiResourceMgr@@UAA?AW4hkpToiResourceMgrResponse@@AAV?$hkArray@UConstraintViolationInfo@hkpToiResourceMgr@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual class hkClass const * hkpDefaultToiResourceMgr::getClassType(void) const
//{
//    mangled_ppc("?getClassType@hkpDefaultToiResourceMgr@@UBAPBVhkClass@@XZ");
//};

//merged_847FCBC0
//{
//    mangled_ppc("merged_847FCBC0");
//};

//public: hkpToiResourceMgr::hkpToiResourceMgr(void)
//{
//    mangled_ppc("??0hkpToiResourceMgr@@QAA@XZ");
//};

//public: virtual enum hkpToiResourceMgrResponse hkpToiResourceMgr::cannotSolve(class hkArray<struct hkpToiResourceMgr::ConstraintViolationInfo, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?cannotSolve@hkpToiResourceMgr@@UAA?AW4hkpToiResourceMgrResponse@@AAV?$hkArray@UConstraintViolationInfo@hkpToiResourceMgr@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual enum hkpToiResourceMgrResponse hkpToiResourceMgr::resourcesDepleted(void)
//{
//    mangled_ppc("?resourcesDepleted@hkpToiResourceMgr@@UAA?AW4hkpToiResourceMgrResponse@@XZ");
//};

//merged_847FCC68
//{
//    mangled_ppc("merged_847FCC68");
//};

//public: virtual hkpToiResourceMgr::~hkpToiResourceMgr(void)
//{
//    mangled_ppc("??1hkpToiResourceMgr@@UAA@XZ");
//};

