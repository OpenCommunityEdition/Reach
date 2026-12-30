#pragma once
#ifndef __PLAYER_APPEARANCE_H__
#define __PLAYER_APPEARANCE_H__

/* ---------- headers */

#include "omaha\game\player_model_customization.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\emblems.h"

/* ---------- constants */

enum e_player_color_index;

enum e_player_appearance_flags
{
    _player_appearance_female_voice_bit = 0,
    k_player_appearance_flags_count = 1
};

enum e_player_model_choice
{
    _player_model_choice_spartan = 0,
    _player_model_choice_elite = 1,
    k_player_model_choice_count = 2
};

enum
{
    k_maximum_change_colors = 3,
    k_maximum_emblem_index = 127,
    k_service_tag_length = 4
};

/* ---------- definitions */

template<long k_maximum_count>
class c_static_string;

struct s_player_appearance
{
    c_flags_no_init<e_player_appearance_flags, unsigned char, k_player_appearance_flags_count> flags; // 0x00
    c_enum_no_init<e_player_color_index, char, -1, 32> change_color_index[k_maximum_change_colors]; // 0x01
    c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> player_model_choice; // 0x04
    unsigned char m_pad_05[3];
    s_emblem_info emblem_info; // 0x08
    char model_customization[k_player_model_customization_area_count]; // 0x10
    char non_model_customization[k_player_non_model_customization_count]; // 0x18
    wchar_t service_tag[k_service_tag_length + 1]; // 0x1C
    unsigned char m_pad_26[2];
};

/* ---------- prototypes */

extern void player_appearance_initialize(s_player_appearance * player_appearance);
extern void player_appearance_randomize(s_player_appearance * player_appearance);
extern void player_appearance_override_for_debug(s_player_appearance * player_appearance);
extern void player_appearance_force_model_area(long area, long selection_name);
extern void player_appearance_force_model_area_disable(long area);

extern bool player_appearance_valid(s_player_appearance const * appearance);
extern bool player_appearance_encode_for_sneakernet(s_player_appearance const * appearance, unsigned __int64 const * player_xuid, c_static_string<256> * out_code);
extern bool player_appearance_decode_from_sneakernet(c_static_string<256> const * encoded_string, unsigned __int64 const * xuid, s_player_appearance * out_appearance);
extern long player_profile_number_of_available_primary_colors(void);
extern long player_profile_get_random_good_color(void);
extern long player_profile_get_random_color(void);
extern union rgb_color player_profile_get_rgb_color(long color_index);
extern union rgb_color player_visor_get_rgb_color_tertiary(long visor_color_index);
extern union rgb_color player_visor_get_rgb_color_quaternary(long visor_color_index);
extern bool elite_specular_get_rgb_color_tertiary(union rgb_color * out_tertiary, union rgb_color * out_quaternary);

/* ---------- globals */

extern bool g_randomize_player_appearance;

/* ---------- public code */

#endif // __PLAYER_APPEARANCE_H__
