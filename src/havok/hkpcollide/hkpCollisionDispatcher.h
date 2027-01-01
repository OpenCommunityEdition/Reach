#pragma once
#ifndef __HKPCOLLISIONDISPATCHER_H__
#define __HKPCOLLISIONDISPATCHER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkReferencedObject.h"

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

class hkpCollisionDispatcher : public hkReferencedObject
{
public:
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

    Agent3CalcStatisticsFunc getAgent3CalcStatisticsFunc(int type) const
    {
        return m_agent3Funcs[type].m_calcStatisticsFunc;
    }
    int registerAgent3(Agent3Funcs & funcs, hkpShapeType typeA, hkpShapeType typeB);
    signed char getCollisionQualityIndex(hkpCollidableQualityType qualityA, hkpCollidableQualityType qualityB);
    struct hkpCollisionQualityInfo * getCollisionQualityInfo(signed char index);
    hkpCollisionAgent * getNewCollisionAgent(hkpCdBody const & a, hkpCdBody const & b,
        hkpCollisionInput const & input, hkpContactMgr * manager) const;

    void setEnableChecks(hkBool enable);

    void registerAlternateShapeType(hkpShapeType type, hkpShapeType alternate);
    int hasAlternateType(hkpShapeType type, hkpShapeType alternateType);

private:
    hkpCollisionAgent * (*m_createNullAgent)(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);
    hkpContactMgrFactory * m_contactMgrFactories[8][8];
    __declspec(align(16)) unsigned int m_hasAlternateType[32];
    int m_numAgentTypes;
    __declspec(align(16)) unsigned char m_agent2Types[32][32];
    unsigned char m_agent2TypesPredictive[32][32];
    AgentFuncs m_agentFuncs[64];
    int m_numAgent3Types;
    __declspec(align(16)) unsigned char m_agent3Types[32][32];
    unsigned char m_agent3TypesPredictive[32][32];
    Agent3FuncsIntern m_agent3Funcs[16];
};

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"

struct hkpCollisionQualityInfo
{
    float m_keepContact;
    float m_create4dContact;
    float m_createContact;
    float m_manifoldTimDistance;
    hkPadSpu<int> m_useContinuousPhysics;
    float m_useSimpleToiHandling;
    float m_minSeparation;
    float m_minExtraSeparation;
    float m_minSafeDeltaTime;
    float m_minAbsoluteSafeDeltaTime;
    float m_toiSeparation;
    float m_toiExtraSeparation;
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
    hkpCollisionAgentConfig();

    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
};

struct hkpLinearCastCollisionInput : public hkpCollisionInput
{
    hkpLinearCastCollisionInput();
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
    hkpProcessCollisionInput();
    hkpProcessCollisionInput(hkpProcessCollisionInput const & other);
    hkpProcessCollisionInput & operator=(hkpProcessCollisionInput const & other);
    ~hkpProcessCollisionInput();

    hkStepInfo m_stepInfo;
    hkPadSpu<hkpCollisionQualityInfo *> m_collisionQualityInfo;
    mutable struct hkpAgent1nSector * m_spareAgentSector;
    // Names for the copied word and two flags are unconfirmed.
    unsigned int m_processingData;
    hkBool m_processingFlagA;
    hkBool m_processingFlagB;
    hkpCollisionAgentConfig * m_config;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONDISPATCHER_H__

