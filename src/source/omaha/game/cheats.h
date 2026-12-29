#pragma once
#ifndef __CHEATS_H__
#define __CHEATS_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum
{
    k_maximum_dropped_tags = 32
};

/* ---------- definitions */

struct s_game_input_state;
struct s_model_customization_region_permutation;
union real_point3d;

struct cheat_globals
{
    bool deathless_player; // 0x0
    bool valhalla; // 0x1
    bool jetpack; // 0x2
    bool infinite_ammo; // 0x3
    bool bump_possession; // 0x4
    bool super_jump; // 0x5
    bool reflexive_damage_effects; // 0x6
    bool medusa; // 0x7
    bool omnipotent; // 0x8
    bool controller_enabled; // 0x9
    bool bottomless_clip; // 0xA
    bool chevy; // 0xB
    bool m_unknown_0C; // 0xC
    bool active_camouflage[k_number_of_input_users]; // 0xD
    bool infinite_equipment; // 0x11
};

struct s_dropped_tag
{
    long tag_index; // 0x0
    long object_index; // 0x4
};

struct s_dropped_tags
{
    s_dropped_tag entries[k_maximum_dropped_tags]; // 0x0
    long next_entry_index; // 0x100
};

/* ---------- prototypes */

extern void cheats_initialize(void);
extern void cheats_dispose(void);
extern void cheats_initialize_for_new_map(void);
extern void cheats_dispose_from_old_map(void);
extern bool cheats_process_gamepad(e_input_user_index user_index, s_game_input_state const * input_state);
extern void cheats_load(void);
extern void cheats_handle_deleted_object(long object_index);
extern void cheat_all_weapons(void);
extern void cheat_all_powerups(void);
extern void cheat_all_vehicles(void);
extern void cheat_teleport_to_camera(void);
extern bool cheat_get_teleport_to_camera_information(long * out_object_index, real_point3d * out_position);
extern void cheat_active_camouflage(bool enable);
extern void cheat_active_camouflage_by_player(long player_index, bool enable);
extern void cheat_drop_tag_name(char const * tag_name);
extern void cheat_get_droppable_tag_types(unsigned long * const out_group_tags, long * out_count);
extern void cheat_drop_tag_name_with_variant_and_permutations(char const * tag_name, char const * variant_name, s_model_customization_region_permutation const * permutations, long permutation_count);
extern void cheat_drop_tag_name_with_variant_hs(char const * tag_name, char const * variant_name);
extern void cheat_drop_tag_name_with_permutation_hs(char const * tag_name, char const * permutation_string);
extern void cheat_drop_tag_safe(long tag_index, long variant_name, s_model_customization_region_permutation const * permutations, long permutation_count);
extern void cheat_drop_tag_safe_hs(long tag_index);
extern void cheat_drop_tag_in_main_event_loop(long tag_index, long variant_name, s_model_customization_region_permutation const * permutations, long permutation_count, bool deterministic);
extern void cheat_update_dropped_tag_permutation_in_main_event_loop(long object_index, s_model_customization_region_permutation const * permutations, long permutation_count);
extern void cheat_update_dropped_tag_permutation_hs(char const * tag_name, char const * permutation_string);
extern void game_arcani_unlock_stylus(long unused_value);
extern bool game_arcani_get_unlockability(void);

extern long cheat_drop_tag(unsigned long group_tag, char const * tag_name, char const * variant_name, s_model_customization_region_permutation const * permutations, long permutation_count);
extern void cheat_drop_tag_name(char const * tag_name);

/* ---------- globals */

extern cheat_globals cheat;
extern char const * const k_cheat_shader_scenery_path;

/* ---------- public code */

#endif // __CHEATS_H__
