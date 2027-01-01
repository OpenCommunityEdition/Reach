#pragma once
#ifndef __HKVERSIONUTIL_H__
#define __HKVERSIONUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

class hkClass;

namespace hkVersionUtil
{
    void recomputeClassMemberOffsets(hkClass * const * classes, int classVersion);
}

/* ---------- globals */

/* ---------- public code */

#endif // __HKVERSIONUTIL_H__

