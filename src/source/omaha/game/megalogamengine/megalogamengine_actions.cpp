#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_actions.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_actions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_debug_megalo_tracing = false;

/* ---------- public code */

c_action::c_action(void)
{
    initialize();
}

void c_action::initialize(void)
{
    m_action_type = _action_type_none;
    memset(m_parameters, 0, sizeof(m_parameters));
}

bool c_action::is_valid(s_custom_game_engine_definition const * definition) const
{
    bool valid = m_action_type.in_range();
    return valid;
}

s_action_set_parameters * c_action::initialize_for_temporary_variable(void)
{
    m_action_type = _action_type_set;
    return reinterpret_cast<s_action_set_parameters *>(m_parameters);
}

bool c_action::executable_on_client(void) const
{
    bool result = false;
    switch (m_action_type)
    {
    case _action_type_none:
        result = true;
        break;
    case _action_type_set_score:
        result = false;
        break;
    case _action_type_create_object:
        result = false;
        break;
    case _action_type_delete_object:
        result = false;
        break;
    case _action_type_navpoint_set_visible:
        result = false;
        break;
    case _action_type_navpoint_set_icon:
        result = false;
        break;
    case _action_type_navpoint_set_priority:
        result = false;
        break;
    case _action_type_navpoint_set_timer:
        result = false;
        break;
    case _action_type_navpoint_set_visible_range:
        result = false;
        break;
    case _action_type_set:
        result = true;
        break;
    case _action_type_set_boundary:
        result = false;
        break;
    case _action_type_apply_player_traits:
        result = false;
        break;
    case _action_type_set_pickup_filter:
        result = false;
        break;
    case _action_type_set_respawn_filter:
        result = false;
        break;
    case _action_type_set_fireteam_respawn_filter:
        result = false;
        break;
    case _action_type_set_progress_bar:
        result = false;
        break;
    case _action_type_hud_post_message:
        result = true;
        break;
    case _action_type_timer_set_rate:
        result = false;
        break;
    case _action_type_print_variable:
        result = true;
        break;
    case _action_type_get_player_holding_object:
        result = true;
        break;
    case _action_type_for_each:
        result = true;
        break;
    case _action_type_end_round:
        result = false;
        break;
    case _action_type_boundary_set_visible:
        result = false;
        break;
    case _action_type_object_destroy:
        result = false;
        break;
    case _action_type_object_set_invincibility:
        result = false;
        break;
    case _action_type_random:
        result = true;
        break;
    case _action_type_break_into_debugger:
        result = false;
        break;
    case _action_type_object_get_orientation:
        result = true;
        break;
    case _action_type_object_get_velocity:
        result = true;
        break;
    case _action_type_player_death_get_killing_player:
        result = false;
        break;
    case _action_type_player_death_get_damage_type:
        result = false;
        break;
    case _action_type_player_death_get_special_type:
        result = false;
        break;
    case _action_type_debugging_enable_tracing:
        result = false;
        break;
    case _action_type_object_attach:
        result = false;
        break;
    case _action_type_object_detach:
        result = false;
        break;
    case _action_type_player_get_place:
        result = true;
        break;
    case _action_type_team_get_place:
        result = true;
        break;
    case _action_type_player_get_killing_spree_count:
        result = false;
        break;
    case _action_type_player_adjust_money:
        result = false;
        break;
    case _action_type_player_enable_purchases:
        result = false;
        break;
    case _action_type_player_get_vehicle:
        result = true;
        break;
    case _action_type_player_set_vehicle:
        result = false;
        break;
    case _action_type_player_set_unit:
        result = false;
        break;
    case _action_type_timer_reset:
        result = false;
        break;
    case _action_type_weapon_set_pickup_priority:
        result = false;
        break;
    case _action_type_object_bounce:
        result = false;
        break;
    case _action_type_hud_widget_set_text:
        result = false;
        break;
    case _action_type_hud_widget_set_value:
        result = false;
        break;
    case _action_type_hud_widget_set_meter:
        result = false;
        break;
    case _action_type_hud_widget_set_icon:
        result = false;
        break;
    case _action_type_hud_widget_set_visibility:
        result = true;
        break;
    case _action_type_play_sound:
        result = true;
        break;
    case _action_type_object_set_scale:
        result = false;
        break;
    case _action_type_navpoint_set_text:
        result = false;
        break;
    case _action_type_object_get_shield:
        result = true;
        break;
    case _action_type_object_get_health:
        result = true;
        break;
    case _action_type_player_set_objective:
        result = false;
        break;
    case _action_type_player_set_objective_allegiance:
        result = false;
        break;
    case _action_type_player_set_objective_allegiance_icon:
        result = false;
        break;
    case _action_type_team_set_coop_spawning:
        result = false;
        break;
    case _action_type_team_set_primary_respawn_object:
        result = false;
        break;
    case _action_type_player_set_primary_respawn_object:
        result = false;
        break;
    case _action_type_player_get_fireteam_index:
        result = true;
        break;
    case _action_type_player_set_fireteam_index:
        result = false;
        break;
    case _action_type_object_adjust_shield:
        result = false;
        break;
    case _action_type_object_adjust_health:
        result = false;
        break;
    case _action_type_object_get_distance:
        result = true;
        break;
    case _action_type_object_adjust_maximum_shield:
        result = false;
        break;
    case _action_type_object_adjust_maximum_health:
        result = false;
        break;
    case _action_type_player_set_requisition_palette:
        result = false;
        break;
    case _action_type_device_set_power:
        result = false;
        break;
    case _action_type_device_get_power:
        result = true;
        break;
    case _action_type_device_set_position:
        result = false;
        break;
    case _action_type_device_get_position:
        result = true;
        break;
    case _action_type_adjust_grenades:
        result = false;
        break;
    case _action_type_submit_incident:
        result = false;
        break;
    case _action_type_submit_incident_with_custom_value:
        result = false;
        break;
    case _action_type_set_loadout_palette:
        result = false;
        break;
    case _action_type_device_set_position_track:
        result = false;
        break;
    case _action_type_device_animate_position:
        result = false;
        break;
    case _action_type_device_set_position_immediate:
        result = false;
        break;
    case _action_type_saved_film_insert_marker:
        result = true;
        break;
    case _action_type_respawn_zone_enable:
        result = false;
        break;
    case _action_type_player_get_weapon:
        result = false;
        break;
    case _action_type_player_get_equipment:
        result = true;
        break;
    case _action_type_object_set_never_garbage:
        result = false;
        break;
    case _action_type_player_get_target_object:
        result = false;
        break;
    case _action_type_create_tunnel:
        result = false;
        break;
    case _action_type_debug_force_player_view_count:
        result = true;
        break;
    case _action_type_player_pick_up_weapon:
        result = true;
        break;
    case _action_type_player_set_coop_spawning:
        result = false;
        break;
    case _action_type_object_set_orientation:
        result = true;
        break;
    case _action_type_object_face_object:
        result = true;
        break;
    case _action_type_biped_give_weapon:
        result = true;
        break;
    case _action_type_biped_drop_weapon:
        result = true;
        break;
    case _action_type_set_scenario_interpolator_state:
        result = true;
        break;
    case _action_type_get_random_object:
        result = false;
        break;
    case _action_type_game_grief_record_custom_penalty:
        result = true;
        break;
    case _action_type_boundary_set_player_color:
        result = false;
        break;
    }
    return result;
}

bool c_action::executable_pregame(void) const
{
    bool result = false;
    switch (m_action_type)
    {
    case _action_type_none:
        result = true;
        break;
    case _action_type_set:
    case _action_type_for_each:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    return result;
}

void c_action::execute(void) const
{
#line 106
    assert_tag_debug_untracked_jul_11_2011(106, VALID_INDEX(m_action_type, k_number_of_action_types));
    if (m_action_type != _action_type_none)
    {
#line 110
        assert_tag_debug_untracked_jul_11_2011(110, game_is_authoritative() || executable_on_client());
        switch (m_action_type)
        {
    case _action_type_set_score:
        reinterpret_cast<s_action_set_score_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_create_object:
        reinterpret_cast<s_action_create_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_delete_object:
        reinterpret_cast<s_action_delete_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_visible:
        reinterpret_cast<s_action_navpoint_set_visible_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_icon:
        reinterpret_cast<s_action_navpoint_set_icon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_priority:
        reinterpret_cast<s_action_navpoint_set_priority_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_timer:
        reinterpret_cast<s_action_navpoint_set_timer_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_visible_range:
        reinterpret_cast<s_action_navpoint_set_visible_range_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set:
        reinterpret_cast<s_action_set_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_boundary:
        reinterpret_cast<s_action_set_boundary_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_apply_player_traits:
        reinterpret_cast<s_action_apply_player_traits_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_pickup_filter:
        reinterpret_cast<s_action_set_pickup_filter_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_respawn_filter:
        reinterpret_cast<s_action_set_respawn_filter_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_fireteam_respawn_filter:
        reinterpret_cast<s_action_set_fireteam_respawn_filter_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_progress_bar:
        reinterpret_cast<s_action_set_progress_bar_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_post_message:
        reinterpret_cast<s_action_hud_post_message_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_timer_set_rate:
        reinterpret_cast<s_action_timer_set_rate_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_print_variable:
        reinterpret_cast<s_action_print_variable_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_get_player_holding_object:
        reinterpret_cast<s_action_get_player_holding_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_for_each:
        reinterpret_cast<s_action_for_each_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_end_round:
        reinterpret_cast<s_action_end_round_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_boundary_set_visible:
        reinterpret_cast<s_action_boundary_set_visible_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_destroy:
        reinterpret_cast<s_action_object_destroy_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_set_invincibility:
        reinterpret_cast<s_action_object_set_invincibility_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_random:
        reinterpret_cast<s_action_random_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_break_into_debugger:
        reinterpret_cast<s_action_break_into_debugger_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_get_orientation:
        reinterpret_cast<s_action_object_get_orientation_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_get_velocity:
        reinterpret_cast<s_action_object_get_velocity_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_death_get_killing_player:
        reinterpret_cast<s_action_player_death_get_killing_player_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_death_get_damage_type:
        reinterpret_cast<s_action_player_death_get_damage_type_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_death_get_special_type:
        reinterpret_cast<s_action_player_death_get_special_type_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_debugging_enable_tracing:
        reinterpret_cast<s_action_debugging_enable_tracing_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_attach:
        reinterpret_cast<s_action_object_attach_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_detach:
        reinterpret_cast<s_action_object_detach_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_place:
        reinterpret_cast<s_action_player_get_place_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_team_get_place:
        reinterpret_cast<s_action_team_get_place_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_killing_spree_count:
        reinterpret_cast<s_action_player_get_killing_spree_count_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_adjust_money:
        reinterpret_cast<s_action_player_adjust_money_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_enable_purchases:
        reinterpret_cast<s_action_player_enable_purchases_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_vehicle:
        reinterpret_cast<s_action_player_get_vehicle_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_vehicle:
        reinterpret_cast<s_action_player_set_vehicle_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_unit:
        reinterpret_cast<s_action_player_set_unit_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_timer_reset:
        reinterpret_cast<s_action_timer_reset_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_weapon_set_pickup_priority:
        reinterpret_cast<s_action_weapon_set_pickup_priority_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_bounce:
        reinterpret_cast<s_action_object_bounce_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_widget_set_text:
        reinterpret_cast<s_action_hud_widget_set_text_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_widget_set_value:
        reinterpret_cast<s_action_hud_widget_set_value_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_widget_set_meter:
        reinterpret_cast<s_action_hud_widget_set_meter_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_widget_set_icon:
        reinterpret_cast<s_action_hud_widget_set_icon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_hud_widget_set_visibility:
        reinterpret_cast<s_action_hud_widget_set_visibility_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_play_sound:
        reinterpret_cast<s_action_play_sound_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_set_scale:
        reinterpret_cast<s_action_object_set_scale_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_navpoint_set_text:
        reinterpret_cast<s_action_navpoint_set_text_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_get_shield:
        reinterpret_cast<s_action_object_get_shield_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_get_health:
        reinterpret_cast<s_action_object_get_health_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_objective:
        reinterpret_cast<s_action_player_set_objective_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_objective_allegiance:
        reinterpret_cast<s_action_player_set_objective_allegiance_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_objective_allegiance_icon:
        reinterpret_cast<s_action_player_set_objective_allegiance_icon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_team_set_coop_spawning:
        reinterpret_cast<s_action_team_set_coop_spawning_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_team_set_primary_respawn_object:
        reinterpret_cast<s_action_team_set_primary_respawn_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_primary_respawn_object:
        reinterpret_cast<s_action_player_set_primary_respawn_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_fireteam_index:
        reinterpret_cast<s_action_player_get_fireteam_index_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_fireteam_index:
        reinterpret_cast<s_action_player_set_fireteam_index_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_adjust_shield:
        reinterpret_cast<s_action_object_adjust_shield_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_adjust_health:
        reinterpret_cast<s_action_object_adjust_health_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_get_distance:
        reinterpret_cast<s_action_object_get_distance_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_adjust_maximum_shield:
        reinterpret_cast<s_action_object_adjust_maximum_shield_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_adjust_maximum_health:
        reinterpret_cast<s_action_object_adjust_maximum_health_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_requisition_palette:
        reinterpret_cast<s_action_player_set_requisition_palette_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_set_power:
        reinterpret_cast<s_action_device_set_power_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_get_power:
        reinterpret_cast<s_action_device_get_power_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_set_position:
        reinterpret_cast<s_action_device_set_position_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_get_position:
        reinterpret_cast<s_action_device_get_position_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_adjust_grenades:
        reinterpret_cast<s_action_adjust_grenades_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_submit_incident:
        reinterpret_cast<s_action_submit_incident_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_submit_incident_with_custom_value:
        reinterpret_cast<s_action_submit_incident_with_custom_value_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_loadout_palette:
        reinterpret_cast<s_action_set_loadout_palette_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_set_position_track:
        reinterpret_cast<s_action_device_set_position_track_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_animate_position:
        reinterpret_cast<s_action_device_animate_position_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_device_set_position_immediate:
        reinterpret_cast<s_action_device_set_position_immediate_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_saved_film_insert_marker:
        reinterpret_cast<s_action_saved_film_insert_marker_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_respawn_zone_enable:
        reinterpret_cast<s_action_respawn_zone_enable_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_weapon:
        reinterpret_cast<s_action_player_get_weapon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_equipment:
        reinterpret_cast<s_action_player_get_equipment_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_set_never_garbage:
        reinterpret_cast<s_action_object_set_never_garbage_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_get_target_object:
        reinterpret_cast<s_action_player_get_target_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_create_tunnel:
        reinterpret_cast<s_action_create_tunnel_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_debug_force_player_view_count:
        reinterpret_cast<s_action_debug_force_player_view_count_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_pick_up_weapon:
        reinterpret_cast<s_action_player_pick_up_weapon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_player_set_coop_spawning:
        reinterpret_cast<s_action_player_set_coop_spawning_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_set_orientation:
        reinterpret_cast<s_action_object_set_orientation_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_object_face_object:
        reinterpret_cast<s_action_object_face_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_biped_give_weapon:
        reinterpret_cast<s_action_biped_give_weapon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_biped_drop_weapon:
        reinterpret_cast<s_action_biped_drop_weapon_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_set_scenario_interpolator_state:
        reinterpret_cast<s_action_set_scenario_interpolator_state_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_get_random_object:
        reinterpret_cast<s_action_get_random_object_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_game_grief_record_custom_penalty:
        reinterpret_cast<s_action_game_grief_record_custom_penalty_parameters const *>(m_parameters)->execute();
        break;
    case _action_type_boundary_set_player_color:
        reinterpret_cast<s_action_boundary_set_player_color_parameters const *>(m_parameters)->execute();
        break;
        }
    }
}

void c_action::encode(c_bitstream * packet) const
{
    packet->write_enum("action-type", m_action_type);
    if (!is_empty())
    {
        switch (m_action_type)
        {
    case _action_type_set_score:
        reinterpret_cast<s_action_set_score_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_create_object:
        reinterpret_cast<s_action_create_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_delete_object:
        reinterpret_cast<s_action_delete_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_visible:
        reinterpret_cast<s_action_navpoint_set_visible_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_icon:
        reinterpret_cast<s_action_navpoint_set_icon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_priority:
        reinterpret_cast<s_action_navpoint_set_priority_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_timer:
        reinterpret_cast<s_action_navpoint_set_timer_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_visible_range:
        reinterpret_cast<s_action_navpoint_set_visible_range_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set:
        reinterpret_cast<s_action_set_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_boundary:
        reinterpret_cast<s_action_set_boundary_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_apply_player_traits:
        reinterpret_cast<s_action_apply_player_traits_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_pickup_filter:
        reinterpret_cast<s_action_set_pickup_filter_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_respawn_filter:
        reinterpret_cast<s_action_set_respawn_filter_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_fireteam_respawn_filter:
        reinterpret_cast<s_action_set_fireteam_respawn_filter_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_progress_bar:
        reinterpret_cast<s_action_set_progress_bar_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_post_message:
        reinterpret_cast<s_action_hud_post_message_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_timer_set_rate:
        reinterpret_cast<s_action_timer_set_rate_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_print_variable:
        reinterpret_cast<s_action_print_variable_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_get_player_holding_object:
        reinterpret_cast<s_action_get_player_holding_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_for_each:
        reinterpret_cast<s_action_for_each_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_end_round:
        reinterpret_cast<s_action_end_round_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_boundary_set_visible:
        reinterpret_cast<s_action_boundary_set_visible_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_destroy:
        reinterpret_cast<s_action_object_destroy_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_set_invincibility:
        reinterpret_cast<s_action_object_set_invincibility_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_random:
        reinterpret_cast<s_action_random_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_break_into_debugger:
        reinterpret_cast<s_action_break_into_debugger_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_get_orientation:
        reinterpret_cast<s_action_object_get_orientation_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_get_velocity:
        reinterpret_cast<s_action_object_get_velocity_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_death_get_killing_player:
        reinterpret_cast<s_action_player_death_get_killing_player_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_death_get_damage_type:
        reinterpret_cast<s_action_player_death_get_damage_type_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_death_get_special_type:
        reinterpret_cast<s_action_player_death_get_special_type_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_debugging_enable_tracing:
        reinterpret_cast<s_action_debugging_enable_tracing_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_attach:
        reinterpret_cast<s_action_object_attach_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_detach:
        reinterpret_cast<s_action_object_detach_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_place:
        reinterpret_cast<s_action_player_get_place_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_team_get_place:
        reinterpret_cast<s_action_team_get_place_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_killing_spree_count:
        reinterpret_cast<s_action_player_get_killing_spree_count_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_adjust_money:
        reinterpret_cast<s_action_player_adjust_money_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_enable_purchases:
        reinterpret_cast<s_action_player_enable_purchases_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_vehicle:
        reinterpret_cast<s_action_player_get_vehicle_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_vehicle:
        reinterpret_cast<s_action_player_set_vehicle_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_unit:
        reinterpret_cast<s_action_player_set_unit_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_timer_reset:
        reinterpret_cast<s_action_timer_reset_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_weapon_set_pickup_priority:
        reinterpret_cast<s_action_weapon_set_pickup_priority_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_bounce:
        reinterpret_cast<s_action_object_bounce_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_widget_set_text:
        reinterpret_cast<s_action_hud_widget_set_text_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_widget_set_value:
        reinterpret_cast<s_action_hud_widget_set_value_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_widget_set_meter:
        reinterpret_cast<s_action_hud_widget_set_meter_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_widget_set_icon:
        reinterpret_cast<s_action_hud_widget_set_icon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_hud_widget_set_visibility:
        reinterpret_cast<s_action_hud_widget_set_visibility_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_play_sound:
        reinterpret_cast<s_action_play_sound_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_set_scale:
        reinterpret_cast<s_action_object_set_scale_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_navpoint_set_text:
        reinterpret_cast<s_action_navpoint_set_text_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_get_shield:
        reinterpret_cast<s_action_object_get_shield_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_get_health:
        reinterpret_cast<s_action_object_get_health_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_objective:
        reinterpret_cast<s_action_player_set_objective_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_objective_allegiance:
        reinterpret_cast<s_action_player_set_objective_allegiance_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_objective_allegiance_icon:
        reinterpret_cast<s_action_player_set_objective_allegiance_icon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_team_set_coop_spawning:
        reinterpret_cast<s_action_team_set_coop_spawning_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_team_set_primary_respawn_object:
        reinterpret_cast<s_action_team_set_primary_respawn_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_primary_respawn_object:
        reinterpret_cast<s_action_player_set_primary_respawn_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_fireteam_index:
        reinterpret_cast<s_action_player_get_fireteam_index_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_fireteam_index:
        reinterpret_cast<s_action_player_set_fireteam_index_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_adjust_shield:
        reinterpret_cast<s_action_object_adjust_shield_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_adjust_health:
        reinterpret_cast<s_action_object_adjust_health_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_get_distance:
        reinterpret_cast<s_action_object_get_distance_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_adjust_maximum_shield:
        reinterpret_cast<s_action_object_adjust_maximum_shield_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_adjust_maximum_health:
        reinterpret_cast<s_action_object_adjust_maximum_health_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_requisition_palette:
        reinterpret_cast<s_action_player_set_requisition_palette_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_set_power:
        reinterpret_cast<s_action_device_set_power_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_get_power:
        reinterpret_cast<s_action_device_get_power_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_set_position:
        reinterpret_cast<s_action_device_set_position_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_get_position:
        reinterpret_cast<s_action_device_get_position_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_adjust_grenades:
        reinterpret_cast<s_action_adjust_grenades_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_submit_incident:
        reinterpret_cast<s_action_submit_incident_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_submit_incident_with_custom_value:
        reinterpret_cast<s_action_submit_incident_with_custom_value_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_loadout_palette:
        reinterpret_cast<s_action_set_loadout_palette_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_set_position_track:
        reinterpret_cast<s_action_device_set_position_track_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_animate_position:
        reinterpret_cast<s_action_device_animate_position_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_device_set_position_immediate:
        reinterpret_cast<s_action_device_set_position_immediate_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_saved_film_insert_marker:
        reinterpret_cast<s_action_saved_film_insert_marker_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_respawn_zone_enable:
        reinterpret_cast<s_action_respawn_zone_enable_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_weapon:
        reinterpret_cast<s_action_player_get_weapon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_equipment:
        reinterpret_cast<s_action_player_get_equipment_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_set_never_garbage:
        reinterpret_cast<s_action_object_set_never_garbage_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_get_target_object:
        reinterpret_cast<s_action_player_get_target_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_create_tunnel:
        reinterpret_cast<s_action_create_tunnel_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_debug_force_player_view_count:
        reinterpret_cast<s_action_debug_force_player_view_count_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_pick_up_weapon:
        reinterpret_cast<s_action_player_pick_up_weapon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_player_set_coop_spawning:
        reinterpret_cast<s_action_player_set_coop_spawning_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_set_orientation:
        reinterpret_cast<s_action_object_set_orientation_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_object_face_object:
        reinterpret_cast<s_action_object_face_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_biped_give_weapon:
        reinterpret_cast<s_action_biped_give_weapon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_biped_drop_weapon:
        reinterpret_cast<s_action_biped_drop_weapon_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_set_scenario_interpolator_state:
        reinterpret_cast<s_action_set_scenario_interpolator_state_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_get_random_object:
        reinterpret_cast<s_action_get_random_object_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_game_grief_record_custom_penalty:
        reinterpret_cast<s_action_game_grief_record_custom_penalty_parameters const *>(m_parameters)->encode(packet);
        break;
    case _action_type_boundary_set_player_color:
        reinterpret_cast<s_action_boundary_set_player_color_parameters const *>(m_parameters)->encode(packet);
        break;
        }
    }
}

bool c_action::is_empty(void) const
{
    return m_action_type == _action_type_none;
}

void c_action::decode(c_bitstream * packet)
{
    packet->read_enum("action-type", &m_action_type);
    if (is_empty())
    {
        memset(m_parameters, 0, sizeof(m_parameters));
    }
    else
    {
        switch (m_action_type)
        {
    case _action_type_set_score:
        reinterpret_cast<s_action_set_score_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_create_object:
        reinterpret_cast<s_action_create_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_delete_object:
        reinterpret_cast<s_action_delete_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_visible:
        reinterpret_cast<s_action_navpoint_set_visible_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_icon:
        reinterpret_cast<s_action_navpoint_set_icon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_priority:
        reinterpret_cast<s_action_navpoint_set_priority_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_timer:
        reinterpret_cast<s_action_navpoint_set_timer_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_visible_range:
        reinterpret_cast<s_action_navpoint_set_visible_range_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set:
        reinterpret_cast<s_action_set_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_boundary:
        reinterpret_cast<s_action_set_boundary_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_apply_player_traits:
        reinterpret_cast<s_action_apply_player_traits_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_pickup_filter:
        reinterpret_cast<s_action_set_pickup_filter_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_respawn_filter:
        reinterpret_cast<s_action_set_respawn_filter_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_fireteam_respawn_filter:
        reinterpret_cast<s_action_set_fireteam_respawn_filter_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_progress_bar:
        reinterpret_cast<s_action_set_progress_bar_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_post_message:
        reinterpret_cast<s_action_hud_post_message_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_timer_set_rate:
        reinterpret_cast<s_action_timer_set_rate_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_print_variable:
        reinterpret_cast<s_action_print_variable_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_get_player_holding_object:
        reinterpret_cast<s_action_get_player_holding_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_for_each:
        reinterpret_cast<s_action_for_each_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_end_round:
        reinterpret_cast<s_action_end_round_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_boundary_set_visible:
        reinterpret_cast<s_action_boundary_set_visible_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_destroy:
        reinterpret_cast<s_action_object_destroy_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_set_invincibility:
        reinterpret_cast<s_action_object_set_invincibility_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_random:
        reinterpret_cast<s_action_random_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_break_into_debugger:
        reinterpret_cast<s_action_break_into_debugger_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_get_orientation:
        reinterpret_cast<s_action_object_get_orientation_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_get_velocity:
        reinterpret_cast<s_action_object_get_velocity_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_death_get_killing_player:
        reinterpret_cast<s_action_player_death_get_killing_player_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_death_get_damage_type:
        reinterpret_cast<s_action_player_death_get_damage_type_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_death_get_special_type:
        reinterpret_cast<s_action_player_death_get_special_type_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_debugging_enable_tracing:
        reinterpret_cast<s_action_debugging_enable_tracing_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_attach:
        reinterpret_cast<s_action_object_attach_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_detach:
        reinterpret_cast<s_action_object_detach_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_place:
        reinterpret_cast<s_action_player_get_place_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_team_get_place:
        reinterpret_cast<s_action_team_get_place_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_killing_spree_count:
        reinterpret_cast<s_action_player_get_killing_spree_count_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_adjust_money:
        reinterpret_cast<s_action_player_adjust_money_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_enable_purchases:
        reinterpret_cast<s_action_player_enable_purchases_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_vehicle:
        reinterpret_cast<s_action_player_get_vehicle_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_vehicle:
        reinterpret_cast<s_action_player_set_vehicle_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_unit:
        reinterpret_cast<s_action_player_set_unit_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_timer_reset:
        reinterpret_cast<s_action_timer_reset_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_weapon_set_pickup_priority:
        reinterpret_cast<s_action_weapon_set_pickup_priority_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_bounce:
        reinterpret_cast<s_action_object_bounce_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_widget_set_text:
        reinterpret_cast<s_action_hud_widget_set_text_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_widget_set_value:
        reinterpret_cast<s_action_hud_widget_set_value_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_widget_set_meter:
        reinterpret_cast<s_action_hud_widget_set_meter_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_widget_set_icon:
        reinterpret_cast<s_action_hud_widget_set_icon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_hud_widget_set_visibility:
        reinterpret_cast<s_action_hud_widget_set_visibility_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_play_sound:
        reinterpret_cast<s_action_play_sound_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_set_scale:
        reinterpret_cast<s_action_object_set_scale_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_navpoint_set_text:
        reinterpret_cast<s_action_navpoint_set_text_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_get_shield:
        reinterpret_cast<s_action_object_get_shield_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_get_health:
        reinterpret_cast<s_action_object_get_health_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_objective:
        reinterpret_cast<s_action_player_set_objective_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_objective_allegiance:
        reinterpret_cast<s_action_player_set_objective_allegiance_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_objective_allegiance_icon:
        reinterpret_cast<s_action_player_set_objective_allegiance_icon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_team_set_coop_spawning:
        reinterpret_cast<s_action_team_set_coop_spawning_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_team_set_primary_respawn_object:
        reinterpret_cast<s_action_team_set_primary_respawn_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_primary_respawn_object:
        reinterpret_cast<s_action_player_set_primary_respawn_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_fireteam_index:
        reinterpret_cast<s_action_player_get_fireteam_index_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_fireteam_index:
        reinterpret_cast<s_action_player_set_fireteam_index_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_adjust_shield:
        reinterpret_cast<s_action_object_adjust_shield_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_adjust_health:
        reinterpret_cast<s_action_object_adjust_health_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_get_distance:
        reinterpret_cast<s_action_object_get_distance_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_adjust_maximum_shield:
        reinterpret_cast<s_action_object_adjust_maximum_shield_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_adjust_maximum_health:
        reinterpret_cast<s_action_object_adjust_maximum_health_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_requisition_palette:
        reinterpret_cast<s_action_player_set_requisition_palette_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_set_power:
        reinterpret_cast<s_action_device_set_power_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_get_power:
        reinterpret_cast<s_action_device_get_power_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_set_position:
        reinterpret_cast<s_action_device_set_position_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_get_position:
        reinterpret_cast<s_action_device_get_position_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_adjust_grenades:
        reinterpret_cast<s_action_adjust_grenades_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_submit_incident:
        reinterpret_cast<s_action_submit_incident_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_submit_incident_with_custom_value:
        reinterpret_cast<s_action_submit_incident_with_custom_value_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_loadout_palette:
        reinterpret_cast<s_action_set_loadout_palette_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_set_position_track:
        reinterpret_cast<s_action_device_set_position_track_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_animate_position:
        reinterpret_cast<s_action_device_animate_position_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_device_set_position_immediate:
        reinterpret_cast<s_action_device_set_position_immediate_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_saved_film_insert_marker:
        reinterpret_cast<s_action_saved_film_insert_marker_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_respawn_zone_enable:
        reinterpret_cast<s_action_respawn_zone_enable_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_weapon:
        reinterpret_cast<s_action_player_get_weapon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_equipment:
        reinterpret_cast<s_action_player_get_equipment_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_set_never_garbage:
        reinterpret_cast<s_action_object_set_never_garbage_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_get_target_object:
        reinterpret_cast<s_action_player_get_target_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_create_tunnel:
        reinterpret_cast<s_action_create_tunnel_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_debug_force_player_view_count:
        reinterpret_cast<s_action_debug_force_player_view_count_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_pick_up_weapon:
        reinterpret_cast<s_action_player_pick_up_weapon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_player_set_coop_spawning:
        reinterpret_cast<s_action_player_set_coop_spawning_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_set_orientation:
        reinterpret_cast<s_action_object_set_orientation_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_object_face_object:
        reinterpret_cast<s_action_object_face_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_biped_give_weapon:
        reinterpret_cast<s_action_biped_give_weapon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_biped_drop_weapon:
        reinterpret_cast<s_action_biped_drop_weapon_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_set_scenario_interpolator_state:
        reinterpret_cast<s_action_set_scenario_interpolator_state_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_get_random_object:
        reinterpret_cast<s_action_get_random_object_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_game_grief_record_custom_penalty:
        reinterpret_cast<s_action_game_grief_record_custom_penalty_parameters *>(m_parameters)->decode(packet);
        break;
    case _action_type_boundary_set_player_color:
        reinterpret_cast<s_action_boundary_set_player_color_parameters *>(m_parameters)->decode(packet);
        break;
        }
    }
}

void s_team_or_player_target::encode(c_bitstream * packet) const
{
    packet->write_enum("target", type);
    if (type == _action_team_or_player_target_player)
    {
        player.encode(packet);
    }
    else if (type == _action_team_or_player_target_team)
    {
        team.encode(packet);
    }
}

void s_team_or_player_target::decode(c_bitstream * packet)
{
    packet->read_enum("target", &type);
    if (type == _action_team_or_player_target_player)
    {
        player.decode(packet);
    }
    else if (type == _action_team_or_player_target_team)
    {
        team.decode(packet);
    }
}

void s_object_offset::initialize(void)
{
    memset(this, 0, sizeof(*this));
}

void s_object_offset::get_offset_relative_to_forward_and_up(vector3d const * forward_axis, vector3d const * up_axis, vector3d * offset) const
{
    matrix3x3 rotation;
    set_real_vector3d(offset, forward * k_object_offset_scale, left * k_object_offset_scale, up * k_object_offset_scale);
    matrix3x3_from_forward_and_up(&rotation, forward_axis, up_axis);
    matrix3x3_transform_vector(&rotation, offset, offset);
}

void s_object_offset::encode(c_bitstream * packet) const
{
    packet->write_raw_data("offset", this, sizeof(*this) * CHAR_BITS);
}

void s_object_offset::decode(c_bitstream * packet)
{
    packet->read_raw_data("offset", this, sizeof(*this) * CHAR_BITS);
}

void s_action_set_score_parameters::encode(c_bitstream * packet) const
{
    target.encode(packet);
    packet->write_enum("operation", operation);
    value.encode(packet);
}

void s_action_set_score_parameters::decode(c_bitstream * packet)
{
    target.decode(packet);
    packet->read_enum("operation", &operation);
    value.decode(packet);
}

void s_action_create_object_parameters::encode(c_bitstream * packet) const
{
    object_type.encode(packet);
    result.encode(packet);
    location.encode(packet);
    packet->write_index<k_maximum_object_filters>("filter-index", filter_index);
    packet->write_flags("flags", flags);
    offset.encode(packet);
    packet->write_index<k_maximum_megalo_string_ids>("variant-name-index", variant_name_index);
}

void s_action_create_object_parameters::decode(c_bitstream * packet)
{
    object_type.decode(packet);
    result.decode(packet);
    location.decode(packet);
    filter_index = static_cast<unsigned char>(packet->read_index<k_maximum_object_filters>("filter-index"));
    packet->read_flags("flags", &flags);
    offset.decode(packet);
    variant_name_index = static_cast<unsigned char>(packet->read_index<k_maximum_megalo_string_ids>("variant-name-index"));
}

void s_action_delete_object_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
}

void s_action_delete_object_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
}

void s_action_navpoint_set_visible_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    visibility_filter.encode(packet);
}

void s_action_navpoint_set_visible_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    visibility_filter.decode(packet);
}

void s_action_navpoint_set_icon_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_enum("navpoint-icon", icon);
    if (icon == k_first_territory_navpoint_icon_type)
    {
        territory_index.encode(packet);
    }
}

void s_action_navpoint_set_icon_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    packet->read_enum("navpoint-icon", &icon);
    if (icon == k_first_territory_navpoint_icon_type)
    {
        territory_index.decode(packet);
    }
    else
    {
        territory_index.initialize();
    }
}

void s_action_navpoint_set_priority_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_enum("priority", priority);
}

void s_action_navpoint_set_priority_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    packet->read_enum("priority", &priority);
}

void s_action_navpoint_set_timer_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    if (object.is_player_reference())
    {
        packet->write_index<s_player_variable_traits::k_maximum_timer_variables>("timer-index-player", timer_index);
    }
    else
    {
        packet->write_index<s_object_variable_traits::k_maximum_timer_variables>("timer-index-object", timer_index);
    }
}

void s_action_navpoint_set_timer_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    if (object.is_player_reference())
    {
        timer_index = static_cast<char>(packet->read_index<s_player_variable_traits::k_maximum_timer_variables>("timer-index-player"));
    }
    else
    {
        timer_index = static_cast<char>(packet->read_index<s_object_variable_traits::k_maximum_timer_variables>("timer-index-object"));
    }
}

void s_action_navpoint_set_visible_range_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    minimum_range.encode(packet);
    maximum_range.encode(packet);
}

void s_action_navpoint_set_visible_range_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    minimum_range.decode(packet);
    maximum_range.decode(packet);
}

void s_action_set_parameters::encode(c_bitstream * packet) const
{
    result.encode(packet);
    parameter.encode(packet);
    packet->write_enum("operation", operation);
}

void s_action_set_parameters::decode(c_bitstream * packet)
{
    result.decode(packet);
    parameter.decode(packet);
    packet->read_enum("operation", &operation);
}

void s_action_set_boundary_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_enum("shape", shape);
    switch (shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
        width_or_radius.encode(packet);
        break;
    case _multiplayer_object_boundary_shape_cylinder:
        width_or_radius.encode(packet);
        positive_height.encode(packet);
        negative_height.encode(packet);
        break;
    case _multiplayer_object_boundary_shape_box:
        width_or_radius.encode(packet);
        box_length.encode(packet);
        positive_height.encode(packet);
        negative_height.encode(packet);
        break;
    }
}

void s_action_set_boundary_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    packet->read_enum("shape", &shape);
    switch (shape)
    {
    case _multiplayer_object_boundary_shape_sphere:
        width_or_radius.decode(packet);
        break;
    case _multiplayer_object_boundary_shape_cylinder:
        width_or_radius.decode(packet);
        positive_height.decode(packet);
        negative_height.decode(packet);
        break;
    case _multiplayer_object_boundary_shape_box:
        width_or_radius.decode(packet);
        box_length.decode(packet);
        positive_height.decode(packet);
        negative_height.decode(packet);
        break;
    }
}

void s_action_apply_player_traits_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_integer("player-trait-index", player_trait_index, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_player_traits));
}

void s_action_apply_player_traits_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    player_trait_index = packet->read_integer("player-trait-index", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_player_traits));
}

void s_action_set_pickup_filter_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    pickup_filter.encode(packet);
}

void s_action_set_pickup_filter_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    pickup_filter.decode(packet);
}

void s_action_set_respawn_filter_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    respawn_filter.encode(packet);
}

void s_action_set_respawn_filter_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    respawn_filter.decode(packet);
}

void s_action_set_fireteam_respawn_filter_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_flags("fireteam-filter", fireteam_filter);
}

void s_action_set_fireteam_respawn_filter_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    packet->read_flags("fireteam-filter", &fireteam_filter);
}

void s_action_set_progress_bar_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    visibility_filter.encode(packet);
    packet->write_index<s_object_variable_traits::k_maximum_timer_variables>("timer-index", timer_index);
}

void s_action_set_progress_bar_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    visibility_filter.decode(packet);
    timer_index = static_cast<char>(packet->read_index<s_object_variable_traits::k_maximum_timer_variables>("timer-index"));
}

void s_action_hud_post_message_parameters::encode(c_bitstream * packet) const
{
    target.encode(packet);
    packet->write_index<k_number_of_megalo_sounds>("sound-index", sound_index);
    message.encode(packet);
}

void s_action_hud_post_message_parameters::decode(c_bitstream * packet)
{
    target.decode(packet);
    sound_index = static_cast<unsigned char>(packet->read_index<k_number_of_megalo_sounds>("sound-index"));
    message.decode(packet);
}

void s_action_timer_set_rate_parameters::encode(c_bitstream * packet) const
{
    timer.encode(packet);
    packet->write_enum("timer-rate", rate);
}

void s_action_timer_set_rate_parameters::decode(c_bitstream * packet)
{
    timer.decode(packet);
    packet->read_enum("timer-rate", &rate);
}

void s_action_print_variable_parameters::encode(c_bitstream * packet) const
{
    message.encode(packet);
}

void s_action_print_variable_parameters::decode(c_bitstream * packet)
{
    message.decode(packet);
}

void s_action_get_player_holding_object_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    result.encode(packet);
}

void s_action_get_player_holding_object_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    result.decode(packet);
}

void s_action_for_each_parameters::encode(c_bitstream * packet) const
{
    packet->write_integer("trigger-index", trigger_index, BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_triggers));
}

void s_action_for_each_parameters::decode(c_bitstream * packet)
{
    trigger_index = packet->read_integer("trigger-index", BITSTREAM_BIT_COUNT_FOR_MAX(k_maximum_triggers));
}

void s_action_end_round_parameters::encode(c_bitstream * packet) const
{
}

void s_action_end_round_parameters::decode(c_bitstream * packet)
{
}

void s_action_boundary_set_visible_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    visibility_filter.encode(packet);
}

void s_action_boundary_set_visible_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    visibility_filter.decode(packet);
}

void s_action_object_destroy_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_bool("no-statistics", no_statistics);
}

void s_action_object_destroy_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    no_statistics = packet->read_bool("no-statistics");
}

void s_action_object_set_invincibility_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    invincible.encode(packet);
}

void s_action_object_set_invincibility_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    invincible.decode(packet);
}

void s_action_random_parameters::encode(c_bitstream * packet) const
{
    range.encode(packet);
    result.encode(packet);
}

void s_action_random_parameters::decode(c_bitstream * packet)
{
    range.decode(packet);
    result.decode(packet);
}

void s_action_break_into_debugger_parameters::encode(c_bitstream * packet) const
{
}

void s_action_break_into_debugger_parameters::decode(c_bitstream * packet)
{
}

void s_action_object_get_orientation_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    result.encode(packet);
}

void s_action_object_get_orientation_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    result.decode(packet);
}

void s_action_object_get_velocity_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    result.encode(packet);
}

void s_action_object_get_velocity_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    result.decode(packet);
}

void s_action_player_death_get_killing_player_parameters::encode(c_bitstream * packet) const
{
    dead_player.encode(packet);
    result.encode(packet);
}

void s_action_player_death_get_killing_player_parameters::decode(c_bitstream * packet)
{
    dead_player.decode(packet);
    result.decode(packet);
}

void s_action_player_death_get_damage_type_parameters::encode(c_bitstream * packet) const
{
    dead_player.encode(packet);
    result.encode(packet);
}

void s_action_player_death_get_damage_type_parameters::decode(c_bitstream * packet)
{
    dead_player.decode(packet);
    result.decode(packet);
}

void s_action_player_death_get_special_type_parameters::encode(c_bitstream * packet) const
{
    dead_player.encode(packet);
    result.encode(packet);
}

void s_action_player_death_get_special_type_parameters::decode(c_bitstream * packet)
{
    dead_player.decode(packet);
    result.decode(packet);
}

void s_action_debugging_enable_tracing_parameters::encode(c_bitstream * packet) const
{
    packet->write_bool("tracing-enabled", tracing_enabled);
}

void s_action_debugging_enable_tracing_parameters::decode(c_bitstream * packet)
{
    tracing_enabled = packet->read_bool("tracing-enabled");
}

void s_action_object_attach_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    parent_object.encode(packet);
    offset.encode(packet);
    packet->write_bool("absolute_orientation", absolute_orientation);
}

void s_action_object_attach_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    parent_object.decode(packet);
    offset.decode(packet);
    absolute_orientation = packet->read_bool("absolute_orientation");
}

void s_action_object_detach_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
}

void s_action_object_detach_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
}

void s_action_player_get_place_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_place_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_team_get_place_parameters::encode(c_bitstream * packet) const
{
    team.encode(packet);
    result.encode(packet);
}

void s_action_team_get_place_parameters::decode(c_bitstream * packet)
{
    team.decode(packet);
    result.decode(packet);
}

void s_action_player_get_killing_spree_count_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_killing_spree_count_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_player_adjust_money_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_enum("math-operation", operation);
    value.encode(packet);
}

void s_action_player_adjust_money_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    packet->read_enum("math-operation", &operation);
    value.decode(packet);
}

void s_action_player_enable_purchases_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    enabled.encode(packet);
    packet->write_flags("mode", modes);
}

void s_action_player_enable_purchases_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    enabled.decode(packet);
    packet->read_flags("mode", &modes);
}

void s_action_player_get_vehicle_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_vehicle_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_player_set_vehicle_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    vehicle.encode(packet);
}

void s_action_player_set_vehicle_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    vehicle.decode(packet);
}

void s_action_player_set_unit_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    unit.encode(packet);
}

void s_action_player_set_unit_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    unit.decode(packet);
}

void s_action_timer_reset_parameters::encode(c_bitstream * packet) const
{
    timer.encode(packet);
}

void s_action_timer_reset_parameters::decode(c_bitstream * packet)
{
    timer.decode(packet);
}

void s_action_weapon_set_pickup_priority_parameters::encode(c_bitstream * packet) const
{
    weapon.encode(packet);
    packet->write_enum("weapon-pickup-priority", priority);
}

void s_action_weapon_set_pickup_priority_parameters::decode(c_bitstream * packet)
{
    weapon.decode(packet);
    packet->read_enum("weapon-pickup-priority", &priority);
}

void s_action_object_bounce_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
}

void s_action_object_bounce_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
}

void s_action_hud_widget_base::encode(c_bitstream * packet) const
{
    packet->write_index<k_maximum_hud_widgets>("widget-index", widget_index);
}

void s_action_hud_widget_base::decode(c_bitstream * packet)
{
    widget_index = packet->read_index<k_maximum_hud_widgets>("widget-index");
}

void s_action_hud_widget_text_base::encode(c_bitstream * packet) const
{
    s_action_hud_widget_base::encode(packet);
    text.encode(packet);
}

void s_action_hud_widget_text_base::decode(c_bitstream * packet)
{
    s_action_hud_widget_base::decode(packet);
    text.decode(packet);
}

void s_action_hud_widget_set_meter_parameters::encode(c_bitstream * packet) const
{
    s_action_hud_widget_base::encode(packet);
    input.encode(packet);
}

void s_action_hud_widget_set_meter_parameters::decode(c_bitstream * packet)
{
    s_action_hud_widget_base::decode(packet);
    input.decode(packet);
}

void s_action_hud_widget_set_icon_parameters::encode(c_bitstream * packet) const
{
    s_action_hud_widget_base::encode(packet);
    packet->write_index<k_maximum_hud_widget_icons>("icon-index", icon_index);
}

void s_action_hud_widget_set_icon_parameters::decode(c_bitstream * packet)
{
    s_action_hud_widget_base::decode(packet);
    icon_index = packet->read_index<k_maximum_hud_widget_icons>("icon-index");
}

void s_action_hud_widget_set_visibility_parameters::encode(c_bitstream * packet) const
{
    s_action_hud_widget_base::encode(packet);
    player.encode(packet);
    packet->write_bool("visible", visible);
}

void s_action_hud_widget_set_visibility_parameters::decode(c_bitstream * packet)
{
    s_action_hud_widget_base::decode(packet);
    player.decode(packet);
    visible = packet->read_bool("visible");
}

void s_action_play_sound_parameters::encode(c_bitstream * packet) const
{
    packet->write_index<k_number_of_megalo_sounds>("sound-index", sound_index);
    packet->write_bool("immediate", immediate);
    target.encode(packet);
}

void s_action_play_sound_parameters::decode(c_bitstream * packet)
{
    sound_index = static_cast<char>(packet->read_index<k_number_of_megalo_sounds>("sound-index"));
    immediate = packet->read_bool("immediate");
    target.decode(packet);
}

void s_action_object_set_scale_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    scale.encode(packet);
}

void s_action_object_set_scale_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    scale.decode(packet);
}

void s_action_navpoint_set_text_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    text.encode(packet);
}

void s_action_navpoint_set_text_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    text.decode(packet);
}

void s_action_object_get_vitality_base::encode(c_bitstream * packet) const
{
    object.encode(packet);
    result.encode(packet);
}

void s_action_object_get_vitality_base::decode(c_bitstream * packet)
{
    object.decode(packet);
    result.decode(packet);
}

void s_action_player_set_objective_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    objective.encode(packet);
}

void s_action_player_set_objective_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    objective.decode(packet);
}

void s_action_player_set_objective_allegiance_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    allegiance.encode(packet);
}

void s_action_player_set_objective_allegiance_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    allegiance.decode(packet);
}

void s_action_player_set_objective_allegiance_icon_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_index<k_maximum_allegiance_icons>("icon-index", icon_index);
}

void s_action_player_set_objective_allegiance_icon_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    icon_index = packet->read_index<k_maximum_allegiance_icons>("icon-index");
}

void s_action_team_set_coop_spawning_parameters::encode(c_bitstream * packet) const
{
    team.encode(packet);
    packet->write_bool("enabled", enabled);
}

void s_action_team_set_coop_spawning_parameters::decode(c_bitstream * packet)
{
    team.decode(packet);
    enabled = packet->read_bool("enabled");
}

void s_action_team_set_primary_respawn_object_parameters::encode(c_bitstream * packet) const
{
    team.encode(packet);
    respawn_object.encode(packet);
}

void s_action_team_set_primary_respawn_object_parameters::decode(c_bitstream * packet)
{
    team.decode(packet);
    respawn_object.decode(packet);
}

void s_action_player_set_primary_respawn_object_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    respawn_object.encode(packet);
}

void s_action_player_set_primary_respawn_object_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    respawn_object.decode(packet);
}

void s_action_player_get_fireteam_index_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_fireteam_index_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_player_set_fireteam_index_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    fireteam_index.encode(packet);
}

void s_action_player_set_fireteam_index_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    fireteam_index.decode(packet);
}

void s_action_vitality_adjustment_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_enum("operation", operation);
    value.encode(packet);
}

void s_action_vitality_adjustment_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    packet->read_enum("operation", &operation);
    value.decode(packet);
}

void s_action_object_get_distance_parameters::encode(c_bitstream * packet) const
{
    from_object.encode(packet);
    to_object.encode(packet);
    result.encode(packet);
}

void s_action_object_get_distance_parameters::decode(c_bitstream * packet)
{
    from_object.decode(packet);
    to_object.decode(packet);
    result.decode(packet);
}

void s_action_player_set_requisition_palette_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_enum("new-palette", palette);
}

void s_action_player_set_requisition_palette_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    packet->read_enum("new-palette", &palette);
}

void s_action_device_set_power_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    power.encode(packet);
}

void s_action_device_set_power_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    power.decode(packet);
}

void s_action_device_get_power_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    result.encode(packet);
}

void s_action_device_get_power_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    result.decode(packet);
}

void s_action_device_set_position_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    position.encode(packet);
}

void s_action_device_set_position_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    position.decode(packet);
}

void s_action_device_get_position_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    result.encode(packet);
}

void s_action_device_get_position_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    result.decode(packet);
}

void s_action_adjust_grenades_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_enum("grenade-type", grenade_type);
    packet->write_enum("math_operation", operation);
    value.encode(packet);
}

void s_action_adjust_grenades_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    packet->read_enum("grenade-type", &grenade_type);
    packet->read_enum("math_operation", &operation);
    value.decode(packet);
}

void s_action_submit_incident_parameters::encode(c_bitstream * packet) const
{
    packet->write_index<k_maximum_megalo_incidents>("incident-id", incident_id);
    cause.encode(packet);
    effect.encode(packet);
}

void s_action_submit_incident_parameters::decode(c_bitstream * packet)
{
    incident_id = packet->read_index<k_maximum_megalo_incidents>("incident-id");
    cause.decode(packet);
    effect.decode(packet);
}

void s_action_submit_incident_with_custom_value_parameters::encode(c_bitstream * packet) const
{
    packet->write_index<k_maximum_megalo_incidents>("incident-id", incident_id);
    cause.encode(packet);
    effect.encode(packet);
    custom_value.encode(packet);
}

void s_action_submit_incident_with_custom_value_parameters::decode(c_bitstream * packet)
{
    incident_id = packet->read_index<k_maximum_megalo_incidents>("incident-id");
    cause.decode(packet);
    effect.decode(packet);
    custom_value.decode(packet);
}

void s_action_set_loadout_palette_parameters::encode(c_bitstream * packet) const
{
    target.encode(packet);
    packet->write_enum("loadout-palette-index", palette);
}

void s_action_set_loadout_palette_parameters::decode(c_bitstream * packet)
{
    target.decode(packet);
    packet->read_enum("loadout-palette-index", &palette);
}

void s_action_device_set_position_track_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    packet->write_index<k_maximum_megalo_string_ids>("animation-name-index", animation_name_index);
    position.encode(packet);
}

void s_action_device_set_position_track_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    animation_name_index = packet->read_index<k_maximum_megalo_string_ids>("animation-name-index");
    position.decode(packet);
}

void s_action_device_animate_position_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    position.encode(packet);
    duration.encode(packet);
    acceleration_time.encode(packet);
    deceleration_time.encode(packet);
}

void s_action_device_animate_position_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    position.decode(packet);
    duration.decode(packet);
    acceleration_time.decode(packet);
    deceleration_time.decode(packet);
}

void s_action_device_set_position_immediate_parameters::encode(c_bitstream * packet) const
{
    device.encode(packet);
    position.encode(packet);
}

void s_action_device_set_position_immediate_parameters::decode(c_bitstream * packet)
{
    device.decode(packet);
    position.decode(packet);
}

void s_action_saved_film_insert_marker_parameters::encode(c_bitstream * packet) const
{
    offset_seconds.encode(packet);
    label.encode(packet);
}

void s_action_saved_film_insert_marker_parameters::decode(c_bitstream * packet)
{
    offset_seconds.decode(packet);
    label.decode(packet);
}

void s_action_respawn_zone_enable_parameters::encode(c_bitstream * packet) const
{
    respawn_zone.encode(packet);
    enabled.encode(packet);
}

void s_action_respawn_zone_enable_parameters::decode(c_bitstream * packet)
{
    respawn_zone.decode(packet);
    enabled.decode(packet);
}

void s_action_player_get_weapon_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_bool("primary", primary);
    result.encode(packet);
}

void s_action_player_get_weapon_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    primary = packet->read_bool("primary");
    result.decode(packet);
}

void s_action_player_get_equipment_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_equipment_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_object_set_never_garbage_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    never_garbage.encode(packet);
}

void s_action_object_set_never_garbage_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    never_garbage.decode(packet);
}

void s_action_player_get_target_object_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    result.encode(packet);
}

void s_action_player_get_target_object_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    result.decode(packet);
}

void s_action_create_tunnel_parameters::encode(c_bitstream * packet) const
{
    start_object.encode(packet);
    end_object.encode(packet);
    object_type.encode(packet);
    radius.encode(packet);
    result.encode(packet);
}

void s_action_create_tunnel_parameters::decode(c_bitstream * packet)
{
    start_object.decode(packet);
    end_object.decode(packet);
    object_type.decode(packet);
    radius.decode(packet);
    result.decode(packet);
}

void s_action_debug_force_player_view_count_parameters::encode(c_bitstream * packet) const
{
    view_count.encode(packet);
}

void s_action_debug_force_player_view_count_parameters::decode(c_bitstream * packet)
{
    view_count.decode(packet);
}

void s_action_player_pick_up_weapon_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    weapon.encode(packet);
}

void s_action_player_pick_up_weapon_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    weapon.decode(packet);
}

void s_action_player_set_coop_spawning_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_bool("enabled", enabled);
}

void s_action_player_set_coop_spawning_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    enabled = packet->read_bool("enabled");
}

void s_action_object_set_orientation_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    source_object.encode(packet);
    packet->write_bool("absolute-orientation", absolute_orientation);
}

void s_action_object_set_orientation_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    source_object.decode(packet);
    absolute_orientation = packet->read_bool("absolute-orientation");
}

void s_action_object_face_object_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    target_object.encode(packet);
    offset.encode(packet);
}

void s_action_object_face_object_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    target_object.decode(packet);
    offset.decode(packet);
}

void s_action_biped_give_weapon_parameters::encode(c_bitstream * packet) const
{
    biped.encode(packet);
    weapon_type.encode(packet);
    packet->write_enum("mode", mode);
}

void s_action_biped_give_weapon_parameters::decode(c_bitstream * packet)
{
    biped.decode(packet);
    weapon_type.decode(packet);
    packet->read_enum("mode", &mode);
}

void s_action_biped_drop_weapon_parameters::encode(c_bitstream * packet) const
{
    biped.encode(packet);
    packet->write_bool("primary", primary);
    packet->write_bool("delete_on_drop", delete_on_drop);
}

void s_action_biped_drop_weapon_parameters::decode(c_bitstream * packet)
{
    biped.decode(packet);
    primary = packet->read_bool("primary");
    delete_on_drop = packet->read_bool("delete_on_drop");
}

void s_action_set_scenario_interpolator_state_parameters::encode(c_bitstream * packet) const
{
    interpolator_index.encode(packet);
    active.encode(packet);
}

void s_action_set_scenario_interpolator_state_parameters::decode(c_bitstream * packet)
{
    interpolator_index.decode(packet);
    active.decode(packet);
}

void s_action_get_random_object_parameters::encode(c_bitstream * packet) const
{
    excluded_object.encode(packet);
    result.encode(packet);
    packet->write_index<k_maximum_object_filters>("filter-index", filter_index);
}

void s_action_get_random_object_parameters::decode(c_bitstream * packet)
{
    excluded_object.decode(packet);
    result.decode(packet);
    filter_index = static_cast<unsigned char>(packet->read_index<k_maximum_object_filters>("filter-index"));
}

void s_action_game_grief_record_custom_penalty_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    penalty.encode(packet);
}

void s_action_game_grief_record_custom_penalty_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    penalty.decode(packet);
}

void s_action_boundary_set_player_color_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    if (object.is_player_reference())
    {
        packet->write_index<s_player_variable_traits::k_maximum_player_variables>("player-index-player", player_index);
    }
    else
    {
        packet->write_index<s_object_variable_traits::k_maximum_player_variables>("player-index-object", player_index);
    }
}

void s_action_boundary_set_player_color_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    if (object.is_player_reference())
    {
        player_index = static_cast<char>(packet->read_index<s_player_variable_traits::k_maximum_player_variables>("player-index-player"));
    }
    else
    {
        player_index = static_cast<char>(packet->read_index<s_object_variable_traits::k_maximum_player_variables>("player-index-object"));
    }
}

/* ---------- private code */
