#pragma once
#ifndef __AI_SCRIPT_H__
#define __AI_SCRIPT_H__

enum
{
    _ai_index_squad = 1,
    _ai_index_squad_group = 2,
    _ai_index_actor = 3,
};

struct scenario;
struct squad_datum;

struct ai_index_squad_iterator
{
    unsigned char iterator[0x14];
    long squad_group_index;
    long squad_index;
    long next_squad_index;
    short task_index;
    short objective_index;
    bool unassigned;
};

extern void ai_index_to_string(long ai_index, scenario * scenario_ptr, char * buffer, long buffer_size);
extern long ai_index_actor_get_actor_index(long ai_index);
extern void ai_index_squad_iterator_new(long ai_index, ai_index_squad_iterator * iterator);
extern squad_datum * ai_index_squad_iterator_next(ai_index_squad_iterator * iterator);
extern void ai_scripting_migrate(long from_squad, long to_squad);

struct actor_datum;

struct ai_index_actor_iterator
{
    long actor_index;
    unsigned char m_data[0x44 - 0x04];
};

extern void ai_index_actor_iterator_new(long ai_index, ai_index_actor_iterator * iterator);
extern actor_datum * ai_index_actor_iterator_next(ai_index_actor_iterator * iterator);

#endif // __AI_SCRIPT_H__
