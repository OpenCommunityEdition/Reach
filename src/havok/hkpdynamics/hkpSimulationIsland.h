#pragma once
#ifndef __HKPSIMULATIONISLAND_H__
#define __HKPSIMULATIONISLAND_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"

class hkpEntity;

class hkpWorld;

class hkpConstraintInfo
{
public:
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpConstraintOwner : public hkReferencedObject
{
public:
    hkpConstraintInfo m_constraintInfo;
};

class hkpSimulationIsland
    : public hkpConstraintOwner
{
public:
    hkArray<hkpEntity *> const & getEntities() const;

    hkpWorld * m_world;
    int m_numConstraints;
    hkUint16 m_storageIndex;
    hkUint16 m_dirtyListIndex;
    hkUint8 m_splitCheckFrameCounter;
    hkUint8 m_splitCheckRequested : 2;
    hkUint8 m_isSparse : 2;
    hkUint8 m_actionListCleanupNeeded : 2;
    hkUint8 m_allowIslandLocking : 2;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMULATIONISLAND_H__

