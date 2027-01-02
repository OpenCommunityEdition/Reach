#pragma once
#ifndef __HKPMOPPUTILITY_H__
#define __HKPMOPPUTILITY_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpMoppCompilerInput.h"
#include "havok/hkpinternal/hkpMoppCode.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeContainer;
class hkpMoppMediator;

class hkpMoppUtility
{
public:
    static hkpMoppCode * buildCode(
        hkpShapeContainer const * shapeContainer,
        hkpMoppCompilerInput const & req,
        hkArray<hkpMoppCodeReindexedTerminal> * reindexInfoOut = HK_NULL);

protected:
    static hkpMoppCode * buildCodeInternal(
        hkpMoppMediator & mediator,
        hkpShapeContainer const * shapeContainer,
        hkpMoppCompilerInput const & moppInput,
        hkArray<hkpMoppCodeReindexedTerminal> * reindexInfo);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPUTILITY_H__

