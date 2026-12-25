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

/* ---------- prototypes */

extern void object_placement_restore(long game_state_proc_flags);
extern void object_placement_handle_tag_changes(void);

extern void object_placement_create_global_objects(enum e_game_mode game_mode, bool a2);
extern void object_placement_create_active_zone_set_objects(e_object_placement_zone_set_create_mode create_mode);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_PLACEMENT_H__

