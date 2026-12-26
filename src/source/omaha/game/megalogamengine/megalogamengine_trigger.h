#pragma once
#ifndef __MEGALOGAMENGINE_TRIGGER_H__
#define __MEGALOGAMENGINE_TRIGGER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_trigger_execution_mode
{
    _trigger_execution_mode_general = 0,
    _trigger_execution_mode_for_each_player = 1,
    _trigger_execution_mode_for_each_player_randomly = 2,
    _trigger_execution_mode_for_each_team = 3,
    _trigger_execution_mode_for_each_object = 4,
    _trigger_execution_mode_for_each_filtered_object = 5,
    k_trigger_execution_mode_count = 6
};

enum e_trigger_type
{
    _trigger_type_normal = 0,
    _trigger_type_inner_loop = 1,
    _trigger_type_initialization = 2,
    _trigger_type_local_initialization = 3,
    _trigger_type_host_migration = 4,
    _trigger_type_object_death_event = 5,
    _trigger_type_local = 6,
    _trigger_type_pregame = 7,
    k_trigger_type_count = 8
};

/* ---------- definitions */

class c_action;
class c_bitstream;
class c_condition;
struct s_custom_game_engine_definition;

class c_trigger
{
public:
    c_trigger(void);
    void update(s_custom_game_engine_definition const * definition) const;
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool is_normal_trigger(void) const
    {
        return m_type == _trigger_type_normal ||
            m_type == _trigger_type_local;
    }

    bool is_inner_loop(void) const
    {
        return m_type == _trigger_type_inner_loop;
    }

private:
    void execute(s_custom_game_engine_definition const * definition) const;
    c_condition const * get_condition(long condition_index, s_custom_game_engine_definition const * definition) const;
    c_action const * get_action(long action_index, s_custom_game_engine_definition const * definition) const;

    unsigned short first_condition; // 0x0
    unsigned short condition_count; // 0x2
    c_enum<e_trigger_execution_mode, unsigned char, _trigger_execution_mode_general, k_trigger_execution_mode_count> m_execution_mode; // 0x4
    c_enum<e_trigger_type, unsigned char, _trigger_type_normal, k_trigger_type_count> m_type; // 0x5
    char m_object_filter_index; // 0x6
    unsigned short first_action; // 0x8
    unsigned short action_count; // 0xA
};

/* ---------- prototypes */

/* ---------- globals */

extern bool megalo_filter_iteration_enabled;
extern long g_megalo_objects_deleted_this_trigger;

/* ---------- public code */

#endif // __MEGALOGAMENGINE_TRIGGER_H__
