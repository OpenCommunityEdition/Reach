/* ---------- headers */

#include "omaha\camera\camera_globals.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_reference_definition global_camera_track_reference;
extern s_tag_struct_definition scalar_function_named_struct;
extern struct s_string_list_definition global_transition_functions_enum;
extern s_tag_struct_definition camera_obstruction_struct;

float g_objective_auto_switch_to_dead_cam_delay = -1.0f;
bool g_flying_camera_has_collision = true;
bool g_editor_director_mouse_wheel_speed_enabled = true;
float g_director_camera_speed_scale = 1.0f;

s_camera_globals g_camera_globals;
bool g_flying_camera_use_old_controls = false;

static s_tag_struct_legacy_vtable camera_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition camera_block_struct_definition_manual_fixup = {};
c_legacy_tag_struct_vtable_shim camera_block_struct_definition_vtable_shim(
    &camera_block_struct_definition_legacy_vtable,
    &camera_block_struct_definition_manual_fixup);

static s_tag_field camera_block_fields[] =
{
    { _field_tag_reference, "default unit camera track", &global_camera_track_reference },
    { _field_explanation, "SANDBOX", "" },
    { _field_struct, "pitch to vertical offset", &scalar_function_named_struct },
    { _field_explanation, "CAMERA UNIVERSALS", "" },
    { _field_real, "field of view:degrees" },
    { _field_real, "yaw scale" },
    { _field_real, "pitch scale" },
    { _field_real, "forward scale" },
    { _field_real, "side scale" },
    { _field_real, "up scale" },
    { _field_explanation, "DEAD CAMERA", "" },
    { _field_real, "transition time:seconds#time it takes for the camera to move from the initial distance to the final distance" },
    { _field_real, "falling death transition time:seconds#time it takes for the camera to move to its final position during a falling death" },
    { _field_real, "initial distance:wu#on the first frame after death, this is how far out of the body the camera will be" },
    { _field_real, "final distance:wu#how far from the body the camera will settle" },
    { _field_real, "dead cam z offset:wu#how far above the body the camera focuses on" },
    { _field_real, "dead cam maximum elevation:radians#the highest angle the camera can raise to (prevents it from flipping over the vertical axis)" },
    { _field_real, "dead cam movement delay:seconds#delay in tracking the killer" },
    { _field_real, "time_to_auto_switch_to_orbiting:seconds#how long the death camera lasts before auto-switching to orbiting camera" },
    { _field_real, "ignore_stick_time:seconds#how long the death camera ignores stick inputs and keeps turning towards the killer (should be non-zero because user could have died while running or looking around)" },
    { _field_real, "ignore_button_time:seconds#how long the death camera ignores shoulder button inputs and keeps turning towards the killer" },
    { _field_real, "dead camera minimum falling velocity#minimum velocity to switch to fell to death behavior (when biped is not actually falling to death)" },
    { _field_explanation, "FLYING CAMERA", "" },
    { _field_real, "maximum boost speed#the scaling factor for the left stick when the left trigger is fully depressed" },
    { _field_real, "time to maximum_boost#seconds. while pegging boost, time to reach maximum speed" },
    { _field_enum, "boost function", &global_transition_functions_enum },
    { _field_pad, "hoist", reinterpret_cast<void const *>(2) },
    { _field_real, "zoomed field of view:degrees#field of view when zoomed" },
    { _field_real, "zoomed look speed#scaling factor for look speed when zoomed" },
    { _field_real, "bounding sphere radius:wu#radius of sphere for collision" },
    { _field_real, "flying cam movement delay:seconds#how quickly the camera responds to the user's input" },
    { _field_real, "zoom transition time:seconds#how long it takes to zoom in or out" },
    { _field_real, "vertical movement time to max speed" },
    { _field_enum, "vertical movement function", &global_transition_functions_enum },
    { _field_pad, "moist", reinterpret_cast<void const *>(2) },
    { _field_real, "survival switch time:seconds#how long it takes in survival mode before switching to flying camera" },
    { _field_explanation, "ORBITING CAMERA", "" },
    { _field_real, "minimum distance:wu" },
    { _field_real, "maximum distance:wu" },
    { _field_real, "orbit cam movement delay:seconds#how quickly the camera responds to the user's input" },
    { _field_real, "orbit cam z offset:wu#how far above the object's root node to position the camera's focus point" },
    { _field_real, "orbit cam minimum elevation:radians#lowest angle the camera can be moved to" },
    { _field_real, "orbit cam maximum elevation:radians#highest angle the camera can be moved to" },
    { _field_explanation, "SAVED FILMS", "" },
    { _field_real, "max playback speed#how fast the film plays when the trigger is fully depressed" },
    { _field_real, "fade out time:seconds#how long it takes for the screen to fade out when rewinding" },
    { _field_real, "fade in time:seconds#see above" },
    { _field_explanation, "IN GAME", "" },
    { _field_real, "enter vehicle transition time:seconds#how long it takes the camera to move from first to third person when entering a vehicle" },
    { _field_real, "exit vehicle transition time:seconds#see above" },
    { _field_explanation, "CAMERA OBSTRUCTION", "" },
    { _field_struct, "obstruction", &camera_obstruction_struct },
    { _field_terminator },
};

s_tag_struct_definition camera_block_struct_definition =
{
    "camera_block",
    "camera_block",
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\camera_globals.cpp",
    219,
    { 0x5544FB06, 0xF3D04476, 0xA51F6257, 0x6BA634E2 },
    camera_block_fields,
    sizeof(s_game_globals_camera),
    "sizeof(s_game_globals_camera)",
    0,
    static_cast<unsigned long>(-1),
    -1,
    NULL, 0, NULL, 0, NULL, false,
    &camera_block_struct_definition_vtable_shim,
};

s_tag_block_definition camera_block =
{
    "camera_block",
    "camera_block",
    1,
    "1",
    &camera_block_struct_definition,
};

/* ---------- public code */

void camera_globals_reinitialize_from_tags(void)
{
    long reinitialize_seconds = 10;
    if ((game_time_get() % (reinitialize_seconds * game_tick_rate())) == 0)
    {
        camera_globals_initialize_from_tags();
    }
}

void camera_globals_initialize_from_tags(void)
{
    static s_camera_globals last_globals = g_camera_globals;

    s_camera_globals const * tag_data = reinterpret_cast<s_camera_globals const *>(
        static_cast<s_game_globals_camera const *>(
            tag_block_get_element_with_size(&scenario_get_game_globals()->camera, 0, sizeof(s_game_globals_camera)))->pad_24);

    if (g_camera_globals.camera_field_of_view_scale == last_globals.camera_field_of_view_scale)
    {
        g_camera_globals.camera_field_of_view_scale = tag_data->camera_field_of_view_scale;
    }
    if (g_camera_globals.camera_yaw_scale == last_globals.camera_yaw_scale)
    {
        g_camera_globals.camera_yaw_scale = tag_data->camera_yaw_scale;
    }
    if (g_camera_globals.camera_pitch_scale == last_globals.camera_pitch_scale)
    {
        g_camera_globals.camera_pitch_scale = tag_data->camera_pitch_scale;
    }
    if (g_camera_globals.camera_forward_scale == last_globals.camera_forward_scale)
    {
        g_camera_globals.camera_forward_scale = tag_data->camera_forward_scale;
    }
    if (g_camera_globals.camera_side_scale == last_globals.camera_side_scale)
    {
        g_camera_globals.camera_side_scale = tag_data->camera_side_scale;
    }
    if (g_camera_globals.camera_up_scale == last_globals.camera_up_scale)
    {
        g_camera_globals.camera_up_scale = tag_data->camera_up_scale;
    }
    if (g_camera_globals.dead_camera_transition_time == last_globals.dead_camera_transition_time)
    {
        g_camera_globals.dead_camera_transition_time = tag_data->dead_camera_transition_time;
    }
    if (g_camera_globals.dead_camera_falling_death_transition_time == last_globals.dead_camera_falling_death_transition_time)
    {
        g_camera_globals.dead_camera_falling_death_transition_time = tag_data->dead_camera_falling_death_transition_time;
    }
    if (g_camera_globals.dead_camera_initial_distance == last_globals.dead_camera_initial_distance)
    {
        g_camera_globals.dead_camera_initial_distance = tag_data->dead_camera_initial_distance;
    }
    if (g_camera_globals.dead_camera_final_distance == last_globals.dead_camera_final_distance)
    {
        g_camera_globals.dead_camera_final_distance = tag_data->dead_camera_final_distance;
    }
    if (g_camera_globals.dead_camera_z_offset == last_globals.dead_camera_z_offset)
    {
        g_camera_globals.dead_camera_z_offset = tag_data->dead_camera_z_offset;
    }
    if (g_camera_globals.dead_camera_maximum_elevation == last_globals.dead_camera_maximum_elevation)
    {
        g_camera_globals.dead_camera_maximum_elevation = tag_data->dead_camera_maximum_elevation;
    }
    if (g_camera_globals.dead_camera_movement_delay == last_globals.dead_camera_movement_delay)
    {
        g_camera_globals.dead_camera_movement_delay = tag_data->dead_camera_movement_delay;
    }
    if (g_camera_globals.dead_camera_time_in_seconds == last_globals.dead_camera_time_in_seconds)
    {
        g_camera_globals.dead_camera_time_in_seconds = tag_data->dead_camera_time_in_seconds;
    }
    if (g_camera_globals.dead_camera_ignore_stick_time == last_globals.dead_camera_ignore_stick_time)
    {
        g_camera_globals.dead_camera_ignore_stick_time = tag_data->dead_camera_ignore_stick_time;
    }
    if (g_camera_globals.dead_camera_ignore_button_time == last_globals.dead_camera_ignore_button_time)
    {
        g_camera_globals.dead_camera_ignore_button_time = tag_data->dead_camera_ignore_button_time;
    }
    if (g_objective_auto_switch_to_dead_cam_delay >= 0.0f)
    {
        g_camera_globals.dead_camera_time_in_seconds = g_objective_auto_switch_to_dead_cam_delay;
    }
    if (g_camera_globals.dead_camera_minimum_falling_velocity == last_globals.dead_camera_minimum_falling_velocity)
    {
        g_camera_globals.dead_camera_minimum_falling_velocity = tag_data->dead_camera_minimum_falling_velocity;
    }
    if (g_camera_globals.flying_camera_maximum_boost_speed == last_globals.flying_camera_maximum_boost_speed)
    {
        g_camera_globals.flying_camera_maximum_boost_speed = tag_data->flying_camera_maximum_boost_speed;
    }
    if (g_camera_globals.flying_camera_time_to_maximum_boost == last_globals.flying_camera_time_to_maximum_boost)
    {
        g_camera_globals.flying_camera_time_to_maximum_boost = tag_data->flying_camera_time_to_maximum_boost;
    }
    if (g_camera_globals.flying_camera_boost_transition_function == last_globals.flying_camera_boost_transition_function)
    {
        g_camera_globals.flying_camera_boost_transition_function = tag_data->flying_camera_boost_transition_function;
    }
    if (g_camera_globals.flying_camera_zoomed_field_of_view == last_globals.flying_camera_zoomed_field_of_view)
    {
        g_camera_globals.flying_camera_zoomed_field_of_view = tag_data->flying_camera_zoomed_field_of_view;
    }
    if (g_camera_globals.flying_camera_zoomed_look_speed_scale == last_globals.flying_camera_zoomed_look_speed_scale)
    {
        g_camera_globals.flying_camera_zoomed_look_speed_scale = tag_data->flying_camera_zoomed_look_speed_scale;
    }
    if (g_camera_globals.flying_camera_bounding_sphere_radius == last_globals.flying_camera_bounding_sphere_radius)
    {
        g_camera_globals.flying_camera_bounding_sphere_radius = tag_data->flying_camera_bounding_sphere_radius;
    }
    if (g_camera_globals.flying_camera_movement_delay == last_globals.flying_camera_movement_delay)
    {
        g_camera_globals.flying_camera_movement_delay = tag_data->flying_camera_movement_delay;
    }
    if (g_camera_globals.flying_camera_zoom_transition_time == last_globals.flying_camera_zoom_transition_time)
    {
        g_camera_globals.flying_camera_zoom_transition_time = tag_data->flying_camera_zoom_transition_time;
    }
    if (g_camera_globals.flying_camera_vertical_time_to_max_speed == last_globals.flying_camera_vertical_time_to_max_speed)
    {
        g_camera_globals.flying_camera_vertical_time_to_max_speed = tag_data->flying_camera_vertical_time_to_max_speed;
    }
    // The second transition check also uses the boost function (offset 0x4C).
    if (g_camera_globals.flying_camera_boost_transition_function == last_globals.flying_camera_boost_transition_function)
    {
        g_camera_globals.flying_camera_boost_transition_function = tag_data->flying_camera_boost_transition_function;
    }
    if (g_camera_globals.flying_camera_survival_switch_time == last_globals.flying_camera_survival_switch_time)
    {
        g_camera_globals.flying_camera_survival_switch_time = tag_data->flying_camera_survival_switch_time;
    }
    if (g_camera_globals.orbiting_camera_minimum_distance == last_globals.orbiting_camera_minimum_distance)
    {
        g_camera_globals.orbiting_camera_minimum_distance = tag_data->orbiting_camera_minimum_distance;
    }
    if (g_camera_globals.orbiting_camera_maximum_distance == last_globals.orbiting_camera_maximum_distance)
    {
        g_camera_globals.orbiting_camera_maximum_distance = tag_data->orbiting_camera_maximum_distance;
    }
    if (g_camera_globals.orbiting_camera_movement_delay == last_globals.orbiting_camera_movement_delay)
    {
        g_camera_globals.orbiting_camera_movement_delay = tag_data->orbiting_camera_movement_delay;
    }
    if (g_camera_globals.orbiting_camera_z_offset == last_globals.orbiting_camera_z_offset)
    {
        g_camera_globals.orbiting_camera_z_offset = tag_data->orbiting_camera_z_offset;
    }
    if (g_camera_globals.orbiting_camera_minimum_elevation == last_globals.orbiting_camera_minimum_elevation)
    {
        g_camera_globals.orbiting_camera_minimum_elevation = tag_data->orbiting_camera_minimum_elevation;
    }
    if (g_camera_globals.orbiting_camera_maximum_elevation == last_globals.orbiting_camera_maximum_elevation)
    {
        g_camera_globals.orbiting_camera_maximum_elevation = tag_data->orbiting_camera_maximum_elevation;
    }
    if (g_camera_globals.saved_film_director_max_playback_speed == last_globals.saved_film_director_max_playback_speed)
    {
        g_camera_globals.saved_film_director_max_playback_speed = tag_data->saved_film_director_max_playback_speed;
    }
    if (g_camera_globals.saved_film_rewind_fade_in_time == last_globals.saved_film_rewind_fade_in_time)
    {
        g_camera_globals.saved_film_rewind_fade_in_time = tag_data->saved_film_rewind_fade_in_time;
    }
    if (g_camera_globals.saved_film_rewind_fade_out_time == last_globals.saved_film_rewind_fade_out_time)
    {
        g_camera_globals.saved_film_rewind_fade_out_time = tag_data->saved_film_rewind_fade_out_time;
    }
    if (g_camera_globals.game_director_enter_vehicle_transition_time == last_globals.game_director_enter_vehicle_transition_time)
    {
        g_camera_globals.game_director_enter_vehicle_transition_time = tag_data->game_director_enter_vehicle_transition_time;
    }
    if (g_camera_globals.game_director_exit_vehicle_transition_time == last_globals.game_director_exit_vehicle_transition_time)
    {
        g_camera_globals.game_director_exit_vehicle_transition_time = tag_data->game_director_exit_vehicle_transition_time;
    }
    if (g_camera_globals.sandbox_obstruction.cylinder_scale == last_globals.sandbox_obstruction.cylinder_scale)
    {
        g_camera_globals.sandbox_obstruction.cylinder_scale = tag_data->sandbox_obstruction.cylinder_scale;
    }
    if (g_camera_globals.sandbox_obstruction.cone_angle == last_globals.sandbox_obstruction.cone_angle)
    {
        g_camera_globals.sandbox_obstruction.cone_angle = tag_data->sandbox_obstruction.cone_angle;
    }
    if (g_camera_globals.sandbox_obstruction.inward_acceleration == last_globals.sandbox_obstruction.inward_acceleration)
    {
        g_camera_globals.sandbox_obstruction.inward_acceleration = tag_data->sandbox_obstruction.inward_acceleration;
    }
    if (g_camera_globals.sandbox_obstruction.outward_acceleration == last_globals.sandbox_obstruction.outward_acceleration)
    {
        g_camera_globals.sandbox_obstruction.outward_acceleration = tag_data->sandbox_obstruction.outward_acceleration;
    }
    if (g_camera_globals.sandbox_obstruction.maximum_speed == last_globals.sandbox_obstruction.maximum_speed)
    {
        g_camera_globals.sandbox_obstruction.maximum_speed = tag_data->sandbox_obstruction.maximum_speed;
    }
    if (g_camera_globals.sandbox_obstruction.outward_delay == last_globals.sandbox_obstruction.outward_delay)
    {
        g_camera_globals.sandbox_obstruction.outward_delay = tag_data->sandbox_obstruction.outward_delay;
    }

    last_globals = *tag_data;
}
