#pragma once
#ifndef __STRING_IDS_H__
#define __STRING_IDS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\hash_table.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum
{
    k_string_id_invalid = -1,
    k_tag_string_id_length = 128,
    k_maximum_string_ids = 0x14000,
    k_maximum_string_id_storage_size = 0x340000,
    k_string_id_hash_table_bucket_count = 0x28000,
    k_constant_string_id_count = 5802,
    k_first_dynamic_string_id = 1198,
    k_string_id_namespace_mask = 0x1FFFF,
};

enum
{
    _string_id_empty_string = 0x0,
    _string_id_up = 0xED,
    _string_id_gear_position = 0x45A,
    _string_id_anti_gravity_engine_position = 0x2FB,
    _string_id_anti_gravity_strength = 0x2FA,
    _string_id_hover = 0x208,
    _string_id_wingtip_contrail = 0x206,
    _string_id_hover_thrusters = 0xE0,
    _string_id_midpoint = 0xDF,
    _string_id_steering = 0x9D,
    _string_id_dry = 0x12F,
    _string_id_mp_time = 0x151,
    _string_id_left_tread_position = 0x1FA,
    _string_id_right_tread_position = 0x1FB,
    _string_id_left_tread_velocity = 0x1FC,
    _string_id_right_tread_velocity = 0x1FD,
    _string_id_engine_rpm = 0x20A,
    _string_id_engine_power = 0x21C,
    _string_id_player0 = 0x29B,
    _string_id_sword = 0x30C,
    _string_id_player1 = 0x29C,
    _string_id_player2 = 0x29D,
    _string_id_player3 = 0x29E,
    _string_id_tread_grind = 0x2F9,
    _string_id_sudden_death = 0x12000B,
    _string_id_gui_forge_object_menu = 0x204B9,
    _string_id_gui_forge_tools_menu = 0x204FD,
    _string_id_scenario_interpolator1 = 0x2A5,
};

/* ---------- definitions */

class c_allocation_interface;

struct s_constant_string_id_entry
{
    long id;
    char const * string;
};

struct s_string_id_globals
{
    char * ascii_storage;
    long next_ascii_storage_index;
    char const ** ascii_strings;
    long ascii_string_count;
    c_hash_table<long, char> string_to_id_hash_table;
    c_hash_table<long, long> id_to_storage_index_hash_table;
    long next_global_string_id;
};

class c_old_string_id
{
public:
    void set_string(char const * string);
    bool is_string(char const * string) const;
    char const * get_string(void) const;

private:
    long m_id;
};

/* ---------- prototypes */

extern void string_id_initialize(c_allocation_interface * allocation);
extern void string_id_dispose(void);
extern void string_id_reset(void);
extern char * string_id_get_string(long id, char * output_buffer, long buffer_length);
extern char * string_id_get_string(long id, char (&buffer)[k_tag_string_id_length]);
extern char const * string_id_get_string_const(long id);
extern char const * string_id_get(long id);
extern long string_id_get_from_string(char const * string);

extern long string_id_new(char const * string);
extern long string_id_add_to_string_id_table(char const * string);
extern bool string_id_is_string(long id, char const * string);
extern unsigned int string_id_length(long id);
extern long string_id_retrieve(char const * string);
extern void string_id_convert_string(char * string, unsigned int length);
extern void string_id_convert_static_string(c_static_string<k_tag_string_id_length> * string);
extern void string_id_print_name(long id);

/* ---------- globals */

extern long g_maximum_string_id_count;
extern s_string_id_globals g_string_id_globals;

/* ---------- public code */

#endif // __STRING_IDS_H__
