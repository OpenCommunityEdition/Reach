#pragma once
#ifndef __HKPLINKEDCOLLIDABLE_H__
#define __HKPLINKEDCOLLIDABLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkMemoryRouter.h"

struct hkpAgentNnEntry;

class hkpLinkedCollidable : public hkpCollidable
{
public:
    struct CollisionEntry
    {
        hkpAgentNnEntry * m_agentEntry;
        hkpLinkedCollidable * m_partner;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpLinkedCollidable) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpLinkedCollidable)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/Nn/hkpLinkedCollidable.h", 30))
        {
            __debugbreak();
        }
        return storage;
    }

    static void operator delete(void * object)
    {
        if (object)
        {
            hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkpLinkedCollidable));
        }
    }

    hkpLinkedCollidable(hkpShape const * shape, hkMotionState const * motion, int type);
    explicit hkpLinkedCollidable(hkFinishLoadedObjectFlag flag)
        : hkpCollidable(flag)
    {
    }

    hkArray<CollisionEntry> & getCollisionEntriesNonDeterministic();
    hkArray<CollisionEntry> const & getCollisionEntriesNonDeterministic() const;
    void getCollisionEntriesSorted(hkArray<CollisionEntry> & entries) const;
    hkArray<CollisionEntry> const & getCollisionEntriesDeterministicUnchecked() const;
    hkArray<CollisionEntry> & getCollisionEntriesDeterministicUnchecked();
    void sortEntries();

    hkArray<CollisionEntry> m_collisionEntries;
};

template<>
struct hkIsPodType<hkpLinkedCollidable::CollisionEntry> : public hkTraitBool<false>
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPLINKEDCOLLIDABLE_H__

