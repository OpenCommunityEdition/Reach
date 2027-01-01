/* ---------- headers */

#include "havok\hkputilities\hkpMousePickingViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkputilities/hkpMouseSpringAction.h"
#include "havok/hkvisualize/hkDisplaySerializeIStream.h"

int hkpMousePickingViewer::m_tag;

void hkpMousePickingViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpMousePickingViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpMousePickingViewer(contexts);
}

char const * hkpMousePickingViewer::getName()
{
    return "Mouse Picking";
}

int hkpMousePickingViewer::getProcessTag()
{
    return m_tag;
}

hkpMousePickingViewer::hkpMousePickingViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
    , m_world(0)
    , m_mouseSpring(0)
    , m_maxRelativeForce(1000.0f)
{
}

void hkpMousePickingViewer::worldRemovedCallback(hkpWorld * world)
{
    if (world == m_world)
    {
        releaseObject();
    }
}

hkpMousePickingViewer::~hkpMousePickingViewer()
{
    releaseObject();
}

void hkpMousePickingViewer::getConsumableCommands(unsigned char * & commands, int & count)
{
    static unsigned char available[] = { PICK_OBJECT, DRAG_OBJECT, RELEASE_OBJECT };
    commands = available;
    count = sizeof(available);
}

void hkpMousePickingViewer::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case PICK_OBJECT:
        {
            hkVector4 position;
            m_inStream->readQuadVector4(position);
            unsigned __int64 id = m_inStream->read64u();
            if (m_inStream->isOk())
            {
                pickObject(id, position);
            }
            break;
        }
    case DRAG_OBJECT:
        {
            hkVector4 position;
            m_inStream->readQuadVector4(position);
            if (m_inStream->isOk())
            {
                dragObject(position);
            }
            break;
        }
    case RELEASE_OBJECT:
        releaseObject();
    }
}

hkBool hkpMousePickingViewer::pickObject(unsigned __int64 id, hkVector4 const & position)
{
    if ((id & 3) == 3)
    {
        id &= ~3ui64;
    }
    else if (id % 4 != 0)
    {
        return false;
    }

    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(static_cast<unsigned long>(id));
    hkpRigidBody * body = hkGetRigidBody(collidable);
    if (body)
    {
        m_world = body->getWorld();
        if (body && !body->isFixed() && body->getWorld() == m_world)
        {
            hkVector4 localPos;
            localPos.setTransformedInversePos(body->getTransform(), position);
            float springDamping = 0.5f;
            float springElasticity = 0.3f;
            float objectDamping = 0.95f;

            m_world->markForWrite();
            m_mouseSpring = new hkpMouseSpringAction(localPos, position, springDamping, springElasticity, objectDamping, body);
            m_mouseSpring->setMaxRelativeForce(m_maxRelativeForce);
            m_world->addAction(m_mouseSpring);
            m_world->unmarkForWrite();
            return true;
        }
    }
    return true;
}

void hkpMousePickingViewer::dragObject(hkVector4 const & position)
{
    if (m_mouseSpring && m_mouseSpring->getWorld())
    {
        m_world->markForWrite();
        m_mouseSpring->setMousePosition(position);
        m_world->unmarkForWrite();
    }
}

void hkpMousePickingViewer::releaseObject()
{
    if (m_mouseSpring)
    {
        if (m_mouseSpring->getWorld())
        {
            m_world->markForWrite();
            m_world->removeAction(m_mouseSpring);
            m_mouseSpring->getEntity()->activate();
            m_mouseSpring->removeReference();
            m_world->unmarkForWrite();
        }
        else
        {
            m_mouseSpring->removeReference();
        }
        m_mouseSpring = 0;
    }
    m_world = 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpMousePickingViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpMousePickingViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpMousePickingViewer::`vftable'{for `hkProcess'}; // "??_7hkpMousePickingViewer@@6BhkProcess@@@"
// const hkpMousePickingViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpMousePickingViewer@@6BhkReferencedObject@@@"
// const hkpMousePickingViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpMousePickingViewer@@6BhkReferencedObject@@@"
// hkpMousePickingViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMousePickingViewer@@8"
// hkpMousePickingViewer::`RTTI Base Class Array'; // "??_R2hkpMousePickingViewer@@8"
// hkpMousePickingViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMousePickingViewer@@8"
// const hkpMousePickingViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpMousePickingViewer@@6BhkProcess@@@"
// const hkpMousePickingViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpMousePickingViewer@@6BhkpPhysicsContextWorldListener@@@"
// class hkpMousePickingViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpMousePickingViewer@@@8"
// protected: static int hkpMousePickingViewer::m_tag; // "?m_tag@hkpMousePickingViewer@@1HA"

// public: static class hkProcess * hkpMousePickingViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkpMousePickingViewer::registerViewer(void);
// protected: hkpMousePickingViewer::hkpMousePickingViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpMousePickingViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual hkpMousePickingViewer::~hkpMousePickingViewer(void);
// public: virtual void hkpMousePickingViewer::getConsumableCommands(unsigned char *&, int &);
// public: virtual void hkpMousePickingViewer::consumeCommand(unsigned char);
// public: class hkBool hkpMousePickingViewer::pickObject(unsigned __int64, class hkVector4const &);
// public: void hkpMousePickingViewer::dragObject(class hkVector4const &);
// public: void hkpMousePickingViewer::releaseObject(void);
// public: static char const * hkpMousePickingViewer::getName(void);
// public: virtual int hkpMousePickingViewer::getProcessTag(void);
// merged_83F497F0;
// public: unsigned __int64 hkIArchive::read64u(void);
// public: class hkpWorld * hkpAction::getWorld(void);
// public: class hkpEntity * hkpUnaryAction::getEntity(void);
// [thunk]: protected: virtual void * hkpMousePickingViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpMousePickingViewer::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkpMousePickingViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpMousePickingViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkpMousePickingViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpMousePickingViewer@@SAXXZ");
//};

//protected: hkpMousePickingViewer::hkpMousePickingViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpMousePickingViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpMousePickingViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpMousePickingViewer@@UAAXPAVhkpWorld@@@Z");
//};

//protected: virtual hkpMousePickingViewer::~hkpMousePickingViewer(void)
//{
//    mangled_ppc("??1hkpMousePickingViewer@@MAA@XZ");
//};

//public: virtual void hkpMousePickingViewer::getConsumableCommands(unsigned char *&, int &)
//{
//    mangled_ppc("?getConsumableCommands@hkpMousePickingViewer@@UAAXAAPAEAAH@Z");
//};

//public: virtual void hkpMousePickingViewer::consumeCommand(unsigned char)
//{
//    mangled_ppc("?consumeCommand@hkpMousePickingViewer@@UAAXE@Z");
//};

//public: class hkBool hkpMousePickingViewer::pickObject(unsigned __int64, class hkVector4const &)
//{
//    mangled_ppc("?pickObject@hkpMousePickingViewer@@QAA?AVhkBool@@_KABVhkVector4@@@Z");
//};

//public: void hkpMousePickingViewer::dragObject(class hkVector4const &)
//{
//    mangled_ppc("?dragObject@hkpMousePickingViewer@@QAAXABVhkVector4@@@Z");
//};

//public: void hkpMousePickingViewer::releaseObject(void)
//{
//    mangled_ppc("?releaseObject@hkpMousePickingViewer@@QAAXXZ");
//};

//public: static char const * hkpMousePickingViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpMousePickingViewer@@SAPBDXZ");
//};

//public: virtual int hkpMousePickingViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpMousePickingViewer@@UAAHXZ");
//};

//merged_83F497F0
//{
//    mangled_ppc("merged_83F497F0");
//};

//public: unsigned __int64 hkIArchive::read64u(void)
//{
//    mangled_ppc("?read64u@hkIArchive@@QAA_KXZ");
//};

//public: class hkpWorld * hkpAction::getWorld(void)
//{
//    mangled_ppc("?getWorld@hkpAction@@QAAPAVhkpWorld@@XZ");
//};

//public: class hkpEntity * hkpUnaryAction::getEntity(void)
//{
//    mangled_ppc("?getEntity@hkpUnaryAction@@QAAPAVhkpEntity@@XZ");
//};

//[thunk]: protected: virtual void * hkpMousePickingViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpMousePickingViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpMousePickingViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpMousePickingViewer@@O7AAPAXI@Z");
//};

