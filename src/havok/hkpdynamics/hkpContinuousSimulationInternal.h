#pragma once
#ifndef __HKPCONTINUOUSSIMULATIONINTERNAL_H__
#define __HKPCONTINUOUSSIMULATIONINTERNAL_H__

#ifdef HK_CONTINUOUS_SIMULATION_INTERNAL

#include "havok/hkbase/hkAlgorithm.h"

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T & a, T & b)
    {
        T tmp = a;
        a = b;
        b = tmp;
    }
}

struct hkpAgentNnEntry;
class hkpSimulationIsland;

namespace
{
    struct EntryAndIsland
    {
        hkpAgentNnEntry * m_entry;
        hkpSimulationIsland * m_island;
    };
}

template<typename T>
inline T hkSelectOther(T a, T b, T c)
{
    return reinterpret_cast<T>(reinterpret_cast<unsigned long>(a) ^ reinterpret_cast<unsigned long>(b) ^ reinterpret_cast<unsigned long>(c));
}

enum hkpToiEntityState
{
    HK_TOI_ENTITY_STATE_UNVISITED = 0,
    HK_TOI_ENTITY_STATE_TRANSFORM_UPDATED = 1,
    HK_TOI_ENTITY_STATE_TOUCHED = 2,
    HK_TOI_ENTITY_STATE_PENDING_FLAG = 4,
    HK_TOI_ENTITY_STATE_MANIFOLD_UPDATED = 8,
    HK_TOI_ENTITY_STATE_ACTIVE = 16
};

#endif // HK_CONTINUOUS_SIMULATION_INTERNAL

#endif // __HKPCONTINUOUSSIMULATIONINTERNAL_H__
