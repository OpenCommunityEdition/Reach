/* ---------- headers */

#include "havok\hkpVehicle\hkpRejectChassisListener.h"
#include "havok/hkpcollide/hkpCollidable.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpRejectChassisListener::~hkpRejectChassisListener()
{
    if (m_chassis)
    {
    }
}

void hkpRejectChassisListener::collidableAddedCallback(hkpCollidableAddedEvent const & event)
{
    if (event.m_collidable == m_chassis || event.m_collidable->getType() != 1)
    {
        event.m_collidableAccept = HK_COLLIDABLE_REJECT;
    }
}

void hkpRejectChassisListener::collidableRemovedCallback(hkpCollidableRemovedEvent const &)
{
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual hkpRejectChassisListener::~hkpRejectChassisListener(void);
// public: virtual void hkpRejectChassisListener::collidableAddedCallback(struct hkpCollidableAddedEvent const &);
// public: virtual void hkpRejectChassisListener::collidableRemovedCallback(struct hkpCollidableRemovedEvent const &);

//public: virtual hkpRejectChassisListener::~hkpRejectChassisListener(void)
//{
//    mangled_ppc("??1hkpRejectChassisListener@@UAA@XZ");
//};

//public: virtual void hkpRejectChassisListener::collidableAddedCallback(struct hkpCollidableAddedEvent const &)
//{
//    mangled_ppc("?collidableAddedCallback@hkpRejectChassisListener@@UAAXABUhkpCollidableAddedEvent@@@Z");
//};

//public: virtual void hkpRejectChassisListener::collidableRemovedCallback(struct hkpCollidableRemovedEvent const &)
//{
//    mangled_ppc("?collidableRemovedCallback@hkpRejectChassisListener@@UAAXABUhkpCollidableRemovedEvent@@@Z");
//};
