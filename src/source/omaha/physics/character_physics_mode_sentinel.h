#pragma once
#ifndef __CHARACTER_PHYSICS_MODE_SENTINEL_H__
#define __CHARACTER_PHYSICS_MODE_SENTINEL_H__

/* ---------- headers */

#include "omaha\animations\animation_id.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_character_physics_update_output_datum;
struct s_character_physics_update_input_datum;
struct s_character_physics_move_output_datum;
struct s_character_physics_move_input_datum;

class c_character_physics_mode_sentinel_datum
{
public:
    void initialize(bool climbing, real_point3d const * sentinel_physics_position);
    void set_sentinel_physics_position(real_point3d const * position);
    void dispose(long object_index);
    void update(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input);
    void move(s_character_physics_move_output_datum * physics_output, s_character_physics_move_input_datum const * physics_input);
    void update_animation(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input) const;
    static void snap_facing(vector3d * forward, vector3d * up, s_character_physics_update_input_datum const * physics_input);
    void set_accumulated_sentinel_physics_translation(vector3d const * translation);
    real_point3d const * get_sentinel_physics_position(void) const;

private:
    bool is_climbing(void) const;
    void update_origin(s_character_physics_update_output_datum * physics_output, s_character_physics_update_input_datum const * physics_input);

    real_point3d m_sentinel_physics_position;
    real_point3d m_last_animation_position;
    vector3d m_accumulated_sentinel_physics_translation;
    vector3d m_sentinel_velocity;
    c_animation_id m_animation_id;
    bool m_climbing;
    bool m_initialized;
    bool m_accumulated_sentinel_physics_translation_flag;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_sentinel_mode_render_debug;

/* ---------- public code */

#endif // __CHARACTER_PHYSICS_MODE_SENTINEL_H__

