#pragma once
#ifndef __MOTOR_PROGRAMS_H__
#define __MOTOR_PROGRAMS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_motor_program
{
    _motor_program_none = -1,
    _motor_program_biped_ground = 0,
    _motor_program_biped_airborne,
    _motor_program_biped_dead,
    _motor_program_biped_vehicle,
    _motor_program_biped_flying,
    _motor_program_biped_perch,
    _motor_program_biped_bunker,
    _motor_program_biped_climb,
    _motor_program_biped_leap,
    _motor_program_biped_posture,
    _motor_program_vehicle,
    _motor_program_unit_custom_animation,
    _motor_program_unit_phase,
    _motor_program_creature_ground,
    _motor_program_creature_flying,
    _motor_program_giant_scarab,
    k_motor_program_type_count
};

enum e_motor_result
{
    _motor_failed = 0,
    _motor_immediate,
    _motor_persistent,
};

enum e_motor_task
{
    _motor_task_none = -1,
    _motor_task_default = 0,
    _motor_task_infect = 22,
    _motor_task_weapon_animation = 29,
    _motor_task_weapon_stow = 30,
    _motor_task_weapon_draw = 31,
    _motor_task_animation = 37,
    _motor_task_leap = 44,
};

/* ---------- definitions */

class c_motor_request_base;
struct real_matrix4x3;
struct real_orientation;
struct s_animation_state_change_settings;

class c_motor_task;
enum e_motor_event;

struct s_motor_task_definition
{
    e_motor_task type;
    char const * name;
    e_motor_result (*submit)(long mover_index, c_motor_request_base const * request);
    bool (*predicted_resource_usage)(long mover_index, c_motor_request_base const * request);
    bool (*update)(long mover_index, c_motor_task * task);
    void (*motor_event)(long mover_index, c_motor_task * task, e_motor_event event_type);
    void (*interrupted)(long mover_index, c_motor_task * task);
    bool (*finished)(long mover_index, c_motor_task * task);
};

class c_motor_program_definition
{
public:
    c_motor_program_definition(
        bool (*activate)(long),
        void (*deactivate)(long),
        void (*program_delete)(long),
        e_motor_result (*submit)(long, c_motor_request_base const *),
        bool (*update)(long),
        e_motor_program (*move)(long),
        void (*handle_deleted_object)(long, long),
        s_motor_task_definition ** task_definition_list,
        short num_tasks,
        bool (*in_airborne_state)(long),
        short (*relaxation_state)(long),
        bool (*is_super_collidable_ragdoll)(long),
        void (*fix_transform_to_physics)(long, real_matrix4x3 *),
        void (*fix_transform_from_physics)(long, real_matrix4x3 *),
        void (*preprocess_node_orientations)(long, c_big_flags_typed_no_init<long, 256> const *, long, real_orientation *),
        void (*preprocess_root_node_matrix)(long, real_matrix4x3 *),
        bool (*validate_state_change)(long, s_animation_state_change_settings *),
        void (*render_debug)(long));

    s_motor_task_definition * find_task_definition(e_motor_task type);

    bool (*activate)(long);                                                                             // 0x00
    void (*deactivate)(long);                                                                           // 0x04
    void (*program_delete)(long);                                                                       // 0x08
    e_motor_result (*submit)(long, c_motor_request_base const *);                                       // 0x0C
    bool (*update)(long);                                                                               // 0x10
    e_motor_program (*move)(long);                                                                      // 0x14
    void (*handle_deleted_object)(long, long);                                                          // 0x18
    bool (*in_airborne_state)(long);                                                                    // 0x1C
    short (*relaxation_state)(long);                                                                    // 0x20
    bool (*is_super_collidable_ragdoll)(long);                                                          // 0x24
    void (*fix_transform_to_physics)(long, real_matrix4x3 *);                                           // 0x28
    void (*fix_transform_from_physics)(long, real_matrix4x3 *);                                         // 0x2C
    void (*preprocess_node_orientations)(long, c_big_flags_typed_no_init<long, 256> const *, long, real_orientation *); // 0x30
    void (*preprocess_root_node_matrix)(long, real_matrix4x3 *);                                        // 0x34
    bool (*validate_state_change)(long, s_animation_state_change_settings *);                           // 0x38
    void (*render_debug)(long);                                                                         // 0x3C
    s_motor_task_definition ** m_task_definition_list;                                                  // 0x40
    short m_num_tasks;                                                                                  // 0x44
};

class c_motor_program_state
{
public:
    c_motor_program_definition * definition_get(void);
    void initialize(void);
    bool set_program(long object_index, e_motor_program type);

    e_motor_program m_program_type;
    short m_generic_flags;
};

/* ---------- prototypes */

extern e_motor_result generic_motor_program_submit(long mover_index, c_motor_request_base const * request);
extern e_motor_program mover_default_program(long mover_index);
extern c_motor_program_definition * debug_motor_program_definition_get(e_motor_program program_type);

/* ---------- globals */

extern char * g_motor_program_names[k_motor_program_type_count];
extern c_motor_program_definition * g_program_definition[k_motor_program_type_count];

extern c_motor_program_definition biped_ground_program_definition;
extern c_motor_program_definition biped_airborne_program_definition;
extern c_motor_program_definition biped_dead_program_definition;
extern c_motor_program_definition biped_vehicle_program_definition;
extern c_motor_program_definition biped_flying_program_definition;
extern c_motor_program_definition biped_perch_program_definition;
extern c_motor_program_definition biped_bunker_program_definition;
extern c_motor_program_definition biped_climb_program_definition;
extern c_motor_program_definition biped_leap_program_definition;
extern c_motor_program_definition biped_posture_program_definition;
extern c_motor_program_definition vehicle_program_definition;
extern c_motor_program_definition unit_custom_animation_program_definition;
extern c_motor_program_definition unit_phase_program_definition;
extern c_motor_program_definition creature_ground_program_definition;
extern c_motor_program_definition creature_flying_program_definition;
extern c_motor_program_definition giant_scarab_program_definition;

/* ---------- public code */

#endif // __MOTOR_PROGRAMS_H__

