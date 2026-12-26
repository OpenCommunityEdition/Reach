#pragma once
#ifndef __PLAYER_MODEL_CUSTOMIZATION_H__
#define __PLAYER_MODEL_CUSTOMIZATION_H__

/* ---------- headers */

/* ---------- constants */

enum e_player_model_customization_area
{
    k_player_model_customization_area_none = -1,
    k_player_model_customization_area_count = 8
};

enum e_player_non_model_customization
{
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

/* ---------- definitions */

struct s_player_model_customization_globals_definition;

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

/* ---------- prototypes */

extern e_player_model_customization_area operator++(e_player_model_customization_area & area, int);
extern e_player_non_model_customization operator++(e_player_non_model_customization & customization, int);

extern s_player_model_customization_globals_definition const * customization_globals_try_and_get(void);
extern long player_model_customization_get_player_customization_selection_index(s_player_customization_description const * description, long selection_name);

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

