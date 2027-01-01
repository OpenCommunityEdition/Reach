#pragma once
#ifndef __HKPENTITYAABBUTIL_H__
#define __HKPENTITYAABBUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkpCollisionInput;
class hkpEntity;

class hkpEntityAabbUtil
{
public:
    static void entityBatchRecalcAabb(hkpCollisionInput const * input, hkpEntity * const * entities, int numEntities);
    static void entityBatchInvalidateAabb(hkpEntity * const * entities, int numEntities);
};

class hkValueIndexPair
{
public:
    bool operator<(hkValueIndexPair const & other) const
    {
        return m_value < other.m_value;
    }

    unsigned int m_value;
    int m_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPENTITYAABBUTIL_H__

