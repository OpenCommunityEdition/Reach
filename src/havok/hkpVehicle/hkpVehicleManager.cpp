/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkpVehicle\hkpVehicleManager.h"

#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkbase/hkStepInfo.h"

#define __FILE_HAVOK__ ".\\Manager\\hkpVehicleManager.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpVehicleManager::~hkpVehicleManager()
{
    int numVehicles = m_registeredVehicles.getSize();
    for (int i = 0; i < numVehicles; ++i)
    {
        m_registeredVehicles[i]->removeReference();
    }
}

void hkpVehicleManager::addVehicle(hkpVehicleInstance * vehicle)
{
#line 25
    HK_ASSERT2(0xa299bca0, m_registeredVehicles.indexOf( vehicle ) < 0, "Trying to register the same vehicle twice.");
    HK_ASSERT2(0xa299bca0, vehicle->getChassis()->isAddedToWorld(), "Trying to register a vehicle which isn't added to a world");
    if (vehicle->getWorld())
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Adding a vehicle instance to a manager when it is already added to a world as an action.";
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xa299bca1, buf, __FILE_HAVOK__, 28);
    }
    vehicle->addReference();
    m_registeredVehicles.pushBack(vehicle);
}

void hkpVehicleManager::removeVehicle(hkpVehicleInstance * vehicle)
{
    int index = m_registeredVehicles.indexOf(vehicle);
#line 36
    HK_ASSERT2(0xa299bca0, index >= 0, "Trying to remove a vehicle which is not registered in the manager.");
    m_registeredVehicles.removeAt(index);
    vehicle->removeReference();
}

void hkpVehicleManager::stepVehicles(hkStepInfo const & stepInfo)
{
    hkLocalArray<hkpVehicleWheelCollide::CollisionDetectionWheelOutput> wheelOutput(16);
    int numVehicles = m_registeredVehicles.getSize();
    for (int i = 0; i < numVehicles; ++i)
    {
        hkpVehicleInstance * vehicle = m_registeredVehicles[i];
        wheelOutput.setSize(vehicle->getNumWheels());
        vehicle->updateBeforeCollisionDetection();
        vehicle->m_wheelCollide->collideWheels(stepInfo.m_deltaTime, vehicle, wheelOutput.begin());
        vehicle->stepVehicleUsingWheelCollideOutput(stepInfo, wheelOutput.begin());
    }
}

void hkpVehicleManager::addToWorld(hkpWorld * world)
{
    int numVehicles = getNumVehicles();
    for (int i = 0; i < numVehicles; ++i)
    {
        getVehicle(i).addToWorld(world);
    }
}

void hkpVehicleManager::removeFromWorld()
{
    int numVehicles = getNumVehicles();
    for (int i = 0; i < numVehicles; ++i)
    {
        getVehicle(i).removeFromWorld();
    }
}

hkpVehicleInstance & hkpVehicleManager::getVehicle(int index)
{
    return *m_registeredVehicles[index];
}

int hkpVehicleManager::getNumVehicles() const
{
    return m_registeredVehicles.getSize();
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual hkpVehicleManager::~hkpVehicleManager(void);
// public: virtual void hkpVehicleManager::addVehicle(class hkpVehicleInstance *);
// public: virtual void hkpVehicleManager::removeVehicle(class hkpVehicleInstance *);
// public: virtual void hkpVehicleManager::stepVehicles(class hkStepInfo const &);
// public: void hkpVehicleManager::addToWorld(class hkpWorld *);
// public: void hkpVehicleManager::removeFromWorld(void);
// public: class hkpVehicleInstance & hkpVehicleManager::getVehicle(int);
// public: int hkpVehicleManager::getNumVehicles(void) const;
// public: void hkArray<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArrayBase<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>::_setSize(class hkMemoryAllocator &, int);
// public: void hkArrayBase<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>(struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput *, int, struct hkTraitBool<0>);

//public: virtual hkpVehicleManager::~hkpVehicleManager(void)
//{
//    mangled_ppc("??1hkpVehicleManager@@UAA@XZ");
//};

//public: virtual void hkpVehicleManager::addVehicle(class hkpVehicleInstance *)
//{
//    mangled_ppc("?addVehicle@hkpVehicleManager@@UAAXPAVhkpVehicleInstance@@@Z");
//};

//public: virtual void hkpVehicleManager::removeVehicle(class hkpVehicleInstance *)
//{
//    mangled_ppc("?removeVehicle@hkpVehicleManager@@UAAXPAVhkpVehicleInstance@@@Z");
//};

//public: virtual void hkpVehicleManager::stepVehicles(class hkStepInfo const &)
//{
//    mangled_ppc("?stepVehicles@hkpVehicleManager@@UAAXABVhkStepInfo@@@Z");
//};

//public: void hkpVehicleManager::addToWorld(class hkpWorld *)
//{
//    mangled_ppc("?addToWorld@hkpVehicleManager@@QAAXPAVhkpWorld@@@Z");
//};

//public: void hkpVehicleManager::removeFromWorld(void)
//{
//    mangled_ppc("?removeFromWorld@hkpVehicleManager@@QAAXXZ");
//};

//public: class hkpVehicleInstance & hkpVehicleManager::getVehicle(int)
//{
//    mangled_ppc("?getVehicle@hkpVehicleManager@@QAAAAVhkpVehicleInstance@@H@Z");
//};

//public: int hkpVehicleManager::getNumVehicles(void) const
//{
//    mangled_ppc("?getNumVehicles@hkpVehicleManager@@QBAHXZ");
//};

//public: void hkArray<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArrayBase<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput>(struct hkpVehicleWheelCollide::CollisionDetectionWheelOutput *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@@hkArrayUtil@@SAXPAUCollisionDetectionWheelOutput@hkpVehicleWheelCollide@@HU?$hkTraitBool@$0A@@@@Z");
//};

