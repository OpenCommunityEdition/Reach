#pragma once
#ifndef __HKMEMORYROUTER_H__
#define __HKMEMORYROUTER_H__

/* ---------- headers */

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

class hkMemoryRouter
{
public:
    static hkMemoryRouter & getInstance();
    hkMemoryAllocator & heap();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYROUTER_H__

