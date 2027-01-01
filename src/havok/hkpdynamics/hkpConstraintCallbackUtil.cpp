/* ---------- headers */

#include "havok/hkbase/hkMonitorStream.h"

#include "havok\hkpdynamics\hkpConstraintCallbackUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void cleanupNullPointers(hkSmallArray<void *> & listeners)
{
    for (int i = listeners.getSize() - 1; i >= 0; --i)
    {
        if (!listeners[i])
            listeners.removeAtAndCopy(i);
    }
}

void hkpConstraintCallbackUtil::fireConstraintAdded(hkpConstraintInstance * constraint)
{
    hkSmallArray<hkpConstraintListener *> & callbacks = constraint->m_listeners;
    for (int i = callbacks.getSize() - 1; i >= 0; --i)
    {
        if (callbacks[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconAddCb");
            callbacks[i]->constraintAddedCallback(constraint);
        }
    }
    hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(callbacks);
    cleanupNullPointers(listeners);
}

void hkpConstraintCallbackUtil::fireConstraintRemoved(hkpConstraintInstance * constraint)
{
    hkSmallArray<hkpConstraintListener *> & callbacks = constraint->m_listeners;
    for (int i = callbacks.getSize() - 1; i >= 0; --i)
    {
        if (callbacks[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconRemCb");
            callbacks[i]->constraintRemovedCallback(constraint);
        }
    }
    hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(callbacks);
    cleanupNullPointers(listeners);
}

void hkpConstraintCallbackUtil::fireConstraintDeleted(hkpConstraintInstance * constraint)
{
    hkSmallArray<hkpConstraintListener *> & callbacks = constraint->m_listeners;
    for (int i = callbacks.getSize() - 1; i >= 0; --i)
    {
        if (callbacks[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconDeletedCb");
            callbacks[i]->constraintDeletedCallback(constraint);
        }
    }
    hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(callbacks);
    cleanupNullPointers(listeners);
}

void hkpConstraintCallbackUtil::fireConstraintBroken(hkpConstraintBrokenEvent const & event)
{
    hkSmallArray<hkpConstraintListener *> & callbacks = event.m_constraintInstance->m_listeners;
    for (int i = callbacks.getSize() - 1; i >= 0; --i)
    {
        if (callbacks[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconBrokenCb");
            callbacks[i]->constraintBreakingCallback(event);
        }
    }
    hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(callbacks);
    cleanupNullPointers(listeners);
}

void hkpConstraintCallbackUtil::fireConstraintRepaired(hkpConstraintRepairedEvent const & event)
{
    hkSmallArray<hkpConstraintListener *> & callbacks = event.m_constraintInstance->m_listeners;
    for (int i = callbacks.getSize() - 1; i >= 0; --i)
    {
        if (callbacks[i])
        {
            hkTimeFunctionHelper timer;
            HK_MONITOR_TIMER("TtconRepairedCb");
            callbacks[i]->constraintRepairedCallback(event);
        }
    }
    hkSmallArray<void *> & listeners = reinterpret_cast<hkSmallArray<void *> &>(callbacks);
    cleanupNullPointers(listeners);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpConstraintCallbackUtil::fireConstraintAdded(class hkpConstraintInstance *);
// void cleanupNullPointers(class hkSmallArray<void *> &);
// public: static void hkpConstraintCallbackUtil::fireConstraintRemoved(class hkpConstraintInstance *);
// public: static void hkpConstraintCallbackUtil::fireConstraintDeleted(class hkpConstraintInstance *);
// public: static void hkpConstraintCallbackUtil::fireConstraintBroken(struct hkpConstraintBrokenEvent const &);
// public: static void hkpConstraintCallbackUtil::fireConstraintRepaired(struct hkpConstraintRepairedEvent const &);

//public: static void hkpConstraintCallbackUtil::fireConstraintAdded(class hkpConstraintInstance *)
//{
//    mangled_ppc("?fireConstraintAdded@hkpConstraintCallbackUtil@@SAXPAVhkpConstraintInstance@@@Z");
//};

//void cleanupNullPointers(class hkSmallArray<void *> &)
//{
//    mangled_ppc("?cleanupNullPointers@@YAXAAV?$hkSmallArray@PAX@@@Z");
//};

//public: static void hkpConstraintCallbackUtil::fireConstraintRemoved(class hkpConstraintInstance *)
//{
//    mangled_ppc("?fireConstraintRemoved@hkpConstraintCallbackUtil@@SAXPAVhkpConstraintInstance@@@Z");
//};

//public: static void hkpConstraintCallbackUtil::fireConstraintDeleted(class hkpConstraintInstance *)
//{
//    mangled_ppc("?fireConstraintDeleted@hkpConstraintCallbackUtil@@SAXPAVhkpConstraintInstance@@@Z");
//};

//public: static void hkpConstraintCallbackUtil::fireConstraintBroken(struct hkpConstraintBrokenEvent const &)
//{
//    mangled_ppc("?fireConstraintBroken@hkpConstraintCallbackUtil@@SAXABUhkpConstraintBrokenEvent@@@Z");
//};

//public: static void hkpConstraintCallbackUtil::fireConstraintRepaired(struct hkpConstraintRepairedEvent const &)
//{
//    mangled_ppc("?fireConstraintRepaired@hkpConstraintCallbackUtil@@SAXABUhkpConstraintRepairedEvent@@@Z");
//};

