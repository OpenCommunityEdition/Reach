#pragma once
#ifndef __HKPCOLLISIONDISPATCHER_H__
#define __HKPCOLLISIONDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpCollisionDispatcher;
namespace hkpCollectionCollectionAgent3 { void registerAgent3(hkpCollisionDispatcher *); }

#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkError.h"

enum hkpCollidableQualityType;
class hkpCollisionAgent;
class hkpCdBody;
class hkpContactMgr;
class hkpContactMgrFactory;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
class hkpCdPointCollector;
class hkpCdBodyPairCollector;
class hkpCollisionFilter;
class hkpConvexListFilter;
class hkVector4;
class hkpConstraintOwner;
struct hkpAgentEntry;
struct hkpAgent3Input;
struct hkpAgent3ProcessInput;
struct hkpProcessCollisionOutput;

namespace hkAgent3
{
    enum Symmetric
    {
        IS_SYMMETRIC,
        IS_NOT_SYMMETRIC,
        IS_NOT_SYMMETRIC_AND_FLIPPED
    };

    enum { MAX_SIZE = 128 };

    enum StreamCommand
    {
        STREAM_NULL = 0,
        STREAM_END = 1,
        STREAM_CALL = 2,
        STREAM_CALL_FLIPPED = 3,
        STREAM_CALL_WITH_TIM = 4,
        STREAM_CALL_WITH_TIM_FLIPPED = 5,
        STREAM_CALL_AGENT = 6,
        STREAM_TRANSFORM_FLAG = 8
    };
}

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"
#include <float.h>

__declspec(align(16))
struct hkpCollisionQualityInfo
{
    float m_keepContact;
    float m_create4dContact;
    float m_createContact;
    float m_manifoldTimDistance;
    hkPadSpu<int> m_useContinuousPhysics;
    hkBool m_useSimpleToiHandling;
    float m_minSeparation;
    float m_minExtraSeparation;
    float m_minSafeDeltaTime;
    float m_minAbsoluteSafeDeltaTime;
    float m_toiSeparation;
    float m_toiExtraSeparation;
    float m_toiAccuracy;
    float m_maxConstraintViolation;
    float m_minToiDeltaTime;
    unsigned short m_constraintPriority;
    hkBool m_enableToiWeld;
};

#include "havok/hkbase/hkArrayUtil.h"

class hkpCollisionDispatcher : public hkReferencedObject
{
    friend void hkpCollectionCollectionAgent3::registerAgent3(hkpCollisionDispatcher *);
public:
    friend class hkpWorld;
    typedef void (*GetClosestPointsFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
    GetClosestPointsFunc getGetClosestPointsFunc(hkpShapeType typeA, hkpShapeType typeB) const;
    struct AgentFuncs
    {
        AgentFuncs();

        hkpCollisionAgent * (*m_createFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
        void (*m_getPenetrationsFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
        void (*m_getClosestPointFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
        void (*m_linearCastFunc)(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
        hkBool m_isFlipped;
        hkBool m_isPredictive;
    };

    void registerCollisionAgent(AgentFuncs & funcs, hkpShapeType typeA, hkpShapeType typeB);
    void registerCollisionAgent2(AgentFuncs & funcs, hkpShapeType typeA, hkpShapeType typeB);

    typedef void (*LinearCastFunc)(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &,
        hkpCdPointCollector &, hkpCdPointCollector *);

    typedef void (*GetPenetrationsFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
    GetPenetrationsFunc getGetPenetrationsFunc(hkpShapeType typeA, hkpShapeType typeB) const;

    LinearCastFunc getLinearCastFunc(hkpShapeType a, hkpShapeType b) const;

    typedef void (*Agent3CalcStatisticsFunc)(hkpAgentEntry *, void *, hkpCollisionInput const &, hkStatisticsCollector *);

    struct __declspec(align(16)) Agent3Funcs
    {
        Agent3Funcs();
        void * (*m_createFunc)(hkpAgent3Input const &, hkpAgentEntry *, void *);
        void (*m_destroyFunc)(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *);
        void * (*m_cleanupFunc)(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &);
        void (*m_removePointFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_commitPotentialFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_createZombieFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_updateFilterFunc)(hkpAgentEntry *, void *, hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *, hkpConstraintOwner &);
        Agent3CalcStatisticsFunc m_calcStatisticsFunc;
        void (*m_invalidateTimFunc)(hkpAgentEntry *, void *, hkpCollisionInput const &);
        void (*m_warpTimeFunc)(hkpAgentEntry *, void *, float, float, hkpCollisionInput const &);
        void (*m_sepNormalFunc)(hkpAgent3Input const &, hkpAgentEntry *, void *, hkVector4 &);
        void * (*m_processFunc)(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
        hkBool m_isPredictive;
        hkBool m_ignoreSymmetricVersion;
        hkBool m_reusePreviousEntry;
    };

    struct Agent3FuncsIntern : Agent3Funcs
    {
        __declspec(align(16)) hkAgent3::Symmetric m_symmetric;
    };

    hkBool getIsFlipped(hkpShapeType typeA, hkpShapeType typeB) const;
    typedef void (*UpdateFilterFunc)(hkpAgentEntry *, void *, hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *, hkpConstraintOwner &);
    typedef void (*InvalidateTimFunc)(hkpAgentEntry *, void *, hkpCollisionInput const &);
    typedef void (*WarpTimeFunc)(hkpAgentEntry *, void *, float, float, hkpCollisionInput const &);
    typedef void (*PointFunc)(hkpAgentEntry *, void *, unsigned short);
    PointFunc getAgent3RemovePointFunc(int type);
    PointFunc getAgent3CommitPotentialFunc(int type);
    PointFunc getAgent3CreateZombieFunc(int type);
    UpdateFilterFunc getAgent3UpdateFilterFunc(int type) const;
    InvalidateTimFunc getAgent3InvalidateTimFunc(int type);
    WarpTimeFunc getAgent3WarpTimeFunc(int type);
    int getAgent3Type(hkpShapeType typeA, hkpShapeType typeB, int predictive) const;
    hkAgent3::Symmetric getAgent3Symmetric(int type);
    void * (*getAgent3CreateFunc(int type))(hkpAgent3Input const &, hkpAgentEntry *, void *);
    void (*getAgent3DestroyFunc(int type))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *);
    void * (*getAgent3ProcessFunc(int type))(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
    void (*getAgent3SepNormalFunc(int type))(hkpAgent3Input const &, hkpAgentEntry *, void *, hkVector4 &);
    void * (*getAgent3CleanupFunc(int type))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &);
    Agent3CalcStatisticsFunc getAgent3CalcStatisticsFunc(int type) const
    {
        return m_agent3Funcs[type].m_calcStatisticsFunc;
    }
    int registerAgent3(Agent3Funcs & funcs, hkpShapeType typeA, hkpShapeType typeB);
    enum CollisionQualityLevel
    {
        COLLISION_QUALITY_INVALID = 0,
        COLLISION_QUALITY_PSI = 1,
        COLLISION_QUALITY_SIMPLIFIED_TOI = 2,
        COLLISION_QUALITY_TOI = 3,
        COLLISION_QUALITY_TOI_HIGHER = 4,
        COLLISION_QUALITY_TOI_FORCED = 5,
        COLLISION_QUALITY_CHARACTER = 6
    };
    signed char getCollisionQualityIndex(hkpCollidableQualityType qualityA, hkpCollidableQualityType qualityB);
    struct hkpCollisionQualityInfo * getCollisionQualityInfo(signed char index);
    hkpCollisionAgent * getNewCollisionAgent(hkpCdBody const & a, hkpCdBody const & b,
        hkpCollisionInput const & input, hkpContactMgr * manager) const;

    typedef hkpCollisionAgent * (*CreateAgentFunc)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    enum IsAgentPredictive
    {
        IS_NOT_PREDICTIVE = 0,
        IS_PREDICTIVE = 1
    };
    CreateAgentFunc getCollisionAgentCreationFunction(hkpShapeType typeA, hkpShapeType typeB, IsAgentPredictive predictive) const;
    enum { HK_FIRST_SHAPE_TYPE = 1, HK_MAX_SHAPE_TYPE = 32, HK_MAX_AGENT2_TYPES = 64, HK_MAX_AGENT3_TYPES = 16,
        HK_MAX_RESPONSE_TYPE = 8, HK_AGENT_TYPE_BRIDGE = 1 };

    struct InitCollisionQualityInfo
    {
        InitCollisionQualityInfo() {}
        float m_gravityLength;
        float m_collisionTolerance;
        float m_minDeltaTime;
        float m_maxLinearVelocity;
        float m_numToisTillAllowedPenetrationSimplifiedToi;
        float m_numToisTillAllowedPenetrationToi;
        float m_numToisTillAllowedPenetrationToiHigher;
        float m_numToisTillAllowedPenetrationToiForced;
        unsigned short m_defaultConstraintPriority;
        unsigned short m_toiConstraintPriority;
        unsigned short m_toiHigherConstraintPriority;
        unsigned short m_toiForcedConstraintPriority;
        hkBool m_enableContinuousPhysics;
        hkBool m_enableNegativeManifoldTimDistance;
        hkBool m_enableNegativeCreateContact;
        hkBool m_enableToiWeld;
    };

    struct ShapeInheritance
    {
        hkpShapeType m_primaryType;
        hkpShapeType m_alternateType;
    };

    struct DebugEntry
    {
        signed char m_typeA;
        signed char m_typeB;
        signed char m_priority;
    };
    typedef DebugEntry DebugTable[HK_MAX_SHAPE_TYPE][HK_MAX_SHAPE_TYPE];

    hkpCollisionDispatcher(CreateAgentFunc createNullAgent, hkpContactMgrFactory * factory);
    virtual ~hkpCollisionDispatcher();
    static void * operator new(unsigned int nbytes)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkpCollisionDispatcher * obj = static_cast<hkpCollisionDispatcher *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return obj;
    }
    static void operator delete(void * object);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    void initCollisionQualityInfo(InitCollisionQualityInfo & info);
    void disableDebugging();
    void debugPrintTable();
    hkpContactMgrFactory * getContactMgrFactory(int responseA, int responseB) const
    {
        do
        {
            if (!(unsigned(responseA) < HK_MAX_RESPONSE_TYPE))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "unsigned(responseA) < HK_MAX_RESPONSE_TYPE" << "\n";
                ostr << "Response Type A is outside [ 0 .. " << HK_MAX_RESPONSE_TYPE - 1 << "]";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x34f4a8bd, buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl", 13))
                {
                    __debugbreak();
                }
            }
        } while (0);
        do
        {
            if (!(unsigned(responseB) < HK_MAX_RESPONSE_TYPE))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "unsigned(responseB) < HK_MAX_RESPONSE_TYPE" << "\n";
                ostr << "Response Type B is outside [ 0 .. " << HK_MAX_RESPONSE_TYPE - 1 << "]";
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x28956f94, buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl", 14))
                {
                    __debugbreak();
                }
            }
        } while (0);
        return m_contactMgrFactories[responseA][responseB];
    }
    void registerContactMgrFactory(hkpContactMgrFactory * factory, int responseA, int responseB);
    void registerContactMgrFactoryWithAll(hkpContactMgrFactory * factory, int responseA);

    void setEnableChecks(hkBool enable);

    void registerAlternateShapeType(hkpShapeType type, hkpShapeType alternate);
    int hasAlternateType(hkpShapeType type, hkpShapeType alternateType);

protected:
    void resetCreationFunctions();
    void updateHasAlternateType(hkpShapeType type, hkpShapeType alternate, int depth);
    void internalRegisterCollisionAgent(unsigned char table[][HK_MAX_SHAPE_TYPE], int agentType,
        hkpShapeType typeA, hkpShapeType typeB, hkpShapeType origA, hkpShapeType origB, DebugTable * debug, int depth = 0);

private:
    hkpCollisionAgent * (*m_createNullAgent)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    hkpContactMgrFactory * m_contactMgrFactories[8][8];
    __declspec(align(16)) unsigned int m_hasAlternateType[32];
    int m_numAgent2Types;
    __declspec(align(16)) unsigned char m_agent2Types[32][32];
    unsigned char m_agent2TypesPredictive[32][32];
    AgentFuncs m_agentFuncs[64];
    int m_numAgent3Types;
    __declspec(align(16)) unsigned char m_agent3Types[32][32];
    unsigned char m_agent3TypesPredictive[32][32];
    Agent3FuncsIntern m_agent3Funcs[16];
    signed char m_collisionQualityTable[10][10];
    __declspec(align(16)) hkpCollisionQualityInfo m_collisionQualityInfo[8];
    hkBool m_collisionAgentsRegistered;
    hkBool m_agent3Registered;
    hkBool m_agent2Registered;
    hkBool m_enableChecks;
    hkArray<ShapeInheritance> m_shapeInheritance;
    DebugTable * m_debugAgent2;
    DebugTable * m_debugAgent2Predictive;
    DebugTable * m_debugAgent3;
    DebugTable * m_debugAgent3Predictive;
    float m_maxLinearVelocity;
    float m_minDeltaTime;
};

template<>
struct hkIsPodType<hkpCollisionDispatcher::ShapeInheritance> : public hkTraitBool<false>
{
};

#include "havok/hkpcollide/hkpConvexListFilterClass.h"

struct hkpCollisionInput
{

    struct Aabb32Info
    {
        hkVector4 m_bitOffsetLow;
        hkVector4 m_bitOffsetHigh;
        hkVector4 m_bitScale;
    };

    hkpCollisionInput & operator=(hkpCollisionInput const & target);
    float getTolerance() const;
    hkPadSpu<hkpCollisionDispatcher *> m_dispatcher;

    hkPadSpu<hkBool> m_weldClosestPoints;
    hkPadSpu<float> m_tolerance;
    hkPadSpu<hkpCollisionFilter const *> m_filter;
    hkPadSpu<hkpConvexListFilter const *> m_convexListFilter;
    hkPadSpu<int> m_createPredictiveAgents;
    Aabb32Info m_aabb32Info;
};

__declspec(align(16)) struct hkpCollisionAgentConfig
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpCollisionAgentConfig) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpCollisionAgentConfig)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/hkpCollisionAgentConfig.h", 19))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpCollisionAgentConfig));
        }
    }
    hkpCollisionAgentConfig() : m_iterativeLinearCastEarlyOutDistance(0.01f), m_iterativeLinearCastMaxIterations(20) {}

    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
};

struct hkpLinearCastCollisionInput : public hkpCollisionInput
{
    hkpLinearCastCollisionInput() : m_maxExtraPenetration(FLT_EPSILON) {}
    void set(struct hkpProcessCollisionInput const & input);
    void setPathAndTolerance(hkVector4 const & path, float tolerance);

    hkVector4 m_path;
    float m_maxExtraPenetration;
    float m_cachedPathLength;
    hkpCollisionAgentConfig * m_config;
};

#include "havok/hkbase/hkStepInfo.h"

struct hkpCollisionQualityInfo;

struct hkpProcessCollisionInput : public hkpCollisionInput
{
    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkpProcessCollisionInput) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkpProcessCollisionInput)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/hkpProcessCollisionInput.h", 27))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpProcessCollisionInput));
        }
    }
    hkpProcessCollisionInput() : m_spareAgentSector(HK_NULL) {}
    hkpProcessCollisionInput(hkpProcessCollisionInput const & other);
    hkpProcessCollisionInput & operator=(hkpProcessCollisionInput const & other);
    ~hkpProcessCollisionInput();

    hkStepInfo m_stepInfo;
    hkPadSpu<hkpCollisionQualityInfo *> m_collisionQualityInfo;
    mutable struct hkpAgent1nSector * m_spareAgentSector;
    struct hkpWorldDynamicsStepInfo * m_dynamicsStepInfo;
    // Names for the two flags are unconfirmed.
    hkBool m_processingFlagA;
    hkBool m_processingFlagB;
    hkpCollisionAgentConfig * m_config;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONDISPATCHER_H__

#ifdef HK_HKPBVTREEAGENT_INTERNAL
#include "havok/hkpcollide/hkpShape.h"
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl"

inline hkpCollisionDispatcher::AgentFuncs::AgentFuncs()
    : m_isFlipped(false), m_isPredictive(false)
{
}

inline hkpCollisionDispatcher::CreateAgentFunc hkpCollisionDispatcher::getCollisionAgentCreationFunction(
    hkpShapeType typeA, hkpShapeType typeB, IsAgentPredictive predictive) const
{
#line 21
    HK_ASSERT2(0x632d17d0, unsigned(typeA) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
#line 22
    HK_ASSERT2(0x40304d2d, unsigned(typeB) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
    int agentType = (predictive ? m_agent2TypesPredictive : m_agent2Types)[typeA][typeB];
    return m_agentFuncs[agentType].m_createFunc;
}

inline hkpCollisionDispatcher::GetPenetrationsFunc hkpCollisionDispatcher::getGetPenetrationsFunc(
    hkpShapeType typeA, hkpShapeType typeB) const
{
#line 30
    HK_ASSERT2(0x3bb42402, unsigned(typeA) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
#line 31
    HK_ASSERT2(0x5f31c19f, unsigned(typeB) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
    int agentType = m_agent2Types[typeA][typeB];
    return m_agentFuncs[agentType].m_getPenetrationsFunc;
}

inline hkpCollisionDispatcher::LinearCastFunc hkpCollisionDispatcher::getLinearCastFunc(
    hkpShapeType typeA, hkpShapeType typeB) const
{
#line 46
    HK_ASSERT2(0x76474747, unsigned(typeA) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
#line 47
    HK_ASSERT2(0x1921f43f, unsigned(typeB) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
    int agentType = m_agent2Types[typeA][typeB];
    return m_agentFuncs[agentType].m_linearCastFunc;
}

inline hkpCollisionAgent * hkpCollisionDispatcher::getNewCollisionAgent(
    hkpCdBody const & collA, hkpCdBody const & collB, hkpCollisionInput const & environment, hkpContactMgr * mgr) const
{
    const hkpShapeType typeA = collA.getShape()->getType();
    const hkpShapeType typeB = collB.getShape()->getType();
#line 168
    HK_ASSERT2(0x7f1a216c, unsigned(typeA) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
#line 169
    HK_ASSERT2(0x6ecac429, unsigned(typeB) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE - 1 << "]");
    IsAgentPredictive predictive = static_cast<IsAgentPredictive>((int)environment.m_createPredictiveAgents.val());
    CreateAgentFunc f = getCollisionAgentCreationFunction(typeA, typeB, predictive);
    return f(collA, collB, environment, mgr);
}

#pragma pop_macro("__FILE_HAVOK__")
#endif

