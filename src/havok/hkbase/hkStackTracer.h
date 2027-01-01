#pragma once
#ifndef __HKSTACKTRACER_H__
#define __HKSTACKTRACER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkSingleton.h"

class hkStackTracer : public hkReferencedObject, public hkSingleton<hkStackTracer>
{
public:
    static hkStackTracer * create();
    int getStackTrace(unsigned long * trace, int maxTrace);
    void dumpStackTrace(unsigned long const * trace, int count, void (*output)(char const *, void *), void * context) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTACKTRACER_H__

