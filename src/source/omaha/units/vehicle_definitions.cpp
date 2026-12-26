#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\vehicle_definitions.cpp"

/* ---------- headers */

#include "omaha\units\vehicle_definitions.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\units\vehicle_boat_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\vehicle_definitions_v1.h"

/* ---------- constants */

static e_vehicle_type const k_vehicle_type_none = static_cast<e_vehicle_type>(k_vehicle_type_count + 1);

/* ---------- definitions */

/* ---------- prototypes */

char * vtol_speed_interpolated_blockl_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
bool vehicle_postprocess(long tag_index, bool for_editor);
bool vehicle_human_tank_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_human_jeep_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_human_plane_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_wolverine_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_alien_scout_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_jackal_glider_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_alien_fighter_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_turret_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_mantis_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_guardian_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_vtol_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_chopper_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_boat_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_space_fighter_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_revenant_block_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_control_steering_postprocess(long tag_index, void * address, bool for_editor);
bool vehicle_control_turning_postprocess(long tag_index, void * address, bool for_editor);

/* ---------- globals */

extern s_tag_reference_definition global_damage_effect_or_response_definition_reference;
extern s_tag_reference_definition global_effect_reference;
extern s_tag_reference_definition global_sound_reference;
extern s_tag_struct_definition havok_vehicle_physics_struct;
extern s_tag_struct_definition walker_physics_struct;
extern s_tag_struct_definition global_vehicle_engine_struct;
extern s_tag_struct_definition scalar_function_named_struct;
extern s_tag_block_definition unit_trick_definition_block;
extern s_tag_block_definition boat_engine_definition_block;
extern s_string_list_definition player_training_vehicle_type_enum;
extern s_tag_field vehicle_definition_fields_v1[];

static s_tag_struct_legacy_vtable const steering_animation_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const steering_animation_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim steering_animation_struct_vtable_shim(&steering_animation_struct_legacy_vtable, &steering_animation_struct_manual_fixup);

static s_tag_struct_legacy_vtable const engine_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const engine_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim engine_function_struct_vtable_shim(&engine_function_struct_legacy_vtable, &engine_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable const vehicle_steering_control_struct_legacy_vtable = { 0, vehicle_control_steering_postprocess };
static s_tag_struct_manual_fixup_definition const vehicle_steering_control_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vehicle_steering_control_struct_vtable_shim(&vehicle_steering_control_struct_legacy_vtable, &vehicle_steering_control_struct_manual_fixup);

static s_tag_struct_legacy_vtable const vehicle_turning_control_struct_legacy_vtable = { 0, vehicle_control_turning_postprocess };
static s_tag_struct_manual_fixup_definition const vehicle_turning_control_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vehicle_turning_control_struct_vtable_shim(&vehicle_turning_control_struct_legacy_vtable, &vehicle_turning_control_struct_manual_fixup);

static s_tag_struct_legacy_vtable const human_tank_struct_legacy_vtable = { 0, vehicle_human_tank_block_postprocess };
static s_tag_struct_manual_fixup_definition const human_tank_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim human_tank_struct_vtable_shim(&human_tank_struct_legacy_vtable, &human_tank_struct_manual_fixup);

static s_tag_struct_legacy_vtable const human_jeep_block_struct_definition_legacy_vtable = { 0, vehicle_human_jeep_block_postprocess };
static s_tag_struct_manual_fixup_definition const human_jeep_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim human_jeep_block_struct_definition_vtable_shim(&human_jeep_block_struct_definition_legacy_vtable, &human_jeep_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const wolverine_block_struct_definition_legacy_vtable = { 0, vehicle_wolverine_block_postprocess };
static s_tag_struct_manual_fixup_definition const wolverine_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim wolverine_block_struct_definition_vtable_shim(&wolverine_block_struct_definition_legacy_vtable, &wolverine_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const human_plane_block_struct_definition_legacy_vtable = { 0, vehicle_human_plane_block_postprocess };
static s_tag_struct_manual_fixup_definition const human_plane_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim human_plane_block_struct_definition_vtable_shim(&human_plane_block_struct_definition_legacy_vtable, &human_plane_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const alien_scout_block_struct_definition_legacy_vtable = { 0, vehicle_alien_scout_block_postprocess };
static s_tag_struct_manual_fixup_definition const alien_scout_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim alien_scout_block_struct_definition_vtable_shim(&alien_scout_block_struct_definition_legacy_vtable, &alien_scout_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const flight_surface_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const flight_surface_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim flight_surface_struct_vtable_shim(&flight_surface_struct_legacy_vtable, &flight_surface_struct_manual_fixup);

static s_tag_struct_legacy_vtable const jackal_glider_drag_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const jackal_glider_drag_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim jackal_glider_drag_struct_vtable_shim(&jackal_glider_drag_struct_legacy_vtable, &jackal_glider_drag_struct_manual_fixup);

static s_tag_struct_legacy_vtable const jackal_glider_block_struct_definition_legacy_vtable = { 0, vehicle_jackal_glider_block_postprocess };
static s_tag_struct_manual_fixup_definition const jackal_glider_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim jackal_glider_block_struct_definition_vtable_shim(&jackal_glider_block_struct_definition_legacy_vtable, &jackal_glider_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const alien_fighter_block_struct_definition_legacy_vtable = { 0, vehicle_alien_fighter_block_postprocess };
static s_tag_struct_manual_fixup_definition const alien_fighter_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim alien_fighter_block_struct_definition_vtable_shim(&alien_fighter_block_struct_definition_legacy_vtable, &alien_fighter_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const turret_block_struct_definition_legacy_vtable = { 0, vehicle_turret_block_postprocess };
static s_tag_struct_manual_fixup_definition const turret_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim turret_block_struct_definition_vtable_shim(&turret_block_struct_definition_legacy_vtable, &turret_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const mantis_block_struct_definition_legacy_vtable = { 0, vehicle_mantis_block_postprocess };
static s_tag_struct_manual_fixup_definition const mantis_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim mantis_block_struct_definition_vtable_shim(&mantis_block_struct_definition_legacy_vtable, &mantis_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const guardian_block_struct_definition_legacy_vtable = { 0, vehicle_guardian_block_postprocess };
static s_tag_struct_manual_fixup_definition const guardian_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim guardian_block_struct_definition_vtable_shim(&guardian_block_struct_definition_legacy_vtable, &guardian_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const vtol_descent_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vtol_descent_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vtol_descent_function_struct_vtable_shim(&vtol_descent_function_struct_legacy_vtable, &vtol_descent_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable const vtol_speed_interpolated_block_struct_definition_legacy_vtable = { 0, 0, 0, 0, 0, vtol_speed_interpolated_blockl_format };
static s_tag_struct_manual_fixup_definition const vtol_speed_interpolated_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vtol_speed_interpolated_block_struct_definition_vtable_shim(&vtol_speed_interpolated_block_struct_definition_legacy_vtable, &vtol_speed_interpolated_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const vtol_block_struct_definition_legacy_vtable = { 0, vehicle_vtol_block_postprocess };
static s_tag_struct_manual_fixup_definition const vtol_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vtol_block_struct_definition_vtable_shim(&vtol_block_struct_definition_legacy_vtable, &vtol_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const chopper_block_struct_definition_legacy_vtable = { 0, vehicle_chopper_block_postprocess };
static s_tag_struct_manual_fixup_definition const chopper_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim chopper_block_struct_definition_vtable_shim(&chopper_block_struct_definition_legacy_vtable, &chopper_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const boat_block_struct_definition_legacy_vtable = { 0, vehicle_boat_block_postprocess };
static s_tag_struct_manual_fixup_definition const boat_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim boat_block_struct_definition_vtable_shim(&boat_block_struct_definition_legacy_vtable, &boat_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const space_fighter_block_struct_definition_legacy_vtable = { 0, vehicle_space_fighter_postprocess };
static s_tag_struct_manual_fixup_definition const space_fighter_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim space_fighter_block_struct_definition_vtable_shim(&space_fighter_block_struct_definition_legacy_vtable, &space_fighter_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const revenant_block_struct_definition_legacy_vtable = { 0, vehicle_revenant_block_postprocess };
static s_tag_struct_manual_fixup_definition const revenant_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim revenant_block_struct_definition_vtable_shim(&revenant_block_struct_definition_legacy_vtable, &revenant_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const vehicle_physics_types_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vehicle_physics_types_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vehicle_physics_types_struct_vtable_shim(&vehicle_physics_types_struct_legacy_vtable, &vehicle_physics_types_struct_manual_fixup);

static char const * const vehicle_flags_strings[] =
{
    "no friction w/driver",
    "autoaim when teamless",
    "ai weapon cannot rotate",
    "ai does not require driver",
    "ai driver enable",
    "ai driver flying",
    "ai driver can-sidestep",
    "ai driver hovering",
    "noncombat vehicle",
    "causes collision damage",
    "huge vehicle physics group",
    "enable wheelie-popping hack",
    "ai auto turret",
};

static s_string_list_definition vehicle_flags =
{
    "vehicle_flags", NUMBEROF(vehicle_flags_strings), vehicle_flags_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 89 },
};

static char const * const vehicle_size_enum_strings[] =
{
    "small",
    "large",
};

static s_string_list_definition vehicle_size_enum =
{
    "vehicle_size_enum", NUMBEROF(vehicle_size_enum_strings), vehicle_size_enum_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 110 },
};

static char const * const alien_scout_specific_type_enum_strings[] =
{
    "none",
    "ghost",
    "spectre",
    "wraith",
    "hover craft",
};

static s_string_list_definition alien_scout_specific_type_enum =
{
    "alien_scout_specific_type_enum", NUMBEROF(alien_scout_specific_type_enum_strings), alien_scout_specific_type_enum_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 116 },
};

static char const * const alien_scout_flags_strings[] =
{
    "locked camera",
};

static s_string_list_definition alien_scout_flags =
{
    "alien_scout_flags", NUMBEROF(alien_scout_flags_strings), alien_scout_flags_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 125 },
};

static char const * const global_vehicle_function_string_list_strings[] =
{
    "speed_absolute",
    "speed_forward",
    "speed_backward",
    "slide_absolute",
    "slide_left",
    "slide_right",
    "speed_slide_maximum",
    "turn_absolute",
    "turn_left",
    "turn_right",
    "jump",
    "boost",
    "in_reverse",
    "abs_throttle",
    "velocity_air",
    "velocity_water",
    "velocity_ground",
    "velocity_forward",
    "velocity_left",
    "velocity_up",
    "left_tread_position",
    "right_tread_position",
    "left_tread_velocity",
    "right_tread_velocity",
    "front_left_tire_position",
    "front_right_tire_position",
    "back_left_tire_position",
    "back_right_tire_position",
    "front_left_tire_velocity",
    "front_right_tire_velocity",
    "back_left_tire_velocity",
    "back_right_tire_velocity",
    "wingtip_contrail",
    "thrust",
    "hover",
    "engine_power",
    "engine_power_left",
    "engine_power_right",
    "engine_cruising",
    "engine_rpm",
    "engine_turbo",
    "wingtip_contrail_new",
    "mean_antigrav",
    "emitting",
    "tread_grind",
    "surge",
    "phase",
    "anti_gravity_strength",
    "anti_gravity_engine_position",
    "front_wheels_ground_speed_fraction",
    "rear_wheels_ground_speed_fraction",
    "flying",
    "landing",
    "taking_off",
};

s_string_list_definition global_vehicle_function_string_list =
{
    "global_vehicle_function_string_list", NUMBEROF(global_vehicle_function_string_list_strings), global_vehicle_function_string_list_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 188 },
};

static char const * const dimensions_enum_strings[] =
{
    "foward",
    "left",
    "up",
};

static s_string_list_definition dimensions_enum =
{
    "dimensions_enum", NUMBEROF(dimensions_enum_strings), dimensions_enum_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 334 },
};

static char const * const turret_flags_strings[] =
{
    "powered by parent#this is basicly a flag for the wolverine.  This turret pops up when the wolverine activates",
    "idles in default position#this turret holds its default position instead of swinging freely when not controlled",
    "reverse yaw motor direction",
    "reverse pitch motor direction",
    "reverse elevate motor direction",
};

static s_string_list_definition turret_flags =
{
    "turret_flags", NUMBEROF(turret_flags_strings), turret_flags_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 451 },
};

static char const * const boat_flags_strings[] =
{
    "brick on throttle#use this for torpedoes",
    "use tank controls",
};

static s_string_list_definition boat_flags =
{
    "boat_flags", NUMBEROF(boat_flags_strings), boat_flags_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 639 },
};

static char const * const space_fighter_turn_back_flags_strings[] =
{
    "turn back to tangent",
};

static s_string_list_definition space_fighter_turn_back_flags =
{
    "space_fighter_turn_back_flags", NUMBEROF(space_fighter_turn_back_flags_strings), space_fighter_turn_back_flags_strings, 0, 0,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 660 },
};

static s_tag_field steering_animation_struct_fields[] =
{
    { _field_explanation, "steering animation and interpolation\n", "This data controls the depiction of steering \nthrough animation - not the vehicles ability to turn\ninterpolation scale= how much we interpolate between steering poses.\nmax angle= max animated steering angle change allowed per tick.\n" },
    { _field_real, "interpolation scale#1= heavy interp. of steering animations" },
    { _field_angle, "max angle#non-zero= max angle delta per frame" },
    { _field_terminator },
};

static s_tag_struct_definition steering_animation_struct =
{
    "steering_animation_struct", "steering_animation_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 190,
    { 0xA551DA10, 0x1D3F4100, 0x9C4C60D2, 0x46D74662 },
    steering_animation_struct_fields, sizeof(s_vehicle_steering_animation_definition), "sizeof(s_vehicle_steering_animation_definition)", 0,
    'stam', -1, 0, 0, 0, 0, 0, false, &steering_animation_struct_vtable_shim,
};

static s_tag_field engine_function_struct_fields[] =
{
    { _field_string_id, "object function damage region#this is the name of the region by which we gauge the overall damage of the vehicle" },
    { _field_real, "min anti gravity engine speed#speed at which engine position funciton  moves.  value of 1 means goes from 0-1 in 1 second" },
    { _field_real, "max anti gravity engine speed#speed at which engine position funciton  moves.  value of 1 means goes from 0-1 in 1 second" },
    { _field_real, "engine speed acceleration#strictly used for object funtion. in 0-1 space" },
    { _field_real, "maximum vehicle speed#function is capped by speed of the vehicle. So when we slow down for any reason we see the function go down" },
    { _field_terminator },
};

static s_tag_struct_definition engine_function_struct =
{
    "engine_function_struct", "engine_function_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 203,
    { 0xFAE37480, 0x13E14F26, 0xA1CB57D9, 0xD755D2D0 },
    engine_function_struct_fields, sizeof(s_engine_function_definition), "sizeof(s_engine_function_definition)", 0,
    'agfs', -1, 0, 0, 0, 0, 0, false, &engine_function_struct_vtable_shim,
};

static s_tag_field vehicle_steering_control_struct_fields[] =
{
    { _field_explanation, "steering overdampening", "when the steering is off by more than the cusp angle\nthe steering will overcompensate more and more.  when it\nis less, it overcompensates less and less.  the exponent\nshould be something in the neighborhood of 2.0\n" },
    { _field_real, "overdampen cusp angle:degrees" },
    { _field_real, "overdampen exponent" },
    { _field_terminator },
};

static s_tag_struct_definition vehicle_steering_control_struct =
{
    "vehicle_steering_control_struct", "vehicle_steering_control_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 214,
    { 0x2B36CF56, 0x040E4806, 0xAE2A1F64, 0x89A6F9B2 },
    vehicle_steering_control_struct_fields, sizeof(s_vehicle_steering_control_definition), "sizeof(s_vehicle_steering_control_definition)", 0,
    'vsct', sizeof(s_vehicle_steering_control_definition), 0, 0, 0, 0, 0, false, &vehicle_steering_control_struct_vtable_shim,
};

static s_tag_field vehicle_turning_control_struct_fields[] =
{
    { _field_explanation, "turning", "" },
    { _field_real, "maximum left turn" },
    { _field_real, "maximum right turn (negative)" },
    { _field_real, "turn rate" },
    { _field_terminator },
};

static s_tag_struct_definition vehicle_turning_control_struct =
{
    "vehicle_turning_control_struct", "vehicle_turning_control_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 227,
    { 0x36D7646B, 0xE70A47D1, 0x98AF489E, 0x9B5C63F1 },
    vehicle_turning_control_struct_fields, sizeof(s_vehicle_turning_control_definition), "sizeof(s_vehicle_turning_control_definition)", 0,
    'vtct', sizeof(s_vehicle_turning_control_definition), 0, 0, 0, 0, 0, false, &vehicle_turning_control_struct_vtable_shim,
};

static s_tag_field human_tank_struct_fields[] =
{
    { _field_angle, "forward arc#outside of this arc the vehicle reverse direciton, around 110 degrees seems to be nice..." },
    { _field_angle, "perpendicular forward arc#this is the value of forward arc when turned sideways.  We interpolate from forward arc to this value when camera becomes perpendicular to the vehicle" },
    { _field_real, "flip window#seconds" },
    { _field_real, "pegged fraction#0-1" },
    { _field_real, "forward turn scale#think of this as oversteer" },
    { _field_real, "reverse turn scale#think of this as oversteer" },
    { _field_explanation, "forward differential", "how quickly the differential reaches it's target and what the ratio is" },
    { _field_real, "maximum left differential" },
    { _field_real, "maximum right differential" },
    { _field_real, "differential acceleration" },
    { _field_real, "differential deceleration" },
    { _field_explanation, "reverse differential", "how quickly the differential reaches it's target and what the ratio is" },
    { _field_real, "maximum left reverse differential" },
    { _field_real, "maximum right reverse differential" },
    { _field_real, "differential reverse acceleration" },
    { _field_real, "differential reverse deceleration" },
    { _field_struct, "engine", &global_vehicle_engine_struct },
    { _field_explanation, "wheel circumferance", "" },
    { _field_real, "wheel circumferance" },
    { _field_real, "gravity adjust#0-1 fraction by which we scale gravity that is not along the ground plane" },
    { _field_terminator },
};

static s_tag_struct_definition human_tank_struct =
{
    "human_tank_struct", "human_tank_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 239,
    { 0x7AD171CF, 0x889B48FF, 0x9B3677D4, 0xF2E74E3B },
    human_tank_struct_fields, sizeof(s_vehicle_human_tank_definition), "sizeof(s_vehicle_human_tank_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &human_tank_struct_vtable_shim,
};

static s_tag_block_definition human_tank_block =
{
    "human_tank_block", "human_tank_block", 1, "1", &human_tank_struct,
};

static s_tag_field human_jeep_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_struct, "engine", &global_vehicle_engine_struct },
    { _field_block, "boat engine", &boat_engine_definition_block },
    { _field_explanation, "wheel circumferance", "" },
    { _field_real, "wheel circumferance" },
    { _field_real, "gravity adjust#0-1 fraction by which we scale gravity that is not along the ground plane" },
    { _field_terminator },
};

static s_tag_struct_definition human_jeep_block_struct_definition =
{
    "human_jeep_block", "human_jeep_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 261,
    { 0xE8B7F68B, 0x63C644C7, 0xBE98A235, 0x1AD78551 },
    human_jeep_block_struct_definition_fields, sizeof(s_vehicle_human_jeep_definition), "sizeof(s_vehicle_human_jeep_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &human_jeep_block_struct_definition_vtable_shim,
};

static s_tag_block_definition human_jeep_block =
{
    "human_jeep_block", "human_jeep_block", 1, "1", &human_jeep_block_struct_definition,
};

static s_tag_field wolverine_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_struct, "engine", &global_vehicle_engine_struct },
    { _field_explanation, "wheel circumferance", "" },
    { _field_real, "wheel circumferance" },
    { _field_real, "gravity adjust#0-1 fraction by which we scale gravity that is not along the ground plane" },
    { _field_explanation, "deployed mode", "" },
    { _field_real, "turret deployment time:seconds#time it takes for turret and support legs to deploy" },
    { _field_real, "turret holster time:seconds#time it takes for turret and support legs to pack up" },
    { _field_real, "runtime inverse turret deployment time!*" },
    { _field_real, "runtime inverse turret holster time!*" },
    { _field_real, "deployed camera yaw scale." },
    { _field_terminator },
};

static s_tag_struct_definition wolverine_block_struct_definition =
{
    "wolverine_block", "wolverine_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 274,
    { 0xABB7F68B, 0xCBC644C7, 0xB028A235, 0x1AAC8551 },
    wolverine_block_struct_definition_fields, sizeof(s_vehicle_wolverine_definition), "sizeof(s_vehicle_wolverine_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &wolverine_block_struct_definition_vtable_shim,
};

static s_tag_block_definition wolverine_block =
{
    "wolverine_block", "wolverine_block", 1, "1", &wolverine_block_struct_definition,
};

static s_tag_field human_plane_block_struct_definition_fields[] =
{
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_real, "maximum up rise" },
    { _field_real, "maximum down rise" },
    { _field_real, "rise acceleration" },
    { _field_real, "rise deceleration" },
    { _field_explanation, "human plane tuning variables", "" },
    { _field_real, "flying torque scale#big vehicles need to scale this down.  0 defaults to 1, which is generally a good value." },
    { _field_real, "air friction deceleration#human plane physics only. 0 is nothing.  1 is like thowing the engine to full reverse" },
    { _field_real, "thrust scale#human plane physics only. 0 is default (1)" },
    { _field_real, "turn rate scale when boosting#this was originally added for the sentinel enforce, but I could see other uses. 0 defaults to 1" },
    { _field_real, "maximum roll#0 defaults to 90 degrees" },
    { _field_struct, "steering animation", &steering_animation_struct },
    { _field_terminator },
};

static s_tag_struct_definition human_plane_block_struct_definition =
{
    "human_plane_block", "human_plane_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 293,
    { 0x3F025A0A, 0x7D8B4893, 0xBEE5EAF1, 0x42591680 },
    human_plane_block_struct_definition_fields, sizeof(s_vehicle_human_plane_definition), "sizeof(s_vehicle_human_plane_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &human_plane_block_struct_definition_vtable_shim,
};

static s_tag_block_definition human_plane_block =
{
    "human_plane_block", "human_plane_block", 1, "1", &human_plane_block_struct_definition,
};

static s_tag_field alien_scout_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_real, "slide speed at top speed:wu/s#the slide speeds are interpolated down to this value, reaching it when the vehicle is moving at its top speed" },
    { _field_explanation, "specific types", "different types are treated differently alien scout controller" },
    { _field_char_enum, "specific type", &alien_scout_specific_type_enum },
    { _field_byte_flags, "flags", &alien_scout_flags },
    { _field_pad, "NPBE", reinterpret_cast<void const *>(2) },
    { _field_real, "drag coeficient" },
    { _field_real, "constant deceleration" },
    { _field_real, "torque scale#0 defaults to 1" },
    { _field_explanation, "engine object function", "" },
    { _field_struct, "engine gravity function", &engine_function_struct },
    { _field_explanation, "contrail object function", "" },
    { _field_struct, "contrail gravity function", &engine_function_struct },
    { _field_explanation, "engine rotation function", "" },
    { _field_real_bounds, "gear rotation speed#cycles per second idle to full throttle" },
    { _field_struct, "steering animation", &steering_animation_struct },
    { _field_terminator },
};

static s_tag_struct_definition alien_scout_block_struct_definition =
{
    "alien_scout_block", "alien_scout_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 309,
    { 0x44F7199E, 0x44564222, 0xB555F347, 0x2AE7DC1C },
    alien_scout_block_struct_definition_fields, sizeof(s_vehicle_alien_scout_definition), "sizeof(s_vehicle_alien_scout_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &alien_scout_block_struct_definition_vtable_shim,
};

static s_tag_block_definition alien_scout_block =
{
    "alien_scout_block", "alien_scout_block", 1, "1", &alien_scout_block_struct_definition,
};

static s_tag_field flight_surface_struct_fields[] =
{
    { _field_char_enum, "offset axis", &dimensions_enum },
    { _field_char_enum, "pivot axis", &dimensions_enum },
    { _field_char_enum, "rotation axis", &dimensions_enum },
    { _field_char_enum, "normal axis", &dimensions_enum },
    { _field_real, "offset distance" },
    { _field_real, "pivot distance" },
    { _field_explanation, "normal force", "force= k*CEILING(SQR(q*velocity), function_ceiling)" },
    { _field_real, "q" },
    { _field_real, "k" },
    { _field_real, "function ceiling" },
    { _field_angle, "maximum angle" },
    { _field_real, "render debug radius" },
    { _field_terminator },
};

static s_tag_struct_definition flight_surface_struct =
{
    "flight_surface_struct", "flight_surface_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 341,
    { 0xFAEAB480, 0x1A314F26, 0xA1C012D9, 0xD7ABD2D0 },
    flight_surface_struct_fields, sizeof(s_flight_surface_definition), "sizeof(s_flight_surface_definition)", 0,
    'fsst', -1, 0, 0, 0, 0, 0, false, &flight_surface_struct_vtable_shim,
};

static s_tag_field jackal_glider_drag_struct_fields[] =
{
    { _field_explanation, "drag", "drag= k*SQR(q*velocity) + constant deceleration" },
    { _field_real, "q" },
    { _field_real, "k" },
    { _field_real, "constant deceleration" },
    { _field_terminator },
};

static s_tag_struct_definition jackal_glider_drag_struct =
{
    "jackal_glider_drag_struct", "jackal_glider_drag_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 361,
    { 0xFAEAB498, 0x1A314FAB, 0xACD012D9, 0xD7ABD2D0 },
    jackal_glider_drag_struct_fields, sizeof(s_vehicle_jackal_glider_drag_definition), "sizeof(s_vehicle_jackal_glider_drag_definition)", 0,
    'jgdd', -1, 0, 0, 0, 0, 0, false, &jackal_glider_drag_struct_vtable_shim,
};

static s_tag_field jackal_glider_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_real, "torque scale#0 defaults to 1" },
    { _field_explanation, "engine object function", "" },
    { _field_struct, "engine object function", &engine_function_struct },
    { _field_explanation, "contrail object function", "" },
    { _field_struct, "contrail object function", &engine_function_struct },
    { _field_struct, "steering animation", &steering_animation_struct },
    { _field_real, "flying velocity threshold" },
    { _field_angle, "flying look threshold#degrees" },
    { _field_real, "flying hover threshold" },
    { _field_real, "grounded hover threshold" },
    { _field_real, "landing grounded time" },
    { _field_angle, "ground turn radius#degrees" },
    { _field_real, "ground acceleration#wu/sec" },
    { _field_explanation, "wing lift", "lift_force= k*CEILING(SQR(q*forward_velocity), function_ceiling)" },
    { _field_real, "wing lift q" },
    { _field_real, "wing lift k" },
    { _field_real, "wing lift function ceiling" },
    { _field_real, "aileron to angular acceleartion scale" },
    { _field_angle, "aileron yaw tilt angle" },
    { _field_explanation, "wing", "" },
    { _field_struct, "wing surface", &flight_surface_struct },
    { _field_explanation, "ailerons", "" },
    { _field_struct, "aileron surface", &flight_surface_struct },
    { _field_explanation, "elevator", "" },
    { _field_struct, "elevator surface", &flight_surface_struct },
    { _field_explanation, "tail", "" },
    { _field_struct, "tail surface", &flight_surface_struct },
    { _field_explanation, "rudder", "" },
    { _field_struct, "rudder surface", &flight_surface_struct },
    { _field_explanation, "taxi", "" },
    { _field_struct, "taxi surface", &flight_surface_struct },
    { _field_explanation, "ground drag", "" },
    { _field_struct, "ground drag struct", &jackal_glider_drag_struct },
    { _field_explanation, "air drag", "" },
    { _field_struct, "air drag struct", &jackal_glider_drag_struct },
    { _field_explanation, "takeoff drag", "" },
    { _field_struct, "takeoff drag struct", &jackal_glider_drag_struct },
    { _field_terminator },
};

static s_tag_struct_definition jackal_glider_block_struct_definition =
{
    "jackal_glider_block", "jackal_glider_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 371,
    { 0x6ABC199E, 0x12A64A22, 0xB555CB17, 0x2B13DC3C },
    jackal_glider_block_struct_definition_fields, sizeof(s_vehicle_jackal_glider_definition), "sizeof(s_vehicle_jackal_glider_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &jackal_glider_block_struct_definition_vtable_shim,
};

static s_tag_block_definition jackal_glider_block =
{
    "jackal_glider_block", "jackal_glider_block", 1, "1", &jackal_glider_block_struct_definition,
};

static s_tag_field alien_fighter_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_explanation, "torque scale", "how hard the vehicle trys to rotate to it's desired rotation" },
    { _field_real, "flying torque scale#big vehicles need to scale this down.  0 defaults to 1, which is generally a good value." },
    { _field_explanation, "fixed gun offset", "this offset will be aligned to the units aiming vector instead of the vehicle forward vector" },
    { _field_angle, "fixed gun yaw" },
    { _field_angle, "fixed gun pitch" },
    { _field_explanation, "alien fighter trick variables", "" },
    { _field_real, "maximum trick frequency" },
    { _field_real, "loop trick duration" },
    { _field_real, "roll trick duration" },
    { _field_explanation, "alien fighter fake flight control", "" },
    { _field_real, "zero gravity speed" },
    { _field_real, "full gravity speed" },
    { _field_real, "strafe boost scale" },
    { _field_real, "off stick deceleration scale" },
    { _field_real, "cruising throttle" },
    { _field_real, "dive speed scale" },
    { _field_terminator },
};

static s_tag_struct_definition alien_fighter_block_struct_definition =
{
    "alien_fighter_block", "alien_fighter_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 424,
    { 0x1F64F81E, 0x24D64BCB, 0x828FBA10, 0xABC09BAB },
    alien_fighter_block_struct_definition_fields, sizeof(s_vehicle_alien_fighter_definition), "sizeof(s_vehicle_alien_fighter_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &alien_fighter_block_struct_definition_vtable_shim,
};

static s_tag_block_definition alien_fighter_block =
{
    "alien_fighter_block", "alien_fighter_block", 1, "1", &alien_fighter_block_struct_definition,
};

static s_tag_field turret_block_struct_definition_fields[] =
{
    { _field_word_flags, "flags", &turret_flags },
    { _field_pad, "pad", reinterpret_cast<void const *>(2) },
    { _field_string_id, "physical yaw node" },
    { _field_string_id, "physical pitch node" },
    { _field_string_id, "physical elevate node#this is specificly for the wolverine which has a turret which pops up when you use it." },
    { _field_angle, "operating elevation angle#angle which elevate node is set to in order to operate" },
    { _field_terminator },
};

static s_tag_struct_definition turret_block_struct_definition =
{
    "turret_block", "turret_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 460,
    { 0xA788CE59, 0xB2AC4121, 0xA7387B57, 0xA01A73CD },
    turret_block_struct_definition_fields, sizeof(s_vehicle_turret_definition), "sizeof(s_vehicle_turret_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &turret_block_struct_definition_vtable_shim,
};

static s_tag_block_definition turret_block =
{
    "turret_block", "turret_block", 1, "1", &turret_block_struct_definition,
};

static s_tag_field mantis_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_struct, "walker physics", &walker_physics_struct },
    { _field_real, "walk cycle pause#fraction of walkcycle at end for pause" },
    { _field_short_integer, "stable planted legs#number of legs mantis needs planted to be considered stable." },
    { _field_pad, "pad", reinterpret_cast<void const *>(2) },
    { _field_real, "time without plant buffer#seconds" },
    { _field_real, "not along up gravity scale#0-1" },
    { _field_real, "speed acceleration limit" },
    { _field_real, "speed acceleration match scale" },
    { _field_real, "slide acceleration limit" },
    { _field_real, "slide acceleration match scale" },
    { _field_real, "turn acceleration limit" },
    { _field_real, "turn acceleration match scale" },
    { _field_explanation, "jumping", "" },
    { _field_real, "jump set time#seconds" },
    { _field_real, "jump set interpolation fraction#0-1, portion of set time spent interpolating into neutral stance" },
    { _field_real, "jump leap time#seconds" },
    { _field_real, "jump recovery time#seconds" },
    { _field_real, "jump recovery fraction#0-1, portion of recovery time spent interpolating into neutral stance" },
    { _field_real, "jump leg set distance#WU, amount foot moves up to get ready to jump" },
    { _field_real, "jump leg distance#WU, amount foot moves down when jumping" },
    { _field_terminator },
};

static s_tag_struct_definition mantis_block_struct_definition =
{
    "mantis_block", "mantis_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 472,
    { 0x3D5289E7, 0xE2554038, 0xA70B311D, 0xAAE49B2B },
    mantis_block_struct_definition_fields, sizeof(s_vehicle_mantis_definition), "sizeof(s_vehicle_mantis_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &mantis_block_struct_definition_vtable_shim,
};

static s_tag_block_definition mantis_block =
{
    "mantis_block", "mantis_block", 1, "1", &mantis_block_struct_definition,
};

static s_tag_field guardian_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_real, "torque scale#0 defaults to 1" },
    { _field_real, "anti-gravity force z-offset" },
    { _field_terminator },
};

static s_tag_struct_definition guardian_block_struct_definition =
{
    "guardian_block", "guardian_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 503,
    { 0x3A5289E7, 0xE34740B8, 0xA7CB311D, 0xDAE40875 },
    guardian_block_struct_definition_fields, sizeof(s_vehicle_guardian_definition), "sizeof(s_vehicle_guardian_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &guardian_block_struct_definition_vtable_shim,
};

static s_tag_block_definition guardian_block =
{
    "guardian_block", "guardian_block", 1, "1", &guardian_block_struct_definition,
};

static s_tag_field vtol_descent_function_struct_fields[] =
{
    { _field_struct, "descent to boost", &scalar_function_named_struct },
    { _field_real, "max downward speed:wu/s", 0, reinterpret_cast<void const *>('fn**') },
    { _field_terminator },
};

static s_tag_struct_definition vtol_descent_function_struct =
{
    "vtol_descent_function_struct", "vtol_descent_function_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 514,
    { 0x54DB0E84, 0x09D24B82, 0xA95666A4, 0x8EE43895 },
    vtol_descent_function_struct_fields, sizeof(s_vtol_descent_function), "sizeof(s_vtol_descent_function)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &vtol_descent_function_struct_vtable_shim,
};

static s_tag_field vtol_speed_interpolated_block_struct_definition_fields[] =
{
    { _field_real, "rotor damping#maxes out around 30" },
    { _field_real, "maximum left acceleration" },
    { _field_real, "maximum forward acceleration" },
    { _field_real, "drag coeficient" },
    { _field_real, "constant deceleration" },
    { _field_real, "magic angular acc exp#magic force that torques vehicle back towards up" },
    { _field_real, "magic angular acc scale#magic force that torques vehicle back towards up" },
    { _field_real, "magic angular acc k#magic force that torques vehicle back towards up" },
    { _field_terminator },
};

static s_tag_struct_definition vtol_speed_interpolated_block_struct_definition =
{
    "vtol_speed_interpolated_block", "vtol_speed_interpolated_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 536,
    { 0xAFF3D8BD, 0x88B445AB, 0x371E3BEE, 0x2D8D25EE },
    vtol_speed_interpolated_block_struct_definition_fields, sizeof(s_vehicle_vtol_interpolated_parameters), "sizeof(s_vehicle_vtol_interpolated_parameters)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &vtol_speed_interpolated_block_struct_definition_vtable_shim,
};

static s_tag_block_definition vtol_speed_interpolated_block =
{
    "vtol_speed_interpolated_block", "vtol_speed_interpolated_block", 2, "2", &vtol_speed_interpolated_block_struct_definition,
};

static s_tag_field vtol_block_struct_definition_fields[] =
{
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('amkr') },
    { _field_string_id, "left lift marker" },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('amkr') },
    { _field_string_id, "right lift marker" },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('amkr') },
    { _field_string_id, "thrust marker" },
    { _field_struct, "trigger to throttle", &scalar_function_named_struct },
    { _field_struct, "descent to boost", &vtol_descent_function_struct },
    { _field_explanation, "minimum and maximum up acceleration", "" },
    { _field_real, "maximum up acceleration" },
    { _field_real, "maximum down acceleration" },
    { _field_real, "vertical deceleration time:seconds#after accelerating vertically, take this long to bleed off the throttle" },
    { _field_explanation, "lift arm pivot", "this simulates the engines being on a pivot like on an osprey.  This helps better cradle the center of mass." },
    { _field_real, "lift arm pivot length" },
    { _field_explanation, "turn, left and forward accelerations", "" },
    { _field_real, "maximum turn acceleration" },
    { _field_real, "turn acceleration gain" },
    { _field_explanation, "interpolation parameters", "these parameters control the interpolation between the two elements in the speed interpolation block" },
    { _field_real, "interpolation speed domain" },
    { _field_explanation, "funciton explanation", "acc= INTERPOLATION_ACC(ceiling(throttle, SPEED_TROTTLE_CEILING(speed))), speed+= acc, interpolation= A_B_INTERPOLATION(speed)" },
    { _field_struct, "SPEED_TROTTLE_CEILING()", &scalar_function_named_struct },
    { _field_struct, "INTERPOLATION_ACC()", &scalar_function_named_struct },
    { _field_struct, "A_B_INTERPOLATION() interpolation mapping", &scalar_function_named_struct },
    { _field_block, "speed interpolated parameters", &vtol_speed_interpolated_block },
    { _field_angle, "lift angles acc#how fast can the engine animations accelerate their turn in degress/SQR(sec)" },
    { _field_angle, "render lift angles acc#how fast can the engine animations accelerate their turn in degress/SQR(sec)" },
    { _field_real, "alt. lock offset coefficient#scalar for altitude lock based on distance to target - higher numbers reach the target more quickly but may cause bounciness" },
    { _field_real, "alt. lock velocity coefficient#scalar for altitude lock based on velocity.  Acts like friction, trying to remove vertical velocity from the system" },
    { _field_explanation, "prop rotation", "propeller speed data to drive propeller animations" },
    { _field_real_bounds, "prop rotation speed#cycles per second idle to full throttle" },
    { _field_explanation, "landing", "" },
    { _field_real, "landing time:s#how long we must maintain the landing state in order to land" },
    { _field_real, "takeoff time:s#how long it takes to leave the landed state" },
    { _field_real, "landing linear velocity:wu/s#must be under this linear velocity to enter/maintain landing state" },
    { _field_real, "landing angular velocity:rad/s#must be under this angular velocity to enter/maintain landing state" },
    { _field_terminator },
};

static s_tag_struct_definition vtol_block_struct_definition =
{
    "vtol_block", "vtol_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 552,
    { 0x3FF3D8BD, 0x885445AB, 0xA71E3BEE, 0x6D8D25EE },
    vtol_block_struct_definition_fields, sizeof(s_vehicle_vtol_definition), "sizeof(s_vehicle_vtol_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &vtol_block_struct_definition_vtable_shim,
};

static s_tag_block_definition vtol_block =
{
    "vtol_block", "vtol_block", 1, "1", &vtol_block_struct_definition,
};

static s_tag_field chopper_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_struct, "engine", &global_vehicle_engine_struct },
    { _field_explanation, "wheel circumferance", "" },
    { _field_real, "wheel circumferance" },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('amkr') },
    { _field_string_id, "rotation marker" },
    { _field_real, "magic turning scale#scale up the magic force" },
    { _field_real, "magic turning acc#(degrees/pow(sec,2))rate at which the turning tries to accelerate" },
    { _field_real, "magic turning max vel.#(degrees/sec)rate at which vehicl tries to turn" },
    { _field_real, "magic turning exponent#turn_acc=delta^exp" },
    { _field_real, "bank to slide ratio#(WU/sec)the slide velocity at which we achieve full bank" },
    { _field_real, "bank slide exponent" },
    { _field_real, "bank to turn ratio#(WU/sec)the slide velocity at which we achieve full bank" },
    { _field_real, "bank turn exponent" },
    { _field_real, "bank fraction#fraction of possible tire drop when we bank. 0 is full bank 1 is no bank." },
    { _field_real, "bank rate#bank fraction velocity. (0-1 fraction / sec)" },
    { _field_real, "wheel accel#acceleration of the wheel towards the engine speed" },
    { _field_real, "gyroscopic damping#0==none, 30==damn near full damping" },
    { _field_terminator },
};

static s_tag_struct_definition chopper_block_struct_definition =
{
    "chopper_block", "chopper_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 613,
    { 0x83DF59C4, 0xC84947A4, 0x9CF064DB, 0x032894CC },
    chopper_block_struct_definition_fields, sizeof(s_vehicle_chopper_definition), "sizeof(s_vehicle_chopper_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &chopper_block_struct_definition_vtable_shim,
};

static s_tag_block_definition chopper_block =
{
    "chopper_block", "chopper_block", 1, "1", &chopper_block_struct_definition,
};

static s_tag_field boat_block_struct_definition_fields[] =
{
    { _field_byte_flags, "flags", &boat_flags },
    { _field_pad, "blah", reinterpret_cast<void const *>(3) },
    { _field_angle, "tank control forward arc:degrees#only used when 'use tank controls' is checked above" },
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_real, "gravity scale#0 means 0.  How hard is it to type 1?" },
    { _field_struct, "engine", &global_vehicle_engine_struct },
    { _field_block, "boat engine", &boat_engine_definition_block },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('amkr') },
    { _field_string_id, "hull marker name#the name of the hull surface used to spew effects along the hull of the vehicle." },
    { _field_terminator },
};

static s_tag_struct_definition boat_block_struct_definition =
{
    "boat_block", "boat_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 645,
    { 0xDC1EBF40, 0xF37D4D6F, 0x93B188D5, 0x27A035CC },
    boat_block_struct_definition_fields, sizeof(s_vehicle_boat_definition), "sizeof(s_vehicle_boat_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &boat_block_struct_definition_vtable_shim,
};

static s_tag_block_definition boat_block =
{
    "boat_block", "boat_block", 1, "1", &boat_block_struct_definition,
};

static s_tag_field space_fighter_block_struct_definition_fields[] =
{
    { _field_struct, "steering control", &vehicle_steering_control_struct },
    { _field_struct, "turning control", &vehicle_turning_control_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "full throttle speed:wu/s#maximum speed when throttle = 1.0" },
    { _field_real, "neutral throttle speed:wu/s#speed when throttle = 0.0" },
    { _field_real, "reverse throttle speed:wu/s#speed when throttle = -1.0" },
    { _field_real, "speed acceleration:wu/s/s" },
    { _field_real, "speed deceleration:wu/s/s" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_explanation, "torque scale", "how hard the vehicle trys to rotate to it's desired rotation" },
    { _field_real, "flying torque scale#big vehicles need to scale this down.  0 defaults to 1, which is generally a good value." },
    { _field_explanation, "fixed gun offset", "this offset will be aligned to the units aiming vector instead of the vehicle forward vector" },
    { _field_angle, "fixed gun yaw" },
    { _field_angle, "fixed gun pitch" },
    { _field_explanation, "alien fighter trick variables", "" },
    { _field_real, "maximum trick frequency" },
    { _field_real, "loop trick duration" },
    { _field_real, "roll trick duration" },
    { _field_explanation, "alien fighter fake flight control", "" },
    { _field_real, "strafe boost scale" },
    { _field_real, "off stick deceleration scale" },
    { _field_real, "dive speed scale" },
    { _field_angle, "roll max velocity:deg/sec#max angular velocity for user-input roll" },
    { _field_angle, "roll acceleration:deg/sec/sec#acceleration for user-input roll" },
    { _field_angle, "roll deceleration:deg/sec/sec#deceleration for user-input roll (when the user releases the stick)" },
    { _field_real_fraction, "roll smoothing fraction#if non-zero, when the desired velocity change is less than this fraction of the acceleration, starts interpolating the maximum acceleration towards zero.\r\nYou can think of this as a time in seconds where if the velocity would reach its target in this amount of time or less, it will start taking longer." },
    { _field_explanation, "autolevel", "" },
    { _field_real, "autolevel time:s#how long you must not rotate (roll, pitch, yaw) before autoleveling kicks in" },
    { _field_angle, "autolevel pitch cutoff:degrees#if the ship is pitched outside of this range, autoleveling will not happen.  The effect is also scaled as the pitch approaches this angle" },
    { _field_angle, "autolevel max velocity:degrees/sec#maximum angular velocity for autoleveling" },
    { _field_angle, "autolevel max acceleration:deg/sec/sec#maximum acceleration for autoleveling" },
    { _field_angle, "autolevel max user ang. vel.:deg/sec#autolevel can continue to happen if the user is desiring an angular velocity lower than this" },
    { _field_real, "autolevel spring k#controls relationship between displacement and acceleration - higher values mean faster acceleration when the desired position is far from current position" },
    { _field_real, "autolevel spring c#controls relationship between velocity and friction - higher values will slow the system down, lower values may let the system oscillate" },
    { _field_explanation, "cosmetic roll", "" },
    { _field_real, "cosmetic roll scale#desired roll = delta yaw X scale" },
    { _field_angle, "cosmetic roll max bank:degrees#maximum cosmetic roll angle" },
    { _field_angle, "cosmetic roll max velocity:deg/sec#maximum angular velocity that cosmetic roll can achieve" },
    { _field_angle, "cosmetic roll acceleration:deg/sec/sec#maximum angular acceleration for cosmetic roll" },
    { _field_real, "cosmetic roll spring k#controls relationship between displacement and acceleration - higher values mean faster acceleration when the desired position is far from current position" },
    { _field_real, "cosmetic roll spring c#controls relationship between velocity and friction - higher values will slow the system down, lower values may let the system oscillate" },
    { _field_explanation, "turn deceleration", "" },
    { _field_angle, "turn deceleration threshold:deg/sec#turn deceleration kicks in when turning faster than this" },
    { _field_real_fraction, "turn deceleration fraction#when turning at the maximum rate, throttle is limited to this value" },
    { _field_explanation, "soft ceiling turn back", "parameters for controlling turing back from soft ceilings" },
    { _field_long_flags, "turn back flags", &space_fighter_turn_back_flags },
    { _field_real, "turn back latched period" },
    { _field_struct, "turn back distance to turn rate", &scalar_function_named_struct },
    { _field_terminator },
};

static s_tag_struct_definition space_fighter_block_struct_definition =
{
    "space_fighter_block", "space_fighter_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 665,
    { 0xCE661634, 0x027B499C, 0xBFBD2CC1, 0xEFAAA320 },
    space_fighter_block_struct_definition_fields, sizeof(s_vehicle_space_fighter_definition), "sizeof(s_vehicle_space_fighter_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &space_fighter_block_struct_definition_vtable_shim,
};

static s_tag_block_definition space_fighter_block =
{
    "space_fighter_block", "space_fighter_block", 1, "1", &space_fighter_block_struct_definition,
};

static s_tag_field revenant_block_struct_definition_fields[] =
{
    { _field_struct, "tank block", &human_tank_struct },
    { _field_explanation, "velocity control variables", "" },
    { _field_real, "maximum forward speed" },
    { _field_real, "maximum reverse speed" },
    { _field_real, "speed acceleration" },
    { _field_real, "speed deceleration" },
    { _field_real, "maximum left slide" },
    { _field_real, "maximum right slide" },
    { _field_real, "slide acceleration" },
    { _field_real, "slide deceleration" },
    { _field_struct, "steering animation", &steering_animation_struct },
    { _field_explanation, "specific types", "different types are treated differently alien scout controller" },
    { _field_char_enum, "specific type", &alien_scout_specific_type_enum },
    { _field_real, "drag coeficient" },
    { _field_real, "constant deceleration" },
    { _field_real, "torque scale#0 defaults to 1" },
    { _field_pad, "BLURBY", reinterpret_cast<void const *>(3) },
    { _field_terminator },
};

static s_tag_struct_definition revenant_block_struct_definition =
{
    "revenant_block", "revenant_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 722,
    { 0xF532AD7A, 0x164C4A28, 0x905A8AA1, 0xD0038D15 },
    revenant_block_struct_definition_fields, sizeof(s_vehicle_revenant_definition), "sizeof(s_vehicle_revenant_definition)", 0,
    -1, -1, 0, 0, 0, 0, 0, false, &revenant_block_struct_definition_vtable_shim,
};

static s_tag_block_definition revenant_block =
{
    "revenant_block", "revenant_block", 1, "1", &revenant_block_struct_definition,
};

static s_tag_field vehicle_physics_types_struct_fields[] =
{
    { _field_block, "type-human_tank", &human_tank_block },
    { _field_block, "type-human_jeep", &human_jeep_block },
    { _field_block, "type-human_plane", &human_plane_block },
    { _field_block, "type-wolverine", &wolverine_block },
    { _field_block, "type-alien_scout", &alien_scout_block },
    { _field_block, "type-alien_fighter", &alien_fighter_block },
    { _field_block, "type-turret", &turret_block },
    { _field_block, "type-mantis", &mantis_block },
    { _field_block, "type-vtol", &vtol_block },
    { _field_block, "type-chopper", &chopper_block },
    { _field_block, "type-guardian", &guardian_block },
    { _field_block, "type-jackal-glider", &jackal_glider_block },
    { _field_block, "type-boat", &boat_block },
    { _field_block, "type-space-fighter", &space_fighter_block },
    { _field_block, "type-revenant", &revenant_block },
    { _field_terminator },
};

static s_tag_struct_definition vehicle_physics_types_struct =
{
    "vehicle_physics_types_struct", "vehicle_physics_types_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 745,
    { 0xC319BCC5, 0x75334227, 0x93E7A6C7, 0xCFF0752A },
    vehicle_physics_types_struct_fields, sizeof(s_vehicle_physics_types), "sizeof(s_vehicle_physics_types)", 0,
    'vpts', sizeof(s_vehicle_physics_types), 0, 0, 0, 0, 0, false, &vehicle_physics_types_struct_vtable_shim,
};

s_tag_field vehicle_definition_fields_v2[] =
{
    { _field_custom, "$$$ VEHICLE $$$", 0, reinterpret_cast<void const *>('fgrb') },
    { _field_long_flags, "flags", &vehicle_flags },
    { _field_explanation, "physics type", "define one of the following blocks for the type of physics you wish this vehicle to have." },
    { _field_struct, "physics types", &vehicle_physics_types_struct },
    { _field_explanation, "friction and antigravity points", "" },
    { _field_struct, "havok vehicle physics", &havok_vehicle_physics_struct },
    { _field_block, "tricks", &unit_trick_definition_block },
    { _field_char_enum, "player training vehicle type", &player_training_vehicle_type_enum },
    { _field_char_enum, "vehicle size#The size determine what kind of seats in larger vehicles it may occupy (i.e. small or large cargo seats)", &vehicle_size_enum },
    { _field_pad, "VQWHV", reinterpret_cast<void const *>(2) },
    { _field_real, "minimum flipping angular velocity" },
    { _field_real, "maximum flipping angular velocity" },
    { _field_real, "crouch transition time:seconds" },
    { _field_real, "HOOJYTSU!" },
    { _field_real, "seat enterance acceleration scale#how much do we scale the force the vehicle the applies down on the seat when he enters. 0 == no acceleration" },
    { _field_real, "seat exit accelersation scale#how much do we scale the force the vehicle the applies down on the seat when he exits. 0 == no acceleration" },
    { _field_real, "blur speed" },
    { _field_string_id, "flip message" },
    { _field_explanation, "sounds and effects", "" },
    { _field_tag_reference, "suspension sound", &global_sound_reference },
    { _field_tag_reference, "special effect", &global_effect_reference },
    { _field_tag_reference, "driver boost damage effect or response", &global_damage_effect_or_response_definition_reference },
    { _field_tag_reference, "rider boost damage effect or response", &global_damage_effect_or_response_definition_reference },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('fgre') },
    { _field_terminator },
};

static s_tag_struct_definition vehicle_definition_field_set[] =
{
    declare_legacy_field_set(vehicle_definition_fields_v1, "vehicle_definition_fields_v1", 320, 0, -1, load_old_vehicle_definition_v1),
    declare_legacy_field_set(vehicle_definition_fields_v2, "vehicle_definition_fields_v2", 380, 0, -1, 0),
};

static s_tag_struct_legacy_vtable const vehicle_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vehicle_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim vehicle_block_struct_definition_vtable_shim(&vehicle_block_struct_definition_legacy_vtable, &vehicle_block_struct_definition_manual_fixup);

static s_tag_struct_definition vehicle_block_struct_definition =
{
    "vehicle", "vehicle_group", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 821,
    { 0xC6A4B989, 0x09714F2B, 0xBF522976, 0xF69B2344 },
    vehicle_definition_field_set[NUMBEROF(vehicle_definition_field_set) - 1].fields,
    vehicle_definition_field_set[NUMBEROF(vehicle_definition_field_set) - 1].struct_size,
    vehicle_definition_field_set[NUMBEROF(vehicle_definition_field_set) - 1].size_string,
    vehicle_definition_field_set[NUMBEROF(vehicle_definition_field_set) - 1].alignment_bits,
    -1, -1, 0, NUMBEROF(vehicle_definition_field_set) - 1, vehicle_definition_field_set, NUMBEROF(vehicle_definition_field_set),
    NUMBEROF(vehicle_definition_field_set) > 1 ? &vehicle_definition_field_set[NUMBEROF(vehicle_definition_field_set) - 2] : 0,
    false, &vehicle_block_struct_definition_vtable_shim,
};

static s_tag_block_definition vehicle_block =
{
    "vehicle", "vehicle_block", 1, "1", &vehicle_block_struct_definition,
};

s_tag_group_legacy_vtable legacy_vehicle_vtable = { vehicle_postprocess };
s_tag_group_stream_definition legacy_vehicle_stream_definition;
s_tag_group_sync_definition legacy_vehicle_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_vehicle_vtable_shim(&legacy_vehicle_vtable, &legacy_vehicle_stream_definition, &legacy_vehicle_xsync_declaration);

s_tag_group vehicle_group =
{
    "vehicle", 3, VEHICLE_DEFINITION_TAG, 'unit', 1, false, &legacy_vehicle_vtable_shim, &vehicle_block,
};

/* ---------- public code */

char * vtol_speed_interpolated_blockl_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    csstrnzcpy(buffer, element_index == 0 ? "A - slow" : "B - fast", buffer_size);
    return buffer;
}

bool vehicle_postprocess(long tag_index, bool for_editor)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    if (vehicle->crouch_transition_time > 0.0f)
        vehicle->runtime_crouch_transition_velocity = 1.0f / vehicle->crouch_transition_time;
    else
        vehicle->runtime_crouch_transition_velocity = 1000.0f;

    if (!for_editor)
    {
        if (vehicle->flipping_angular_velocity_min < k_real_epsilon)
            vehicle->flipping_angular_velocity_min = 6.0f;
        if (vehicle->flipping_angular_velocity_max < k_real_epsilon)
            vehicle->flipping_angular_velocity_max = 22.5f;

        havok_vehicle_physics_postprocess(tag_index);
        if (vehicle_definition_get_default_type(tag_index) == k_vehicle_type_none)
            tag_block_add_element(&vehicle->physics_types.tag_blocks[_vehicle_type_turret]);
    }

    if (vehicle_definition_get_default_type(tag_index) == _vehicle_type_mantis)
    {
        walker_physics_definition_struct_postprocess(
            &const_cast<s_vehicle_mantis_definition *>(vehicle_get_mantis_definition(tag_index))->walker_physics,
            for_editor, tag_index);
    }
    return true;
}

bool vehicle_human_tank_block_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_human_jeep_block_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_human_plane_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_human_plane_definition * definition = static_cast<s_vehicle_human_plane_definition *>(address);
    if (!for_editor)
    {
        if (definition->torque_scale <= 0.0f)
            definition->torque_scale = 1.0f;
        if (definition->thrust_scale <= 0.0f)
            definition->thrust_scale = 1.0f;
        if (definition->turn_rate_scale_when_boosting <= 0.0f)
            definition->turn_rate_scale_when_boosting = 1.0f;
        if (definition->maximum_roll <= 0.0f)
            definition->maximum_roll = 90.0f;
        definition->maximum_roll *= k_degrees_to_radians;
    }
    return true;
}

bool vehicle_wolverine_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_wolverine_definition * definition = static_cast<s_vehicle_wolverine_definition *>(address);
    if (!for_editor)
    {
        if (definition->turret_deployment_time > k_real_epsilon)
            definition->runtime_inverse_turret_deployment_time = 1.0f / definition->turret_deployment_time;
        if (definition->turret_holster_time > k_real_epsilon)
            definition->runtime_inverse_turret_holster_time = 1.0f / definition->turret_holster_time;
    }
    return true;
}

bool vehicle_alien_scout_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_alien_scout_definition * definition = static_cast<s_vehicle_alien_scout_definition *>(address);
    if (!for_editor)
    {
        if (definition->torque_scale <= 0.0f)
            definition->torque_scale = 1.0f;
    }
    return true;
}

bool vehicle_jackal_glider_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_jackal_glider_definition * definition = static_cast<s_vehicle_jackal_glider_definition *>(address);
    if (!for_editor)
    {
        if (definition->torque_scale <= 0.0f)
            definition->torque_scale = 1.0f;
    }
    return true;
}

bool vehicle_alien_fighter_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_alien_fighter_definition * definition = static_cast<s_vehicle_alien_fighter_definition *>(address);
    if (!for_editor)
    {
        if (definition->torque_scale <= 0.0f)
            definition->torque_scale = 1.0f;
    }
    return true;
}

bool vehicle_turret_block_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_mantis_block_postprocess(long tag_index, void * address, bool for_editor)
{
    if (!for_editor)
    {
        s_vehicle_mantis_definition * definition = static_cast<s_vehicle_mantis_definition *>(address);
        definition->turn_acceleration_limit *= k_degrees_to_radians;
    }
    return true;
}

bool vehicle_guardian_block_postprocess(long tag_index, void * address, bool for_editor)
{
    if (!for_editor)
    {
        s_vehicle_guardian_definition * definition = static_cast<s_vehicle_guardian_definition *>(address);
        if (definition->torque_scale <= 0.0f)
            definition->torque_scale = 1.0f;
    }
    return true;
}

bool vehicle_vtol_block_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_vtol_definition * definition = static_cast<s_vehicle_vtol_definition *>(address);
    tag_block_resize(&definition->speed_interpolated_parameters, 2);
    return true;
}

bool vehicle_chopper_block_postprocess(long tag_index, void * address, bool for_editor)
{
    if (!for_editor)
    {
        s_vehicle_chopper_definition * definition = static_cast<s_vehicle_chopper_definition *>(address);
        definition->bank_to_turn_ratio *= k_degrees_to_radians;
    }
    return true;
}

bool vehicle_boat_block_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_space_fighter_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_revenant_block_postprocess(long tag_index, void * address, bool for_editor)
{
    return true;
}

bool vehicle_control_steering_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_steering_control_definition * definition = static_cast<s_vehicle_steering_control_definition *>(address);
    if (!for_editor)
    {
        if (definition->overdampen_cusp == 0.0f)
            definition->overdampen_cusp = 1.0f;
        if (definition->overdampen_exponent == 0.0f)
            definition->overdampen_exponent = 1.0f;
        definition->overdampen_cusp *= k_degrees_to_radians;
    }
    return true;
}

bool vehicle_control_turning_postprocess(long tag_index, void * address, bool for_editor)
{
    s_vehicle_turning_control_definition * definition = static_cast<s_vehicle_turning_control_definition *>(address);
    if (!for_editor)
    {
        if (definition->turn_rate < k_valid_real_epsilon)
            definition->turn_rate = 1.0f;
        definition->turn_rate *= k_degrees_to_radians;
        definition->turn.minimum_position *= k_degrees_to_radians;
        definition->turn.maximum_position *= k_degrees_to_radians;
    }
    return true;
}

void vehicle_definition_fixup(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    havok_vehicle_physics_definition_fixup(&vehicle->havok_vehicle_physics);
}

void vehicle_definition_teardown(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    havok_vehicle_physics_definition_teardown(&vehicle->havok_vehicle_physics);
}

e_vehicle_type vehicle_definition_get_default_type(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    e_vehicle_type type = k_vehicle_type_none;
    for (long index = 0; index < k_vehicle_type_count; ++index)
    {
        if (vehicle->physics_types.tag_blocks[index].count)
        {
            type = static_cast<e_vehicle_type>(index);
            break;
        }
    }
    return type;
}

s_vehicle_human_tank_definition const * vehicle_get_human_tank_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_human_tank_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_human_tank], 0, sizeof(s_vehicle_human_tank_definition)));
}

s_vehicle_human_jeep_definition const * vehicle_get_human_jeep_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_human_jeep_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_human_jeep], 0, sizeof(s_vehicle_human_jeep_definition)));
}

s_vehicle_human_plane_definition const * vehicle_get_human_plane_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_human_plane_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_human_plane], 0, sizeof(s_vehicle_human_plane_definition)));
}

s_vehicle_wolverine_definition const * vehicle_get_wolverine_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_wolverine_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_wolverine], 0, sizeof(s_vehicle_wolverine_definition)));
}

s_vehicle_jackal_glider_definition const * vehicle_get_jackal_glider_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_jackal_glider_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_jackal_glider], 0, sizeof(s_vehicle_jackal_glider_definition)));
}

s_vehicle_alien_scout_definition const * vehicle_get_alien_scout_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_alien_scout_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_alien_scout], 0, sizeof(s_vehicle_alien_scout_definition)));
}

s_vehicle_alien_fighter_definition const * vehicle_get_alien_fighter_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_alien_fighter_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_alien_fighter], 0, sizeof(s_vehicle_alien_fighter_definition)));
}

s_vehicle_turret_definition const * vehicle_get_turret_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_turret_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_turret], 0, sizeof(s_vehicle_turret_definition)));
}

s_vehicle_mantis_definition const * vehicle_get_mantis_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_mantis_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_mantis], 0, sizeof(s_vehicle_mantis_definition)));
}

s_vehicle_guardian_definition const * vehicle_get_guardian_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_guardian_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_guardian], 0, sizeof(s_vehicle_guardian_definition)));
}

s_vehicle_vtol_definition const * vehicle_get_vtol_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_vtol_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_vtol], 0, sizeof(s_vehicle_vtol_definition)));
}

s_vehicle_chopper_definition const * vehicle_get_chopper_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_chopper_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_chopper], 0, sizeof(s_vehicle_chopper_definition)));
}

s_vehicle_boat_definition const * vehicle_get_boat_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_boat_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_boat], 0, sizeof(s_vehicle_boat_definition)));
}

bool s_vehicle_boat_definition::pegs_throttle(void) const
{
    return (boat_flags & FLAG(_brick_on_throttle_bit)) != 0;
}

bool s_vehicle_boat_definition::use_tank_controls(void) const
{
    return (boat_flags & FLAG(_use_tank_controls_bit)) != 0;
}

s_vehicle_space_fighter_definition const * vehicle_get_space_fighter_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_space_fighter_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_space_fighter], 0, sizeof(s_vehicle_space_fighter_definition)));
}

s_vehicle_revenant_definition const * vehicle_get_revenant_definition(long tag_index)
{
    vehicle_definition * vehicle = static_cast<vehicle_definition *>(tag_get(VEHICLE_DEFINITION_TAG, tag_index));
    return static_cast<s_vehicle_revenant_definition const *>(
        tag_block_get_element_with_size(&vehicle->physics_types.tag_blocks[_vehicle_type_revenant], 0, sizeof(s_vehicle_revenant_definition)));
}

/* ---------- private code */
