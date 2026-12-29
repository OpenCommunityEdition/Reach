#pragma once
#ifndef __CLUMP_H__
#define __CLUMP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct actor_datum;

struct clump_actor_iterator
{
    long actor_index;
    long next_actor_index;
};

struct clump_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x10C - 0x02];
};

#define clump_dialogue_state_get(clump) (*reinterpret_cast<enum e_dialogue_state const *>((clump)->pad_02 + (0x58 - 0x02)))

struct actor_prop_ref_iterator
{
    long prop_ref_index;
    long next_prop_ref_index;
};

/* ---------- prototypes */

extern void clump_actor_iterator_new(clump_actor_iterator * iterator, long clump_index);
extern void clump_actor_iterator_new(clump_actor_iterator * iterator, clump_datum const * clump);
extern actor_datum * clump_actor_iterator_next(clump_actor_iterator * iterator);

extern void actor_prop_ref_iterator_new(actor_prop_ref_iterator * iterator, long actor_index);
extern struct prop_ref_datum * actor_prop_ref_iterator_next(actor_prop_ref_iterator * iterator);

/* ---------- globals */

extern __declspec(thread) struct s_data_array * clump_data;

/* ---------- public code */

#endif // __CLUMP_H__

