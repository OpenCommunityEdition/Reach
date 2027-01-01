/* ---------- headers */

#include "havok\hkpcollide\hkpCollisionAgent.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkError.h"

void hkpCollisionAgent::invalidateTim(hkpCollisionInput const &)
{
    // The base agent holds no cached time of impact.
}

void hkpCollisionAgent::warpTime(float, float, hkpCollisionInput const &)
{
    // Agents that track simulation time override this callback.
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\hkpCollisionAgent.cpp"
#line 23
void hkpCollisionAgent::removePoint(unsigned short)
{
    HK_ASSERT2(0xf021f734, 0, "Internal Warning: Not implemented");
}

void hkpCollisionAgent::commitPotential(unsigned short)
{
    HK_ASSERT2(0xf021f735, 0, "Internal Warning: Not implemented");
}

void hkpCollisionAgent::createZombie(unsigned short)
{
    HK_ASSERT2(0xf021f736, 0, "Internal Warning: Not implemented");
}

/* ---------- reverse engineering */

// public: virtual void hkpCollisionAgent::invalidateTim(struct hkpCollisionInput const &);
// public: virtual void hkpCollisionAgent::warpTime(float, float, struct hkpCollisionInput const &);
// public: virtual void hkpCollisionAgent::removePoint(unsigned short);
// public: virtual void hkpCollisionAgent::commitPotential(unsigned short);
// public: virtual void hkpCollisionAgent::createZombie(unsigned short);

//public: virtual void hkpCollisionAgent::invalidateTim(struct hkpCollisionInput const &)
//{
//    mangled_ppc("?invalidateTim@hkpCollisionAgent@@UAAXABUhkpCollisionInput@@@Z");
//};

//public: virtual void hkpCollisionAgent::warpTime(float, float, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?warpTime@hkpCollisionAgent@@UAAXMMABUhkpCollisionInput@@@Z");
//};

//public: virtual void hkpCollisionAgent::removePoint(unsigned short)
//{
//    mangled_ppc("?removePoint@hkpCollisionAgent@@UAAXG@Z");
//};

//public: virtual void hkpCollisionAgent::commitPotential(unsigned short)
//{
//    mangled_ppc("?commitPotential@hkpCollisionAgent@@UAAXG@Z");
//};

//public: virtual void hkpCollisionAgent::createZombie(unsigned short)
//{
//    mangled_ppc("?createZombie@hkpCollisionAgent@@UAAXG@Z");
//};

