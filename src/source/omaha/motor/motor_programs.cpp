/* ---------- headers */

#include "omaha\motor\motor_programs.h"
#include "omaha\motor\motor_request.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\biped_definitions.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\motor_programs.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char * g_motor_program_names[k_motor_program_type_count] =
{
    "biped_ground",
    "biped_airborne",
    "biped_dead",
    "biped_vehicle",
    "biped_flying",
    "biped_perch",
    "biped_bunker",
    "biped_climb",
    "biped_leap",
    "biped_posture",
    "vehicle",
    "unit_custom_animation",
    "unit_phase",
    "creature_ground",
    "creature_flying",
    "giant_scarab"
};

c_motor_program_definition * g_program_definition[k_motor_program_type_count] =
{
    &biped_ground_program_definition,
    &biped_airborne_program_definition,
    &biped_dead_program_definition,
    &biped_vehicle_program_definition,
    &biped_flying_program_definition,
    &biped_perch_program_definition,
    &biped_bunker_program_definition,
    &biped_climb_program_definition,
    &biped_leap_program_definition,
    &biped_posture_program_definition,
    &vehicle_program_definition,
    &unit_custom_animation_program_definition,
    &unit_phase_program_definition,
    &creature_ground_program_definition,
    &creature_flying_program_definition,
    &giant_scarab_program_definition
};

/* ---------- private variables */

/* ---------- public code */

e_motor_result generic_motor_program_submit(long mover_index, c_motor_request_base const * request)
{
    object_datum * mover = static_cast<object_datum *>(object_get_and_verify_type(mover_index, _object_type_mask_mover));
    e_motor_result result = _motor_failed;

    assert_tag_debug_untracked_jul_11_2011(100, request->valid());

    c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(mover_index, &mover->mover.motor_state));
    c_motor_program_definition * program_definition = program_state->definition_get();
    s_motor_task_definition * task_definition = program_definition->find_task_definition(request->m_task);

    if (task_definition != NULL && task_definition->submit != NULL)
    {
        result = task_definition->submit(mover_index, request);
    }

    return result;
}

c_motor_program_definition::c_motor_program_definition(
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
    void (*render_debug)(long))
{
    this->activate = activate;
    this->deactivate = deactivate;
    this->program_delete = program_delete;
    this->submit = submit;
    this->update = update;
    this->move = move;
    this->handle_deleted_object = handle_deleted_object;
    m_task_definition_list = task_definition_list;
    m_num_tasks = num_tasks;
    this->in_airborne_state = in_airborne_state;
    this->relaxation_state = relaxation_state;
    this->is_super_collidable_ragdoll = is_super_collidable_ragdoll;
    this->fix_transform_to_physics = fix_transform_to_physics;
    this->fix_transform_from_physics = fix_transform_from_physics;
    this->preprocess_node_orientations = preprocess_node_orientations;
    this->preprocess_root_node_matrix = preprocess_root_node_matrix;
    this->validate_state_change = validate_state_change;
    this->render_debug = render_debug;
}

s_motor_task_definition * c_motor_program_definition::find_task_definition(e_motor_task type)
{
    s_motor_task_definition * result = NULL;

    for (short task_index = 0; task_index < m_num_tasks; task_index++)
    {
        s_motor_task_definition * task_definition = m_task_definition_list[task_index];

        if (task_definition->type == type)
        {
            result = task_definition;
            break;
        }
    }

    return result;
}

c_motor_program_definition * c_motor_program_state::definition_get(void)
{
    if (m_program_type != _motor_program_none)
    {
        assert_tag_debug_untracked_jul_11_2011(183, (m_program_type >= 0) && (m_program_type < k_motor_program_type_count));

        return debug_motor_program_definition_get(m_program_type);
    }
    else
    {
        return NULL;
    }
}

void c_motor_program_state::initialize(void)
{
    m_program_type = _motor_program_none;
    m_generic_flags = 0;
}

bool c_motor_program_state::set_program(long object_index, e_motor_program type)
{
    bool result = true;

    if (m_program_type != _motor_program_none)
    {
        c_motor_program_definition const * old_program_definition = definition_get();

        if (old_program_definition->deactivate != NULL)
        {
            old_program_definition->deactivate(object_index);
        }
    }

    m_program_type = type;

    if (type != _motor_program_none)
    {
        c_motor_program_definition const * new_program_definition = debug_motor_program_definition_get(type);

        if (new_program_definition->activate != NULL)
        {
            result = new_program_definition->activate(object_index);
        }
    }

    return result;
}

e_motor_program mover_default_program(long mover_index)
{
    object_datum const * mover = static_cast<object_datum const *>(object_get_and_verify_type(mover_index, _object_type_mask_mover));
    e_motor_program result = _motor_program_none;

    switch (mover->object.m_object_identifier.get_type())
    {
    case _object_type_biped:
        {
            biped_definition const * definition = static_cast<biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, mover->object.definition_index));

            if (definition->biped.physics.physics_flags.test(s_character_physics_definition::_flying_bit))
            {
                result = _motor_program_biped_flying;
            }
            else
            {
                result = _motor_program_biped_ground;
            }
        }
        break;
    case _object_type_vehicle:
        result = _motor_program_vehicle;
        break;
    case _object_type_giant:
        result = _motor_program_giant_scarab;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(258, "unreachable");
        break;
    }

    return result;
}

c_motor_program_definition * debug_motor_program_definition_get(e_motor_program program_type)
{
    assert_tag_debug_untracked_jul_11_2011(270, (program_type >= 0) && (program_type < k_motor_program_type_count));

    return g_program_definition[program_type];
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
