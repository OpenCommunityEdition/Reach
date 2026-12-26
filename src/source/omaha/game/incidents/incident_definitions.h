#pragma once
#ifndef __INCIDENT_DEFINITIONS_H__
#define __INCIDENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\campaign_metagame_definitions.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_incident_definition_flag
{
    _incident_definition_never_network_bit = 0,
    _incident_definition_always_network_to_everyone_bit = 1,
    _incident_definition_use_long_delay_bit = 2,
    _incident_definition_force_game_engine_event_display_in_campaign_bit = 3,
    k_incident_definition_flag_count = 4
};

enum e_specialized_incident_object_properties_flags
{
    _specialized_incident_object_player_bit = 0,
    _specialized_incident_object_ai_bit = 1,
    _specialized_incident_object_bungie_employee_bit = 2,
    _specialized_incident_object_airborne_bit = 3,
    _specialized_incident_object_sprinting_bit = 4,
    _specialized_incident_object_armor_locked_bit = 5,
    _specialized_incident_object_reloading_bit = 6,
    _specialized_incident_object_jetpacking_bit = 7,
    _specialized_incident_object_not_fancy_assassinating_bit = 8,
    _specialized_incident_object_fancy_assassinating_bit = 9,
    _specialized_incident_object_being_fancy_assassinated_bit = 10,
    _specialized_incident_object_low_health_bit = 11,
    _specialized_incident_object_unshielded_bit = 12,
    k_specialized_incident_object_properties_flag_count = 13
};

enum e_incident_accumulator_aggregation_method
{
    _incident_accumulator_aggregation_method_all = 0,
    _incident_accumulator_aggregation_method_any = 1,
    k_incident_accumulator_aggregation_method_count = 2
};

enum e_incident_accumulator_flags
{
    _incident_accumulator_equal_to_bit = 0,
    _incident_accumulator_greater_than_bit = 1,
    _incident_accumulator_less_than_bit = 2,
    k_incident_accumulator_flag_count = 3
};

/* ---------- definitions */

struct s_game_globals;

struct s_suppressed_incident_definition
{
    long incident_name; // 0x0
    t_suppressed_incident_flags suppression_type; // 0x4
    unsigned char pad_05[0x08 - 0x05];
}; // 0x8

struct s_specialized_incident_kill_implement_definition
{
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> damage_reporting_type; // 0x0
    unsigned char pad_01[0x04 - 0x01];
}; // 0x4

struct s_specialized_incident_object_properties_definition
{
    c_flags_no_init<e_specialized_incident_object_properties_flags, short, k_specialized_incident_object_properties_flag_count> flags; // 0x0
    char bucket_type; // 0x2
    char bucket_class; // 0x3
    char gamertag[32]; // 0x4
}; // 0x24

struct s_specialized_incident_special_kill_type_definition
{
    c_enum_no_init<e_incident_special_kill_type, char, 0, k_incident_special_kill_type_count> special_kill_type; // 0x0
    unsigned char pad_01[0x04 - 0x01];
}; // 0x4

struct s_specialized_incident_definition
{
    long base_incident; // 0x0
    float time_remaining; // 0x4
    s_tag_block kill_implements; // 0x8
    s_tag_block cause_object; // 0x14
    s_tag_block effect_object; // 0x20
    s_tag_block special_kill_types; // 0x2C
}; // 0x38

struct s_incident_accumulator_child_incident_definition
{
    char flags; // 0x0, e_incident_accumulator_flags
    unsigned char pad_01[0x04 - 0x01];
    long count; // 0x4
    long incident_name; // 0x8
}; // 0xC

struct s_incident_accumulator_definition
{
    c_enum_no_init<e_incident_accumulator_aggregation_method, char, 0, k_incident_accumulator_aggregation_method_count> aggregation_type; // 0x0
    c_enum_no_init<e_incident_accumulator_reset, unsigned char, 0, k_incident_accumulator_reset_count> resets_on; // 0x1
    unsigned char pad_02[0x04 - 0x02];
    s_tag_block child_incidents; // 0x4
}; // 0x10

struct s_incident_definition
{
    static long const k_maximum_incidents_per_definition = 1000;

    long name; // 0x0
    c_flags_no_init<e_incident_definition_flag, unsigned char, k_incident_definition_flag_count> flags; // 0x4
    unsigned char pad_05[0x08 - 0x05];
    s_game_mode_flags disallowed_game_modes; // 0x8
    s_tag_block suppressed_incidents; // 0xC
    s_tag_block specialized_incidents; // 0x18
    s_tag_block accumulator_incidents; // 0x24
    s_tag_block responses; // 0x30
}; // 0x3C

struct s_incident_globals_definition
{
    static long const k_maximum_incident_globals_definitions = 10;

    s_game_mode_flags disallowed_game_modes; // 0x0
    s_tag_block incidents; // 0x4
}; // 0x10

struct s_incident_global_properties_definition
{
    float campaign_multikill_time; // 0x0
    float survival_multikill_time; // 0x4
    float multiplayer_multikill_time; // 0x8
    float low_health_threshold; // 0xC
    float shield_recharge_threshold; // 0x10
    float lifesaver_damage_threshold; // 0x14
    float avenger_dead_time; // 0x18
    s_tag_reference cookie_globals; // 0x1C
    s_tag_reference commendation_globals; // 0x2C
    short maximum_heat; // 0x3C
    unsigned char pad_3E[0x40 - 0x3E];
    float full_heat_decay_time; // 0x40
    float full_heat_stun_time; // 0x44
    float betrayal_heat_stun_time; // 0x48
    s_tag_block incident_definitions; // 0x4C
    s_tag_block default_incident_block; // 0x58
}; // 0x64

class c_incident_iterator
{
public:
    void begin(void);
    bool next(void);
    long get_incident_globals_index(void) const;
    long get_incident_index(void) const;
    s_incident_definition const * get_incident_definition(void) const;

private:
    long m_incident_globals_index; // 0x0
    long m_incident_index; // 0x4
};

/* ---------- prototypes */

extern s_incident_global_properties_definition const * incident_global_properties_try_and_get(s_game_globals const * game_globals);
extern s_incident_definition const * get_default_incident_definition(void);
extern long incident_globals_get_count(s_incident_global_properties_definition const * incident_global_properties);
extern s_incident_globals_definition const * incident_global_properties_try_and_get_incident_globals(s_incident_global_properties_definition const * incident_global_properties, long incident_globals_index);
extern s_suppressed_incident_definition const * incident_get_suppression_incident(s_incident_definition const * incident_definition, long suppressed_incident_index);
extern float incident_globals_get_multikill_time(void);
extern s_incident_definition * incident_get_incident_definition(long incident_globals_index, long incident_index);

/* ---------- globals */

extern char const * k_incident_special_kill_type_names[k_incident_special_kill_type_count];

/* ---------- public code */

#endif // __INCIDENT_DEFINITIONS_H__

