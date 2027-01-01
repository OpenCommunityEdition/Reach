#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkputilities\hkpWeldingViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpMoppBvTreeShapeClass.h"
#include "havok/hkpcollide/hkpMeshWeldingUtility.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpdynamics/hkpPhysicsSystem.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"

int hkpWeldingViewer::m_tag;

template<>
inline hkProcessFactory & hkSingleton<hkProcessFactory>::getInstance()
{
    return *s_instance;
}

void hkpWeldingViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpWeldingViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpWeldingViewer(contexts);
}

char const * hkpWeldingViewer::getName()
{
    return "WeldingViewer";
}

int hkpWeldingViewer::getProcessTag()
{
    return m_tag;
}

hkpWeldingViewer::hkpWeldingViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            hkpWorld * world = m_context->getWorld(i);
            world->markForWrite();
            world->addWorldPostSimulationListener(this);
            world->unmarkForWrite();
        }
    }
}

void hkpWeldingViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

hkpWeldingViewer::~hkpWeldingViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            hkpWorld * world = m_context->getWorld(i);
            world->markForWrite();
            world->removeWorldPostSimulationListener(this);
            world->unmarkForWrite();
        }
    }
}

void hkpWeldingViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeWorldPostSimulationListener(this);
    world->unmarkForWrite();
}

void hkpWeldingViewer::postSimulationCallback(hkpWorld * world)
{
    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TthkpActiveContactPointViewer::postSimulationCallback");
    world->lock();
    hkpPhysicsSystem * system = world->getWorldAsOneSystem();
    hkArray<hkpRigidBody *> const & bodies = system->getRigidBodies();
    for (int i = 0; i < bodies.getSize(); ++i)
    {
        hkpRigidBody const * rb = bodies[i];
        int objectId = reinterpret_cast<int>(rb->getCollidable());
        hkTransform const & transformWS = rb->getTransform();
        hkpShape const * collisionShape = rb->getCollidable()->getShape();
        if (collisionShape->getType() == HK_SHAPE_MOPP)
        {
            hkpMoppBvTreeShape const * mopp = static_cast<hkpMoppBvTreeShape const *>(collisionShape);
            hkpShapeCollection const * collection = mopp->getShapeCollection();
            for (hkpShapeKey key = collection->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = collection->getNextKey(key))
            {
                hkpShapeBuffer buffer;
                hkpShape const * child = collection->getChildShape(key, buffer);
                if (child->getType() == HK_SHAPE_TRIANGLE)
                {
                    hkpTriangleShape const * triangle = static_cast<hkpTriangleShape const *>(child);
                    if (triangle->getWeldingType() != hkpWeldingUtility::WELDING_TYPE_TWO_SIDED &&
                        triangle->getWeldingType() != hkpWeldingUtility::WELDING_TYPE_NONE)
                    {
                        unsigned short welding = triangle->getWeldingInfo();
                        hkVector4 vertices[3];
                        vertices[0]._setTransformedPos(transformWS, triangle->getVertex(0));
                        vertices[1]._setTransformedPos(transformWS, triangle->getVertex(1));
                        vertices[2]._setTransformedPos(transformWS, triangle->getVertex(2));
                        m_displayHandler->displayLine(vertices[0], vertices[1], 0xffff0000, objectId, m_tag);
                        m_displayHandler->displayLine(vertices[1], vertices[2], 0xffff0000, objectId, m_tag);
                        m_displayHandler->displayLine(vertices[2], vertices[0], 0xffff0000, objectId, m_tag);

                        {
                            hkVector4 triangleCenter;
                            triangleCenter.setAdd4(vertices[0], vertices[1]);
                            triangleCenter.add4(vertices[2]);
                            triangleCenter.mul4(1.0f / 3.0f);
                            hkVector4 normal;
                            hkpMeshWeldingUtility::calcAntiClockwiseTriangleNormal(vertices[0], vertices[1], vertices[2], normal);
                            for (int j = 0; j < 3; ++j)
                            {
                                int indexA = j;
                                int edgeEndIndex = (j + 1) % 3;
                                hkVector4 edge;
                                edge.setSub4(vertices[edgeEndIndex], vertices[indexA]);
                                edge.normalize3();
                                int code = hkpMeshWeldingUtility::calcSingleEdgeBitcode(welding, j);
                                hkVector4 centerPoint;
                                centerPoint.setInterpolate4(vertices[indexA], vertices[edgeEndIndex], 0.48f);
                                hkVector4 snapVector;
                                hkpWeldingUtility::calcSnapVectorOneSided(normal, edge, code, triangle->getWeldingType(), snapVector);
                                if (snapVector.dot3(normal) < -0.98f)
                                {
                                    continue;
                                }
                                hkVector4 snapEnd, point1;
                                snapEnd.setAdd4(centerPoint, snapVector);
                                point1.setAdd4(centerPoint, normal);
                                m_displayHandler->displayLine(centerPoint, snapEnd, 0xffffa500, objectId, m_tag);
                                m_displayHandler->displayLine(centerPoint, point1, 0xffffa500, objectId, m_tag);
                                m_displayHandler->displayLine(centerPoint, triangleCenter, 0xff008000, objectId, m_tag);

                                hkVector4 lastVector(snapVector);
                                int const steps = 10;
                                for (int k = 0; k < steps; ++k)
                                {
                                    hkVector4 arcDir;
                                    arcDir.setInterpolate4(snapVector, normal, float(k + 1) / steps);
                                    arcDir.normalize3();
                                    hkVector4 from, to;
                                    from.setAdd4(centerPoint, lastVector);
                                    to.setAdd4(centerPoint, arcDir);
                                    m_displayHandler->displayLine(from, to, 0xffffa500, objectId, m_tag);
                                    lastVector = arcDir;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    system->removeReference();
    world->unlock();
}

int hkpPhysicsContext::getNumWorlds()
{
    return m_worlds.getSize();
}

hkpWorld * hkpPhysicsContext::getWorld(int index)
{
    return m_worlds[index];
}

bool hkProcess::isOk()
{
    return m_outStream && m_outStream->isOk();
}

// The default viewer has no startup work, commands or per-frame updates.
void hkProcess::init()
{
}

void hkpWorldViewerBase::getConsumableCommands(unsigned char * & commands, int & count)
{
    commands = HK_NULL;
    count = 0;
}

void hkpWorldViewerBase::consumeCommand(unsigned char)
{
}

void hkpWorldViewerBase::step(float)
{
}

// The retail listener constructor and destructor only update the vtable.
hkpWorldPostSimulationListener::hkpWorldPostSimulationListener()
{
}

hkpWorldPostSimulationListener::~hkpWorldPostSimulationListener()
{
}

hkTimeFunctionHelper::~hkTimeFunctionHelper()
{
    HK_MONITOR_TIMER("Et");
}

void hkpWeldingUtility::calcSnapVectorOneSided(hkVector4 const & normal, hkVector4 const & edge, int code, WeldingType type, hkVector4 & result)
{
    calcSnapVector(normal, edge, code, static_cast<SectorType>(type), result);
}

void hkpWeldingUtility::calcSnapVector(hkVector4 const & normal, hkVector4 const & edge, int code, SectorType sector, hkVector4 & result)
{
    hkVector4 perpendicular;
    perpendicular.setCross(edge, normal);
    SinCosTableEntry const & coefficients = m_sinCosTable[code];
    hkVector4 alongNormal;
    alongNormal.setMul4(coefficients.m_values[sector], normal);
    hkVector4 alongEdge;
    alongEdge.setMul4(coefficients.m_values[sector + 1], perpendicular);
    result.setAdd4(alongNormal, alongEdge);
    result.normalize3();
}

unsigned short hkpTriangleShape::getWeldingInfo() const
{
    return m_weldingInfo;
}

hkpWeldingUtility::WeldingType hkpTriangleShape::getWeldingType() const
{
    return m_weldingType;
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpWeldingViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpWeldingViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpWeldingViewer::`vftable'{for `hkProcess'}; // "??_7hkpWeldingViewer@@6BhkProcess@@@"
// const hkpWeldingViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpWeldingViewer@@6BhkReferencedObject@@@"
// const hkpWeldingViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpWeldingViewer@@6BhkReferencedObject@@@"
// hkpWeldingViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWeldingViewer@@8"
// hkpWeldingViewer::`RTTI Base Class Array'; // "??_R2hkpWeldingViewer@@8"
// hkpWeldingViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWeldingViewer@@8"
// hkpWorldViewerBase::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWorldViewerBase@@8"
// hkpWorldViewerBase::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWorldViewerBase@@8"
// hkpWorldViewerBase::`RTTI Base Class Array'; // "??_R2hkpWorldViewerBase@@8"
// hkProcess::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@hkProcess@@8"
// hkProcess::`RTTI Class Hierarchy Descriptor'; // "??_R3hkProcess@@8"
// hkProcess::`RTTI Base Class Array'; // "??_R2hkProcess@@8"
// hkProcess::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkProcess@@8"
// hkpPhysicsContextWorldListener::`RTTI Base Class Descriptor at (32, -1, 0, 77)'; // "??_R1CA@?0A@EN@hkpPhysicsContextWorldListener@@8"
// hkpPhysicsContextWorldListener::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhysicsContextWorldListener@@8"
// hkpPhysicsContextWorldListener::`RTTI Base Class Array'; // "??_R2hkpPhysicsContextWorldListener@@8"
// hkpPhysicsContextWorldListener::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhysicsContextWorldListener@@8"
// hkpWorldPostSimulationListener::`RTTI Base Class Descriptor at (40, -1, 0, 64)'; // "??_R1CI@?0A@EA@hkpWorldPostSimulationListener@@8"
// hkpWorldPostSimulationListener::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWorldPostSimulationListener@@8"
// hkpWorldPostSimulationListener::`RTTI Base Class Array'; // "??_R2hkpWorldPostSimulationListener@@8"
// hkpWorldPostSimulationListener::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWorldPostSimulationListener@@8"
// const hkpWeldingViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpWeldingViewer@@6BhkProcess@@@"
// const hkpWeldingViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpWeldingViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpWeldingViewer::`RTTI Complete Object Locator'; // "??_R4hkpWeldingViewer@@6B@"
// const hkpWorldPostSimulationListener::`RTTI Complete Object Locator'; // "??_R4hkpWorldPostSimulationListener@@6B@"
// class hkpWeldingViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpWeldingViewer@@@8"
// class hkpWorldViewerBase::`RTTI Type Descriptor'; // "??_R0?AVhkpWorldViewerBase@@@8"
// class hkProcess::`RTTI Type Descriptor'; // "??_R0?AVhkProcess@@@8"
// class hkpPhysicsContextWorldListener::`RTTI Type Descriptor'; // "??_R0?AVhkpPhysicsContextWorldListener@@@8"
// class hkpWorldPostSimulationListener::`RTTI Type Descriptor'; // "??_R0?AVhkpWorldPostSimulationListener@@@8"
// protected: static int hkpWeldingViewer::m_tag; // "?m_tag@hkpWeldingViewer@@1HA"

// public: static void hkpWeldingViewer::registerViewer(void);
// public: static class hkProcess * hkpWeldingViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpWeldingViewer::hkpWeldingViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: virtual hkpWeldingViewer::~hkpWeldingViewer(void);
// protected: virtual void hkpWeldingViewer::worldAddedCallback(class hkpWorld *);
// protected: virtual void hkpWeldingViewer::worldRemovedCallback(class hkpWorld *);
// public: virtual void hkpWeldingViewer::postSimulationCallback(class hkpWorld *);
// public: static char const * hkpWeldingViewer::getName(void);
// public: static void * hkpWeldingViewer::operator new(unsigned int);
// public: int hkpPhysicsContext::getNumWorlds(void);
// public: class hkpWorld * hkpPhysicsContext::getWorld(int);
// public: virtual bool hkProcess::isOk(void);
// public: virtual void hkProcess::init(void);
// public: virtual void hkpWorldViewerBase::getConsumableCommands(unsigned char *&, int &);
// public: virtual void hkpWorldViewerBase::consumeCommand(unsigned char);
// public: virtual void hkpWorldViewerBase::step(float);
// public: virtual int hkpWeldingViewer::getProcessTag(void);
// merged_83F3D828;
// public: static void hkpWeldingViewer::operator delete(void *);
// public: hkpWorldPostSimulationListener::hkpWorldPostSimulationListener(void);
// merged_83F3D8E8;
// public: virtual hkpWorldPostSimulationListener::~hkpWorldPostSimulationListener(void);
// public: hkTimeFunctionHelper::~hkTimeFunctionHelper(void);
// public: static void hkpWeldingUtility::calcSnapVectorOneSided(class hkVector4const &, class hkVector4const &, int, enum hkpWeldingUtility::WeldingType, class hkVector4&);
// public: static void hkpWeldingUtility::calcSnapVector(class hkVector4const &, class hkVector4const &, int, enum hkpWeldingUtility::SectorType, class hkVector4&);
// public: unsigned short hkpTriangleShape::getWeldingInfo(void) const;
// public: enum hkpWeldingUtility::WeldingType hkpTriangleShape::getWeldingType(void) const;
// public: enum hkpWeldingUtility::WeldingType hkEnum<enum hkpWeldingUtility::WeldingType, unsigned char>::operator enum hkpWeldingUtility::WeldingType(void) const;
// public: static class hkProcessFactory & hkSingleton<class hkProcessFactory>::getInstance(void);
// [thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpWeldingViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpWeldingViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpWeldingViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpWeldingViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpWeldingViewer::hkpWeldingViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpWeldingViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: virtual hkpWeldingViewer::~hkpWeldingViewer(void)
//{
//    mangled_ppc("??1hkpWeldingViewer@@MAA@XZ");
//};

//protected: virtual void hkpWeldingViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpWeldingViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpWeldingViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpWeldingViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: virtual void hkpWeldingViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpWeldingViewer@@UAAXPAVhkpWorld@@@Z");
//};

//public: static char const * hkpWeldingViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpWeldingViewer@@SAPBDXZ");
//};

//public: static void * hkpWeldingViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpWeldingViewer@@SAPAXI@Z");
//};

//public: int hkpPhysicsContext::getNumWorlds(void)
//{
//    mangled_ppc("?getNumWorlds@hkpPhysicsContext@@QAAHXZ");
//};

//public: class hkpWorld * hkpPhysicsContext::getWorld(int)
//{
//    mangled_ppc("?getWorld@hkpPhysicsContext@@QAAPAVhkpWorld@@H@Z");
//};

//public: virtual bool hkProcess::isOk(void)
//{
//    mangled_ppc("?isOk@hkProcess@@UAA_NXZ");
//};

//public: virtual void hkProcess::init(void)
//{
//    mangled_ppc("?init@hkProcess@@UAAXXZ");
//};

//public: virtual void hkpWorldViewerBase::getConsumableCommands(unsigned char *&, int &)
//{
//    mangled_ppc("?getConsumableCommands@hkpWorldViewerBase@@UAAXAAPAEAAH@Z");
//};

//public: virtual void hkpWorldViewerBase::consumeCommand(unsigned char)
//{
//    mangled_ppc("?consumeCommand@hkpWorldViewerBase@@UAAXE@Z");
//};

//public: virtual void hkpWorldViewerBase::step(float)
//{
//    mangled_ppc("?step@hkpWorldViewerBase@@UAAXM@Z");
//};

//public: virtual int hkpWeldingViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpWeldingViewer@@UAAHXZ");
//};

//merged_83F3D828
//{
//    mangled_ppc("merged_83F3D828");
//};

//public: static void hkpWeldingViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpWeldingViewer@@SAXPAX@Z");
//};

//public: hkpWorldPostSimulationListener::hkpWorldPostSimulationListener(void)
//{
//    mangled_ppc("??0hkpWorldPostSimulationListener@@QAA@XZ");
//};

//merged_83F3D8E8
//{
//    mangled_ppc("merged_83F3D8E8");
//};

//public: virtual hkpWorldPostSimulationListener::~hkpWorldPostSimulationListener(void)
//{
//    mangled_ppc("??1hkpWorldPostSimulationListener@@UAA@XZ");
//};

//public: hkTimeFunctionHelper::~hkTimeFunctionHelper(void)
//{
//    mangled_ppc("??1hkTimeFunctionHelper@@QAA@XZ");
//};

//public: static void hkpWeldingUtility::calcSnapVectorOneSided(class hkVector4const &, class hkVector4const &, int, enum hkpWeldingUtility::WeldingType, class hkVector4&)
//{
//    mangled_ppc("?calcSnapVectorOneSided@hkpWeldingUtility@@SAXABVhkVector4@@0HW4WeldingType@1@AAV2@@Z");
//};

//public: static void hkpWeldingUtility::calcSnapVector(class hkVector4const &, class hkVector4const &, int, enum hkpWeldingUtility::SectorType, class hkVector4&)
//{
//    mangled_ppc("?calcSnapVector@hkpWeldingUtility@@SAXABVhkVector4@@0HW4SectorType@1@AAV2@@Z");
//};

//public: unsigned short hkpTriangleShape::getWeldingInfo(void) const
//{
//    mangled_ppc("?getWeldingInfo@hkpTriangleShape@@QBAGXZ");
//};

//public: enum hkpWeldingUtility::WeldingType hkpTriangleShape::getWeldingType(void) const
//{
//    mangled_ppc("?getWeldingType@hkpTriangleShape@@QBA?AW4WeldingType@hkpWeldingUtility@@XZ");
//};

//public: enum hkpWeldingUtility::WeldingType hkEnum<enum hkpWeldingUtility::WeldingType, unsigned char>::operator enum hkpWeldingUtility::WeldingType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4WeldingType@hkpWeldingUtility@@E@@QBA?AW4WeldingType@hkpWeldingUtility@@XZ");
//};

//public: static class hkProcessFactory & hkSingleton<class hkProcessFactory>::getInstance(void)
//{
//    mangled_ppc("?getInstance@?$hkSingleton@VhkProcessFactory@@@@SAAAVhkProcessFactory@@XZ");
//};

//[thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWeldingViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWeldingViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpWeldingViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWeldingViewer@@OCI@AAPAXI@Z");
//};

