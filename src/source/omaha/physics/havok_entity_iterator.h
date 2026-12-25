#pragma once
#ifndef __HAVOK_ENTITY_ITERATOR_H__
#define __HAVOK_ENTITY_ITERATOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpWorld;
class hkpEntity;

class c_havok_entity_iterator
{
public:
    enum e_iteration_type
    {
        _iteration_type_active_entities = 0,
        _iteration_type_inactive_entities,
        _iteration_type_all_entities,
        k_iteration_type_count
    };

    c_havok_entity_iterator(hkpWorld * world, e_iteration_type iteration_type);
    ~c_havok_entity_iterator(void);
    static void notify_entity_activation_change(void);
    void begin(void);
    void end(void);
    hkpEntity * get_entity(void);
    long get_object_index(void);
    bool next(void);

private:
    static short g_num_entity_iterators_in_use;

    bool m_iterating;
    bool m_active_islands_processed;
    int m_island_index;
    int m_entity_index;
    hkpWorld * m_world;
    e_iteration_type const m_iteration_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_ENTITY_ITERATOR_H__

