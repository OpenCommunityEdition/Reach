#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgent3Bridge.h"
#include "havok/hkpcollide/hkpNullAgent.h"
#include "havok/hkpcollide/hkpContactMgrFactory.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkPadSpuInline.h"

#define __FILE_HAVOK__ ".\\Dispatch\\hkpCollisionDispatcher.cpp"

namespace hkNullAgent3
{
    void * create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data)
    {
        char const * nameA = hkGetShapeTypeName(input.m_bodyA->getShape()->getType());
        char const * nameB = hkGetShapeTypeName(input.m_bodyB->getShape()->getType());
#line 51
        HK_WARN_ONCE(0x523361df, "Have you called hkpAgentRegisterUtil::registerAllAgents? Do not know how to dispatch types " << nameA << " vs " << nameB);
        entry->m_streamCommand = hkAgent3::STREAM_NULL;
        return data;
    }

    void destroy(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *)
    {
        // The retail null agent has no state to release.
    }

    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void * data, hkVector4 *, hkpProcessCollisionOutput &)
    {
        return data;
    }
}

hkpCollisionDispatcher::Agent3Funcs::Agent3Funcs()
    : m_isPredictive(false), m_ignoreSymmetricVersion(false), m_reusePreviousEntry(false)
{
    m_updateFilterFunc = HK_NULL;
    m_calcStatisticsFunc = HK_NULL;
    m_invalidateTimFunc = HK_NULL;
    m_warpTimeFunc = HK_NULL;
    m_sepNormalFunc = HK_NULL;
}

void hkpCollisionDispatcher::resetCreationFunctions()
{
    m_numAgent2Types = 1;
    m_numAgent3Types = 1;
    for (int i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
    {
        for (int j = 0; j < HK_MAX_SHAPE_TYPE; ++j)
        {
            if (m_debugAgent2)
            {
                (*m_debugAgent2)[i][j].m_priority = 100;
                (*m_debugAgent2Predictive)[i][j].m_priority = 100;
                (*m_debugAgent3)[i][j].m_priority = 100;
                (*m_debugAgent3Predictive)[i][j].m_priority = 100;
            }
            m_agent2Types[i][j] = 0;
            m_agent3Types[i][j] = 0;
            m_agent2TypesPredictive[i][j] = 0;
            m_agent3TypesPredictive[i][j] = 0;
        }
    }

    AgentFuncs & f2 = m_agentFuncs[0];
    f2.m_createFunc = hkpNullAgent::createNullAgent;
    f2.m_getPenetrationsFunc = hkpNullAgent::staticGetPenetrations;
    f2.m_getClosestPointFunc = hkpNullAgent::staticGetClosestPoints;
    f2.m_linearCastFunc = hkpNullAgent::staticLinearCast;
    f2.m_isFlipped = false;
    f2.m_isPredictive = true;

    Agent3FuncsIntern & f3 = m_agent3Funcs[0];
    f3.m_createFunc = hkNullAgent3::create;
    f3.m_destroyFunc = hkNullAgent3::destroy;
    f3.m_cleanupFunc = HK_NULL;
    f3.m_removePointFunc = HK_NULL;
    f3.m_commitPotentialFunc = HK_NULL;
    f3.m_createZombieFunc = HK_NULL;
    f3.m_updateFilterFunc = HK_NULL;
    f3.m_calcStatisticsFunc = HK_NULL;
    f3.m_sepNormalFunc = HK_NULL;
    f3.m_invalidateTimFunc = HK_NULL;
    f3.m_warpTimeFunc = HK_NULL;
    f3.m_processFunc = hkNullAgent3::process;
    f3.m_symmetric = hkAgent3::IS_SYMMETRIC;

    int bridgeId = hkAgent3Bridge::registerAgent3(this);
#line 122
    HK_ASSERT(0xf05dae13, bridgeId == HK_AGENT_TYPE_BRIDGE);
    m_collisionAgentsRegistered = false;
    if (m_debugAgent3)
    {
        for (int i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
        {
            for (int j = 0; j < HK_MAX_SHAPE_TYPE; ++j)
            {
                (*m_debugAgent3)[i][j].m_priority = 100;
                (*m_debugAgent3Predictive)[i][j].m_priority = 100;
            }
        }
    }
}

hkpCollisionDispatcher::hkpCollisionDispatcher(CreateAgentFunc createNullAgent, hkpContactMgrFactory * factory)
    : m_createNullAgent(createNullAgent)
{
    m_debugAgent2 = hkMemDebugBlockAlloc<DebugTable>(1);
    m_debugAgent2Predictive = hkMemDebugBlockAlloc<DebugTable>(1);
    m_debugAgent3 = hkMemDebugBlockAlloc<DebugTable>(1);
    m_debugAgent3Predictive = hkMemDebugBlockAlloc<DebugTable>(1);
    m_collisionAgentsRegistered = false;
    m_enableChecks = true;
    m_numAgent3Types = 0;
    m_agent2Registered = false;
    for (int i = 0; i < HK_MAX_RESPONSE_TYPE; ++i)
    {
        for (int j = 0; j < HK_MAX_RESPONSE_TYPE; ++j)
        {
            m_contactMgrFactories[i][j] = factory;
            if (factory)
            {
                factory->addReference();
            }
        }
    }
    for (int i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
    {
        m_hasAlternateType[i] = 1 << i;
    }
    resetCreationFunctions();
    m_agent3Registered = false;
}

void hkpCollisionDispatcher::setEnableChecks(hkBool enable)
{
    m_enableChecks = enable;
}

void hkpCollisionDispatcher::disableDebugging()
{
    if (m_debugAgent2)
    {
        hkMemDebugBlockFree(m_debugAgent2, 1);
        hkMemDebugBlockFree(m_debugAgent2Predictive, 1);
        hkMemDebugBlockFree(m_debugAgent3, 1);
        hkMemDebugBlockFree(m_debugAgent3Predictive, 1);
        m_debugAgent2 = HK_NULL;
        m_debugAgent2Predictive = HK_NULL;
        m_debugAgent3 = HK_NULL;
        m_debugAgent3Predictive = HK_NULL;
    }
}

hkpCollisionDispatcher::~hkpCollisionDispatcher()
{
    disableDebugging();
    for (int i = 0; i < HK_MAX_RESPONSE_TYPE; ++i)
    {
        for (int j = 0; j < HK_MAX_RESPONSE_TYPE; ++j)
        {
            if (m_contactMgrFactories[i][j])
            {
                m_contactMgrFactories[i][j]->removeReference();
            }
        }
    }
}

void hkpCollisionDispatcher::operator delete(void * object)
{
    hkpCollisionDispatcher * dispatcher = static_cast<hkpCollisionDispatcher *>(object);
    hkMemoryRouter::getInstance().heap().blockFree(object, dispatcher->m_memSizeAndFlags);
}

void hkpCollisionDispatcher::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("shapeInheritanceArray", m_shapeInheritance);
    for (int i = 0; i < HK_MAX_RESPONSE_TYPE; ++i)
    {
        for (int j = 0; j < HK_MAX_RESPONSE_TYPE; ++j)
        {
            collector->addReferencedObject("contactMgrFactory", m_contactMgrFactories[i][j], 0);
        }
    }
}

void hkpCollisionDispatcher::registerCollisionAgent(AgentFuncs & f, hkpShapeType typeA, hkpShapeType typeB)
{
#line 235
    HK_ASSERT2(0xad000301, m_numAgent2Types < HK_MAX_AGENT2_TYPES, "You are running out of agent2 entries");
    m_agentFuncs[m_numAgent2Types] = f;
    internalRegisterCollisionAgent(m_agent3Types, HK_AGENT_TYPE_BRIDGE, typeA, typeB, typeA, typeB, m_debugAgent3);
    internalRegisterCollisionAgent(m_agent2Types, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2);
    if (f.m_isPredictive)
    {
        internalRegisterCollisionAgent(m_agent3TypesPredictive, HK_AGENT_TYPE_BRIDGE, typeA, typeB, typeA, typeB, m_debugAgent3Predictive);
        internalRegisterCollisionAgent(m_agent2TypesPredictive, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2Predictive);
    }
    ++m_numAgent2Types;
}

void hkpCollisionDispatcher::registerCollisionAgent2(AgentFuncs & f, hkpShapeType typeA, hkpShapeType typeB)
{
#line 256
    HK_ASSERT2(0xad000301, m_numAgent2Types < HK_MAX_AGENT2_TYPES, "You are running out of agent2 entries");
    m_agentFuncs[m_numAgent2Types] = f;
    internalRegisterCollisionAgent(m_agent2Types, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2);
    if (f.m_isPredictive)
    {
        internalRegisterCollisionAgent(m_agent2TypesPredictive, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2Predictive);
    }
    ++m_numAgent2Types;
}

int hkpCollisionDispatcher::registerAgent3(Agent3Funcs & f, hkpShapeType typeA, hkpShapeType typeB)
{
    m_agent3Registered = true;
#line 277
    HK_ASSERT2(0xf0180404, m_numAgent3Types < HK_MAX_AGENT3_TYPES, "You are running out of agent3 entries");

    Agent3FuncsIntern f3;
    static_cast<Agent3Funcs &>(f3) = f;
    f3.m_symmetric = hkAgent3::IS_SYMMETRIC;
    if (typeA != typeB && f.m_ignoreSymmetricVersion == false)
    {
#line 288
        HK_ASSERT(0xf0342354, f.m_reusePreviousEntry == false);
        f3.m_symmetric = hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED;
        m_agent3Funcs[m_numAgent3Types] = f3;
        internalRegisterCollisionAgent(m_agent3Types, m_numAgent3Types, typeB, typeA, typeB, typeA, m_debugAgent3);
        if (f3.m_isPredictive)
        {
            internalRegisterCollisionAgent(m_agent3TypesPredictive, m_numAgent3Types, typeB, typeA, typeB, typeA, m_debugAgent3Predictive);
        }
        ++m_numAgent3Types;
#line 298
        HK_ASSERT2(0xf0180404, m_numAgent3Types < HK_MAX_AGENT3_TYPES, "You are running out of agent3 entries");
        f3.m_symmetric = hkAgent3::IS_NOT_SYMMETRIC;
    }
    int index;
    if (!f.m_reusePreviousEntry)
    {
        index = m_numAgent3Types;
        ++m_numAgent3Types;
        m_agent3Funcs[index] = f3;
    }
    else
    {
        index = m_numAgent3Types - 1;
        Agent3FuncsIntern const & fd = m_agent3Funcs[index];
#line 313
        HK_ASSERT2(0xf0653de9, fd.m_processFunc == f3.m_processFunc && fd.m_createFunc == f3.m_createFunc && fd.m_isPredictive == f3.m_isPredictive, "You have to use the same functions again");
    }
    internalRegisterCollisionAgent(m_agent3Types, index, typeA, typeB, typeA, typeB, m_debugAgent3);
    if (f3.m_isPredictive)
    {
        internalRegisterCollisionAgent(m_agent3TypesPredictive, index, typeA, typeB, typeA, typeB, m_debugAgent3Predictive);
    }
    return index;
}

void hkpCollisionDispatcher::internalRegisterCollisionAgent(unsigned char table[][HK_MAX_SHAPE_TYPE], int agentType,
    hkpShapeType typeA, hkpShapeType typeB, hkpShapeType origA, hkpShapeType origB, DebugTable * debug, int depth)
{
#line 329
    HK_ASSERT2(0x53270a5c, (hkpShapeType)HK_SHAPE_ALL <= typeA && typeA < (hkpShapeType)HK_MAX_SHAPE_TYPE, "You can only access types between [HK_SHAPE_ALL .." << HK_MAX_SHAPE_TYPE << "]");
    HK_ASSERT2(0x328325a1, (hkpShapeType)HK_SHAPE_ALL <= typeB && typeB < (hkpShapeType)HK_MAX_SHAPE_TYPE, "You can only access types between [HK_SHAPE_ALL .." << HK_MAX_SHAPE_TYPE << "]");
    HK_ASSERT2(0x76e7dd75, depth < 10, "Infinite loop: your alternate shape types have a circular dependency");

    m_collisionAgentsRegistered = true;
    for (int i = 0; i < m_shapeInheritance.getSize(); ++i)
    {
        ShapeInheritance const & entry = m_shapeInheritance[i];
        if (entry.m_alternateType == typeA)
        {
            internalRegisterCollisionAgent(table, agentType, entry.m_primaryType, typeB, origA, origB, debug, depth + 1);
        }
        if (entry.m_alternateType == typeB)
        {
            internalRegisterCollisionAgent(table, agentType, typeA, entry.m_primaryType, origA, origB, debug, depth + 1);
        }
    }
    {
        int startA = typeA;
        int beginB = typeB;
        int endA = typeA + 1;
        int endB = typeB + 1;
        int priority = depth;
        if (typeA == HK_SHAPE_ALL)
        {
            startA = HK_FIRST_SHAPE_TYPE;
            endA = HK_MAX_SHAPE_TYPE;
            ++priority;
        }
        if (typeB == HK_SHAPE_ALL)
        {
            beginB = HK_FIRST_SHAPE_TYPE;
            endB = HK_MAX_SHAPE_TYPE;
            ++priority;
        }
        for (int i = startA; i < endA; ++i)
        {
            for (int j = beginB; j < endB; ++j)
            {
                table[i][j] = static_cast<unsigned char>(agentType);
                if (debug)
                {
                    DebugEntry & entry = (*debug)[i][j];
                    if (m_enableChecks && priority > entry.m_priority)
                    {
                        char const * oldA = hkGetShapeTypeName(static_cast<hkpShapeType>(entry.m_typeA));
                        char const * oldB = hkGetShapeTypeName(static_cast<hkpShapeType>(entry.m_typeB));
                        char const * newA = hkGetShapeTypeName(typeA);
                        char const * newB = hkGetShapeTypeName(typeB);
                        char message[1024];
                        hkString::snprintf(message, 1000, "Agent handling types <%s-%s> would override more specialized agent <%s-%s>\n"
                            "Maybe the order of registering your collision agent is wrong, make sure you register your alternate type agents first", newA, newB, oldA, oldB);
#line 410
                        HK_ASSERT2(0x62b50e8a, 0, message);
                    }
#line 413
                    HK_ASSERT2(0x4271c5c2, priority < 256 && origA < 256 && origB <256, "Currently there is a limitation of 256 shape types");
                    entry.m_priority = static_cast<signed char>(priority);
                    entry.m_typeA = static_cast<signed char>(origA);
                    entry.m_typeB = static_cast<signed char>(origB);
                }
            }
        }
    }
}

void hkpCollisionDispatcher::updateHasAlternateType(hkpShapeType type, hkpShapeType alternate, int depth)
{
#line 429
    HK_ASSERT2(0x33af9996, depth < 100, "Your shape dependency graph contains a cycle");
    m_hasAlternateType[type] = m_hasAlternateType[type] | m_hasAlternateType[alternate];
    for (int i = 0; i < m_shapeInheritance.getSize(); ++i)
    {
        ShapeInheritance const & entry = m_shapeInheritance[i];
        if (entry.m_alternateType == type)
        {
            updateHasAlternateType(entry.m_primaryType, entry.m_alternateType, depth + 1);
        }
    }
}

void hkpCollisionDispatcher::registerAlternateShapeType(hkpShapeType primaryType, hkpShapeType alternateType)
{
#line 451
    HK_ASSERT2(0x3b2d0f10, (hkpShapeType)HK_FIRST_SHAPE_TYPE <= primaryType && primaryType < (hkpShapeType)HK_MAX_SHAPE_TYPE, "You can only access types between [HK_FIRST_SHAPE_TYPE ..." << HK_MAX_SHAPE_TYPE << "]");
    HK_ASSERT2(0x549a2997, (hkpShapeType)HK_FIRST_SHAPE_TYPE <= alternateType && alternateType < (hkpShapeType)HK_MAX_SHAPE_TYPE, "You can only access types between [HK_FIRST_SHAPE_TYPE ..." << HK_MAX_SHAPE_TYPE << "]");
    HK_ASSERT2(0x350560c3, primaryType != alternateType, "Your primary type must be different from the alternateType");
    if (m_collisionAgentsRegistered != false)
    {
#line 461
        HK_ASSERT2(0x70111344, 0, "You have to register all shapeTypes before call registerCollisionAgent() ");
    }
    for (int i = 0; i < m_shapeInheritance.getSize(); ++i)
    {
        ShapeInheritance const & entry = m_shapeInheritance[i];
        if (entry.m_primaryType == primaryType && entry.m_alternateType == alternateType)
        {
#line 473
            HK_WARN(0x3e3a6c67, "Agent registered twice, deleting the original entry");
            m_shapeInheritance.removeAtAndCopy(i);
            --i;
        }
    }
    updateHasAlternateType(primaryType, alternateType, 0);
    {
        ShapeInheritance & entry = m_shapeInheritance.expandOne();
        entry.m_primaryType = primaryType;
        entry.m_alternateType = alternateType;
    }
}

void hkpCollisionDispatcher::registerContactMgrFactory(hkpContactMgrFactory * factory, int responseA, int responseB)
{
#line 502
    HK_ASSERT2(0x14b1ad5b, 0 <= responseA && responseA < HK_MAX_RESPONSE_TYPE, "Response Type A is outside [ 0 .. " << HK_MAX_RESPONSE_TYPE << "]");
    HK_ASSERT2(0x154b139d, 0 <= responseB && responseB < HK_MAX_RESPONSE_TYPE, "Response Type B is outside [ 0 .. " << HK_MAX_RESPONSE_TYPE << "]");
    factory->addReference();
    m_contactMgrFactories[responseB][responseA]->removeReference();
    m_contactMgrFactories[responseB][responseA] = factory;
    factory->addReference();
    m_contactMgrFactories[responseA][responseB]->removeReference();
    m_contactMgrFactories[responseA][responseB] = factory;
}

void hkpCollisionDispatcher::registerContactMgrFactoryWithAll(hkpContactMgrFactory * factory, int responseA)
{
#line 516
    HK_ASSERT2(0x478d2d55, responseA < HK_MAX_RESPONSE_TYPE, "You can only register types between [0.." << HK_MAX_RESPONSE_TYPE << "]");
    for (int responseB = 0; responseB < HK_MAX_RESPONSE_TYPE; ++responseB)
    {
        factory->addReference();
        m_contactMgrFactories[responseB][responseA]->removeReference();
        m_contactMgrFactories[responseB][responseA] = factory;
        factory->addReference();
        m_contactMgrFactories[responseA][responseB]->removeReference();
        m_contactMgrFactories[responseA][responseB] = factory;
    }
}

#define HK_REPORT(msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf, __FILE_HAVOK__, __LINE__); \
    } while (0)

void hkpCollisionDispatcher::debugPrintTable()
{
    char text[256];
    hkSingleton<hkError>::getInstance().sectionBegin(0x5e4345e4, "hkpCollisionDispatcher::debugPrintTable");
    if (!m_debugAgent2 || !m_debugAgent2Predictive)
    {
#line 538
        HK_WARN(0xf0324455, "Debugging disabled, cannot print debug table");
        return;
    }
    for (int i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
    {
        hkStringBuf title("\nEntries for (continuous)", hkGetShapeTypeName(static_cast<hkpShapeType>(i)), HK_NULL, HK_NULL, HK_NULL, HK_NULL);
#line 546
        HK_REPORT(title);
        for (int j = 1; j < HK_MAX_SHAPE_TYPE; ++j)
        {
            DebugEntry const & debugEntry = (*m_debugAgent2Predictive)[i][j];
            if (debugEntry.m_priority >= 100)
            {
                continue;
            }
            char const * shapeType = hkGetShapeTypeName(static_cast<hkpShapeType>(j));
            char const * nameA = hkGetShapeTypeName(static_cast<hkpShapeType>(debugEntry.m_typeA));
            char const * nameB = hkGetShapeTypeName(static_cast<hkpShapeType>(debugEntry.m_typeB));
            hkString::snprintf(text, 255, "vs %30s <%i:%s-%s>", shapeType, debugEntry.m_priority, nameA, nameB);
#line 561
            HK_REPORT(text);
        }
    }
    for (int i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
    {
        hkStringBuf title("\nEntries for (discrete)", hkGetShapeTypeName(static_cast<hkpShapeType>(i)), HK_NULL, HK_NULL, HK_NULL, HK_NULL);
#line 569
        HK_REPORT(title);
        for (int j = 1; j < HK_MAX_SHAPE_TYPE; ++j)
        {
            DebugEntry const & debugEntry = (*m_debugAgent2)[i][j];
            if (debugEntry.m_priority >= 100)
            {
                continue;
            }
            char const * shapeType = hkGetShapeTypeName(static_cast<hkpShapeType>(j));
            char const * nameA = hkGetShapeTypeName(static_cast<hkpShapeType>(debugEntry.m_typeA));
            char const * nameB = hkGetShapeTypeName(static_cast<hkpShapeType>(debugEntry.m_typeB));
            hkString::snprintf(text, 255, "vs %30s <%i:%s-%s>", shapeType, debugEntry.m_priority, nameA, nameB);
#line 584
            HK_REPORT(text);
        }
    }
    hkSingleton<hkError>::getInstance().sectionEnd();
}

#undef HK_REPORT

void hkpCollisionDispatcher::initCollisionQualityInfo(InitCollisionQualityInfo & info)
{
    enum Quality { INVALID, DISCRETE, SIMPLIFIED_TOI, TOI, TOI_HIGHER, TOI_FORCED, CHARACTER, EXPAND_MANIFOLD };
    m_minDeltaTime = info.m_minDeltaTime;
    m_maxLinearVelocity = info.m_maxLinearVelocity;
    float distance = 0.5f * info.m_gravityLength * info.m_minDeltaTime * info.m_minDeltaTime;
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[DISCRETE];
        sq.m_enableToiWeld = info.m_enableToiWeld;
        sq.m_keepContact = info.m_collisionTolerance;
        sq.m_create4dContact = info.m_collisionTolerance;
        sq.m_manifoldTimDistance = info.m_collisionTolerance;
        if (info.m_enableNegativeManifoldTimDistance)
        {
            sq.m_manifoldTimDistance = -2.0f * distance;
        }
        sq.m_createContact = info.m_collisionTolerance;
        if (info.m_enableNegativeCreateContact)
        {
            sq.m_createContact = -1.0f * distance;
        }
        sq.m_maxConstraintViolation = 3.40282e38f;
        sq.m_useContinuousPhysics = 0;
        sq.m_useSimpleToiHandling = false;
        sq.m_constraintPriority = info.m_defaultConstraintPriority;
        float separation = -1.0e20f;
        sq.m_minSeparation = separation * 0.5f;
        sq.m_minExtraSeparation = separation * 0.5f;
        sq.m_toiSeparation = separation * 0.1f;
        sq.m_toiExtraSeparation = separation * 0.1f;
        sq.m_toiAccuracy = hkMath::fabs(separation * 0.05f);
        sq.m_minSafeDeltaTime = 1.0f;
        sq.m_minAbsoluteSafeDeltaTime = 1.0f;
        sq.m_minToiDeltaTime = 1.0f;
    }

    m_collisionQualityInfo[EXPAND_MANIFOLD] = m_collisionQualityInfo[DISCRETE];
    m_collisionQualityInfo[SIMPLIFIED_TOI] = m_collisionQualityInfo[DISCRETE];
    m_collisionQualityInfo[TOI] = m_collisionQualityInfo[DISCRETE];
    m_collisionQualityInfo[TOI_HIGHER] = m_collisionQualityInfo[DISCRETE];
    m_collisionQualityInfo[TOI_FORCED] = m_collisionQualityInfo[DISCRETE];
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[EXPAND_MANIFOLD];
        sq.m_manifoldTimDistance = info.m_collisionTolerance;
        sq.m_create4dContact = info.m_collisionTolerance;
        sq.m_createContact = info.m_collisionTolerance;
    }

    float minSafeDistance = 5.0f;
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[SIMPLIFIED_TOI];
        if (info.m_enableContinuousPhysics)
        {
            float fraction = 0.5f;
            sq.m_minSeparation = -1.0f * fraction;
            sq.m_minExtraSeparation = -1.0f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationSimplifiedToi - 1.0f);
            sq.m_toiSeparation = -0.5f * fraction;
            sq.m_toiExtraSeparation = -0.7f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationSimplifiedToi - 1.0f);
            sq.m_toiAccuracy = -0.3f * sq.m_toiExtraSeparation;
            sq.m_maxConstraintViolation = -1.0f * sq.m_minExtraSeparation;
            sq.m_minSafeDeltaTime = minSafeDistance / info.m_maxLinearVelocity;
            sq.m_minAbsoluteSafeDeltaTime = 0.005f / info.m_maxLinearVelocity;
            sq.m_minToiDeltaTime = -2.0f * sq.m_minExtraSeparation / info.m_maxLinearVelocity;
            sq.m_constraintPriority = info.m_toiConstraintPriority;
            sq.m_useContinuousPhysics = 1;
            sq.m_useSimpleToiHandling = true;
#line 693
            HK_ASSERT2(0xad2342da, sq.m_minToiDeltaTime > 0.0f && sq.m_minSafeDeltaTime > 0.0f, "Internal error: incorrect initialization of surface qualities.");
        }
    }
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[TOI];
        if (info.m_enableContinuousPhysics)
        {
            float fraction = 0.5f;
            sq.m_minSeparation = -1.0f * fraction;
            sq.m_minExtraSeparation = -1.0f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToi - 1.0f);
            sq.m_toiSeparation = -0.5f * fraction;
            sq.m_toiExtraSeparation = -0.7f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToi - 1.0f);
            sq.m_toiAccuracy = -0.3f * sq.m_toiExtraSeparation;
            sq.m_maxConstraintViolation = -1.0f * sq.m_minExtraSeparation;
            sq.m_minSafeDeltaTime = minSafeDistance / info.m_maxLinearVelocity;
            sq.m_minAbsoluteSafeDeltaTime = 0.005f / info.m_maxLinearVelocity;
            sq.m_minToiDeltaTime = -2.0f * sq.m_minExtraSeparation / info.m_maxLinearVelocity;
            sq.m_constraintPriority = info.m_toiConstraintPriority;
            sq.m_useContinuousPhysics = 1;
#line 721
            HK_ASSERT2(0xad2342da, sq.m_minToiDeltaTime > 0.0f && sq.m_minSafeDeltaTime > 0.0f, "Internal error: incorrect initialization of surface qualities.");
        }
    }
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[TOI_HIGHER];
        if (info.m_enableContinuousPhysics)
        {
            float fraction = 0.5f;
            sq.m_minSeparation = -1.0f * fraction;
            sq.m_minExtraSeparation = -1.0f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToiHigher - 1.0f);
            sq.m_toiSeparation = -0.5f * fraction;
            sq.m_toiExtraSeparation = -0.7f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToiHigher - 1.0f);
            sq.m_toiAccuracy = -0.3f * sq.m_toiExtraSeparation;
            sq.m_maxConstraintViolation = -1.0f * sq.m_minExtraSeparation;
            sq.m_minSafeDeltaTime = minSafeDistance / info.m_maxLinearVelocity;
            sq.m_minAbsoluteSafeDeltaTime = 0.005f / info.m_maxLinearVelocity;
            sq.m_minToiDeltaTime = -1.0f * sq.m_minExtraSeparation / info.m_maxLinearVelocity;
            sq.m_constraintPriority = info.m_toiHigherConstraintPriority;
            sq.m_useContinuousPhysics = 1;
#line 748
            HK_ASSERT2(0xad2342da, sq.m_minToiDeltaTime > 0.0f && sq.m_minSafeDeltaTime > 0.0f, "Internal error: incorrect initialization of surface qualities.");
        }
    }
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[TOI_FORCED];
        sq.m_keepContact = info.m_collisionTolerance;
        if (info.m_enableContinuousPhysics)
        {
            float fraction = 0.4f;
            sq.m_minSeparation = -1.0f * fraction;
            sq.m_minExtraSeparation = -1.0f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToiForced - 1.0f);
            sq.m_toiSeparation = -0.5f * fraction;
            sq.m_toiExtraSeparation = -0.7f * (1.0f - fraction) / (info.m_numToisTillAllowedPenetrationToiForced - 1.0f);
            sq.m_toiAccuracy = -0.3f * sq.m_toiExtraSeparation;
            sq.m_maxConstraintViolation = -1.0f * sq.m_minExtraSeparation;
            sq.m_minSafeDeltaTime = minSafeDistance / info.m_maxLinearVelocity;
            sq.m_minAbsoluteSafeDeltaTime = 0.005f / info.m_maxLinearVelocity;
            sq.m_minToiDeltaTime = -1.0f * sq.m_minExtraSeparation / info.m_maxLinearVelocity;
            sq.m_constraintPriority = info.m_toiForcedConstraintPriority;
            sq.m_useContinuousPhysics = 1;
#line 778
            HK_ASSERT2(0xad2342da, sq.m_minToiDeltaTime > 0.0f && sq.m_minSafeDeltaTime > 0.0f, "Internal error: incorrect initialization of surface qualities.");
        }
    }
    {
        hkpCollisionQualityInfo & sq = m_collisionQualityInfo[CHARACTER];
        sq = m_collisionQualityInfo[TOI_FORCED];
        sq.m_manifoldTimDistance = info.m_collisionTolerance;
        sq.m_createContact = info.m_collisionTolerance;
    }

    for (int i = 0; i < 10; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            m_collisionQualityTable[i][j] = DISCRETE;
        }
    }

    m_collisionQualityTable[0][0] = INVALID;
    m_collisionQualityTable[0][1] = INVALID;
    m_collisionQualityTable[0][9] = TOI;
    m_collisionQualityTable[0][2] = DISCRETE;
    m_collisionQualityTable[0][3] = SIMPLIFIED_TOI;
    m_collisionQualityTable[0][4] = TOI_HIGHER;
    m_collisionQualityTable[0][5] = TOI_FORCED;
    m_collisionQualityTable[0][6] = TOI_HIGHER;
    m_collisionQualityTable[0][8] = CHARACTER;

    m_collisionQualityTable[1][0] = INVALID;
    m_collisionQualityTable[1][1] = INVALID;
    m_collisionQualityTable[1][9] = TOI;
    m_collisionQualityTable[1][2] = DISCRETE;
    m_collisionQualityTable[1][3] = DISCRETE;
    m_collisionQualityTable[1][4] = TOI;
    m_collisionQualityTable[1][5] = TOI;
    m_collisionQualityTable[1][6] = TOI;
    m_collisionQualityTable[1][8] = CHARACTER;

    m_collisionQualityTable[9][0] = TOI;
    m_collisionQualityTable[9][1] = TOI;
    m_collisionQualityTable[9][9] = TOI;
    m_collisionQualityTable[9][2] = DISCRETE;
    m_collisionQualityTable[9][3] = DISCRETE;
    m_collisionQualityTable[9][4] = TOI;
    m_collisionQualityTable[9][5] = TOI;
    m_collisionQualityTable[9][6] = TOI;
    m_collisionQualityTable[9][8] = CHARACTER;

    m_collisionQualityTable[2][0] = DISCRETE;
    m_collisionQualityTable[2][1] = DISCRETE;
    m_collisionQualityTable[2][9] = DISCRETE;
    m_collisionQualityTable[2][2] = DISCRETE;
    m_collisionQualityTable[2][3] = DISCRETE;
    m_collisionQualityTable[2][4] = DISCRETE;
    m_collisionQualityTable[2][5] = DISCRETE;
    m_collisionQualityTable[2][6] = TOI;
    m_collisionQualityTable[2][8] = DISCRETE;

    m_collisionQualityTable[3][0] = SIMPLIFIED_TOI;
    m_collisionQualityTable[3][1] = DISCRETE;
    m_collisionQualityTable[3][9] = DISCRETE;
    m_collisionQualityTable[3][2] = DISCRETE;
    m_collisionQualityTable[3][3] = DISCRETE;
    m_collisionQualityTable[3][4] = DISCRETE;
    m_collisionQualityTable[3][5] = DISCRETE;
    m_collisionQualityTable[3][6] = TOI;
    m_collisionQualityTable[3][8] = DISCRETE;

    m_collisionQualityTable[4][0] = TOI_HIGHER;
    m_collisionQualityTable[4][1] = TOI;
    m_collisionQualityTable[4][9] = TOI;
    m_collisionQualityTable[4][2] = DISCRETE;
    m_collisionQualityTable[4][3] = DISCRETE;
    m_collisionQualityTable[4][4] = DISCRETE;
    m_collisionQualityTable[4][5] = TOI;
    m_collisionQualityTable[4][6] = TOI;
    m_collisionQualityTable[4][8] = TOI;

    m_collisionQualityTable[5][0] = TOI_FORCED;
    m_collisionQualityTable[5][1] = TOI;
    m_collisionQualityTable[5][9] = TOI;
    m_collisionQualityTable[5][2] = DISCRETE;
    m_collisionQualityTable[5][3] = DISCRETE;
    m_collisionQualityTable[5][4] = TOI;
    m_collisionQualityTable[5][5] = TOI;
    m_collisionQualityTable[5][6] = TOI;
    m_collisionQualityTable[5][8] = CHARACTER;

    m_collisionQualityTable[6][0] = TOI_HIGHER;
    m_collisionQualityTable[6][1] = TOI;
    m_collisionQualityTable[6][9] = TOI;
    m_collisionQualityTable[6][2] = TOI;
    m_collisionQualityTable[6][3] = TOI;
    m_collisionQualityTable[6][4] = TOI;
    m_collisionQualityTable[6][5] = TOI;
    m_collisionQualityTable[6][6] = TOI;
    m_collisionQualityTable[6][8] = TOI;

    m_collisionQualityTable[8][0] = CHARACTER;
    m_collisionQualityTable[8][1] = CHARACTER;
    m_collisionQualityTable[8][9] = CHARACTER;
    m_collisionQualityTable[8][2] = DISCRETE;
    m_collisionQualityTable[8][3] = DISCRETE;
    m_collisionQualityTable[8][4] = TOI;
    m_collisionQualityTable[8][5] = CHARACTER;
    m_collisionQualityTable[8][6] = TOI;
    m_collisionQualityTable[8][8] = CHARACTER;
}
