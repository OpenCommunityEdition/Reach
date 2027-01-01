/* ---------- headers */
#include <xtl.h>
#include <ppcintrinsics.h>
#include "havok/hkbase/hkSingletonInline.h"
#include "havok\hkbase\hkSystemClock.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */
hkReferencedObject * hkSystemClockcreate();


/* ---------- globals */
template<> hkSystemClock * hkSingleton<hkSystemClock>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkSystemClock(
    "hkSystemClock", hkSystemClockcreate, reinterpret_cast<void **>(&hkSingleton<hkSystemClock>::s_instance));


/* ---------- public code */
hkReferencedObject * hkSystemClockcreate()
{
    return new hkWindowsSystemClock();
}

hkSystemClock::hkSystemClock()
{
}

unsigned __int64 hkWindowsSystemClock::getTickCounter()
{
    unsigned __int64 ticks = __mftb();
    return ticks;
}

unsigned __int64 hkWindowsSystemClock::getTicksPerSecond()
{
    static unsigned __int64 freq = 0;
    if (freq == 0)
    {
        double minRatio = 1000000.0;
        LARGE_INTEGER startCount, counterFinish;
        unsigned __int64 tickStart, endTicks;
        for (int i = 0; i < 10; ++i)
        {
            tickStart = getTickCounter();
            QueryPerformanceCounter(&startCount);

            // Use a fixed workload between the two counter samples.
            volatile unsigned int v = 1;
            for (int j = 0; j < 5000; ++j)
            {
                v += v * v;
            }

            endTicks = getTickCounter();
            QueryPerformanceCounter(&counterFinish);
            QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER *>(&freq));

            unsigned __int64 countDelta = endTicks - tickStart;
            unsigned __int64 elapsedTime = counterFinish.QuadPart - startCount.QuadPart;
            double scale = double(countDelta) / double(elapsedTime);
            if (scale < minRatio)
            {
                minRatio = scale;
            }
        }
        freq = static_cast<__int64>(minRatio * double(freq));
    }
    return freq;
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkWindowsSystemClock::`RTTI Complete Object Locator'; // "??_R4hkWindowsSystemClock@@6B@"
// hkWindowsSystemClock::`RTTI Class Hierarchy Descriptor'; // "??_R3hkWindowsSystemClock@@8"
// hkWindowsSystemClock::`RTTI Base Class Array'; // "??_R2hkWindowsSystemClock@@8"
// hkWindowsSystemClock::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkWindowsSystemClock@@8"
// hkSystemClock::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSystemClock@@8"
// hkSystemClock::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSystemClock@@8"
// hkSystemClock::`RTTI Base Class Array'; // "??_R2hkSystemClock@@8"
// hkSingleton<class hkSystemClock>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkSystemClock@@@@8"
// hkSingleton<class hkSystemClock>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkSystemClock@@@@8"
// hkSingleton<class hkSystemClock>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkSystemClock@@@@8"
// hkSingleton<class hkSystemClock>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkSystemClock@@@@8"
// const hkSystemClock::`RTTI Complete Object Locator'; // "??_R4hkSystemClock@@6B@"
// class hkWindowsSystemClock::`RTTI Type Descriptor'; // "??_R0?AVhkWindowsSystemClock@@@8"
// class hkSystemClock::`RTTI Type Descriptor'; // "??_R0?AVhkSystemClock@@@8"
// class hkSingleton<class hkSystemClock>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkSystemClock@@@@@8"
// public: static class hkSystemClock *hkSingleton<class hkSystemClock>::s_instance; // "?s_instance@?$hkSingleton@VhkSystemClock@@@@2PAVhkSystemClock@@A"
// unsigned __int64`public: virtual unsigned __int64 __cdecl hkWindowsSystemClock::getTicksPerSecond(void)'::`2'::freq; // "?freq@?1??getTicksPerSecond@hkWindowsSystemClock@@UAA_KXZ@4_KA"

// class hkReferencedObject * hkSystemClockcreate(void);
// public: hkWindowsSystemClock::hkWindowsSystemClock(void);
// public: virtual unsigned __int64 hkWindowsSystemClock::getTickCounter(void);
// public: virtual unsigned __int64 hkWindowsSystemClock::getTicksPerSecond(void);
// merged_84C9A198;
// public: hkSystemClock::hkSystemClock(void);
// public: virtual hkWindowsSystemClock::~hkWindowsSystemClock(void);
// public: virtual hkSystemClock::~hkSystemClock(void);
// merged_84C9A278;
// protected: hkSingleton<class hkSystemClock>::hkSingleton<class hkSystemClock>(void);

//class hkReferencedObject * hkSystemClockcreate(void)
//{
//    mangled_ppc("?hkSystemClockcreate@@YAPAVhkReferencedObject@@XZ");
//};

//public: hkWindowsSystemClock::hkWindowsSystemClock(void)
//{
//    mangled_ppc("??0hkWindowsSystemClock@@QAA@XZ");
//};

//public: virtual unsigned __int64 hkWindowsSystemClock::getTickCounter(void)
//{
//    mangled_ppc("?getTickCounter@hkWindowsSystemClock@@UAA_KXZ");
//};

//public: virtual unsigned __int64 hkWindowsSystemClock::getTicksPerSecond(void)
//{
//    mangled_ppc("?getTicksPerSecond@hkWindowsSystemClock@@UAA_KXZ");
//};

//merged_84C9A198
//{
//    mangled_ppc("merged_84C9A198");
//};

//public: hkSystemClock::hkSystemClock(void)
//{
//    mangled_ppc("??0hkSystemClock@@QAA@XZ");
//};

//public: virtual hkWindowsSystemClock::~hkWindowsSystemClock(void)
//{
//    mangled_ppc("??1hkWindowsSystemClock@@UAA@XZ");
//};

//public: virtual hkSystemClock::~hkSystemClock(void)
//{
//    mangled_ppc("??1hkSystemClock@@UAA@XZ");
//};

//merged_84C9A278
//{
//    mangled_ppc("merged_84C9A278");
//};

//protected: hkSingleton<class hkSystemClock>::hkSingleton<class hkSystemClock>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkSystemClock@@@@IAA@XZ");
//};

