#pragma once
#ifndef __MEGALOGAMENGINE_CONDITIONS_H__
#define __MEGALOGAMENGINE_CONDITIONS_H__

/* ---------- headers */

#include "blamlib\megalogamengine_map_objects.h"
#include "blamlib\megalogamengine_object_type_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_player_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_team_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_variant_variable.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_condition_type
{
    _condition_type_none = 0,
    _condition_type_if,
    _condition_type_object_in_area,
    _condition_type_player_died,
    _condition_type_team_disposition,
    _condition_type_timer_expired,
    _condition_type_object_is_type,
    _condition_type_team_is_active,
    _condition_type_object_out_of_bounds,
    _condition_type_player_is_fire_team_leader,
    _condition_type_player_assisted_with_kill,
    _condition_type_object_matches_filter,
    _condition_type_player_is_active,
    _condition_type_equipment_is_active,
    _condition_type_player_is_spartan,
    _condition_type_player_is_elite,
    _condition_type_player_is_editor,
    _condition_type_game_is_forge,
    k_number_of_condition_types
};

enum e_numeric_comparison
{
    _numeric_comparison_less_than = 0,
    _numeric_comparison_greater_than,
    _numeric_comparison_equal_to,
    _numeric_comparison_less_than_or_equal_to,
    _numeric_comparison_greater_than_or_equal_to,
    _numeric_comparison_not_equal_to,
    k_numeric_comparison_count
};

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

struct s_condition_if_parameters
{
    s_variant_variable param_a;
    s_variant_variable param_b;
    c_enum<e_numeric_comparison, unsigned char, _numeric_comparison_less_than, k_numeric_comparison_count> comparison;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_object_in_area_parameters
{
    c_object_reference object;
    c_object_reference area;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_died_parameters
{
    c_player_reference player;
    c_flags<e_player_death_killer_type, unsigned char, k_player_death_killer_type_count> killer_type;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_team_disposition_parameters
{
    c_team_reference team;
    c_team_reference other_team;
    c_enum<e_disposition, unsigned char, _disposition_neutral, k_disposition_count> disposition;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_timer_expired_parameters
{
    c_custom_timer_reference timer;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_object_is_type_parameters
{
    c_object_reference object;
    c_object_type_reference object_type;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_team_is_active_parameters
{
    c_team_reference team;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_object_out_of_bounds_parameters
{
    c_object_reference object;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_is_fire_team_leader_parameters
{
    c_player_reference player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_assisted_with_kill_parameters
{
    c_player_reference player;
    c_player_reference dead_player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_object_matches_filter_parameters
{
    c_object_reference object;
    long filter_index;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_is_active_parameters
{
    c_player_reference player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_equipment_is_active_parameters
{
    c_object_reference equipment;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_is_spartan_parameters
{
    c_player_reference player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_is_elite_parameters
{
    c_player_reference player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_player_is_editor_parameters
{
    c_player_reference player;

    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_condition_game_is_forge_parameters
{
    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

class c_condition
{
public:
    c_condition(void);
    void initialize(void);
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    bool evaluate(void) const;
    void encode(c_bitstream * packet) const;
    bool is_empty(void) const;
    void decode(c_bitstream * packet);

private:
    friend class c_trigger;

    unsigned long m_parameters[3]; // storage for the s_condition_*_parameters selected by m_condition_type
    c_enum<e_condition_type, unsigned char, _condition_type_none, k_number_of_condition_types> m_condition_type; // 0xC
    bool m_negated; // 0xD
    unsigned char m_union_group; // 0xE
    unsigned char m_execute_before_action; // 0xF
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CONDITIONS_H__
