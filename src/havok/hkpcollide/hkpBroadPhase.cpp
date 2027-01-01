/* ---------- headers */

#include "havok\hkpcollide\hkpBroadPhase.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

hkpBroadPhase::hkpBroadPhase()
    : m_criticalSection(HK_NULL)
{
    m_multiThreadCheck.disableChecks();
}

void hkpBroadPhase::enableMultiThreading(int spinCount)
{
    if (!m_criticalSection)
    {
        m_criticalSection = new hkCriticalSection(spinCount);
        m_multiThreadCheck.enableChecks();
    }
}

hkpBroadPhase::~hkpBroadPhase()
{
    if (m_criticalSection)
    {
        delete m_criticalSection;
        m_criticalSection = HK_NULL;
    }
}

void hkpBroadPhase::lockImplementation()
{
    m_criticalSection->enter();
    markForWrite();
}

void hkpBroadPhase::unlockImplementation()
{
    unmarkForWrite();
    m_criticalSection->leave();
}

void hkpBroadPhase::checkDeterminism()
{
    // Concrete broad phases can validate their own spatial ordering.
}

/* ---------- reverse engineering */

// const hkpBroadPhase::`RTTI Complete Object Locator'; // "??_R4hkpBroadPhase@@6B@"

// public: hkpBroadPhase::hkpBroadPhase(void);
// public: void hkpBroadPhase::enableMultiThreading(int);
// public: virtual hkpBroadPhase::~hkpBroadPhase(void);
// protected: void hkpBroadPhase::lockImplementation(void);
// protected: void hkpBroadPhase::unlockImplementation(void);
// public: virtual void hkpBroadPhase::checkDeterminism(void);
// merged_83FD9D78;
// public: void hkpBroadPhase::markForWrite(void);
// public: void hkpBroadPhase::unmarkForWrite(void);

//public: hkpBroadPhase::hkpBroadPhase(void)
//{
//    mangled_ppc("??0hkpBroadPhase@@QAA@XZ");
//};

//public: void hkpBroadPhase::enableMultiThreading(int)
//{
//    mangled_ppc("?enableMultiThreading@hkpBroadPhase@@QAAXH@Z");
//};

//public: virtual hkpBroadPhase::~hkpBroadPhase(void)
//{
//    mangled_ppc("??1hkpBroadPhase@@UAA@XZ");
//};

//protected: void hkpBroadPhase::lockImplementation(void)
//{
//    mangled_ppc("?lockImplementation@hkpBroadPhase@@IAAXXZ");
//};

//protected: void hkpBroadPhase::unlockImplementation(void)
//{
//    mangled_ppc("?unlockImplementation@hkpBroadPhase@@IAAXXZ");
//};

//public: virtual void hkpBroadPhase::checkDeterminism(void)
//{
//    mangled_ppc("?checkDeterminism@hkpBroadPhase@@UAAXXZ");
//};

//merged_83FD9D78
//{
//    mangled_ppc("merged_83FD9D78");
//};

//public: void hkpBroadPhase::markForWrite(void)
//{
//    mangled_ppc("?markForWrite@hkpBroadPhase@@QAAXXZ");
//};

//public: void hkpBroadPhase::unmarkForWrite(void)
//{
//    mangled_ppc("?unmarkForWrite@hkpBroadPhase@@QAAXXZ");
//};

