#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\equipment_types.cpp"

/* ---------- headers */

#include "omaha\items\equipment_types.h"
#include "core\corelib\cseries\cseries_events.h"
#include "baselib\system_time_xenon.h"
#include "omaha\cseries\location.h"
#include "omaha\items\equipment.h"
#include "omaha\items\equipment_definitions.h"
#include "omaha\items\weapons.h"
#include "omaha\units\units.h"
#include "omaha\units\bipeds.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\math\integer_math.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"

#include <math.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\ai\ai.h"
#include "omaha\interface\chud\chud_motion_sensor.h"
#include "omaha\models\render_models.h"
#include "omaha\models\damage_info.h"
#include "omaha\render\render_debug.h"
#include "omaha\hs\hs_globals_external.h"

#include "omaha\items\weapon_definitions.h"
#include "omaha\simulation\game_interface\simulation_game_items.h"
#include "omaha\simulation\game_interface\simulation_game_weapons.h"
#include "omaha\objects\damage.h"
#include "omaha\physics\havok_component.h"
#include "omaha\game\players.h"
#include "omaha\physics\havok.h"
#include "omaha\items\projectile_definitions.h"
#include "omaha\items\projectiles.h"
#include "omaha\motor\motor_programs.h"
#include "omaha\game\loadout_definition.h"
#include "omaha\camera\director.h"
#include "omaha\models\models.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\physics\collisions.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_controller_globals.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

static float const k_proximity_mine_warning_time = 5.0f;

const float k_cosine45 = k_one_over_root2;

static float g_armor_lock_projectile_speed = 5.0f;
static float g_armor_lock_projectile_vertical_scale = 0.05f;

/* ---------- globals */

c_equipment_type * g_equipment_types[] =
{
    g_equipment_type_multiplayer_powerup,
    g_equipment_type_spawner,
    g_equipment_type_proximity_mine,
    g_equipment_type_motion_tracker_noise,
    g_equipment_type_showme,
    g_equipment_type_invincibility_mode,
    g_equipment_type_treeoflife,
    g_equipment_type_shapeshifter,
    g_equipment_type_player_trait_field,
    g_equipment_type_ai_trait_field,
    g_equipment_type_repulsor_field,
    g_equipment_type_daddy,
    g_equipment_type_laser_designation,
    g_equipment_type_super_jump,
    g_equipment_type_ammo_pack,
    g_equipment_type_power_fist,
    g_equipment_type_health_pack,
    g_equipment_type_jet_pack,
    g_equipment_type_hologram,
    g_equipment_type_special_weapon,
    g_equipment_type_special_move,
    g_equipment_type_engineer_shields,
    g_equipment_type_sprint,
};

static c_equipment_type_multiplayer_powerup g_equipment_type_multiplayer_powerup_instance;
static c_equipment_type_spawner g_equipment_type_spawner_instance;
static c_equipment_type_engineer_shields g_equipment_type_engineer_shields_instance;
static c_equipment_type_proximity_mine g_equipment_type_proximity_mine_instance;
static c_equipment_type_motion_tracker_noise g_equipment_type_motion_tracker_noise_instance;
static c_equipment_type g_equipment_type_showme_instance;
static c_equipment_type_invincibility_mode g_equipment_type_invincibility_mode_instance;
static c_equipment_type_treeoflife g_equipment_type_treeoflife_instance;
static c_equipment_type_shapeshifter g_equipment_type_shapeshifter_instance;
static c_equipment_type g_equipment_type_player_trait_field_instance;
static c_equipment_type g_equipment_type_ai_trait_field_instance;
static c_equipment_type_repulsor_field g_equipment_type_repulsor_field_instance;
static c_equipment_type_daddy g_equipment_type_daddy_instance;
static c_equipment_type g_equipment_type_laser_designation_instance;
static c_equipment_type_super_jump g_equipment_type_super_jump_instance;
static c_equipment_type_ammo_pack g_equipment_type_ammo_pack_instance;
static c_equipment_type g_equipment_type_power_fist_instance;
static c_equipment_type_health_pack g_equipment_type_health_pack_instance;
static c_equipment_type_jet_pack g_equipment_type_jet_pack_instance;
static c_equipment_type_hologram g_equipment_type_hologram_instance;
static c_equipment_type_special_weapon g_equipment_type_special_weapon_instance;
static c_equipment_type_special_move g_equipment_type_special_move_instance;
static c_equipment_type_sprint g_equipment_type_sprint_instance;

c_equipment_type * g_equipment_type_multiplayer_powerup = &g_equipment_type_multiplayer_powerup_instance;
c_equipment_type * g_equipment_type_spawner = &g_equipment_type_spawner_instance;
c_equipment_type * g_equipment_type_engineer_shields = &g_equipment_type_engineer_shields_instance;
c_equipment_type * g_equipment_type_proximity_mine = &g_equipment_type_proximity_mine_instance;
c_equipment_type * g_equipment_type_motion_tracker_noise = &g_equipment_type_motion_tracker_noise_instance;
c_equipment_type * g_equipment_type_showme = &g_equipment_type_showme_instance;
c_equipment_type * g_equipment_type_invincibility_mode = &g_equipment_type_invincibility_mode_instance;
c_equipment_type * g_equipment_type_treeoflife = &g_equipment_type_treeoflife_instance;
c_equipment_type * g_equipment_type_shapeshifter = &g_equipment_type_shapeshifter_instance;
c_equipment_type * g_equipment_type_player_trait_field = &g_equipment_type_player_trait_field_instance;
c_equipment_type * g_equipment_type_ai_trait_field = &g_equipment_type_ai_trait_field_instance;
c_equipment_type * g_equipment_type_repulsor_field = &g_equipment_type_repulsor_field_instance;
c_equipment_type * g_equipment_type_daddy = &g_equipment_type_daddy_instance;
c_equipment_type * g_equipment_type_laser_designation = &g_equipment_type_laser_designation_instance;
c_equipment_type * g_equipment_type_super_jump = &g_equipment_type_super_jump_instance;
c_equipment_type * g_equipment_type_ammo_pack = &g_equipment_type_ammo_pack_instance;
c_equipment_type * g_equipment_type_power_fist = &g_equipment_type_power_fist_instance;
c_equipment_type * g_equipment_type_health_pack = &g_equipment_type_health_pack_instance;
c_equipment_type * g_equipment_type_jet_pack = &g_equipment_type_jet_pack_instance;
c_equipment_type * g_equipment_type_hologram = &g_equipment_type_hologram_instance;
c_equipment_type * g_equipment_type_special_weapon = &g_equipment_type_special_weapon_instance;
c_equipment_type * g_equipment_type_special_move = &g_equipment_type_special_move_instance;
c_equipment_type * g_equipment_type_sprint = &g_equipment_type_sprint_instance;

/* ---------- public code */

long int_max(int a, long b)
{
    return int_max<long>(a, b);
}

long equipment_effect_new_on_object(long equipment_index, long effect_definition_index, float velocity)
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment_definition const * block_definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
    long unit_index = equipment->activation.item.inventory_unit_index;
    s_damage_reporting_info damage_reporting_info;
    s_damage_owner damage_owner;

    damage_reporting_info_build(&damage_reporting_info, block_definition->damage_reporting_type, _damage_reporting_modifier_none);
    damage_compute_damage_owner_from_object_index(unit_index, &damage_owner);
    return effect_new_from_object(effect_definition_index, &damage_owner, damage_reporting_info, unit_index, velocity, 0.0f, NULL, NULL, _effect_deterministic);
}

float equipment_get_energy_burned(long equipment_index)
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment_definition const * definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
    float energy_burned = 0.0f;
    if (equipment->activation.activation_time != NONE)
    {
        long ticks = int_max(0, game_time_get() - equipment->activation.activation_time - equipment_get_warmup_ticks(equipment_index));
        energy_burned = game_ticks_to_seconds((float)ticks) * fabs(definition->energy_change_per_second);
    }
    return energy_burned;
}

long equipment_get_warmup_ticks(long equipment_index)
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment_definition const * definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
    long ticks = game_seconds_to_ticks_round(definition->warmup_time);
    ticks -= equipment->activation.warmup_ticks_elapsed;
    ticks = ticks > 0 ? ticks : 0;
    return ticks;
}

void c_equipment_type_spawner::handle_client_key_frame_request(long equipment_index) const
{
    spawn_equipment(equipment_index);
    equipment_deactivate(equipment_index, _equipment_activation_source_client_request);
}

void c_equipment_type_engineer_shields::activate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_engineer_shields const * block_definition = equipment_get_engineer_shields_definition(equipment->definition_index);
    s_location location;
    real_point3d origin;
    engineer_shields_activate(block_definition->damage_section_name, object_get_location(equipment_index, &location),
        object_get_origin(equipment_index, &origin), block_definition->radius, equipment->activation.item.inventory_unit_index,
        block_definition->flags.test(s_equipment_type_engineer_shields::_include_owner_bit));
}

void engineer_shields_activate(long damage_section_name, s_location * location, real_point3d * position, float radius, long owner_index, bool include_owner)
{
    long object_indices[512];
    long object_count = objects_in_sphere_attached(owner_index, 0, 0, location, position, radius, object_indices, 512);
    for (long i = 0; i < object_count; ++i)
    {
        long object_index = object_indices[i];
        if (object_index != owner_index)
            object_enable_damage_section_by_name(object_index, damage_section_name, 0.0f);
    }
    if (owner_index != NONE && include_owner)
        object_enable_damage_section_by_name(owner_index, damage_section_name, 0.0f);
}

void c_equipment_type_treeoflife::equipment_new(long equipment_index) const
{
    if (game_is_authoritative())
        equipment_activate(equipment_index, _equipment_activation_source_local);
}

void c_equipment_type_shapeshifter::activate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_shapeshifter const * definition = equipment_get_shapeshifter_definition(equipment->definition_index);
    object_set_region_permutation_direct(equipment_index, definition->region_name, definition->active_permutation, true);
}

void c_equipment_type_shapeshifter::deactivate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_shapeshifter const * definition = equipment_get_shapeshifter_definition(equipment->definition_index);
    object_set_region_permutation_direct(equipment_index, definition->region_name, definition->inactive_permutation, true);
}

bool c_equipment_type_daddy::update(long equipment_index) const
{
    update_child_visibility(equipment_index);
    return false;
}

e_weapon_set & operator++(e_weapon_set & weapon_set)
{
    weapon_set = static_cast<e_weapon_set>(weapon_set + 1);
    return weapon_set;
}

void c_equipment_type_ammo_pack::activate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    if (equipment->activation.item.inventory_unit_index != NONE)
    {
        unit_datum const * unit = unit_get(equipment->activation.item.inventory_unit_index);
        for (e_weapon_set weapon_set = _weapon_set_primary; weapon_set < k_weapon_set_count; ++weapon_set)
        {
            long weapon_slot = unit->unit.current_weapon_set.weapon_indices[weapon_set];
            if (weapon_slot != NONE)
            {
                long weapon_index = unit->unit.weapon_object_indices[weapon_slot];
                if (weapon_index != NONE)
                    give_ammo_to_weapon(equipment_index, weapon_index);
            }
        }
    }
}

void c_equipment_type_jet_pack::deactivate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment->activation.previous_jet_pack_thrust = equipment->activation.jet_pack_thrust;
    equipment->activation.flags.set(_equipment_datum_jet_pack_active_bit, false);
}

void c_equipment_type_fire_and_forget::request_activation_change(long equipment_index, bool active) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
        simulation_equipment_activation(unit_index, _equipment_request_type_deactivate, active);
    else
    {
        static unsigned long last_warning_time;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_warning, "equipment: fire and forget changing activation without an owner unit index. (active '%s')", active ? "yes" : "no");
            last_warning_time = system_milliseconds();
        }
    }
}

long weapon_try_and_get_definition_index(long weapon_index)
{
    long definition_index = NONE;
    if (weapon_index != NONE)
    {
        weapon_datum const * weapon = static_cast<weapon_datum *>(object_get_and_verify_type(weapon_index, _object_type_mask_weapon));
        definition_index = weapon->definition_index;
    }
    return definition_index;
}

void delete_old_hologram(long equipment_index)
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    if (equipment->activation.hologram_index != NONE)
    {
        object_datum const * hologram = static_cast<object_datum *>(object_try_and_get(equipment->activation.hologram_index));
        if (hologram)
        {
            object_delete(equipment->activation.hologram_index);
            equipment->activation.hologram_index = NONE;
        }
    }
}

void c_equipment_type_hologram::deactivate(long equipment_index) const
{
}

bool c_equipment_type_special_weapon::update(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    if (!game_is_distributed() || simulation_query_local_control(equipment_index, 1))
    {
        if (equipment->activation.special_weapon_index != NONE && !object_try_and_get(equipment->activation.special_weapon_index))
        {
            equipment->activation.special_weapon_index = NONE;
            equipment_deactivate(equipment_index, _equipment_activation_source_local);
        }
    }
    return false;
}

void c_equipment_type_special_weapon::deactivate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    if (object_try_and_get(equipment->activation.special_weapon_index))
    {
        object_delete(equipment->activation.special_weapon_index);
        equipment->activation.special_weapon_index = NONE;
    }
}

void c_equipment_type::equipment_new(long equipment_index) const
{
}

void c_equipment_type::create_children(long equipment_index) const
{
}

bool c_equipment_type::can_activate(long equipment_index) const
{
    return true;
}

bool c_equipment_type::compute_function_value(long equipment_index, long function_name, long object_index, float * value, bool * deterministic, bool * valid) const
{
    return false;
}

void c_equipment_type::activate_local_predicted(long equipment_index) const
{
}

void c_equipment_type::deactivate_local_predicted(long equipment_index) const
{
}

void c_equipment_type::activate_local_authoritative(long equipment_index) const
{
}

void c_equipment_type::deactivate_local_authoritative(long equipment_index) const
{
}

void c_equipment_type::handle_activation_request(long equipment_index) const
{
}

void c_equipment_type::handle_deactivation_request(long equipment_index) const
{
}

void c_equipment_type::apply_activation_message_remote(long equipment_index) const
{
}

void c_equipment_type::apply_deactivation_message_remote(long equipment_index) const
{
}

void c_equipment_type::apply_activation_message_local(long equipment_index) const
{
}

void c_equipment_type::apply_deactivation_message_local(long equipment_index) const
{
}

bool c_equipment_type::update(long equipment_index) const
{
    return false;
}

void c_equipment_type::notify_child_took_shield_damage(long equipment_index) const
{
}

bool c_equipment_type::can_be_thrown(long equipment_index) const
{
    return false;
}

void c_equipment_type::handle_client_key_frame_request(long equipment_index) const
{
}

void c_equipment_type_spawner::activate_local_predicted(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_spawner::activate_local_authoritative(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_fire_and_forget::activate_local_authoritative(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_fire_and_forget::deactivate_local_authoritative(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_fire_and_forget::handle_activation_request(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_fire_and_forget::handle_deactivation_request(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_fire_and_forget::activate_local_predicted(long equipment_index) const
{
    request_activation_change(equipment_index, true);
}

void c_equipment_type_fire_and_forget::deactivate_local_predicted(long equipment_index) const
{
    request_activation_change(equipment_index, false);
}

void c_equipment_type_fire_and_forget::deactivate(long equipment_index) const
{
}

void c_equipment_type_fire_and_forget::activate(long equipment_index) const
{
}

void c_equipment_type_authoritative::activate_local_predicted(long equipment_index) const
{
}

void c_equipment_type_authoritative::activate_local_authoritative(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_authoritative::handle_activation_request(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_authoritative::apply_activation_message_remote(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_authoritative::apply_activation_message_local(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_invincibility_mode::deactivate_local_predicted(long equipment_index) const
{
    play_threshold_effects(equipment_index);
}

void c_equipment_type_invincibility_mode::deactivate_local_authoritative(long equipment_index) const
{
    deactivate(equipment_index);
    play_threshold_effects(equipment_index);
}

void c_equipment_type_invincibility_mode::handle_deactivation_request(long equipment_index) const
{
    deactivate(equipment_index);
    play_threshold_effects(equipment_index);
}

void c_equipment_type_invincibility_mode::apply_deactivation_message_remote(long equipment_index) const
{
    deactivate(equipment_index);
    play_threshold_effects(equipment_index);
}

void c_equipment_type_invincibility_mode::apply_deactivation_message_local(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_authoritative::deactivate_local_predicted(long equipment_index) const
{
}

void c_equipment_type_authoritative::deactivate_local_authoritative(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_authoritative::handle_deactivation_request(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_authoritative::apply_deactivation_message_remote(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_authoritative::apply_deactivation_message_local(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_authoritative::activate(long equipment_index) const
{
}

void c_equipment_type_authoritative::deactivate(long equipment_index) const
{
}

void c_equipment_type_predicted::activate_local_predicted(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_predicted::deactivate_local_predicted(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_predicted::activate_local_authoritative(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_predicted::deactivate_local_authoritative(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_predicted::handle_activation_request(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_predicted::handle_deactivation_request(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_predicted::apply_activation_message_remote(long equipment_index) const
{
    activate(equipment_index);
}

void c_equipment_type_predicted::apply_deactivation_message_remote(long equipment_index) const
{
    deactivate(equipment_index);
}

void c_equipment_type_predicted::apply_activation_message_local(long equipment_index) const
{
}

void c_equipment_type_predicted::apply_deactivation_message_local(long equipment_index) const
{
}

void c_equipment_type_predicted::activate(long equipment_index) const
{
}

void c_equipment_type_predicted::deactivate(long equipment_index) const
{
}

bool c_equipment_type_spawner::update(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE && (!game_is_distributed() || simulation_query_local_control(unit_index, 1)))
    {
        if (equipment_is_active(equipment_index) && !equipment_is_warming_up(equipment_index))
        {
            if (game_is_predicted())
                simulation_equipment_activation(unit_index, _equipment_request_type_activate, true);
            else
                spawn_equipment(equipment_index);
            equipment->equipment.energy = 0.0f;
            equipment_deactivate(equipment_index, _equipment_activation_source_local);
        }
    }
    return true;
}

void c_equipment_type_spawner::activate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
        simulation_equipment_activation(unit_index, _equipment_request_type_deactivate, true);
    else
    {
        static unsigned long last_warning_time;
        if (system_milliseconds() > last_warning_time + 1000)
        {
            generate_event(_event_warning, "equipment: spawner activating without an owner unit index.");
            last_warning_time = system_milliseconds();
        }
    }
}

void c_equipment_type_special_weapon::activate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_special_weapon const * block_definition = equipment_get_special_weapon_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE && block_definition->weapon.index != NONE)
    {
        s_object_placement_data placement_data;
        long weapon_index = NONE;
        object_placement_data_new(&placement_data, block_definition->weapon.index, unit_index, 0);
        placement_data.variant_name = 0;
        weapon_index = object_new(&placement_data);
        if (unit_add_weapon_to_inventory(unit_index, weapon_index, _unit_add_weapon_as_primary_weapon))
            equipment->activation.special_weapon_index = weapon_index;
        else
            object_delete(weapon_index);
    }
}

bool tree_of_life_update_object_recursive(s_equipment_type_treeoflife const * definition, real_point3d const * origin, float radius, long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get(object_index));
    long child_object_index = object->object.first_child_object_index;
    bool result = false;
    if (object_get_type(object_index) == _object_type_biped)
    {
        real_point3d position;
        float pill_height;
        float pill_radius;
        biped_get_physics_pill(object_index, &position, &pill_height, &pill_radius, static_cast<e_biped_pill_type>(1));
        point_from_line3d(&position, global_up3d, 0.5f * pill_height, &position);
        if (distance_squared3d(origin, &position) < radius * radius)
        {
            result = true;
            if (definition->flags.test(s_equipment_type_treeoflife::_damage_flag_22_bit))
                object->object.damage_flags.set(static_cast<e_object_damage_flags>(22), true);
            if (definition->flags.test(s_equipment_type_treeoflife::_damage_flag_21_bit))
                object->object.damage_flags.set(static_cast<e_object_damage_flags>(21), true);
        }
    }
    while (child_object_index != NONE)
    {
        object_datum const * child_object = static_cast<object_datum const *>(object_get(child_object_index));
        result |= tree_of_life_update_object_recursive(definition, origin, radius, child_object_index);
        child_object_index = child_object->object.next_object_index;
    }
    return result;
}

bool c_equipment_type_treeoflife::update(long equipment_index) const
{
    float fraction = equipment_active_fraction(equipment_index);
    bool active = fraction > 0.0f;
    if (active && !game_is_predicted())
    {
        s_equipment_type_treeoflife const * definition = equipment_get_treeoflife_definition(
            static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment))->definition_index);
        long object_index = object_get_root_object(equipment_index);
        object_marker marker;
        if (object_get_markers_by_string_id(equipment_index, definition->marker_name, &marker, 1))
        {
            s_location location;
            location = object_get_location(object_index);
            bool affected = false;
            long object_indices[64];
            long object_count = objects_in_sphere_attached(object_index, 0, _object_type_mask_unit, &location,
                &marker.matrix.origin, definition->radius, object_indices, 64);
            for (long i = 0; i < object_count; ++i)
                affected |= tree_of_life_update_object_recursive(definition, &marker.matrix.origin, definition->radius, object_indices[i]);
            if (debug_objects && debug_objects_physics_models)
                render_debug_sphere(false, &marker.matrix.origin, definition->radius, affected ? global_real_argb_green : global_real_argb_orange);
        }
    }
    return active;
}

bool c_equipment_type_proximity_mine::compute_function_value(long equipment_index, long function_name, long object_index, float * value, bool * deterministic, bool * valid) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_proximity_mine const * definition = equipment_get_proximity_mine_definition(equipment->definition_index);
    float elapsed = game_ticks_to_seconds((float)(game_time_get() - equipment->activation.activation_time));
    float remaining = MAX(definition->lifetime - elapsed, 0.0f);
    *value = remaining / k_proximity_mine_warning_time;
    *value = 1.0f - *value;
    *value = PIN(*value, 0.0f, 1.0f);
    return true;
}

bool c_equipment_type_motion_tracker_noise::update(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    float fraction = equipment_active_fraction(equipment_index);
    bool active = fraction > 0.0f;
    if (active)
    {
        s_equipment_type_motion_tracker_noise const * definition = equipment_get_motion_tracker_noise_definition(equipment->definition_index);
        long player_index = NONE;
        real_point3d origin;
        if (equipment->activation.item.inventory_unit_index != NONE)
        {
            unit_datum const * unit = unit_get(equipment->activation.item.inventory_unit_index);
            player_index = unit->unit.player_index;
        }
        object_get_center_of_mass(equipment_index, &origin);
        chud_add_noisemaker_zone(player_index, equipment_index, &origin, definition->radius, definition->duration, definition->count);
        ai_handle_noisemaker(equipment_index);
    }
    return false;
}

void c_equipment_type_daddy::update_child_visibility(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    assert_tag_debug_untracked_jul_11_2011(1210, equipment_definition_has_type(equipment->definition_index, _equipment_type_daddy));
    long child_object_index = equipment->object.first_child_object_index;
    if (child_object_index != NONE)
    {
        s_equipment_type_daddy const * definition = equipment_get_daddy_definition(equipment->definition_index);
        bool is_active = equipment_active_fraction(equipment_index) > 0.0f ? true : false;
        bool stowed = item_stowed(equipment_index);
        bool result = definition->child_should_be_visible(is_active, stowed);
        object_set_hidden(child_object_index, !result);
    }
}

long c_equipment_type_special_move::get_direction_index(vector3d const * facing_direction, vector3d const * desired_forward, vector3d * move_direction) const
{
    long result = -1;
    vector2d forward_2d;
    vector2d direction2d;
    set_real_vector2d(&forward_2d, desired_forward->i, desired_forward->j);
    set_real_vector2d(&direction2d, facing_direction->i, facing_direction->j);

    float const minimum_magnitude = 0.1f;
    if (normalize2d(&forward_2d) > minimum_magnitude)
    {
        float cosine = forward_2d.i;
        float sine = forward_2d.j;
        if (forward_2d.i >= k_cosine45 - k_real_epsilon)
        {
            result = 0;
            rotate_vector2d(&direction2d, sine, cosine, reinterpret_cast<vector2d *>(move_direction));
        }
        else if (forward_2d.i <= -k_cosine45 + k_real_epsilon)
        {
            result = 2;
            rotate_vector2d(&direction2d, -sine, -cosine, reinterpret_cast<vector2d *>(move_direction));
        }
        else if (forward_2d.j >= k_cosine45 - k_real_epsilon)
        {
            result = 1;
            rotate_vector2d(&direction2d, -cosine, sine, reinterpret_cast<vector2d *>(move_direction));
        }
        else if (forward_2d.j <= -k_cosine45 + k_real_epsilon)
        {
            result = 3;
            rotate_vector2d(&direction2d, cosine, -sine, reinterpret_cast<vector2d *>(move_direction));
        }
        move_direction->k = 0.0f;
    }
    return result;
}

void c_equipment_type_ammo_pack::give_ammo_to_weapon(long equipment_index, long weapon_index) const
{
    equipment_datum * equipment_data = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_ammo_pack const * ammo_pack = equipment_get_ammo_pack_definition(equipment_data->definition_index);
    weapon_datum * weapon = static_cast<weapon_datum *>(object_get_and_verify_type(weapon_index, _object_type_mask_weapon));
    weapon_definition const * definition = static_cast<weapon_definition const *>(tag_get('weap', weapon->definition_index));
    float magazines_left = ammo_pack->energy_change_per_magazine < -k_real_epsilon
        ? equipment_data->equipment.energy / -ammo_pack->energy_change_per_magazine
        : k_real_max;

    for (long magazine_index = 0; magazine_index < definition->magazines.count; ++magazine_index)
    {
        weapon_magazine const * magazine_definition = static_cast<weapon_magazine const *>(
            tag_block_get_element_with_size(&definition->magazines, magazine_index, sizeof(weapon_magazine)));
        s_weapon_magazine_state * magazine = &weapon->magazine_state.magazines[magazine_index];
        long rounds = magazine_definition->rounds_inventory_maximum - magazine->rounds_inventory;
        float magazines_to_give = static_cast<float>(rounds) / magazine_definition->rounds_loaded_maximum;
        magazines_to_give = MIN(magazines_to_give, magazines_left);
        magazines_to_give = MIN(magazines_to_give, 1.0f);
        long rounds_to_add = static_cast<long>(magazines_to_give * magazine_definition->rounds_loaded_maximum + 0.5f);
        if (rounds_to_add > 0)
        {
            magazine->rounds_inventory += rounds_to_add;
            magazines_left -= magazines_to_give;
            equipment_data->equipment.energy += magazines_to_give * ammo_pack->energy_change_per_magazine;
            equipment_data->equipment.energy = PIN(equipment_data->equipment.energy, 0.0f, 1.0f);
            simulation_action_object_update(equipment_index, _simulation_item_update_equipment_energy_bit);
            simulation_action_held_weapon_state_update(weapon_index);
            simulation_action_object_update(weapon_index, _simulation_weapon_update_magazines_bit);
            weapon_delay_predicted_state(weapon_index);
        }
    }
}

void c_equipment_type_spawner::spawn_equipment(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_spawner const * block_definition = equipment_get_spawner_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (block_definition->spawned_object.index != NONE && unit_index != NONE && game_is_authoritative())
    {
        if (object_try_and_get(equipment->activation.spawned_object_index))
        {
            s_damage_reporting_info damage_reporting_info;
            damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_guardians, _damage_reporting_modifier_none);
            object_deplete_body(equipment->activation.spawned_object_index, global_damage_owner_unknown, damage_reporting_info);
        }

        unit_datum const * unit = static_cast<unit_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        s_object_placement_data placement_data;
        s_damage_owner damage_owner;
        real_matrix4x3 matrix;
        real_point3d position;
        object_get_world_matrix(unit_index, &matrix);
        equipment_calculate_spawn_location(unit_index, block_definition->spawn_radius, block_definition->spawn_offset,
            block_definition->spawn_height, block_definition->spawn_type, &position, NULL);
        damage_owner_set(&damage_owner, unit_index, unit_get_current_or_last_weak_player_index(unit_index), unit->unit.team);
        object_placement_data_new(&placement_data, block_definition->spawned_object.index, unit_index, &damage_owner);
        placement_data.forward = matrix.forward;
        placement_data.up = matrix.up;
        placement_data.position = position;
        placement_data.flags.set(_object_placement_flag_unknown2_bit, true);
        equipment->activation.spawned_object_index = object_new(&placement_data);
    }
}

bool c_equipment_type_proximity_mine::update(long equipment_index) const
{
    equipment_datum * equipment_data = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    bool has_lifetime = false;
    if (equipment_data->activation.activation_time != NONE && !game_is_predicted())
    {
        long root_object_index = object_get_root_object(equipment_index);
        object_datum const * root_object = static_cast<object_datum const *>(object_get(root_object_index));
        s_equipment_type_proximity_mine const * block_definition = equipment_get_proximity_mine_definition(equipment_data->definition_index);
        float age = game_ticks_to_seconds((float)(game_time_get() - equipment_data->activation.activation_time));
        long havok_component_index = root_object->object.havok_component_index;
        assert_tag_debug_untracked_jul_11_2011(395, age>=0.0f);
        has_lifetime = block_definition->lifetime != 0.0f;
        if (has_lifetime && age > block_definition->lifetime)
        {
            if (havok_component_index != NONE)
                get_havok_component(havok_component_index)->wake_all_bodies_in_phantoms();

            s_damage_owner damage_owner = *reinterpret_cast<s_damage_owner const *>(equipment_data->activation.damage_owner);
            s_damage_reporting_info damage_reporting_info;
            damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_generic_explosion, _damage_reporting_modifier_none);
            object_deplete_body(equipment_index, &damage_owner, damage_reporting_info);
        }
        else if (age > block_definition->arming_time)
        {
            bool triggered = false;
            if (havok_component_index != NONE)
            {
                c_havok_component const * havok_component = get_havok_component(havok_component_index);
                vector3d mine_velocity;
                object_get_localized_velocities(equipment_index, &mine_velocity, 0, 0, 0);
                for (long index = 0; index < havok_component->get_bodies_in_phantoms_count(); ++index)
                {
                    long other_object_index, trigger_phantom_index, other_rigid_body_index;
                    havok_component->get_bodies_in_phantom_info(index, &other_object_index, &trigger_phantom_index, &other_rigid_body_index);
                    if (other_object_index != NONE && other_object_index != equipment_index)
                    {
                        c_havok_component const * object_component = get_havok_component(static_cast<object_datum const *>(object_get(other_object_index))->object.havok_component_index);
                        vector3d object_velocity, velocity_delta;
                        object_get_localized_velocities(object_component->get_object_index(), &object_velocity, 0, 0, 0);
                        subtract_vectors3d(&object_velocity, &mine_velocity, &velocity_delta);
                        if (magnitude_squared3d(&velocity_delta) >= SQR(block_definition->velocity_threshold))
                        {
                            triggered = true;
                            break;
                        }
                    }
                }
            }
            if (triggered)
            {
                equipment_data->activation.trigger_ticks = MIN(equipment_data->activation.trigger_ticks + 1, 254);
                if (game_ticks_to_seconds((float)equipment_data->activation.trigger_ticks) > block_definition->trigger_delay)
                {
                    s_damage_reporting_info damage_reporting_info;
                    damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_proximity_mine, _damage_reporting_modifier_none);
                    if (block_definition->detonation_effect.index != NONE)
                    {
                        real_point3d center;
                        object_get_center_of_mass(equipment_index, &center);
                        effect_new_from_point_vector(block_definition->detonation_effect.index, &center, global_up3d, global_up3d,
                            _match_all_markers_yes, _effect_deterministic, 0, reinterpret_cast<s_location const *>(equipment_data->object.location));
                    }
                    if (block_definition->detonation_damage.index != NONE)
                    {
                        s_damage_data damage_data;
                        damage_data_new(&damage_data, block_definition->detonation_damage.index);
                        damage_data.location = *reinterpret_cast<s_location const *>(equipment_data->object.location);
                        object_get_center_of_mass(equipment_index, &damage_data.origin);
                        damage_data.epicenter = damage_data.origin;
                        damage_data.direction = equipment_data->object.forward;
                        damage_data.forward = equipment_data->object.forward;
                        damage_data.reporting = damage_reporting_info;
                        damage_data.damage_owner = *reinterpret_cast<s_damage_owner const *>(equipment_data->activation.damage_owner);
                        area_of_effect_cause_damage(&damage_data, NONE, static_cast<e_predictability>(5));
                    }
                    object_deplete_body(equipment_index, global_damage_owner_unknown, damage_reporting_info);
                }
            }
            else
            {
                equipment_data->activation.trigger_ticks = 0;
            }
        }
    }
    return has_lifetime;
}

bool c_equipment_type_invincibility_mode::update(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_invincibility_mode const * block_definition = equipment_get_invincibility_mode_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;

    if (equipment_is_active(equipment_index) && !equipment_is_warming_up(equipment_index))
    {
        if (block_definition->shield_recharge_rate > 0.0f)
        {
            float shield_vitality = object_get_shield_vitality(unit_index);
            if (shield_vitality < block_definition->maximum_shield_vitality)
            {
                shield_vitality = real_pin(shield_vitality + block_definition->shield_recharge_rate * game_tick_length(), 0.0f, block_definition->maximum_shield_vitality);
                object_set_shield_vitality(unit_index, shield_vitality);
            }
        }

        if (unit_index != NONE && static_cast<object_datum const *>(object_get(unit_index))->object.physics_flags.test(_object_connected_to_physics_bit))
        {
            vector3d linear_velocity;
            if (!realcmp(block_definition->maximum_vertical_velocity, 0.0f))
            {
                vector3d local_velocity;
                object_get_localized_velocities(unit_index, &linear_velocity, NULL, &local_velocity, NULL);
                float vertical_velocity = linear_velocity.k;

                {
                    float velocity = linear_velocity.k / block_definition->maximum_vertical_velocity;
                    float damping = block_definition->velocity_damping.evaluate_scalar(real_pin(velocity, 0.0f, 1.0f), 0.0f);
                    damping = real_pin_0_1(damping * game_tick_rate());
                    scale_vector3d(&linear_velocity, 1.0f - damping, &linear_velocity);
                }

                add_vectors3d(&linear_velocity, &local_velocity, &linear_velocity);
                linear_velocity.k = real_min(linear_velocity.k, vertical_velocity);
                object_set_velocities(unit_index, &linear_velocity, NULL);
            }
        }

        if (unit_index != NONE)
        {
            put_unit_in_armor_lock(unit_index);
            unit_datum * unit = unit_get(unit_index);
            unit->unit.flags.set(_unit_armor_lock_active_bit, true);
        }

        if (game_is_authoritative() && block_definition->damage_section_name)
        {
            long age = equipment_get_age(equipment_index);
            long warmup_ticks = equipment_get_warmup_ticks(equipment_index);
            if (age == warmup_ticks && unit_index != NONE)
                object_enable_damage_section_by_name(unit_index, block_definition->damage_section_name, 1.0f);
        }
    }

    return false;
}

void c_equipment_type_invincibility_mode::activate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        put_unit_in_armor_lock(unit_index);
        equipment->activation.warmup_ticks_elapsed = 0;
        if (game_is_authoritative() && unit->unit.player_index != NONE)
        {
            player_datum const * player = player_get(unit->unit.player_index);
            if (player->armor_lock_warmup_ticks != NONE)
            {
                equipment->activation.warmup_ticks_elapsed = player->armor_lock_warmup_ticks;
                ++equipment->activation.warmup_ticks_elapsed;
            }

            long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
            if (weapon_index != NONE && player_must_drop_weapon_if_evade_or_armor_lock_active(unit->unit.player_index, weapon_index))
                unit_drop_weapon(unit_index, weapon_index, _unit_drop_type_default);
        }
    }
}

void c_equipment_type_invincibility_mode::play_threshold_effects(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_invincibility_mode const * block_definition = equipment_get_invincibility_mode_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
    {
        float energy_used = equipment_get_energy_burned(equipment_index);
        long threshold_index = NONE;
        float best_threshold = -1.0f;
        for (long i = 0; i < block_definition->threshold_effects.count; ++i)
        {
            s_invincibility_mode_threshold_effect const * threshold = static_cast<s_invincibility_mode_threshold_effect const *>(
                tag_block_get_element_with_size(&block_definition->threshold_effects, i, sizeof(s_invincibility_mode_threshold_effect)));
            if (threshold->energy_threshold <= energy_used && threshold->energy_threshold >= best_threshold)
            {
                best_threshold = threshold->energy_threshold;
                threshold_index = i;
            }
        }
        if (threshold_index != NONE)
        {
            s_invincibility_mode_threshold_effect const * threshold = static_cast<s_invincibility_mode_threshold_effect const *>(
                tag_block_get_element_with_size(&block_definition->threshold_effects, threshold_index, sizeof(s_invincibility_mode_threshold_effect)));
            equipment_effect_new_on_object(equipment_index, threshold->effect.index, energy_used);
            equipment->equipment.energy += threshold->energy_adjustment;
        }
    }
}

void c_equipment_type_invincibility_mode::deactivate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_invincibility_mode const * block_definition = equipment_get_invincibility_mode_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
    {
        float energy_fraction = equipment_get_energy_burned(equipment_index);
        float invincibility_time = 0.0f;
        unit_datum * unit = unit_get(unit_index);
        unit->unit.flags.set(_unit_invincible_bit, false);
        unit->unit.flags.set(_unit_armor_lock_bit, false);
        unit->unit.flags.set(_unit_armor_lock_active_bit, false);
        unit->unit.flags.set(_unit_armor_lock_releasing_bit, false);
        static_cast<biped_datum *>(unit)->last_armor_lock_time = game_time_get();
        havok_object_rebuild_immediate(unit_index);

        invincibility_time = block_definition->post_lock_duration.evaluate_scalar(PIN(energy_fraction, 0.0f, 1.0f), 0.0f);
        if (game_is_authoritative())
        {
            object_disable_damage_section_by_name(unit_index, block_definition->damage_section_name);
            if (invincibility_time > k_real_epsilon)
                object_enable_damage_section_by_name(unit_index, block_definition->post_lock_damage_section_name, invincibility_time);
        }
    }
}

void c_equipment_type_invincibility_mode::put_unit_in_armor_lock(long unit_index) const
{
    unit_datum * unit = unit_get(unit_index);
    if (!unit->unit.flags.test(_unit_armor_lock_bit) || !unit->unit.flags.test(_unit_invincible_bit))
    {
        unit->unit.flags.set(_unit_invincible_bit, true);
        unit->unit.flags.set(_unit_armor_lock_bit, true);
        unit->unit.flags.set(_unit_armor_lock_releasing_bit, false);
        havok_object_rebuild_immediate(unit_index);
        real_point3d origin;
        object_get_origin(unit_index, &origin);
        detach_projectiles_recursive(unit_index, &origin);
    }
}

void c_equipment_type_invincibility_mode::detach_projectiles_recursive(long object_index, real_point3d const * origin) const
{
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    long child_object_index = object->object.first_child_object_index;
    while (child_object_index != NONE)
    {
        object_datum * current_child = static_cast<object_datum *>(object_get(child_object_index));
        long current_index = child_object_index;
        child_object_index = current_child->object.next_object_index;
        if (FLAG(current_child->object.m_object_identifier.get_type()) & _object_type_mask_projectile)
        {
            projectile_datum * projectile = reinterpret_cast<projectile_datum *>(current_child);
            projectile_definition const * definition = static_cast<projectile_definition const *>(tag_get('proj', projectile->definition_index));
            if (!definition->flags.test(_projectile_cannot_be_detached_by_equipment_bit))
            {
                vector3d velocity;
                {
                    real_point3d position;
                    object_get_origin(current_index, &position);
                    vector_from_points3d(origin, &position, &velocity);
                    normalize3d_with_default(&velocity, global_up3d);
                    velocity.k *= g_armor_lock_projectile_vertical_scale;
                    normalize3d_with_default(&velocity, global_up3d);

                    float speed = g_armor_lock_projectile_speed;
                    if (game_skull_is_active(static_cast<e_game_skulls>(11)))
                        speed *= 2.0f;
                    scale_vector3d(&velocity, speed, &velocity);
                }

                object_detach(current_index);
                projectile->projectile.flags.set(_projectile_attached_bit, false);
                projectile_accelerate(current_index, &velocity, NULL);
                projectile->projectile.ignore_object_index = object_get_ultimate_parent(object_index);
            }
        }
        else
        {
            detach_projectiles_recursive(current_index, origin);
        }
    }
}

bool c_equipment_type_repulsor_field::update(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    float fraction = equipment_active_fraction(equipment_index);
    bool active = fraction > 0.0f;
    if (active)
    {
        s_equipment_type_repulsor_field const * definition = equipment_get_repulsor_field_definition(equipment->definition_index);
        long parent_object_index = object_get_ultimate_parent(equipment_index);
        real_point3d origin;
        s_location location;
        object_get_center_of_mass(parent_object_index, &origin);
        object_get_location(parent_object_index, &location);
        apply_repulsor_field(definition->affected_object_type_mask(), &origin, &location, definition->radius,
            definition->strength, equipment->activation.item.inventory_unit_index);
    }
    return false;
}

void apply_repulsor_field(long object_type_mask, real_point3d const * center, s_location const * location, float radius, float strength, long owner_object_index)
{
    long object_indices[16];
    long object_count = objects_in_sphere_attached(owner_object_index, 0, object_type_mask, location, center, radius, object_indices, NUMBEROF(object_indices));
    for (long i = 0; i < object_count; ++i)
    {
        if (object_indices[i] != owner_object_index)
        {
            real_point3d center_of_mass;
            vector3d direction;
            object_get_center_of_mass_interpolated(object_indices[i], &center_of_mass);
            vector_from_points3d(center, &center_of_mass, &direction);
            float object_distance = magnitude3d(&direction);
            if (object_distance <= radius && object_distance > 0.0f)
            {
                vector3d incoming_velocity;
                vector3d acceleration;
                object_get_localized_velocities(object_indices[i], &incoming_velocity, NULL, NULL, NULL);
                float approach_speed = -dot_product3d(&incoming_velocity, &direction);
                approach_speed = MAX(approach_speed, 0.0f);
                scale_vector3d(&direction, approach_speed / magnitude_squared3d(&direction), &acceleration);
                add_vectors3d(&incoming_velocity, &acceleration, &acceleration);
                acceleration.k = 0.0f;
                normalize3d(&acceleration);
                normalize3d(&incoming_velocity);
                normalize3d(&direction);
                float acceleration_magnitude = -dot_product3d(&incoming_velocity, &direction);
                acceleration_magnitude = MAX(acceleration_magnitude, 0.0f);
                float impulse = (object_distance - radius) * (object_distance - radius) / (radius * radius) * strength * acceleration_magnitude;
                scale_vector3d(&acceleration, impulse / game_tick_rate(), &acceleration);
                object_apply_acceleration(object_indices[i], NONE, NULL, &acceleration, NULL);
            }
        }
    }
}

void c_equipment_type_daddy::create_children(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_daddy const * definition = equipment_get_daddy_definition(equipment->definition_index);
    s_object_definition const * child_object_definition = static_cast<s_object_definition const *>(tag_get('obje', definition->child_object.index));
    s_object_placement_data placement_data;
    s_damage_owner damage_owner;
    object_get_damage_owner(equipment_index, &damage_owner);
    object_placement_data_new(&placement_data, definition->child_object.index, equipment_index, &damage_owner);
    placement_data.object_identifier.create_from_parent(static_cast<e_object_type>(child_object_definition->object_type));
    object_get_origin(equipment_index, &placement_data.position);
    placement_data.flags.set(_object_placement_flag_unknown3_bit, true);
    long child_object_index = object_new(&placement_data);
    if (child_object_index != NONE)
    {
        object_attach_to_node(equipment_index, child_object_index, 0);
        update_child_visibility(equipment_index);
    }
}

void c_equipment_type_super_jump::deactivate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment_definition const * block_definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE)
    {
        s_equipment_type_super_jump const * jump_definition;
        if (!game_is_distributed() || simulation_query_local_control(unit_index, 0))
        {
            long ticks_active = game_time_get() - equipment->activation.activation_time;
            jump_definition = equipment_get_super_jump_definition(equipment->definition_index);
            float charge = game_ticks_to_seconds((float)ticks_active) * -block_definition->energy_change_per_second;
            if (equipment->equipment.energy <= 0.0f)
            {
                equipment->equipment.energy = charge;
                simulation_action_object_update(equipment_index, _simulation_item_update_equipment_energy_bit);
            }
            else
            {
                float magnitude = jump_definition->acceleration.evaluate_scalar(PIN(charge, 0.0f, 1.0f), 0.0f);
                vector3d acceleration;
                scale_vector3d(global_up3d, magnitude, &acceleration);
                real_point3d center_of_mass;
                object_get_center_of_mass(unit_index, &center_of_mass);
                object_apply_acceleration(unit_index, 0, &center_of_mass, &acceleration, NULL);
            }
        }
    }
}

bool c_equipment_type_health_pack::update(long equipment_index) const
{
    bool active = false;
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long tick = equipment_get_age(equipment_index);
    if (equipment->activation.item.inventory_unit_index != NONE && tick > -1)
    {
        unit_datum const * unit = unit_get(equipment->activation.item.inventory_unit_index);
        equipment_definition const * block_definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
        s_equipment_type_health_pack const * definition = equipment_get_health_pack_definition(equipment->definition_index);
        float previous_energy_fraction = -game_ticks_to_seconds((float)(tick - 1)) * block_definition->energy_change_per_second;
        float t = -game_ticks_to_seconds((float)tick) * block_definition->energy_change_per_second;
        float previous = tick == 0 ? 0.0f : definition->health.evaluate_scalar(PIN(previous_energy_fraction, 0.0f, 1.0f), 0.0f);
        float value = definition->health.evaluate_scalar(PIN(t, 0.0f, 1.0f), 0.0f);
        float output = value - previous;
        if (unit->object.maximum_body_vitality > 0.0f)
        {
            float vitality_delta = output / unit->object.maximum_body_vitality;
            if (vitality_delta > 0.0f)
            {
                float vitality = object_get_body_vitality(equipment->activation.item.inventory_unit_index);
                vitality = PIN(vitality + vitality_delta, 0.0f, 1.0f);
                object_set_body_vitality(equipment->activation.item.inventory_unit_index, vitality);
            }
        }
        active = true;
    }
    return active;
}

void c_equipment_type_jet_pack::activate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment->activation.flags.set(_equipment_datum_jet_pack_active_bit, true);

    if (equipment->activation.previous_jet_pack_thrust > 0.0f)
        equipment->activation.jet_pack_thrust = equipment->activation.previous_jet_pack_thrust;

    if (equipment->activation.item.inventory_unit_index != NONE)
    {
        long unit_index = equipment->activation.item.inventory_unit_index;
        object_datum * biped = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));
        if (biped->unit.m_unknown_1BC == NONE)
        {
            c_motor_program_state * program_state = static_cast<c_motor_program_state *>(object_header_block_get(unit_index, &biped->mover.motor_state));
            if (program_state->m_program_type == _motor_program_biped_ground)
            {
                s_equipment_type_jet_pack const * jet_pack_definition = equipment_get_jet_pack_definition(equipment->definition_index);
                vector3d acceleration;
                scale_vector3d(global_up3d, jet_pack_definition->initial_acceleration, &acceleration);
                object_apply_acceleration(unit_index, 0, 0, &acceleration, 0);
            }
        }
    }
}

bool c_equipment_type_jet_pack::update(long equipment_index) const
{
    bool succeeded = false;
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_jet_pack const * jet_pack_definition = equipment_get_jet_pack_definition(equipment->definition_index);
    long time = equipment_get_age(equipment_index);
    long unit_index = equipment->activation.item.inventory_unit_index;

    if (unit_index == NONE)
    {
        equipment->activation.jet_pack_thrust = 0.0f;
        equipment->activation.previous_jet_pack_thrust = 0.0f;
    }
    else
    {
        float blend = equipment->activation.jet_pack_thrust;
        float fraction = 1.0f;
        float delta;
        if (time == NONE)
        {
            delta = jet_pack_definition->ramp_down_time > k_real_epsilon ? -game_tick_length() / jet_pack_definition->ramp_down_time : -1.0f;
            blend = equipment->activation.previous_jet_pack_thrust;
            fraction = equipment->activation.previous_jet_pack_thrust > k_real_epsilon ? equipment->activation.jet_pack_thrust / equipment->activation.previous_jet_pack_thrust : 0.0f;
        }
        else
        {
            delta = jet_pack_definition->ramp_up_time > k_real_epsilon ? game_tick_length() / jet_pack_definition->ramp_up_time : 1.0f;
        }

        equipment->activation.jet_pack_thrust = PIN(equipment->activation.jet_pack_thrust + delta, 0.0f, 1.0f);
        if (equipment->activation.jet_pack_thrust == 0.0f)
            equipment->activation.previous_jet_pack_thrust = 0.0f;

        unit_datum const * datum = unit_get(unit_index);
        float acceleration = fraction * jet_pack_definition->acceleration.evaluate_scalar(blend, 0.0f);
        if (acceleration > k_real_epsilon && datum->unit.actor_index == NONE)
        {
            if (datum->object.linear_velocity.k < 0.0f)
                acceleration *= jet_pack_definition->falling_acceleration_scale;

            vector3d linear_acceleration;
            linear_acceleration.i = 0.0f;
            linear_acceleration.j = 0.0f;
            linear_acceleration.k = acceleration;
            object_apply_acceleration(unit_index, 0, 0, &linear_acceleration, 0);
        }
        succeeded = equipment->activation.jet_pack_thrust > 0.0f;
    }

    if (unit_index != NONE && time > NONE)
        succeeded = true;
    return succeeded;
}

void c_equipment_type_hologram::activate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_hologram const * definition = equipment_get_hologram_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;

    delete_old_hologram(equipment_index);
    if (unit_index != NONE)
    {
        unit_datum const * parent = unit_get(unit_index);
        unit_definition const * block_definition = static_cast<unit_definition const *>(tag_get('unit', parent->definition_index));
        if (block_definition->unit.hologram_unit.index != NONE)
        {
            bool valid = false;
            s_player_appearance player_appearance;
            e_player_character_type player_character_type;
            s_object_placement_data parameters;
            object_placement_data_new(&parameters, block_definition->unit.hologram_unit.index, unit_index, &parent->damage_owner);
            parameters.team = parent->unit.team;
            object_placement_data_copy_change_colors(&parameters, unit_index);
            if (parent->unit.player_index != NONE)
            {
                player_datum const * player = player_get(parent->unit.player_index);
                valid = true;
                player_appearance = player->current_configuration.client.appearance;
                player_character_type = player_get_character_type(parent->unit.player_index);
                player_model_customization_get_overrides_for_placement(&player_appearance, player_character_type, &parameters);
            }
            else if (parent->unit.actor_index != NONE)
            {
                s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get('obje', parent->definition_index));
                parameters.variant_name = model_get_variant_name(object_definition->model_definition_index, parent->object.model_variant_index);
            }

            parameters.position = parent->object.relative_position;
            parameters.forward = parent->unit.aiming_vector;
            generate_up_vector3d(&parameters.forward, &parameters.up);
            long datum_index = object_new(&parameters);
            if (datum_index != NONE)
            {
                if (FLAG(object_get_type(datum_index)) & _object_type_mask_unit)
                {
                    real_point3d destination;
                    {
                        real_point3d camera_position;
                        vector3d camera_forward;
                        director_game_camera_deterministic(unit_index, &camera_position, &camera_forward);
                        scale_vector3d(&camera_forward, 40.0f, &camera_forward);
                        collision_result collision;
                        collision_test_vector(_collision_test_for_projectiles_flags, &camera_position, &camera_forward,
                            object_get_ultimate_parent(unit_index), datum_index, &collision);
                        real_point3d target = collision.point;
                        float distance = collision.t;
                        if (distance < 0.25f && parent->unit.actor_index != NONE)
                        {
                            vector3d left_vector;
                            vector3d right_vector;
                            cross_product3d(global_up3d, &camera_forward, &left_vector);
                            if (normalize3d(&left_vector) <= k_real_epsilon)
                                left_vector = *global_left3d;
                            scale_vector3d(&left_vector, 40.0f, &left_vector);
                            negate_vector3d(&left_vector, &right_vector);
                            collision_test_vector(_collision_test_for_line_of_sight_flags, &camera_position, &left_vector, unit_index, NONE, &collision);
                            if (collision.t > distance)
                            {
                                target = collision.point;
                                distance = collision.t;
                            }
                            collision_test_vector(_collision_test_for_line_of_sight_flags, &camera_position, &right_vector, unit_index, NONE, &collision);
                            if (collision.t > distance)
                            {
                                target = collision.point;
                                distance = collision.t;
                            }
                        }
                        destination = target;
                    }

                    if (FLAG(object_get_type(datum_index)) & _object_type_mask_biped)
                    {
                        biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(datum_index, _object_type_mask_biped));
                        if (valid)
                        {
                            biped->biped_flags.set(_biped_has_hologram_appearance_bit, true);
                            biped->hologram_appearance = player_appearance;
                            biped->hologram_character_type = player_character_type;
                        }
                    }
                    unit_set_hologram(datum_index, unit_index, equipment->definition_index, &destination);
                    if (definition->creation_effect.index != NONE)
                    {
                        s_damage_owner damage_owner;
                        s_damage_reporting_info damage_reporting_info;
                        object_get_damage_owner(unit_index, &damage_owner);
                        damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_unknown, _damage_reporting_modifier_none);
                        effect_new_from_object(definition->creation_effect.index, &damage_owner, damage_reporting_info,
                            unit_index, 1.0f, 1.0f, NULL, NULL, _effect_deterministic);
                    }

                    {
                        long unit_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
                        if (unit_weapon_index != NONE)
                        {
                            s_player_loadout loadout;
                            loadout.clear();
                            loadout.weapons[0].definition_index = weapon_try_and_get_definition_index(unit_weapon_index);
                            unit_add_initial_loadout(datum_index, true, true, &loadout);

                            long new_weapon_index = unit_inventory_get_weapon(datum_index, unit_get_const(datum_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
                            if (new_weapon_index != NONE)
                            {
                                s_multiplayer_object_properties const * weapon_properties = object_try_and_get_multiplayer(unit_weapon_index);
                                if (weapon_properties)
                                {
                                    s_multiplayer_object_properties * hologram_weapon_properties = object_try_and_get_multiplayer(new_weapon_index);
                                    if (hologram_weapon_properties)
                                        hologram_weapon_properties->set_team_designator(new_weapon_index, weapon_properties->get_team_designator());
                                }
                            }
                        }
                    }
                }
                simulation_action_object_recapture_creation_data(datum_index);
            }
            equipment->activation.hologram_index = datum_index;
        }
    }
}

bool c_equipment_type_special_move::can_activate(long equipment_index) const
{
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    s_equipment_type_special_move const * special_move_definition = equipment_get_special_move_definition(equipment->definition_index);
    bool result = false;
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE && (FLAG(object_get_type(unit_index)) & _object_type_mask_biped) && !biped_is_animation_controlled_by_equipment(unit_index))
    {
        biped_datum const * biped = static_cast<biped_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));
        vector3d move_direction;
        long direction_index = get_direction_index(&biped->unit.aiming_vector, &biped->unit.control_direction, &move_direction);
        if (direction_index != NONE && special_move_definition->animation_names[direction_index] != 0)
            result = true;
    }
    return result;
}

void c_equipment_type_special_move::activate(long equipment_index) const
{
    equipment_datum * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    equipment_definition const * block_definition = static_cast<equipment_definition const *>(tag_get('eqip', equipment->definition_index));
    s_equipment_type_special_move const * special_move_definition = equipment_get_special_move_definition(equipment->definition_index);
    long unit_index = equipment->activation.item.inventory_unit_index;
    if (unit_index != NONE && (FLAG(object_get_type(unit_index)) & _object_type_mask_biped))
    {
        biped_datum const * biped = static_cast<biped_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));
        vector3d move_direction;
        long direction_index = get_direction_index(&biped->unit.aiming_vector, &biped->unit.control_direction, &move_direction);
        bool activated = direction_index != NONE && special_move_definition->animation_names[direction_index] != 0;
        if (game_is_authoritative() && biped->unit.player_index != NONE)
        {
            long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[_unit_weapon_set_primary]);
            if (player_must_drop_weapon_if_evade_or_armor_lock_active(biped->unit.player_index, weapon_index))
                unit_drop_weapon(unit_index, weapon_index, _unit_drop_type_default);
        }

        if (activated)
        {
            activated = biped_execute_trick_animation(unit_index, special_move_definition->animation_names[direction_index], &move_direction);
            if (!activated)
                generate_event(_event_error, "evade animation failed to player for unknown reasons on biped 0x%x", unit_index);
        }

        if (!activated)
            equipment->equipment.energy = PIN(equipment->equipment.energy - block_definition->energy_change_on_activation, 0.0f, 1.0f);
        if (activated)
            simulation_equipment_activation(unit_index, _equipment_request_type_deactivate, true);
    }
}

bool c_equipment_type_sprint::can_activate(long equipment_index) const
{
    s_game_globals_player_control const * block_definition = static_cast<s_game_globals_player_control const *>(
        tag_block_get_element_with_size(&scenario_get_game_globals()->player_control, 0, sizeof(s_game_globals_player_control)));
    equipment_datum const * equipment = static_cast<equipment_datum *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
    long unit_index = equipment->activation.item.inventory_unit_index;
    bool result = false;
    if (unit_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        float control_magnitude = magnitude2d(reinterpret_cast<vector2d const *>(&unit->unit.control_direction));
        float direction_angle = atan2(unit->unit.control_direction.j, unit->unit.control_direction.i);
        result = control_magnitude >= block_definition->pegged_magnitude &&
            direction_angle >= -block_definition->pegged_angular_threshold * k_degrees_to_radians &&
            direction_angle <= block_definition->pegged_angular_threshold * k_degrees_to_radians;
    }
    return result;
}
