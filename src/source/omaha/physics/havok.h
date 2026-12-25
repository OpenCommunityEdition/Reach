#pragma once
#ifndef __HAVOK_H__
#define __HAVOK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkContainerHeapAllocator;

template<typename t_type>
class hkArrayBase
{
public:
    t_type & operator[](int index);
    t_type const & operator[](int index) const;
    int getSize(void) const;

    t_type * m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename t_type, typename t_allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<t_type>
{
};

class hkpEntity;

class hkpSimulationIsland
{
public:
    hkArray<hkpEntity *> const & getEntities(void) const;
};

class hkpWorld
{
public:
    hkArray<hkpSimulationIsland *> const & getActiveSimulationIslands(void) const;
    hkArray<hkpSimulationIsland *> const & getInactiveSimulationIslands(void) const;
};

class hkpCollidable;

class hkpWorldObject
{
public:
    hkpCollidable const * getCollidable(void) const;
};

class hkpEntity : public hkpWorldObject
{
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_H__

