#pragma once
#ifndef __NETWORK_TEAM_PICKER_H__
#define __NETWORK_TEAM_PICKER_H__

/* ---------- headers */

/* ---------- constants */

enum e_undersized_party_split_permissions
{
    _undersized_party_split_permission_0 = 0,
    _undersized_party_split_permission_1 = 1,
    _undersized_party_split_permission_2 = 2,
    _undersized_party_split_permission_3 = 3,
    k_undersized_party_split_permissions_count
};

enum e_party_liquidation_required
{
    _party_liquidation_none = 0,
};

enum e_skill_balancing_quality
{
    _skill_balancing_quality_none = 0,
};

/* ---------- definitions */

enum e_multiplayer_team;

struct s_network_team_picker_team_data
{
    long current_player_count;
    long maximum_player_count;
    e_multiplayer_team team_index;
};

struct s_network_team_picker_player
{
    s_network_team_picker_player(void);

    long peer_index;
    long primary_party_index;
    long secondary_party_index;
    long weight;
};

/* ---------- prototypes */

extern void network_team_picker_unit_test(void);
extern e_party_liquidation_required network_team_picker_legalize_player_parties(
    long team_count,
    s_network_team_picker_team_data const * teams,
    long player_count,
    s_network_team_picker_player const * players,
    e_undersized_party_split_permissions split_permissions,
    s_network_team_picker_player * legalized_players_out);
extern long network_team_picker_pick_teams(
    bool team_based,
    long minimum_team_count,
    long maximum_team_count,
    s_network_team_picker_team_data const * teams,
    long maximum_team_imbalance,
    e_skill_balancing_quality skill_balancing_quality,
    e_undersized_party_split_permissions split_permissions,
    bool allow_split,
    long player_count,
    s_network_team_picker_player const * players,
    long * team_imbalance_out,
    long * team_assignment_out,
    bool debug_log);
extern void network_team_picker_compute_joinable_primary_party_quantity(
    bool team_based,
    long party_size,
    long maximum_team_count,
    s_network_team_picker_team_data const * teams,
    long player_count,
    s_network_team_picker_player const * players,
    e_undersized_party_split_permissions split_permissions,
    long * quantity_out);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_TEAM_PICKER_H__

