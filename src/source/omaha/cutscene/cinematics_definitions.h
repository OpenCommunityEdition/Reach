#pragma once
#ifndef __CINEMATICS_DEFINITIONS_H__
#define __CINEMATICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    CINEMATIC_DEFINITION_TAG = 'cine',
    CINEMATIC_SCENE_DEFINITION_TAG = 'cisc',
};

enum e_scene_object_flags
{
    _scene_object_flag_placed_object_bit = 0,
    _scene_object_flag_cinematic_object_bit,
    _scene_object_flag_player_object_bit,
    _scene_object_flag_effect_object_bit,
    _scene_object_flag_no_lightmap_shadow_bit,
    _scene_object_flag_unknown5_bit,
    _scene_object_flag_unknown6_bit,
    _scene_object_flag_no_english_lipsync_bit,

    k_number_of_scene_object_flags
};

enum e_scene_reset_object_lighting
{
    _scene_reset_object_lighting_default = 0,
    _scene_reset_object_lighting_dont_reset,
    _scene_reset_object_lighting_reset,

    k_number_of_scene_reset_object_lighting_types
};

/* ---------- definitions */

struct s_cinematics_globals_definition
{
    s_tag_reference cinematic_anchor;
    float cinematic_film_aperture;
    float cinematic_skip_ui_up_time;
    float subtitle_rect_width[2];
    float subtitle_rect_height[2];
    float default_subtitle_color[3];
    float default_subtitle_shadow_color[3];
    s_tag_block cinematic_characters;
};

struct s_cinematic_scene_reference
{
    s_tag_reference scene_reference;
};

struct s_cinematic_definition
{
    unsigned char pad_000[0x90];
    s_tag_block scenes;
};

struct s_scene_object_attachment
{
    unsigned char pad_000[0x8];
    long object_name;
    unsigned char pad_00C[0x20 - 0xC];
};

struct s_scene_object
{
    long name;
    unsigned char pad_004[0x18 - 0x4];
    long animation_graph_index;
    unsigned char pad_01C[0x2C - 0x1C];
    long flags;
    unsigned char pad_030[0x34 - 0x30];
    c_flags_no_init<long, unsigned long, 32> lightmap_shadow_shots;
    unsigned long override_creation_flags;
    unsigned char pad_03C[0x50 - 0x3C];
    s_tag_block attachments;
};

struct s_scene_shot_dialogue
{
    s_tag_reference sound;
    s_tag_reference female_sound;
    unsigned char pad_020[0x24 - 0x20];
    float scale;
    unsigned char pad_028[0x2C - 0x28];
    long effect_id;
    long subtitle;
    long female_subtitle;
    long character;
};

struct s_scene_shot_music
{
    long frame;
    s_tag_reference sound;
    unsigned char pad_014[0x18 - 0x14];
};

struct s_scene_shot_effect
{
    long frame;
    s_tag_reference effect;
    unsigned char pad_014[0x18 - 0x14];
    long marker_name;
    unsigned char pad_01C[0x28 - 0x1C];
};

struct s_scene_shot_screen_effect
{
    unsigned char pad_000[0x10];
    long start_tick;
    long end_tick;
};

struct s_scene_shot_user_input_constraints
{
    long frame;
    long ticks;
    short_rectangle2d bounds;
    float value;
};

struct s_scene_shot_lighting
{
    long flags;
    s_tag_reference lighting;
    long object_index;
    long marker_name;
};

struct s_camera_frame_dynamic
{
    unsigned char data[0x24];
};

struct s_scene_shot
{
    union
    {
    unsigned char pad_000[0x40];
        struct
        {
            unsigned char pad_000_to_exposure[0x18];
            float environment_darken;
            unsigned char pad_01C[0x28 - 0x1C];
            s_tag_block lighting;
        };
    };
    s_tag_block dialogue;
    s_tag_block music;
    s_tag_block effects;
    unsigned char pad_064[0x70 - 0x64];
    s_tag_block screen_effects;
    unsigned char pad_07C[0x88 - 0x7C];
    s_tag_block user_input_constraints;
    union
    {
    unsigned char pad_094[0xD0 - 0x94];
        struct
        {
            unsigned char pad_094_to_camera[0xB8 - 0x94];
            s_tag_block camera_frames;
        };
    };
};

struct s_cinematic_scene
{
    unsigned char pad_000[0x4];
    long anchor_name;
    short lighting_reset;
    unsigned char pad_00A[0x20 - 0xA];
    s_tag_block objects;
    s_tag_block shots;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATICS_DEFINITIONS_H__

