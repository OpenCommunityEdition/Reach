#pragma once
#ifndef __PLAYER_MODEL_CUSTOMIZATION_H__
#define __PLAYER_MODEL_CUSTOMIZATION_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_player_model_customization_area
{
    k_player_model_customization_area_none = -1,
    _player_model_customization_area_elite = 7,
    k_player_model_customization_area_count = 8
};

enum e_player_non_model_customization
{
    _player_non_model_customization_spartan_armor_effect = 0,
    _player_non_model_customization_elite_armor_effect = 1,
    _player_non_model_customization_spartan_voice = 2,
    k_player_non_model_customization_count = 4
};

enum e_player_customization_type
{
    _player_customization_type_model = 0,
    _player_customization_type_non_model = 1,
    _player_customization_type_visor = 2,
    k_player_customization_type_count = 3
};

enum
{
    k_maximum_player_customization_selections = 128
};

enum
{
    PLAYER_MODEL_CUSTOMIZATION_GLOBALS_DEFINITION_TAG = 'pmcg',
};

/* ---------- definitions */

struct s_player_customization_description
{
    s_player_customization_description(e_player_model_customization_area area) :
        type(_player_customization_type_model),
        model_area(area)
    {
    }

    e_player_customization_type type;
    union
    {
        e_player_model_customization_area model_area;
        e_player_non_model_customization non_model_customization;
    };
};

struct s_player_model_customization_globals_definition
{
    s_tag_reference spartan_render_model;
    s_tag_reference elite_render_model;
    union
    {
        s_tag_block model_selections[k_player_model_customization_area_count];
        struct
        {
    s_tag_block helmet_selections;
    s_tag_block left_shoulder_selections;
    s_tag_block right_shoulder_selections;
    s_tag_block chest_selections;
    s_tag_block wrist_selections;
    s_tag_block utility_selections;
    s_tag_block paint_scheme_selections;
    s_tag_block elite_selections;
        };
    };
    s_tag_block spartan_armor_effect_selections;
    s_tag_block elite_armor_effect_selections;
    s_tag_block male_spartan_selections;
    s_tag_block female_spartan_selections;
    s_tag_block spartan_model_defaults;
    s_tag_block elite_model_defaults;
};

/* ---------- prototypes */

extern e_player_model_customization_area operator++(e_player_model_customization_area & area, int);
extern e_player_non_model_customization operator++(e_player_non_model_customization & customization, int);

extern s_player_model_customization_globals_definition const * customization_globals_try_and_get(void);
extern long player_model_customization_get_player_customization_selection_index(s_player_customization_description const * description, long selection_name);


enum e_model_customization_player_permutation_flags
{
    _model_customization_player_permutation_male_only_bit = 0,
    _model_customization_player_permutation_female_only_bit = 1,
    k_model_customization_player_permutation_flag_count = 3
};

struct s_model_customization_player_region_permutation
{
    long region_name;
    long permutation_name;
    c_flags<e_model_customization_player_permutation_flags, unsigned char, k_model_customization_player_permutation_flag_count> flags;
};

struct s_model_customization_selection
{
    long name;
    s_tag_block region_permutations;
};

struct s_player_customization_choices
{
    char model[k_player_model_customization_area_count];
    char non_model[k_player_non_model_customization_count];
};

struct s_player_appearance;
struct s_object_placement_data;
enum e_player_character_type;

extern void player_model_customization_get_overrides_for_placement(s_player_appearance const * appearance, e_player_character_type character_type, s_object_placement_data * placement_data);
extern long player_model_customization_get_player_customization_string_id(s_player_customization_description const * description, long selection_index);
extern long player_model_customization_get_player_model_customization_selection_index(e_player_model_customization_area area, long selection_name);
extern long player_model_customization_get_player_model_customization_string_id(e_player_model_customization_area area, long selection_index);
extern long player_model_customization_get_player_non_model_customization_selection_index(e_player_non_model_customization customization, long selection_name);
extern long player_model_customization_get_player_non_model_customization_string_id(e_player_non_model_customization customization, long selection_index);
extern long player_model_customization_get_player_visor_customization_selection_index(long selection_name);
extern long player_model_customization_get_player_visor_customization_string_id(long selection_index);

/* ---------- globals */

/* ---------- public code */

inline e_player_model_customization_area & operator++(e_player_model_customization_area & area)
{
    area = static_cast<e_player_model_customization_area>(area + 1);
    return area;
}

inline e_player_non_model_customization & operator++(e_player_non_model_customization & customization)
{
    customization = static_cast<e_player_non_model_customization>(customization + 1);
    return customization;
}

#endif // __PLAYER_MODEL_CUSTOMIZATION_H__

