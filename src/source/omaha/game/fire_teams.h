#pragma once
#ifndef __FIRE_TEAMS_H__
#define __FIRE_TEAMS_H__

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\ai\squads.h"
#include "omaha\memory\static_arrays.h"

enum
{
    k_maximum_fire_teams = 16,
};

enum e_fireteam_member_state_type
{
    _fireteam_member_state_none = 0,
    _fireteam_member_state_1 = 1,
    _fireteam_member_state_2 = 2,
    _fireteam_member_state_3 = 3,
    _fireteam_member_state_dead = 4,
    k_fireteam_member_state_count = 5,
};

struct s_fire_team_ai_member
{
    void clear(void);

    long unit_index;
    long actor_index;
    long state_time;
    c_enum<e_fireteam_member_state_type, unsigned short, 0, k_fireteam_member_state_count> member_state;
};

struct fire_team_directive
{
    void clear(void);

    c_enum<e_directive_types, unsigned short, 0, k_directive_type_count> type;
    long start_time;
    long object_index;
    long ai_directive_index;
};

struct fire_team_directive_data
{
    long target_object_index;
    long m_unknown_04;
    union
    {
    unsigned char m_unknown_08[4];
        long interact_mode;
        short seat_index;
    };
};

struct fire_team_datum
{
    short m_identifier;
    short m_unknown_02;
    long first_squad_index;
    short first_ai_player_state_index;
    short actor_max;
    long m_unknown_0C;
    long m_unknown_10;
    long pending_directive_unit;
    long current_directive_unit;
    long regroup_stimulus_index;
    long next_directive_target_object_index;
    float max_squad_absorb_distance;
    s_fire_team_ai_member ai_members[8];
    long ai_member_count;
    fire_team_directive directive;
    fire_team_directive pending_directive;
    long pending_directive_start_time;
    bool regroup_directive_active;
};

extern __declspec(thread) struct s_data_array * fire_team_data;

struct fire_team_iterator
{
    c_data_iterator<fire_team_datum> iterator;
    long index;
};

struct fire_team_squad_iterator
{
    long fire_team_index;
    long current_squad_index;
    long next_squad_index;
};

struct fire_team_actor_iterator
{
    long fire_team_index;
    long actor_index;
    fire_team_squad_iterator squad_iterator;
    squad_actor_iterator actor_iterator;
};

struct fire_team_ai_member_iterator
{
    long fire_team_index;
    short index;
};

struct fire_team_player_iterator
{
    long fire_team_index;
    short current_player_state_index;
    short next_player_state_index;
};

extern void fire_teams_initialize(void);
extern void fire_teams_dispose(void);
extern void fire_teams_initialize_for_new_map(void);
extern void fire_teams_dispose_from_old_map(void);
extern void fire_teams_handle_deleted_actor(long actor_index);
extern void fire_team_handle_removed_actor(long fire_team_index, long actor_index);
extern void fire_teams_handle_deleted_object(long object_index);
extern void fire_teams_handle_deleted_player(long player_index);
extern void fire_teams_handle_killed_player(long player_index);
extern void fire_team_notify_actor_joined(long fire_team_index, long actor_index);
extern void fire_team_notify_actor_damaged(long fire_team_index, long actor_index, float damage, long attacker_unit_index);
extern void fire_team_notify_actor_died(long fire_team_index, long actor_index);
extern void data_mine_insert_fireteam_member_death(long fire_team_index, long actor_index);
extern void fire_team_remove_ai_member(long fire_team_index, long ai_member_index);
extern long fire_team_find_ai_member(long fire_team_index, long actor_index);
extern void fire_team_deactivate_regroup_directive(long fire_team_index, bool dialogue);
extern void fire_teams_reset(void);
extern void fire_teams_update(void);
extern void fire_team_update_ai_member_list(long fire_team_index);
extern long fire_team_new(void);
extern void fire_team_delete(long fire_team_index);
extern bool fire_team_datum_available_to_current_thread(void);
extern long fire_team_get_pending_directive_selected_member_unit_index(long fire_team_index);
extern bool fire_team_contains_alive_actors(long fire_team_index);
extern short fire_team_get_alive_actor_count(long fire_team_index);
extern short fire_team_get_total_actor_count(long fire_team_index);
extern long fire_team_get_actor_max(long fire_team_index);
extern bool fire_team_is_full(long fire_team_index);
extern float fire_team_get_max_squad_absorb_distance(long fire_team_index);
extern bool fire_team_attach_squad(long fire_team_index, long squad_index);
extern bool fire_team_detach_squad(long squad_index);
extern bool fire_team_attach_player(long fire_team_index, long player_index);
extern bool fire_team_detach_player(long player_index);
extern long fire_team_get_leader_unit_index(long fire_team_index);
extern long fire_team_get_closest_actor_to_leader(long fire_team_index);
extern long unit_get_fire_team_index(long unit_index);
extern long fire_team_get_current_directive_target_object_index(long fire_team_index);
extern long fire_team_get_pending_directive_target_object_index(long fire_team_index);
extern long fire_team_get_next_directive_target_object_index(long fire_team_index);
extern long fire_team_get_pending_directive_unit(long fire_team_index);
extern long fire_team_get_current_directive_unit(long fire_team_index);
extern bool actor_has_fire_team_directive(int actor_index);
extern bool actor_has_completed_fire_team_directive(int actor_index);
extern bool fire_team_is_regroup_directive_active(long fire_team_index);
extern void fire_team_issue_directive(long fire_team_index, e_directive_types directive, fire_team_directive_data * directive_data);
extern bool fire_team_performing_directive(fire_team_datum const * fire_team, e_directive_types directive, fire_team_directive_data * directive_data);
extern void fire_team_clear_directive(fire_team_directive * directive);
extern void fire_team_directive_data_clear(fire_team_directive_data * directive_data);
extern void fire_team_scripting_add_player_squad(long player_unit_index, long squad_index);
extern void fire_team_scripting_remove_player_squad(long player_unit_index, long squad_index);
extern bool fire_team_scripting_is_ai_in_fireteam(long ai_index);
extern void fire_team_scripting_set_max(long player_unit_index, short actor_max);
extern fire_team_datum * get_fire_team_from_player_unit_index(long player_unit_index, char const * function_name);
extern void fire_team_scripting_set_no_max(long player_unit_index);
extern void fire_team_scripting_set_max_squad_absorb_distance(long player_unit_index, float distance);
extern void fire_team_scripting_set_fallback_squad(long player_unit_index, long squad_index);
extern void fire_team_iterator_new(fire_team_iterator * iterator);
extern fire_team_datum * fire_team_iterator_next(fire_team_iterator * iterator);
extern void fire_team_squad_iterator_new(fire_team_squad_iterator * iterator, long fire_team_index);
extern squad_datum * fire_team_squad_iterator_next(fire_team_squad_iterator * iterator);
extern void fire_team_actor_iterator_new(fire_team_actor_iterator * iterator, long fire_team_index);
extern actor_datum * fire_team_actor_iterator_next(fire_team_actor_iterator * iterator);
extern void fire_team_ai_member_iterator_new(fire_team_ai_member_iterator * iterator, long fire_team_index);
extern s_fire_team_ai_member * fire_team_ai_member_iterator_next(fire_team_ai_member_iterator * iterator);
extern void fire_team_player_iterator_new(fire_team_player_iterator * iterator, long fire_team_index);
extern struct player_datum * fire_team_player_iterator_next(fire_team_player_iterator * iterator);
extern void fire_teams_debug_render(void);
extern void fire_team_debug_render(long fire_team_index);
extern bool g_player_can_issue_fireteam_directives;
extern void fire_teams_debug_add_status_line(char const * line);

#endif // __FIRE_TEAMS_H__
