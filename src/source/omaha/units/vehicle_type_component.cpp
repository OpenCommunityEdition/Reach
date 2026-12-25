#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_type_component.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\units\vehicle_type_component.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicle_auto_turret.h"
#include "omaha\units\vehicle_type_alien_fighter.h"
#include "omaha\units\vehicle_type_alien_scout.h"
#include "omaha\units\vehicle_type_base.h"
#include "omaha\units\vehicle_type_boat.h"
#include "omaha\units\vehicle_type_chopper.h"
#include "omaha\units\vehicle_type_guardian.h"
#include "omaha\units\vehicle_type_human_jeep.h"
#include "omaha\units\vehicle_type_human_plane.h"
#include "omaha\units\vehicle_type_human_tank.h"
#include "omaha\units\vehicle_type_jackal_glider.h"
#include "omaha\units\vehicle_type_mantis.h"
#include "omaha\units\vehicle_type_revenant.h"
#include "omaha\units\vehicle_type_space_fighter.h"
#include "omaha\units\vehicle_type_turret.h"
#include "omaha\units\vehicle_type_vtol.h"
#include "omaha\units\vehicle_type_wolverine.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_vehicle_type_component::reset(long vehicle_index)
{
    m_initialization_type = static_cast<char>(vehicle_get_type(vehicle_index));
    memset(m_vehicle_type_buffer, 0, sizeof(m_vehicle_type_buffer));

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->reset(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->reset(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->reset(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->reset(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->reset(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->reset(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->reset(vehicle_index);
        break;

    case _vehicle_type_turret:
        get_type_turret()->reset(vehicle_index);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->reset(vehicle_index);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->reset(vehicle_index);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->reset(vehicle_index);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->reset(vehicle_index);
        break;

    case _vehicle_type_boat:
        get_type_boat()->reset(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->reset(vehicle_index);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->reset(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(96, "unreachable");
        break;
    }
}

void c_vehicle_type_component::handled_changed_vehicle_type(long vehicle_index)
{
    s_object_data const * vehicle = static_cast<s_object_data const *>(object_get_and_verify_type(vehicle_index, _object_type_mask_vehicle));
    if (vehicle_definition_get_default_type(vehicle->definition_index) != m_initialization_type)
    {
        reset(vehicle_index);
    }
}

void c_vehicle_type_component::handle_deleted_object(long vehicle_index, long deleted_object_index)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_turret:
        get_type_turret()->handle_deleted_object(vehicle_index, deleted_object_index);
        break;

    default:
        break;
    }
}

void c_vehicle_type_component::accelerate_notify(long vehicle_index, vector3d const * linear_acceleration, vector3d const * angular_acceleration)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_vtol:
        get_type_vtol()->accelerate_notify(vehicle_index, linear_acceleration, angular_acceleration);
        break;

    default:
        break;
    }
}

void c_vehicle_type_component::set_velocity_notify(long vehicle_index, vector3d const * linear_velocity, vector3d const * angular_velocity)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_vtol:
        get_type_vtol()->set_velocity_notify(vehicle_index, linear_velocity, angular_velocity);
        break;

    default:
        break;
    }
}

float c_vehicle_type_component::get_camera_yaw_scale(long vehicle_index)
{
    float result = 1.0f;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_wolverine:
        result = get_type_wolverine()->get_camera_yaw_scale(vehicle_index);
        break;

    default:
        break;
    }

    return result;
}

void c_vehicle_type_component::offset_camera_focus_position(long vehicle_index, real_point3d * focus_position)
{
}

bool c_vehicle_type_component::apply_custom_camera(long vehicle_index, s_unit_camera_info const * camera_info, s_observer_command * observer_command)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->apply_custom_camera(vehicle_index, camera_info, observer_command);
        break;

    default:
        break;
    }

    return result;
}

bool c_vehicle_type_component::has_variable_camera_up(long vehicle_index) const
{
    return vehicle_get_type(vehicle_index) == _vehicle_type_space_fighter;
}

void c_vehicle_type_component::move(long vehicle_index)
{
}

float c_vehicle_type_component::get_turret_power_fraction(long vehicle_index)
{
    float result = 1.0f;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_wolverine:
        result = get_type_wolverine()->get_turret_power_fraction(vehicle_index);
        break;

    default:
        break;
    }

    return result;
}

void c_vehicle_type_component::adjust_gravity(long vehicle_index, float * gravity_acceleration)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_turret:
        get_type_turret()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_boat:
        get_type_boat()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->adjust_gravity(vehicle_index, gravity_acceleration);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(294, "unreachable");
        break;
    }
}

void c_vehicle_type_component::update_control(long vehicle_index)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->update_control(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->update_control(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->update_control(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->update_control(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->update_control(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->update_control(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->update_control(vehicle_index);
        break;

    case _vehicle_type_turret:
        get_type_turret()->update_control(vehicle_index);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->update_control(vehicle_index);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->update_control(vehicle_index);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->update_control(vehicle_index);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->update_control(vehicle_index);
        break;

    case _vehicle_type_boat:
        get_type_boat()->update_control(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->update_control(vehicle_index);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->update_control(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(365, "unreachable");
        break;
    }
}

bool c_vehicle_type_component::should_override_deactivation(long vehicle_index)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->should_override_deactivation(vehicle_index);
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->should_override_deactivation(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(440, "unreachable");
        break;
    }

    return result;
}

void c_vehicle_type_component::deplete_function_variables(long vehicle_index)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_turret:
        get_type_turret()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->deplete_function_variables(vehicle_index);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->deplete_function_variables(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(509, "unreachable");
        break;
    }
}

void c_vehicle_type_component::update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_turret:
        get_type_turret()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_boat:
        get_type_boat()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->update_physics(vehicle_index, instance);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->update_physics(vehicle_index, instance);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(583, "unreachable");
        break;
    }

    vehicle_try_to_join_local_physics(vehicle_index, instance);
}

bool c_vehicle_type_component::kills_riders_at_terminal_velocity(long vehicle_index)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->kills_riders_at_terminal_velocity();
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->kills_riders_at_terminal_velocity();
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(660, "unreachable");
        break;
    }

    return result;
}

bool c_vehicle_type_component::physics_disabled(long vehicle_index)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->physics_disabled(vehicle_index);
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->physics_disabled(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(735, "unreachable");
        break;
    }

    return result;
}

bool c_vehicle_type_component::is_stopped(long vehicle_index)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->is_stopped(vehicle_index);
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->is_stopped(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(810, "unreachable");
        break;
    }

    return result;
}

void c_vehicle_type_component::create_effects(long vehicle_index)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        get_type_human_tank()->create_effects(vehicle_index);
        break;

    case _vehicle_type_human_jeep:
        get_type_human_jeep()->create_effects(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        get_type_wolverine()->create_effects(vehicle_index);
        break;

    case _vehicle_type_human_plane:
        get_type_human_plane()->create_effects(vehicle_index);
        break;

    case _vehicle_type_alien_scout:
        get_type_alien_scout()->create_effects(vehicle_index);
        break;

    case _vehicle_type_jackal_glider:
        get_type_jackal_glider()->create_effects(vehicle_index);
        break;

    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->create_effects(vehicle_index);
        break;

    case _vehicle_type_turret:
        get_type_turret()->create_effects(vehicle_index);
        break;

    case _vehicle_type_mantis:
        get_type_mantis()->create_effects(vehicle_index);
        break;

    case _vehicle_type_guardian:
        get_type_guardian()->create_effects(vehicle_index);
        break;

    case _vehicle_type_vtol:
        get_type_vtol()->create_effects(vehicle_index);
        break;

    case _vehicle_type_chopper:
        get_type_chopper()->create_effects(vehicle_index);
        break;

    case _vehicle_type_boat:
        get_type_boat()->create_effects(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->create_effects(vehicle_index);
        break;

    case _vehicle_type_revenant:
        get_type_revenant()->create_effects(vehicle_index);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(883, "unreachable");
        break;
    }
}

bool c_vehicle_type_component::vector_is_upsides_down(long vehicle_index, vector3d const * vector)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->vector_is_upsides_down(vehicle_index, vector);
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->vector_is_upsides_down(vehicle_index, vector);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(959, "unreachable");
        break;
    }

    return result;
}

bool c_vehicle_type_component::compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active)
{
    bool result = false;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_tank:
        result = get_type_human_tank()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_turret:
        result = get_type_turret()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_mantis:
        result = get_type_mantis()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_guardian:
        result = get_type_guardian()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_vtol:
        result = get_type_vtol()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_boat:
        result = get_type_boat()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    case _vehicle_type_revenant:
        result = get_type_revenant()->compute_function_value(vehicle_index, function, magnitude, force_active);
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(1037, "unreachable");
        break;
    }

    return result;
}

void c_vehicle_type_component::start_trick(long vehicle_index, long trick_type)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_alien_fighter:
        get_type_alien_fighter()->start_trick(vehicle_index, trick_type);
        break;

    case _vehicle_type_space_fighter:
        get_type_space_fighter()->start_trick(vehicle_index, trick_type);
        break;

    default:
        break;
    }
}

bool c_vehicle_type_component::is_running_trick(long vehicle_index)
{
    bool result;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->is_running_trick(vehicle_index);
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->is_running_trick(vehicle_index);
        break;

    default:
        result = false;
        break;
    }

    return result;
}

void c_vehicle_type_component::get_trick_reference_up(long vehicle_index, vector3d * reference_up)
{
    reinterpret_cast<c_vehicle_type_base *>(m_vehicle_type_buffer)->get_trick_reference_up(vehicle_index, reference_up);
}

void c_vehicle_type_component::get_trick_reference_frame(long vehicle_index, real_matrix4x3 * reference_frame) const
{
    reinterpret_cast<c_vehicle_type_base const *>(m_vehicle_type_buffer)->get_trick_reference_frame(vehicle_index, reference_frame);
}

void c_vehicle_type_component::get_trick_desired_transform(long vehicle_index, real_matrix4x3 * desired_transform) const
{
    reinterpret_cast<c_vehicle_type_base const *>(m_vehicle_type_buffer)->get_trick_desired_transform(vehicle_index, desired_transform);
}

void c_vehicle_type_component::finished_trick(long vehicle_index, matrix3x3 const * orientation)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_space_fighter:
        get_type_space_fighter()->finished_trick(vehicle_index, orientation);
        break;

    default:
        break;
    }
}

s_unit_trick_definition const * c_vehicle_type_component::get_current_trick_definition(long vehicle_index) const
{
    return reinterpret_cast<c_vehicle_type_base const *>(m_vehicle_type_buffer)->get_current_trick_definition(vehicle_index);
}

long c_vehicle_type_component::get_trick_ticks_left(long vehicle_index) const
{
    return reinterpret_cast<c_vehicle_type_base const *>(m_vehicle_type_buffer)->get_trick_ticks_left(vehicle_index);
}

c_vehicle_auto_turret * c_vehicle_type_component::get_auto_turret(long vehicle_index)
{
    c_vehicle_auto_turret * auto_turret = NULL;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_turret:
        auto_turret = get_type_turret()->get_auto_turret();
        break;

    case _vehicle_type_guardian:
        auto_turret = get_type_guardian()->get_auto_turret();
        break;

    default:
        break;
    }

    return auto_turret;
}

void c_vehicle_type_component::set_auto_turret_damage_owner(long vehicle_index, long damage_owner_index)
{
    c_vehicle_auto_turret * auto_turret = get_auto_turret(vehicle_index);
    if (auto_turret != NULL)
    {
        auto_turret->set_damage_owner(damage_owner_index);
    }
}

bool c_vehicle_type_component::init_auto_turret(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index)
{
    bool result = false;

    c_vehicle_auto_turret * auto_turret = get_auto_turret(vehicle_index);
    if (auto_turret != NULL)
    {
        result = auto_turret->init(vehicle_index, trigger_volume, min_range, alt_range, alt_time, creator_object_index);
    }

    return result;
}

bool c_vehicle_type_component::auto_control(long vehicle_index)
{
    bool result = false;

    c_vehicle_auto_turret * auto_turret = get_auto_turret(vehicle_index);
    if (auto_turret != NULL)
    {
        result = auto_turret->control(vehicle_index);
    }

    return result;
}

bool c_vehicle_type_component::get_auto_turret_damage_owner(long vehicle_index, s_damage_owner * damage_owner)
{
    bool result = false;

    c_vehicle_auto_turret * auto_turret = get_auto_turret(vehicle_index);
    if (auto_turret != NULL)
    {
        result = auto_turret->get_damage_owner(vehicle_index, damage_owner);
    }

    return result;
}

bool c_vehicle_type_component::is_e_braking(long vehicle_index)
{
    bool result;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->is_e_braking(vehicle_index);
        break;

    default:
        result = false;
        break;
    }

    return result;
}

bool c_vehicle_type_component::is_altitude_locked(long vehicle_index)
{
    bool result = false;

    if (vehicle_get_type(vehicle_index) == _vehicle_type_vtol)
    {
        result = get_type_vtol()->is_altitude_locked(vehicle_index);
    }

    return result;
}

void c_vehicle_type_component::force_alternate_state(long vehicle_index, bool state)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_wolverine:
        get_type_wolverine()->force_alternate_state(vehicle_index, state);
        break;

    default:
        break;
    }
}

bool c_vehicle_type_component::is_in_alternate_state(long vehicle_index)
{
    bool result;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_wolverine:
        result = get_type_wolverine()->is_in_alternate_state(vehicle_index);
        break;

    default:
        result = false;
        break;
    }

    return result;
}

float c_vehicle_type_component::get_turn(long vehicle_index)
{
    float result = 0.0f;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_alien_fighter:
        result = get_type_alien_fighter()->get_turn();
        break;

    case _vehicle_type_alien_scout:
        result = get_type_alien_scout()->get_turn();
        break;

    case _vehicle_type_chopper:
        result = get_type_chopper()->get_turn();
        break;

    case _vehicle_type_human_jeep:
        result = get_type_human_jeep()->get_turn();
        break;

    case _vehicle_type_human_plane:
        result = get_type_human_plane()->get_turn();
        break;

    case _vehicle_type_jackal_glider:
        result = get_type_jackal_glider()->get_turn();
        break;

    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->get_turn();
        break;

    case _vehicle_type_vtol:
        generate_event(_event_warning, "vehicle: animation: tried to query a turn variable source for a vtol vehicle, but for vtol this variable is undefined");
        break;

    case _vehicle_type_wolverine:
        result = get_type_wolverine()->get_turn();
        break;

    default:
        result = 0.0f;
        break;
    }

    return result;
}

void c_vehicle_type_component::force_flying(long vehicle_index)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_vtol:
        get_type_vtol()->force_flying(vehicle_index);
        break;

    default:
        break;
    }
}

void c_vehicle_type_component::notify_in_soft_ceiling(long vehicle_index, vector3d const * normal)
{
    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_space_fighter:
        get_type_space_fighter()->notify_in_soft_ceiling(vehicle_index, normal);
        break;

    default:
        break;
    }
}

long c_vehicle_type_component::get_active_soft_ceiling_normal(long vehicle_index, vector3d * normal)
{
    long result = -1;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_space_fighter:
        result = get_type_space_fighter()->get_active_soft_ceiling_normal(normal);
        break;

    default:
        break;
    }

    return result;
}

s_vehicle_engine const * c_vehicle_type_component::get_engine(long vehicle_index)
{
    s_vehicle_engine const * engine = NULL;

    switch (vehicle_get_type(vehicle_index))
    {
    case _vehicle_type_human_jeep:
        engine = get_type_human_jeep()->get_engine(vehicle_index);
        break;

    case _vehicle_type_wolverine:
        engine = get_type_wolverine()->get_engine(vehicle_index);
        break;

    case _vehicle_type_human_tank:
        engine = get_type_human_tank()->get_engine(vehicle_index);
        break;

    case _vehicle_type_chopper:
        engine = get_type_chopper()->get_engine(vehicle_index);
        break;

    case _vehicle_type_boat:
        engine = get_type_boat()->get_engine(vehicle_index);
        break;

    case _vehicle_type_revenant:
        engine = get_type_revenant()->get_engine(vehicle_index);
        break;

    default:
        break;
    }

    return engine;
}

c_vehicle_type_base * c_vehicle_type_component::get_type_base(void)
{
    return reinterpret_cast<c_vehicle_type_base *>(m_vehicle_type_buffer);
}

c_vehicle_type_human_tank * c_vehicle_type_component::get_type_human_tank(void)
{
    assert_tag_debug_untracked_jul_11_2011(1405, m_initialization_type==_vehicle_type_human_tank);
    return reinterpret_cast<c_vehicle_type_human_tank *>(m_vehicle_type_buffer);
}

c_vehicle_type_human_jeep * c_vehicle_type_component::get_type_human_jeep(void)
{
    assert_tag_debug_untracked_jul_11_2011(1414, m_initialization_type==_vehicle_type_human_jeep);
    return reinterpret_cast<c_vehicle_type_human_jeep *>(m_vehicle_type_buffer);
}

c_vehicle_type_human_plane * c_vehicle_type_component::get_type_human_plane(void)
{
    assert_tag_debug_untracked_jul_11_2011(1423, m_initialization_type==_vehicle_type_human_plane);
    return reinterpret_cast<c_vehicle_type_human_plane *>(m_vehicle_type_buffer);
}

c_vehicle_type_wolverine * c_vehicle_type_component::get_type_wolverine(void)
{
    assert_tag_debug_untracked_jul_11_2011(1432, m_initialization_type==_vehicle_type_wolverine);
    return reinterpret_cast<c_vehicle_type_wolverine *>(m_vehicle_type_buffer);
}

c_vehicle_type_alien_fighter * c_vehicle_type_component::get_type_alien_fighter(void)
{
    assert_tag_debug_untracked_jul_11_2011(1441, m_initialization_type==_vehicle_type_alien_fighter);
    return reinterpret_cast<c_vehicle_type_alien_fighter *>(m_vehicle_type_buffer);
}

c_vehicle_type_alien_scout * c_vehicle_type_component::get_type_alien_scout(void)
{
    assert_tag_debug_untracked_jul_11_2011(1450, m_initialization_type==_vehicle_type_alien_scout);
    return reinterpret_cast<c_vehicle_type_alien_scout *>(m_vehicle_type_buffer);
}

c_vehicle_type_jackal_glider * c_vehicle_type_component::get_type_jackal_glider(void)
{
    assert_tag_debug_untracked_jul_11_2011(1459, m_initialization_type==_vehicle_type_jackal_glider);
    return reinterpret_cast<c_vehicle_type_jackal_glider *>(m_vehicle_type_buffer);
}

c_vehicle_type_turret * c_vehicle_type_component::get_type_turret(void)
{
    assert_tag_debug_untracked_jul_11_2011(1468, m_initialization_type==_vehicle_type_turret);
    return reinterpret_cast<c_vehicle_type_turret *>(m_vehicle_type_buffer);
}

c_vehicle_type_mantis * c_vehicle_type_component::get_type_mantis(void)
{
    assert_tag_debug_untracked_jul_11_2011(1477, m_initialization_type==_vehicle_type_mantis);
    return reinterpret_cast<c_vehicle_type_mantis *>(m_vehicle_type_buffer);
}

c_vehicle_type_guardian * c_vehicle_type_component::get_type_guardian(void)
{
    assert_tag_debug_untracked_jul_11_2011(1486, m_initialization_type==_vehicle_type_guardian);
    return reinterpret_cast<c_vehicle_type_guardian *>(m_vehicle_type_buffer);
}

c_vehicle_type_vtol * c_vehicle_type_component::get_type_vtol(void)
{
    assert_tag_debug_untracked_jul_11_2011(1498, m_initialization_type==_vehicle_type_vtol);
    return reinterpret_cast<c_vehicle_type_vtol *>(m_vehicle_type_buffer);
}

c_vehicle_type_chopper * c_vehicle_type_component::get_type_chopper(void)
{
    assert_tag_debug_untracked_jul_11_2011(1507, m_initialization_type==_vehicle_type_chopper);
    return reinterpret_cast<c_vehicle_type_chopper *>(m_vehicle_type_buffer);
}

c_vehicle_type_boat * c_vehicle_type_component::get_type_boat(void)
{
    assert_tag_debug_untracked_jul_11_2011(1516, m_initialization_type==_vehicle_type_boat);
    return reinterpret_cast<c_vehicle_type_boat *>(m_vehicle_type_buffer);
}

c_vehicle_type_space_fighter * c_vehicle_type_component::get_type_space_fighter(void)
{
    assert_tag_debug_untracked_jul_11_2011(1525, m_initialization_type==_vehicle_type_space_fighter);
    return reinterpret_cast<c_vehicle_type_space_fighter *>(m_vehicle_type_buffer);
}

c_vehicle_type_revenant * c_vehicle_type_component::get_type_revenant(void)
{
    assert_tag_debug_untracked_jul_11_2011(1534, m_initialization_type==_vehicle_type_revenant);
    return reinterpret_cast<c_vehicle_type_revenant *>(m_vehicle_type_buffer);
}

/* ---------- private code */
