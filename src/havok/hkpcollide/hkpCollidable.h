#pragma once
#ifndef __HKPCOLLIDABLE_H__
#define __HKPCOLLIDABLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdBodyClass.h"

class hkpCollidable : public hkpCdBody
{
public:
    void * getOwner() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDABLE_H__

