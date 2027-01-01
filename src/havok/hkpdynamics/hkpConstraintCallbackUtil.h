#pragma once
#ifndef __HKPCONSTRAINTCALLBACKUTIL_H__
#define __HKPCONSTRAINTCALLBACKUTIL_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpConstraintInstance.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConstraintCallbackUtil
{
public:
    static void fireConstraintAdded(hkpConstraintInstance * constraint);
    static void fireConstraintRemoved(hkpConstraintInstance * constraint);
    static void fireConstraintDeleted(hkpConstraintInstance * constraint);
    static void fireConstraintBroken(hkpConstraintBrokenEvent const & event);
    static void fireConstraintRepaired(hkpConstraintRepairedEvent const & event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONSTRAINTCALLBACKUTIL_H__

