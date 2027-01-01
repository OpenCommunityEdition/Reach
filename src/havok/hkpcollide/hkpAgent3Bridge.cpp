/* ---------- headers */

#include "havok\hkpcollide\hkpAgent3Bridge.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkbase/hkError.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Dispatch\\Agent3Bridge\\hkpAgent3Bridge.cpp"

int hkAgent3Bridge::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    int type;
    {
        hkpCollisionDispatcher::Agent3Funcs funcs;
        funcs.m_commitPotentialFunc = commitPotential;
        funcs.m_createZombieFunc = createZombie;
        funcs.m_removePointFunc = removePoint;
        funcs.m_createFunc = create;
        funcs.m_processFunc = process;
        funcs.m_sepNormalFunc = HK_NULL;
        funcs.m_cleanupFunc = HK_NULL;
        funcs.m_destroyFunc = destroy;
        funcs.m_updateFilterFunc = updateFilter;
        funcs.m_calcStatisticsFunc = calcStatistics;
        funcs.m_invalidateTimFunc = invalidateTim;
        funcs.m_warpTimeFunc = warpTime;
        funcs.m_isPredictive = true;
        type = dispatcher->registerAgent3(funcs, HK_SHAPE_ALL, HK_SHAPE_ALL);
    }
    return type;
}

void * hkAgent3Bridge::create(hkpAgent3Input const & input, hkpAgentEntry * entry, void * data)
{
    unsigned char transform = entry->m_streamCommand & hkAgent3::STREAM_TRANSFORM_FLAG;
    entry->m_streamCommand = hkAgent3::STREAM_CALL_AGENT | transform;
    getChildAgent(data) = input.m_input->m_dispatcher->getNewCollisionAgent(
        *input.m_bodyA, *input.m_bodyB, *input.m_input, input.m_contactMgr);
    entry->m_numContactPoints = 0xff;
    return getAgentDataEnd(data);
}

void * hkAgent3Bridge::process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * data,
    hkVector4 *, hkpProcessCollisionOutput & output)
{
#line 48
    HK_WARN_ONCE(0xf0ff00b0, "hkAgent3Bridge::process should never be called");
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->processCollision(*input.m_bodyA, *input.m_bodyB, *input.m_input, output);
    return getAgentDataEnd(data);
}

void hkAgent3Bridge::destroy(hkpAgentEntry *, void * data, hkpContactMgr *, hkpConstraintOwner & owner, hkpCollisionDispatcher *)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->cleanup(owner);
}

void hkAgent3Bridge::updateFilter(hkpAgentEntry *, void * data, hkpCdBody const & a, hkpCdBody const & b,
    hkpCollisionInput const & input, hkpContactMgr *, hkpConstraintOwner & owner)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->updateShapeCollectionFilter(a, b, input, owner);
}

void hkAgent3Bridge::calcStatistics(hkpAgentEntry *, void * data, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    // The original diagnostic calls the collector's current object m_clientData.
    if (&input != collector->m_currentObject)
    {
        char buffer[512];
        hkErrStream stream(buffer, sizeof(buffer));
        stream << "&input == collector->m_clientData" << "\n";
        stream << "collector->m_clientData must be set to hkpCollisionInput";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0ff4565, buffer, __FILE_HAVOK__, 70))
        {
            __debugbreak();
        }
    }
    collector->addReferencedObject("ChildAgent2", agent, 0);
}

void hkAgent3Bridge::invalidateTim(hkpAgentEntry *, void * data, hkpCollisionInput const & input)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->invalidateTim(input);
}

void hkAgent3Bridge::warpTime(hkpAgentEntry *, void * data, float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->warpTime(oldTime, newTime, input);
}

void hkAgent3Bridge::removePoint(hkpAgentEntry *, void * data, unsigned short id)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->removePoint(id);
}

void hkAgent3Bridge::commitPotential(hkpAgentEntry *, void * data, unsigned short id)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->commitPotential(id);
}

void hkAgent3Bridge::createZombie(hkpAgentEntry *, void * data, unsigned short id)
{
    hkpCollisionAgent * agent = getChildAgent(data);
    agent->createZombie(id);
}

void * hkAgent3Bridge::getAgentDataEnd(void * data)
{
    return hkAddByteOffset(data, 16);
}

/* ---------- reverse engineering */

// int hkAgent3Bridge::registerAgent3(class hkpCollisionDispatcher *);
// void * hkAgent3Bridge::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *);
// void * hkAgent3Bridge::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &);
// void hkAgent3Bridge::destroy(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &, class hkpCollisionDispatcher *);
// void hkAgent3Bridge::updateFilter(struct hkpAgentEntry *, void *, class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *, class hkpConstraintOwner &);
// void hkAgent3Bridge::calcStatistics(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &, class hkStatisticsCollector *);
// void hkAgent3Bridge::invalidateTim(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &);
// void hkAgent3Bridge::warpTime(struct hkpAgentEntry *, void *, float, float, struct hkpCollisionInput const &);
// void hkAgent3Bridge::removePoint(struct hkpAgentEntry *, void *, unsigned short);
// void hkAgent3Bridge::commitPotential(struct hkpAgentEntry *, void *, unsigned short);
// void hkAgent3Bridge::createZombie(struct hkpAgentEntry *, void *, unsigned short);
// void * hkAgent3Bridge::getAgentDataEnd(void *);

//int hkAgent3Bridge::registerAgent3(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAgent3@hkAgent3Bridge@@YAHPAVhkpCollisionDispatcher@@@Z");
//};

//void * hkAgent3Bridge::create(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *)
//{
//    mangled_ppc("?create@hkAgent3Bridge@@YAPAXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAX@Z");
//};

//void * hkAgent3Bridge::process(struct hkpAgent3ProcessInput const &, struct hkpAgentEntry *, void *, class hkVector4*, struct hkpProcessCollisionOutput &)
//{
//    mangled_ppc("?process@hkAgent3Bridge@@YAPAXABUhkpAgent3ProcessInput@@PAUhkpAgentEntry@@PAXPAVhkVector4@@AAUhkpProcessCollisionOutput@@@Z");
//};

//void hkAgent3Bridge::destroy(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &, class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?destroy@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXPAVhkpContactMgr@@AAVhkpConstraintOwner@@PAVhkpCollisionDispatcher@@@Z");
//};

//void hkAgent3Bridge::updateFilter(struct hkpAgentEntry *, void *, class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?updateFilter@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXABVhkpCdBody@@2ABUhkpCollisionInput@@PAVhkpContactMgr@@AAVhkpConstraintOwner@@@Z");
//};

//void hkAgent3Bridge::calcStatistics(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &, class hkStatisticsCollector *)
//{
//    mangled_ppc("?calcStatistics@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXABUhkpCollisionInput@@PAVhkStatisticsCollector@@@Z");
//};

//void hkAgent3Bridge::invalidateTim(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?invalidateTim@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXABUhkpCollisionInput@@@Z");
//};

//void hkAgent3Bridge::warpTime(struct hkpAgentEntry *, void *, float, float, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?warpTime@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXMMABUhkpCollisionInput@@@Z");
//};

//void hkAgent3Bridge::removePoint(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?removePoint@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void hkAgent3Bridge::commitPotential(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?commitPotential@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void hkAgent3Bridge::createZombie(struct hkpAgentEntry *, void *, unsigned short)
//{
//    mangled_ppc("?createZombie@hkAgent3Bridge@@YAXPAUhkpAgentEntry@@PAXG@Z");
//};

//void * hkAgent3Bridge::getAgentDataEnd(void *)
//{
//    mangled_ppc("?getAgentDataEnd@hkAgent3Bridge@@YAPAXPAX@Z");
//};

