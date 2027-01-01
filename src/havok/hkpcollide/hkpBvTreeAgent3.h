#pragma once
#ifndef __HKPBVTREEAGENT3_H__
#define __HKPBVTREEAGENT3_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeContainer.h"

class hkpCdBody;
namespace hkBvTreeAgent3
{
    hkpShapeContainer const * getShapeContainerFrom(hkpCdBody const * parent, hkpShapeBuffer & buffer);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPBVTREEAGENT3_H__

