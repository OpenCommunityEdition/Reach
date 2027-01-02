#pragma once
#ifndef __HKPSIMULATION_H__
#define __HKPSIMULATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpWorld;
class hkpEntity;
class hkStepInfo;
struct hkpAgentNnEntry;
enum hkpStepResult;

class hkpSimulation : public hkReferencedObject
{
    friend class hkpWorld;
public:
    enum FindContacts
    {
        FIND_CONTACTS_DEFAULT = 0,
        FIND_CONTACTS_EXTRA = 1
    };

    enum ResetCollisionInformation
    {
        RESET_TOI = 1,
        RESET_TIM = 2,
        RESET_AABB = 4,
        RESET_ALL = RESET_TOI | RESET_TIM | RESET_AABB
    };

    enum LastProcessingStep
    {
        INTEGRATE = 0,
        COLLIDE = 1
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpSimulation(hkpWorld * world);
    explicit hkpSimulation(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual ~hkpSimulation();

    virtual hkpStepResult stepDeltaTime(float deltaTime);
    virtual hkpStepResult integrate(float deltaTime);
    virtual hkpStepResult collide();
    virtual hkpStepResult advanceTime();
    static void collideEntitiesBroadPhaseDiscrete(hkpEntity ** entities, int numEntities, hkpWorld * world);
    virtual void collideEntitiesDiscrete(hkpEntity ** entities, int count, hkpWorld * world, hkStepInfo const & stepInfo, FindContacts findContacts);
    virtual void resetCollisionInformationForEntities(hkpEntity ** entities, int count, hkpWorld * world, ResetCollisionInformation reset);

    // The base simulation keeps no additional per-agent collision information.
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity **, int, hkpWorld *) {}
    virtual void removeCollisionInformationForAgent(hkpAgentNnEntry *) {}
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry *) {}

protected:
    friend class hkpWorldOperationQueue;
    virtual void reintegrateAndRecollideEntities(hkpEntity ** entities, int count, hkpWorld * world, int flags);
    virtual void collideInternal(hkStepInfo const & stepInfo);

public:
    virtual void warpTime(float) {}

    float getCurrentTime() { return m_currentTime; }
    float getCurrentPsiTime() { return m_currentPsiTime; }
    void setFrameTimeMarker(float frameDeltaTime);
    bool isSimulationAtMarker();
    bool isSimulationAtPsi() const;
    hkpWorld * getWorld() { return m_world; }

protected:
    void checkDeltaTimeIsOk(float deltaTime);
    void applyActions();

public:
    void setCurrentTime(float time) { m_currentTime = time; }
    void setCurrentPsiTime(float time) { m_currentPsiTime = time; }
    float getSimulateUntilTime() { return m_simulateUntilTime; }
    void setSimulateUntilTime(float time) { m_simulateUntilTime = time; }

    unsigned int m_determinismCheckFrameCounter;
    hkpWorld * m_world;
    hkEnum<LastProcessingStep, unsigned char> m_lastProcessingStep;
    float m_currentTime;
    float m_currentPsiTime;
    float m_physicsDeltaTime;
    float m_simulateUntilTime;
    float m_frameMarkerPsiSnap;
    unsigned int m_previousStepResult;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATION_H__

