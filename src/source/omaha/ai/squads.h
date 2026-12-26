#pragma once
#ifndef __SQUADS_H__
#define __SQUADS_H__

struct squad_datum
{
    unsigned char pad_00[0x20];
    short alive_actor_count;
    unsigned char pad_22[0x2A - 0x22];
    short m_unknown_2A;
    short m_unknown_2C;
    unsigned char pad_2E[0x94 - 0x2E];
    short m_unknown_94;
    unsigned char pad_96[0xB0 - 0x96];
    long fire_team_index;
    long next_fire_team_squad_index;
    unsigned char pad_B8[0xEC - 0xB8];
};

struct squad_group_datum
{
    unsigned short identifier;
    short highest_combat_status;
    long first_group_child_index;
    long first_leaf_child_index;
    long next_sibling_index;
    long parent_index;
    bool active;
    bool placed;
    bool enemy_visible;
    short current_count;
    short original_vitality;
    short prebattle_living_count;
    short current_in_combat_count;
    float current_strength_fraction;
};

struct squad_actor_iterator
{
    long squad_index;
    long current_actor_index;
    long next_actor_index;
    bool living_only;
};

struct squad_create_options
{
    long squad_template_index;
    short initial_objective_index;
    short initial_task_index;
    short initial_state;
    short flags;
    bool unknown_0C;
};

struct scenario;
struct s_squad_definition;
struct s_spawn_point_definition;

extern void squad_new(s_squad_definition const * squad);
extern void spawn_point_new(s_spawn_point_definition * spawn_point);
extern long squad_get_by_name(scenario const * scenario_ptr, char const * name);

extern __declspec(thread) struct s_data_array * squad_data;

extern bool squad_datum_available_to_current_thread(void);
extern void squad_clear_create_options(squad_create_options * options);
extern void squad_create(long squad_index, squad_create_options const * options);
extern bool squad_activate(long squad_index);
extern void squad_actor_iterator_new(squad_actor_iterator * iterator, long squad_index, bool living_only);
extern struct actor_datum * squad_actor_iterator_next(squad_actor_iterator * iterator);
extern long squad_get_fireteam_index(long squad_index);
extern bool squad_set_objective(long squad_index, short objective_index, short task_index, bool unknown);

#endif // __SQUADS_H__
