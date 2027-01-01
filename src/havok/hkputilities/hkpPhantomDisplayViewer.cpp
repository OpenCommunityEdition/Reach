/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkputilities\hkpPhantomDisplayViewer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkSingletonInline.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkputilities/hkpShapeDisplayBuilder.h"
#include "havok/hkvisualize/hkDebugDisplayHandler.h"
#include "havok/hkvisualize/hkDisplayAABB.h"

static int const HK_DEFAULT_PHANTOM_COLOR = hkColor::rgbFromChars(240, 200, 0, 200);

int hkpPhantomDisplayViewer::m_tag;

void hkpPhantomDisplayViewer::registerViewer()
{
    m_tag = hkSingleton<hkProcessFactory>::getInstance().registerProcess(getName(), create);
}

hkProcess * hkpPhantomDisplayViewer::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkpPhantomDisplayViewer(contexts);
}

char const * hkpPhantomDisplayViewer::getName()
{
    return "Phantoms";
}

int hkpPhantomDisplayViewer::getProcessTag()
{
    return m_tag;
}

hkpPhantomDisplayViewer::hkpPhantomDisplayViewer(hkArray<hkProcessContext *> const & contexts)
    : hkpWorldViewerBase(contexts)
{
}

void hkpPhantomDisplayViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            addWorld(m_context->getWorld(i));
        }
    }
}

hkpPhantomDisplayViewer::~hkpPhantomDisplayViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->getNumWorlds(); ++i)
        {
            removeWorld(m_context->getWorld(i));
        }
    }
}

void hkpPhantomDisplayViewer::worldRemovedCallback(hkpWorld * world)
{
    removeWorld(world);
}

void hkpPhantomDisplayViewer::worldAddedCallback(hkpWorld * world)
{
    addWorld(world);
}

void hkpPhantomDisplayViewer::removeWorld(hkpWorld * world)
{
    world->markForWrite();
    world->removePhantomListener(this);
    world->removeWorldPostSimulationListener(this);
    hkArray<hkpPhantom *> const & phantoms = world->getPhantoms();
    for (int i = 0; i < phantoms.getSize(); ++i)
    {
        phantomRemovedCallback(phantoms[i]);
    }
    world->unmarkForWrite();
}

void hkpPhantomDisplayViewer::addWorld(hkpWorld * world)
{
    world->markForWrite();
    world->addPhantomListener(this);
    world->addWorldPostSimulationListener(this);
    hkArray<hkpPhantom *> const & phantoms = world->getPhantoms();
    for (int i = 0; i < phantoms.getSize(); ++i)
    {
        phantomAddedCallback(phantoms[i]);
    }
    world->unmarkForWrite();
}

hkArray<hkpPhantom *> const & hkpWorld::getPhantoms() const
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }
    return m_phantoms;
}

template<>
inline hkpUserShapePhantomTypeIdentifier & hkSingleton<hkpUserShapePhantomTypeIdentifier>::getInstance()
{
    return *s_instance;
}

template<>
hkpUserShapePhantomTypeIdentifier * hkSingleton<hkpUserShapePhantomTypeIdentifier>::s_instance = HK_NULL;

hkReferencedObject * hkpUserShapePhantomTypeIdentifiercreate()
{
    return new hkpUserShapePhantomTypeIdentifier;
}

static hkSingletonInitNode hkSingletonRegisterhkpUserShapePhantomTypeIdentifier("hkpUserShapePhantomTypeIdentifier",
    hkpUserShapePhantomTypeIdentifiercreate, reinterpret_cast<void **>(&hkSingleton<hkpUserShapePhantomTypeIdentifier>::s_instance));

void hkpUserShapePhantomTypeIdentifier::registerShapePhantomType(hkpPhantomType type)
{
    m_shapePhantomTypes.pushBack(type);
}

void hkpPhantomDisplayViewer::phantomAddedCallback(hkpPhantom * phantom)
{
    hkpShape const * shape = phantom->getCollidable()->getShape();
    hkpPhantomType type = phantom->getType();
    hkArray<hkDisplayGeometry *> displayGeometries;
    bool isShapePhantom = type == HK_PHANTOM_SIMPLE_SHAPE || type == HK_PHANTOM_CACHING_SHAPE;
    if (!isShapePhantom)
    {
        isShapePhantom = hkpUserShapePhantomTypeIdentifier::getInstance().m_shapePhantomTypes.indexOf(type) != -1;
    }
    if (isShapePhantom && shape)
    {
        hkpShapeDisplayBuilder::hkpShapeDisplayBuilderEnvironment env;
        hkpShapeDisplayBuilder builder(env);
        builder.buildDisplayGeometries(shape, displayGeometries);
        {
            for (int i = displayGeometries.getSize() - 1; i >= 0; --i)
            {
                if (displayGeometries[i]->getType() == HK_DISPLAY_CONVEX && !displayGeometries[i]->getGeometry())
                {
                    {
                        char buf[512];
                        hkErrStream ostr(buf, sizeof(buf));
                        ostr << "Unable to build display geometry from hkpShape geometry data";
                        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf,
                            ".\\VisualDebugger\\Viewer\\Dynamics\\hkpPhantomDisplayViewer.cpp", 145);
                    }
                    displayGeometries.removeAt(i);
                }
            }
        }
        {
            hkpCollidable const * coll = phantom->getCollidable();
            unsigned long id = reinterpret_cast<unsigned long>(coll);
            m_shapePhantoms.pushBack(phantom);
            hkTransform const & trans = coll->getTransform();
            m_displayHandler->addGeometry(displayGeometries, trans, id, m_tag, reinterpret_cast<unsigned long>(shape));
            m_displayHandler->setGeometryColor(HK_DEFAULT_PHANTOM_COLOR, id, m_tag);
        }
        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            delete displayGeometries[i];
        }
    }
}

void hkpPhantomDisplayViewer::phantomRemovedCallback(hkpPhantom * phantom)
{
    int index = m_shapePhantoms.indexOf(phantom);
    if (index >= 0)
    {
        m_shapePhantoms.removeAt(index);
        unsigned long id = reinterpret_cast<unsigned long>(phantom->getCollidable());
        m_displayHandler->removeGeometry(id, m_tag, reinterpret_cast<unsigned long>(phantom->getCollidable()->getShape()));
    }
}

void hkpPhantomDisplayViewer::postSimulationCallback(hkpWorld * world)
{
    HK_MONITOR_TIMER("TthkpPhantomDisplayViewer");
    {
        hkArray<hkpPhantom *> const & phantoms = world->getPhantoms();
        {
            hkLocalArray<hkDisplayAABB> aabbs(phantoms.getSize());
            aabbs.setSize(phantoms.getSize());
            hkLocalArray<hkDisplayGeometry *> displayGeometries(phantoms.getSize());
            displayGeometries.setSize(phantoms.getSize());
            for (int i = 0; i < phantoms.getSize(); ++i)
            {
                hkAabb aabb;
                phantoms[i]->calcAabb(aabb);
                aabbs[i].setExtents(aabb.m_min, aabb.m_max);
                displayGeometries[i] = &aabbs[i];
            }
            m_displayHandler->displayGeometry(displayGeometries, HK_DEFAULT_PHANTOM_COLOR, 0, m_tag);
        }
    }
    for (int i = 0; i < m_shapePhantoms.getSize(); ++i)
    {
        hkpCollidable const * coll = m_shapePhantoms[i]->getCollidable();
        hkTransform const & trans = m_shapePhantoms[i]->getCollidable()->getTransform();
        unsigned long id = reinterpret_cast<unsigned long>(coll);
        m_displayHandler->updateGeometry(trans, id, m_tag);
    }
    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpPhantomDisplayViewer::`vftable'{for `hkpWorldPostSimulationListener'}; // "??_7hkpPhantomDisplayViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpPhantomDisplayViewer::`vftable'{for `hkpPhantomListener'}; // "??_7hkpPhantomDisplayViewer@@6BhkpPhantomListener@@@"
// const hkpPhantomDisplayViewer::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpPhantomDisplayViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpPhantomDisplayViewer::`vftable'{for `hkProcess'}; // "??_7hkpPhantomDisplayViewer@@6BhkProcess@@@"
// const hkpPhantomDisplayViewer::`vftable'{for `hkReferencedObject'}; // "??_7hkpPhantomDisplayViewer@@6BhkReferencedObject@@@"
// const hkpPhantomDisplayViewer::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpPhantomDisplayViewer@@6BhkReferencedObject@@@"
// hkpPhantomDisplayViewer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhantomDisplayViewer@@8"
// hkpPhantomDisplayViewer::`RTTI Base Class Array'; // "??_R2hkpPhantomDisplayViewer@@8"
// hkpPhantomDisplayViewer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhantomDisplayViewer@@8"
// hkpPhantomListener::`RTTI Base Class Descriptor at (40, -1, 0, 77)'; // "??_R1CI@?0A@EN@hkpPhantomListener@@8"
// const hkpPhantomDisplayViewer::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpPhantomDisplayViewer@@6BhkProcess@@@"
// const hkpPhantomDisplayViewer::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpPhantomDisplayViewer@@6BhkpPhysicsContextWorldListener@@@"
// const hkpPhantomDisplayViewer::`RTTI Complete Object Locator'{for `hkpPhantomListener'}; // "??_R4hkpPhantomDisplayViewer@@6BhkpPhantomListener@@@"
// const hkpPhantomDisplayViewer::`RTTI Complete Object Locator'{for `hkpWorldPostSimulationListener'}; // "??_R4hkpPhantomDisplayViewer@@6BhkpWorldPostSimulationListener@@@"
// const hkpUserShapePhantomTypeIdentifier::`RTTI Complete Object Locator'; // "??_R4hkpUserShapePhantomTypeIdentifier@@6B@"
// hkpUserShapePhantomTypeIdentifier::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpUserShapePhantomTypeIdentifier@@8"
// hkpUserShapePhantomTypeIdentifier::`RTTI Base Class Array'; // "??_R2hkpUserShapePhantomTypeIdentifier@@8"
// hkpUserShapePhantomTypeIdentifier::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpUserShapePhantomTypeIdentifier@@8"
// hkSingleton<class hkpUserShapePhantomTypeIdentifier>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@8"
// hkSingleton<class hkpUserShapePhantomTypeIdentifier>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@8"
// hkSingleton<class hkpUserShapePhantomTypeIdentifier>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@8"
// hkSingleton<class hkpUserShapePhantomTypeIdentifier>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@8"
// class hkpPhantomDisplayViewer::`RTTI Type Descriptor'; // "??_R0?AVhkpPhantomDisplayViewer@@@8"
// class hkpUserShapePhantomTypeIdentifier::`RTTI Type Descriptor'; // "??_R0?AVhkpUserShapePhantomTypeIdentifier@@@8"
// class hkSingleton<class hkpUserShapePhantomTypeIdentifier>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@@8"
// public: static class hkpUserShapePhantomTypeIdentifier *hkSingleton<class hkpUserShapePhantomTypeIdentifier>::s_instance; // "?s_instance@?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@2PAVhkpUserShapePhantomTypeIdentifier@@A"
// protected: static int hkpPhantomDisplayViewer::m_tag; // "?m_tag@hkpPhantomDisplayViewer@@1HA"

// public: static void hkpPhantomDisplayViewer::registerViewer(void);
// public: static class hkProcess * hkpPhantomDisplayViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: hkpPhantomDisplayViewer::hkpPhantomDisplayViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual void hkpPhantomDisplayViewer::init(void);
// protected: virtual hkpPhantomDisplayViewer::~hkpPhantomDisplayViewer(void);
// protected: virtual void hkpPhantomDisplayViewer::worldRemovedCallback(class hkpWorld *);
// protected: virtual void hkpPhantomDisplayViewer::worldAddedCallback(class hkpWorld *);
// protected: void hkpPhantomDisplayViewer::removeWorld(class hkpWorld *);
// protected: void hkpPhantomDisplayViewer::addWorld(class hkpWorld *);
// protected: virtual void hkpPhantomDisplayViewer::phantomAddedCallback(class hkpPhantom *);
// protected: virtual void hkpPhantomDisplayViewer::phantomRemovedCallback(class hkpPhantom *);
// protected: virtual void hkpPhantomDisplayViewer::postSimulationCallback(class hkpWorld *);
// public: void hkpUserShapePhantomTypeIdentifier::registerShapePhantomType(enum hkpPhantomType);
// class hkReferencedObject * hkpUserShapePhantomTypeIdentifiercreate(void);
// public: static char const * hkpPhantomDisplayViewer::getName(void);
// public: virtual int hkpPhantomDisplayViewer::getProcessTag(void);
// merged_83F47DF8;
// public: class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const & hkpWorld::getPhantoms(void) const;
// public: hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::pushBack(class hkpWorldObject *const &);
// public: static class hkpUserShapePhantomTypeIdentifier & hkSingleton<class hkpUserShapePhantomTypeIdentifier>::getInstance(void);
// public: void hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::pushBack(enum hkpPhantomType const &);
// public: hkLocalArray<class hkDisplayAABB>::hkLocalArray<class hkDisplayAABB>(int);
// public: hkLocalArray<class hkDisplayAABB>::~hkLocalArray<class hkDisplayAABB>(void);
// public: hkLocalArray<class hkDisplayGeometry *>::hkLocalArray<class hkDisplayGeometry *>(int);
// public: hkLocalArray<class hkDisplayGeometry *>::~hkLocalArray<class hkDisplayGeometry *>(void);
// public: class hkBool hkLocalArray<class hkDisplayAABB>::wasReallocated(void) const;
// public: class hkBool hkLocalArray<class hkDisplayGeometry *>::wasReallocated(void) const;
// public: hkArrayBase<class hkpWorldObject *>::hkArrayBase<class hkpWorldObject *>(void);
// public: class hkpWorldObject *& hkArrayBase<class hkpWorldObject *>::operator[](int);
// public: int hkArrayBase<class hkpWorldObject *>::getSize(void) const;
// public: void hkArrayBase<class hkpWorldObject *>::removeAt(int);
// public: int hkArrayBase<class hkpWorldObject *>::indexOf(class hkpWorldObject *const &, int, int) const;
// public: void hkArrayBase<class hkpWorldObject *>::_pushBack(class hkMemoryAllocator &, class hkpWorldObject *const &);
// public: hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::~hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpWorldObject *>::~hkArrayBase<class hkpWorldObject *>(void);
// public: int hkArrayBase<enum hkpPhantomType>::indexOf(enum hkpPhantomType const &, int, int) const;
// public: void hkArrayBase<enum hkpPhantomType>::_pushBack(class hkMemoryAllocator &, enum hkpPhantomType const &);
// class hkDisplayAABB * hkAllocateStack<class hkDisplayAABB>(int, char const *);
// void hkDeallocateStack<class hkDisplayAABB>(class hkDisplayAABB *);
// class hkDisplayGeometry ** hkAllocateStack<class hkDisplayGeometry *>(int, char const *);
// void hkDeallocateStack<class hkDisplayGeometry *>(class hkDisplayGeometry **);
// public: void hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<class hkpWorldObject *>::getCapacity(void) const;
// public: void hkArrayBase<class hkpWorldObject *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<class hkpWorldObject *>(class hkpWorldObject **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<class hkpWorldObject *>(class hkpWorldObject **, int, class hkpWorldObject *const &, struct hkTraitBool<1>);
// public: int hkArrayBase<enum hkpPhantomType>::getCapacity(void) const;
// public: static void hkArrayUtil::constructWithCopy<enum hkpPhantomType>(enum hkpPhantomType *, int, enum hkpPhantomType const &, struct hkTraitBool<0>);
// public: void hkArrayBase<class hkpWorldObject *>::clear(void);
// [thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int);
// [thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int);
// public: hkpUserShapePhantomTypeIdentifier::hkpUserShapePhantomTypeIdentifier(void);
// merged_83F48D58;
// public: virtual hkpUserShapePhantomTypeIdentifier::~hkpUserShapePhantomTypeIdentifier(void);
// protected: hkSingleton<class hkpUserShapePhantomTypeIdentifier>::hkSingleton<class hkpUserShapePhantomTypeIdentifier>(void);
// public: hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<enum hkpPhantomType>::hkArrayBase<enum hkpPhantomType>(void);
// public: hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::~hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<enum hkpPhantomType>::~hkArrayBase<enum hkpPhantomType>(void);
// public: void hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<enum hkpPhantomType>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<enum hkpPhantomType>::clear(void);
// public: static void hkArrayUtil::destruct<enum hkpPhantomType>(enum hkpPhantomType *, int, struct hkTraitBool<0>);

//public: static void hkpPhantomDisplayViewer::registerViewer(void)
//{
//    mangled_ppc("?registerViewer@hkpPhantomDisplayViewer@@SAXXZ");
//};

//public: static class hkProcess * hkpPhantomDisplayViewer::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkpPhantomDisplayViewer@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: hkpPhantomDisplayViewer::hkpPhantomDisplayViewer(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpPhantomDisplayViewer@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpPhantomDisplayViewer::init(void)
//{
//    mangled_ppc("?init@hkpPhantomDisplayViewer@@UAAXXZ");
//};

//protected: virtual hkpPhantomDisplayViewer::~hkpPhantomDisplayViewer(void)
//{
//    mangled_ppc("??1hkpPhantomDisplayViewer@@MAA@XZ");
//};

//protected: virtual void hkpPhantomDisplayViewer::worldRemovedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldRemovedCallback@hkpPhantomDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpPhantomDisplayViewer::worldAddedCallback(class hkpWorld *)
//{
//    mangled_ppc("?worldAddedCallback@hkpPhantomDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpPhantomDisplayViewer::removeWorld(class hkpWorld *)
//{
//    mangled_ppc("?removeWorld@hkpPhantomDisplayViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: void hkpPhantomDisplayViewer::addWorld(class hkpWorld *)
//{
//    mangled_ppc("?addWorld@hkpPhantomDisplayViewer@@IAAXPAVhkpWorld@@@Z");
//};

//protected: virtual void hkpPhantomDisplayViewer::phantomAddedCallback(class hkpPhantom *)
//{
//    mangled_ppc("?phantomAddedCallback@hkpPhantomDisplayViewer@@MAAXPAVhkpPhantom@@@Z");
//};

//protected: virtual void hkpPhantomDisplayViewer::phantomRemovedCallback(class hkpPhantom *)
//{
//    mangled_ppc("?phantomRemovedCallback@hkpPhantomDisplayViewer@@MAAXPAVhkpPhantom@@@Z");
//};

//protected: virtual void hkpPhantomDisplayViewer::postSimulationCallback(class hkpWorld *)
//{
//    mangled_ppc("?postSimulationCallback@hkpPhantomDisplayViewer@@MAAXPAVhkpWorld@@@Z");
//};

//public: void hkpUserShapePhantomTypeIdentifier::registerShapePhantomType(enum hkpPhantomType)
//{
//    mangled_ppc("?registerShapePhantomType@hkpUserShapePhantomTypeIdentifier@@QAAXW4hkpPhantomType@@@Z");
//};

//class hkReferencedObject * hkpUserShapePhantomTypeIdentifiercreate(void)
//{
//    mangled_ppc("?hkpUserShapePhantomTypeIdentifiercreate@@YAPAVhkReferencedObject@@XZ");
//};

//public: static char const * hkpPhantomDisplayViewer::getName(void)
//{
//    mangled_ppc("?getName@hkpPhantomDisplayViewer@@SAPBDXZ");
//};

//public: virtual int hkpPhantomDisplayViewer::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkpPhantomDisplayViewer@@UAAHXZ");
//};

//merged_83F47DF8
//{
//    mangled_ppc("merged_83F47DF8");
//};

//public: class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const & hkpWorld::getPhantoms(void) const
//{
//    mangled_ppc("?getPhantoms@hkpWorld@@QBAABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@XZ");
//};

//public: hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpWorldObject@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::pushBack(class hkpWorldObject *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAVhkpWorldObject@@UhkContainerHeapAllocator@@@@QAAXABQAVhkpWorldObject@@@Z");
//};

//public: static class hkpUserShapePhantomTypeIdentifier & hkSingleton<class hkpUserShapePhantomTypeIdentifier>::getInstance(void)
//{
//    mangled_ppc("?getInstance@?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@SAAAVhkpUserShapePhantomTypeIdentifier@@XZ");
//};

//public: void hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::pushBack(enum hkpPhantomType const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@W4hkpPhantomType@@UhkContainerHeapAllocator@@@@QAAXABW4hkpPhantomType@@@Z");
//};

//public: hkLocalArray<class hkDisplayAABB>::hkLocalArray<class hkDisplayAABB>(int)
//{
//    mangled_ppc("??0?$hkLocalArray@VhkDisplayAABB@@@@QAA@H@Z");
//};

//public: hkLocalArray<class hkDisplayAABB>::~hkLocalArray<class hkDisplayAABB>(void)
//{
//    mangled_ppc("??1?$hkLocalArray@VhkDisplayAABB@@@@QAA@XZ");
//};

//public: hkLocalArray<class hkDisplayGeometry *>::hkLocalArray<class hkDisplayGeometry *>(int)
//{
//    mangled_ppc("??0?$hkLocalArray@PAVhkDisplayGeometry@@@@QAA@H@Z");
//};

//public: hkLocalArray<class hkDisplayGeometry *>::~hkLocalArray<class hkDisplayGeometry *>(void)
//{
//    mangled_ppc("??1?$hkLocalArray@PAVhkDisplayGeometry@@@@QAA@XZ");
//};

//public: class hkBool hkLocalArray<class hkDisplayAABB>::wasReallocated(void) const
//{
//    mangled_ppc("?wasReallocated@?$hkLocalArray@VhkDisplayAABB@@@@QBA?AVhkBool@@XZ");
//};

//public: class hkBool hkLocalArray<class hkDisplayGeometry *>::wasReallocated(void) const
//{
//    mangled_ppc("?wasReallocated@?$hkLocalArray@PAVhkDisplayGeometry@@@@QBA?AVhkBool@@XZ");
//};

//public: hkArrayBase<class hkpWorldObject *>::hkArrayBase<class hkpWorldObject *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpWorldObject@@@@QAA@XZ");
//};

//public: class hkpWorldObject *& hkArrayBase<class hkpWorldObject *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkpWorldObject@@@@QAAAAPAVhkpWorldObject@@H@Z");
//};

//public: int hkArrayBase<class hkpWorldObject *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkpWorldObject@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpWorldObject *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAVhkpWorldObject@@@@QAAXH@Z");
//};

//public: int hkArrayBase<class hkpWorldObject *>::indexOf(class hkpWorldObject *const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@PAVhkpWorldObject@@@@QBAHABQAVhkpWorldObject@@HH@Z");
//};

//public: void hkArrayBase<class hkpWorldObject *>::_pushBack(class hkMemoryAllocator &, class hkpWorldObject *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAVhkpWorldObject@@@@QAAXAAVhkMemoryAllocator@@ABQAVhkpWorldObject@@@Z");
//};

//public: hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::~hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkpWorldObject@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpWorldObject *>::~hkArrayBase<class hkpWorldObject *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkpWorldObject@@@@QAA@XZ");
//};

//public: int hkArrayBase<enum hkpPhantomType>::indexOf(enum hkpPhantomType const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@W4hkpPhantomType@@@@QBAHABW4hkpPhantomType@@HH@Z");
//};

//public: void hkArrayBase<enum hkpPhantomType>::_pushBack(class hkMemoryAllocator &, enum hkpPhantomType const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@W4hkpPhantomType@@@@QAAXAAVhkMemoryAllocator@@ABW4hkpPhantomType@@@Z");
//};

//class hkDisplayAABB * hkAllocateStack<class hkDisplayAABB>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@VhkDisplayAABB@@@@YAPAVhkDisplayAABB@@HPBD@Z");
//};

//void hkDeallocateStack<class hkDisplayAABB>(class hkDisplayAABB *)
//{
//    mangled_ppc("??$hkDeallocateStack@VhkDisplayAABB@@@@YAXPAVhkDisplayAABB@@@Z");
//};

//class hkDisplayGeometry ** hkAllocateStack<class hkDisplayGeometry *>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@PAVhkDisplayGeometry@@@@YAPAPAVhkDisplayGeometry@@HPBD@Z");
//};

//void hkDeallocateStack<class hkDisplayGeometry *>(class hkDisplayGeometry **)
//{
//    mangled_ppc("??$hkDeallocateStack@PAVhkDisplayGeometry@@@@YAXPAPAVhkDisplayGeometry@@@Z");
//};

//public: void hkArray<class hkpWorldObject *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkpWorldObject@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkpWorldObject *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkpWorldObject@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpWorldObject *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkpWorldObject@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkpWorldObject *>(class hkpWorldObject **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkpWorldObject@@@hkArrayUtil@@SAXPAPAVhkpWorldObject@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkpWorldObject *>(class hkpWorldObject **, int, class hkpWorldObject *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAVhkpWorldObject@@@hkArrayUtil@@SAXPAPAVhkpWorldObject@@HABQAV1@U?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<enum hkpPhantomType>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@W4hkpPhantomType@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::constructWithCopy<enum hkpPhantomType>(enum hkpPhantomType *, int, enum hkpPhantomType const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@W4hkpPhantomType@@@hkArrayUtil@@SAXPAW4hkpPhantomType@@HABW41@U?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<class hkpWorldObject *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkpWorldObject@@@@QAAXXZ");
//};

//[thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPhantomDisplayViewer@@OCA@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPhantomDisplayViewer@@O7AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPhantomDisplayViewer@@OCI@AAPAXI@Z");
//};

//[thunk]: protected: virtual void * hkpPhantomDisplayViewer::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpPhantomDisplayViewer@@OCM@AAPAXI@Z");
//};

//public: hkpUserShapePhantomTypeIdentifier::hkpUserShapePhantomTypeIdentifier(void)
//{
//    mangled_ppc("??0hkpUserShapePhantomTypeIdentifier@@QAA@XZ");
//};

//merged_83F48D58
//{
//    mangled_ppc("merged_83F48D58");
//};

//public: virtual hkpUserShapePhantomTypeIdentifier::~hkpUserShapePhantomTypeIdentifier(void)
//{
//    mangled_ppc("??1hkpUserShapePhantomTypeIdentifier@@UAA@XZ");
//};

//protected: hkSingleton<class hkpUserShapePhantomTypeIdentifier>::hkSingleton<class hkpUserShapePhantomTypeIdentifier>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkpUserShapePhantomTypeIdentifier@@@@IAA@XZ");
//};

//public: hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@W4hkpPhantomType@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<enum hkpPhantomType>::hkArrayBase<enum hkpPhantomType>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@W4hkpPhantomType@@@@QAA@XZ");
//};

//public: hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::~hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@W4hkpPhantomType@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<enum hkpPhantomType>::~hkArrayBase<enum hkpPhantomType>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@W4hkpPhantomType@@@@QAA@XZ");
//};

//public: void hkArray<enum hkpPhantomType, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@W4hkpPhantomType@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<enum hkpPhantomType>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@W4hkpPhantomType@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<enum hkpPhantomType>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@W4hkpPhantomType@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<enum hkpPhantomType>(enum hkpPhantomType *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@W4hkpPhantomType@@@hkArrayUtil@@SAXPAW4hkpPhantomType@@HU?$hkTraitBool@$0A@@@@Z");
//};

