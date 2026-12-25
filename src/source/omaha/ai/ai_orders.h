#pragma once
#ifndef __AI_ORDERS_H__
#define __AI_ORDERS_H__

/* ---------- headers */

/* ---------- constants */

enum e_trigger_condition_flags
{
    _trigger_condition_not_bit = 0,
    k_trigger_condition_flag_count,
};

enum e_trigger_condition_rule_type
{
    _trigger_condition_rule_a_or_greater_alive = 0,
    _trigger_condition_rule_a_or_fewer_alive,
    _trigger_condition_rule_x_or_greater_strength,
    _trigger_condition_rule_x_or_less_strength,
    _trigger_condition_rule_if_enemy_sighted,
    _trigger_condition_rule_after_a_ticks,
    _trigger_condition_rule_if_alerted_by_squad_a,
    _trigger_condition_rule_script_ref_true,
    _trigger_condition_rule_script_ref_false,
    _trigger_condition_rule_if_player_in_trigger_volume,
    _trigger_condition_rule_if_all_players_in_trigger_volume,
    _trigger_condition_rule_combat_status_a_or_more,
    _trigger_condition_rule_combat_status_a_or_less,
    _trigger_condition_rule_arrived,
    _trigger_condition_rule_in_vehicle,
    _trigger_condition_rule_sighted_player,
    _trigger_condition_rule_a_or_greater_fighting,
    _trigger_condition_rule_a_or_fewer_fighting,
    _trigger_condition_rule_player_within_x_world_units,
    _trigger_condition_rule_player_shot_more_than_x_seconds_ago,
    _trigger_condition_rule_game_safe_to_save,
    k_trigger_condition_rule_type_count,
};

/* ---------- definitions */

struct s_tag_block;

struct s_trigger_condition
{
    short rule_type; // 0x00
    short squad; // 0x02
    short squad_group; // 0x04
    short a; // 0x06
    unsigned char m_data_08[0x2C]; // 0x08
    long flags; // 0x34
};

/* ---------- prototypes */

extern char * format_order_completion_condition(
    long tag_index,
    __int64 locator_offset,
    s_tag_block * block,
    long element_index,
    char * formatted_buffer,
    long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_ORDERS_H__
