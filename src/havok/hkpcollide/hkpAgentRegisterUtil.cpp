/* ---------- headers */

#include "havok\hkpcollide\hkpAgentRegisterUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpBoxBoxAgent3.h"
#include "havok/hkpcollide/hkpBvTreeAgent3.h"
#include "havok/hkpcollide/hkpCapsuleTriangleAgent3.h"
#include "havok/hkpcollide/hkpConvexListAgent3.h"
#include "havok/hkpcollide/hkpPredGskAgent3.h"
#include "havok/hkpcollide/hkpPredGskCylinderAgent3.h"
#include "havok/hkpcollide/hkpBoxBoxAgent.h"
#include "havok/hkpcollide/hkpBvAgent.h"
#include "havok/hkpcollide/hkpBvTreeAgent.h"
#include "havok/hkpcollide/hkpBvTreeStreamAgent.h"
#include "havok/hkpcollide/hkpCapsuleCapsuleAgent.h"
#include "havok/hkpcollide/hkpCapsuleTriangleAgent.h"
#include "havok/hkpcollide/hkpCollectionAgent3.h"
#include "havok/hkpcollide/hkpCollectionCollectionAgent3.h"
#include "havok/hkpcollide/hkpConvexListAgent.h"
#include "havok/hkpcollide/hkpHeightFieldAgent.h"
#include "havok/hkpcollide/hkpListAgent.h"
#include "havok/hkpcollide/hkpMoppAgent.h"
#include "havok/hkpcollide/hkpMoppBvTreeStreamAgent.h"
#include "havok/hkpcollide/hkpMultiRayConvexAgent.h"
#include "havok/hkpcollide/hkpMultiSphereAgent.h"
#include "havok/hkpcollide/hkpMultiSphereTriangleAgent.h"
#include "havok/hkpcollide/hkpPhantomAgent.h"
#include "havok/hkpcollide/hkpPredGskfAgent.h"
#include "havok/hkpcollide/hkpShapeCollectionAgent.h"
#include "havok/hkpcollide/hkpSphereBoxAgent.h"
#include "havok/hkpcollide/hkpSphereCapsuleAgent.h"
#include "havok/hkpcollide/hkpSphereSphereAgent.h"
#include "havok/hkpcollide/hkpSphereTriangleAgent.h"
#include "havok/hkpcollide/hkpTransformAgent.h"

void hkpAgentRegisterUtil::_registerBvTreeAgents(hkpCollisionDispatcher * dispatcher)
{
    dispatcher->setEnableChecks(false);
    hkpBvTreeAgent::registerAgent(dispatcher);
    hkpMoppAgent::registerAgent(dispatcher);
    hkpBvTreeStreamAgent::registerAgent(dispatcher);
    hkpMoppBvTreeStreamAgent::registerAgent(dispatcher);
    hkBvTreeAgent3::registerAgent3(dispatcher);
    dispatcher->setEnableChecks(true);
}

void hkpAgentRegisterUtil::_registerListAgents(hkpCollisionDispatcher * dispatcher)
{
    hkpListAgent::registerAgent(dispatcher);
    dispatcher->setEnableChecks(false);
    hkpCollectionAgent3::registerAgent3(dispatcher);
    hkpCollectionCollectionAgent3::registerAgent3(dispatcher);
    dispatcher->setEnableChecks(true);
    hkpConvexListAgent::registerAgent(dispatcher);
    hkConvexListAgent3::registerAgent3(dispatcher);
    hkpHeightFieldAgent::registerAgent(dispatcher);
}

void hkpAgentRegisterUtil::_registerTerminalAgents(hkpCollisionDispatcher * dispatcher)
{
    hkpPredGskfAgent::registerAgent(dispatcher);
    hkPredGskAgent3::registerAgent3(dispatcher, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
    hkPredGskCylinderAgent3::registerAgent3(dispatcher);
    hkpBoxBoxAgent::registerAgent(dispatcher);
    hkBoxBoxAgent3::registerAgent3(dispatcher);
    hkpSphereSphereAgent::registerAgent(dispatcher);
    hkpSphereCapsuleAgent::registerAgent(dispatcher);
    hkpSphereTriangleAgent::registerAgent2(dispatcher);
    hkpSphereBoxAgent::registerAgent(dispatcher);
    hkpCapsuleCapsuleAgent::registerAgent(dispatcher);
    hkpCapsuleTriangleAgent::registerAgent(dispatcher);
    hkCapsuleTriangleAgent3::registerAgent3(dispatcher);
    hkpMultiSphereTriangleAgent::registerAgent(dispatcher);
    hkpMultiRayConvexAgent::registerAgent(dispatcher);
    hkpBvTreeStreamAgent::registerMultiRayAgent(dispatcher);
}

void hkpAgentRegisterUtil::registerAllAgents(hkpCollisionDispatcher * dispatcher)
{
    hkRegisterAlternateShapeTypes(dispatcher);
    hkpBvAgent::registerAgent(dispatcher);
    hkpMultiSphereAgent::registerAgent(dispatcher);
    _registerBvTreeAgents(dispatcher);
    dispatcher->setEnableChecks(false);
    hkpShapeCollectionAgent::registerAgent(dispatcher);
    dispatcher->setEnableChecks(true);
    _registerListAgents(dispatcher);
    hkpTransformAgent::registerAgent(dispatcher);
    hkpPhantomAgent::registerAgent(dispatcher);
    _registerTerminalAgents(dispatcher);
}

/* ---------- reverse engineering */

// public: static void hkpAgentRegisterUtil::_registerBvTreeAgents(class hkpCollisionDispatcher *);
// public: static void hkpAgentRegisterUtil::_registerListAgents(class hkpCollisionDispatcher *);
// public: static void hkpAgentRegisterUtil::_registerTerminalAgents(class hkpCollisionDispatcher *);
// public: static void hkpAgentRegisterUtil::registerAllAgents(class hkpCollisionDispatcher *);

//public: static void hkpAgentRegisterUtil::_registerBvTreeAgents(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?_registerBvTreeAgents@hkpAgentRegisterUtil@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: static void hkpAgentRegisterUtil::_registerListAgents(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?_registerListAgents@hkpAgentRegisterUtil@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: static void hkpAgentRegisterUtil::_registerTerminalAgents(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?_registerTerminalAgents@hkpAgentRegisterUtil@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

//public: static void hkpAgentRegisterUtil::registerAllAgents(class hkpCollisionDispatcher *)
//{
//    mangled_ppc("?registerAllAgents@hkpAgentRegisterUtil@@SAXPAVhkpCollisionDispatcher@@@Z");
//};

