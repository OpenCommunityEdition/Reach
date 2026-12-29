#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\incidents\\incident.cpp"

/* ---------- headers */

#include "omaha\game\incidents\incident.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\upload_debug.h"
#include "omaha\objects\objects.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_events.h"
#include "omaha\game\game_engine_notifications.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_grief.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\game\incidents\incident_handler.h"
#include "omaha\game\incidents\incident_response_definition.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_achievements.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\game\player_training.h"
#include "omaha\game\players.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\items\weapon_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\wrapped_arrays.h"
#define e_action_type e_motor_action_type
#include "omaha\motor\action_system.h"
#undef e_action_type
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\physics\character_physics.h"
#include "omaha\physics\character_physics_mode_melee.h"
#include "omaha\saved_games\game_state_procs.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char g_bug_now_on_next_kill_text[256];
bool g_assert_on_weak_damage_owner_code;
bool g_guardian_kills_awarded_to_most_damage;
t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_incident_globals_allocator> g_incident_globals_allocator;
__declspec(thread) s_incident_globals * incident_globals;

/* ---------- public code */

void __tls_set_g_incident_globals_allocator(void * new_address)
{
    incident_globals = static_cast<s_incident_globals *>(new_address);
}

bool incident_definition_identifier_compare(void const * a, void const * b, void const * context)
{
    s_active_incident_definition_identifier const * first = static_cast<s_active_incident_definition_identifier const *>(a);
    s_active_incident_definition_identifier const * second = static_cast<s_active_incident_definition_identifier const *>(b);
    return first->incident_name > second->incident_name;
}

void incident_initialize(void)
{
    incident_globals = static_cast<s_incident_globals *>(g_incident_globals_allocator.reserve_memory("incident globals", NULL, sizeof(s_incident_globals), 0));
    assert_tag_debug_untracked_jul_11_2011(312, incident_globals);
    zero_and_reconstruct(incident_globals);
}

void incident_dispose(void)
{
}

void incident_initialize_for_new_map(void)
{
    incident_globals->paused = false;
    incident_globals->incident_history_index = NONE;
    incident_globals->suppressed_incident_count = 0;
    incident_globals->queued_incident_count = 0;
    incident_globals->incident_accumulator_count = 0;
    incident_globals->networking.reset();

    incident_globals->active_incident_definition_count = 0;
    c_incident_iterator iterator;
    for (iterator.begin(); iterator.next(); )
    {
        s_incident_definition const * incident_definition = iterator.get_incident_definition();
        if (incident_definition->name != 0)
        {
            long index = incident_globals->active_incident_definition_count;
            incident_globals->active_incident_definitions[index].incident_globals_index = iterator.get_incident_globals_index();
            incident_globals->active_incident_definitions[index].incident_index = iterator.get_incident_index();
            incident_globals->active_incident_definitions[index].incident_name = incident_definition->name;
            incident_globals->active_incident_definition_count++;
            assert_tag_debug_untracked_jul_11_2011(355, incident_globals->active_incident_definition_count<s_active_incident_definition_identifier::k_maximum_active_incidents);
        }
    }

    qsort_elements(
        incident_globals->active_incident_definitions.get_elements(),
        incident_globals->active_incident_definition_count,
        sizeof(s_active_incident_definition_identifier),
        incident_definition_identifier_compare,
        NULL);

    for (e_controller_index controller = first_controller(); controller != k_no_controller; controller = next_controller(controller))
    {
        incident_globals->cookie_totals_at_game_start[controller] = player_rewards_get_cookie_total(controller);
    }
}

long c_incident_iterator::get_incident_globals_index(void) const
{
    return m_incident_globals_index;
}

long c_incident_iterator::get_incident_index(void) const
{
    return m_incident_index;
}

void incident_dispose_from_old_map(void)
{
}

void incident_initialize_for_saved_game(long game_state_proc_flags)
{
    if (TEST_BIT(game_state_proc_flags, _game_state_proc_flag_5_bit) ||
        TEST_BIT(game_state_proc_flags, _restored_by_scripting_bit))
    {
        incident_globals->suppressed_incident_count = 0;
        incident_globals->queued_incident_count = 0;
        incident_globals->incident_accumulator_count = 0;
        incident_globals->networking.reset();
    }
}

void incident_event_with_information(e_event_level event_level, char const * description, long incident_name, s_incident_metadata const & metadata)
{
    s_static_string<128> delta;
    s_static_string<128> effect_player_name;
    delta.clear();
    effect_player_name.clear();

    if (metadata.cause_player_index != k_player_index_none)
    {
        player_datum const * options = static_cast<player_datum const *>(datum_try_and_get(player_data, metadata.cause_player_index));
        if (options != NULL)
        {
            delta.set_wchar(options->current_configuration.host.name);
        }
    }

    if (metadata.effect_player_index != k_player_index_none)
    {
        player_datum const * effect_player = static_cast<player_datum const *>(datum_try_and_get(player_data, metadata.effect_player_index));
        if (effect_player != NULL)
        {
            effect_player_name.set_wchar(effect_player->current_configuration.host.name);
        }
    }

    s_static_string<128> flags_text;
    damage_reporting_get_description(metadata.damage_reporting_info, flags_text.get_buffer(), 128);
    c_static_string<128> details;
    for (long bit_index = 0; bit_index < k_incident_special_kill_type_count; bit_index++)
    {
        if (metadata.special_kill_flags.test(static_cast<e_incident_special_kill_type>(bit_index)))
        {
            details.append_print(" %s", k_incident_special_kill_type_names[bit_index]);
        }
    }

    generate_event(
        event_level,
        "player_rewards:incident:%s %s, cause object 0x%8X (%s), effect object 0x%8X (%s), damage: %s, special kill flags:%s",
        description,
        string_id_get_string_const(incident_name),
        metadata.cause_object_index,
        delta.get_string(),
        metadata.effect_object_index,
        effect_player_name.get_string(),
        flags_text.get_string(),
        details.get_string());

    c_datamine datamine(0, description, 2, "player_rewards", "incident");
    datamine.add_long("cause object", metadata.cause_object_index);
    datamine.add_string("cause player", delta.get_string());
    datamine.add_long("effect object", metadata.effect_object_index);
    datamine.add_string("damage reporting type", flags_text.get_string());
    datamine.add_string("special kill flags", details.get_string());
}

void incident_update(void)
{
    for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
    {
        if (static_cast<float>(game_time_get() - incident_globals->incident_accumulators[index].last_increment_time) >
            game_seconds_to_ticks_real(incident_globals_get_multikill_time()))
        {
            incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_four_seconds_since_last_event] = 0;
        }
    }

    incident_globals->networking.dispatch_queued_incidents(false);
}

void incident_update_player(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(487, player_index!=k_player_index_none);
    player_datum * player = static_cast<player_datum *>(datum_get(player_data, player_index));
    if (player->unit_index != NONE)
    {
        s_incident_global_properties_definition const * properties = incident_global_properties_try_and_get(scenario_get_game_globals());
        if (properties != NULL)
        {
            if (object_get_shield_stun_ticks(player->unit_index) == 0 && player->flags.test(_player_close_call_pending_bit))
            {
                s_incident_metadata metadata;
                incident_metadata_initialize(&metadata);
                incident_metadata_set_cause_data_from_player(player_index, &metadata);
                submit_incident(_string_id_incident_close_call, metadata);
                player->flags.set(_player_close_call_pending_bit, false);
            }
        }
    }
    else
    {
        player->flags.set(_player_close_call_pending_bit, false);
    }

    if (player_holding_achievement_oddball(player_index))
    {
        player_grant_achievement(player_index, _achievement_dlc1);
        player_grant_achievement(player_index, _achievement_dlc4);
        player_grant_achievement(player_index, _achievement_dlc7);
    }
}

void incident_notify_player_deleted(long player_index)
{
    incident_globals->networking.notify_player_deleted(player_index);
}

void incident_notify_player_changed_indices(long old_player_index, long new_player_index)
{
    incident_globals->networking.notify_player_changed_indices(old_player_index, new_player_index);
}

void incident_promote_to_authority(void)
{
    incident_globals->networking.promote_to_authority();
}

bool incident_get_paused(void)
{
    return incident_globals->paused;
}

void incident_set_paused(bool paused)
{
    if (paused)
    {
        incident_globals->networking.dispatch_queued_incidents(true);
        incident_globals->paused = true;
    }
    else
    {
        incident_globals->paused = false;
    }
}

void incident_submit_from_network(s_incident_networked const * incident)
{
    if (game_is_predicted())
    {
        incident_globals->networking.handle_incident_from_network(incident);
    }
    else
    {
        generate_event(_event_warning, "networking:incidents: Non-predicted simulation got an incident from the network.");
    }
}

void incident_handle_incident_internal(long incident_name, s_incident_metadata const & metadata)
{
    if (incident_name == _string_id_incident_player_spawn)
    {
        for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
        {
            if (incident_globals->incident_accumulators[index].player_index == metadata.cause_player_index)
            {
                incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_player_death] = 0;
                incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_four_seconds_since_last_event] = 0;
            }
        }
    }
    else if (incident_name == _string_id_incident_round_over)
    {
        for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
        {
            incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_round_over] = 0;
            incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_player_death] = 0;
            incident_globals->incident_accumulators[index].counts[_incident_accumulator_reset_four_seconds_since_last_event] = 0;
        }
    }
    else if (incident_name == _string_id_incident_player_joined)
    {
        incident_accumulator_get_or_create(metadata.cause_player_index, _string_id_incident_kill);
    }
    else if (incident_name == _string_id_incident_player_quit)
    {
        for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
        {
            if (incident_globals->incident_accumulators[index].player_index == metadata.cause_player_index)
            {
                delete_incident_accumulator(index);
            }
        }
    }
}

void increment_incident_accumulators(long player_index, long incident_name)
{
    for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
    {
        if (incident_globals->incident_accumulators[index].incident_name == incident_name &&
            incident_globals->incident_accumulators[index].player_index == player_index)
        {
            for (long reset_index = 0; reset_index < k_incident_accumulator_reset_count; reset_index++)
            {
                incident_globals->incident_accumulators[index].counts[reset_index]++;
            }
            incident_globals->incident_accumulators[index].last_increment_time = game_time_get();
        }
    }
}

void process_incidents(void)
{
    dispatch_incident_begin();
    for (long secondary = 0; secondary < incident_globals->queued_incident_count; secondary++)
    {
        s_incident_with_metadata * queued_incident = &incident_globals->queued_incidents[secondary];
        t_suppressed_incident_flags suppressed_flags;
        for (long suppressed_index = 0; suppressed_index < incident_globals->suppressed_incident_count; suppressed_index++)
        {
            if (queued_incident->incident_name == incident_globals->suppressed_incidents[suppressed_index].incident_name)
            {
                suppressed_flags = suppressed_flags | incident_globals->suppressed_incidents[suppressed_index].suppressed_flags;
            }
        }

        dispatch_incident(queued_incident->incident_name, suppressed_flags, queued_incident->metadata);

        long lookup = (incident_globals->incident_history_index + 1) % k_incident_history_size;
        s_incident_history_entry * value = &incident_globals->incident_history[lookup];
        value->incident = *queued_incident;

        increment_incident_accumulators(queued_incident->metadata.cause_player_index, queued_incident->incident_name);
        incident_handle_incident_internal(queued_incident->incident_name, queued_incident->metadata);
    }

    incident_globals->suppressed_incident_count = 0;
    incident_globals->queued_incident_count = 0;
    dispatch_incident_end();
}

void dispatch_incident_begin(void)
{
    generate_event(_event_message, "player_rewards:incident:---------------INCIDENT BUCKET DISPATCH-------------");
    if (game_is_authoritative())
    {
        campaign_metagame_handle_incident_begin();
        game_engine_handle_incident_begin();
    }
}

void dispatch_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata)
{
    s_incident_definition const * incident_definition = incident_globals_find_incident_by_name(incident_name);
    if (incident_globals->temporarily_disable_networking)
    {
        display_incident_begin();
        display_incident_client_responses(incident_name, suppressed_flags, metadata);
        display_incident_end();
    }
    else if (game_is_authoritative())
    {
        incident_globals->networking.queue_and_network_incident(incident_name, suppressed_flags, metadata, incident_definition);
    }

    if (game_is_authoritative())
    {
        game_engine_handle_incident(incident_name, metadata.cause_player_index, metadata.effect_player_index, metadata.damage_reporting_info);
        campaign_metagame_handle_incident(incident_name, metadata.cause_object_index, metadata.cause_player_index, metadata.effect_object_index, metadata.effect_player_index, metadata.damage_reporting_info);
        game_results_handle_incident(incident_name, metadata.cause_player_index, metadata.cause_object_index, metadata.effect_player_index, metadata.effect_object_index, metadata.damage_reporting_info);
    }
}

void dispatch_incident_end(void)
{
    generate_event(_event_message, "player_rewards:incident:");
    if (game_is_authoritative())
    {
        campaign_metagame_handle_incident_end();
        game_engine_handle_incident_end();
    }
}

void display_incident_begin(void)
{
    generate_event(_event_message, "player_rewards:incident:---------------INCIDENT BUCKET DISPLAY-------------");
}

void display_incident_client_responses(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata)
{
    incident_event_with_information(_event_message, "displaying", incident_name, metadata);
    handle_incident(incident_name, suppressed_flags, metadata);
    player_training_handle_incident(incident_name, metadata.cause_player_index, metadata.effect_object_index, metadata.damage_reporting_info);
    game_grief_handle_incident(incident_name, metadata.cause_player_index, metadata.effect_object_index, metadata.damage_reporting_info);
}

void display_incident_end(void)
{
    generate_event(_event_message, "player_rewards:incident:");
}

long incident_accumulator_get(long player_index, long incident_name)
{
    long result = NONE;
    for (long index = 0; index < incident_globals->incident_accumulator_count; index++)
    {
        if (incident_globals->incident_accumulators[index].player_index == player_index &&
            incident_globals->incident_accumulators[index].incident_name == incident_name)
        {
            result = index;
        }
    }
    return result;
}

long incident_accumulator_get_or_create(long player_index, long incident_name)
{
    assert_tag_debug_untracked_jul_11_2011(852, player_index!=k_player_index_none);
    long result = incident_accumulator_get(player_index, incident_name);
    if (result == NONE && incident_globals->incident_accumulator_count < k_maximum_incident_accumulators)
    {
        incident_globals->incident_accumulators[incident_globals->incident_accumulator_count].player_index = player_index;
        incident_globals->incident_accumulators[incident_globals->incident_accumulator_count].incident_name = incident_name;
        incident_globals->incident_accumulators[incident_globals->incident_accumulator_count].last_increment_time = 0;
        for (long reset_index = 0; reset_index < k_incident_accumulator_reset_count; reset_index++)
        {
            incident_globals->incident_accumulators[incident_globals->incident_accumulator_count].counts[reset_index] = 0;
        }
        result = incident_globals->incident_accumulator_count;
        incident_globals->incident_accumulator_count++;
    }
    vassert_tag_debug_untracked_jul_11_2011(874, result != NONE, "increase k_maximum_incident_accumulators");
    return result;
}

void delete_incident_accumulator(long accumulator_index)
{
    for (long index = accumulator_index + 1; index < incident_globals->incident_accumulator_count; index++)
    {
        incident_globals->incident_accumulators[index - 1] = incident_globals->incident_accumulators[index];
    }
    incident_globals->incident_accumulator_count--;
}

void enqueue_incident(long incident_name, s_incident_metadata const & metadata)
{
    assert_tag_debug_untracked_jul_11_2011(894, incident_globals->queued_incident_count<k_maximum_queued_incidents);
    incident_globals->queued_incidents[incident_globals->queued_incident_count].incident_name = incident_name;
    incident_globals->queued_incidents[incident_globals->queued_incident_count].metadata = metadata;
    incident_globals->queued_incident_count++;
}

void add_suppressed_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags)
{
    bool found = false;
    for (long index = 0; index < incident_globals->suppressed_incident_count; index++)
    {
        if (incident_globals->suppressed_incidents[index].incident_name == incident_name)
        {
            assert_tag_debug_untracked_jul_11_2011(914, !found);
            found = true;
            incident_globals->suppressed_incidents[index].suppressed_flags |= suppressed_flags;
        }
    }

    if (!found)
    {
        assert_tag_debug_untracked_jul_11_2011(924, VALID_INDEX(incident_globals->suppressed_incident_count, k_maximum_suppressed_incidents));
        incident_globals->suppressed_incidents[incident_globals->suppressed_incident_count].incident_name = incident_name;
        incident_globals->suppressed_incidents[incident_globals->suppressed_incident_count].suppressed_flags = suppressed_flags;
        incident_globals->suppressed_incident_count++;
    }
}

bool incident_test_object_properties(long object_index, s_specialized_incident_object_properties_definition const * properties, bool already_matched)
{
    bool finish = true;
    unit_datum const * unit = object_try_and_dynamic_cast_to_unit(object_index);
    bool player_ref = (unit != NULL && unit->unit.player_index != k_player_index_none);

    if (properties->flags.test(_specialized_incident_object_player_bit))
    {
        finish = finish && player_ref;
    }

    if (properties->flags.test(_specialized_incident_object_ai_bit))
    {
        finish = finish && !player_ref;
    }

    if (properties->flags.test(_specialized_incident_object_bungie_employee_bit) && player_ref)
    {
        player_datum const * parent = static_cast<player_datum const *>(datum_get(player_data, unit->unit.player_index));
        finish = finish && parent->current_configuration.client.bungienet_user_flags.test(_bungienet_user_staff_bit);
    }

    if (properties->flags.test(_specialized_incident_object_airborne_bit) && unit != NULL)
    {
        finish = finish && unit_is_flying_through_air(object_index);
    }

    if (properties->flags.test(_specialized_incident_object_sprinting_bit) && unit != NULL)
    {
        finish = finish && unit_is_sprinting(object_index);
    }

    if (properties->flags.test(_specialized_incident_object_armor_locked_bit) && unit != NULL)
    {
        finish = finish && unit_is_really_armor_locked(object_index);
    }

    if (properties->flags.test(_specialized_incident_object_reloading_bit) && unit != NULL)
    {
        finish = finish && unit_is_reloading(object_index);
    }

    if (properties->flags.test(_specialized_incident_object_jetpacking_bit) && unit != NULL)
    {
        finish = finish && unit_is_using_jetpack(object_index);
    }

    if (properties->flags.test(_specialized_incident_object_fancy_assassinating_bit) && unit != NULL)
    {
        finish = finish && unit_is_fancy_assassinating(object_index);
        if (finish)
        {
            if (player_ref)
            {
                player_datum const * parent = static_cast<player_datum const *>(datum_get(player_data, unit->unit.player_index));
                object_datum const * partner = static_cast<object_datum const *>(object_try_and_get_and_verify_type(parent->assassination_partner_unit_index, 0x1003));
                finish = finish && !parent->is_assassination_victim && partner != NULL;
                if (finish)
                {
                    s_action_state const * token = static_cast<s_action_state const *>(object_header_block_get(parent->assassination_partner_unit_index, &reinterpret_cast<s_mover_datum_layout const *>(partner)->action_state_storage));
                    finish = finish && !partner->object.damage_flags.test(_object_dead_bit) && !token->assassination_primary_damage_dealt;
                }
                else
                {
                    finish = false;
                }
            }
            else
            {
                finish = false;
            }
        }
    }

    if (properties->flags.test(_specialized_incident_object_not_fancy_assassinating_bit) && unit != NULL && player_ref)
    {
        player_datum const * parent = static_cast<player_datum const *>(datum_get(player_data, unit->unit.player_index));
        finish = finish && !(unit_is_fancy_assassinating(object_index) && !parent->is_assassination_victim);
    }

    if (properties->flags.test(_specialized_incident_object_being_fancy_assassinated_bit) && unit != NULL)
    {
        finish = finish && unit_is_fancy_assassinating(object_index);
        if (player_ref)
        {
            player_datum const * parent = static_cast<player_datum const *>(datum_get(player_data, unit->unit.player_index));
            finish = finish && parent->is_assassination_victim;
        }
    }

    if (properties->flags.test(_specialized_incident_object_low_health_bit))
    {
        s_incident_global_properties_definition const * right = incident_global_properties_try_and_get(scenario_get_game_globals());
        if (right != NULL)
        {
            finish = finish && (object_get_body_vitality(object_index) < right->low_health_threshold);
        }
    }

    if (properties->flags.test(_specialized_incident_object_unshielded_bit))
    {
        finish = finish && (object_get_shield_vitality(object_index) < 0.0001f && object_get_maximum_shield_vitality(object_index, false) > 0.0001f);
    }

    if (player_ref && string_is_not_empty(properties->gamertag))
    {
        player_datum const * parent = static_cast<player_datum const *>(datum_get(player_data, unit->unit.player_index));
        c_static_wchar_string<32> gamertag;
        gamertag.set_char(properties->gamertag);
        finish = finish && gamertag.is_equal(parent->current_configuration.host.name);
    }

    s_campaign_metagame_bucket const * tracker = campaign_metagame_object_bucket_get(object_index);
    if (properties->bucket_class != NONE)
    {
        finish = finish && tracker != NULL && properties->bucket_class == tracker->bucket_class;
    }

    if (properties->bucket_type != NONE)
    {
        finish = finish && tracker != NULL && properties->bucket_type == tracker->type;
    }

    return finish;
}

void enqueue_incident_if_specialized(s_incident_definition const * incident_definition, long incident_name, s_incident_metadata const & metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1145, incident_definition);
    for (long index = 0; index < incident_definition->specialized_incidents.count; index++)
    {
        s_specialized_incident_definition const * specialized = static_cast<s_specialized_incident_definition const *>(tag_block_get_element_with_size(&incident_definition->specialized_incidents, index, sizeof(s_specialized_incident_definition)));
        bool metric = true;
        bool has_condition = false;

        if (incident_name == specialized->base_incident)
        {
            if (specialized->time_remaining != 0.0f)
            {
                has_condition = true;
                metric = false;
            }

            if (specialized->kill_implements.count > 0)
            {
                bool implement_matched = false;
                for (long implement_index = 0; implement_index < specialized->kill_implements.count; implement_index++)
                {
                    s_specialized_incident_kill_implement_definition const * info = static_cast<s_specialized_incident_kill_implement_definition const *>(tag_block_get_element_with_size(&specialized->kill_implements, implement_index, sizeof(s_specialized_incident_kill_implement_definition)));
                    implement_matched = implement_matched || metadata.damage_reporting_info.type == info->damage_reporting_type;
                }
                metric = metric && implement_matched;
                has_condition = true;
            }

            if (specialized->special_kill_types.count > 0)
            {
                bool delta = true;
                for (long special_index = 0; special_index < specialized->special_kill_types.count; special_index++)
                {
                    s_specialized_incident_special_kill_type_definition const * special_type = static_cast<s_specialized_incident_special_kill_type_definition const *>(tag_block_get_element_with_size(&specialized->special_kill_types, special_index, sizeof(s_specialized_incident_special_kill_type_definition)));
                    delta = delta && metadata.special_kill_flags.test(special_type->special_kill_type);
                }
                metric = metric && delta;
                has_condition = true;
            }

            if (specialized->cause_object.count != 0 && metadata.cause_object_index != NONE)
            {
                bool cause_matched = false;
                for (long cause_index = 0; cause_index < specialized->cause_object.count; cause_index++)
                {
                    s_specialized_incident_object_properties_definition const * root = static_cast<s_specialized_incident_object_properties_definition const *>(tag_block_get_element_with_size(&specialized->cause_object, cause_index, sizeof(s_specialized_incident_object_properties_definition)));
                    cause_matched = cause_matched || incident_test_object_properties(metadata.cause_object_index, root, cause_matched);
                }
                metric = metric && cause_matched;
                has_condition = true;
            }

            if (specialized->effect_object.count != 0 && metadata.effect_object_index != NONE)
            {
                bool effect_matched = false;
                for (long tail = 0; tail < specialized->effect_object.count; tail++)
                {
                    s_specialized_incident_object_properties_definition const * effect_properties = static_cast<s_specialized_incident_object_properties_definition const *>(tag_block_get_element_with_size(&specialized->effect_object, tail, sizeof(s_specialized_incident_object_properties_definition)));
                    effect_matched = effect_matched || incident_test_object_properties(metadata.effect_object_index, effect_properties, effect_matched);
                }
                metric = metric && effect_matched;
                has_condition = true;
            }

            if (has_condition && metric)
            {
                add_incident_to_queue(incident_definition->name, metadata);
            }
        }
    }
}

void enqueue_incident_if_accumulated(s_incident_definition const * incident_definition, long incident_name, s_incident_metadata const & metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1256, incident_definition);
    if (metadata.cause_player_index != k_player_index_none)
    {
        for (long accumulator_index = 0; accumulator_index < incident_definition->accumulator_incidents.count; accumulator_index++)
        {
            s_incident_accumulator_definition const * accumulator_def = static_cast<s_incident_accumulator_definition const *>(tag_block_get_element_with_size(&incident_definition->accumulator_incidents, accumulator_index, sizeof(s_incident_accumulator_definition)));
            if (accumulator_def->child_incidents.count > 0)
            {
                bool has_result = false;
                bool satisfied = false;
                for (long child_index = 0; child_index < accumulator_def->child_incidents.count; child_index++)
                {
                    bool child_satisfied = false;
                    s_incident_accumulator_child_incident_definition const * child = static_cast<s_incident_accumulator_child_incident_definition const *>(tag_block_get_element_with_size(&accumulator_def->child_incidents, child_index, sizeof(s_incident_accumulator_child_incident_definition)));
                    if (child->incident_name == incident_name)
                    {
                        long acc_index = incident_accumulator_get_or_create(metadata.cause_player_index, incident_name);
                        if (acc_index == NONE)
                        {
                            generate_event(_event_error, "player_rewards:incident:Need to increase k_maximum_incident_accumulators");
                        }
                        else
                        {
                            long new_count = incident_globals->incident_accumulators[acc_index].counts[accumulator_def->resets_on] + 1;
                            if (TEST_BIT(child->flags, _incident_accumulator_greater_than_bit) && new_count > child->count)
                            {
                                child_satisfied = true;
                            }
                            if (TEST_BIT(child->flags, _incident_accumulator_less_than_bit) && new_count < child->count)
                            {
                                child_satisfied = true;
                            }
                            bool default_equal = !TEST_BIT(child->flags, _incident_accumulator_greater_than_bit) && !TEST_BIT(child->flags, _incident_accumulator_less_than_bit);
                            if ((TEST_BIT(child->flags, _incident_accumulator_equal_to_bit) || default_equal) && child->count == new_count)
                            {
                                child_satisfied = true;
                            }
                        }
                    }

                    if (!has_result)
                    {
                        satisfied = child_satisfied;
                        has_result = true;
                    }
                    else if (accumulator_def->aggregation_type == _incident_accumulator_aggregation_method_all)
                    {
                        satisfied = satisfied && child_satisfied;
                    }
                    else if (accumulator_def->aggregation_type == _incident_accumulator_aggregation_method_any)
                    {
                        satisfied = satisfied || child_satisfied;
                    }
                }

                if (satisfied)
                {
                    add_incident_to_queue(incident_definition->name, metadata);
                }
            }
        }
    }
}

void add_incident_to_queue(long incident_name, s_incident_metadata const & metadata)
{
    s_incident_definition const * incident_definition = incident_globals_find_incident_by_name(incident_name);
    if (!incident_globals->paused)
    {
        if (incident_definition != NULL)
        {
            if (!test_disallowed_game_mode_flags(incident_definition->disallowed_game_modes))
            {
                enqueue_incident(incident_name, metadata);
                for (long suppressed_index = 0; suppressed_index < incident_definition->suppressed_incidents.count; suppressed_index++)
                {
                    s_suppressed_incident_definition const * suppressed = incident_get_suppression_incident(incident_definition, suppressed_index);
                    add_suppressed_incident(suppressed->incident_name, suppressed->suppression_type);
                }

                c_incident_iterator iterator;
                for (iterator.begin(); iterator.next(); )
                {
                    s_incident_definition const * candidate = iterator.get_incident_definition();
                    if (candidate->specialized_incidents.count > 0)
                    {
                        enqueue_incident_if_specialized(candidate, incident_name, metadata);
                    }
                    if (candidate->accumulator_incidents.count > 0)
                    {
                        enqueue_incident_if_accumulated(candidate, incident_name, metadata);
                    }
                }
            }
            else
            {
                incident_event_with_information(_event_warning, "incident is not allowed in current game mode", incident_name, metadata);
            }
        }
        else
        {
            enqueue_incident(incident_name, metadata);
        }
    }
    else
    {
        incident_event_with_information(_event_warning, "incident recording is paused", incident_name, metadata);
    }
}

void incident_metadata_initialize(s_incident_metadata * metadata)
{
    memset(metadata, 0, sizeof(s_incident_metadata));
    metadata->cause_player_index = NONE;
    metadata->cause_object_index = NONE;
    metadata->cause_team_index = _multiplayer_team_none;
    metadata->effect_player_index = NONE;
    metadata->effect_object_index = NONE;
    metadata->effect_team_index = _multiplayer_team_none;
    metadata->special_kill_flags.clear();
    damage_reporting_info_build(&metadata->damage_reporting_info, _damage_reporting_type_unknown, _damage_reporting_modifier_none);
    metadata->custom_value = 0;
}

bool game_team_from_object_and_player(long object_index, long player_index, c_game_team const ** out_team)
{
    bool found = false;
    unit_datum const * unit = object_try_and_dynamic_cast_to_unit(object_index);
    if (unit != NULL)
    {
        *out_team = &unit->unit.team;
        found = true;
    }

    if (!found && player_index != k_player_index_none)
    {
        player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, player_index));
        if (player != NULL)
        {
            *out_team = &player->team;
            found = true;
        }
    }

    return found;
}

e_multiplayer_team multiplayer_team_from_object_and_player(long object_index, long player_index)
{
    c_game_team const * team;
    e_multiplayer_team result = _multiplayer_team_none;
    if (game_team_from_object_and_player(object_index, player_index, &team))
    {
        result = team->get_multiplayer_team();
    }
    return result;
}

void incident_metadata_set_data_from_object_and_player_internal(
    long object_index,
    long player_index,
    long * out_metadata_object,
    long * out_metadata_player,
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> * out_metadata_multiplayer_team)
{
    assert_tag_debug_untracked_jul_11_2011(1490, out_metadata_object);
    assert_tag_debug_untracked_jul_11_2011(1491, out_metadata_player);
    assert_tag_debug_untracked_jul_11_2011(1492, out_metadata_multiplayer_team);
    *out_metadata_object = object_index;
    *out_metadata_player = player_index;
    *out_metadata_multiplayer_team = multiplayer_team_from_object_and_player(object_index, player_index);
}

void incident_metadata_set_cause_data_from_object_and_player(long object_index, long player_index, s_incident_metadata * metadata)
{
    incident_metadata_set_data_from_object_and_player_internal(object_index, player_index, &metadata->cause_object_index, &metadata->cause_player_index, &metadata->cause_team_index);
}

void incident_metadata_set_effect_data_from_object_and_player(long object_index, long player_index, s_incident_metadata * metadata)
{
    incident_metadata_set_data_from_object_and_player_internal(object_index, player_index, &metadata->effect_object_index, &metadata->effect_player_index, &metadata->effect_team_index);
}

void incident_metadata_set_cause_data_from_object(long object_index, s_incident_metadata * metadata)
{
    metadata->cause_object_index = object_index;
    unit_datum const * unit = object_try_and_dynamic_cast_to_unit(object_index);
    if (unit != NULL)
    {
        metadata->cause_player_index = unit->unit.player_index;
        metadata->cause_team_index = unit->unit.team.get_multiplayer_team();
    }
}

void incident_metadata_set_effect_data_from_object(long object_index, s_incident_metadata * metadata)
{
    metadata->effect_object_index = object_index;
    unit_datum const * unit = object_try_and_dynamic_cast_to_unit(object_index);
    if (unit != NULL)
    {
        metadata->effect_player_index = unit->unit.player_index;
        metadata->effect_team_index = unit->unit.team.get_multiplayer_team();
    }
}

void incident_metadata_set_cause_data_from_effect_data(s_incident_metadata * metadata, s_incident_metadata const * source_metadata)
{
    metadata->cause_player_index = source_metadata->effect_player_index;
    metadata->cause_object_index = source_metadata->effect_object_index;
    metadata->cause_team_index = source_metadata->effect_team_index;
}

void incident_metadata_set_effect_data_from_cause_data(s_incident_metadata * metadata, s_incident_metadata const * source_metadata)
{
    metadata->effect_player_index = source_metadata->cause_player_index;
    metadata->effect_object_index = source_metadata->cause_object_index;
    metadata->effect_team_index = source_metadata->cause_team_index;
}

void incident_metadata_set_cause_data_from_player(long player_index, s_incident_metadata * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1595, player_index!=k_player_index_none);
    metadata->cause_player_index = player_index;
    metadata->cause_object_index = player_get_unit_index_even_if_dead(player_index);
    metadata->cause_team_index = static_cast<player_datum const *>(datum_get(player_data, player_index))->team.get_multiplayer_team();
}

void incident_metadata_set_effect_data_from_player(long player_index, s_incident_metadata * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1608, player_index!=k_player_index_none);
    metadata->effect_player_index = player_index;
    metadata->effect_object_index = player_get_unit_index_even_if_dead(player_index);
    metadata->effect_team_index = static_cast<player_datum const *>(datum_get(player_data, player_index))->team.get_multiplayer_team();
}

void incident_metadata_set_cause_data_from_team(e_multiplayer_team team, s_incident_metadata * metadata)
{
    metadata->cause_player_index = NONE;
    metadata->cause_object_index = NONE;
    metadata->cause_team_index = team;
}

void incident_metadata_set_effect_data_from_team(e_multiplayer_team team, s_incident_metadata * metadata)
{
    metadata->effect_player_index = NONE;
    metadata->effect_object_index = NONE;
    metadata->effect_team_index = team;
}

void incident_metadata_set_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info, s_incident_metadata * metadata)
{
    metadata->damage_reporting_info = damage_reporting_info;
}

void incident_metadata_set_special_kill_flags(t_incident_special_kill_flags const & special_kill_flags, s_incident_metadata * metadata)
{
    metadata->special_kill_flags = special_kill_flags;
}

void submit_incident_with_cause_player(long incident_name, long cause_player_index)
{
    if (cause_player_index != k_player_index_none)
    {
        s_incident_metadata metadata;
        incident_metadata_initialize(&metadata);
        incident_metadata_set_cause_data_from_player(cause_player_index, &metadata);
        submit_incident(incident_name, metadata);
    }
    else
    {
        generate_event(_event_message, "player_rewards:incident:attempted to submit incident with cause player NONE");
    }
}

void submit_incident_for_campaign_team(long incident_name, e_campaign_team campaign_team)
{
    c_player_in_game_iterator iterator;
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> lookup;
    lookup.clear();

    for (iterator.begin(); iterator.next(); )
    {
        if (iterator.get_datum()->team.get_campaign_team() == campaign_team)
        {
            lookup.set(iterator.get_datum()->team.get_multiplayer_team(), true);
        }
    }

    for (long team_index = 0; team_index < 8; team_index++)
    {
        if (lookup.test(static_cast<e_multiplayer_team>(team_index)))
        {
            submit_incident_with_cause_team(incident_name, static_cast<e_multiplayer_team>(team_index));
        }
    }
}

void submit_incident_with_cause_team(long incident_name, e_multiplayer_team cause_team)
{
    s_incident_metadata metadata;
    incident_metadata_initialize(&metadata);
    incident_metadata_set_cause_data_from_team(cause_team, &metadata);
    submit_incident(incident_name, metadata);
}

void submit_incident_with_cause_player_and_effect_player(long incident_name, long cause_player_index, long effect_player_index)
{
    if (cause_player_index != k_player_index_none && effect_player_index != k_player_index_none)
    {
        s_incident_metadata metadata;
        incident_metadata_initialize(&metadata);
        incident_metadata_set_cause_data_from_player(cause_player_index, &metadata);
        incident_metadata_set_effect_data_from_player(effect_player_index, &metadata);
        submit_incident(incident_name, metadata);
    }
    else
    {
        generate_event(_event_message, "player_rewards:incident:attempted to submit incident with cause player %d and effect player %d", cause_player_index, effect_player_index);
    }
}

void submit_incident_with_cause_player_and_effect_team(long incident_name, long cause_player_index, e_multiplayer_team effect_team)
{
    if (cause_player_index != k_player_index_none)
    {
        s_incident_metadata metadata;
        incident_metadata_initialize(&metadata);
        incident_metadata_set_cause_data_from_player(cause_player_index, &metadata);
        incident_metadata_set_effect_data_from_team(effect_team, &metadata);
        submit_incident(incident_name, metadata);
    }
    else
    {
        generate_event(_event_message, "player_rewards:incident:attempted to submit incident with cause player %d", cause_player_index);
    }
}

void submit_incident_with_cause_team_and_effect_player(long incident_name, e_multiplayer_team cause_team, long effect_player_index)
{
    if (effect_player_index != k_player_index_none)
    {
        s_incident_metadata metadata;
        incident_metadata_initialize(&metadata);
        incident_metadata_set_cause_data_from_team(cause_team, &metadata);
        incident_metadata_set_effect_data_from_player(effect_player_index, &metadata);
        submit_incident(incident_name, metadata);
    }
    else
    {
        generate_event(_event_message, "player_rewards:incident:attempted to submit incident with effect player %d", effect_player_index);
    }
}

void submit_incident_with_cause_team_and_effect_team(long incident_name, e_multiplayer_team cause_team, e_multiplayer_team effect_team)
{
    s_incident_metadata metadata;
    incident_metadata_initialize(&metadata);
    incident_metadata_set_cause_data_from_team(cause_team, &metadata);
    incident_metadata_set_effect_data_from_team(effect_team, &metadata);
    submit_incident(incident_name, metadata);
}

void submit_incident(long incident_name)
{
    s_incident_metadata metadata;
    incident_metadata_initialize(&metadata);
    submit_incident(incident_name, metadata);
}

void submit_incident(long incident_name, s_incident_metadata const & metadata)
{
    add_incident_to_queue(incident_name, metadata);
    process_incidents();
}

void submit_incident_content_defined(long incident_name, s_incident_metadata const & metadata)
{
    if (!VALID_INDEX(incident_name - k_first_built_in_incident, k_built_in_incident_count))
    {
        submit_incident(incident_name, metadata);
    }
    else
    {
        incident_event_with_information(_event_error, "attempted to submit built-in incident from script", incident_name, metadata);
    }
}

void submit_incident_local_only(long incident_name, s_incident_metadata const & metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1844, !incident_globals->temporarily_disable_networking);
    incident_globals->temporarily_disable_networking = true;
    submit_incident(incident_name, metadata);
    incident_globals->temporarily_disable_networking = false;
}

void incident_player_kill_add_built_in_specialized_incidents(
    long incident_name,
    long killing_object_index,
    long killing_player_index,
    c_game_team const & killing_team,
    long dead_player_index,
    long dead_object_index,
    bool betrayal,
    s_incident_metadata const & metadata,
    t_incident_special_kill_flags const & special_kill_flags,
    e_damage_reporting_type damage_reporting_type,
    bool killer_dealt_final_blow)
{
    if (killing_player_index != NONE &&
        killing_player_index != dead_player_index &&
        incident_name == _string_id_incident_kill &&
        !betrayal)
    {
        player_datum * killing_player = player_get(killing_player_index);
        s_incident_global_properties_definition const * goal = incident_global_properties_try_and_get(scenario_get_game_globals());
        assert_tag_debug_untracked_jul_11_2011(1876, killing_player);

        if (dead_player_index != NONE)
        {
            player_datum * never_send = player_get(dead_player_index);
            if (game_engine_has_teams() && game_engine_is_team_active(never_send->team.get_multiplayer_team()))
            {
                long respond = 0;
                long resolver = 0;
                e_multiplayer_team trend = player_get_multiplayer_team(dead_player_index);

                c_player_in_game_iterator selector;
                for (selector.begin(); selector.next(); )
                {
                    if (selector.get_datum()->team.get_multiplayer_team() == trend)
                    {
                        respond++;
                        if (selector.get_index() == dead_player_index ||
                            (selector.get_datum()->unit_index == NONE && selector.get_datum()->last_killed_by_player_index == killing_player_index))
                        {
                            resolver++;
                        }
                    }
                }

                if (respond >= 4 && resolver == respond)
                {
                    add_incident_to_queue(_string_id_incident_extermination, metadata);
                }
            }
        }

        if (TEST_BIT(1 << object_get_type(dead_object_index), _object_type_biped))
        {
            long vars = unit_inventory_get_weapon(dead_object_index, static_cast<unit_datum const *>(object_get_and_verify_type_const(dead_object_index, _object_type_mask_unit))->unit.current_weapon_set.weapon_indices[0]);
            if (vars != NONE && object_get_type(vars) == _object_type_weapon)
            {
                biped_datum * secondary = static_cast<biped_datum *>(object_try_and_get_and_verify_type(dead_object_index, _object_type_mask_biped));
                object_datum * matched_all = static_cast<object_datum *>(object_get_and_verify_type(vars, 4));
                weapon_definition * init = static_cast<weapon_definition *>(tag_get('weap', matched_all->object.definition_index));
                bool breakdown = (secondary != NULL &&
                    reinterpret_cast<c_character_physics_component *>(reinterpret_cast<unsigned char *>(secondary) + 0xA50)->get_mode() == 6 &&
                    reinterpret_cast<c_character_physics_component *>(reinterpret_cast<unsigned char *>(secondary) + 0xA50)->get_mode_melee()->is_uber_dash());
                bool wind = (init->weapon_class == _string_id_sword);
                if (wind && breakdown && damage_reporting_type != _damage_reporting_type_energy_blade)
                {
                    add_incident_to_queue(_string_id_incident_shotgun_kill_sword, metadata);
                }
            }
        }

        {
        long pipe = killing_player->unit_index;
        if (pipe == NONE)
        {
            if (game_ticks_to_seconds(static_cast<float>(killing_player->dead_timer)) > 0.95f && killer_dealt_final_blow)
            {
                add_incident_to_queue(_string_id_incident_kill_from_the_grave, metadata);
            }
        }
        else
        {
            if (goal != NULL &&
                object_get_body_vitality(pipe) < goal->low_health_threshold &&
                object_get_shield_vitality(pipe) < 0.0001f &&
                object_get_maximum_shield_vitality(pipe, false) > 0.0001f)
            {
                killing_player->flags.set(_player_close_call_pending_bit, true);
            }

            unit_datum * action = static_cast<unit_datum *>(object_get_and_verify_type(pipe, _object_type_mask_unit));
            if (action->object.parent_object_index != NONE && action->unit.parent_seat_index != NONE)
            {
                long rev = object_get_ultimate_parent(pipe);
                if (TEST_BIT(_object_type_mask_unit, object_get_type(rev)))
                {
                    if (!unit_seat_is_driver(action->object.parent_object_index, action->unit.parent_seat_index) ||
                        rev != action->object.parent_object_index)
                    {
                        short free = unit_get_driver_seat(rev);
                        long sub = (free != NONE) ? unit_seat_get_occupant(rev, free) : NONE;
                        if (sub != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(sub)))
                        {
                            unit_datum * driver_unit = static_cast<unit_datum *>(object_get_and_verify_type(sub, _object_type_mask_unit));
                            long post = (driver_unit->unit.player_index != NONE) ? DATUM_INDEX_TO_ABSOLUTE_INDEX(driver_unit->unit.player_index) : NONE;
                            if (post >= 0 && post < k_maximum_players)
                            {
                                assert_tag_debug_untracked_jul_11_2011(1996, player_get(driver_unit->unit.player_index));
                                if (!game_player_is_enemy(killing_player_index, driver_unit->unit.player_index))
                                {
                                    s_incident_metadata active_player = metadata;
                                    incident_metadata_set_cause_data_from_object_and_player(sub, driver_unit->unit.player_index, &active_player);
                                    add_incident_to_queue(_string_id_incident_driver_assist_death, active_player);
                                    incident_metadata_set_effect_data_from_cause_data(&active_player, &metadata);
                                    add_incident_to_queue(_string_id_incident_driver_assist_gunner, active_player);
                                }
                            }
                        }
                    }
                }
            }
        }

        if (dead_player_index != NONE &&
            killing_player->last_killed_by_player_index == dead_player_index &&
            incident_get_player_kills_in_a_row(killing_player_index) == 0 &&
            killing_player->unit_index != NONE &&
            !killing_player->flags.test(_player_revenge_kill_submitted_bit))
        {
            killing_player->flags.set(_player_revenge_kill_submitted_bit, true);
            add_incident_to_queue(_string_id_incident_revenge_kill, metadata);
        }

        if (goal != NULL && dead_object_index != NONE && killing_player->unit_index != NONE)
        {
            bool pool;
            bool pull;
            pull = false;
            pool = false;

            c_player_in_game_iterator selector;
            for (selector.begin(); selector.next(); )
            {
                if (selector.get_datum()->team == killing_team && selector.get_index() != killing_player_index)
                {
                    if (selector.get_datum()->unit_index != NONE)
                    {
                        unit_datum * in_game_iter = static_cast<unit_datum *>(object_get_and_verify_type(selector.get_datum()->unit_index, _object_type_mask_unit));
                        for (unsigned long array_index = 0; array_index < k_recent_damage_sources_per_unit; array_index++)
                        {
                            if (in_game_iter->unit.recent_damage_sources[array_index].object_index == dead_object_index &&
                                in_game_iter->unit.recent_damage_sources[array_index].shield_damage + in_game_iter->unit.recent_damage_sources[array_index].body_damage > goal->lifesaver_damage_threshold)
                            {
                                s_incident_metadata response_type = metadata;
                                incident_metadata_set_effect_data_from_cause_data(&response_type, &metadata);
                                incident_metadata_set_cause_data_from_object_and_player(selector.get_datum()->unit_index, selector.get_index(), &response_type);
                                add_incident_to_queue(_string_id_incident_life_saved, response_type);
                                pull = true;
                            }
                        }
                    }
                    if (dead_player_index != NONE &&
                        selector.get_datum()->last_killed_by_player_index == dead_player_index &&
                        selector.get_datum()->dead_timer > 0 &&
                        selector.get_datum()->dead_timer < game_seconds_to_ticks_round(goal->avenger_dead_time))
                    {
                        s_incident_metadata tone = metadata;
                        incident_metadata_set_effect_data_from_cause_data(&tone, &metadata);
                        incident_metadata_set_cause_data_from_object_and_player(selector.get_datum()->unit_index, selector.get_index(), &tone);
                        add_incident_to_queue(_string_id_incident_avenged, tone);
                        pool = true;
                    }
                }
            }

            if (pull)
            {
                add_incident_to_queue(_string_id_incident_lifesaver, metadata);
            }
            if (pool)
            {
                add_incident_to_queue(_string_id_incident_avenger, metadata);
            }
        }

        if (dead_object_index != NONE && TEST_BIT(_object_type_mask_unit, object_get_type(dead_object_index)))
        {
            unit_datum * right = static_cast<unit_datum *>(object_get_and_verify_type(dead_object_index, _object_type_mask_unit));
            if (right->unit.emp_timer > 0 &&
                right->unit.emp_player_index != NONE &&
                datum_try_and_get(player_data, right->unit.emp_player_index) != NULL &&
                game_team_is_enemy(game_get_object_team(dead_object_index), player_get(right->unit.emp_player_index)->team))
            {
                s_incident_metadata iter = metadata;
                incident_metadata_set_cause_data_from_player(right->unit.emp_player_index, &iter);
                add_incident_to_queue(_string_id_incident_emp_assist, iter);
            }
        }

        if (dead_player_index != NONE && incident_get_player_kills_in_a_row(dead_player_index) >= 5)
        {
            add_incident_to_queue(_string_id_incident_killjoy, metadata);
        }

        }
        if (special_kill_flags.test(_incident_special_kill_headshot))
        {
            add_incident_to_queue(_string_id_incident_headshot_kill, metadata);
        }
        if (special_kill_flags.test(_incident_special_kill_melee))
        {
            add_incident_to_queue(_string_id_incident_melee_kill, metadata);
        }
        if (special_kill_flags.test(_incident_special_kill_stealth_kill))
        {
            add_incident_to_queue(_string_id_incident_assassination_kill, metadata);
        }
        if (special_kill_flags.test(_incident_special_kill_fancy_assassination))
        {
            add_incident_to_queue(_string_id_incident_finishing_move_kill, metadata);
        }
        if (special_kill_flags.test(_incident_special_kill_grenade_stick))
        {
            add_incident_to_queue(_string_id_incident_sticky_grenade_kill, metadata);
        }
        if (special_kill_flags.test(_incident_special_kill_collision))
        {
            add_incident_to_queue(_string_id_incident_splatter_kill, metadata);
        }

        {
        float const obj = 0.4f;
        c_game_team long_ticks = game_get_object_team(dead_object_index);
        c_static_stack<long, 5> assist_player_indices;
        c_static_stack<long, 5> assist_object_indices;
        if (TEST_BIT(_object_type_mask_unit, object_get_type(dead_object_index)))
        {
            unit_datum * right = static_cast<unit_datum *>(object_get_and_verify_type(dead_object_index, _object_type_mask_unit));
            for (long array_index = 0; array_index < k_recent_damage_sources_per_unit; array_index++)
            {
                s_unit_recent_damage_source const * source = &right->unit.recent_damage_sources[array_index];
                player_datum const * base_seq = static_cast<player_datum const *>(datum_try_and_get(player_data, source->player_index));
                float saved = object_get_damage_points(dead_object_index, source->body_damage, source->shield_damage, false);
                if (base_seq != NULL &&
                    source->player_index != killing_player_index &&
                    saved > obj &&
                    game_team_is_enemy(long_ticks, game_get_player_team(source->player_index)))
                {
                    assist_object_indices[assist_object_indices.push()] = source->object_index;
                    assist_player_indices[assist_player_indices.push()] = source->player_index;
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(2259, assist_player_indices.count()==assist_object_indices.count());
        for (long yard = 0; yard < assist_player_indices.count(); yard++)
        {
            bool poll = false;
            long warp;
            for (warp = 0; warp < yard; warp++)
            {
                if (assist_player_indices[yard] == assist_player_indices[warp])
                {
                    poll = true;
                    break;
                }
            }

            if (!poll)
            {
                s_incident_metadata actor_unit;
                incident_metadata_initialize(&actor_unit);
                incident_metadata_set_cause_data_from_object_and_player(assist_object_indices[yard], assist_player_indices[yard], &actor_unit);
                incident_metadata_set_effect_data_from_object_and_player(dead_object_index, dead_player_index, &actor_unit);
                add_incident_to_queue(_string_id_incident_assist, actor_unit);
            }
        }
        }
    }
}

void incident_player_kill(
    long nullable_strong_killing_player_index,
    long nullable_strong_killing_object_index,
    c_game_team const & killing_team,
    long strong_dead_object_index,
    s_damage_reporting_info const & damage_reporting_info,
    bool killer_dealt_final_blow,
    bool betrayal,
    bool suppress_friendly_fire_incidents)
{
    assert_tag_debug_untracked_jul_11_2011(2308, nullable_strong_killing_object_index==NONE || object_try_and_get(nullable_strong_killing_object_index)!=NULL);
    assert_tag_debug_untracked_jul_11_2011(2309, nullable_strong_killing_player_index==k_player_index_none || player_try_and_get(nullable_strong_killing_player_index)!=NULL);
    assert_tag_debug_untracked_jul_11_2011(2310, object_try_and_get(strong_dead_object_index)!=NULL);

    unit_datum * parent = TEST_BIT(_object_type_mask_unit, object_get_type(strong_dead_object_index))
        ? static_cast<unit_datum *>(object_get_and_verify_type(strong_dead_object_index, _object_type_mask_unit))
        : NULL;
    long nullable_strong_dead_player_index = parent->unit.player_index;
    player_datum * filter = (nullable_strong_dead_player_index != NONE) ? player_get(nullable_strong_dead_player_index) : NULL;
    c_game_team group = game_get_object_team(strong_dead_object_index);
    assert_tag_debug_untracked_jul_11_2011(2322, nullable_strong_dead_player_index==k_player_index_none || player_try_and_get(nullable_strong_dead_player_index)!=NULL);

    e_damage_reporting_type suppress_flags = damage_reporting_info_get_type(damage_reporting_info);
    e_damage_reporting_modifier incident_type = damage_reporting_info_get_modifier(damage_reporting_info);
    e_damage_reporting_breakdown_type manager = damage_reporting_get_breakdown_type(suppress_flags);
    long slot = 0;
    t_incident_special_kill_flags mask;
    mask.clear();

    if (suppress_flags == _damage_reporting_type_teleporter)
    {
    }
    else if (nullable_strong_dead_player_index != NONE && filter->flags.test(_player_left_game_bit))
    {
        slot = _string_id_incident_player_quit;
    }
    else if (nullable_strong_killing_object_index == NONE && nullable_strong_killing_player_index == NONE)
    {
        if (suppress_flags == _damage_reporting_type_bomb_explosion)
        {
        }
        else
        {
            if (suppress_flags == _damage_reporting_type_unknown)
            {
                generate_event(_event_message, "player_rewards:incident:damage owner code is weak");
                vassert_tag_debug_untracked_jul_11_2011(2365, !g_assert_on_weak_damage_owner_code, "damage owner code is weak");
            }
            slot = _string_id_incident_guardian_kill;
        }
    }
    else if (nullable_strong_killing_player_index == NONE)
    {
    }
    else if (group == c_game_team() && parent != NULL && parent->unit.actor_index != NONE)
    {
        slot = _string_id_incident_wildlife_kill;
    }
    else if (nullable_strong_killing_player_index == nullable_strong_dead_player_index)
    {
        if (!suppress_friendly_fire_incidents)
        {
            slot = _string_id_incident_suicide;
        }
    }
    else if (nullable_strong_dead_player_index != NONE || (parent != NULL && parent->unit.actor_index != NONE))
    {
        if (betrayal || game_team_is_traitor(killing_team, group))
        {
            if (!suppress_friendly_fire_incidents)
            {
                slot = _string_id_incident_kill_betrayal;
            }
        }
        else
        {
            slot = _string_id_incident_kill;
            if (suppress_flags == _damage_reporting_type_unknown)
            {
                generate_event(_event_message, "player_rewards:incident:damage owner code is weak");
                vassert_tag_debug_untracked_jul_11_2011(2413, !g_assert_on_weak_damage_owner_code, "damage owner code is weak");
            }
        }
    }
    else if (TEST_BIT(1 << object_get_type(strong_dead_object_index), _object_type_vehicle) &&
        !game_team_is_not_enemy(killing_team, group) &&
        !parent->object.flags.test(static_cast<e_object_data_flags>(25)))
    {
        slot = _string_id_incident_enemy_vehicle_kill;
    }

    if (killer_dealt_final_blow)
    {
        if (manager == _damage_reporting_breakdown_type_melee)
        {
            if (incident_type == _damage_reporting_modifier_silent_melee)
            {
                mask.set(_incident_special_kill_stealth_kill, true);
            }
            else if (incident_type == _damage_reporting_modifier_fancy_assassination)
            {
                mask.set(_incident_special_kill_fancy_assassination, true);
            }
            else
            {
                mask.set(_incident_special_kill_melee, true);
            }
        }
        else if (suppress_flags == _damage_reporting_type_collision_damage || incident_type == _damage_reporting_modifier_collision_damage)
        {
            mask.set(_incident_special_kill_collision, true);
        }
        else if (manager == _damage_reporting_breakdown_type_grenade && incident_type == _damage_reporting_modifier_attached_damage)
        {
            mask.set(_incident_special_kill_grenade_stick, true);
        }
        else if (manager == _damage_reporting_breakdown_type_weapon && incident_type == _damage_reporting_modifier_attached_damage)
        {
            mask.set(_incident_special_kill_superdetonation, true);
        }

        if (incident_type == _damage_reporting_modifier_headshot)
        {
            mask.set(_incident_special_kill_headshot, true);
        }

        if (game_is_multiplayer())
        {
            if (!game_engine_are_players_tied() && game_engine_get_player_place(nullable_strong_dead_player_index) == 0)
            {
                mask.set(_incident_special_kill_leader_killed, true);
            }
            if (game_engine_has_teams() &&
                nullable_strong_dead_player_index != NONE &&
                game_engine_is_team_active(group.get_multiplayer_team()) &&
                game_engine_teams_get_number_of_players_alive(group.get_multiplayer_team()) == 1)
            {
                mask.set(_incident_special_kill_team_elimination_kill, true);
            }
            if (!game_engine_has_teams() && players_get_alive_count() == 2)
            {
                mask.set(_incident_special_kill_ffa_elimination_kill, true);
            }
        }
    }

    s_incident_metadata tail;
    incident_metadata_initialize(&tail);
    incident_metadata_set_cause_data_from_object_and_player(nullable_strong_killing_object_index, nullable_strong_killing_player_index, &tail);
    incident_metadata_set_effect_data_from_object_and_player(strong_dead_object_index, nullable_strong_dead_player_index, &tail);
    incident_metadata_set_damage_reporting_info(damage_reporting_info, &tail);
    incident_metadata_set_special_kill_flags(mask, &tail);

    incident_player_kill_add_built_in_specialized_incidents(
        slot,
        nullable_strong_killing_object_index,
        nullable_strong_killing_player_index,
        killing_team,
        nullable_strong_dead_player_index,
        strong_dead_object_index,
        betrayal,
        tail,
        mask,
        suppress_flags,
        killer_dealt_final_blow);

    if (slot != 0)
    {
        add_incident_to_queue(slot, tail);
    }

    if (nullable_strong_dead_player_index != NONE)
    {
        if (game_engine_debug_statborg)
        {
            char item[1024];
            damage_reporting_get_description(damage_reporting_info, item, sizeof(item));
            generate_event(_event_status, "player_rewards:incident:someone died from %s", item);
        }
        add_incident_to_queue(_string_id_incident_death, tail);
    }
}

void incident_process_kill(
    long strong_dead_object_index,
    long nullable_strong_killing_player_index,
    long nullable_strong_killing_object_index,
    c_game_team const & killing_team,
    s_damage_reporting_info const & damage_reporting_info,
    float damage_amount,
    bool suppress_friendly_fire_incidents)
{
    long side;
    bool stamp;
    bool suit;
    bool swap;
    long touch;
    long ring;
    bool trash;
    float vars;
    bool water;
    long write;
    long zone;
    assert_tag_debug_untracked_jul_11_2011(2554, strong_dead_object_index!=NONE);
    c_game_team remap = killing_team;
    if (object_try_and_get(nullable_strong_killing_object_index) == NULL)
    {
        nullable_strong_killing_object_index = NONE;
        if (nullable_strong_killing_player_index == NONE)
        {
            nullable_strong_killing_object_index = NONE;
            nullable_strong_killing_player_index = NONE;
            remap = c_game_team();
        }
    }

    unit_datum * position = static_cast<unit_datum *>(object_get_and_verify_type(strong_dead_object_index, _object_type_mask_unit));
    long nullable_strong_dead_player_index = position->unit.player_index;
    c_game_team game_team = game_get_object_team(strong_dead_object_index);
    zone = NONE;
    long tide = NONE;
    c_game_team final_killing_team;
    s_damage_reporting_info weight = damage_reporting_info;

    assert_tag_debug_untracked_jul_11_2011(2586, nullable_strong_dead_player_index==k_player_index_none || player_try_and_get(nullable_strong_dead_player_index)!=NULL);

    write = NONE;
    water = true;
    if (nullable_strong_killing_player_index != NONE && game_team_is_enemy(game_team, remap))
    {
        water = false;
    }

    suit = true;
    ring = NONE;
    side = game_time_get();
    vars = damage_amount;
    stamp = (nullable_strong_killing_player_index != NONE);
    trash = game_team_is_enemy(game_team, remap);
    touch = game_time_get() - game_seconds_to_ticks_round(6.0f);

    for (long pending = 0; pending < k_recent_damage_sources_per_unit; pending++)
    {
        bool item = false;
        s_unit_recent_damage_source const * node = &position->unit.recent_damage_sources[pending];
        c_game_team const * object_or_player_team_reference = NULL;
        float diff = object_get_damage_points(strong_dead_object_index, node->body_damage, node->shield_damage, false);
        long saved = node->game_time;

        if (node->player_index != NONE && node->player_index == nullable_strong_killing_player_index)
        {
            ring = pending;
            diff += damage_amount;
            saved = game_time_get();
            item = true;
            bool success = game_team_from_object_and_player(node->object_index, node->player_index, &object_or_player_team_reference);
            assert_tag_debug_untracked_jul_11_2011(2645, success);
        }
        else if (water && game_team_from_object_and_player(node->object_index, node->player_index, &object_or_player_team_reference))
        {
            item = true;
        }

        if (item && static_cast<unsigned long>(node->game_time) > static_cast<unsigned long>(touch))
        {
            bool root = false;
            assert_tag_debug_untracked_jul_11_2011(2665, object_or_player_team_reference);
            bool will_respond = game_team_is_enemy(game_team, *object_or_player_team_reference);
            bool quit = (node->player_index != NONE);

            if (will_respond == trash)
            {
                if (stamp == quit)
                {
                    if (g_guardian_kills_awarded_to_most_damage)
                    {
                        if (diff > vars)
                        {
                            root = true;
                        }
                    }
                    else if (saved > side)
                    {
                        root = true;
                    }
                }
                else if (quit)
                {
                    root = true;
                }
            }
            else if (will_respond)
            {
                root = true;
            }

            if (root)
            {
                write = pending;
                vars = diff;
                stamp = quit;
                trash = will_respond;
                side = saved;
                suit = ((nullable_strong_killing_player_index != NONE || nullable_strong_killing_object_index != NONE) &&
                    (nullable_strong_killing_player_index == NONE || node->player_index == nullable_strong_killing_player_index) &&
                    (nullable_strong_killing_object_index == NONE || node->object_index == nullable_strong_killing_object_index));
            }
        }
    }

    if (suit)
    {
        bool can_proceed = (object_try_and_get(nullable_strong_killing_object_index) != NULL);
        bool killer_player = (datum_try_and_get(player_data, nullable_strong_killing_player_index) != NULL);
        if (can_proceed || killer_player)
        {
            tide = can_proceed ? nullable_strong_killing_object_index : NONE;
            zone = killer_player ? nullable_strong_killing_player_index : NONE;
            final_killing_team = remap;
            weight = damage_reporting_info;
            write = NONE;
        }
    }

    if (write != NONE)
    {
        s_unit_recent_damage_source const * node = &position->unit.recent_damage_sources[write];
        weight = node->damage_reporting_info;
        bool batch = (object_try_and_get(node->object_index) != NULL);
        bool top = (datum_try_and_get(player_data, node->player_index) != NULL);
        if (batch || top)
        {
            tide = batch ? node->object_index : NONE;
            zone = top ? node->player_index : NONE;
            c_game_team const * tail;
            if (game_team_from_object_and_player(tide, zone, &tail))
            {
                final_killing_team = *tail;
            }
        }
    }

    if (zone == NONE && tide == NONE)
    {
        if (datum_try_and_get(player_data, nullable_strong_killing_player_index) != NULL)
        {
            tide = (object_try_and_get(nullable_strong_killing_object_index) != NULL) ? nullable_strong_killing_object_index : NONE;
            zone = nullable_strong_killing_player_index;
            final_killing_team = remap;
            weight = damage_reporting_info;
        }
        else if (object_try_and_get(nullable_strong_killing_object_index) != NULL)
        {
            tide = nullable_strong_killing_object_index;
            zone = NONE;
            final_killing_team = remap;
            weight = damage_reporting_info;
        }
        else
        {
            generate_event(_event_warning, "player_rewards:incident:could not find an object to contribute this kill to.");
            tide = NONE;
            zone = NONE;
            final_killing_team.build_from_multiplayer_team(_multiplayer_team_none);
            damage_reporting_info_build(&weight, damage_reporting_info.type, _damage_reporting_modifier_none);
        }
    }

    swap = false;
    if ((tide != NONE || zone != NONE) && !game_team_is_enemy(game_team, final_killing_team))
    {
        swap = true;
    }

    game_engine_object_killed(strong_dead_object_index, zone, tide, final_killing_team, weight);

    if (zone != NONE || nullable_strong_dead_player_index != NONE)
    {
        incident_player_kill(
            zone,
            tide,
            final_killing_team,
            strong_dead_object_index,
            weight,
            (zone == nullable_strong_killing_player_index),
            swap,
            suppress_friendly_fire_incidents);
    }

    if (g_bug_now_on_next_kill_text[0] != '\0')
    {
        create_and_upload_bug_files(g_bug_now_on_next_kill_text);
        g_bug_now_on_next_kill_text[0] = '\0';
    }

    process_incidents();
}

void s_incident_networked::encode(c_bitstream * packet, bool is_replicated) const
{
    packet->write_string_id("incident_name", incident_name);
    packet->write_flags("suppressed_flags", suppressed_flags);
    packet->write_index<16>("cause_player_index", metadata.cause_player_index);
    packet->write_index<16>("effect_player_index", metadata.effect_player_index);
    packet->write_enum("cause_multiplayer_team", metadata.cause_team_index);
    packet->write_enum("effect_multiplayer_team", metadata.effect_team_index);
    packet->write_enum("damage_reporting_info.type", metadata.damage_reporting_info.type);
    packet->write_enum("damage_reporting_info.modifier", metadata.damage_reporting_info.modifier);
    packet->write_flags("special_kill_type_flags", metadata.special_kill_flags);
    if (metadata.custom_value == 0)
    {
        packet->write_bool("custom_value_is_zero", true);
    }
    else
    {
        packet->write_bool("custom_value_is_zero", false);
        packet->write_integer("custom_value", metadata.custom_value, 16);
    }
    incident_identifier_encode(packet, incident_identifier);
}

bool s_incident_networked::decode(c_bitstream * packet, bool is_replicated)
{
    bool valid = true;
    packet->read_string_id("incident_name", &incident_name);
    packet->read_flags("suppressed_flags", &suppressed_flags);
    metadata.cause_player_index = packet->read_index<16>("cause_player_index");
    metadata.effect_player_index = packet->read_index<16>("effect_player_index");
    packet->read_enum("cause_multiplayer_team", &metadata.cause_team_index);
    packet->read_enum("effect_multiplayer_team", &metadata.effect_team_index);
    packet->read_enum("damage_reporting_info.type", &metadata.damage_reporting_info.type);
    packet->read_enum("damage_reporting_info.modifier", &metadata.damage_reporting_info.modifier);
    packet->read_flags("special_kill_type_flags", &metadata.special_kill_flags);
    if (packet->read_bool("custom_value_is_zero"))
    {
        metadata.custom_value = 0;
    }
    else
    {
        metadata.custom_value = static_cast<unsigned short>(packet->read_integer("custom_value", 16));
    }
    valid = valid && incident_identifier_decode(packet, &incident_identifier);
    return valid;
}

void incident_identifier_encode(c_bitstream * packet, long incident_identifier)
{
    packet->write_index<256>("incident_identifier", incident_identifier);
}

bool incident_identifier_decode(c_bitstream * packet, long * out_incident_identifier)
{
    bool valid = true;
    *out_incident_identifier = packet->read_index<256>("incident_identifier");
    return valid;
}

void incident_handle_script_verification(void)
{
    c_incident_iterator iterator;
    for (iterator.begin(); iterator.next(); )
    {
        s_incident_definition const * incident_definition = iterator.get_incident_definition();
        if (incident_definition->responses.count > 0)
        {
            for (long response_index = 0; response_index < incident_definition->responses.count; response_index++)
            {
                s_game_incident_response * response = static_cast<s_game_incident_response *>(tag_block_get_element_with_size(&incident_definition->responses, response_index, sizeof(s_game_incident_response)));
                response->internal_hs_script_index = NONE;
                if (response->hs_script != 0 && response->hs_script != -1)
                {
                    response->internal_hs_script_index = hs_find_script_by_name(response->hs_script, 0);
                    if (response->internal_hs_script_index == NONE)
                    {
                        generate_event(
                            _event_status,
                            "player_rewards:incident:Response script %s not found for incident %s",
                            string_id_get_string_const(response->hs_script),
                            string_id_get_string_const(incident_definition->name));
                    }
                    else
                    {
                        hs_script const * script = static_cast<hs_script const *>(tag_block_get_element_with_size(&global_scenario_get()->scripts, response->internal_hs_script_index, sizeof(hs_script)));
                        if (script->script_type != _hs_script_static)
                        {
                            generate_event(
                                _event_warning,
                                "player_rewards:incident:Response script %s for incident %s must be a static script",
                                string_id_get_string_const(response->hs_script),
                                string_id_get_string_const(incident_definition->name));
                            response->internal_hs_script_index = NONE;
                        }
                    }
                }
            }
        }
    }
}

long incident_get_player_kills_in_a_row(long player_index)
{
    long result = 0;
    long accumulator_index = incident_accumulator_get(player_index, _string_id_incident_kill);
    if (accumulator_index != NONE)
    {
        result = incident_globals->incident_accumulators[accumulator_index].counts[_incident_accumulator_reset_player_death];
    }
    return result;
}

void bug_now_on_next_kill(char const * bug_text)
{
    csstrnzcpy(g_bug_now_on_next_kill_text, bug_text, 255);
}

c_incident_networking::c_incident_networking(void) :
    m_outgoing_window(k_network_incident_outgoing_window_size),
    m_incoming_window(k_maximum_network_queued_incidents)
{
}

void c_incident_networking::reset(void)
{
    m_outgoing_window.reset(true, 0);
    m_incoming_window.reset(true, 0);
    m_waiting_for_first_incident = true;
    m_queued_incidents.set_memory(0);
}

void c_incident_networking::queue_and_network_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata, s_incident_definition const * incident_definition)
{
    bool never_network = false;
    bool always_network_to_everyone = false;
    assert_tag_debug_untracked_jul_11_2011(3179, !incident_globals->temporarily_disable_networking);
    if (incident_definition != NULL)
    {
        if (incident_definition->flags.test(_incident_definition_never_network_bit))
        {
            never_network = true;
        }
        if (incident_definition->flags.test(_incident_definition_always_network_to_everyone_bit))
        {
            always_network_to_everyone = true;
        }
    }

    if (!m_outgoing_window.full())
    {
        long sequence_number = m_outgoing_window.newest_sequence_number() + 1;
        long sequence_identifier = sequence_identifier_from_sequence_number(sequence_number);
        s_network_queued_incident * start = &m_queued_incidents[sequence_identifier];
        start->incident_name = incident_name;
        start->suppressed_flags = suppressed_flags;
        start->metadata = metadata;
        start->incident_identifier = sequence_identifier;
        postprocess_networked_incident_after_queue_insertion(start);
        m_outgoing_window.open(sequence_number);
        if (!never_network)
        {
            send_incident_to_clients(start, always_network_to_everyone);
        }
    }
    else
    {
        incident_event_with_information(_event_error, "Host failed to queue incident because outgoing window is full, incident discarded.", incident_name, metadata);
    }
}

void send_incident_to_clients(s_incident_networked const * incident, bool send_to_everyone)
{
    long player_response_list[k_network_maximum_players_per_session];
    long killing_player_ptr = 0;
    bool should_send = false;
    if (send_to_everyone)
    {
        c_player_in_game_iterator iterator;
        for (iterator.begin(); iterator.next() && static_cast<unsigned long>(killing_player_ptr) < k_network_maximum_players_per_session; )
        {
            long player_index = iterator.get_index();
            player_response_list[killing_player_ptr] = player_index;
            killing_player_ptr++;
        }
        should_send = true;
    }
    else
    {
        incident_build_player_response_list(incident, player_response_list, k_network_maximum_players_per_session, &killing_player_ptr);
        should_send = (killing_player_ptr > 0);
    }

    if (should_send)
    {
        simulation_action_incident(incident, player_response_list, killing_player_ptr);
        incident_event_with_information(_event_message, "dispatching", incident->incident_name, incident->metadata);
    }
    else
    {
        incident_event_with_information(_event_message, "suppressing networking", incident->incident_name, incident->metadata);
    }
}

void incident_build_player_response_list(s_incident_networked const * incident, long * player_response_list, long player_response_list_max_count, long * out_player_response_count)
{
    s_incident_definition const * builder = incident_globals_find_incident_by_name(incident->incident_name);
    assert_tag_debug_untracked_jul_11_2011(3008, player_response_list_max_count==k_maximum_players);
    *out_player_response_count = 0;
    if (builder != NULL)
    {
        c_player_in_game_iterator iterator;
        for (iterator.begin(); iterator.next() && *out_player_response_count < player_response_list_max_count; )
        {
            long inner = iterator.get_index();
            bool would_respond = false;
            if (inner == incident->metadata.cause_player_index)
            {
                would_respond = would_respond || handle_incident_would_produce_response(incident->incident_name, inner);
            }

            if (!would_respond)
            {
                for (long response_index = 0; !would_respond && response_index < builder->responses.count; response_index++)
                {
                    s_game_incident_response const * incident_response = static_cast<s_game_incident_response const *>(tag_block_get_element_with_size(&builder->responses, response_index, sizeof(s_game_incident_response)));
                    assert_tag_debug_untracked_jul_11_2011(3037, incident_response);
                    if (incident_response->game_engine_event != 0 && incident_response->game_engine_event != -1)
                    {
                        would_respond = game_engine_event_would_produce_response(inner, incident_response->game_engine_event, incident->metadata);
                    }
                }
            }

            if (would_respond)
            {
                player_response_list[*out_player_response_count] = inner;
                (*out_player_response_count)++;
            }
        }
    }
}

void c_incident_networking::handle_incident_from_network(s_incident_networked const * incident)
{
    long decoded_sequence_number = NONE;
    long sequence_identifier = NONE;
    if (m_waiting_for_first_incident)
    {
        decoded_sequence_number = minimally_offset_sequence_number_from_sequence_identifier(incident->incident_identifier);
        sequence_identifier = sequence_identifier_from_sequence_number(decoded_sequence_number);
        if (decoded_sequence_number <= m_incoming_window.trailing_edge() || m_incoming_window.newest_sequence_number() < decoded_sequence_number)
        {
            generate_event(_event_warning, "networking:incidents: repositioning window to account for out-of-range incident (old window #%d-#%d -> decoded #%d)",
                m_incoming_window.newest_sequence_number(), m_incoming_window.trailing_edge(), decoded_sequence_number);
        }
        else
        {
            generate_event(_event_message, "networking:incidents: repositioning window for first incident received after a reset (old window #%d-#%d -> decoded #%d)",
                m_incoming_window.newest_sequence_number(), m_incoming_window.trailing_edge(), decoded_sequence_number);
        }
        m_incoming_window.reset(true, (decoded_sequence_number + k_maximum_network_queued_incidents - 32) % k_maximum_network_queued_incidents);
        m_waiting_for_first_incident = false;
    }

    decoded_sequence_number = minimally_offset_sequence_number_from_sequence_identifier(incident->incident_identifier);
    sequence_identifier = sequence_identifier_from_sequence_number(decoded_sequence_number);
    if (decoded_sequence_number <= m_incoming_window.trailing_edge())
    {
        generate_event(_event_warning, "networking:incidents: discarding old and irrelevant incident (current window #%d-#%d -> decoded #%d)",
            m_incoming_window.newest_sequence_number(), m_incoming_window.trailing_edge(), decoded_sequence_number);
    }
    else
    {
        s_network_queued_incident * target = NULL;
        if (m_incoming_window.newest_sequence_number() < decoded_sequence_number)
        {
            while (m_incoming_window.newest_sequence_number() < decoded_sequence_number)
            {
                if (m_incoming_window.full())
                {
                    break;
                }
                long identifier;
                long next_sequence_number;
                next_sequence_number = m_incoming_window.newest_sequence_number() + 1;
                identifier = sequence_identifier_from_sequence_number(next_sequence_number);
                m_incoming_window.open(next_sequence_number);
                memset(&m_queued_incidents[identifier], 0, sizeof(s_network_queued_incident));
                m_queued_incidents[identifier].incident_identifier = identifier;
                target = &m_queued_incidents[identifier];
            }
        }
        else if (decoded_sequence_number >= m_incoming_window.oldest_sequence_number())
        {
            target = &m_queued_incidents[sequence_identifier];
        }

        if (target == NULL)
        {
            generate_event(_event_message, "networking:incidents: discarding incoming incident #%d, window is full (%d) (%d, %d]",
                decoded_sequence_number, m_incoming_window.current_size(), m_incoming_window.trailing_edge(), m_incoming_window.newest_sequence_number());
        }
        else if (target->flags.test(_network_queued_incident_pending_bit))
        {
            generate_event(_event_verbose, "networking:incidents: received duplicate incident #%d window (%d, %d]",
                decoded_sequence_number, m_incoming_window.trailing_edge(), m_incoming_window.newest_sequence_number());
            if (memcmp(incident, target, sizeof(s_incident_networked)) != 0)
            {
                generate_event(_event_error, "networking:incidents: received copy of incident [#%d] with different payload", decoded_sequence_number);
            }
        }
        else
        {
            memset(target, 0, sizeof(s_network_queued_incident));
            *static_cast<s_incident_networked *>(target) = *incident;
            postprocess_networked_incident_after_queue_insertion(target);
            generate_event(_event_verbose, "networking:incidents: stored incoming fragment #%d", decoded_sequence_number);
        }
    }
}

void c_incident_networking::dispatch_queued_incidents(bool dispatch_immediately)
{
    unsigned long short_delay_ticks;
    long current_time;
    unsigned long active;
    short_delay_ticks = static_cast<unsigned long>(game_seconds_to_ticks_real(0.15f));
    active = static_cast<unsigned long>(game_seconds_to_ticks_real(2.0f));
    current_time = game_time_get();
    c_sliding_window * window = &m_outgoing_window;
    if (game_is_predicted())
    {
        window = &m_incoming_window;
    }

    if (!window->empty())
    {
        for (long sequence_number = window->oldest_sequence_number(); sequence_number <= window->newest_sequence_number(); sequence_number++)
        {
            long entry = sequence_identifier_from_sequence_number(sequence_number);
            s_network_queued_incident * queued = &m_queued_incidents[entry];
            if (queued->flags.test(_network_queued_incident_pending_bit))
            {
                unsigned long delay_ticks = short_delay_ticks;
                if (queued->flags.test(_network_queued_incident_use_long_delay_bit))
                {
                    delay_ticks = active;
                }
                if (dispatch_immediately || static_cast<unsigned long>(current_time - queued->queued_game_time) >= static_cast<unsigned long>(delay_ticks))
                {
                    display_incident_begin();
                    display_incident_client_responses(queued->incident_name, queued->suppressed_flags, queued->metadata);
                    queued->flags.set(_network_queued_incident_pending_bit, false);
                    close_window_as_far_as_possible(window);
                    display_incident_end();
                }
            }
        }
    }
}

void c_incident_networking::promote_to_authority(void)
{
    m_outgoing_window.reset(true, m_incoming_window.newest_sequence_number());
    m_incoming_window.reset(true, 0);
}

void c_incident_networking::notify_player_deleted(long player_index)
{
    for (long index = 0; index < m_queued_incidents.get_count(); index++)
    {
        s_network_queued_incident * queued = &m_queued_incidents[index];
        if (queued->flags.test(_network_queued_incident_pending_bit))
        {
            if (queued->metadata.cause_player_index == player_index || queued->metadata.effect_player_index == player_index)
            {
                queued->flags.set(_network_queued_incident_pending_bit, false);
            }
        }
    }
}

void c_incident_networking::notify_player_changed_indices(long old_player_index, long new_player_index)
{
    for (long index = 0; index < m_queued_incidents.get_count(); index++)
    {
        s_network_queued_incident * queued = &m_queued_incidents[index];
        if (queued->flags.test(_network_queued_incident_pending_bit))
        {
            if (queued->metadata.cause_player_index == old_player_index)
            {
                queued->metadata.cause_player_index = new_player_index;
            }
            if (queued->metadata.effect_player_index == old_player_index)
            {
                queued->metadata.effect_player_index = new_player_index;
            }
        }
    }
}

void c_incident_networking::postprocess_networked_incident_after_queue_insertion(s_network_queued_incident * queued_incident)
{
    s_incident_definition const * incident_definition = incident_globals_find_incident_by_name(queued_incident->incident_name);
    bool use_long_delay = (incident_definition != NULL && incident_definition->flags.test(_incident_definition_use_long_delay_bit));
    long current_time = game_time_get();
    queued_incident->queued_game_time = current_time;
    queued_incident->flags.set(_network_queued_incident_pending_bit, true);
    queued_incident->flags.set(_network_queued_incident_use_long_delay_bit, use_long_delay);
}

void c_incident_networking::close_window_as_far_as_possible(c_sliding_window * window)
{
    if (!window->empty())
    {
        for (long sequence_number = window->oldest_sequence_number(); sequence_number <= window->newest_sequence_number(); sequence_number++)
        {
            long sequence_identifier = sequence_identifier_from_sequence_number(sequence_number);
            s_network_queued_incident * queued = &m_queued_incidents[sequence_identifier];
            if (queued->flags.test(_network_queued_incident_pending_bit))
            {
                break;
            }
            else
            {
                window->close(sequence_number);
            }
        }
    }
}

long c_incident_networking::minimally_offset_sequence_number_from_sequence_identifier(long sequence_identifier) const
{
    long initial;
    long trailing_edge = m_incoming_window.trailing_edge();
    long trailing_identifier = sequence_identifier_from_sequence_number(trailing_edge);
    long data = sequence_identifier - trailing_identifier;
    initial = NONE;
    if (data > 128)
    {
        data -= 256;
    }
    else if (data <= -128)
    {
        data += 256;
    }
    initial = trailing_edge + data;
    return initial;
}

long c_incident_networking::sequence_identifier_from_sequence_number(long sequence_number)
{
    return sequence_number & 0xFF;
}

long player_rewards_get_cookie_total_for_game(e_controller_index controller_index)
{
    long result;
    if (!game_is_playback())
    {
        result = player_rewards_get_cookie_total(controller_index) - incident_globals->cookie_totals_at_game_start[controller_index];
    }
    else
    {
        result = 0;
    }
    return result;
}

long compare_incident_identifier(void const * key, void const * element, void const * context)
{
    s_active_incident_definition_identifier const * key_id = static_cast<s_active_incident_definition_identifier const *>(key);
    s_active_incident_definition_identifier const * elem_id = static_cast<s_active_incident_definition_identifier const *>(element);
    return key_id->incident_name - elem_id->incident_name;
}

s_incident_definition const * incident_globals_find_incident_by_name(long incident_name)
{
    s_incident_definition const * return_incident_definition = NULL;
    s_active_incident_definition_identifier key = {};
    key.incident_name = incident_name;
    long index = binary_search_elements(
        &key,
        incident_globals->active_incident_definitions.get_elements(),
        incident_globals->active_incident_definition_count,
        sizeof(s_active_incident_definition_identifier),
        compare_incident_identifier,
        NULL);
    if (index != NONE)
    {
        return_incident_definition = incident_get_incident_definition(
            incident_globals->active_incident_definitions[index].incident_globals_index,
            incident_globals->active_incident_definitions[index].incident_index);
        assert_tag_debug_untracked_jul_11_2011(3584, return_incident_definition!=NULL);
    }
    if (return_incident_definition == NULL)
    {
        return_incident_definition = get_default_incident_definition();
    }
    return return_incident_definition;
}

bool player_holding_achievement_oddball(long player_index)
{
    bool result = false;
    player_datum const * player = static_cast<player_datum const *>(datum_get(player_data, player_index));
    if (player->unit_index != NONE)
    {
        unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(player->unit_index, 0x1003));
        for (long value = 0; value < k_maximum_weapon_objects_per_unit; value++)
        {
            long weapon_index = unit->unit.weapon_object_indices[value];
            if (weapon_index != NONE && object_has_multiplayer_properties(weapon_index))
            {
                s_multiplayer_object_properties const * span;
                object_datum const * weapon;
                weapon = static_cast<object_datum const *>(object_get_and_verify_type(weapon_index, 4));
                span = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(weapon_index, &weapon->object.multiplayer));
                if (span->flags.test(_multiplayer_object_achievement_oddball_bit))
                {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}
