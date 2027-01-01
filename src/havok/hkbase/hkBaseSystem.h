#pragma once
#ifndef __HKBASESYSTEM_H__
#define __HKBASESYSTEM_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkResult.h"

template<typename T>
inline T & hkSingleton<T>::getInstance()
{
    return *s_instance;
}

/* ---------- constants */

/* ---------- definitions */

struct hkHardwareInfo
{
    int m_numThreads;
};

class hkMemoryRouter;

class hkDummySingleton : public hkReferencedObject, public hkSingleton<hkDummySingleton>
{
public:
    virtual void forceLinkage() {}
};

/* ---------- prototypes */

void hkGetHardwareInfo(hkHardwareInfo & info);

namespace hkBaseSystem
{
    void initSingletons();
    void quitSingletons();
    hkResult init(hkMemoryRouter * router, void (*report)(char const *, void *), void * context);
    hkResult initThread(hkMemoryRouter * router);
    hkResult quitThread();
    hkResult quit();
    hkBool isInitialized();
}


/* ---------- globals */


extern hkBool hkBaseSystemInitVerbose;
extern char const HK_PHYSICS_KEYCODE[];
extern char const HK_ANIMATION_KEYCODE[];
extern char const HK_BEHAVIOR_KEYCODE[];
extern char const HK_DESTRUCTION_KEYCODE[];
extern char const HK_CLOTH_KEYCODE[];
extern char const HK_AI_KEYCODE[];

/* ---------- public code */

#endif // __HKBASESYSTEM_H__

