/* ---------- headers */

#include "omaha\game\fire_teams.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_debug.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_player.h"
#include "omaha\ai\ai_script.h"
#include "omaha\ai\squads.h"
#include "omaha\ai\stimulus.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game_time.h"
#include "omaha\game\players.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\interface.h"
#include "omaha\main\main.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\font_cache.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\fire_teams.cpp"

/* ---------- globals */

void __tls_set_g_fire_team_data_allocator(void * address)
{
    data_set_new_base_address(&fire_team_data, static_cast<s_data_array *>(address));
}

char const * directive_type_names[k_directive_type_count] =
{
    "NONE",
    "Hold",
    "Regroup",
    "Objective",
    "Acquire",
    "Target",
};

static float const k_default_max_squad_absorb_distance = 15.0f;
static float const k_ai_member_dead_timeout = 1.5f;
static float const k_ai_member_state_timeout = 1.5f;

long g_fire_team_num_strings = 0;
bool debug_fire_teams = false;
t_restricted_allocation_manager<4, 0, 0, &__tls_set_g_fire_team_data_allocator> g_fire_team_data_allocator;
c_static_string<256> g_fire_team_status_strings[k_maximum_fire_teams];
__declspec(thread) s_data_array * fire_team_data = NULL;

/* ---------- public code */

void fire_teams_initialize(void)
{
#line 105
    fire_team_data = data_new("fire team", k_maximum_fire_teams, sizeof(fire_team_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 105, &g_fire_team_data_allocator);
    assert_tag_debug_untracked_jul_11_2011(106, fire_team_data);
    g_fire_team_num_strings = 0;
}

void fire_teams_dispose(void)
{
}

void fire_teams_initialize_for_new_map(void)
{
    data_make_valid(fire_team_data);
}

void fire_teams_dispose_from_old_map(void)
{
    data_make_invalid(fire_team_data);
}

void fire_teams_handle_deleted_actor(long actor_index)
{
    fire_team_iterator iterator;
    fire_team_iterator_new(&iterator);
    while (fire_team_iterator_next(&iterator))
    {
        fire_team_handle_removed_actor(iterator.index, actor_index);
    }
}

void fire_team_handle_removed_actor(long fire_team_index, long actor_index)
{
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
    if (fire_team->pending_directive_unit == actor->unit_index)
    {
        fire_team->pending_directive_unit = NONE;
    }
    if (fire_team->current_directive_unit == actor->unit_index)
    {
        fire_team->current_directive_unit = NONE;
    }
    if (fire_team->directive.ai_directive_index != NONE)
    {
        ai_directive_handle_deleted_actor(fire_team->directive.ai_directive_index, actor_index);
    }
    if (fire_team->pending_directive.ai_directive_index != NONE)
    {
        ai_directive_handle_deleted_actor(fire_team->pending_directive.ai_directive_index, actor_index);
    }
    long ai_member_index = fire_team_find_ai_member(fire_team_index, actor_index);
    if (ai_member_index != NONE)
    {
        s_fire_team_ai_member * member = &fire_team->ai_members[ai_member_index];
        if (member->member_state != _fireteam_member_state_dead)
        {
            fire_team_remove_ai_member(fire_team_index, ai_member_index);
        }
    }
}

void fire_teams_handle_deleted_object(long object_index)
{
    struct object_datum * unit_obj;
    if (TEST_BIT(_object_type_mask_unit, object_get_type(object_index)))
    {
        unit_obj = static_cast<struct object_datum *>(object_get_and_verify_type(object_index, _object_type_mask_unit));
        if (unit_obj->unit.m_unknown_1BC != NONE)
        {
            fire_teams_handle_deleted_actor(unit_obj->unit.m_unknown_1BC);
        }
    }

    fire_team_iterator iterator;
    fire_team_iterator_new(&iterator);
    fire_team_datum * fire_team;
    while ((fire_team = fire_team_iterator_next(&iterator)) != NULL)
    {
        if (fire_team->directive.ai_directive_index != NONE)
        {
            ai_directive_handle_deleted_object(fire_team->directive.ai_directive_index, object_index);
        }
        if (fire_team->pending_directive.ai_directive_index != NONE)
        {
            ai_directive_handle_deleted_object(fire_team->pending_directive.ai_directive_index, object_index);
        }
        if (fire_team->directive.object_index == object_index)
        {
            if (fire_team->directive.type != _directive_target)
            {
                fire_team_clear_directive(&fire_team->directive);
            }
            else
            {
                fire_team->directive.object_index = NONE;
            }
        }
        if (fire_team->pending_directive.object_index == object_index)
        {
            fire_team_clear_directive(&fire_team->pending_directive);
        }
    }
}

void fire_teams_handle_deleted_player(long player_index)
{
#line 240
    assert_tag_debug_untracked_jul_11_2011(240, player_index != NONE);
    if (player_index != NONE)
    {
        short player_state_index = ai_player_index_get(player_index);
#line 245
        assert_tag_debug_untracked_jul_11_2011(245, player_state_index != NONE);
        if (player_state_index != NONE)
        {
            ai_player_state * player_state = &g_ai_players[player_state_index];
            if (player_state->fire_team_index != NONE)
            {
                long fire_team_index = player_state->fire_team_index;
                fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
                fire_team_detach_player(player_index);
                if (fire_team->first_ai_player_state_index == NONE)
                {
                    while (fire_team->first_squad_index != NONE)
                    {
                        long squad_index = fire_team->first_squad_index;
                        fire_team_detach_squad(squad_index);
                        if (fire_team->m_unknown_0C != NONE && fire_team->m_unknown_0C != squad_index)
                        {
                            ai_scripting_migrate(0x20000000 | DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index), 0x20000000 | DATUM_INDEX_TO_ABSOLUTE_INDEX(fire_team->m_unknown_0C));
                        }
                    }
                    for (long member_index = 0; member_index < fire_team->ai_member_count; member_index++)
                    {
                        s_fire_team_ai_member * member = &fire_team->ai_members[member_index];
#line 279
                        assert_tag_debug_untracked_jul_11_2011(279, member->member_state==_fireteam_member_state_dead);
                    }
                    if (fire_team->regroup_directive_active)
                    {
                        fire_team_deactivate_regroup_directive(fire_team_index, false);
                    }
                    fire_team_delete(fire_team_index);
                }
            }
        }
    }
}

void fire_teams_handle_killed_player(long player_index)
{
#line 299
    assert_tag_debug_untracked_jul_11_2011(299, player_index != NONE);
    if (player_index != NONE)
    {
        short player_state_index = ai_player_index_get(player_index);
#line 304
        assert_tag_debug_untracked_jul_11_2011(304, player_state_index != NONE);
        if (player_state_index != NONE)
        {
            ai_player_state * player_state = &g_ai_players[player_state_index];
            if (player_state->fire_team_index != NONE && player_state->next_fire_team_player_state_index == NONE)
            {
                long fire_team_index = player_state->fire_team_index;
                fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
                if (fire_team->m_unknown_0C != NONE)
                {
                    fire_team_squad_iterator iterator;
                    fire_team_squad_iterator_new(&iterator, fire_team_index);
                    while (fire_team_squad_iterator_next(&iterator))
                    {
                        if (fire_team->m_unknown_0C != iterator.current_squad_index)
                        {
                            ai_scripting_migrate(0x20000000 | DATUM_INDEX_TO_ABSOLUTE_INDEX(iterator.current_squad_index), 0x20000000 | DATUM_INDEX_TO_ABSOLUTE_INDEX(fire_team->m_unknown_0C));
                        }
                    }
                }
            }
        }
    }
}

void fire_team_notify_actor_joined(long fire_team_index, long actor_index)
{
#line 341
    assert_tag_debug_untracked_jul_11_2011(341, fire_team_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(342, actor_index != NONE);
    fire_team_datum * ft_ptr = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    bool ok = true;
    long member_idx = fire_team_find_ai_member(fire_team_index, actor_index);
    if (member_idx != NONE || ft_ptr->ai_member_count >= 16)
    {
        ok = false;
    }
    if (ok)
    {
        actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
        bool duplicate = true;
        long attempt = 0;
        while (duplicate && static_cast<unsigned long>(attempt) < 8)
        {
            duplicate = false;
            long visible_name = object_get_visible_name_index(actor->unit_index);
            for (long i = 0; i < ft_ptr->ai_member_count; i++)
            {
                s_fire_team_ai_member * member = &ft_ptr->ai_members[i];
                if (member->member_state != _fireteam_member_state_dead)
                {
                    actor_datum * existing_actor = static_cast<actor_datum *>(datum_get(actor_data, member->actor_index));
                    long existing_name = object_get_visible_name_index(existing_actor->unit_index);
                    if (visible_name != NONE && existing_name == visible_name)
                    {
                        duplicate = true;
                    }
                }
            }
            if (duplicate)
            {
                actor->m_unknown_20 = actor->m_unknown_20 + 1;
            }
            attempt++;
        }
        {
            s_fire_team_ai_member * new_member = &ft_ptr->ai_members[ft_ptr->ai_member_count];
            ft_ptr->ai_member_count++;
            new_member->clear();
            new_member->actor_index = actor_index;
            new_member->member_state = _fireteam_member_state_1;
            new_member->state_time = game_time_get();
            new_member->unit_index = actor->m_unknown_20;
            long leader_unit_index = fire_team_get_leader_unit_index(fire_team_index);
            actor_dialogue_event(actor_index, 103, leader_unit_index, NULL);

            struct object_datum * unit_ptr = static_cast<struct object_datum *>(object_try_and_get_and_verify_type(actor->unit_index, _object_type_mask_unit));
            s_object_definition * unit = static_cast<s_object_definition *>(tag_get('unit', unit_ptr->object.definition_index));
            real_point3d actor_position = { 0.0f };
            unit_get_body_position(actor->unit_index, &actor_position);

            {
                c_datamine datamine(0, "fireteam member join", 2, "fireteam", "membership");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_string("actor type", (unit && unit->model_definition_index == NONE) ? "unknown" : data_mine_get_tag_name(unit->model_definition_index));
                datamine.add_point("actor position", &actor_position);
            }
        }
    }
}

void s_fire_team_ai_member::clear(void)
{
    unit_index = NONE;
    actor_index = NONE;
    state_time = NONE;
    member_state = _fireteam_member_state_none;
}

void fire_team_notify_actor_damaged(long fire_team_index, long actor_index, float damage, long attacker_unit_index)
{
#line 438
    assert_tag_debug_untracked_jul_11_2011(438, actor_index != NONE);
    actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
    if (actor->m_unknown_454 >= k_cosine60 && actor->m_unknown_454 - damage < k_cosine60)
    {
        actor_dialogue_event(actor_index, 104, attacker_unit_index, NULL);
    }
}

void fire_team_notify_actor_died(long fire_team_index, long actor_index)
{
#line 453
    assert_tag_debug_untracked_jul_11_2011(453, actor_index != NONE);
    long closest_actor_index = fire_team_get_closest_actor_to_leader(fire_team_index);
    long killer_unit_index = NONE;
    actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
    if (actor->unit_index)
    {
        struct object_datum * unit = static_cast<struct object_datum *>(object_get_and_verify_type(actor->unit_index, _object_type_mask_unit));
        long latest_time = NONE;
        for (long i = 0; i < 4; i++)
        {
            long time = unit->unit.recent_damage[i].m_unknown_00;
            long attacker = unit->unit.recent_damage[i].m_unknown_0C;
            if (attacker != NONE && time > latest_time)
            {
                killer_unit_index = attacker;
            }
        }
    }
    if (closest_actor_index != NONE)
    {
        actor_dialogue_event(closest_actor_index, 105, killer_unit_index, NULL);
    }
    data_mine_insert_fireteam_member_death(actor->unit_index, killer_unit_index);
    {
        long member_index = fire_team_find_ai_member(fire_team_index, actor_index);
        if (member_index != NONE)
        {
            fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
            s_fire_team_ai_member * member = &fire_team->ai_members[member_index];
#line 497
            assert_tag_debug_untracked_jul_11_2011(497, member->member_state!=_fireteam_member_state_dead);
            member->member_state = _fireteam_member_state_dead;
            member->state_time = game_time_get();
        }
    }
}

void data_mine_insert_fireteam_member_death(long victim_unit_index, long killer_unit_index)
{
    if (victim_unit_index != NONE)
    {
        struct object_datum * target_unit = static_cast<struct object_datum *>(object_try_and_get_and_verify_type(victim_unit_index, _object_type_mask_unit));
        struct object_datum * killer_unit = static_cast<struct object_datum *>(object_try_and_get_and_verify_type(killer_unit_index, _object_type_mask_unit));
        long victim_vehicle = NONE;
        long attacker_ride_def = NONE;
        real_point3d killer_pos_3d = { 0.0f };
        real_point3d victim_position = { 0.0f };
        s_object_definition * victim_unit_def = NULL;
        s_object_definition * attacker_tag_def = NULL;
        long killer_player_index = NONE;
        player_datum * attacker_plyr = NULL;

        if (target_unit)
        {
            victim_unit_def = static_cast<s_object_definition *>(tag_get('unit', target_unit->object.definition_index));
            unit_get_body_position(victim_unit_index, &victim_position);
            if (target_unit->unit.m_unknown_32E != NONE && target_unit->object.parent_object_index != NONE)
            {
                struct object_datum * parent_obj = static_cast<struct object_datum *>(object_get_and_verify_type(target_unit->object.parent_object_index, -1));
                victim_vehicle = parent_obj->object.definition_index;
            }
        }
        if (killer_unit)
        {
            unit_get_body_position(killer_unit_index, &killer_pos_3d);
            if (killer_unit->unit.m_unknown_32E != NONE && killer_unit->object.parent_object_index != NONE)
            {
                struct object_datum * parent_obj = static_cast<struct object_datum *>(object_get_and_verify_type(killer_unit->object.parent_object_index, -1));
                attacker_ride_def = parent_obj->object.definition_index;
            }
            killer_player_index = killer_unit->unit.m_unknown_1CC;
            attacker_tag_def = static_cast<s_object_definition *>(tag_get('unit', killer_unit->object.definition_index));
            if (killer_player_index != NONE)
            {
                attacker_plyr = static_cast<player_datum *>(datum_try_and_get(player_data, killer_unit->unit.m_unknown_1CC));
            }
        }

        if (killer_player_index != NONE)
        {
            c_datamine datamine(0, "fireteam member death by player", 2, "fireteam", "membership");
            data_mine_usability_add_basic_information(&datamine);
            datamine.add_string("actor type", !victim_unit_def ? "really unknown" : (victim_unit_def->model_definition_index == NONE ? "unknown" : data_mine_get_tag_name(victim_unit_def->model_definition_index)));
            datamine.add_point("actor position", &victim_position);
            datamine.add_string("actor vehicle", (victim_vehicle == NONE) ? "none" : data_mine_get_tag_name(victim_vehicle));
            datamine.add_long("killer player index", !attacker_plyr ? NONE : static_cast<long>(attacker_plyr->machine_input_user_index));
            datamine.add_point("killer position", &killer_pos_3d);
            datamine.add_string("killer vehicle", (attacker_ride_def == NONE) ? "none" : data_mine_get_tag_name(attacker_ride_def));
        }
        else
        {
            c_datamine datamine(0, "fireteam member death by actor", 2, "fireteam", "membership");
            data_mine_usability_add_basic_information(&datamine);
            datamine.add_string("actor type", !victim_unit_def ? "really unknown" : (victim_unit_def->model_definition_index == NONE ? "unknown" : data_mine_get_tag_name(victim_unit_def->model_definition_index)));
            datamine.add_point("actor position", &victim_position);
            datamine.add_string("actor vehicle", (victim_vehicle == NONE) ? "none" : data_mine_get_tag_name(victim_vehicle));
            datamine.add_string("killer actor name", !attacker_tag_def ? "really unknown" : (attacker_tag_def->model_definition_index == NONE ? "unknown" : data_mine_get_tag_name(attacker_tag_def->model_definition_index)));
            datamine.add_point("killer position", &killer_pos_3d);
            datamine.add_string("killer vehicle", (attacker_ride_def == NONE) ? "none" : data_mine_get_tag_name(attacker_ride_def));
        }
    }
}

void fire_team_remove_ai_member(long fire_team_index, long ai_member_index)
{
#line 616
    assert_tag_debug_untracked_jul_11_2011(616, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
#line 619
    assert_tag_debug_untracked_jul_11_2011(619, ai_member_index < fire_team->ai_member_count);
    if (ai_member_index < fire_team->ai_member_count)
    {
        for (long i = ai_member_index + 1; i < fire_team->ai_member_count; i++)
        {
            fire_team->ai_members[i - 1] = fire_team->ai_members[i];
        }
        fire_team->ai_member_count--;
    }
}

long fire_team_find_ai_member(long fire_team_index, long actor_index)
{
#line 637
    assert_tag_debug_untracked_jul_11_2011(637, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    long result = NONE;
    for (long i = 0; i < fire_team->ai_member_count; i++)
    {
        s_fire_team_ai_member * member = &fire_team->ai_members[i];
        if (member->actor_index == actor_index)
        {
            result = i;
            break;
        }
    }
    return result;
}

void fire_team_deactivate_regroup_directive(long fire_team_index, bool dialogue)
{
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
#line 752
    assert_tag_debug_untracked_jul_11_2011(752, fire_team->regroup_directive_active == true);
    if (!data_is_empty(stimulus_data))
    {
        if (fire_team->regroup_stimulus_index != NONE)
        {
            stimulus_remove(fire_team->regroup_stimulus_index);
            fire_team->regroup_stimulus_index = NONE;
        }
    }
    fire_team->regroup_directive_active = false;
    fire_team->pending_directive_start_time = NONE;
    if (dialogue)
    {
        long closest_actor = fire_team_get_closest_actor_to_leader(fire_team_index);
        if (closest_actor != NONE)
        {
            actor_dialogue_event(closest_actor, 97, NONE, NULL);
        }
    }
}

void fire_teams_reset(void)
{
    fire_team_iterator iterator;
    fire_team_iterator_new(&iterator);
    while (fire_team_datum * fire_team = fire_team_iterator_next(&iterator))
    {
        fire_team->next_directive_target_object_index = NONE;
        fire_team->pending_directive_unit = NONE;
        fire_team->current_directive_unit = NONE;
        if (fire_team->regroup_directive_active)
        {
            fire_team_deactivate_regroup_directive(iterator.index, false);
        }
        if (!data_is_empty(ai_directive_data))
        {
            if (fire_team->directive.ai_directive_index != NONE)
            {
                ai_directive_deactivate(fire_team->directive.ai_directive_index, NONE);
            }
            if (fire_team->pending_directive.ai_directive_index != NONE)
            {
                ai_directive_deactivate(fire_team->pending_directive.ai_directive_index, 0);
            }
        }
        fire_team->regroup_directive_active = false;
        fire_team->pending_directive_start_time = NONE;
        fire_team->directive.clear();
        fire_team->pending_directive.clear();
        fire_team->ai_member_count = 0;
    }
}

void fire_team_directive::clear(void)
{
    type = _directive_none;
    start_time = NONE;
    ai_directive_index = NONE;
    object_index = NONE;
}

void fire_teams_update(void)
{
    fire_team_iterator iterator;
    fire_team_iterator_new(&iterator);
    fire_team_datum * fire_team;
    while ((fire_team = fire_team_iterator_next(&iterator)) != NULL)
    {
        fire_team_update_ai_member_list(iterator.index);
    }
}

void fire_team_update_ai_member_list(long fire_team_index)
{
#line 658
    assert_tag_debug_untracked_jul_11_2011(658, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    for (long i = fire_team->ai_member_count - 1; i >= 0; i--)
    {
        s_fire_team_ai_member * member = &fire_team->ai_members[i];
        if (member->member_state == _fireteam_member_state_dead)
        {
            float elapsed = game_ticks_to_seconds(static_cast<float>(game_time_get() - member->state_time));
            if (elapsed > k_ai_member_dead_timeout)
            {
                fire_team_remove_ai_member(fire_team_index, i);
            }
        }
        else if (member->member_state == _fireteam_member_state_3)
        {
            float elapsed = game_ticks_to_seconds(static_cast<float>(game_time_get() - member->state_time));
            if (elapsed > k_ai_member_state_timeout)
            {
                member->member_state = _fireteam_member_state_1;
            }
        }
    }
}

long fire_team_new(void)
{
    long fire_team_index = datum_new(fire_team_data);
    if (fire_team_index != NONE)
    {
        fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
        fire_team->first_squad_index = NONE;
        fire_team->first_ai_player_state_index = NONE;
        fire_team->m_unknown_0C = NONE;
        fire_team->actor_max = 8;
        fire_team->m_unknown_10 = 0;
        fire_team->pending_directive_unit = NONE;
        fire_team->current_directive_unit = NONE;
        fire_team->next_directive_target_object_index = NONE;
        fire_team->regroup_stimulus_index = NONE;
        fire_team->max_squad_absorb_distance = 0.0f;
        fire_team->regroup_directive_active = false;
        fire_team->pending_directive_start_time = NONE;
        fire_team->directive.clear();
        fire_team->pending_directive.clear();
        fire_team->ai_member_count = 0;
    }
    return fire_team_index;
}

void fire_team_delete(long fire_team_index)
{
#line 1055
    assert_tag_debug_untracked_jul_11_2011(1055, fire_team_index != NONE);
    if (fire_team_index != NONE)
    {
        fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
#line 1061
        assert_tag_debug_untracked_jul_11_2011(1061, fire_team->first_ai_player_state_index == NONE);
        assert_tag_debug_untracked_jul_11_2011(1062, fire_team->first_squad_index == NONE);
        datum_delete(fire_team_data, fire_team_index);
    }
}

bool fire_team_datum_available_to_current_thread(void)
{
    return fire_team_data != NULL;
}

long fire_team_get_pending_directive_selected_member_unit_index(long fire_team_index)
{
    long unit_index = NONE;
#line 1079
    assert_tag_debug_untracked_jul_11_2011(1079, fire_team_index!=NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    if (fire_team->pending_directive.ai_directive_index != NONE)
    {
        ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, fire_team->pending_directive.ai_directive_index));
        if (ai_directive->selected_score_index != NONE)
        {
            long actor_index = ai_directive->scores[ai_directive->selected_score_index].actor_index;
            if (actor_index != NONE)
            {
                actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
                unit_index = actor->unit_index;
            }
        }
    }
    return unit_index;
}

bool fire_team_contains_alive_actors(long fire_team_index)
{
    bool contains = false;
    fire_team_actor_iterator iterator;
    fire_team_actor_iterator_new(&iterator, fire_team_index);
    if (fire_team_actor_iterator_next(&iterator))
    {
        contains = true;
    }
    return contains;
}

short fire_team_get_alive_actor_count(long fire_team_index)
{
#line 1119
    assert_tag_debug_untracked_jul_11_2011(1119, fire_team_index != NONE);
    short count = 0;
    squad_datum * squad_ptr = NULL;
    fire_team_squad_iterator iterator;
    fire_team_squad_iterator_new(&iterator, fire_team_index);
    while ((squad_ptr = fire_team_squad_iterator_next(&iterator)) != NULL)
    {
        count += squad_ptr->alive_actor_count;
    }
    return count;
}

short fire_team_get_total_actor_count(long fire_team_index)
{
#line 1136
    assert_tag_debug_untracked_jul_11_2011(1136, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    return static_cast<short>(fire_team->ai_member_count);
}

long fire_team_get_actor_max(long fire_team_index)
{
#line 1145
    assert_tag_debug_untracked_jul_11_2011(1145, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    return fire_team->actor_max;
}

bool fire_team_is_full(long fire_team_index)
{
#line 1154
    assert_tag_debug_untracked_jul_11_2011(1154, fire_team_index != NONE);
    short total = fire_team_get_total_actor_count(fire_team_index);
    short max_count = static_cast<short>(fire_team_get_actor_max(fire_team_index));
    bool full = (total >= max_count);
    return full;
}

float fire_team_get_max_squad_absorb_distance(long fire_team_index)
{
#line 1164
    assert_tag_debug_untracked_jul_11_2011(1164, fire_team_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    float distance = fire_team->max_squad_absorb_distance;
    if (distance <= 0.0f)
    {
        distance = k_default_max_squad_absorb_distance;
    }
    return distance;
}

bool fire_team_attach_squad(long fire_team_index, long squad_index)
{
#line 1180
    assert_tag_debug_untracked_jul_11_2011(1180, fire_team_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(1181, squad_index != NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    squad_datum * squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index)));
    s_scenario_squad_datum * scenario_squad = static_cast<s_scenario_squad_datum *>(tag_block_get_element_with_size(&global_scenario_get()->squads, DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index), sizeof(s_scenario_squad_datum)));
    bool success = true;
    {
        squad_datum * member_squad = NULL;
        fire_team_squad_iterator iterator;
        fire_team_squad_iterator_new(&iterator, fire_team_index);
        while ((member_squad = fire_team_squad_iterator_next(&iterator)) != NULL)
        {
#line 1196
            vassert_tag_debug_untracked_jul_11_2011(1196, member_squad != squad, "Squad already exists in the fireteam");
            if (member_squad == squad)
            {
                success = false;
                break;
            }
        }
    }
    if (success)
    {
        squad->next_fire_team_squad_index = fire_team->first_squad_index;
        fire_team->first_squad_index = squad_index;
        squad->fire_team_index = fire_team_index;
        if (squad->m_unknown_94 == NONE)
        {
            if (VALID_INDEX(scenario_squad->initial_objective_index, global_scenario_get()->objectives.count))
            {
                short task_index = NONE;
                s_scenario_objective_datum * objective = static_cast<s_scenario_objective_datum *>(tag_block_get_element_with_size(&global_scenario_get()->objectives, scenario_squad->initial_objective_index, sizeof(s_scenario_objective_datum)));
                if (VALID_INDEX(scenario_squad->initial_objective_task_index, objective->tasks.count))
                {
                    task_index = scenario_squad->initial_objective_task_index;
                }
                squad_set_objective(squad_index, scenario_squad->initial_objective_index, task_index, false);
            }
        }
        squad_activate(squad_index);
        {
            squad_actor_iterator actor_iterator;
            squad_actor_iterator_new(&actor_iterator, squad_index, false);
            while (squad_actor_iterator_next(&actor_iterator))
            {
                fire_team_notify_actor_joined(fire_team_index, actor_iterator.current_actor_index);
            }
        }
    }
    return success;
}

bool fire_team_detach_squad(long squad_index)
{
#line 1251
    assert_tag_debug_untracked_jul_11_2011(1251, squad_index != NONE);
    bool success = false;
    if (squad_index != NONE)
    {
        squad_datum * squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index)));
        if (squad->fire_team_index != NONE)
        {
            long fire_team_index = squad->fire_team_index;
            fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
            long * link = &fire_team->first_squad_index;
            while (*link != NONE && *link != squad_index)
            {
                squad_datum * next_squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(*link)));
                link = &next_squad->next_fire_team_squad_index;
            }
#line 1274
            vassert_tag_debug_untracked_jul_11_2011(1274, *link != NONE, "squad didn't exist in the fire team");
            if (*link != NONE)
            {
                *link = squad->next_fire_team_squad_index;
                squad->fire_team_index = NONE;
                squad->next_fire_team_squad_index = NONE;
                success = true;
            }
            {
                squad_actor_iterator actor_iterator;
                squad_actor_iterator_new(&actor_iterator, squad_index, false);
                while (squad_actor_iterator_next(&actor_iterator))
                {
                    long member_index = fire_team_find_ai_member(fire_team_index, actor_iterator.current_actor_index);
                    if (member_index != NONE)
                    {
                        fire_team_remove_ai_member(fire_team_index, member_index);
                    }
                }
            }
        }
    }
    return success;
}

bool fire_team_attach_player(long fire_team_index, long player_index)
{
#line 1311
    assert_tag_debug_untracked_jul_11_2011(1311, player_index != NONE);
    bool success = true;
    if (player_index != NONE)
    {
        short player_state_index = ai_player_index_get(player_index);
        if (player_state_index != NONE)
        {
            fire_team_datum * fire_team_ptr = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
            ai_player_state * player_state = &g_ai_players[player_state_index];
            player_datum * player_iter = NULL;
            player_datum * target_player_datum = static_cast<player_datum *>(datum_get(player_data, player_index));
            fire_team_player_iterator iterator;
            fire_team_player_iterator_new(&iterator, fire_team_index);
            while ((player_iter = fire_team_player_iterator_next(&iterator)) != NULL)
            {
#line 1332
                vassert_tag_debug_untracked_jul_11_2011(1332, player_iter != target_player_datum, "Player has already been added to the fire team");
                if (player_iter == target_player_datum)
                {
                    success = false;
                    break;
                }
            }
            if (success)
            {
                player_state->next_fire_team_player_state_index = fire_team_ptr->first_ai_player_state_index;
                fire_team_ptr->first_ai_player_state_index = player_state_index;
                player_state->fire_team_index = fire_team_index;
            }
        }
    }
    return success;
}

bool fire_team_detach_player(long player_index)
{
#line 1358
    assert_tag_debug_untracked_jul_11_2011(1358, player_index != NONE);
    bool success = false;
    if (player_index != NONE)
    {
        short player_state_index = ai_player_index_get(player_index);
        if (player_state_index != NONE)
        {
            ai_player_state * player_state = &g_ai_players[player_state_index];
            if (player_state->fire_team_index != NONE)
            {
                fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, player_state->fire_team_index));
                short * state_ptr = &fire_team->first_ai_player_state_index;
                while (*state_ptr != NONE && *state_ptr != player_state_index)
                {
                    state_ptr = &g_ai_players[*state_ptr].next_fire_team_player_state_index;
#line 1379
                    vassert_tag_debug_untracked_jul_11_2011(1379, *state_ptr != NONE, "broken fire team player list");
                }
#line 1383
                vassert_tag_debug_untracked_jul_11_2011(1383, *state_ptr != NONE, "player didn't exist in the fire team");
                if (*state_ptr != NONE)
                {
                    *state_ptr = player_state->next_fire_team_player_state_index;
                    player_state->fire_team_index = NONE;
                    player_state->next_fire_team_player_state_index = NONE;
                    success = true;
                }
            }
        }
    }
    return success;
}
long fire_team_get_leader_unit_index(long fire_team_index)
{
    long unit_index = NONE;
    fire_team_player_iterator player_iterator;
    fire_team_player_iterator_new(&player_iterator, fire_team_index);
    player_datum * player = fire_team_player_iterator_next(&player_iterator);
    if (player != NULL)
    {
        unit_index = player->unit_index;
    }
    return unit_index;
}

long fire_team_get_closest_actor_to_leader(long fire_team_index)
{
    long closest_actor_index = NONE;
    long leader_unit_index = fire_team_get_leader_unit_index(fire_team_index);
    if (leader_unit_index != NONE)
    {
        float min_distance = k_real_max;
        actor_datum * member_actor = NULL;
        real_point3d leader_position;
        object_get_origin(leader_unit_index, &leader_position);
        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, fire_team_index);
        while ((member_actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            if (member_actor->unit_index != leader_unit_index)
            {
                real_point3d actor_position;
                object_get_origin(member_actor->unit_index, &actor_position);
                float dist_sq = distance_squared3d(&leader_position, &actor_position);
                if (dist_sq < min_distance)
                {
                    closest_actor_index = iterator.actor_index;
                    min_distance = dist_sq;
                }
            }
        }
    }
    return closest_actor_index;
}

long unit_get_fire_team_index(long unit_index)
{
    long fire_team_index = NONE;
#line 1458
    assert_tag_debug_untracked_jul_11_2011(1458, unit_index!=NONE);
    struct object_datum * unit = static_cast<struct object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
    if (unit->unit.m_unknown_1CC != NONE)
    {
        fire_team_index = ai_player_get_fire_team_index(unit->unit.m_unknown_1CC);
    }
    else if (unit->unit.m_unknown_1BC != NONE)
    {
        fire_team_index = actor_get_fireteam_index(unit->unit.m_unknown_1BC);
    }
    return fire_team_index;
}

long fire_team_get_current_directive_target_object_index(long fire_team_index)
{
#line 1481
    assert_tag_debug_untracked_jul_11_2011(1481, fire_team_index!=NONE);
    long object_index = NONE;
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    object_index = fire_team->directive.object_index;
    return object_index;
}

long fire_team_get_pending_directive_target_object_index(long fire_team_index)
{
#line 1494
    assert_tag_debug_untracked_jul_11_2011(1494, fire_team_index!=NONE);
    long object_index = NONE;
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    object_index = fire_team->pending_directive.object_index;
    return object_index;
}

long fire_team_get_next_directive_target_object_index(long fire_team_index)
{
#line 1507
    assert_tag_debug_untracked_jul_11_2011(1507, fire_team_index!=NONE);
    long object_index = NONE;
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    object_index = fire_team->next_directive_target_object_index;
    return object_index;
}

long fire_team_get_pending_directive_unit(long fire_team_index)
{
#line 1520
    assert_tag_debug_untracked_jul_11_2011(1520, fire_team_index!=NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    long unit_index = fire_team->pending_directive_unit;
    return unit_index;
}

long fire_team_get_current_directive_unit(long fire_team_index)
{
#line 1530
    assert_tag_debug_untracked_jul_11_2011(1530, fire_team_index!=NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    long unit_index = fire_team->current_directive_unit;
    return unit_index;
}

bool actor_has_fire_team_directive(int actor_index)
{
#line 1561
    assert_tag_debug_untracked_jul_11_2011(1561, actor_index!=NONE);
    bool has_directive = false;
    long fire_team_index = actor_get_fireteam_index(actor_index);
    if (fire_team_index != NONE)
    {
        fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
        if (fire_team->directive.type == _directive_acquire)
        {
            long target_object_index = fire_team->directive.object_index;
#line 1573
            assert_tag_debug_untracked_jul_11_2011(1573, target_object_index!=NONE);
            if (target_object_index != NONE)
            {
                actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
                if (TEST_BIT(_object_type_mask_vehicle, object_get_type(target_object_index)))
                {
                    has_directive = (actor->m_unknown_578 == target_object_index);
                }
                else if (TEST_BIT(_object_type_mask_weapon, object_get_type(target_object_index)) || TEST_BIT(FLAG(_object_type_control), object_get_type(target_object_index)))
                {
                    long directive_unit_index = fire_team->current_directive_unit;
                    has_directive = (directive_unit_index == actor->unit_index);
                }
            }
        }
        else if (fire_team->directive.type == _directive_regroup)
        {
            has_directive = true;
        }
    }
    return has_directive;
}

bool actor_has_completed_fire_team_directive(int actor_index)
{
#line 1608
    assert_tag_debug_untracked_jul_11_2011(1608, actor_index!=NONE);
    bool completed = false;
    long fire_team_index = actor_get_fireteam_index(actor_index);
    if (fire_team_index != NONE)
    {
        long ai_member_index = fire_team_find_ai_member(fire_team_index, actor_index);
#line 1616
        assert_tag_debug_untracked_jul_11_2011(1616, ai_member_index != NONE);
        if (ai_member_index != NONE)
        {
            fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
            s_fire_team_ai_member * member = &fire_team->ai_members[ai_member_index];
            completed = (member->member_state == _fireteam_member_state_3);
        }
    }
    return completed;
}

bool fire_team_is_regroup_directive_active(long fire_team_index)
{
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    return fire_team->regroup_directive_active;
}

void fire_team_issue_directive(long fire_team_index, e_directive_types directive, fire_team_directive_data * directive_data)
{
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
#line 1643
    assert_tag_debug_untracked_jul_11_2011(1643, directive!=_directive_none);
    {
        c_datamine datamine(0, "fire_team_issue_directive", 1, "campaign");
        data_mine_usability_add_basic_information(&datamine);
        datamine.add_string("directive", directive_type_names[directive]);
    }
    if (fire_team_contains_alive_actors(fire_team_index) && (directive == _directive_regroup || !fire_team_performing_directive(fire_team, directive, directive_data)))
    {
        if (directive == _directive_regroup)
        {
            long leader_unit_index = fire_team_get_leader_unit_index(fire_team_index);
            real_point3d leader_position = { 0.0f };
            if (leader_unit_index != NONE)
            {
                unit_get_body_position(leader_unit_index, &leader_position);
            }
            if (!fire_team_is_regroup_directive_active(fire_team_index))
            {
                unspatialized_campaign_impulse_sound_new(_campaign_unspatialized_sound_1, 1.0f);
                c_datamine datamine(0, "fireteam member regroup", 2, "fireteam", "directives");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_point("leader position", &leader_position);
            }
            else
            {
                unspatialized_campaign_impulse_sound_new(_campaign_unspatialized_sound_2, 1.0f);
                c_datamine datamine(0, "fireteam member disband", 2, "fireteam", "directives");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_point("leader position", &leader_position);
            }
        }
        else if (directive == _directive_acquire)
        {
            long leader_unit_index = fire_team_get_leader_unit_index(fire_team_index);
            real_point3d leader_position = { 0.0f };
            if (leader_unit_index != NONE)
            {
                unit_get_body_position(leader_unit_index, &leader_position);
            }
#line 1708
            assert_tag_debug_untracked_jul_11_2011(1708, directive_data->target_object_index!=NONE);
            if (TEST_BIT(_object_type_mask_vehicle, object_get_type(directive_data->target_object_index)))
            {
                struct object_datum * target_vehicle = static_cast<struct object_datum *>(object_get_and_verify_type(directive_data->target_object_index, NONE));
                c_datamine datamine(0, "fireteam enter vehicle", 2, "fireteam", "directives");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_point("leader position", &leader_position);
                datamine.add_string("target vehicle", data_mine_get_tag_name(target_vehicle->object.definition_index));
            }
            else if (TEST_BIT(_object_type_mask_weapon, object_get_type(directive_data->target_object_index)) || TEST_BIT(FLAG(_object_type_control), object_get_type(directive_data->target_object_index)))
            {
                struct object_datum * target_weapon = static_cast<struct object_datum *>(object_get_and_verify_type(directive_data->target_object_index, NONE));
                c_datamine datamine(0, "fireteam pickup weapon", 2, "fireteam", "directives");
                data_mine_usability_add_basic_information(&datamine);
                datamine.add_point("leader position", &leader_position);
                datamine.add_string("target weapon", data_mine_get_tag_name(target_weapon->object.definition_index));
            }
            unspatialized_campaign_impulse_sound_new(_campaign_unspatialized_sound_3, 1.0f);
        }
        else
        {
            unspatialized_campaign_impulse_sound_new(_campaign_unspatialized_sound_3, 1.0f);
        }
        fire_team->pending_directive_unit = NONE;
        if (fire_team->pending_directive.type != directive)
        {
            if (fire_team->pending_directive.ai_directive_index != NONE)
            {
                ai_directive_delete(fire_team->pending_directive.ai_directive_index);
            }
            fire_team->pending_directive.clear();
            if (fire_team_contains_alive_actors(fire_team_index))
            {
                long ai_directive_index = ai_directive_new();
#line 1755
                assert_tag_debug_untracked_jul_11_2011(1755, ai_directive_index);
                if (ai_directive_index != NONE)
                {
                    fire_team->pending_directive.ai_directive_index = ai_directive_index;
                    ai_directive_setup(ai_directive_index, fire_team_index, directive, directive_data->target_object_index);
                }
            }
        }
        fire_team->m_unknown_10 = directive_data->m_unknown_04;
        fire_team->pending_directive.start_time = game_time_get();
        fire_team->pending_directive.type = directive;
        fire_team->pending_directive.object_index = (directive_data->target_object_index != NONE) ? object_get_ultimate_parent(directive_data->target_object_index) : NONE;
        if (fire_team->pending_directive.ai_directive_index != NONE)
        {
            ai_directive_evaluate(fire_team->pending_directive.ai_directive_index, directive_data);
            fire_team->pending_directive_unit = fire_team_get_pending_directive_selected_member_unit_index(fire_team_index);
        }
    }
    else
    {
        unspatialized_campaign_impulse_sound_new(_campaign_unspatialized_sound_0, 1.0f);
    }
}

bool fire_team_performing_directive(fire_team_datum const * fire_team, e_directive_types directive, fire_team_directive_data * directive_data)
{
    bool performing = true;
#line 1543
    assert_tag_debug_untracked_jul_11_2011(1543, directive!=_directive_none);
    performing = performing && (fire_team->directive.type == directive && fire_team->directive.object_index == directive_data->target_object_index);
    if (fire_team->directive.ai_directive_index != NONE)
    {
        performing = performing && ai_directive_data_match(fire_team->directive.ai_directive_index, directive_data);
    }
    return performing;
}

void fire_team_clear_directive(fire_team_directive * directive)
{
    directive->start_time = NONE;
    directive->type = _directive_none;
    if (directive->ai_directive_index != NONE)
    {
        ai_directive_delete(directive->ai_directive_index);
    }
    directive->clear();
}

void fire_team_directive_data_clear(fire_team_directive_data * directive_data)
{
    directive_data->target_object_index = NONE;
    directive_data->m_unknown_04 = 0;
    memset(directive_data->m_unknown_08, 0, sizeof(directive_data->m_unknown_08));
}

void fire_team_scripting_add_player_squad(long unit_index, long ai_index)
{
    bool can_add = true;
    if (unit_index != NONE)
    {
        struct object_datum * unit = static_cast<struct object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        if (unit->unit.m_unknown_1CC != NONE)
        {
            long player_index = unit->unit.m_unknown_1CC;
            if (((static_cast<unsigned long>(ai_index) & 0xE0000000u) >> 29) == 1)
            {
                long squad_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(ai_index);
                long players_fire_team_index = ai_player_get_fire_team_index(player_index);
                if (players_fire_team_index == NONE)
                {
                    players_fire_team_index = fire_team_new();
                    if (players_fire_team_index != NONE)
                    {
                        fire_team_attach_player(players_fire_team_index, player_index);
                    }
                    else
                    {
                        generate_event(_event_error, "ai: ai_player_add_fireteam_squad: Unable to allocate new fireteam for player%d", player_index);
                        can_add = false;
                    }
                }
                if (can_add)
                {
                    long squad_fire_team_index = squad_get_fireteam_index(squad_index);
                    if (squad_fire_team_index != NONE)
                    {
                        fire_team_detach_squad(squad_index);
                    }
                    fire_team_attach_squad(players_fire_team_index, squad_index);
#line 1851
                    assert_tag_debug_untracked_jul_11_2011(1851, squad_get_fireteam_index(squad_index)==players_fire_team_index);
                }
            }
            else
            {
                char ai_string[256];
                ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
                generate_event(_event_warning, "ai: ai_player_add_fireteam_squad: ai_index (%s) was not a squad", ai_string);
            }
        }
        else
        {
            generate_event(_event_warning, "ai: ai_player_add_fireteam_squad: unit_index is not for a player unit");
        }
    }
    else
    {
        generate_event(_event_warning, "ai: ai_player_add_fireteam_squad: unit_index is NONE");
    }
}

void fire_team_scripting_remove_player_squad(long unit_index, long ai_index)
{
    if (unit_index != NONE)
    {
        struct object_datum * unit = static_cast<struct object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        if (unit->unit.m_unknown_1CC != NONE)
        {
            long player_index = unit->unit.m_unknown_1CC;
            if (((static_cast<unsigned long>(ai_index) & 0xE0000000u) >> 29) == 1)
            {
                long squad_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(ai_index);
                long fire_team_index = ai_player_get_fire_team_index(player_index);
                if (fire_team_index != NONE)
                {
                    long squad_fire_team_index = squad_get_fireteam_index(squad_index);
                    if (fire_team_index == squad_fire_team_index)
                    {
                        if (!fire_team_detach_squad(squad_index))
                        {
                            char ai_string[256];
                            ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
                            generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: Problem removing squad (%s) from player%d's fire team", ai_string, player_index);
                        }
                        fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
                        if (fire_team->first_squad_index == NONE)
                        {
                            while (fire_team->first_ai_player_state_index != NONE)
                            {
                                ai_player_state * player_state = &g_ai_players[fire_team->first_ai_player_state_index];
#line 1916
                                assert_tag_debug_untracked_jul_11_2011(1916, player_state->player_index != NONE);
                                if (player_state->player_index != NONE)
                                {
                                    fire_team_detach_player(player_state->player_index);
                                }
                            }
                            fire_team_delete(fire_team_index);
                        }
                    }
                    else
                    {
                        char ai_string[256];
                        ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
                        generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: Squad (%s) is not a member of player%d's fire team", ai_string, player_index);
                    }
                }
                else
                {
                    generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: Player%d was not part of a fire team", player_index);
                }
            }
            else
            {
                char ai_string[256];
                ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
                generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: ai_index (%s) was not a squad index", ai_string);
            }
        }
        else
        {
            generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: unit_index is not for a player unit");
        }
    }
    else
    {
        generate_event(_event_warning, "ai: ai_player_remove_fireteam_squad: unit_index is NONE");
    }
}

bool fire_team_scripting_is_ai_in_fireteam(long ai_index)
{
    bool in_fireteam = false;
    if (((static_cast<unsigned long>(ai_index) & 0xE0000000u) >> 29) == 1)
    {
        long squad_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(ai_index);
        squad_datum * squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index)));
        in_fireteam = (squad->fire_team_index != NONE);
    }
    else if (((static_cast<unsigned long>(ai_index) & 0xE0000000u) >> 29) == 3)
    {
        long actor_index = ai_index_actor_get_actor_index(ai_index);
        actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
        if (actor->squad_index != NONE)
        {
            squad_datum * squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->squad_index)));
            in_fireteam = (squad->fire_team_index != NONE);
        }
    }
    else
    {
        char ai_string[256];
        ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
        generate_event(_event_warning, "ai: fire_team_scripting_is_squad_in_fireteam: ai_index (%s) was not a squad or actor index", ai_string);
    }
    return in_fireteam;
}

void fire_team_scripting_set_max(long unit_index, short actor_max)
{
    if (actor_max >= 0)
    {
        fire_team_datum * fire_team = get_fire_team_from_player_unit_index(unit_index, "fire_team_scripting_set_max");
        if (fire_team != NULL)
        {
            fire_team->actor_max = actor_max;
        }
    }
    else
    {
        generate_event(_event_warning, "ai: fire_team_scripting_set_max: max_count must be >= 0");
    }
}

fire_team_datum * get_fire_team_from_player_unit_index(long unit_index, char const * function_name)
{
    fire_team_datum * fire_team = NULL;
    if (unit_index != NONE)
    {
        struct object_datum * unit = static_cast<struct object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        if (unit->unit.m_unknown_1CC != NONE)
        {
            long player_id = unit->unit.m_unknown_1CC;
            long team_index = ai_player_get_fire_team_index(player_id);
            if (team_index != NONE)
            {
                fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, team_index));
            }
            else
            {
                generate_event(_event_warning, "ai: %s: Player %d isn't a member of a fireteam", function_name, player_id);
            }
        }
        else
        {
            generate_event(_event_warning, "ai: %s: unit_index is not for a player unit", function_name);
        }
    }
    else
    {
        generate_event(_event_warning, "ai: %s: unit_index is NONE", function_name);
    }
    return fire_team;
}

void fire_team_scripting_set_no_max(long unit_index)
{
    fire_team_datum * fire_team = get_fire_team_from_player_unit_index(unit_index, "fire_team_scripting_set_no_max");
    if (fire_team != NULL)
    {
        fire_team->actor_max = 8;
    }
}

void fire_team_scripting_set_max_squad_absorb_distance(long unit_index, float distance)
{
    if (distance > 0.0f)
    {
        fire_team_datum * fire_team = get_fire_team_from_player_unit_index(unit_index, "fire_team_scripting_set_max_squad_absorb_distance");
        if (fire_team != NULL)
        {
            fire_team->max_squad_absorb_distance = distance;
        }
    }
    else
    {
        generate_event(_event_warning, "ai: fire_team_scripting_set_max_squad_absorb_distance: distance must be > 0");
    }
}

void fire_team_scripting_set_fallback_squad(long unit_index, long ai_index)
{
    fire_team_datum * fire_team = get_fire_team_from_player_unit_index(unit_index, "fire_team_scripting_set_no_max");
    if (fire_team != NULL)
    {
        if (((static_cast<unsigned long>(ai_index) & 0xE0000000u) >> 29) == 1)
        {
            long squad_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(ai_index);
            fire_team->m_unknown_0C = squad_index;
        }
        else
        {
            char ai_string[256];
            ai_index_to_string(ai_index, global_scenario_get(), ai_string, sizeof(ai_string));
            generate_event(_event_warning, "ai: fire_team_scripting_set_fallback_squad: ai_index (%s) was not a squad index", ai_string);
        }
    }
}

void fire_team_iterator_new(fire_team_iterator * iterator)
{
    iterator->iterator.begin(fire_team_data);
}

fire_team_datum * fire_team_iterator_next(fire_team_iterator * iterator)
{
    fire_team_datum * fire_team = NULL;
    if (iterator->iterator.next())
    {
        fire_team = iterator->iterator.get_datum();
    }
    iterator->index = iterator->iterator.get_index();
    return fire_team;
}

void fire_team_squad_iterator_new(fire_team_squad_iterator * iterator, long fire_team_index)
{
#line 2131
    assert_tag_debug_untracked_jul_11_2011(2131, fire_team_index!=NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    iterator->fire_team_index = fire_team_index;
    iterator->current_squad_index = NONE;
    iterator->next_squad_index = fire_team->first_squad_index;
}

squad_datum * fire_team_squad_iterator_next(fire_team_squad_iterator * iterator)
{
    squad_datum * squad = NULL;
#line 2147
    assert_tag_debug_untracked_jul_11_2011(2147, iterator->fire_team_index != NONE);
    if (iterator->fire_team_index != NONE && iterator->next_squad_index != NONE)
    {
        squad = static_cast<squad_datum *>(datum_get_absolute(squad_data, DATUM_INDEX_TO_ABSOLUTE_INDEX(iterator->next_squad_index)));
        iterator->current_squad_index = iterator->next_squad_index;
        iterator->next_squad_index = squad->next_fire_team_squad_index;
    }
    return squad;
}

void fire_team_actor_iterator_new(fire_team_actor_iterator * iterator, long fire_team_index)
{
#line 2165
    assert_tag_debug_untracked_jul_11_2011(2165, fire_team_index!=NONE);
    iterator->fire_team_index = fire_team_index;
    iterator->actor_index = NONE;
    iterator->actor_iterator.living_only = true;
    iterator->actor_iterator.current_actor_index = NONE;
    iterator->actor_iterator.next_actor_index = NONE;
    iterator->actor_iterator.squad_index = NONE;
    fire_team_squad_iterator_new(&iterator->squad_iterator, fire_team_index);
}

actor_datum * fire_team_actor_iterator_next(fire_team_actor_iterator * iterator)
{
    actor_datum * result = NULL;
    iterator->actor_index = NONE;
    while (iterator->actor_index == NONE &&
        (iterator->squad_iterator.next_squad_index != NONE || iterator->actor_iterator.next_actor_index != NONE))
    {
        if (iterator->squad_iterator.current_squad_index == NONE || iterator->actor_iterator.next_actor_index == NONE)
        {
            if (fire_team_squad_iterator_next(&iterator->squad_iterator))
            {
                squad_actor_iterator_new(&iterator->actor_iterator, iterator->squad_iterator.current_squad_index, true);
            }
            else
            {
                iterator->actor_iterator.current_actor_index = NONE;
                iterator->actor_iterator.next_actor_index = NONE;
                iterator->actor_iterator.squad_index = NONE;
            }
        }
        squad_actor_iterator_next(&iterator->actor_iterator);
        iterator->actor_index = iterator->actor_iterator.current_actor_index;
    }
    if (iterator->actor_index != NONE)
    {
        result = static_cast<actor_datum *>(datum_get(actor_data, iterator->actor_index));
    }
    return result;
}

void fire_team_ai_member_iterator_new(fire_team_ai_member_iterator * iterator, long fire_team_index)
{
#line 2232
    assert_tag_debug_untracked_jul_11_2011(2232, fire_team_index != NULL);
    iterator->fire_team_index = fire_team_index;
    iterator->index = NONE;
}

s_fire_team_ai_member * fire_team_ai_member_iterator_next(fire_team_ai_member_iterator * iterator)
{
    s_fire_team_ai_member * member = NULL;
#line 2243
    assert_tag_debug_untracked_jul_11_2011(2243, iterator->fire_team_index != NONE);
    if (iterator->fire_team_index != NONE)
    {
        fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, iterator->fire_team_index));
        if (++iterator->index < fire_team->ai_member_count)
        {
            member = &fire_team->ai_members[iterator->index];
        }
    }
    return member;
}

void fire_team_player_iterator_new(fire_team_player_iterator * iterator, long fire_team_index)
{
#line 2265
    assert_tag_debug_untracked_jul_11_2011(2265, fire_team_index!=NONE);
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    iterator->fire_team_index = fire_team_index;
    iterator->current_player_state_index = NONE;
    iterator->next_player_state_index = fire_team->first_ai_player_state_index;
}

player_datum * fire_team_player_iterator_next(fire_team_player_iterator * iterator)
{
    player_datum * player = NULL;
#line 2281
    assert_tag_debug_untracked_jul_11_2011(2281, iterator->fire_team_index != NONE);
    if (iterator->fire_team_index != NONE && iterator->next_player_state_index != NONE)
    {
        short player_state_index = iterator->next_player_state_index;
        ai_player_state * player_state = &g_ai_players[player_state_index];
#line 2288
        assert_tag_debug_untracked_jul_11_2011(2288, player_state->player_index != NONE);
        player = static_cast<player_datum *>(datum_get(player_data, player_state->player_index));
        iterator->current_player_state_index = iterator->next_player_state_index;
        iterator->next_player_state_index = player_state->next_fire_team_player_state_index;
    }
    return player;
}

void fire_teams_debug_render(void)
{
    if (debug_fire_teams)
    {
        main_set_single_thread_request_flag(_single_threaded_request_fire_teams, debug_fire_teams);
        if (fire_team_datum_available_to_current_thread() &&
            actor_player_datum_available_to_current_thread() &&
            squad_datum_available_to_current_thread())
        {
            fire_team_iterator iterator;
            fire_team_iterator_new(&iterator);
            while (fire_team_iterator_next(&iterator) != NULL)
            {
                fire_team_debug_render(iterator.index);
            }
            {
                c_rasterizer_draw_string draw_string;
                c_font_cache_mt_safe font_cache;
                char buffer[10240];
                buffer[0] = '\0';
                interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
                for (long i = 0; i < g_fire_team_num_strings; i++)
                {
                    csnzappendf(buffer, sizeof(buffer), static_cast<char const *>(g_fire_team_status_strings[i]));
                }
                draw_string.draw(&font_cache, buffer);
            }
        }
    }
    g_fire_team_num_strings = 0;
}

void fire_team_debug_render(long fire_team_index)
{
    fire_team_datum * fire_team = static_cast<fire_team_datum *>(datum_get(fire_team_data, fire_team_index));
    long leader_index = fire_team_get_leader_unit_index(fire_team_index);
    if (leader_index == NONE)
    {
        generate_event(_event_warning, "ai: fire team %d has no leader", fire_team_index);
    }
    else
    {
        real_point3d leader_sphere_center;
        float bounding_radius;
        object_get_bounding_sphere(leader_index, &leader_sphere_center, &bounding_radius);
        render_debug_sphere(true, &leader_sphere_center, bounding_radius, global_real_argb_green);
        real_point3d leader_head_position;
        unit_get_head_position(leader_index, &leader_head_position);
        ai_debug_drawstack_setup(&leader_head_position);
        char status_buffer[256];
        csnzprintf(status_buffer, sizeof(status_buffer), "fire team: %d", DATUM_INDEX_TO_ABSOLUTE_INDEX(fire_team_index));
        render_debug_string_at_point(ai_debug_drawstack(), status_buffer, global_real_argb_green);
        csnzprintf(status_buffer, sizeof(status_buffer), "directive: %s", directive_type_names[fire_team->directive.type]);
        render_debug_string_at_point(ai_debug_drawstack(), status_buffer, global_real_argb_red);
        if (fire_team->pending_directive_unit != NONE)
        {
            real_point3d pending_sphere_center;
            float directive_radius;
            object_get_bounding_sphere(fire_team->pending_directive_unit, &pending_sphere_center, &directive_radius);
            render_debug_sphere(true, &pending_sphere_center, directive_radius, global_real_argb_yellow);
            real_point3d pending_head_position;
            unit_get_head_position(fire_team->pending_directive_unit, &pending_head_position);
            ai_debug_drawstack_setup(&pending_head_position);
            char directive_buffer[256];
            csnzprintf(directive_buffer, sizeof(directive_buffer), "fire team: %d", DATUM_INDEX_TO_ABSOLUTE_INDEX(fire_team_index));
            render_debug_string_at_point(ai_debug_drawstack(), directive_buffer, global_real_argb_yellow);
            csnzprintf(directive_buffer, sizeof(directive_buffer), "pending directive: %s", directive_type_names[fire_team->pending_directive.type]);
            render_debug_string_at_point(ai_debug_drawstack(), directive_buffer, global_real_argb_yellow);
            long ticks_remaining = fire_team->pending_directive.start_time + fire_team->m_unknown_10 - game_time_get();
            float pending_sec = game_ticks_to_seconds(static_cast<float>(ticks_remaining));
            csnzprintf(directive_buffer, sizeof(directive_buffer), "seconds until start: %f", pending_sec);
            render_debug_string_at_point(ai_debug_drawstack(), directive_buffer, global_real_argb_yellow);
        }
        switch (fire_team->directive.type)
        {
        case _directive_acquire:
            {
                real_point3d target_center;
                float target_radius;
                object_get_bounding_sphere(fire_team->directive.object_index, &target_center, &target_radius);
#line 2416
                assert_tag_debug_untracked_jul_11_2011(2416, fire_team->directive.object_index!=NONE);
                if (fire_team->current_directive_unit != NONE)
                {
                    real_point3d unit_head_position;
                    unit_get_head_position(fire_team->current_directive_unit, &unit_head_position);
                    render_debug_line(true, &target_center, &unit_head_position, global_real_argb_red);
                }
                else
                {
                    render_debug_line(true, &target_center, &leader_sphere_center, global_real_argb_red);
                }
            }
            break;
        }
        {
            fire_team_squad_iterator squad_iterator;
            fire_team_squad_iterator_new(&squad_iterator, fire_team_index);
            squad_datum * squad;
            while ((squad = fire_team_squad_iterator_next(&squad_iterator)) != NULL)
            {
                real_point3d squad_origin = *reinterpret_cast<real_point3d const *>(reinterpret_cast<unsigned char const *>(squad) + 0x10);
                s_scenario_squad_datum * squad_def = static_cast<s_scenario_squad_datum *>(tag_block_get_element_with_size(&global_scenario_get()->squads, DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_iterator.current_squad_index), sizeof(s_scenario_squad_datum)));
                squad_origin.z += 0.3f;
                ai_debug_drawstack_setup(&squad_origin);
                char squad_text[256];
                csnzprintf(squad_text, sizeof(squad_text), "current count: %d", squad->alive_actor_count);
                render_debug_string_at_point(ai_debug_drawstack(), squad_text, global_real_argb_orange);
                csnzprintf(squad_text, sizeof(squad_text), "squad name: %s", squad_def->name);
                render_debug_string_at_point(ai_debug_drawstack(), squad_text, global_real_argb_orange);
                render_debug_line(true, &squad_origin, &leader_head_position, global_real_argb_orange);
                {
                    squad_actor_iterator actor_iterator;
                    squad_actor_iterator_new(&actor_iterator, squad_iterator.current_squad_index, true);
                    actor_datum * actor;
                    while ((actor = squad_actor_iterator_next(&actor_iterator)) != NULL)
                    {
                        real_point3d actor_center;
                        float actor_radius;
                        object_get_bounding_sphere(actor->unit_index, &actor_center, &actor_radius);
                        render_debug_line(true, &actor_center, &squad_origin, global_real_argb_green);
                    }
                }
            }
        }
        {
            fire_team_player_iterator player_iterator;
            fire_team_player_iterator_new(&player_iterator, fire_team_index);
            player_datum * player;
            while ((player = fire_team_player_iterator_next(&player_iterator)) != NULL)
            {
                real_point3d player_center;
                float player_radius;
                object_get_bounding_sphere(player->unit_index, &player_center, &player_radius);
                render_debug_line(true, &player_center, &leader_sphere_center, global_real_argb_blue);
            }
        }
        if (fire_team->directive.ai_directive_index != NONE)
        {
            ai_fire_team_debug_render(fire_team_index);
        }
    }
}

void fire_teams_debug_add_status_line(char const * line)
{
    if (g_fire_team_num_strings < k_maximum_fire_teams)
    {
        g_fire_team_status_strings[g_fire_team_num_strings++].set(line);
    }
}

/* force instantiation of static_array<ai_directive_score, 16> */
static ai_directive_score * force_ai_directive_score_inst(ai_directive_datum * d, long i)
{
    return &d->scores[i];
}
