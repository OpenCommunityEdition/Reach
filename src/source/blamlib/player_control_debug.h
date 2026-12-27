#pragma once
#ifndef __PLAYER_CONTROL_DEBUG_H__
#define __PLAYER_CONTROL_DEBUG_H__

/* ---------- headers */

#include "omaha\game\game_controller_globals.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_xinput.h"

/* ---------- constants */

enum e_gamepad_stick_remap_shape
{
    _gamepad_stick_remap_shape_none = _input_mapping_shape_none,
    _gamepad_stick_remap_shape_unit_circle = _input_mapping_shape_unit_circle,
    _gamepad_stick_remap_shape_unit_square = _input_mapping_shape_unit_square
};

/* ---------- definitions */

struct s_input_abstraction_debug
{
    int16_point2d sticks_after_dead_zone[NUMBER_OF_GAMEPAD_STICKS];
    real_point2d baked_sticks[NUMBER_OF_GAMEPAD_STICKS];
    unsigned char m_pad_18[0x10];
};

struct s_player_control_debug_stick_widget
{
    int16_point2d center;
    char const * name;
};

/* ---------- prototypes */

extern vector2d interface_get_aspect_ratio_scaling(void);
extern e_controller_index controller_index_from_output_user_index(e_output_user_index user_index);
extern void input_abstraction_get_input_debug(e_controller_index controller_index, s_input_abstraction_debug ** out_debug);
extern short input_abstraction_get_axial_dead_zone(long stick_index);
extern short input_abstraction_get_radial_dead_zone(long stick_index);
extern s_gamepad_stick_settings const * player_control_get_gamepad_stick_settings(e_input_user_index user_index, long stick_index);

extern void player_control_debug_render(void);
extern void player_control_debug_render_controller(e_controller_index controller_index);
extern void player_control_debug_draw_stick_widget(char const * name, int16_point2d const * center, real_point2d const * raw, real_point2d const * post_dead_zone, real_point2d const * baked, short axial_dead_zone, short radial_dead_zone, e_gamepad_stick_remap_shape shape, float peg_threshold);
extern void player_control_debug_draw_box(int16_point2d const * center, int16_point2d const * size, unsigned long color);
extern void player_control_debug_draw_arc(int16_point2d const * center, float radius, float start_angle, float end_angle, unsigned long color);
extern void player_control_debug_draw_circle(int16_point2d const * center, float radius, unsigned long color);
extern void player_control_debug_render_toggle(void);

/* ---------- globals */

extern bool debug_player_input;

/* ---------- public code */

#endif // __PLAYER_CONTROL_DEBUG_H__

