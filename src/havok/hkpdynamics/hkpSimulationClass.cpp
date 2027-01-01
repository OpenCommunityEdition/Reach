#include "havok/hkpdynamics/hkpSimulationClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const FindContactsItems[] =
{
    { hkpSimulation::FIND_CONTACTS_DEFAULT, "FIND_CONTACTS_DEFAULT" },
    { hkpSimulation::FIND_CONTACTS_EXTRA, "FIND_CONTACTS_EXTRA" }
};

static hkInternalClassEnumItem const ResetCollisionInformationItems[] =
{
    { hkpSimulation::RESET_TOI, "RESET_TOI" },
    { hkpSimulation::RESET_TIM, "RESET_TIM" },
    { hkpSimulation::RESET_AABB, "RESET_AABB" },
    { hkpSimulation::RESET_ALL, "RESET_ALL" }
};

static hkInternalClassEnumItem const LastProcessingStepItems[] =
{
    { hkpSimulation::INTEGRATE, "INTEGRATE" },
    { hkpSimulation::COLLIDE, "COLLIDE" }
};

static hkInternalClassEnum const hkpSimulationEnums[] =
{
    { "FindContacts", FindContactsItems, 2, 0, 0 },
    { "ResetCollisionInformation", ResetCollisionInformationItems, 4, 0, 0 },
    { "LastProcessingStep", LastProcessingStepItems, 2, 0, 0 }
};

hkClassEnum const * hkpSimulationFindContactsEnum = reinterpret_cast<hkClassEnum const *>(&hkpSimulationEnums[0]);
hkClassEnum const * hkpSimulationResetCollisionInformationEnum = reinterpret_cast<hkClassEnum const *>(&hkpSimulationEnums[1]);
hkClassEnum const * hkpSimulationLastProcessingStepEnum = reinterpret_cast<hkClassEnum const *>(&hkpSimulationEnums[2]);

hkInternalClassMember const hkpSimulation::Members[] =
{
    { "determinismCheckFrameCounter", 0, 0, 8, 0, 0, 0, offsetof(hkpSimulation, m_determinismCheckFrameCounter), 0 },
    { "world", &hkpWorldClass, 0, 20, 25, 0, 0, offsetof(hkpSimulation, m_world), 0 },
    { "lastProcessingStep", 0, hkpSimulationLastProcessingStepEnum, 24, 4, 0, 0, offsetof(hkpSimulation, m_lastProcessingStep), 0 },
    { "currentTime", 0, 0, 11, 0, 0, 0, offsetof(hkpSimulation, m_currentTime), 0 },
    { "currentPsiTime", 0, 0, 11, 0, 0, 0, offsetof(hkpSimulation, m_currentPsiTime), 0 },
    { "physicsDeltaTime", 0, 0, 11, 0, 0, 0, offsetof(hkpSimulation, m_physicsDeltaTime), 0 },
    { "simulateUntilTime", 0, 0, 11, 0, 0, 0, offsetof(hkpSimulation, m_simulateUntilTime), 0 },
    { "frameMarkerPsiSnap", 0, 0, 11, 0, 0, 0, offsetof(hkpSimulation, m_frameMarkerPsiSnap), 0 },
    { "previousStepResult", 0, 0, 8, 0, 0, 0, offsetof(hkpSimulation, m_previousStepResult), 0 },
};

hkClass const hkpSimulationClass(
    "hkpSimulation", &hkReferencedObjectClass, sizeof(hkpSimulation), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpSimulationEnums), 3,
    reinterpret_cast<hkClassMember const *>(hkpSimulation::Members), 9,
    0, 0, 1, 0);

hkClass const & hkpSimulation::staticClass()
{
    return hkpSimulationClass;
}

void finishLoadedObjecthkpSimulation(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSimulation(flag);
}

void cleanupLoadedObjecthkpSimulation(void * object)
{
    static_cast<hkpSimulation *>(object)->~hkpSimulation();
}

void const * getVtablehkpSimulation()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSimulation)];
    } storage;
    new (storage.bytes) hkpSimulation(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSimulationTypeInfo("hkpSimulation", finishLoadedObjecthkpSimulation, cleanupLoadedObjecthkpSimulation, getVtablehkpSimulation());
