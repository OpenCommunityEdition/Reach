/* ---------- headers */

#include <ppcintrinsics.h>

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\motor\\weapon_actions.cpp"

#include "omaha\motor\weapon_actions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\animations\animation.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\channels\animation_channel.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effects.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\cheats.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\players.h"
#include "omaha\items\equipment.h"
#include "omaha\items\equipment_definitions.h"
#include "omaha\items\items.h"
#include "omaha\items\projectiles.h"
#include "omaha\items\weapon_definitions.h"
#include "omaha\items\weapons.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\motor\action_system.h"
#include "omaha\motor\action_system_internal.h"
#include "omaha\motor\motor_animation.h"
#include "omaha\motor\motor_programs.h"
#include "omaha\motor\motor_request.h"
#include "omaha\motor\motor_system.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\character_physics.h"
#include "omaha\physics\character_physics_mode_ground.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\game_engine_events.h"
#include "omaha\sound\game_sound.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\networking\online\online_achievements.h"

/* ---------- constants */

enum
{
    MAXIMUM_NUMBER_OF_MAGAZINES_PER_WEAPON = 2,
};

enum
{
    _weapon_action_unit_msg_put_away_primary = 21,
    _weapon_action_unit_msg_put_away_secondary = 22,
    _weapon_action_unit_msg_ready_primary = 23,
    _weapon_action_unit_msg_ready_secondary = 24,
    _weapon_action_unit_msg_ready_primary_first = 25,
    _weapon_action_unit_msg_ready_secondary_first = 26,
    _weapon_action_unit_msg_ready_primary_overheated = 27,
    _weapon_action_unit_msg_ready_secondary_overheated = 28,
    _weapon_action_unit_msg_unready_primary = 29,
    _weapon_action_unit_msg_unready_secondary = 30,
    _weapon_action_unit_msg_throw_grenade = 31,
    _weapon_action_unit_msg_throw_grenade_overheated = 32,
    _weapon_action_unit_msg_throw_grenade_venting = 33,
    _weapon_action_unit_msg_throw_equipment = 34,
};

enum
{
    _throw_idle = 0,
    _throw_wind_up = 1,
    _throw_in_hand = 2,
    _throw_ending = 3,
};

enum
{
    _motor_task_grenade = 32,
    _motor_task_equipment = 33,
};

enum
{
    _string_id_default = 0,
    _string_id_reload_1 = 2,
    _string_id_reload_2 = 3,
    _string_id_primary_chamber = 4,
    _string_id_secondary_chamber = 5,
    _string_id_primary_recoil = 6,
    _string_id_secondary_recoil = 7,
    _string_id_primary_charged = 8,
    _string_id_secondary_charged = 9,
    _string_id_throw_grenade = 35,
    _string_id_throw_equipment = 36,
    _string_id_ready = 39,
    _string_id_put_away = 40,
    _string_id_go_kamikaze = 55,
    _string_id_overheated = 112,
    _string_id_vent_enter = 118,
    _string_id_vent_exit = 119,
    _string_id_vent_loop = 120,
    _string_id_vent_left_enter = 121,
    _string_id_vent_left_exit = 122,
    _string_id_vent_left_loop = 123,
    _string_id_throw_overheated = 124,
    _string_id_throw_venting_1 = 125,
    _string_id_throw_venting_2 = 126,
    _string_id_overheated_enter = 127,
    _string_id_ready_overheated = 129,
    _string_id_overheated_exit = 136,
    _string_id_unarmed = 171,
    _string_id_left_hand = 281,
    _string_id_current = 282,
    _string_id_ready_left = 406,
    _string_id_ready_left_overheated = 407,
    _string_id_put_away_left = 408,
    _string_id_reload_left_1 = 409,
    _string_id_reload_left_2 = 410,
    _string_id_secondary_left_primary_chamber = 411,
    _string_id_secondary_left_secondary_chamber = 412,
    _string_id_secondary_left_primary_recoil = 413,
    _string_id_secondary_left_secondary_recoil = 414,
    _string_id_secondary_left_primary_charged = 415,
    _string_id_secondary_left_secondary_charged = 416,
    _string_id_dual = 431,
    _string_id_overheated_left_enter = 642,
    _string_id_overheated_left = 643,
    _string_id_overheated_left_exit = 644,
    _string_id_invalid = -1,
};

enum
{
    EQUIPMENT_DEFINITION_TAG = 'eqip',
    OBJECT_DEFINITION_TAG = 'obje',
};

struct unit_weapon_pickup_result
{
    short data;
    short pad;
};

struct s_active_camo_level_definition
{
    float ding;
};

/* ---------- prototypes */

extern void unit_verify_inventory(long unit_index);
extern bool weapon_put_away(long weapon_index, bool silent, bool immediate);
extern void unit_send_message_to_first_person(long unit_index, e_unit_messages unit_message);
extern void motor_task_interrupt(long unit_index, short resource_mask_a, short resource_mask_b);
extern void weapon_stop_reload(long weapon_index, bool immediate);
extern void weapon_stop_vent(long weapon_index, bool immediate);
extern void weapon_unready(long weapon_index);
extern bool weapon_can_be_stowed(long weapon_index, long unit_index, bool allow_hide);
extern void weapon_stow(long weapon_index, long unit_index);
extern void item_hide_inventory(long item_index);
extern void unit_clear_aim_assist(long unit_index);
extern bool actor_allow_weapon_stow(long actor_index);
extern bool unit_animation_set_weapon(long unit_index, long weapon_class_name, long weapon_type_name, bool primary_weapon);
extern bool unit_animation_test_weapon(long unit_index, long desired_mode, long weapon_class_name, long weapon_type_name, bool allow_combat_override);
extern bool weapon_must_be_readied(long weapon_index);
enum e_unit_hand;
extern void unit_show_weapon_from_inventory(long weapon_index, long unit_index, e_unit_hand hand);
extern void weapon_barrel_accuracy_penalty_weapon_switch(long unit_index);
extern void aim_assist_targeting_clear(s_aim_assist_targeting_result * result);
extern bool motor_task_allow(long unit_index, e_action action, short resource_mask);
extern bool unit_acceleration_prevent_action(long unit_index);
extern bool unit_can_use_weapon(long unit_index, long weapon_index);
extern void data_mine_insert_weapon_event(char const * event_name, long unit_index, long weapon_definition_index);
extern bool weapon_can_vent(long weapon_index);
extern void weapon_vent(long weapon_index);
extern void weapon_barrel_accuracy_penalty_reload(long unit_index);
extern bool weapon_reload(long weapon_index, long magazine_index);
extern bool weapon_magazine_starting_continuous_reload(long weapon_index, short magazine_index);
extern bool weapon_reloading(long weapon_index, long magazine_index, short * rounds_loaded, short * unknown);
extern void simulation_action_unit_interrupt_reload(long unit_index, bool primary, bool secondary, bool unknown);
extern char const * object_describe(long object_index);
extern char const * tag_name_strip_path(char const * name);
extern char const * string_id_get_string_const(long id);
extern s_game_globals * scenario_get_game_globals(void);
extern s_game_globals_player_information const * player_get_global_player_information(long player_index);
extern bool weapon_prevents_grenade_throwing(long weapon_index);
extern bool weapon_prevents_equipment_throwing(long weapon_index);
extern bool action_executing(long unit_index, e_action action);
extern void action_interrupt(long unit_index, e_action action);
extern c_motor_task * motor_task_find_by_action(long unit_index, e_action action);
extern c_animation_channel * motor_animation_task_get_channel(long unit_index, c_motor_task const * task);
extern bool motor_animation_running(long unit_index, long state_name);
extern c_model_animation const * weapon_get_deterministic_first_person_animation(long weapon_index, long state_name, long * variation);
extern bool actor_override_grenade(long actor_index, long * projectile_definition_index);
extern long actor_aim_grenade(long actor_index, real_point3d const * origin, vector3d * velocity);
extern bool actor_aim_equipment(long actor_index, long equipment_index, vector3d * velocity);
extern bool actor_create_kamikaze_grenades(long actor_index);
extern void ai_handle_grenade_release(long unit_index, long projectile_index);
extern void ai_handle_equipment_release(long equipment_index, long unit_index);
extern void ai_handle_weapon_trade(long actor_index, long player_index, long weapon_index, long player_weapon_index);
extern void ai_handle_get_attention(long actor_index, long player_unit_index);
extern bool aim_assist_calculate_lead_vectors(void);
extern bool game_is_synchronous_networking(void);
extern void simulation_action_unit_grenade_initiate(long unit_index, short grenade_type);
extern void simulation_action_unit_equipment_initiate(long unit_index, long equipment_definition_index);
extern bool simulation_query_local_predictive_control(long unit_index, long control_type);
extern void simulation_request_unit_throw_release(long unit_index, short throw_type, long type_index, real_point3d const * position, vector3d const * aiming_vector);
extern void simulation_action_object_create(long object_index);
extern void simulation_request_drop_weapon(long unit_index, short weapon_set_index);
extern void object_in_early_mover_join(long parent_object_index, long child_object_index);
extern bool object_get_early_mover_local_space_velocity(long object_index, vector3d * local_velocity, vector3d * local_angular_velocity, bool include_parent, bool unused);
extern bool object_get_early_mover_local_space_velocity(long object_index, real_point3d const * position, vector3d * local_velocity, vector3d * local_angular_velocity, bool include_parent, bool unused);
extern void havok_object_set_position(long object_index, bool unused1, bool unused2, bool wake);
extern void projectile_handle_instant_networked_creation(long projectile_index);
extern void projectile_set_as_boarding(long projectile_index);
extern void projectile_attach(long projectile_index, long parent_object_index, short node_index, real_point3d const * position, s_location const * location);
extern void unit_cause_player_melee_attack(long unit_index, long melee_type, short prediction_type, float scale);
extern s_active_camo_level_definition const * unit_active_camouflage_get_level_definition(long unit_index);
extern void unit_active_camouflage_ding(long unit_index, float amount);
extern bool unit_seat_is_boarding(long unit_index, short seat_index);
extern bool unit_is_dual_wielding(long unit_index);
extern bool unit_is_busy(long unit_index);
extern void unit_inventory_drop_weapon(long unit_index, short inventory_index, e_unit_drop_type drop_type, bool desire_new_weapon);
extern void weapon_steal_goodies(long destination_weapon_index, long source_weapon_index);
extern bool unit_can_pickup_weapon(long unit_index, long weapon_index, e_weapon_addition_method add_mode, unit_weapon_pickup_result * pickup_result);
extern bool unit_test_pickup_with_mode(long unit_index, unit_weapon_pickup_result const * pickup_result, e_weapon_addition_method add_mode, short * out_resource_mask);
extern void chud_messaging_picked_up_weapon(long player_index, long weapon_definition_index);
extern e_motor_program mover_get_motor_program(long unit_index);
extern bool equipment_begin_animation_state(long equipment_index, long state_name, c_flags<e_animation_state_change_flags, unsigned short, 16, s_default_enum_string_resolver> change_flags, c_animation_playback_flags playback_flags);
extern bool player_is_local(long player_index);
extern unsigned long * get_random_seed_address(void);
extern float _real_random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, float lower, float upper);
extern float cosine(float angle);
extern float sine(float angle);
extern vector3d * rotate_vector_about_axis(vector3d * vector, vector3d const * axis, float sin_angle, float cos_angle);
extern vector3d * cross_product3d(vector3d const * a, vector3d const * b, vector3d * result);
extern vector3d * add_vectors3d(vector3d const * a, vector3d const * b, vector3d * result);
extern vector3d * subtract_vectors3d(vector3d const * a, vector3d const * b, vector3d * result);
extern vector3d * scale_vector3d(vector3d const * vector, float scale, vector3d * result);
extern vector3d * vector_from_points3d(real_point3d const * a, real_point3d const * b, vector3d * result);
extern real_point3d * point_from_line3d(real_point3d const * point, vector3d const * vector, float scale, real_point3d * result);
extern float dot_product3d(vector3d const * a, vector3d const * b);
extern float magnitude3d(vector3d const * vector);
extern float normalize3d(vector3d * vector);
extern vector3d * perpendicular3d(vector3d const * a, vector3d * result);
extern void matrix4x3_inverse(real_matrix4x3 const * matrix, real_matrix4x3 * inverse);
extern void matrix4x3_multiply(real_matrix4x3 const * a, real_matrix4x3 const * b, real_matrix4x3 * result);
extern bool valid_real_point3d(real_point3d const * point);
extern bool valid_real_normal3d(vector3d const * normal);

extern s_data_array * player_data;
extern c_animation_playback_flags const k_animation_playback_default_flags;

extern float const k_standard_interpolation_time;
extern bool g_datamine_spam_enabled;

// Forward declarations for batch 2 action callbacks referenced by s_action_definition globals
bool throw_grenade_submit(long unit_index, action_request const * request);
bool throw_grenade_update(long unit_index, e_action action_type);
void throw_grenade_finished(long unit_index, e_action action_type);
void throw_grenade_interrupt(long unit_index, e_action action_type);
bool throw_equipment_submit(long unit_index, action_request const * request);
bool throw_equipment_update(long unit_index, e_action action_type);
void throw_equipment_interrupt(long unit_index, e_action action_type);
bool unit_action_kamikaze_submit(long unit_index, action_request const * request);
void unit_action_kamikaze_event(long unit_index, e_action action_type, c_flags<e_animation_frame_event_types, unsigned long, 23, s_default_enum_string_resolver> event_flags);
bool unit_action_weapon_drop_submit(long unit_index, action_request const * request);
bool unit_action_weapon_pickup_submit(long unit_index, action_request const * request);
bool unit_action_weapon_trade_submit(long unit_index, action_request const * request);

// Prototypes for batch 1
bool unit_weapon_in_overheated_loop(long unit_index, long weapon_slot);
bool unit_weapon_in_venting_loop(long unit_index, long weapon_slot);
short unit_weapon_get_resource_mask(long unit_index, bool primary_weapon);
bool unit_action_weapon_put_away(long unit_index, e_action action, bool immediate, bool immediate_interrupt_tasks, bool silent, bool primary_weapon, bool allow_hide);
void unit_action_weapon_put_away_end(long unit_index, bool primary_weapon, bool allow_hide);
bool unit_action_weapon_stow_immediate(long unit_index, bool update_animation);
long unit_get_desired_ready_weapon_index(long unit_index, long desired_inventory_index);
void unit_action_weapon_ready(long unit_index, long desired_mode, bool immediate, bool silent, bool primary_weapon);
void unit_action_weapon_set_unarmed_animation(long unit_index, bool primary_weapon);
bool unit_action_weapon_switch_submit(long unit_index, action_request const * request);
void unit_action_weapon_switch_finished(long unit_index, e_action action_type);
bool unit_action_weapon_reaction_submit_helper(long unit_index, action_request const * request);
void unit_action_weapon_reaction_finished(long unit_index, e_action action_type);
bool unit_action_weapon_vent_submit(long unit_index, action_request const * request);
bool unit_action_weapon_vent_update(long unit_index, e_action action_type);
void unit_action_weapon_vent_finished(long unit_index, e_action action_type);
void unit_action_weapon_vent_interrupt(long unit_index, e_action action_type);
bool unit_action_weapon_reload_submit_helper(long unit_index, action_request const * request);
bool unit_action_weapon_reload_submit(long unit_index, e_action action_type, long weapon_set_index, long magazine_index);
bool unit_action_weapon_reload_update_helper(long unit_index, e_action action_type);
void unit_action_weapon_reload_interrupt_helper(long unit_index, e_action action_type);
void weapon_reload_interrupt_with_networking(long unit_index, bool interrupt_primary, bool interrupt_secondary);
bool weapon_reload_interrupt_per_weapon(long weapon_index);
bool action_stow_submit(long unit_index, action_request const * request);
bool action_draw_submit(long unit_index, action_request const * request);

/* ---------- globals */

s_action_definition g_new_unit_action_weapon_switch =
{
    &unit_action_weapon_switch_submit,
    0,
    0,
    &unit_action_weapon_switch_finished,
    0,
};

s_action_definition g_new_unit_action_weapon_reaction =
{
    &unit_action_weapon_reaction_submit_helper,
    0,
    0,
    &unit_action_weapon_reaction_finished,
    0,
};

s_action_definition g_new_unit_action_weapon_vent =
{
    &unit_action_weapon_vent_submit,
    &unit_action_weapon_vent_update,
    0,
    &unit_action_weapon_vent_finished,
    &unit_action_weapon_vent_interrupt,
};

s_action_definition g_new_unit_action_weapon_reload =
{
    &unit_action_weapon_reload_submit_helper,
    &unit_action_weapon_reload_update_helper,
    0,
    0,
    &unit_action_weapon_reload_interrupt_helper,
};

s_action_definition g_new_unit_action_grenade =
{
    &throw_grenade_submit,
    &throw_grenade_update,
    0,
    &throw_grenade_finished,
    &throw_grenade_interrupt,
};

s_action_definition g_action_equipment =
{
    &throw_equipment_submit,
    &throw_equipment_update,
    0,
    0,
    &throw_equipment_interrupt,
};

s_action_definition g_new_unit_action_kamikaze =
{
    &unit_action_kamikaze_submit,
    0,
    &unit_action_kamikaze_event,
    0,
    0,
};

s_action_definition g_new_unit_action_weapon_drop =
{
    &unit_action_weapon_drop_submit,
    0,
    0,
    0,
    0,
};

s_action_definition g_new_unit_action_weapon_pickup =
{
    &unit_action_weapon_pickup_submit,
    0,
    0,
    0,
    0,
};

s_action_definition g_new_unit_action_weapon_trade =
{
    &unit_action_weapon_trade_submit,
    0,
    0,
    0,
    0,
};

s_action_definition g_action_stow =
{
    &action_stow_submit,
    0,
    0,
    0,
    0,
};

s_action_definition g_action_draw =
{
    &action_draw_submit,
    0,
    0,
    0,
    0,
};

/* ---------- helpers */

#define weapon_get(weapon_index) \
    static_cast<weapon_datum *>(object_get_and_verify_type((weapon_index), _object_type_mask_weapon))

#define unit_action_state_get(unit_index, unit) \
    static_cast<s_action_state *>(object_header_block_get((unit_index), &(unit)->mover.action_state_storage))

#define unit_get_current_primary_weapon(unit_index) \
    unit_inventory_get_weapon((unit_index), unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary])

#define unit_get_current_secondary_weapon(unit_index) \
    unit_inventory_get_weapon((unit_index), unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary])

/* ---------- public code */

bool unit_weapon_in_overheated_loop(long unit_index, long weapon_slot)
{
    bool overheated = false;
    long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_slot]);
    if (weapon_index != NONE)
    {
        weapon_datum * weapon = weapon_get(weapon_index);
        overheated = weapon->state.flags.test(_weapon_overheated_bit) && !weapon->state.flags.test(_weapon_overheated_exit_bit);
    }
    return overheated;
}

bool unit_weapon_in_venting_loop(long unit_index, long weapon_slot)
{
    bool venting = false;
    long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_slot]);
    if (weapon_index != NONE)
    {
        weapon_datum * weapon = weapon_get(weapon_index);
        venting = (weapon->state.vent_state == 1) || (weapon->state.vent_state == 2);
    }
    return venting;
}

short unit_weapon_get_resource_mask(long unit_index, bool primary_weapon)
{
    unit_datum * unit = unit_get(unit_index);
    short motor_resource_mask;
    if (primary_weapon)
    {
        if (unit->desired_weapon_set.weapon_indices[_unit_weapon_set_secondary] == NONE)
        {
            motor_resource_mask = 12;
        }
        else
        {
            motor_resource_mask = 4;
        }
    }
    else
    {
        motor_resource_mask = 8;
    }
    return motor_resource_mask;
}

bool unit_action_weapon_put_away(long unit_index, e_action action, bool immediate, bool immediate_interrupt_tasks, bool silent, bool primary_weapon, bool allow_hide)
{
    long weapon_set_index = primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary;
    long current_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
    bool finished = true;
    unit_verify_inventory(unit_index);
    if (current_weapon_index != NONE)
    {
        long animation_name = primary_weapon ? _string_id_put_away : _string_id_put_away_left;
        e_motor_resource resource = primary_weapon ? _motor_resource_primary_impulse : _motor_resource_secondary_impulse;
        c_animation_channel * channel = motor_animation_resource_get_channel(unit_index, resource);
        if (channel->get_impulse_name() == animation_name && !immediate)
        {
            finished = false;
        }
        else if (silent && immediate)
        {
            finished = true;
        }
        else if (weapon_put_away(current_weapon_index, silent, immediate))
        {
            unit_unzoom(unit_index, false);
            if (!silent)
            {
                unit_send_message_to_first_person(unit_index, static_cast<e_unit_messages>(primary_weapon ? _weapon_action_unit_msg_put_away_primary : _weapon_action_unit_msg_put_away_secondary));
            }
            if (immediate)
            {
                if (immediate_interrupt_tasks)
                {
                    short motor_resource_mask = unit_weapon_get_resource_mask(unit_index, primary_weapon);
                    motor_task_interrupt(unit_index, motor_resource_mask, motor_resource_mask);
                }
                finished = true;
            }
            else
            {
                c_motor_request_weapon_animation motor_request;
                motor_request.setup(
                    action,
                    animation_name,
                    primary_weapon ? k_unit_animation_current_weapon_config : k_unit_animation_secondary_weapon_only,
                    k_standard_interpolation_time);
                motor_request.set_force(true);
                finished = motor_system_submit(unit_index, &motor_request) == _motor_failed;
            }
        }
        if (finished)
        {
            unit_action_weapon_put_away_end(unit_index, primary_weapon, allow_hide);
        }
    }
    assert_tag_debug_untracked_jul_11_2011(212, !immediate || finished);
    return finished;
}

void unit_action_weapon_put_away_end(long unit_index, bool primary_weapon, bool allow_hide)
{
    long weapon_set_index = primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary;
    long current_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
    if (current_weapon_index != NONE)
    {
        unit_datum * unit = unit_get(unit_index);
        weapon_stop_reload(current_weapon_index, false);
        weapon_stop_vent(current_weapon_index, false);
        weapon_put_away(current_weapon_index, false, true);
        weapon_unready(current_weapon_index);
        if (weapon_can_be_stowed(current_weapon_index, unit_index, allow_hide))
        {
            weapon_stow(current_weapon_index, unit_index);
        }
        else
        {
            item_hide_inventory(current_weapon_index);
        }
        unit->unit.current_weapon_set.weapon_indices[weapon_set_index] = NONE;
        unit_clear_aim_assist(unit_index);
        unit_send_message_to_first_person(unit_index, static_cast<e_unit_messages>(primary_weapon ? _weapon_action_unit_msg_unready_primary : _weapon_action_unit_msg_unready_secondary));
        unit_verify_inventory(unit_index);
    }
}

bool unit_action_weapon_stow_immediate(long unit_index, bool update_animation)
{
    bool result = false;
    unit_datum * unit = unit_get(unit_index);
    if (unit->unit.actor_index != NONE && !actor_allow_weapon_stow(unit->unit.actor_index))
    {
        goto done;
    }
    if (unit_action_weapon_put_away(unit_index, _action_none, true, false, false, true, false))
    {
        unit_datum * stow_unit = unit_get(unit_index);
        stow_unit->desired_weapon_set.weapon_indices[_unit_weapon_set_primary] = NONE;
        result = true;
        if (update_animation)
        {
            unit_animation_set_weapon(unit_index, _string_id_unarmed, _string_id_default, true);
        }
    }
done:
    return result;
}

long unit_get_desired_ready_weapon_index(long unit_index, long desired_inventory_index)
{
    long desired_weapon_index = NONE;
    unit_datum * unit = unit_get(unit_index);
    if (desired_inventory_index != NONE)
    {
        for (long test_weapon_set_index = 0; test_weapon_set_index < k_unit_weapon_set_count; test_weapon_set_index++)
        {
            if (unit->unit.current_weapon_set.weapon_indices[test_weapon_set_index] == desired_inventory_index)
            {
                desired_inventory_index = NONE;
                break;
            }
        }
    }
    if (desired_inventory_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(326, desired_inventory_index>=0 && desired_inventory_index<k_maximum_weapons_per_unit);
        desired_weapon_index = unit->unit.weapon_object_indices[desired_inventory_index];
    }
    return desired_weapon_index;
}

void unit_action_weapon_ready(long unit_index, long desired_mode, bool immediate, bool silent, bool primary_weapon)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    if (!TEST_BIT(action_state->flags, 4))
    {
        bool success = false;
        long weapon_set_index = primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary;
        long other_weapon_set_index = primary_weapon ? _unit_weapon_set_secondary : _unit_weapon_set_primary;
        long desired_dual_wielding = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->desired_weapon_set.weapon_indices[other_weapon_set_index]) != NONE;
        bool unit_is_vehicle = (FLAG(unit->object.m_object_identifier.get_type()) & _object_type_mask_vehicle) != 0;
        long desired_inventory_index = unit->desired_weapon_set.weapon_indices[weapon_set_index];
        long desired_weapon_index = NONE;
        unit_verify_inventory(unit_index);
        assert_tag_debug_untracked_jul_11_2011(357, unit->unit.current_weapon_set.weapon_indices[weapon_set_index]==NONE);
        desired_weapon_index = unit_get_desired_ready_weapon_index(unit_index, desired_inventory_index);
        if (desired_weapon_index != NONE)
        {
            bool can_ready_weapon = true;
            bool ready_weapon = true;
            weapon_definition * def;
            {
                weapon_datum * weapon = weapon_get(desired_weapon_index);
                def = static_cast<weapon_definition *>(tag_get(WEAPON_DEFINITION_TAG, weapon->definition_index));
                bool must_be_readied = weapon_must_be_readied(desired_weapon_index) || weapon_is_support_weapon(desired_weapon_index);
                bool allow_combat_override = must_be_readied && !unit_is_vehicle && unit->object.parent_object_index == NONE;
                bool has_animations = false;
                bool allow_warning = true;
                long weapon_class_name;
                {
                    bool allow_no_animation = false;
                    weapon_class_name = def->weapon_class;
                    if (desired_dual_wielding)
                    {
                        weapon_class_name = _string_id_dual;
                    }
                    if (unit_is_vehicle)
                    {
                        allow_no_animation = true;
                    }
                    if (unit->unit.parent_seat_index != NONE)
                    {
                        unit_datum * parent_unit = unit_get(unit->object.parent_object_index);
                        unit_definition * parent_def = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent_unit->definition_index));
                        unit_seat * seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_def->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
                        if (seat->flags.test(_unit_seat_boarding_bit))
                        {
                            allow_no_animation = true;
                        }
                        allow_warning = false;
                    }
                    has_animations = unit_animation_test_weapon(unit_index, desired_mode, weapon_class_name, def->weapon_name, allow_combat_override);
                    if (has_animations || allow_no_animation)
                    {
                        SET_FLAG(action_state->flags, 4, true);
                        unit_animation_set_weapon(unit_index, weapon_class_name, def->weapon_name, primary_weapon);
                        SET_FLAG(action_state->flags, 4, false);
                        if (unit->unit.current_weapon_set.weapon_indices[weapon_set_index] != NONE)
                        {
                            vassert_tag_debug_untracked_jul_11_2011(442, unit->unit.current_weapon_set.weapon_indices[weapon_set_index]==NONE, "recursive weapon switch. Reopen 26968 for gregsn.");
                            ready_weapon = false;
                            success = true;
                        }
                    }
                    else
                    {
                        can_ready_weapon = false;
                        if (allow_warning)
                        {
                            c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(unit_index, &unit->object.animation));
                            generate_event(_event_warning, "animation: unit %s weapon-class %s:%s:%s failed (cannot use '%s' from %s:%s:%s:%s)",
                                tag_name_strip_path(tag_get_name(unit->definition_index)),
                                string_id_get_string_const(desired_mode),
                                string_id_get_string_const(weapon_class_name),
                                string_id_get_string_const(def->weapon_name),
                                tag_name_strip_path(tag_get_name(weapon->definition_index)),
                                string_id_get_string_const(animation_manager->get_mode_name()),
                                string_id_get_string_const(animation_manager->get_weapon_class_name()),
                                string_id_get_string_const(animation_manager->get_weapon_type_name()),
                                string_id_get_string_const(animation_manager->get_state_name()));
                        }
                    }
                }
            }
            if (can_ready_weapon && ready_weapon)
            {
                unit_show_weapon_from_inventory(desired_weapon_index, unit_index, static_cast<e_unit_hand>(primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary));
                unit->unit.current_weapon_set.weapon_indices[weapon_set_index] = static_cast<char>(desired_inventory_index);
                long previous_time = unit->weapon_last_used_at_game_time[desired_inventory_index];
                unit->weapon_last_used_at_game_time[desired_inventory_index] = game_time_get();
                if (primary_weapon)
                {
                    unit->secondary_weapon_last_used_at_game_time = game_time_get();
                }
                unit_clear_aim_assist(unit_index);
                weapon_datum * ready_weapon_datum = weapon_get(desired_weapon_index);
                bool overheated = ready_weapon_datum->state.flags.test(_weapon_overheated_bit) && !ready_weapon_datum->state.flags.test(_weapon_overheated_exit_bit);
                weapon_ready(desired_weapon_index, silent, immediate);
                if (!silent)
                {
                    long unit_message = _weapon_action_unit_msg_ready_primary;
                    if (primary_weapon)
                    {
                        unit_message = _weapon_action_unit_msg_ready_primary;
                        if (overheated)
                        {
                            unit_message = _weapon_action_unit_msg_ready_primary_overheated;
                        }
                        else if (previous_time == 0)
                        {
                            unit_message = _weapon_action_unit_msg_ready_primary_first;
                        }
                    }
                    else
                    {
                        unit_message = _weapon_action_unit_msg_ready_secondary;
                        if (overheated)
                        {
                            unit_message = _weapon_action_unit_msg_ready_secondary_overheated;
                        }
                        else if (previous_time == 0)
                        {
                            unit_message = _weapon_action_unit_msg_ready_secondary_first;
                        }
                    }
                    unit_send_message_to_first_person(unit_index, static_cast<e_unit_messages>(unit_message));
                }
                unit_unzoom(unit_index, false);
                weapon_barrel_accuracy_penalty_weapon_switch(unit_index);
                aim_assist_targeting_clear(unit->unit.aim_assist_targeting_result.get());
                if (immediate)
                {
                    // The weapon is already visible. No ready animation is needed.
                }
                else if (!desired_dual_wielding || !primary_weapon)
                {
                    bool handled = false;
                    if (overheated)
                    {
                        c_motor_request_weapon_animation motor_request;
                        motor_request.setup(
                            _action_none,
                            primary_weapon ? _string_id_ready_overheated : _string_id_ready_left_overheated,
                            primary_weapon ? k_unit_animation_current_weapon_config : k_unit_animation_secondary_weapon_only,
                            k_standard_interpolation_time);
                        handled = motor_system_submit(unit_index, &motor_request) == _motor_persistent;
                    }
                    if (!handled)
                    {
                        c_motor_request_weapon_animation motor_request;
                        motor_request.setup(
                            _action_none,
                            primary_weapon ? _string_id_ready : _string_id_ready_left,
                            primary_weapon ? k_unit_animation_current_weapon_config : k_unit_animation_secondary_weapon_only,
                            k_standard_interpolation_time);
                        motor_system_submit(unit_index, &motor_request);
                    }
                }
                success = true;
            }
            unit_verify_inventory(unit_index);
        }
        {
            unit_datum * stow_unit = unit_get(unit_index);
            long best_time = -2147483647 - 1;
            long best_weapon_index = NONE;
            for (long weapon_slot = 0; weapon_slot < k_maximum_weapons_per_unit; weapon_slot++)
            {
                long weapon_index = stow_unit->unit.weapon_object_indices[weapon_slot];
                long time = stow_unit->weapon_last_used_at_game_time[weapon_slot];
                if (weapon_index != NONE)
                {
                    if (weapon_get(weapon_index)->item.inventory_state != _item_inventory_state_readied && best_time < time)
                    {
                        best_time = time;
                        best_weapon_index = weapon_index;
                    }
                }
            }
            if (best_weapon_index != NONE && weapon_can_be_stowed(best_weapon_index, unit_index, false))
            {
                if (weapon_get(best_weapon_index)->item.inventory_state != _item_inventory_state_stowed)
                {
                    item_show_inventory_unattached(best_weapon_index, unit_index);
                    weapon_stow(best_weapon_index, unit_index);
                }
            }
            for (long weapon_slot = 0; weapon_slot < k_maximum_weapons_per_unit; weapon_slot++)
            {
                long weapon_index = stow_unit->unit.weapon_object_indices[weapon_slot];
                if (weapon_index != NONE && weapon_index != best_weapon_index)
                {
                    if (weapon_get(weapon_index)->item.inventory_state == _item_inventory_state_stowed)
                    {
                        item_hide_inventory(weapon_index);
                    }
                }
            }
        }
        unit_verify_inventory(unit_index);
        if (!success)
        {
            unit_action_weapon_set_unarmed_animation(unit_index, primary_weapon);
            if (desired_weapon_index != NONE)
            {
                generate_event(_event_error, "unit: unit 0x%08X mode %d setting animation to unarmed! [object '%s']",
                    unit_index,
                    desired_mode,
                    object_describe(desired_weapon_index));
            }
        }
    }
}

void unit_action_weapon_set_unarmed_animation(long unit_index, bool primary_weapon)
{
    unit_datum * unit = unit_get(unit_index);
    long weapon_class_name = 1;
    long weapon_type_name = 1;
    assert_tag_debug_untracked_jul_11_2011(649, !primary_weapon || unit_get_current_primary_weapon(unit_index)==NONE);
    assert_tag_debug_untracked_jul_11_2011(650, primary_weapon || unit_get_current_secondary_weapon(unit_index)==NONE);
    if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_definition * definition;
        unit_seat * seat;
        long weapon_index;
        {
            unit_datum * parent = unit_get(unit->object.parent_object_index);
            definition = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent->definition_index));
        }
        seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&definition->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
        weapon_index = unit_inventory_get_weapon(unit->object.parent_object_index, unit_get_const(unit->object.parent_object_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
        if (seat->flags.test(_unit_seat_is_gunner_bit) && !seat->flags.test(_unit_seat_is_driver_bit) && weapon_index != NONE)
        {
            weapon_definition * weapon_data_definition;
            weapon_datum * weapon = weapon_get(weapon_index);
            weapon_data_definition = static_cast<weapon_definition *>(tag_get(WEAPON_DEFINITION_TAG, weapon->definition_index));
            weapon_class_name = weapon_data_definition->weapon_class;
            weapon_type_name = weapon_data_definition->weapon_name;
        }
    }
    unit_animation_set_weapon(unit_index, weapon_class_name, weapon_type_name, primary_weapon);
}

bool unit_action_weapon_switch_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    bool primary_weapon = request->type == _action_primary_weapon_switch;
    long weapon_set_index = primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary;
    short resource_mask = unit_weapon_get_resource_mask(unit_index, primary_weapon);
    bool result = false;
    unit_verify_inventory(unit_index);
    if (request->weapon_switch.force_immediate_switch ||
        (unit->desired_weapon_set.weapon_indices[weapon_set_index] != unit->unit.current_weapon_set.weapon_indices[weapon_set_index] &&
         motor_task_allow(unit_index, static_cast<e_action>(request->type), resource_mask) &&
         !unit_acceleration_prevent_action(unit_index)))
    {
        long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->desired_weapon_set.weapon_indices[weapon_set_index]);
        if (unit->desired_weapon_set.weapon_indices[weapon_set_index] == NONE ||
            (weapon_index != NONE && unit_can_use_weapon(unit_index, weapon_index)))
        {
            if (g_datamine_spam_enabled && unit->unit.player_index != NONE && weapon_index != NONE)
            {
                weapon_datum * weapon = weapon_get(weapon_index);
                data_mine_insert_weapon_event("weapon switch", unit_index, weapon->definition_index);
            }
            if (unit_action_weapon_put_away(
                unit_index,
                static_cast<e_action>(request->type),
                request->weapon_switch.force_immediate_switch,
                request->weapon_switch.force_immediate_interrupt,
                request->weapon_switch.switch_silently,
                primary_weapon,
                false))
            {
                bool silent = request->weapon_switch.switch_silently;
                unit_action_weapon_ready(unit_index, _string_id_current, silent, request->weapon_switch.switch_silently, primary_weapon);
            }
            unit_verify_inventory(unit_index);
            result = true;
        }
    }
    if (request->weapon_switch.force_immediate_switch && unit->desired_weapon_set.weapon_indices[weapon_set_index] == NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(738, unit->unit.current_weapon_set.weapon_indices[weapon_set_index]==NONE);
    }
    return result;
}

void unit_action_weapon_switch_finished(long unit_index, e_action action_type)
{
    bool primary_weapon = action_type == _action_primary_weapon_switch;
    if (unit_action_weapon_put_away(unit_index, _action_primary_weapon_switch, true, false, false, primary_weapon, false))
    {
        unit_action_weapon_ready(unit_index, _string_id_current, false, false, primary_weapon);
    }
}

bool unit_action_weapon_reaction_submit_helper(long unit_index, action_request const * request)
{
    e_unit_weapon_config weapon_config;
    float interpolation_time = k_standard_interpolation_time / 4.0f;
    long action_animation;
    bool result = false;
    switch (request->type)
    {
    case _action_primary_weapon_primary_recoil:
    case _action_primary_weapon_secondary_recoil:
        interpolation_time = 0.0f;
        weapon_config = k_unit_animation_current_weapon_config;
        break;
    case _action_primary_weapon_primary_chamber:
    case _action_primary_weapon_secondary_chamber:
    case _action_primary_weapon_primary_charged:
    case _action_primary_weapon_secondary_charged:
    case _action_primary_weapon_overheat_enter:
    case _action_primary_weapon_overheat_loop:
    case _action_primary_weapon_overheat_exit:
        weapon_config = k_unit_animation_current_weapon_config;
        break;
    case _action_secondary_weapon_primary_recoil:
    case _action_secondary_weapon_secondary_recoil:
        interpolation_time = 0.0f;
        weapon_config = k_unit_animation_secondary_weapon_only;
        break;
    case _action_secondary_weapon_primary_chamber:
    case _action_secondary_weapon_secondary_chamber:
    case _action_secondary_weapon_primary_charged:
    case _action_secondary_weapon_secondary_charged:
    case _action_secondary_weapon_overheat_enter:
    case _action_secondary_weapon_overheat_loop:
    case _action_secondary_weapon_overheat_exit:
        weapon_config = k_unit_animation_secondary_weapon_only;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(832, "unreachable");
        break;
    }

    switch (request->type)
    {
    case _action_primary_weapon_primary_recoil:
        action_animation = _string_id_primary_recoil;
        break;
    case _action_primary_weapon_secondary_recoil:
        action_animation = _string_id_secondary_recoil;
        break;
    case _action_primary_weapon_primary_chamber:
        action_animation = _string_id_primary_chamber;
        break;
    case _action_primary_weapon_secondary_chamber:
        action_animation = _string_id_secondary_chamber;
        break;
    case _action_primary_weapon_primary_charged:
        action_animation = _string_id_primary_charged;
        break;
    case _action_primary_weapon_secondary_charged:
        action_animation = _string_id_secondary_charged;
        break;
    case _action_secondary_weapon_primary_recoil:
        action_animation = _string_id_secondary_left_primary_recoil;
        break;
    case _action_secondary_weapon_secondary_recoil:
        action_animation = _string_id_secondary_left_secondary_recoil;
        break;
    case _action_secondary_weapon_primary_chamber:
        action_animation = _string_id_secondary_left_primary_chamber;
        break;
    case _action_secondary_weapon_secondary_chamber:
        action_animation = _string_id_secondary_left_secondary_chamber;
        break;
    case _action_secondary_weapon_primary_charged:
        action_animation = _string_id_secondary_left_primary_charged;
        break;
    case _action_secondary_weapon_secondary_charged:
        action_animation = _string_id_secondary_left_secondary_charged;
        break;
    case _action_primary_weapon_overheat_enter:
        action_animation = _string_id_overheated_enter;
        break;
    case _action_primary_weapon_overheat_loop:
        action_animation = _string_id_overheated;
        break;
    case _action_primary_weapon_overheat_exit:
        action_animation = _string_id_overheated_exit;
        break;
    case _action_secondary_weapon_overheat_enter:
        action_animation = _string_id_overheated_left_enter;
        break;
    case _action_secondary_weapon_overheat_loop:
        action_animation = _string_id_overheated_left;
        break;
    case _action_secondary_weapon_overheat_exit:
        action_animation = _string_id_overheated_left_exit;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(857, "unreachable");
        break;
    }

    {
        c_motor_request_weapon_animation motor_request;
        motor_request.setup(static_cast<e_action>(request->type), action_animation, weapon_config, interpolation_time);
        result = motor_system_submit(unit_index, &motor_request) != _motor_failed;
    }
    return result;
}

void unit_action_weapon_reaction_finished(long unit_index, e_action action_type)
{
    long action_animation = _string_id_invalid;
    e_unit_weapon_config weapon_config = k_unit_animation_current_weapon_config;
    float interpolation_time = k_standard_interpolation_time / 4.0f;
    e_action next_action = action_type;
    switch (action_type)
    {
    case _action_primary_weapon_overheat_loop:
        interpolation_time = 0.0f;
    case _action_primary_weapon_overheat_enter:
        if (unit_weapon_in_overheated_loop(unit_index, _unit_weapon_set_primary))
        {
            action_animation = _string_id_overheated;
            next_action = _action_primary_weapon_overheat_loop;
            weapon_config = k_unit_animation_current_weapon_config;
        }
        break;
    case _action_secondary_weapon_overheat_loop:
        interpolation_time = 0.0f;
    case _action_secondary_weapon_overheat_enter:
        if (unit_weapon_in_overheated_loop(unit_index, _unit_weapon_set_secondary))
        {
            action_animation = _string_id_overheated_left;
            next_action = _action_secondary_weapon_overheat_loop;
            weapon_config = k_unit_animation_secondary_weapon_only;
        }
        break;
    default:
        break;
    }
    if (action_animation != _string_id_invalid)
    {
        c_motor_request_weapon_animation motor_request;
        motor_request.setup(next_action, action_animation, weapon_config, interpolation_time);
        motor_system_submit(unit_index, &motor_request);
    }
}

bool unit_action_weapon_vent_submit(long unit_index, action_request const * request)
{
    bool result = false;
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    {
        long weapon_set_index;
        switch (request->type)
        {
        case _action_primary_weapon_vent:
            weapon_set_index = _unit_weapon_set_primary;
            break;
        case _action_secondary_weapon_vent:
            weapon_set_index = _unit_weapon_set_secondary;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(952, "unreachable");
            break;
        }
        assert_tag_debug_untracked_jul_11_2011(955, weapon_set_index>=0 && weapon_set_index<k_unit_weapon_set_count);
        {
            long animation_name;
            e_unit_weapon_config weapon_config;
            short resource_mask;
            if (weapon_set_index == _unit_weapon_set_primary)
            {
                animation_name = _string_id_vent_enter;
                weapon_config = k_unit_animation_current_weapon_config;
                resource_mask = 4;
            }
            else
            {
                animation_name = _string_id_vent_left_enter;
                weapon_config = k_unit_animation_secondary_weapon_only;
                resource_mask = 8;
            }
            if (motor_task_allow(unit_index, static_cast<e_action>(request->type), resource_mask) && !unit_acceleration_prevent_action(unit_index))
            {
                long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
                if (weapon_index != NONE && weapon_can_vent(weapon_index))
                {
                    weapon_vent(weapon_index);
                    weapon_barrel_accuracy_penalty_reload(unit_index);
                    c_motor_request_weapon_animation motor_request;
                    motor_request.setup(static_cast<e_action>(request->type), animation_name, weapon_config, k_standard_interpolation_time / 2.0f);
                    SET_FLAG(action_state->flags, 3, true);
                    motor_system_submit(unit_index, &motor_request);
                    SET_FLAG(action_state->flags, 3, false);
                    if (g_datamine_spam_enabled)
                    {
                        unit_datum * datamine_unit = unit_get(unit_index);
                        if (datamine_unit->unit.player_index != NONE)
                        {
                            weapon_datum * datamine_weapon = weapon_get(weapon_index);
                            data_mine_insert_weapon_event("weapon vent", unit_index, datamine_weapon->definition_index);
                        }
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

bool unit_action_weapon_vent_update(long unit_index, e_action action_type)
{
    bool result = false;
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    long weapon_index = NONE;
    long loop_animation_name = _string_id_invalid;
    e_unit_weapon_config weapon_config = k_unit_animation_current_weapon_config;
    switch (action_type)
    {
    case _action_primary_weapon_vent:
        weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
        loop_animation_name = _string_id_vent_loop;
        weapon_config = k_unit_animation_current_weapon_config;
        break;
    case _action_secondary_weapon_vent:
        weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        loop_animation_name = _string_id_vent_left_loop;
        weapon_config = k_unit_animation_secondary_weapon_only;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1048, "unreachable");
        break;
    }
    if (weapon_index != NONE)
    {
        weapon_datum * weapon = weapon_get(weapon_index);
        if (weapon->state.vent_state == 4)
        {
            c_motor_request_weapon_animation motor_request;
            motor_request.setup(action_type, loop_animation_name, weapon_config, k_standard_interpolation_time);
            SET_FLAG(action_state->flags, 3, true);
            motor_system_submit(unit_index, &motor_request);
            SET_FLAG(action_state->flags, 3, false);
        }
        result = weapon->state.vent_state != 0;
    }
    return result;
}

void unit_action_weapon_vent_finished(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    long loop_animation_name;
    long weapon_index;
    e_unit_weapon_config weapon_animation_config;
    long exit_animation_id;
    switch (action_type)
    {
    case _action_primary_weapon_vent:
        exit_animation_id = _string_id_vent_exit;
        loop_animation_name = _string_id_vent_loop;
        weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
        weapon_animation_config = k_unit_animation_current_weapon_config;
        break;
    case _action_secondary_weapon_vent:
        exit_animation_id = _string_id_vent_left_exit;
        loop_animation_name = _string_id_vent_left_loop;
        weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        weapon_animation_config = k_unit_animation_secondary_weapon_only;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1100, "unreachable");
        break;
    }
    if (weapon_index != NONE)
    {
        weapon_datum * weapon = weapon_get(weapon_index);
        if (weapon->state.vent_state == 4)
        {
            c_motor_request_weapon_animation motor_request;
            motor_request.setup(action_type, loop_animation_name, weapon_animation_config, k_standard_interpolation_time);
            SET_FLAG(action_state->flags, 3, true);
            motor_system_submit(unit_index, &motor_request);
            SET_FLAG(action_state->flags, 3, false);
        }
        else if (weapon->state.vent_state != 0)
        {
            c_motor_request_weapon_animation motor_request;
            motor_request.setup(action_type, exit_animation_id, weapon_animation_config, k_standard_interpolation_time);
            SET_FLAG(action_state->flags, 3, true);
            motor_system_submit(unit_index, &motor_request);
            SET_FLAG(action_state->flags, 3, false);
        }
    }
}

void unit_action_weapon_vent_interrupt(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    if (!TEST_BIT(action_state->flags, 3))
    {
        long weapon_index = NONE;
        bool primary_weapon = false;
        bool interrupted_secondary = false;
        switch (action_type)
        {
        case _action_primary_weapon_vent:
            weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
            primary_weapon = true;
            break;
        case _action_secondary_weapon_vent:
            weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
            interrupted_secondary = true;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1152, "unreachable");
            break;
        }
        if (weapon_index != NONE)
        {
            weapon_stop_vent(weapon_index, false);
            simulation_action_unit_interrupt_reload(unit_index, primary_weapon, interrupted_secondary, false);
        }
    }
}

bool unit_action_weapon_reload_submit_helper(long unit_index, action_request const * request)
{
    long weapon_set_index;
    switch (request->type)
    {
    case _action_primary_weapon_reload_1:
    case _action_primary_weapon_reload_2:
        weapon_set_index = _unit_weapon_set_primary;
        break;
    case _action_secondary_weapon_reload_1:
    case _action_secondary_weapon_reload_2:
        weapon_set_index = _unit_weapon_set_secondary;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1289, "unreachable");
        break;
    }

    long magazine_index;
    switch (request->type)
    {
    case _action_primary_weapon_reload_1:
    case _action_secondary_weapon_reload_1:
        magazine_index = 0;
        break;
    case _action_primary_weapon_reload_2:
    case _action_secondary_weapon_reload_2:
        magazine_index = 1;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1305, "unreachable");
        break;
    }

    return unit_action_weapon_reload_submit(unit_index, static_cast<e_action>(request->type), weapon_set_index, magazine_index);
}

bool unit_action_weapon_reload_submit(long unit_index, e_action action_type, long weapon_set_index, long magazine_index)
{
    s_action_state * action_state;
    long animation_name;
    e_unit_weapon_config weapon_config;
    short resource_mask;
    long weapon_to_reload;
    {
        unit_datum * unit = unit_get(unit_index);
        action_state = unit_action_state_get(unit_index, unit);
        bool result = false;
        SET_FLAG(action_state->flags, 3, false);
        assert_tag_debug_untracked_jul_11_2011(1193, weapon_set_index>=0 && weapon_set_index<k_unit_weapon_set_count);
        assert_tag_debug_untracked_jul_11_2011(1194, magazine_index>=0 && magazine_index<MAXIMUM_NUMBER_OF_MAGAZINES_PER_WEAPON);
        if (weapon_set_index == _unit_weapon_set_primary)
        {
            animation_name = (magazine_index == 0) ? _string_id_reload_1 : _string_id_reload_2;
            weapon_config = k_unit_animation_current_weapon_config;
            resource_mask = 4;
        }
        else
        {
            animation_name = (magazine_index == 0) ? _string_id_reload_left_1 : _string_id_reload_left_2;
            weapon_config = k_unit_animation_secondary_weapon_only;
            resource_mask = 8;
        }
        if (motor_task_allow(unit_index, action_type, resource_mask) && !unit_acceleration_prevent_action(unit_index))
        {
            weapon_to_reload = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
            if (weapon_to_reload != NONE && weapon_reload(weapon_to_reload, magazine_index))
            {
                unit_unzoom(unit_index, false);
                weapon_barrel_accuracy_penalty_reload(unit_index);
                if (!weapon_magazine_starting_continuous_reload(weapon_to_reload, static_cast<short>(magazine_index)))
                {
                    c_motor_request_weapon_animation motor_request;
                    motor_request.setup(action_type, animation_name, weapon_config, k_standard_interpolation_time);
                    SET_FLAG(action_state->flags, 3, true);
                    motor_system_submit(unit_index, &motor_request);
                    SET_FLAG(action_state->flags, 3, false);
                    if (g_datamine_spam_enabled)
                    {
                        unit_datum * datamine_unit = unit_get(unit_index);
                        if (datamine_unit->unit.player_index != NONE)
                        {
                            weapon_datum * datamine_weapon = weapon_get(weapon_to_reload);
                            data_mine_insert_weapon_event("weapon reload", unit_index, datamine_weapon->definition_index);
                        }
                    }
                }
                else
                {
                    motor_task_interrupt(unit_index, resource_mask, resource_mask);
                }
                result = true;
            }
        }
        return result;
    }
}

bool unit_action_weapon_reload_update_helper(long unit_index, e_action action_type)
{
    bool reloading = false;
    long inventory_weapon_index;
    short magazine_index;
    switch (action_type)
    {
    case _action_primary_weapon_reload_1:
    case _action_primary_weapon_reload_2:
        inventory_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
        break;
    case _action_secondary_weapon_reload_1:
    case _action_secondary_weapon_reload_2:
        inventory_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1333, "unreachable");
        break;
    }

    switch (action_type)
    {
    case _action_primary_weapon_reload_1:
    case _action_secondary_weapon_reload_1:
        magazine_index = 0;
        break;
    case _action_primary_weapon_reload_2:
    case _action_secondary_weapon_reload_2:
        magazine_index = 1;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1349, "unreachable");
        break;
    }

    if (inventory_weapon_index != NONE)
    {
        reloading = weapon_reloading(inventory_weapon_index, magazine_index, 0, 0);
    }
    return reloading;
}

void unit_action_weapon_reload_interrupt_helper(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    if (!TEST_BIT(action_state->flags, 3))
    {
        bool primary_weapon = false;
        bool secondary_weapon = false;
        switch (action_type)
        {
        case _action_primary_weapon_reload_1:
        case _action_primary_weapon_reload_2:
            primary_weapon = true;
            break;
        case _action_secondary_weapon_reload_1:
        case _action_secondary_weapon_reload_2:
            secondary_weapon = true;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1386, "unreachable");
            break;
        }
        weapon_reload_interrupt_with_networking(unit_index, primary_weapon, secondary_weapon);
    }
}

void weapon_reload_interrupt_with_networking(long unit_index, bool interrupt_primary, bool interrupt_secondary)
{
    bool interrupted_primary = false;
    bool secondary_interrupted = false;
    bool cancelled = false;
    if (interrupt_primary)
    {
        long primary_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
        if (primary_weapon_index != NONE)
        {
            cancelled = cancelled || weapon_reload_interrupt_per_weapon(primary_weapon_index);
            interrupted_primary = true;
        }
    }
    if (interrupt_secondary)
    {
        long secondary_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        if (secondary_weapon_index != NONE)
        {
            cancelled = cancelled || weapon_reload_interrupt_per_weapon(secondary_weapon_index);
            secondary_interrupted = true;
        }
    }
    if (interrupted_primary || secondary_interrupted)
    {
        simulation_action_unit_interrupt_reload(unit_index, interrupted_primary, secondary_interrupted, cancelled);
    }
}

bool weapon_reload_interrupt_per_weapon(long weapon_index)
{
    short rounds_loaded = 0;
    bool cancelled = false;
    if (weapon_reloading(weapon_index, NONE, &rounds_loaded, 0))
    {
        cancelled = rounds_loaded <= 0;
        weapon_stop_reload(weapon_index, false);
    }
    return cancelled;
}

bool action_stow_submit(long unit_index, action_request const * request)
{
    c_motor_request motor_request;
    motor_request.setup(static_cast<e_action>(_action_weapon_stow_cmd), _motor_task_weapon_stow);
    return motor_system_submit(unit_index, &motor_request) != _motor_failed;
}

bool action_draw_submit(long unit_index, action_request const * request)
{
    bool result = false;
    if (unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]))
    {
        c_motor_request_weapon_draw motor_request;
        motor_request.setup(static_cast<e_action>(request->type), request->weapon_draw.immediate, false);
        result = motor_system_submit(unit_index, &motor_request) != _motor_failed;
    }
    return result;
}

// Batch 2 implementation (funcs 26-44)
static bool throw_move_to_hand(long unit_index, long object_definition_index, long * object_index_ref);
static long throw_release(long unit_index, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector, real_point3d const * initial_position, vector3d const * initial_forward, vector3d const * initial_up, vector3d * initial_velocity, bool grenade, bool force_creation);
static bool unit_get_inherited_velocity(long unit_index, bool include_localized_velocity, real_point3d const * position, vector3d const * aiming_vector, vector3d * initial_velocity);
static void grenade_throw_move_to_hand(long unit_index, bool network_death_grenade);
static void grenade_throw_release(long unit_index, bool premature, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector, bool instant_networked);
static void equipment_throw_move_to_hand(long unit_index, bool network_death_equipment);
static void equipment_throw_release(long unit_index, bool premature, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector);

bool throw_grenade_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    s_game_globals_grenade const * grenade = 0;
    long weapon_index = unit_get_current_primary_weapon(unit_index);
    bool player_grenade_suppression_timer_set = false;
    bool allow_throw = false;
    bool result = false;
    if (unit->unit.current_grenade_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2146, unit->unit.current_grenade_index>=0 && unit->unit.current_grenade_index<k_unit_grenade_types_count);
        grenade = scenario_get_game_globals()->grenades.count != 0
            ? static_cast<s_game_globals_grenade *>(tag_block_get_element_with_size(&scenario_get_game_globals()->grenades, unit->unit.current_grenade_index, sizeof(s_game_globals_grenade)))
            : 0;
    }
    if (!request->grenade.network_predicted && unit->unit.player_index != NONE)
    {
        player_datum * player = static_cast<player_datum *>(datum_get(player_data, unit->unit.player_index));
        if (player->grenade_suppression_timer > 0)
        {
            player_grenade_suppression_timer_set = true;
        }
    }
    if (unit->object.m_object_identifier.get_type() == _object_type_biped)
    {
        if (request->grenade.network_throw_immediate)
        {
            allow_throw = true;
        }
        else if (!weapon_prevents_grenade_throwing(weapon_index) &&
                 !unit_acceleration_prevent_action(unit_index) &&
                 !player_grenade_suppression_timer_set)
        {
            allow_throw = true;
        }
    }
    if (allow_throw && unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_seat * seat;
        object_marker marker;
        {
            unit_datum * parent_unit = unit_get(unit->object.parent_object_index);
            unit_definition * parent_def = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent_unit->definition_index));
            seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_def->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
        }
        if (!seat->flags.test(_unit_seat_boarding_bit) && !seat->flags.test(_unit_seat_allows_weapons_bit))
        {
            allow_throw = false;
        }
        if (seat->flags.test(_unit_seat_boarding_bit))
        {
            if (seat->boarding_grenade_marker == _string_id_default ||
                object_get_markers_by_string_id(unit->object.parent_object_index, seat->boarding_grenade_marker, &marker, 1) != 1)
            {
                allow_throw = false;
            }
        }
    }
    if (allow_throw && action_executing(unit_index, _action_equipment))
    {
        allow_throw = false;
    }
    if (allow_throw && grenade != 0 && (unit_get_grenade_count(unit_index, unit_get_current_grenade_type(unit_index)) > 0 || request->grenade.network_death_grenade))
    {
        if (!request->grenade.network_throw_immediate && (request->grenade.network_predicted || (action_state->throw_ticks > action_state->throw_full_power_ticks && !player_grenade_suppression_timer_set)) && action_executing(unit_index, _action_grenade))
        {
            action_interrupt(unit_index, _action_grenade);
        }
        if (request->grenade.network_throw_immediate)
        {
            action_submit(unit_index, _action_secondary_weapon_drop);
            if (action_executing(unit_index, _action_grenade))
            {
                grenade_throw_release(unit_index, true, 0, 0, false);
            }
            action_state->throw_state = _throw_wind_up;
            action_state->throw_ticks = 0;
            action_state->throw_predicted = false;
            action_state->throw_type_index = NONE;
            grenade_throw_move_to_hand(unit_index, request->grenade.network_death_grenade);
            grenade_throw_release(unit_index, false, &request->grenade.network_aiming_origin, &request->grenade.network_aiming_vector, true);
        }
        else if (!action_executing(unit_index, _action_grenade))
        {
            c_motor_request motor_request;
            action_submit(unit_index, _action_secondary_weapon_drop);
            motor_request.setup(static_cast<e_action>(request->type), static_cast<e_motor_task>(_motor_task_grenade));
            if (motor_system_submit(unit_index, &motor_request) != _motor_failed)
            {
                bool has_key_frame = false;
                bool has_full_power_key = false;
                float primary_key_time;
                float secondary_key_time;
                float duration;
                long current_weapon_index;
                c_model_animation const * animation;
                {
                    bool has_release_key_frame = false;
                    float interruption_key_time = 0.0f;
                    primary_key_time = 0.0f;
                    secondary_key_time = 0.0f;
                    duration = 0.0f;
                    {
                        long cur_weapon_index = unit_get_current_primary_weapon(unit_index);
                        action_interrupt(unit_index, _action_player_melee);
                        action_interrupt(unit_index, _action_primary_weapon_reload_1);
                        action_interrupt(unit_index, _action_primary_weapon_reload_2);
                        action_interrupt(unit_index, _action_secondary_weapon_reload_1);
                        action_interrupt(unit_index, _action_secondary_weapon_reload_2);
                        if (cur_weapon_index != NONE)
                        {
                            weapon_stop_reload(cur_weapon_index, false);
                        }
                    }
                    current_weapon_index = unit_get_current_primary_weapon(unit_index);
                    animation = 0;
                    if (current_weapon_index != NONE)
                    {
                        animation = weapon_get_deterministic_first_person_animation(current_weapon_index, _string_id_throw_grenade, 0);
                    }
                    if (animation == 0)
                    {
                        c_motor_task * task = motor_task_find_by_action(unit_index, static_cast<e_action>(request->type));
                        if (task != 0)
                        {
                            c_animation_channel * channel = motor_animation_task_get_channel(unit_index, task);
                            if (channel != 0)
                            {
                                animation = channel->get_animation();
                            }
                        }
                    }
                    if (animation != 0)
                    {
                        long frame_count = animation->get_frame_count();
                        long interruption_frame = animation->find_first_key_of_type(_animation_frame_event_allow_interruption);
                        long primary_key_frame = animation->find_first_key_of_type(_animation_frame_event_primary_keyframe);
                        long secondary_key_frame = animation->find_first_key_of_type(_animation_frame_event_secondary_keyframe);
                        if (interruption_frame != NONE)
                        {
                            has_key_frame = true;
                            interruption_key_time = static_cast<float>(interruption_frame) / 30.0f;
                            duration = static_cast<float>(frame_count > interruption_frame ? interruption_frame : frame_count) / 30.0f;
                        }
                        else
                        {
                            duration = static_cast<float>(animation->get_frame_count()) / 30.0f;
                        }
                        if (primary_key_frame != NONE)
                        {
                            has_full_power_key = true;
                            primary_key_time = static_cast<float>(primary_key_frame) / 30.0f;
                        }
                        if (secondary_key_frame != NONE)
                        {
                            has_release_key_frame = true;
                            secondary_key_time = static_cast<float>(secondary_key_frame) / 30.0f;
                        }
                    }
                    action_state->throw_type_index = NONE;
                    action_state->throw_state = _throw_wind_up;
                    action_state->throw_ticks = 0;
                    action_state->throw_predicted = request->grenade.network_predicted;
                    action_state->throw_completion_ticks = static_cast<signed char>(game_seconds_to_ticks_round(duration));
                    if (has_key_frame)
                    {
                        action_state->throw_key_ticks = static_cast<signed char>(game_seconds_to_ticks_round(interruption_key_time));
                    }
                    else
                    {
                        action_state->throw_key_ticks = NONE;
                    }
                    if (has_full_power_key)
                    {
                        action_state->throw_full_power_ticks = static_cast<signed char>(game_seconds_to_ticks_round(primary_key_time));
                    }
                    else
                    {
                        generate_event(_event_warning, "unit %s grenade-throw animation with no keyframe", object_describe(unit_index));
                        action_state->throw_full_power_ticks = 0;
                    }
                    if (has_release_key_frame)
                    {
                        action_state->throw_release_ticks = static_cast<signed char>(game_seconds_to_ticks_round(secondary_key_time));
                    }
                    else
                    {
                        action_state->throw_release_ticks = NONE;
                    }
                }
                if (unit->object.parent_object_index == NONE)
                {
                    unit_unzoom(unit_index, false);
                    long message;
                    {
                        bool weapon_overheated = unit_weapon_in_overheated_loop(unit_index, _unit_weapon_set_primary);
                        bool weapon_venting = unit_weapon_in_venting_loop(unit_index, _unit_weapon_set_primary);
                        if (current_weapon_index != NONE)
                        {
                            weapon_datum * weapon = weapon_get(current_weapon_index);
                            weapon_definition * definition = static_cast<weapon_definition *>(tag_get(WEAPON_DEFINITION_TAG, weapon->definition_index));
                            weapon_overheated = weapon_overheated || (definition->weapon_type == 7 && weapon->state.age >= definition->weapon.overcharge_age_threshold);
                        }
                        message = _weapon_action_unit_msg_throw_grenade;
                        if (weapon_overheated)
                        {
                            message = _weapon_action_unit_msg_throw_grenade_overheated;
                        }
                        else if (weapon_venting)
                        {
                            message = _weapon_action_unit_msg_throw_grenade_venting;
                        }
                    }
                    unit_send_message_to_first_person(unit_index, static_cast<e_unit_messages>(message));
                }
                if (grenade->throwing_effect.index != NONE)
                {
                    s_damage_reporting_info damage_reporting;
                    damage_reporting_info_build(&damage_reporting, _damage_reporting_type_unknown, _damage_reporting_modifier_none);
                    effect_new_from_object(grenade->throwing_effect.index, 0, damage_reporting, unit_index, 0.0f, 0.0f, 0, 0, _effect_deterministic);
                }
                if (grenade->equipment.index != NONE)
                {
                    object_definition_predict_low(grenade->equipment.index);
                }
                simulation_action_unit_grenade_initiate(unit_index, unit->unit.current_grenade_index);
                result = true;
            }
        }
    }
    return result;
}

static void grenade_throw_move_to_hand(long unit_index, bool network_death_grenade)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    long projectile_index = NONE;
    bool has_ammo = false;
    if (unit->unit.actor_index != NONE && actor_override_grenade(unit->unit.actor_index, &projectile_index))
    {
        has_ammo = true;
    }
    else if (unit->unit.current_grenade_index != NONE)
    {
        s_game_globals_grenade * grenade = scenario_get_game_globals()->grenades.count != 0
            ? static_cast<s_game_globals_grenade *>(tag_block_get_element_with_size(&scenario_get_game_globals()->grenades, unit->unit.current_grenade_index, sizeof(s_game_globals_grenade)))
            : 0;
        assert_tag_debug_untracked_jul_11_2011(1787, unit->unit.current_grenade_index>=0 && unit->unit.current_grenade_index<k_unit_grenade_types_count);
        projectile_index = grenade->projectile.index;
        has_ammo = true;
        if (unit->unit.player_index != NONE && cheat.infinite_ammo)
        {
        }
        else if (unit->unit.actor_index != NONE)
        {
        }
        else if (action_state->throw_predicted)
        {
        }
        else if (unit->grenade_counts[unit->unit.current_grenade_index] > 0)
        {
            unit->grenade_counts[unit->unit.current_grenade_index] -= 1;
            unit_networking_handle_grenade_count_change(unit_index);
        }
        else if (network_death_grenade)
        {
            assert_tag_debug_untracked_jul_11_2011(1814, unit->object.simulation_flags.test(_object_simulation_has_used_death_grenade_bit));
        }
        else
        {
            has_ammo = false;
        }
    }
    if (projectile_index != NONE && has_ammo)
    {
        long projectile_object_index;
        if (throw_move_to_hand(unit_index, projectile_index, &projectile_object_index))
        {
            action_state->throw_type_index = unit->unit.current_grenade_index;
            if (projectile_object_index != NONE)
            {
                projectile_datum * projectile = static_cast<projectile_datum *>(object_get_and_verify_type(projectile_object_index, _object_type_mask_projectile));
                projectile->projectile.flags.set(_projectile_ran_first_translate_bit, true);
            }
        }
    }
}

static bool throw_move_to_hand(long unit_index, long object_definition_index, long * object_index_ref)
{
    bool success = false;
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    s_object_placement_data placement_data;
    short node_index;
    {
        s_damage_owner owner;
        damage_owner_set(&owner, unit_index, unit_get_current_or_last_weak_player_index(unit_index), unit->unit.team);
        object_placement_data_new(&placement_data, object_definition_index, unit_index, &owner);
    }
    placement_data.flags.set(_object_placement_flag_unknown2_bit, true);
    {
        unit_definition * unit_definition_data = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, unit->definition_index));
        s_object_definition * object_definition = static_cast<s_object_definition *>(tag_get(OBJECT_DEFINITION_TAG, object_definition_index));
        s_model_definition * model_definition = static_cast<s_model_definition *>(tag_get(MODEL_DEFINITION_TAG, object_definition->model_definition_index));
        long marker_name = _string_id_left_hand;
        if (unit_definition_data->unit.grenade_anchor_name != _string_id_default && unit_definition_data->unit.grenade_anchor_name != _string_id_invalid)
        {
            marker_name = unit_definition_data->unit.grenade_anchor_name;
        }
        {
            object_marker hand_marker;
            object_get_markers_by_string_id(unit_index, marker_name, &hand_marker, 1);
            node_index = hand_marker.node_index;
            object_marker marker;
            if (render_model_get_markers_by_name(model_definition->render_model.index, marker_name, 0, NONE, 0, model_definition->runtime_nodes.count, 0, placement_data.flags.test(static_cast<e_object_placement_flags>(0)), &marker, 1) != 0)
            {
                real_matrix4x3 inverse_object_transform;
                real_matrix4x3 location_transform;
                matrix4x3_inverse(&marker.matrix, &inverse_object_transform);
                matrix4x3_multiply(&hand_marker.matrix, &inverse_object_transform, &location_transform);
                placement_data.forward = location_transform.forward;
                placement_data.up = location_transform.up;
                placement_data.position = location_transform.position;
            }
            else
            {
                unit_get_aiming_vector(unit_index, &placement_data.forward);
                normalize3d(perpendicular3d(&placement_data.forward, &placement_data.up));
                placement_data.position = hand_marker.matrix.position;
            }
        }
    }
    placement_data.flags.set(_object_placement_flag_unknown10_bit, true);
    long throw_object_index = object_new(&placement_data);
    if (throw_object_index != NONE)
    {
        object_attach_to_node(unit_index, throw_object_index, node_index);
        action_state->throw_object_index = throw_object_index;
        if (object_index_ref != 0)
        {
            *object_index_ref = throw_object_index;
        }
        action_state->throw_state = _throw_in_hand;
        success = true;
    }
    else
    {
        generate_event(_event_warning, "throw_move_to_hand: couldn't create grenade");
    }
    if (!success)
    {
        action_state->throw_state = _throw_ending;
    }
    return success;
}

static void grenade_throw_release(long unit_index, bool premature, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector, bool instant_networked)
{
    unit_datum * unit = unit_get(unit_index);
    unit_definition * definition = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, unit->definition_index));
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    vector3d const * aiming_direction = predicted_aiming_vector;
    if (action_state->throw_object_index != NONE && object_try_and_get_and_verify_type(action_state->throw_object_index, NONE) == 0)
    {
        action_state->throw_object_index = NONE;
    }
    vector3d aim_vector_override;
    if (game_is_synchronous_networking() && aim_assist_calculate_lead_vectors() && aiming_direction == 0 && action_state->throw_type_index == 1)
    {
        s_aim_assist_targeting_result const * target_result = unit->unit.aim_assist_targeting_result.get_const();
        if (target_result->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit) && target_result->target.is_valid())
        {
            real_point3d camera_position;
            real_point3d target_point;
            vector3d predicted_target;
            unit_get_camera_position(unit_index, &camera_position);
            target_result->target.get_target_point(&target_point);
            add_vectors3d(reinterpret_cast<vector3d const *>(&target_point), &target_result->lead_vector, &predicted_target);
            vector_from_points3d(&camera_position, reinterpret_cast<real_point3d const *>(&predicted_target), &aim_vector_override);
            if (normalize3d(&aim_vector_override) > 0.0f)
            {
                aiming_direction = &aim_vector_override;
            }
        }
    }
    if (action_state->throw_object_index != NONE)
    {
        long throw_object_index = action_state->throw_object_index;
        short grenade_type = static_cast<short>(action_state->throw_type_index);
        bool initial_position_valid = false;
        bool boarding = false;
        object_marker boarding_marker;
        vector3d grenade_throw_velocity;
        real_point3d initial_position;
        if (unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE && grenade_type != NONE)
        {
            unit_datum * parent_unit = unit_get(unit->object.parent_object_index);
            unit_definition * parent_unit_def = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent_unit->definition_index));
            unit_seat * parent_seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_unit_def->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
            if (parent_seat->flags.test(_unit_seat_boarding_bit))
            {
                boarding = object_get_markers_by_string_id(unit->object.parent_object_index, parent_seat->boarding_grenade_marker, &boarding_marker, 1) > 0;
            }
        }
        if (unit->unit.actor_index != NONE && grenade_type != NONE)
        {
            real_point3d origin;
            assert_tag_debug_untracked_jul_11_2011(1935, throw_object_index != NONE);
            object_get_origin(throw_object_index, &origin);
            actor_aim_grenade(unit->unit.actor_index, &origin, &grenade_throw_velocity);
        }
        else
        {
            real_point3d aiming_origin;
            vector3d aiming_vector;
            vector3d left;
            vector3d inherited_velocity;
            unit_get_camera_position(unit_index, &aiming_origin);
            aiming_vector = unit->unit.aiming_vector;
            if (normalize3d(cross_product3d(&aiming_vector, global_up3d, &left)) != 0.0f)
            {
                float pitch = definition->unit.grenade_pitch_offset * 0.017453292f;
                {
                    vector3d flat_aim;
                    flat_aim.i = aiming_vector.i;
                    flat_aim.j = aiming_vector.j;
                    flat_aim.k = 0.0f;
                    float flat_mag = magnitude3d(&flat_aim);
                    float aim_angle = static_cast<float>(__fsel(aiming_vector.k, definition->unit.grenade_aim_min, definition->unit.grenade_aim_max));
                    if (aim_angle != 0.0f)
                    {
                        float cos_angle = cosine(aim_angle * 0.017453292f);
                        float adjust = (flat_mag - cos_angle) / (1.0f - cos_angle);
                        adjust = PIN(adjust, 0.0f, 1.0f);
                        pitch *= adjust;
                        rotate_vector_about_axis(&aiming_vector, &left, sine(pitch), cosine(pitch));
                    }
                }
            }
            if (predicted_aiming_origin != 0)
            {
                aiming_origin = *predicted_aiming_origin;
            }
            if (aiming_direction != 0)
            {
                aiming_vector = *aiming_direction;
            }
            vassert_tag_debug_untracked_jul_11_2011(1981, valid_real_point3d(&aiming_origin),
                c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "&aiming_origin", aiming_origin.x, aiming_origin.y, aiming_origin.z));
            vassert_tag_debug_untracked_jul_11_2011(1982, valid_real_normal3d(&aiming_vector),
                c_string_builder("%s: assert_valid_real_normal3d(%f, %f, %f)", "&aiming_vector", aiming_vector.i, aiming_vector.j, aiming_vector.k));
            if (unit->unit.player_index != NONE)
            {
                s_game_globals_player_information const * player_information = player_get_global_player_information(unit->unit.player_index);
                vector3d forward = aiming_vector;
                vector3d left;
                vector3d up;
                real_point3d new_grenade_origin;
                if (normalize3d(cross_product3d(global_up3d, &forward, &left)) == 0.0f)
                {
                    left = *global_up3d;
                }
                normalize3d(cross_product3d(&forward, &left, &up));
                point_from_line3d(&aiming_origin, &forward, player_information->grenade_origin.i, &new_grenade_origin);
                point_from_line3d(&new_grenade_origin, &left, player_information->grenade_origin.j, &new_grenade_origin);
                point_from_line3d(&new_grenade_origin, &up, player_information->grenade_origin.k, &new_grenade_origin);
                {
                    real_point3d aim_point;
                    float pitch;
                    vector3d horizontal_direction;
                    horizontal_direction.i = aiming_vector.i;
                    horizontal_direction.j = aiming_vector.j;
                    horizontal_direction.k = 0.0f;
                    pitch = SIGN(aiming_vector.k) * (1.0f - magnitude3d(&horizontal_direction));
                    float function_input = pitch * 0.5f + 0.5f;
                    float dist = player_information->grenade_aim_function.evaluate_scalar(function_input, 0.0f);
                    point_from_line3d(&aiming_origin, &aiming_vector, dist, &aim_point);
                    vector_from_points3d(&new_grenade_origin, &aim_point, &aiming_vector);
                    normalize3d(&aiming_vector);
                    generate_event(_event_message, "grenade:throw: unit_pitch[-1,1]: %.2f input[0,1]: %.2f output(aiming dist): %.2f", pitch, function_input, dist);
                }
                initial_position = new_grenade_origin;
                initial_position_valid = true;
                premature = false;
            }
            {
                real_point3d grenade_position;
                if (initial_position_valid)
                {
                    grenade_position = initial_position;
                }
                else
                {
                    object_get_origin(throw_object_index, &grenade_position);
                }
                if (unit_get_inherited_velocity(unit_index, false, &grenade_position, &aiming_vector, &inherited_velocity))
                {
                    object_in_early_mover_join(unit_index, throw_object_index);
                    SET_FLAG(static_cast<object_header_datum *>(datum_get(object_header_data, throw_object_index))->flags, _object_header_post_update_bit, true);
                }
            }
            scale_vector3d(&aiming_vector, definition->unit.grenade_velocity, &grenade_throw_velocity);
            add_vectors3d(&grenade_throw_velocity, &inherited_velocity, &grenade_throw_velocity);
        }
        if (premature)
        {
            float power_fraction;
            if (action_state->throw_full_power_ticks > 0)
            {
                power_fraction = static_cast<float>(action_state->throw_ticks) / static_cast<float>(action_state->throw_full_power_ticks);
            }
            else
            {
                power_fraction = 1.0f;
            }
            if (power_fraction < 1.0f)
            {
                float fumble_speed = _real_random_range(get_random_seed_address(), "grenade-fumble-velocity", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2063, 0.6f, 1.4f);
                vector3d fumble_velocity;
                scale_vector3d(&unit->unit.aiming_vector, fumble_speed, &fumble_velocity);
                scale_vector3d(&grenade_throw_velocity, power_fraction, &grenade_throw_velocity);
                point_from_line3d(reinterpret_cast<real_point3d const *>(&grenade_throw_velocity), &fumble_velocity, 1.0f - power_fraction, reinterpret_cast<real_point3d *>(&grenade_throw_velocity));
            }
        }
        long result_object_index = throw_release(unit_index, predicted_aiming_origin, predicted_aiming_vector, initial_position_valid ? &initial_position : 0, 0, 0, &grenade_throw_velocity, true, boarding);
        if (result_object_index != NONE)
        {
            if (instant_networked)
            {
                projectile_handle_instant_networked_creation(result_object_index);
            }
            if (boarding)
            {
                projectile_set_as_boarding(result_object_index);
                projectile_attach(result_object_index, unit->object.parent_object_index, boarding_marker.node_index, &boarding_marker.matrix.position, 0);
                unit_cause_player_melee_attack(unit_index, _string_id_throw_grenade, 0, 1.0f);
            }
            ai_handle_grenade_release(unit_index, result_object_index);
        }
        if (unit->unit.player_index != NONE && grenade_type != NONE)
        {
            player_datum * player = static_cast<player_datum *>(datum_get(player_data, unit->unit.player_index));
            long recovery_time = 0;
            if (action_state->throw_release_ticks == NONE)
            {
                recovery_time = MAX(0, action_state->throw_completion_ticks - action_state->throw_ticks);
            }
            else
            {
                recovery_time = MAX(0, action_state->throw_release_ticks - action_state->throw_ticks);
            }
            player->grenade_suppression_timer = static_cast<signed char>(MIN(MAX(recovery_time, player->grenade_suppression_timer), 127));
        }
    }
}

static long throw_release(long unit_index, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector, real_point3d const * initial_position, vector3d const * initial_forward, vector3d const * initial_up, vector3d * initial_velocity, bool grenade, bool force_creation)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    long result = NONE;
    if (action_state->throw_object_index != NONE && object_try_and_get_and_verify_type(action_state->throw_object_index, NONE) == 0)
    {
        action_state->throw_object_index = NONE;
    }
    if (action_state->throw_object_index != NONE)
    {
        long throw_object_index = action_state->throw_object_index;
        long throw_type_index = action_state->throw_type_index;
        object_datum * throw_object = static_cast<object_datum *>(object_get_and_verify_type(throw_object_index, NONE));
        bool success = false;
        action_state->throw_object_index = NONE;
        action_state->throw_type_index = NONE;
        {
            bool deleted_when_deactivated = throw_object->object.flags.test(_object_deleted_when_deactivated_bit);
            throw_object->object.flags.set(_object_deleted_when_deactivated_bit, false);
            throw_object->object.physics_flags.set(_object_was_in_local_physics_bit, false);
            object_detach(throw_object_index);
            throw_object->object.flags.set(_object_deleted_when_deactivated_bit, deleted_when_deactivated);
        }
        if (simulation_query_local_predictive_control(unit_index, 1))
        {
            real_point3d aiming_origin;
            unit_get_camera_position(unit_index, &aiming_origin);
            vector3d aiming_vector = unit->unit.aiming_vector;
            simulation_request_unit_throw_release(unit_index, grenade ? 0 : 1, throw_type_index, (!grenade && initial_position != 0) ? initial_position : &aiming_origin, &aiming_vector);
        }
        else if (action_state->throw_predicted)
        {
            // The predicted object is discarded when the network owns the throw.
        }
        else
        {
            if (force_creation)
            {
                success = true;
            }
            else
            {
                if (initial_position != 0 || (initial_forward != 0 && initial_up != 0))
                {
                    object_set_position(throw_object_index, initial_position, initial_forward, initial_up, 0);
                    havok_object_set_position(throw_object_index, false, false, true);
                }
                {
                    vector3d local_space_velocity;
                    vector3d local_space_angular_velocity;
                    if (throw_object->object.physics_flags.test(_object_accepted_local_physics_bit) &&
                        object_get_early_mover_local_space_velocity(throw_object_index, &local_space_velocity, &local_space_angular_velocity, true, false))
                    {
                        add_vectors3d(&local_space_velocity, initial_velocity, initial_velocity);
                    }
                }
                {
                    vector3d left_vector;
                    cross_product3d(&unit->object.up, &unit->object.forward, &left_vector);
                    object_set_velocities(throw_object_index, global_zero_vector3d, global_zero_vector3d);
                    if ((FLAG(throw_object->object.m_object_identifier.get_type()) & _object_type_mask_projectile) != 0)
                    {
                        projectile_accelerate(throw_object_index, initial_velocity, &left_vector);
                    }
                    else
                    {
                        object_set_velocities(throw_object_index, initial_velocity, 0);
                    }
                }
                {
                    real_point3d camera_position;
                    unit_get_camera_position(unit_index, &camera_position);
                    success = object_force_inside_bsp(throw_object_index, &camera_position, unit_index);
                }
            }
        }
        if (success)
        {
            simulation_action_object_create(throw_object_index);
            result = throw_object_index;
        }
        else
        {
            object_delete(throw_object_index);
        }
        {
            s_active_camo_level_definition const * camo_def = unit_active_camouflage_get_level_definition(unit_index);
            if (camo_def != 0)
            {
                unit_active_camouflage_ding(unit_index, camo_def->ding);
            }
        }
    }
    action_state->throw_state = _throw_ending;
    return result;
}

static bool unit_get_inherited_velocity(long unit_index, bool include_localized_velocity, real_point3d const * position, vector3d const * aiming_vector, vector3d * initial_velocity)
{
    vector3d local_space_angular_velocity;
    unit_datum * unit = unit_get(unit_index);
    vector3d linear_velocity;
    bool in_early_mover = false;
    vector3d local_space_velocity;
    object_get_velocities(unit_index, &linear_velocity, 0);
    if (unit->object.physics_flags.test(_object_accepted_local_physics_bit) &&
        object_get_early_mover_local_space_velocity(unit_index, position, &local_space_velocity, &local_space_angular_velocity, true, false))
    {
        subtract_vectors3d(&linear_velocity, &local_space_velocity, &linear_velocity);
        in_early_mover = true;
    }
    if ((FLAG(object_get_type(unit_index)) & _object_type_mask_biped) != 0)
    {
        if (!biped_in_airborne_state(unit_index))
        {
            biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));
            if (reinterpret_cast<c_character_physics_component *>(reinterpret_cast<object_datum *>(biped)->biped.physics_storage)->get_mode() == c_character_physics_component::_mode_ground)
            {
                vector3d const * ground_plane = reinterpret_cast<c_character_physics_component *>(reinterpret_cast<object_datum *>(biped)->biped.physics_storage)->get_mode_ground()->get_ground_plane();
                vector3d ground_component;
                scale_vector3d(ground_plane, dot_product3d(ground_plane, &linear_velocity), &ground_component);
                subtract_vectors3d(&linear_velocity, &ground_component, &linear_velocity);
            }
        }
    }
    scale_vector3d(aiming_vector, dot_product3d(&linear_velocity, aiming_vector), initial_velocity);
    if (include_localized_velocity && in_early_mover)
    {
        add_vectors3d(initial_velocity, &local_space_velocity, initial_velocity);
    }
    return in_early_mover;
}

bool throw_grenade_update(long unit_index, e_action action_type)
{
    bool result = true;
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    action_state->throw_ticks += 1;
    switch (action_state->throw_state)
    {
    case _throw_wind_up:
        if (action_state->throw_ticks >= 2)
        {
            grenade_throw_move_to_hand(unit_index, false);
        }
        break;
    case _throw_ending:
        if (!motor_animation_running(unit_index, _string_id_throw_grenade) &&
            !motor_animation_running(unit_index, _string_id_throw_overheated) &&
            !motor_animation_running(unit_index, _string_id_throw_venting_1) &&
            !motor_animation_running(unit_index, _string_id_throw_venting_2))
        {
            grenade_throw_release(unit_index, true, 0, 0, false);
            action_state->throw_state = _throw_idle;
            result = false;
        }
        break;
    case _throw_in_hand:
        if (action_state->throw_ticks >= action_state->throw_full_power_ticks)
        {
            grenade_throw_release(unit_index, false, 0, 0, false);
        }
        break;
    default:
        break;
    }
    return result;
}

void throw_grenade_finished(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    if (unit->object.parent_object_index != NONE &&
        unit->unit.parent_seat_index != NONE &&
        unit_seat_is_boarding(unit->object.parent_object_index, unit->unit.parent_seat_index))
    {
        action_submit(unit_index, _action_vehicle_exit);
    }
}

void throw_grenade_interrupt(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    grenade_throw_release(unit_index, true, 0, 0, false);
    action_state->throw_state = _throw_idle;
}

bool throw_equipment_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    long weapon_index = unit_get_current_primary_weapon(unit_index);
    bool allow_throw = false;
    bool result = false;
    if (unit->object.m_object_identifier.get_type() == _object_type_biped)
    {
        if (request->grenade.network_throw_immediate)
        {
            allow_throw = true;
        }
        else if (!weapon_prevents_equipment_throwing(weapon_index) && !unit_acceleration_prevent_action(unit_index))
        {
            allow_throw = true;
        }
    }
    if (allow_throw && action_executing(unit_index, _action_grenade))
    {
        allow_throw = false;
    }
    if (allow_throw && unit->object.parent_object_index != NONE && unit->unit.parent_seat_index != NONE)
    {
        unit_datum * parent_unit = unit_get(unit->object.parent_object_index);
        unit_definition * parent_def = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent_unit->definition_index));
        unit_seat * seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_def->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
        if (!seat->flags.test(_unit_seat_allows_weapons_bit) || seat->flags.test(_unit_seat_boarding_bit))
        {
            allow_throw = false;
        }
    }
    if (allow_throw)
    {
        if (!request->equipment.network_throw_immediate && request->equipment.network_predicted && action_executing(unit_index, _action_equipment))
        {
            action_interrupt(unit_index, _action_equipment);
        }
        if (request->equipment.network_throw_immediate)
        {
            action_submit(unit_index, _action_secondary_weapon_drop);
            if (action_executing(unit_index, _action_equipment))
            {
                equipment_throw_release(unit_index, true, 0, 0);
            }
            action_state->throw_state = _throw_wind_up;
            action_state->throw_ticks = 0;
            action_state->throw_predicted = false;
            action_state->throw_type_index = request->equipment.equipment_definition_index;
            equipment_throw_move_to_hand(unit_index, request->equipment.network_death_equipment);
            equipment_throw_release(unit_index, false, &request->equipment.network_aiming_origin, &request->equipment.network_aiming_vector);
        }
        else if (!action_executing(unit_index, _action_equipment))
        {
            c_motor_request motor_request;
            action_submit(unit_index, _action_secondary_weapon_drop);
            motor_request.setup(static_cast<e_action>(request->type), static_cast<e_motor_task>(_motor_task_equipment));
            if (motor_system_submit(unit_index, &motor_request) != _motor_failed)
            {
                c_animation_channel * animation_channel = 0;
                c_motor_task * task = 0;
                bool has_key_time = false;
                float primary_key_time = 0.0f;
                float duration = 0.0f;
                task = motor_task_find_by_action(unit_index, static_cast<e_action>(request->type));
                assert_tag_debug_untracked_jul_11_2011(2936, task);
                animation_channel = motor_animation_task_get_channel(unit_index, task);
                assert_tag_debug_untracked_jul_11_2011(2938, animation_channel);
                duration = animation_channel->get_playback_duration();
                has_key_time = animation_channel->get_primary_key_authored_time(&primary_key_time);
                action_state->throw_type_index = request->equipment.equipment_definition_index;
                action_state->throw_state = _throw_wind_up;
                action_state->throw_ticks = 0;
                action_state->throw_predicted = request->equipment.network_predicted;
                action_state->throw_completion_ticks = static_cast<signed char>(game_seconds_to_ticks_round(duration));
                if (has_key_time)
                {
                    action_state->throw_full_power_ticks = static_cast<signed char>(game_seconds_to_ticks_round(primary_key_time));
                }
                else
                {
                    generate_event(_event_warning, "unit %s grenade-throw animation with no keyframe", object_describe(unit_index));
                    action_state->throw_full_power_ticks = 0;
                }
                if (unit->object.parent_object_index == NONE)
                {
                    unit_unzoom(unit_index, false);
                    unit_send_message_to_first_person(unit_index, static_cast<e_unit_messages>(_weapon_action_unit_msg_throw_equipment));
                }
                if (action_state->throw_type_index != NONE)
                {
                    s_equipment_full_definition * eq_def = static_cast<s_equipment_full_definition *>(tag_get(EQUIPMENT_DEFINITION_TAG, action_state->throw_type_index));
                    if (eq_def->spawner.count > 0)
                    {
                        s_equipment_type_spawner const * spawner = equipment_get_spawner_definition(action_state->throw_type_index);
                        if (spawner->spawned_object.index != NONE)
                        {
                            object_definition_predict_low(spawner->spawned_object.index);
                        }
                    }
                }
                simulation_action_unit_equipment_initiate(unit_index, action_state->throw_type_index);
                result = true;
            }
        }
    }
    return result;
}

static void equipment_throw_move_to_hand(long unit_index, bool network_death_equipment)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    bool can_throw_equipment = true;
    if (action_state->throw_predicted)
    {
    }
    else
    {
        long equipment_index = unit_get_current_equipment(unit_index);
        if (equipment_index != NONE)
        {
            equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
            s_equipment_full_definition * definition = static_cast<s_equipment_full_definition *>(tag_get(EQUIPMENT_DEFINITION_TAG, equipment->definition_index));
            if (definition->max_charges != 0)
            {
                equipment->runtime.charges_used++;
            }
            else
            {
                can_throw_equipment = false;
            }
        }
        else if (network_death_equipment)
        {
            long dropped_equipment_index = NONE;
            {
                long nearby_equipment_indices[32];
                long count = objects_in_sphere_attached(unit_index, 3, _object_type_mask_equipment, &unit->object.current_location, &unit->object.position, 2.0f * unit->object.object_bounding_radius, nearby_equipment_indices, 32);
                long index;
                for (index = 0; index < count; index++)
                {
                    equipment_datum * test_equipment = static_cast<equipment_datum *>(object_get_and_verify_type(nearby_equipment_indices[index], _object_type_mask_equipment));
                    assert_tag_debug_untracked_jul_11_2011(2594, test_equipment->object.parent_object_index==NONE);
                    if (test_equipment->definition_index == action_state->throw_type_index &&
                        test_equipment->runtime.previous_inventory_unit_index == unit_index)
                    {
                        dropped_equipment_index = nearby_equipment_indices[index];
                        break;
                    }
                }
            }
            if (dropped_equipment_index != NONE)
            {
                object_delete(dropped_equipment_index);
                can_throw_equipment = true;
            }
            else
            {
                generate_event(_event_warning, "unit 0x%08X '%s' death equipment denied because we couldn't find a nearby equipment (0x%08X '%s') that they dropped",
                    unit_index, object_describe(unit_index), action_state->throw_type_index, tag_get_name(action_state->throw_type_index));
                can_throw_equipment = false;
            }
        }
        else
        {
            can_throw_equipment = false;
        }
    }
    if (can_throw_equipment && action_state->throw_type_index != NONE)
    {
        throw_move_to_hand(unit_index, action_state->throw_type_index, 0);
    }
}

static void equipment_throw_release(long unit_index, bool premature, real_point3d const * predicted_aiming_origin, vector3d const * predicted_aiming_vector)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    if (action_state->throw_object_index != NONE && object_try_and_get_and_verify_type(action_state->throw_object_index, NONE) == 0)
    {
        action_state->throw_object_index = NONE;
    }
    if (action_state->throw_object_index != NONE)
    {
        vector3d aiming_vector;
        unit_get_aiming_vector(unit_index, &aiming_vector);
        vector3d initial_velocity = aiming_vector;
        vector3d orientation_vector = aiming_vector;
        orientation_vector.k = 0.0f;
        if (normalize3d(&orientation_vector) != NONE)
        {
            bool position_valid;
            {
                real_point3d position;
                s_equipment_full_definition * eq_def = 0;
                s_equipment_type_spawner const * spawner = 0;
                position_valid = false;
                if (action_state->throw_type_index != NONE)
                {
                    eq_def = static_cast<s_equipment_full_definition *>(tag_get(EQUIPMENT_DEFINITION_TAG, action_state->throw_type_index));
                    if (eq_def->spawner.count > 0)
                    {
                        spawner = equipment_get_spawner_definition(action_state->throw_type_index);
                    }
                }
                if (action_state->throw_object_index != NONE)
                {
                    if (spawner != 0)
                    {
                        equipment_calculate_spawn_location(unit_index, spawner->spawn_radius, spawner->spawn_offset, spawner->spawn_height, spawner->spawn_type, &position, 0);
                    }
                    else
                    {
                        object_get_origin(action_state->throw_object_index, &position);
                    }
                    position_valid = true;
                }
                if (spawner != 0 && !simulation_query_local_predictive_control(unit_index, 1) && !action_state->throw_predicted)
                {
                    long old_object_index = action_state->throw_object_index;
                    if (throw_move_to_hand(unit_index, spawner->spawned_object.index, 0) && old_object_index != action_state->throw_object_index)
                    {
                        object_delete(old_object_index);
                    }
                }
                if (unit->unit.actor_index != NONE && actor_aim_equipment(unit->unit.actor_index, action_state->throw_object_index, &initial_velocity))
                {
                    vector3d temp_aiming = initial_velocity;
                    temp_aiming.k = 0.0f;
                    if (normalize3d(&temp_aiming) > 0.0f)
                    {
                        orientation_vector = temp_aiming;
                        aiming_vector = initial_velocity;
                        normalize3d(&aiming_vector);
                    }
                }
                else if (spawner != 0)
                {
                    real_point3d temp_pos;
                    real_point3d const * inherit_pos = predicted_aiming_origin;
                    if (inherit_pos == 0)
                    {
                        inherit_pos = object_get_origin(unit_index, &temp_pos);
                    }
                    vector3d inherited_velocity;
                    unit_get_inherited_velocity(unit_index, true, inherit_pos, &aiming_vector, &inherited_velocity);
                    point_from_line3d(reinterpret_cast<real_point3d const *>(&inherited_velocity), &aiming_vector, spawner->spawn_velocity, reinterpret_cast<real_point3d *>(&initial_velocity));
                }
                {
                    long object_index = throw_release(unit_index, predicted_aiming_origin, predicted_aiming_vector, position_valid ? &position : 0, &orientation_vector, global_up3d, &initial_velocity, false, false);
                    if (object_index != NONE)
                    {
                        s_damage_owner damage_owner;
                        object_in_early_mover_join(unit_index, object_index);
                        damage_compute_damage_owner_from_object_index(unit_index, &damage_owner);
                        object_set_damage_owner(object_index, &damage_owner, true);
                        if ((FLAG(object_get_type(object_index)) & _object_type_mask_equipment) != 0)
                        {
                            equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(object_index, _object_type_mask_equipment));
                            *reinterpret_cast<s_damage_owner *>(equipment->runtime.runtime_damage_owner_storage) = damage_owner;
                            c_flags<e_animation_state_change_flags, unsigned short, 16, s_default_enum_string_resolver> state_flags(130);
                            equipment_begin_animation_state(object_index, 735, state_flags, k_animation_playback_default_flags);
                        }
                        ai_handle_equipment_release(object_index, unit_index);
                    }
                }
                if (spawner != 0 && spawner->spawned_effect.index != NONE)
                {
                    effect_new_from_point_vector(spawner->spawned_effect.index, position_valid ? &position : global_origin3d, &aiming_vector, global_up3d, _match_all_markers_yes, _effect_deterministic, 0, 0);
                }
            }
        }
    }
}

bool throw_equipment_update(long unit_index, e_action action_type)
{
    bool result = true;
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    action_state->throw_ticks += 1;
    switch (action_state->throw_state)
    {
    case _throw_wind_up:
        if (action_state->throw_ticks >= 2)
        {
            equipment_throw_move_to_hand(unit_index, false);
        }
        break;
    case _throw_ending:
        if (!motor_animation_running(unit_index, _string_id_throw_equipment))
        {
            equipment_throw_release(unit_index, true, 0, 0);
            action_state->throw_state = _throw_idle;
            result = false;
        }
        break;
    case _throw_in_hand:
        if (action_state->throw_ticks >= action_state->throw_full_power_ticks)
        {
            equipment_throw_release(unit_index, false, 0, 0);
        }
        break;
    default:
        break;
    }
    return result;
}

void throw_equipment_interrupt(long unit_index, e_action action_type)
{
    unit_datum * unit = unit_get(unit_index);
    s_action_state * action_state = unit_action_state_get(unit_index, unit);
    if (action_state->throw_state == _throw_wind_up)
    {
        equipment_throw_move_to_hand(unit_index, false);
    }
    equipment_throw_release(unit_index, true, 0, 0);
    action_state->throw_state = _throw_idle;
}

bool unit_action_kamikaze_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    bool result = false;
    if (unit->unit.actor_index != NONE &&
        (scenario_get_game_globals()->grenades.count != 0
            ? static_cast<s_game_globals_grenade *>(tag_block_get_element_with_size(&scenario_get_game_globals()->grenades, _grenade_type_covenant_plasma, sizeof(s_game_globals_grenade)))
            : 0) != 0)
    {
        c_motor_request_animation motor_request;
        motor_request.setup(static_cast<e_action>(request->type), _string_id_go_kamikaze, _string_id_go_kamikaze, 0.2f, false, 0, 0);
        result = motor_system_submit(unit_index, &motor_request) == _motor_persistent;
    }
    return result;
}

void unit_action_kamikaze_event(long unit_index, e_action action_type, c_flags<e_animation_frame_event_types, unsigned long, 23, s_default_enum_string_resolver> event_flags)
{
    if (event_flags.test(_animation_frame_event_primary_keyframe))
    {
        unit_datum * unit = unit_get(unit_index);
        if (unit->unit.actor_index != NONE)
        {
            if (actor_create_kamikaze_grenades(unit->unit.actor_index))
            {
                action_submit(unit_index, _action_primary_weapon_drop);
                action_submit(unit_index, _action_secondary_weapon_drop);
            }
            else
            {
                generate_event(_event_warning, "something went wrong generating kamikaze grenades!");
            }
        }
        else
        {
            generate_event(_event_warning, "unit is kamikaze with no actor index!");
        }
    }
}

bool unit_action_weapon_drop_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    bool primary_weapon = request->type == _action_primary_weapon_drop;
    long weapon_set_index = primary_weapon ? _unit_weapon_set_primary : _unit_weapon_set_secondary;
    long current_inventory_index = unit->unit.current_weapon_set.weapon_indices[weapon_set_index];
    long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[weapon_set_index]);
    bool dropped_weapon = false;
    unit_verify_inventory(unit_index);
    if (weapon_index != NONE)
    {
        e_unit_drop_type drop_type;
        bool desire_new_weapon;
        if (!primary_weapon)
        {
            drop_type = static_cast<e_unit_drop_type>(3);
            desire_new_weapon = false;
        }
        else if (unit_is_dual_wielding(unit_index))
        {
            drop_type = static_cast<e_unit_drop_type>(2);
            desire_new_weapon = !request->weapon_drop.dont_ready_next_weapon;
        }
        else
        {
            drop_type = _unit_drop_type_default;
            desire_new_weapon = !request->weapon_drop.dont_ready_next_weapon;
        }
        if (action_executing(unit_index, _action_player_melee))
        {
            action_interrupt(unit_index, _action_player_melee);
        }
        {
            long other_weapon_set_index = primary_weapon ? _unit_weapon_set_secondary : _unit_weapon_set_primary;
            long other_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[other_weapon_set_index]);
            if (weapon_index != NONE && other_weapon_index != NONE)
            {
                if (weapon_get(weapon_index)->definition_index == weapon_get(other_weapon_index)->definition_index)
                {
                    weapon_steal_goodies(other_weapon_index, weapon_index);
                }
            }
        }
        if (request->weapon_drop.suppress_network_event)
        {
        }
        else
        {
            simulation_request_drop_weapon(unit_index, static_cast<short>(weapon_set_index));
        }
        unit_action_weapon_put_away_end(unit_index, primary_weapon, false);
        unit_inventory_drop_weapon(unit_index, static_cast<short>(current_inventory_index), drop_type, desire_new_weapon);
        assert_tag_debug_untracked_jul_11_2011(3226, unit->unit.desired_weapon_set.weapon_indices[weapon_set_index]!=current_inventory_index);
        unit_action_weapon_ready(unit_index, _string_id_current, false, false, primary_weapon);
        unit_verify_inventory(unit_index);
        unit_unzoom(unit_index, false);
        dropped_weapon = true;
    }
    if (current_inventory_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(3240, unit->unit.weapon_object_indices[current_inventory_index]==NONE);
    }
    return dropped_weapon;
}

bool unit_action_weapon_pickup_submit(long unit_index, action_request const * request)
{
    bool result;
    {
        unit_datum * unit = unit_get(unit_index);
        weapon_datum * weapon = weapon_get(request->weapon_pickup.weapon_index);
        result = false;
        unit_verify_inventory(unit_index);
        {
            unit_weapon_pickup_result pickup_result;
            short required_resources;
            if (weapon->item.inventory_unit_index == NONE &&
                unit_can_pickup_weapon(unit_index, request->weapon_pickup.weapon_index, static_cast<e_weapon_addition_method>(request->weapon_pickup.add_weapon_mode), &pickup_result) &&
                unit_test_pickup_with_mode(unit_index, &pickup_result, static_cast<e_weapon_addition_method>(request->weapon_pickup.add_weapon_mode), &required_resources) &&
                motor_task_allow(unit_index, _action_weapon_pickup, required_resources))
            {
                motor_task_interrupt(unit_index, required_resources, 0);
                if (unit_add_weapon_to_inventory(unit_index, request->weapon_pickup.weapon_index, static_cast<e_weapon_addition_method>(request->weapon_pickup.add_weapon_mode)))
                {
                    unit_unzoom(unit_index, false);
                    if (unit->unit.player_index != NONE)
                    {
                        chud_messaging_picked_up_weapon(unit->unit.player_index, weapon->definition_index);
                        data_mine_insert_weapon_event("weapon pickup", unit_index, weapon->definition_index);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}

bool unit_action_weapon_trade_submit(long unit_index, action_request const * request)
{
    unit_datum * unit = unit_get(unit_index);
    bool result = false;
    if (unit->unit.player_index == NONE)
    {
        player_datum * player = static_cast<player_datum *>(datum_get(player_data, request->weapon_trade.player_index));
        long player_unit_index = player->unit_index;
        e_motor_program program = mover_get_motor_program(unit_index);
        bool complete_trade = false;
        bool get_attention_on_failure = false;
        if (!unit_is_busy(unit_index) || action_executing(unit_index, _action_ai_impulse))
        {
            switch (static_cast<long>(program))
            {
            case 0:
            case 1:
                {
                    vector3d unit_facing;
                    real_point3d unit_head;
                    real_point3d player_head;
                    vector3d player_to_unit;
                    unit_get_facing_vector(unit_index, &unit_facing);
                    unit_get_head_position(player->unit_index, &player_head);
                    unit_get_head_position(unit_index, &unit_head);
                    vector_from_points3d(&player_head, &unit_head, &player_to_unit);
                    complete_trade = dot_product3d(&unit_facing, &player_to_unit) < 0.0f;
                    get_attention_on_failure = true;
                }
                break;
            case 3:
            case 6:
            case 9:
                complete_trade = true;
                break;
            default:
                break;
            }
        }
        if (complete_trade)
        {
            long weapon_index = unit_get_current_primary_weapon(unit_index);
            long player_weapon_index = unit_get_current_primary_weapon(player_unit_index);
            if (weapon_index != NONE)
            {
                action_request drop_request;
                drop_request.type = _action_primary_weapon_drop;
                drop_request.weapon_drop.dont_ready_next_weapon = true;
                unit_action_weapon_drop_submit(unit_index, &drop_request);
                result = unit_add_weapon_to_inventory(player_unit_index, weapon_index, static_cast<e_weapon_addition_method>(4));
                if (result)
                {
                    bool successful_trade = false;
                    if (player_weapon_index != NONE)
                    {
                        weapon_datum * weapon = weapon_get(player_weapon_index);
                        if (weapon->item.inventory_state != _item_inventory_state_free)
                        {
                            assert_tag_debug_untracked_jul_11_2011(3396, weapon->item.inventory_unit_index == player_unit_index);
                            unit_force_drop_weapon(player_unit_index, player_weapon_index, false, false);
                        }
                        successful_trade = unit_add_weapon_to_inventory(unit_index, player_weapon_index, _unit_add_weapon_as_primary_weapon);
                    }
                    if (unit->unit.actor_index != NONE)
                    {
                        if (successful_trade)
                        {
                            ai_handle_weapon_trade(unit->unit.actor_index, request->weapon_trade.player_index, weapon_index, player_weapon_index);
                        }
                        else
                        {
                            ai_handle_weapon_trade(unit->unit.actor_index, request->weapon_trade.player_index, weapon_index, NONE);
                        }
                    }
                    if (successful_trade && player_is_local(request->weapon_trade.player_index) && static_cast<long>(player->machine_controller_index) != -1)
                    {
                        controller_grant_achievement(player->machine_controller_index, static_cast<e_achievement>(0));
                    }
                    if (action_executing(unit_index, _action_ai_impulse))
                    {
                        action_interrupt(unit_index, _action_ai_impulse);
                    }
                }
                else if (weapon_index != NONE)
                {
                    unit_add_weapon_to_inventory(unit_index, weapon_index, _unit_add_weapon_as_primary_weapon);
                }
            }
        }
        else if (unit->unit.actor_index != NONE && get_attention_on_failure)
        {
            ai_handle_get_attention(unit->unit.actor_index, player->unit_index);
            result = true;
        }
    }
    return result;
}
