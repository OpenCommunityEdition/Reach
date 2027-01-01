#pragma once
#ifndef __HKPWORLDOPERATIONQUEUE_H__
#define __HKPWORLDOPERATIONQUEUE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

class hkpConstraintCollisionFilter;
class hkpConstraintInstance;

namespace hkWorldOperation
{
    enum Type { CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN = 35 };

    struct BaseOperation
    {
        explicit BaseOperation(Type type);
        Type m_type;
    };

    struct ConstraintCollisionFilterConstraintBroken : public BaseOperation
    {
        ConstraintCollisionFilterConstraintBroken()
            : BaseOperation(CONSTRAINT_COLLISION_FILTER_CONSTRAINT_BROKEN)
        {
        }

        hkpConstraintCollisionFilter * m_filter;
        hkpConstraintInstance * m_constraint;
        hkBool m_broken;
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPWORLDOPERATIONQUEUE_H__

