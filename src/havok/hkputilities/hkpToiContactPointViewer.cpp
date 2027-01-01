#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkputilities\hkpToiContactPointViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"

int hkpToiContactPointViewer::s_tag;

void hkpToiContactPointViewer::registerViewer()
{
    s_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpToiContactPointViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpToiContactPointViewer(contexts);
}

char const * hkpToiContactPointViewer::getName()
{
    return "Contact Points (TOI)";
}

int hkpToiContactPointViewer::getProcessTag()
{
    return s_tag;
}

hkpToiContactPointViewer::hkpToiContactPointViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
}

void hkpToiContactPointViewer::init()
{
    for (int i = 0; m_context && i < m_context->getNumWorlds(); ++i)
    {
        worldAddedCallback(m_context->getWorld(i));
    }
}

hkpToiContactPointViewer::~hkpToiContactPointViewer()
{
    for (int i = 0; m_context && i < m_context->getNumWorlds(); ++i)
    {
        worldRemovedCallback(m_context->getWorld(i));
    }
}

void hkpToiContactPointViewer::worldAddedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->addContactListener(this);
    world->unmarkForWrite();
}

void hkpToiContactPointViewer::worldRemovedCallback(hkpWorld * world)
{
    world->markForWrite();
    world->removeContactListener(this);
    world->unmarkForWrite();
}

hkBool hkpContactPointEvent::isToi() const
{
    return m_type <= TYPE_TOI;
}

void hkToiContactPointViewer_displayArrow(hkDebugDisplayHandler * handler, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag)
{
    if (direction.lengthSquared3() > 1.1920929e-7f)
    {
        hkTimeFunctionHelper watch;
        HK_MONITOR_TIMER("TtToiDisplayArrow");
        hkVector4 to;
        to.setAdd4(start, direction);
        hkVector4 axis;
        hkVector4Util::calculatePerpendicularVector(direction, axis);
        axis.normalize3();
        hkVector4 cross;
        cross.setCross(direction, axis);
        axis.mul4(direction.length3());
        float shaftLength = 0.85f;
        hkVector4 point;
        point.setInterpolate4(start, to, shaftLength);
        hkVector4 left;
        left.setAddMul4(point, axis, 1.0f - shaftLength);
        hkVector4 right;
        right.setAddMul4(point, axis, -(1.0f - shaftLength));
        handler->displayLine(start, to, color, id, tag);
        handler->displayLine(to, left, color, id, tag);
        handler->displayLine(to, right, color, id, tag);
    }
}

void hkpToiContactPointViewer::contactPointCallback(hkpContactPointEvent const & event)
{
    if (event.isToi())
    {
        int id = reinterpret_cast<int>(event.m_bodies[0]->getCollidable());
        hkToiContactPointViewer_displayArrow(m_displayHandler, event.m_contactPoint->getPosition(),
            event.m_contactPoint->getNormal(), 0xffff0000, id, s_tag);
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpToiContactPointViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpToiContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpToiContactPointViewer::`vftable'{for `hkProcess'}; // "??_7hkpToiContactPointViewer@@6BhkProcess@@@"
// const hkpToiContactPointViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpToiContactPointViewer@@6BhkReferencedObject@@@"
// const hkpToiContactPointViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpToiContactPointViewer@@6BhkReferencedObject@@@"
// hkpToiContactPointViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpToiContactPointViewer@@8"
// hkpToiContactPointViewer::`RTTI Base Class Array'; // "??_R2hkpToiContactPointViewer@@8"
// hkpToiContactPointViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpToiContactPointViewer@@8"
// hkpContactListener::`RTTI Base Class Descriptor at (40, -1, 0, 64)'; // "??_R1CI@?0A@EA@hkpContactListener@@8"
// const hkpToiContactPointViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpToiContactPointViewer@@6BhkProcess@@@"
// const hkpToiContactPointViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpToiContactPointViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpToiContactPointViewer::`RTTI Complete Object Locator'; // "??_R4hkpToiContactPointViewer@@6B@"
// class hkpToiContactPointViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpToiContactPointViewer@@@8"
// protected: static int hkpToiContactPointViewer::s_tag; // "?s_tag@hkpToiContactPointViewer@@1HA"

// public: static void hkpToiContactPointViewer::registerViewer(void);
// public: static class hkProcess * hkpToiContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual int hkpToiContactPointViewer::getProcessTag(void);
// protected: hkpToiContactPointViewer::hkpToiContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpToiContactPointViewer::init(void);
// protected: virtual hkpToiContactPointViewer::~hkpToiContactPointViewer(void);
// protected: virtual void hkpToiContactPointViewer::worldAddedCallback(class hkpWorld *);
// protected: virtual void hkpToiContactPointViewer::worldRemovedCallback(class hkpWorld *);
// public: virtual void hkpToiContactPointViewer::contactPointCallback(class hkpContactPointEvent const &);
// void hkToiContactPointViewer_displayArrow(class hkDebugDisplayHandler *, class hkVector4const &, class hkVector4const &, int, int, int);
// public: static char const * hkpToiContactPointViewer::getName(void);
// public: static void * hkpToiContactPointViewer::operator new(unsigned int);
// merged_83F4B7F8;
// public: static void hkpToiContactPointViewer::operator delete(void *);
// public: class hkBool hkpContactPointEvent::isToi(void) const;
// [thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int);

//public: static void hkpToiContactPointViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpToiContactPointViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpToiContactPointViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpToiContactPointViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual int hkpToiContactPointViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpToiContactPointViewer@@UAAHXZ");
//};

//protected: hkpToiContactPointViewer::hkpToiContactPointViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpToiContactPointViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpToiContactPointViewer::init(void)
//{
//    mangled_ppc("?init@hkpToiContactPointViewer@@UAAXXZ");
//};

//protected: virtual hkpToiContactPointViewer::~hkpToiContactPointViewer(void)
//{
//    mangled_ppc("??1hkpToiContactPointViewer@@MAA@XZ");
//};

//protected: virtual void hkpToiContactPointViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpToiContactPointViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpToiContactPointViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpToiContactPointViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: virtual void hkpToiContactPointViewer::contactPointCallback(class hkpContactPointEvent const &)
//{
//    mangled_ppc("?contactPointCallback@hkpToiContactPointViewer@@UAAXABVhkpContactPointEvent@@@Z");
//};

//void hkToiContactPointViewer_displayArrow(class hkDebugDisplayHandler *, class hkVector4const &, class hkVector4const &, int, int, int)
//{
//    mangled_ppc("?hkToiContactPointViewer_displayArrow@@YAXPAVhkDebugDisplayHandler@@ABVhkVector4@@1HHH@Z");
//};

//public: static char const * hkpToiContactPointViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpToiContactPointViewer@@SAPBDXZ");
//};

//public: static void * hkpToiContactPointViewer::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpToiContactPointViewer@@SAPAXI@Z");
//};

//merged_83F4B7F8
//{
//    mangled_ppc("merged_83F4B7F8");
//};

//public: static void hkpToiContactPointViewer::operator delete(void *)
//{
//    mangled_ppc("??3hkpToiContactPointViewer@@SAXPAX@Z");
//};

//public: class hkBool hkpContactPointEvent::isToi(void) const
//{
//    mangled_ppc("?isToi@hkpContactPointEvent@@QBA?AVhkBool@@XZ");
//};

//[thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpToiContactPointViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpToiContactPointViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpToiContactPointViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpToiContactPointViewer@@OCI@AAPAXI@Z");
//};

