#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\equipment.cpp"

/* ---------- headers */

#include "omaha\items\equipment.h"
#include "omaha\items\equipment_definitions.h"
#include "omaha\items\equipment_types.h"
#include "omaha\items\items.h"
#include "omaha\items\weapons.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\units\units.h"
#include "omaha\units\bipeds.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\players.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\cheats.h"
#include "omaha\game\materials.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_dialogue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\animations\animation_manager.h"
#include "omaha\animations\mixing_board\channels\channel_base.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\simulation\game_interface\simulation_game_items.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\math\real_math.h"
#include "omaha\math\function_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum
{
    EQUIPMENT_DEFINITION_TAG = 'eqip',
};

static float const k_equipment_deactivate_minimum_age_seconds = 0.1f;
static float const k_equipment_minimum_active_duration = 0.001f;
static float const k_equipment_maximum_speed_epsilon = 0.0001f;
static float const k_equipment_noise_maker_angular_speed_degrees = 20.0f;
static float const k_equipment_noise_maker_random_scale = 1.0f / 65535.0f;
static float const k_equipment_spawn_max_distance_scale = 3.0f;
static float const k_equipment_age_function_divisor = 5.0f;

static long const k_equipment_action_use = 19;
static long const k_equipment_action_special_move = 20;
static long const k_equipment_dialogue_event_type = 134;

static long const k_equipment_function_active = 313;
static long const k_equipment_function_age = 491;
static long const k_equipment_function_energy = 1175;
static long const k_equipment_function_energy_burned = 1176;

static long const k_equipment_animation_idle_inactive = 12;
static long const k_equipment_animation_idle_active = 632;
static long const k_equipment_animation_mode_default = 282;
static unsigned short const k_equipment_initial_animation_change_flags = 130;

enum e_action;
extern bool action_executing(long mover_index, e_action action_type);
extern void action_interrupt(long mover_index, e_action action_type);
extern bool action_submit(long mover_index, e_action action_type);
extern bool motor_system_in_airborne_state(long object_index);

/* ---------- private helpers */

#define equipment_get(equipment_index) static_cast<equipment_datum *>(object_get_and_verify_type((equipment_index), _object_type_mask_equipment))
#define equipment_definition_get(definition_index) static_cast<s_equipment_full_definition const *>(tag_get(EQUIPMENT_DEFINITION_TAG, (definition_index)))

#define EQUIPMENT_REAL_RANDOM_RANGE(seed_ptr, min_val, max_val) \
    ((*(seed_ptr) = 1664525 * (*(seed_ptr)) + 1013904223), \
     ((min_val) + ((max_val) - (min_val)) * (static_cast<float>((*(seed_ptr)) >> 16) * k_equipment_noise_maker_random_scale)))

/* ---------- forward prototypes */

e_equipment_type & operator++(e_equipment_type & type);
bool equipment_update_phantoms(long equipment_index);
bool equipment_update_animation(long equipment_index);
bool equipment_update_effects(long equipment_index);
bool equipment_update_predicted_timers(long equipment_index);
bool equipment_update_queued_sprint(long equipment_index);
bool equipment_update_energy(long equipment_index);
bool equipment_is_active_authoritative(long equipment_index);
bool equipment_action_suppression_active(long equipment_index);
void equipment_definition_handle_pickup(long player_index, long equipment_definition_index);
bool equipment_test_activation_restrictions(long equipment_index, bool currently_active);
bool equipment_begin_activation_animation(long equipment_index);
bool equipment_activate_local_player(long equipment_index);
void equipment_reset_prediction_timer(long equipment_index);
bool equipment_can_be_activated(long equipment_index);
void equipment_activate_on_authority(long equipment_index);
void equipment_play_activation_effects(long equipment_index);
long equipment_try_and_get_owner_player_index(long equipment_index);
bool player_can_use_equipment(long player_index);
bool equipment_activate_client_request(long equipment_index);
bool equipment_activate_host_update(long equipment_index);
void equipment_handle_activation_attempted_while_disabled_by_player_traits(long player_index, long equipment_index);
bool equipment_deactivate_local_player(long equipment_index);
void equipment_deactivate_effects(long equipment_index);
void equipment_deactivate_on_authority(long equipment_index);
bool equipment_deactivate_client_request(long equipment_index);
bool equipment_deactivate_host_update(long equipment_index);
bool equipment_begin_animation_state(long equipment_index, long animation_name, c_animation_state_change_flags state_change_flags, c_animation_playback_flags playback_flags);
long equipment_get_age_authoritative(long equipment_index);
long equipment_animation_get_desired_idle(long equipment_index);
bool equipment_owner_has_infinite_energy(long equipment_index);
long equipment_remaining_charges(long equipment_index);

/* ---------- public code */

bool equipment_new(long equipment_index, s_object_placement_data * placement_data, bool * out_delete_immediately)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long current_tick = game_time_get();
    equipment->runtime.creation_time = current_tick;
    equipment->runtime.runtime_activation_time = NONE;
    equipment->runtime.recharge_delay_ticks = 0;
    equipment->runtime.action_suppression_ticks = 0;
    equipment->runtime.charges_used = 0;
    equipment->runtime.runtime_trigger_ticks = 0;
    *reinterpret_cast<s_damage_owner *>(equipment->runtime.runtime_damage_owner_storage) = *global_damage_owner_unknown;
    equipment->runtime.active_effect_index = NONE;
    equipment->runtime.activation_effect_index = NONE;
    equipment->runtime.runtime_jet_pack_thrust = 0.0f;
    equipment->runtime.runtime_previous_jet_pack_thrust = 0.0f;
    equipment->runtime.runtime_hologram_index = NONE;
    equipment->runtime.runtime_special_weapon_index = NONE;
    equipment->runtime.runtime_spawned_object_index = NONE;
    equipment->runtime.runtime_warmup_ticks_elapsed = 0;

    long idle_state = equipment_animation_get_desired_idle(equipment_index);
    c_animation_state_change_flags change_flags(static_cast<e_animation_state_change_flags>(k_equipment_initial_animation_change_flags));
    equipment_begin_animation_state(equipment_index, idle_state, change_flags, k_animation_playback_default_looping_flags);

    equipment->runtime.runtime_energy = 1.0f;
    equipment->runtime.authoritative_activation_time = NONE;
    equipment->runtime.prediction_timer = NONE;

    for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
    {
        if (equipment_definition_has_type(equipment->definition_index, type))
        {
            g_equipment_types[type]->equipment_new(equipment_index);
        }
    }

    return true;
}

e_equipment_type & operator++(e_equipment_type & type)
{
    type = static_cast<e_equipment_type>(static_cast<long>(type) + 1);
    return type;
}

void equipment_place(long equipment_index, s_scenario_equipment const * scenario_equipment)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    object_set_invalid_for_recycling(equipment_index, true);
    equipment->runtime.item_flags.set(_item_does_not_accelerate_bit, (scenario_equipment->equipment_flags & 4) == 0);
}

void equipment_create_children(long equipment_index, c_flags<e_object_placement_flags, unsigned long, 12, s_default_enum_string_resolver> const & placement_flags)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
    {
        if (equipment_definition_has_type(equipment->definition_index, type))
        {
            g_equipment_types[type]->create_children(equipment_index);
        }
    }
}

bool equipment_update(long equipment_index)
{
    equipment_datum * target_equipment = equipment_get(equipment_index);
    float active_fraction;
    bool valid;
    bool is_throwable;

    active_fraction = 0.0f;
    valid = false;
    is_throwable = game_get_grenade_type_index_from_item_definition(target_equipment->definition_index) != NONE;

    valid = equipment_update_phantoms(equipment_index);
    if (!target_equipment->object.damage_flags.test(_object_dead_bit) && !is_throwable)
    {
        valid = equipment_update_queued_sprint(equipment_index) || valid;
        valid = equipment_update_animation(equipment_index) || valid;
        valid = equipment_update_predicted_timers(equipment_index) || valid;
        valid = equipment_update_energy(equipment_index) || valid;

        if (target_equipment->runtime.action_suppression_ticks > 0)
        {
            target_equipment->runtime.action_suppression_ticks--;
            valid = true;
        }

        active_fraction = equipment_active_fraction(equipment_index);
        valid = (active_fraction > 0.0f) || valid;
        valid = equipment_update_effects(equipment_index) || valid;

        if (active_fraction > 0.0f && !equipment_test_activation_restrictions(equipment_index, true))
        {
            equipment_deactivate(equipment_index, _equipment_activation_source_local);
        }

        if (active_fraction > 0.0f && target_equipment->runtime.runtime_flags.test(_equipment_datum_activation_animation_queued_bit))
        {
            equipment_begin_activation_animation(equipment_index);
        }

        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(target_equipment->definition_index, type))
            {
                valid = g_equipment_types[type]->update(equipment_index) || valid;
            }
        }
    }

    return valid;
}

bool equipment_update_phantoms(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * equipment_definition;
    long root_object_index;
    object_datum * root_object;
    bool valid;

    equipment_definition = equipment_definition_get(equipment->definition_index);
    root_object_index = object_get_root_object(equipment_index);
    root_object = static_cast<object_datum *>(object_get_and_verify_type(root_object_index, NONE));
    valid = false;

    if (root_object->object.physics_flags.test(_object_physics_has_havok_shape_phantoms_bit) &&
        root_object->object.havok_component_index != NONE)
    {
        long update_delay_ticks = game_seconds_to_ticks_round(equipment_definition->phantom_update_delay);
        c_havok_component * havok_component = get_havok_component(root_object->object.havok_component_index);
        long current_age = equipment_get_age_authoritative(equipment_index);

        if (update_delay_ticks != 0 && equipment->runtime.runtime_activation_time != NONE && current_age == update_delay_ticks)
        {
            object_set_at_rest(root_object_index, false);
        }

        if (equipment->runtime.runtime_activation_time == NONE || current_age >= update_delay_ticks)
        {
            havok_component->update_phantoms(true);
            valid = true;
        }
    }

    return valid;
}

bool equipment_update_animation(long equipment_index)
{
    bool updated = false;
    return updated;
}

bool equipment_update_effects(long equipment_index)
{
    equipment_datum * equipment_ptr = equipment_get(equipment_index);
    s_equipment_full_definition const * tag_def = equipment_definition_get(equipment_ptr->definition_index);
    long unit_index = equipment_ptr->runtime.inventory_unit_index;
    bool was_activated = false;

    if (tag_def->active_effect_tag_index != NONE &&
        equipment_is_active(equipment_index) &&
        !equipment_is_warming_up(equipment_index))
    {
        if (equipment_ptr->runtime.active_effect_index == NONE && unit_index != NONE)
        {
            equipment_ptr->runtime.active_effect_index = equipment_effect_new_on_object(equipment_index, tag_def->active_effect_tag_index, 0.0f);
        }
        else
        {
            effect_ping(equipment_ptr->runtime.active_effect_index, tag_def->active_effect_tag_index, 0.0f, 0.0f, false);
        }
        was_activated = true;
    }

    return was_activated;
}

bool equipment_update_predicted_timers(long equipment_index)
{
    equipment_datum * equipment;
    bool return_value;

    return_value = false;
    equipment = equipment_get(equipment_index);

    if (game_is_authoritative())
    {
    }
    else if (equipment->runtime.prediction_timer != NONE)
    {
        equipment->runtime.prediction_timer--;
        if (equipment->runtime.prediction_timer == NONE)
        {
            bool predicted_active = equipment_is_active(equipment_index);
            bool authoritative_active = equipment_is_active_authoritative(equipment_index);
            if (predicted_active && !authoritative_active)
            {
                equipment_deactivate(equipment_index, _equipment_activation_source_host_update);
            }
            else if (!predicted_active && authoritative_active)
            {
                equipment_activate(equipment_index, _equipment_activation_source_host_update);
            }
        }
        return_value = true;
    }

    return return_value;
}

bool equipment_update_queued_sprint(long equipment_index)
{
    bool updated = false;
    if (!game_is_distributed() || simulation_query_local_control(equipment_index, _simulation_query_control_weapon))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        if (equipment->runtime.runtime_flags.test(_equipment_datum_queued_sprint_bit))
        {
            if (equipment->runtime.inventory_unit_index != NONE &&
                !motor_system_in_airborne_state(equipment->runtime.inventory_unit_index))
            {
                equipment_activate(equipment_index, _equipment_activation_source_local);
                equipment->runtime.runtime_flags.set(_equipment_datum_queued_sprint_bit, false);
            }
            updated = true;
        }
    }
    return updated;
}

bool equipment_update_energy(long equipment_index)
{
    bool did_update = false;
    bool energy_changed = false;
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * tag_def = equipment_definition_get(equipment->definition_index);
    float previous_energy = equipment->runtime.runtime_energy;
    float maximum_energy = 1.0f;
    float active_fraction = equipment_active_fraction(equipment_index);
    bool is_active = active_fraction > 0.0f;

    if (equipment->runtime.runtime_activation_time != NONE && !is_active && game_is_authoritative())
    {
        equipment_deactivate(equipment_index, _equipment_activation_source_local);
    }
    else if (is_active)
    {
        bool drain_energy = true;
        if (equipment_is_warming_up(equipment_index))
        {
            drain_energy = false;
        }
        if (drain_energy)
        {
            equipment->runtime.runtime_energy += tag_def->energy_change_per_second * game_tick_length();
            if (tag_def->maximum_speed > k_equipment_maximum_speed_epsilon)
            {
                vector3d velocity;
                object_get_localized_velocities(equipment_index, &velocity, NULL, NULL, NULL);
                velocity.k = 0.0f;
                float planar_speed = magnitude3d(&velocity);
                float speed_fraction = real_pin_0_1(planar_speed / tag_def->maximum_speed);
                float speed_drain = tag_def->energy_drain_by_speed.evaluate_scalar(speed_fraction, 0.0f);
                equipment->runtime.runtime_energy += speed_drain * game_tick_length();
            }
        }
    }
    else if (equipment->runtime.recharge_delay_ticks <= 0)
    {
        equipment->runtime.runtime_energy += tag_def->energy_recharge_time / static_cast<float>(game_tick_rate());
    }
    else
    {
        equipment->runtime.recharge_delay_ticks--;
        did_update = true;
    }

    equipment->runtime.runtime_energy = PIN(equipment->runtime.runtime_energy, 0.0f, maximum_energy);

    if (equipment_owner_has_infinite_energy(equipment_index))
    {
        equipment->runtime.runtime_energy = maximum_energy;
    }

    if (previous_energy < maximum_energy &&
        equipment->runtime.runtime_energy == maximum_energy &&
        tag_def->full_energy_effect_tag_index != NONE &&
        equipment->runtime.inventory_unit_index != NONE)
    {
        equipment_effect_new_on_object(equipment_index, tag_def->full_energy_effect_tag_index, 0.0f);
    }

    if (is_active && equipment->runtime.runtime_energy <= 0.0f)
    {
        bool should_deactivate = false;
        if (game_is_distributed())
        {
            long controlling_player_index = NONE;
            simulation_query_control(equipment_index, _simulation_query_control_weapon, &controlling_player_index);
            if (controlling_player_index == NONE || player_is_local(controlling_player_index))
            {
                should_deactivate = true;
            }
        }
        else
        {
            should_deactivate = true;
        }

        if (should_deactivate)
        {
            equipment_deactivate(equipment_index, _equipment_activation_source_local);
            did_update = true;
        }
    }

    energy_changed = (previous_energy != equipment->runtime.runtime_energy);
    if (energy_changed)
    {
        simulation_action_object_update(equipment_index, _simulation_item_update_equipment_energy_bit);
        did_update = true;
    }

    return did_update;
}

bool equipment_override_damage_material_type(long equipment_index, c_global_material_type * out_material_type)
{
    equipment_datum * datum = equipment_get(equipment_index);
    bool overridden = false;

    if (equipment_definition_has_type(datum->definition_index, _equipment_type_invincibility_mode) &&
        equipment_active_fraction(equipment_index) != 0.0f &&
        !equipment_is_warming_up(equipment_index))
    {
        s_equipment_invincibility_mode_definition_view const * definition =
            reinterpret_cast<s_equipment_invincibility_mode_definition_view const *>(equipment_get_invincibility_mode_definition(datum->definition_index));
        *out_material_type = *reinterpret_cast<c_global_material_type const *>(definition->override_damage_material_storage);
        overridden = true;
    }

    return overridden;
}

bool equipment_prevents_instant_kills(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool prevents = false;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode) &&
        equipment_active_fraction(equipment_index) != 0.0f &&
        !equipment_is_warming_up(equipment_index))
    {
        prevents = true;
    }

    return prevents;
}

void equipment_client_requests_key_frame_action(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
    {
        if (equipment_definition_has_type(equipment->definition_index, type))
        {
            g_equipment_types[type]->handle_client_key_frame_request(equipment_index);
        }
    }
}

bool equipment_override_melee_damage(long equipment_index, s_melee_damage_effects const ** out_damage_effects, s_melee_damage_effects const ** out_response_effects)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool overridden = false;

    if (equipment_is_active(equipment_index) &&
        !equipment_is_warming_up(equipment_index) &&
        equipment_definition_has_type(equipment->definition_index, _equipment_type_power_fist))
    {
        s_equipment_type_power_fist const * definition = equipment_get_power_fist_definition(equipment->definition_index);
        *out_damage_effects = reinterpret_cast<s_melee_damage_effects const *>(definition->melee_damage_effects_storage);
        *out_response_effects = reinterpret_cast<s_melee_damage_effects const *>(definition->melee_response_effects_storage);
        overridden = true;
    }

    return overridden;
}

bool equipment_override_collision_damage(long equipment_index, long * out_damage_definition_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool overridden = false;

    if (equipment_is_active(equipment_index) &&
        !equipment_is_warming_up(equipment_index) &&
        equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode))
    {
        s_equipment_invincibility_mode_definition_view const * definition =
            reinterpret_cast<s_equipment_invincibility_mode_definition_view const *>(equipment_get_invincibility_mode_definition(equipment->definition_index));
        if (definition->collision_damage_index != NONE)
        {
            *out_damage_definition_index = definition->collision_damage_index;
            overridden = true;
        }
    }

    return overridden;
}

bool equipment_melee_reflect_response_damage(long unit_index, long equipment_index, long * out_damage_definition_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool reflected = false;

    if (equipment_is_active(equipment_index) &&
        !equipment_is_warming_up(equipment_index) &&
        equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode))
    {
        s_equipment_invincibility_mode_definition_view const * definition =
            reinterpret_cast<s_equipment_invincibility_mode_definition_view const *>(equipment_get_invincibility_mode_definition(equipment->definition_index));
        unit_datum * unit = unit_get(unit_index);
        if (unit->unit.actor_index != NONE && definition->melee_reflect_response_damage_index != NONE)
        {
            *out_damage_definition_index = definition->melee_reflect_response_damage_index;
            reflected = true;
        }
        else if (unit->unit.player_index != NONE && definition->melee_reflect_secondary_damage_index != NONE)
        {
            *out_damage_definition_index = definition->melee_reflect_secondary_damage_index;
            reflected = true;
        }
    }

    return reflected;
}

bool equipment_is_object_in_showme_range(long object_index)
{
    bool in_range = false;
    return in_range;
}

bool equipment_desires_3rd_person_camera(long equipment_index)
{
    bool desires = false;
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);

    if (definition->flags.test(_equipment_forces_3rd_person_camera_bit))
    {
        desires = true;
    }
    else if (definition->flags.test(_equipment_desires_3rd_person_camera_bit))
    {
        if (equipment_active_fraction(equipment_index) > 0.0f ||
            biped_is_animation_controlled_by_equipment(equipment->runtime.inventory_unit_index))
        {
            desires = true;
        }
    }

    return desires;
}

bool equipment_desires_hidden_reticule(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * tag_definition = equipment_definition_get(equipment->definition_index);
    bool return_value = false;

    if (tag_definition->flags.test(_equipment_desires_hidden_reticule_bit))
    {
        if (equipment_active_fraction(equipment_index) > 0.0f ||
            biped_is_animation_controlled_by_equipment(equipment->runtime.inventory_unit_index))
        {
            return_value = true;
        }
    }

    return return_value;
}

bool equipment_blocks_tracking(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * item_definition = equipment_definition_get(equipment->definition_index);
    bool valid = false;

    if (item_definition->flags.test(_equipment_blocks_tracking_bit))
    {
        if (equipment_active_fraction(equipment_index) > 0.0f ||
            (equipment->runtime.inventory_unit_index != NONE &&
             biped_is_animation_controlled_by_equipment(equipment->runtime.inventory_unit_index)))
        {
            valid = true;
        }
    }

    return valid;
}

bool equipment_get_unit_camera(long equipment_index, s_unit_camera const ** out_unit_camera)
{
    bool valid = false;
    if (equipment_desires_3rd_person_camera(equipment_index))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
        if (definition->unit_camera_overrides.count > 0)
        {
            *out_unit_camera = static_cast<s_unit_camera const *>(tag_block_get_element_with_size(&definition->unit_camera_overrides, 0, 0x78));
            valid = true;
        }
    }
    return valid;
}

bool equipment_compute_function_value(long equipment_index, long function_name, long object_index, float * out_value, bool * out_deterministic, bool * out_valid)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    float computed_value = 0.0f;
    bool handled = false;

    switch (function_name)
    {
        case k_equipment_function_age:
        {
            long game_time = game_time_get();
            float age_seconds = game_ticks_to_seconds(static_cast<float>(game_time - equipment->runtime.creation_time));
            computed_value = age_seconds / k_equipment_age_function_divisor;
            handled = true;
            break;
        }
        break;
        case k_equipment_function_active:
        {
            computed_value = static_cast<float>(equipment_active_fraction(equipment_index) > 0.0f);
            handled = true;
            break;
        }
        case k_equipment_function_energy:
        {
            computed_value = equipment->runtime.runtime_energy;
            handled = true;
            break;
        }
        case k_equipment_function_energy_burned:
        {
            computed_value = equipment_get_energy_burned(equipment_index);
            handled = true;
            break;
        }
        default:
            break;
    }

    if (handled)
    {
        computed_value = PIN(computed_value, 0.0f, 1.0f);
        *out_value = computed_value;
        *out_deterministic = (computed_value > 0.0f);
    }

    return handled;
}

bool equipment_is_active_authoritative(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    return equipment->runtime.authoritative_activation_time != NONE;
}

bool equipment_is_active(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool active = equipment->runtime.runtime_activation_time != NONE;
    assert_tag_debug_untracked_jul_11_2011(842, game_is_predicted() || active==equipment_is_active_authoritative(equipment_index));
    return active;
}

bool equipment_is_active_noise_maker(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool result = false;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_motion_tracker_noise) &&
        equipment->runtime.runtime_activation_time != NONE &&
        !equipment->object.damage_flags.test(_object_dead_bit))
    {
        s_equipment_type_motion_tracker_noise const * noise_definition = equipment_get_motion_tracker_noise_definition(equipment->definition_index);
        float elapsed_time = game_ticks_to_seconds(static_cast<float>(game_time_get() - equipment->runtime.runtime_activation_time));
        if (elapsed_time > *reinterpret_cast<float const *>(noise_definition))
        {
            result = true;
        }
    }

    return result;
}

bool equipment_is_active_daddy(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool active = false;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_daddy))
    {
        active = !object_is_hidden_non_recursive(equipment->object.first_child_object_index);
    }

    return active;
}

bool equipment_is_active_jetpack(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool active = false;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_jet_pack))
    {
        active = equipment_is_active(equipment_index) ||
            equipment->runtime.runtime_flags.test(_equipment_datum_jet_pack_active_bit);
    }

    return active;
}

bool equipment_is_active_invincibility_mode(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    bool active = false;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode))
    {
        active = equipment_is_active(equipment_index);
    }

    return active;
}

float equipment_get_invincible_fraction(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    float fraction = 0.0f;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode) &&
        !equipment_is_warming_up(equipment_index))
    {
        fraction = equipment_active_fraction(equipment_index);
    }

    return fraction;
}

float equipment_get_jet_pack_landing_anticipation_time(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    float anticipation_time = 0.0f;

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_jet_pack))
    {
        s_equipment_jet_pack_definition_view const * definition =
            reinterpret_cast<s_equipment_jet_pack_definition_view const *>(equipment_get_jet_pack_definition(equipment->definition_index));
        anticipation_time = definition->landing_anticipation_time;
    }

    return anticipation_time;
}

long equipment_calculate_noise_maker_blip_count(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_type_motion_tracker_noise const * motion_tracker_noise = equipment_get_motion_tracker_noise_definition(equipment->definition_index);
    return motion_tracker_noise->count;
}

void equipment_calculate_noise_maker_blip(long equipment_index, unsigned long * seed, long blip_index, real_point2d * out_position)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_type_motion_tracker_noise const * noise_def = equipment_get_motion_tracker_noise_definition(equipment->definition_index);
    float ang_vel = k_degrees_to_radians * k_equipment_noise_maker_angular_speed_degrees;

    vassert_tag_debug_untracked_jul_11_2011(963, VALID_INDEX(blip_index, noise_def->count), "VALID_INDEX(blip_index, motion_tracker_nosie->noise_count)");

    *seed = 1664525 * (*seed) + 1013904223;
    float heading = (0.0f + k_2pi * (k_equipment_noise_maker_random_scale * static_cast<float>(*seed >> 16))) + game_time_get_safe_in_seconds() * ang_vel;
    float radius = 0.0f + (noise_def->radius) * (k_equipment_noise_maker_random_scale * static_cast<float>((*seed = 1664525 * (*seed) + 1013904223) >> 16));
    out_position->y = sine(heading) * radius;
    out_position->x = cosine(heading) * radius;
}

bool equipment_allows_sprinting(long equipment_index)
{
    bool allows = false;
    equipment_datum * equipment = equipment_get(equipment_index);

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_sprint))
    {
        allows = equipment_is_active(equipment_index);
    }

    return allows;
}

bool equipment_suppresses_weapon_usage(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    return definition->flags.test(_equipment_suppresses_weapon_usage_bit) && equipment_action_suppression_active(equipment_index);
}

bool equipment_action_suppression_active(long equipment_index)
{
    bool active = equipment_is_active(equipment_index);
    if (!active)
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        if (equipment->runtime.action_suppression_ticks > 0)
        {
            active = true;
        }
        else if (equipment->runtime.inventory_unit_index != NONE)
        {
            active = action_executing(equipment->runtime.inventory_unit_index, static_cast<e_action>(k_equipment_action_use));
        }
    }
    return active;
}

bool equipment_suppresses_melee(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    return definition->flags.test(_equipment_suppresses_melee_bit) && equipment_action_suppression_active(equipment_index);
}

bool equipment_suppresses_grenade_usage(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    return definition->flags.test(_equipment_suppresses_grenade_usage_bit) && equipment_action_suppression_active(equipment_index);
}

bool equipment_suppresses_device_interaction(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    return definition->flags.test(_equipment_suppresses_device_interaction_bit) && equipment_action_suppression_active(equipment_index);
}

e_ai_sound_volume equipment_adjust_object_noise(long equipment_index, e_ai_sound_volume volume)
{
    e_ai_sound_volume result = volume;
    if (equipment_is_active(equipment_index) && !equipment_is_warming_up(equipment_index))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        s_equipment_full_definition const * tag_def = equipment_definition_get(equipment->definition_index);
        long adjusted_volume;
        long minimum_volume;
        adjusted_volume = volume + tag_def->noise_volume_adjustment;
        minimum_volume = (volume >= _ai_sound_volume_maximum) ? _ai_sound_volume_medium : _ai_sound_volume_silent;
        adjusted_volume = PIN(adjusted_volume, minimum_volume, _ai_sound_volume_maximum);
        result = static_cast<e_ai_sound_volume>(adjusted_volume);
    }
    return result;
}

bool equipment_desires_sound_ducking(long equipment_index)
{
    bool desires = false;
    if (equipment_is_active(equipment_index))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
        desires = definition->flags.test(_equipment_desires_sound_ducking_bit);
    }
    return desires;
}

bool equipment_suppresses_all_actions(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    return equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode) &&
        equipment_action_suppression_active(equipment_index);
}

bool equipment_ignores_predicted_activation(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    return equipment_definition_has_type(equipment->definition_index, _equipment_type_special_move) ||
        equipment_definition_has_type(equipment->definition_index, _equipment_type_hologram) ||
        equipment_definition_has_type(equipment->definition_index, _equipment_type_spawner) ||
        equipment_definition_has_type(equipment->definition_index, _equipment_type_engineer_shields) ||
        equipment_definition_has_type(equipment->definition_index, _equipment_type_special_weapon);
}

void equipment_handle_pickup(long player_index, long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long owner_unit_index = equipment->runtime.inventory_unit_index;
    s_damage_owner damage_owner;
    damage_compute_damage_owner_from_object_index(owner_unit_index, &damage_owner);
    object_set_damage_owner(equipment_index, &damage_owner, true);
    equipment_definition_handle_pickup(player_index, equipment->definition_index);
}

void equipment_definition_handle_pickup(long player_index, long equipment_definition_index)
{
    player_datum * player = player_get(player_index);
    if (player->unit_index != NONE)
    {
        s_equipment_full_definition const * definition = equipment_definition_get(equipment_definition_index);
        if (definition->pickup_sound_tag_index != NONE)
        {
            s_sound_location sound_location;
            unit_get_body_position(player->unit_index, &sound_location.position);
            sound_location_set_forward(&sound_location, global_up3d);
            sound_location.translational_velocity = *global_zero_vector3d;
            object_get_location(player->unit_index, &sound_location.game_location);
            object_unattached_impulse_sound_new(player->unit_index, definition->pickup_sound_tag_index, &sound_location, 1.0f);
        }
    }
}

void equipment_notify_child_took_shield_damage(long equipment_index, float shield_damage)
{
    if (game_is_authoritative())
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        if (equipment_definition_has_type(equipment->definition_index, _equipment_type_daddy))
        {
            s_equipment_daddy_definition_view const * definition =
                reinterpret_cast<s_equipment_daddy_definition_view const *>(equipment_get_daddy_definition(equipment->definition_index));
            equipment->runtime.runtime_energy = PIN(equipment->runtime.runtime_energy + definition->energy_change_per_shield_damage * shield_damage, 0.0f, 1.0f);
            if (equipment->runtime.runtime_energy == 0.0f)
            {
                equipment_deactivate(equipment_index, _equipment_activation_source_local);
            }
            simulation_action_object_update(equipment_index, static_cast<e_simulation_item_update_flag>(_simulation_item_update_first_bit + 2));
        }
    }
}

bool equipment_can_be_thrown(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    return equipment_definition_has_type(equipment->definition_index, _equipment_type_spawner);
}

float equipment_get_energy(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    return equipment->runtime.runtime_energy;
}

float equipment_active_fraction(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * eqip_def = equipment_definition_get(equipment->definition_index);
    float active_fraction = 0.0f;

    if (equipment->runtime.runtime_activation_time != NONE)
    {
        if (eqip_def->active_duration > k_equipment_minimum_active_duration)
        {
            long duration_ticks = game_seconds_to_ticks_round(eqip_def->active_duration);
            active_fraction = 1.0f - static_cast<float>((game_time_get() - equipment->runtime.runtime_activation_time) / MAX(1, duration_ticks));
        }
        else if (eqip_def->active_duration < 0.0f)
        {
            active_fraction = 1.0f;
        }
    }

    active_fraction = PIN(active_fraction, 0.0f, 1.0f);
    return active_fraction;
}

long equipment_remaining_charges(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    return (definition->max_charges == NONE)
        ? NONE
        : (static_cast<long>(definition->max_charges) - static_cast<long>(equipment->runtime.charges_used));
}

void equipment_calculate_spawn_location(long unit_index, float spawn_offset, float spawn_height, float spawn_radius, short spawn_type, real_point3d * out_position, vector3d * out_direction)
{
    real_point3d anchor_pos;
    vector3d forward;
    real_point3d spawn_pos;
    real_point3d fixed_point;
    real_point3d unit_com;
    e_equipment_spawn_type spawn_mode = static_cast<e_equipment_spawn_type>(spawn_type);

    if (spawn_mode == _equipment_spawn_type_camera_position || spawn_mode == _equipment_spawn_type_foot_position)
    {
        unit_get_camera_position(unit_index, &anchor_pos);
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(1258, spawn_mode == _equipment_spawn_type_foot_position_z_plane, "spawn_type==s_equipment_type_spawner::_spawn_type_foot_position_z_plane");
        object_get_origin(unit_index, &anchor_pos);
    }

    unit_get_aiming_vector(unit_index, &forward);
    if (spawn_mode == _equipment_spawn_type_foot_position || spawn_mode == _equipment_spawn_type_foot_position_z_plane)
    {
        forward.k = 0.0f;
    }
    normalize3d_with_default(&forward, global_forward3d);

    point_from_line3d(&anchor_pos, &forward, spawn_offset, &spawn_pos);
    spawn_pos.z += spawn_height;

    long max_passes = 10;
    object_get_center_of_mass(unit_index, &unit_com);
    if (spawn_radius <= 0.0f)
    {
    }
    else
    {
        if (calculate_sphere_fixed_position(
                spawn_radius,
                k_equipment_spawn_max_distance_scale * spawn_radius,
                _havok_group_item,
                10,
                NONE,
                &spawn_pos,
                &unit_com,
                unit_index,
                &fixed_point,
                true))
        {
            spawn_pos = fixed_point;
        }
        else
        {
            spawn_pos = unit_com;
        }
    }

    if (out_position != NULL)
    {
        *out_position = spawn_pos;
    }
    if (out_direction != NULL)
    {
        *out_direction = forward;
    }
}

bool equipment_test_activation_restrictions(long equipment_index, bool currently_active)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * equipment_definition = equipment_definition_get(equipment->definition_index);
    long unit_index = equipment->runtime.inventory_unit_index;
    bool result = true;

    if (unit_index != NONE)
    {
        if (equipment_definition->flags.test(_equipment_cannot_activate_bit) ||
            (!currently_active && equipment_definition->flags.test(_equipment_cannot_activate_in_air_bit)))
        {
            result = result && !unit_is_flying_through_air(unit_index);
        }
        if (!currently_active && equipment_definition->flags.test(_equipment_cannot_activate_on_biped_bit))
        {
            if (((1 << object_get_type(unit_index)) & _object_type_mask_biped) != 0)
            {
                result = result && !biped_is_standing_on_biped(unit_index);
            }
        }
        if (equipment_definition->flags.test(_equipment_cannot_activate_in_vehicle_bit))
        {
            unit_datum * owner_unit = unit_get(unit_index);
            result = result && (owner_unit->object.parent_object_index == NONE);
        }
    }

    return result;
}

bool equipment_validate_equipment_index(e_output_user_index output_user_index, long equipment_index)
{
    bool valid = false;
    long player_index = player_mapping_get_player_by_output_user(output_user_index);
    if (player_index != NONE && equipment_index != NONE)
    {
        player_datum * player = player_get(player_index);
        if (player->unit_index != NONE)
        {
            valid = (unit_get_current_equipment(player->unit_index) == equipment_index);
        }
    }
    return valid;
}

bool equipment_begin_activation_animation(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * equipment_def = equipment_definition_get(equipment->definition_index);
    long owner_unit_index = equipment->runtime.inventory_unit_index;
    bool did_update = false;

    if (equipment_def->activation_animation != 0)
    {
        if (owner_unit_index != NONE)
        {
            unit_datum * owner_unit = unit_get(owner_unit_index);
            if (owner_unit->object.parent_object_index == NONE)
            {
                if (game_is_distributed() &&
                    !simulation_query_local_control(equipment_index, _simulation_query_control_weapon) &&
                    action_executing(owner_unit_index, static_cast<e_action>(k_equipment_action_use)))
                {
                    action_interrupt(owner_unit_index, static_cast<e_action>(k_equipment_action_use));
                }
                did_update = action_submit(owner_unit_index, static_cast<e_action>(k_equipment_action_use));
                if (!did_update)
                {
                    generate_event(
                        _event_error,
                        "equipment:animation: failed to start the equipment activation animation %s",
                        string_id_get_string_const(equipment_def->activation_animation));
                }
            else if (equipment->runtime.runtime_flags.test(_equipment_datum_activation_animation_queued_bit))
            {
                generate_event(
                    _event_warning,
                    "equipment:animation: equipment just executed a queued activation animation '%s'",
                    string_id_get_string_const(equipment_def->activation_animation));
                equipment->runtime.runtime_flags.set(_equipment_datum_activation_animation_queued_bit, false);
            }
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "equipment:animation: equipment has a custom animation '%s' but no owner unit (networking issue?).",
                string_id_get_string_const(equipment_def->activation_animation));
            did_update = false;
        }
    }
    else
    {
        did_update = true;
    }

    return did_update;
}

bool equipment_activate(long equipment_index, e_equipment_activation_source source)
{
    bool activated = false;
    if (source == _equipment_activation_source_local)
    {
        activated = equipment_activate_local_player(equipment_index);
    }
    else if (source == _equipment_activation_source_client_request)
    {
        activated = equipment_activate_client_request(equipment_index);
    }
    else if (source == _equipment_activation_source_host_update)
    {
        activated = equipment_activate_host_update(equipment_index);
    }

    if (activated)
    {
        object_activate(equipment_index);
        object_wake(equipment_index);
        equipment_datum * equipment = equipment_get(equipment_index);
        data_mine_insert_equipment_event("equipment use", equipment->runtime.inventory_unit_index, equipment->definition_index, 1);
    }

    return activated;
}

bool equipment_activate_local_player(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long owner_player_index = equipment_try_and_get_owner_player_index(equipment_index);
    bool active_result = false;
    bool play_effects = true;

    if (owner_player_index != NONE && !player_can_use_equipment(owner_player_index))
    {
        equipment_handle_activation_attempted_while_disabled_by_player_traits(owner_player_index, equipment_index);
    }
    else if (equipment_can_be_activated(equipment_index) && equipment_begin_activation_animation(equipment_index))
    {
        s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
        equipment->runtime.runtime_energy = PIN(equipment->runtime.runtime_energy + definition->energy_change_on_activation, 0.0f, 1.0f);
        if (equipment_owner_has_infinite_energy(equipment_index))
        {
            equipment->runtime.runtime_energy = 1.0f;
        }

        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(equipment->definition_index, type))
            {
                if (game_is_authoritative())
                {
                    g_equipment_types[type]->activate_local_authoritative(equipment_index);
                }
                else
                {
                    g_equipment_types[type]->activate_local_predicted(equipment_index);
                }
            }
        }

        equipment->runtime.runtime_flags.set(_equipment_datum_queued_sprint_bit, false);
        if (game_is_authoritative())
        {
            equipment_activate_on_authority(equipment_index);
        }
        else
        {
            equipment->runtime.runtime_activation_time = game_time_get();
            equipment_reset_prediction_timer(equipment_index);
        }

        if (play_effects)
        {
            equipment_play_activation_effects(equipment_index);
        }

        if (definition->flags.test(_equipment_desires_3rd_person_camera_bit) &&
            equipment->runtime.inventory_unit_index != NONE)
        {
            unit_unzoom(equipment->runtime.inventory_unit_index, false);
        }

        active_result = true;
    }
    else if (equipment->runtime.inventory_unit_index != NONE &&
             equipment_definition_has_type(equipment->definition_index, _equipment_type_sprint) &&
             unit_is_flying_through_air(equipment->runtime.inventory_unit_index))
    {
        equipment->runtime.runtime_flags.set(_equipment_datum_queued_sprint_bit, true);
        object_wake(equipment_index);
    }

    return active_result;
}

void equipment_reset_prediction_timer(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    equipment->runtime.prediction_timer = game_seconds_to_ticks_round(get_network_configuration().simulation.sub_12F0.m_f32_12F0);
}

bool equipment_can_be_activated(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);
    bool can_activate = false;

    if (equipment_active_fraction(equipment_index) == 0.0f)
    {
        bool has_charges = static_cast<bool>(equipment_remaining_charges(equipment_index) != 0);
        bool has_energy = (equipment->runtime.runtime_energy >= definition->minimum_activation_energy ||
            definition->energy_change_on_activation > 0.0f) ? true : false;
        if (has_charges && has_energy && equipment_test_activation_restrictions(equipment_index, false))
        {
            can_activate = true;
            for (e_equipment_type type = _equipment_type_multiplayer_powerup; can_activate && type < k_equipment_type_count; ++type)
            {
                if (equipment_definition_has_type(equipment->definition_index, type))
                {
                    can_activate = g_equipment_types[type]->can_activate(equipment_index);
                }
            }
        }
    }

    return can_activate;
}

void equipment_activate_on_authority(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * equipment_def = equipment_definition_get(equipment->definition_index);
    long game_time = game_time_get();

    equipment->runtime.authoritative_activation_time = game_time;
    equipment->runtime.runtime_activation_time = game_time;
    if (equipment_def->max_charges != 0)
    {
        equipment->runtime.charges_used++;
    }
    simulation_action_object_update(equipment_index, static_cast<e_simulation_item_update_flag>(_simulation_item_update_first_bit + 2));
}

void equipment_play_activation_effects(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * equipment_definition;
    long unit_index;

    equipment_definition = equipment_definition_get(equipment->definition_index);
    unit_index = equipment->runtime.inventory_unit_index;

    if (unit_index != NONE)
    {
        c_dialogue_event dialogue_event(k_equipment_dialogue_event_type, unit_index, equipment_index, NONE, NONE, NULL);
        ai_dialogue_event(&dialogue_event);

        if (equipment_definition->activate_effect_tag_index != NONE)
        {
            equipment->runtime.activation_effect_index = equipment_effect_new_on_object(equipment_index, equipment_definition->activate_effect_tag_index, 0.0f);
        }

        if (equipment_definition->flags.test(_equipment_readies_weapon_on_deactivate_bit))
        {
            long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[0]);
            if (weapon_index != NONE)
            {
                object_wake(weapon_index);
            }
        }
    }
}

long equipment_try_and_get_owner_player_index(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long player_index = NONE;
    if (equipment->runtime.inventory_unit_index != NONE)
    {
        unit_datum * owner_unit = unit_get(equipment->runtime.inventory_unit_index);
        player_index = owner_unit->unit.player_index;
    }
    return player_index;
}

bool player_can_use_equipment(long player_index)
{
    player_datum * player = player_get(player_index);
    return player->player_traits.get_const()->get_weapons_traits()->is_equipment_available();
}

bool equipment_activate_client_request(long equipment_index)
{
    assert_tag_debug_untracked_jul_11_2011(1642, game_is_authoritative());
    bool result = false;
    bool play_activation_effects = true;

    if (equipment_can_be_activated(equipment_index) && equipment_begin_activation_animation(equipment_index))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(equipment->definition_index, type))
            {
                g_equipment_types[type]->handle_activation_request(equipment_index);
            }
        }
        equipment_activate_on_authority(equipment_index);
        if (play_activation_effects)
        {
            equipment_play_activation_effects(equipment_index);
        }
        result = true;
    }

    return result;
}

bool equipment_activate_host_update(long equipment_index)
{
    assert_tag_debug_untracked_jul_11_2011(1677, game_is_predicted());
    bool result = false;
    equipment_datum * active_equipment = equipment_get(equipment_index);
    bool client_controlled = !game_is_predicted() || simulation_query_local_control(equipment_index, _simulation_query_control_weapon);

    if (client_controlled && !equipment_is_active(equipment_index) && active_equipment->runtime.prediction_timer != NONE)
    {
    }
    else
    {
        if (!equipment_is_active(equipment_index))
        {
            equipment_play_activation_effects(equipment_index);
            if (!equipment_begin_activation_animation(equipment_index))
            {
                active_equipment->runtime.runtime_flags.set(_equipment_datum_activation_animation_queued_bit, true);
            }
        }

        if (active_equipment->runtime.prediction_timer == NONE)
        {
            active_equipment->runtime.runtime_activation_time = active_equipment->runtime.authoritative_activation_time;
        }

        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(active_equipment->definition_index, type))
            {
                if (client_controlled)
                {
                    g_equipment_types[type]->apply_activation_message_local(equipment_index);
                }
                else
                {
                    g_equipment_types[type]->apply_activation_message_remote(equipment_index);
                }
            }
        }

        result = true;
    }

    return result;
}

void equipment_handle_activation_attempted_while_disabled_by_player_traits(long player_index, long equipment_index)
{
    if (player_is_local(player_index))
    {
        equipment_datum * equipment_ptr = equipment_get(equipment_index);
        s_equipment_full_definition const * properties = equipment_definition_get(equipment_ptr->definition_index);
        long disabled_sound = properties->disabled_sound_tag_index;
        player_datum * player = player_get(player_index);
        if (player->unit_index != NONE && disabled_sound != NONE)
        {
            s_sound_location sound_location;
            unit_get_body_position(player->unit_index, &sound_location.position);
            sound_location_set_forward(&sound_location, global_up3d);
            sound_location.translational_velocity = *global_zero_vector3d;
            object_get_location(player->unit_index, &sound_location.game_location);
            object_unattached_impulse_sound_new(player->unit_index, disabled_sound, &sound_location, 1.0f);
        }
    }
}

bool equipment_deactivate(long equipment_index, e_equipment_activation_source source)
{
    bool deactivated = false;
    if (source == _equipment_activation_source_local)
    {
        deactivated = equipment_deactivate_local_player(equipment_index);
    }
    else if (source == _equipment_activation_source_client_request)
    {
        deactivated = equipment_deactivate_client_request(equipment_index);
    }
    else if (source == _equipment_activation_source_host_update)
    {
        deactivated = equipment_deactivate_host_update(equipment_index);
    }

    object_wake(equipment_index);
    if (deactivated)
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        data_mine_insert_equipment_event("equipment deactivate", equipment->runtime.inventory_unit_index, equipment->definition_index, 1);
    }

    return true;
}

bool equipment_deactivate_local_player(long equipment_index)
{
    bool deactivated = true;
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * definition = equipment_definition_get(equipment->definition_index);

    if (equipment_definition_has_type(equipment->definition_index, _equipment_type_special_move) &&
        equipment->runtime.inventory_unit_index != NONE &&
        action_executing(equipment->runtime.inventory_unit_index, static_cast<e_action>(k_equipment_action_special_move)))
    {
        deactivated = false;
    }
    else
    {
        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(equipment->definition_index, type))
            {
                if (game_is_authoritative())
                {
                    g_equipment_types[type]->deactivate_local_authoritative(equipment_index);
                }
                else
                {
                    g_equipment_types[type]->deactivate_local_predicted(equipment_index);
                }
            }
        }

        equipment->runtime.action_suppression_ticks = game_seconds_to_ticks_round(definition->action_suppression_duration);
        equipment->runtime.runtime_flags.set(_equipment_datum_queued_sprint_bit, false);
        equipment_deactivate_effects(equipment_index);

        if (game_is_authoritative())
        {
            equipment_deactivate_on_authority(equipment_index);
        }
        else
        {
            equipment->runtime.runtime_activation_time = NONE;
            equipment_reset_prediction_timer(equipment_index);
        }
    }

    return deactivated;
}

void equipment_deactivate_effects(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    s_equipment_full_definition const * item_definition = equipment_definition_get(equipment->definition_index);
    long owner_unit_index = equipment->runtime.inventory_unit_index;
    bool warming_up = equipment_is_warming_up(equipment_index);

    float active_time = game_ticks_to_seconds(static_cast<float>(game_time_get() - equipment->runtime.runtime_activation_time)) - item_definition->warmup_time;
    float effect_scale = active_time * ((item_definition->energy_change_per_second >= 0.0f) ? item_definition->energy_change_per_second : -item_definition->energy_change_per_second);
    effect_scale = PIN(effect_scale, 0.0f, 1.0f);

    if (equipment->runtime.activation_effect_index != NONE)
    {
        effect_delete(equipment->runtime.activation_effect_index);
        equipment->runtime.activation_effect_index = NONE;
    }

    if (equipment->runtime.active_effect_index != NONE)
    {
        effect_delete(equipment->runtime.active_effect_index);
        equipment->runtime.active_effect_index = NONE;
    }

    if (item_definition->deactivate_effect_tag_index != NONE && owner_unit_index != NONE && !warming_up)
    {
        equipment_effect_new_on_object(equipment_index, item_definition->deactivate_effect_tag_index, effect_scale);
    }

    if (!warming_up)
    {
        equipment->runtime.recharge_delay_ticks = game_seconds_to_ticks_round(item_definition->recharge_delay);
        equipment->runtime.runtime_energy = PIN(equipment->runtime.runtime_energy + item_definition->energy_change_on_deactivation, 0.0f, 1.0f);
    }

    if (equipment_owner_has_infinite_energy(equipment_index))
    {
        equipment->runtime.runtime_energy = 1.0f;
    }

    if (owner_unit_index != NONE &&
        item_definition->flags.test(_equipment_readies_weapon_on_deactivate_bit) &&
        item_definition->activation_flags == 0 &&
        !action_executing(owner_unit_index, static_cast<e_action>(62)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(58)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(63)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(64)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(65)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(66)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(67)) &&
        !action_executing(owner_unit_index, static_cast<e_action>(68)))
    {
        long weapon_index = unit_inventory_get_weapon(owner_unit_index, unit_get_const(owner_unit_index)->unit.current_weapon_set.weapon_indices[0]);
        if (weapon_index != NONE && !weapon_is_melee_only(weapon_index))
        {
            weapon_ready(weapon_index, true, false);
        }
    }

    simulation_action_object_update(equipment_index, _simulation_item_update_equipment_energy_bit);
}

void equipment_deactivate_on_authority(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    equipment->runtime.authoritative_activation_time = NONE;
    equipment->runtime.runtime_activation_time = NONE;
    simulation_action_object_update(equipment_index, static_cast<e_simulation_item_update_flag>(_simulation_item_update_first_bit + 2));
}

bool equipment_deactivate_client_request(long equipment_index)
{
    bool deactivated = true;
    assert_tag_debug_untracked_jul_11_2011(1947, game_is_authoritative());

    equipment_datum * equipment = equipment_get(equipment_index);
    if ((game_time_get() - equipment->runtime.authoritative_activation_time) < game_seconds_to_ticks_round(k_equipment_deactivate_minimum_age_seconds))
    {
        deactivated = false;
    }
    else
    {
        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(equipment->definition_index, type))
            {
                g_equipment_types[type]->handle_deactivation_request(equipment_index);
            }
        }

        equipment_deactivate_effects(equipment_index);
        equipment_deactivate_on_authority(equipment_index);
    }
    return deactivated;
}

bool equipment_deactivate_host_update(long equipment_index)
{
    bool result = true;
    equipment_datum * active_equipment = equipment_get(equipment_index);
    bool client_controlled = !game_is_predicted() || simulation_query_local_control(equipment_index, _simulation_query_control_weapon);

    if (client_controlled && equipment_is_active(equipment_index) && active_equipment->runtime.prediction_timer != NONE)
    {
        result = false;
    }
    else
    {
        for (e_equipment_type type = _equipment_type_multiplayer_powerup; type < k_equipment_type_count; ++type)
        {
            if (equipment_definition_has_type(active_equipment->definition_index, type))
            {
                if (client_controlled)
                {
                    g_equipment_types[type]->apply_deactivation_message_local(equipment_index);
                }
                else
                {
                    g_equipment_types[type]->apply_deactivation_message_remote(equipment_index);
                }
            }
        }

        if (equipment_is_active(equipment_index))
        {
            equipment_deactivate_effects(equipment_index);
        }
        active_equipment->runtime.runtime_activation_time = NONE;
    }

    return result;
}

void equipment_apply_player_traits(long player_index, c_player_traits * traits)
{
    player_datum * player = player_get(player_index);
    if (player->unit_index != NONE)
    {
        unit_datum * unit = unit_get(player->unit_index);
        if (unit->unit.equipment_object_index != NONE)
        {
            equipment_datum * equipment = equipment_get(unit->unit.equipment_object_index);
            if (equipment_definition_has_type(equipment->definition_index, _equipment_type_player_trait_field))
            {
                s_equipment_type_player_trait_field const * definition = equipment_get_player_trait_field_definition(equipment->definition_index);
                s_game_engine_player_traits const * equipment_traits = definition->get_player_traits(!equipment_is_warming_up(unit->unit.equipment_object_index) && equipment_is_active(unit->unit.equipment_object_index));
                if (equipment_traits != NULL)
                {
                    traits->set(equipment_traits, false);
                }
            }
        }
    }
}

bool equipment_begin_animation_state(long equipment_index, long animation_name, c_animation_state_change_flags state_change_flags, c_animation_playback_flags playback_flags)
{
    bool succeeded = false;
    if (object_has_animation_manager(equipment_index))
    {
        equipment_datum * equipment = equipment_get(equipment_index);
        c_animation_manager * animation_manager = static_cast<c_animation_manager *>(object_header_block_get(equipment_index, &equipment->object.animation));
        succeeded = animation_manager->set_goal(
            k_equipment_animation_mode_default,
            k_equipment_animation_mode_default,
            k_equipment_animation_mode_default,
            animation_name,
            static_cast<e_physics_animation_state>(NONE),
            state_change_flags,
            playback_flags);
        if (succeeded)
        {
            s_animation_auxillary_settings auxillary_settings;
            auxillary_settings.clear();
            auxillary_settings.flags.set(_setup_animation_channel_flag_2, true);
            animation_manager->locate_auxilary_animations(&auxillary_settings, equipment_index);
        }
    }
    return succeeded;
}

long equipment_get_age(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long age = NONE;
    if (equipment->runtime.runtime_activation_time != NONE)
    {
        age = game_time_get() - equipment->runtime.runtime_activation_time;
    }
    return age;
}

long equipment_get_age_authoritative(long equipment_index)
{
    equipment_datum * equipment = equipment_get(equipment_index);
    long age = NONE;
    if (equipment->runtime.runtime_activation_time != NONE)
    {
        age = game_time_get() - equipment->runtime.authoritative_activation_time;
    }
    return age;
}

bool equipment_is_warming_up(long equipment_index)
{
    long age = equipment_get_age(equipment_index);
    long warmup_ticks = equipment_get_warmup_ticks(equipment_index);
    return (age >= 0 && age < warmup_ticks);
}

long equipment_animation_get_desired_idle(long equipment_index)
{
    float active_fraction = equipment_active_fraction(equipment_index);
    return (active_fraction == 0.0f) ? k_equipment_animation_idle_inactive : k_equipment_animation_idle_active;
}

bool equipment_owner_has_infinite_energy(long equipment_index)
{
    bool infinite;
    equipment_datum * equipment = equipment_get(equipment_index);
    infinite = cheat.infinite_equipment;

    if (equipment->runtime.inventory_unit_index != NONE)
    {
        unit_datum * owner_unit = unit_get(equipment->runtime.inventory_unit_index);
        if (owner_unit->unit.player_index != NONE)
        {
            player_datum * player = player_get(owner_unit->unit.player_index);
            if (player->player_traits.get_const()->get_weapons_traits()->get_infinite_equipment())
            {
                infinite = true;
            }
        }
        else if (owner_unit->unit.actor_index != NONE)
        {
            if (equipment_definition_has_type(equipment->definition_index, _equipment_type_jet_pack) ||
                equipment_definition_has_type(equipment->definition_index, _equipment_type_invincibility_mode))
            {
                infinite = true;
            }
        }
    }

    return infinite;
}
