#pragma once
#ifndef __AI_SECTOR_STRUCTURES_H__
#define __AI_SECTOR_STRUCTURES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_hint_ref
{
public:
    short m_structure_index;
    short m_hint_index;

    bool valid(void) const;
    void clear(void);
    bool operator==(c_hint_ref const & other_ref) const
    {
        return m_structure_index == other_ref.m_structure_index
            && m_hint_index == other_ref.m_hint_index;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AI_SECTOR_STRUCTURES_H__

