#pragma once
#ifndef __OBJECT_PLACEMENT_H__
#define __OBJECT_PLACEMENT_H__

/* ---------- headers */

/* ---------- constants */

enum e_object_placement_zone_set_create_mode
{
    _object_placement_zone_set_create_always = 0,
    k_object_placement_zone_set_create_mode_count
};

/* ---------- definitions */

struct s_object_placement_data;
enum e_object_type;
struct s_tag_block;
struct scenario;

/* ---------- prototypes */

extern struct scenario_object_palette_entry * scenario_object_get_palette_entry(scenario * scenario, struct s_scenario_object const * object);

extern void object_placement_restore(long game_state_proc_flags);
extern void object_placement_handle_tag_changes(void);
extern void object_placement_synchronize_for_designer_zone_debugger(bool);
extern void object_placement_synchronize_in_game(e_object_type object_type, long scenario_datum_index);
extern struct s_scenario_object const * scenario_object_try_and_get(scenario const * scenario, e_object_type object_type, long scenario_datum_index);
extern s_tag_block * scenario_get_object_type_scenario_datums(scenario * scenario, e_object_type object_type, long * out_datum_size);
extern s_tag_block * scenario_get_object_type_scenario_palette(scenario * scenario, e_object_type object_type);

extern void object_placement_create_global_objects(enum e_game_mode game_mode, bool a2);
extern void object_placement_create_active_zone_set_objects(e_object_placement_zone_set_create_mode create_mode);

extern s_scenario_object const * scenario_object_get(scenario const * scenario, e_object_type type, long datum_index);
extern bool object_placement_data_new_from_scenario_object(
    e_object_type type,
    long scenario_datum_index,
    s_scenario_object const * scenario_object,
    s_tag_block const * palette_block,
    bool create_at_origin,
    s_object_placement_data * placement_data);

extern long scenario_object_get_object_definition_tag_index(scenario const * scenario_ptr, s_scenario_object const * placement);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_PLACEMENT_H__

