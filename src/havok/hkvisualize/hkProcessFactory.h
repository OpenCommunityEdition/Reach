#pragma once
#ifndef __HKPROCESSFACTORY_H__
#define __HKPROCESSFACTORY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"

class hkProcess;
class hkProcessContext;

class hkProcessFactory
{
public:
    typedef hkProcess * (*CreateFunction)(hkArray<hkProcessContext *> const & contexts);
    int registerProcess(char const * name, CreateFunction create);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPROCESSFACTORY_H__

