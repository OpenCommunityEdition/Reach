#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_avatar_awards.cpp"

#include "omaha\game\player_rewards\player_avatar_awards.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

s_player_avatar_award_globals player_avatar_award_globals;

static s_tag_struct_legacy_vtable const single_avatar_award_definition_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const single_avatar_award_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim single_avatar_award_definition_block_struct_definition_vtable_shim(
    &single_avatar_award_definition_block_struct_definition_vtable,
    &single_avatar_award_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const avatar_awards_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const avatar_awards_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim avatar_awards_struct_definition_vtable_shim(
    &avatar_awards_struct_definition_vtable,
    &avatar_awards_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_avatar_awards_vtable = {};
s_tag_group_stream_definition legacy_avatar_awards_stream_definition = {};
s_tag_group_sync_definition legacy_avatar_awards_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_avatar_awards_vtable_shim(
    &legacy_avatar_awards_vtable,
    &legacy_avatar_awards_stream_definition,
    &legacy_avatar_awards_xsync_declaration);

void player_avatar_awards_initialize(void)
{
    controller_change_notification_register(&player_avatar_award_globals.controller_monitor);
    player_avatar_award_globals.initialized = true;
}

void player_avatar_awards_dispose(void)
{
    bool unregistration_success = controller_change_notification_unregister(&player_avatar_award_globals.controller_monitor);
    assert_tag_debug_untracked_jul_11_2011(75, unregistration_success);
    player_avatar_award_globals.initialized = false;
}

bool player_avatar_awards_add_award_to_list(c_controller_index controller_index, e_online_avatar_award award, s_online_avatar_award_list * award_list_in_out)
{
    bool added = false;
    assert_tag_debug_untracked_jul_11_2011(89, IN_RANGE_INCLUSIVE(award_list_in_out->count, 0, NUMBEROF(award_list_in_out->awards)));
    if (award_list_in_out->count < NUMBEROF(award_list_in_out->awards))
    {
        award_list_in_out->awards[award_list_in_out->count].controller = controller_index;
        award_list_in_out->awards[award_list_in_out->count].award = award;
        ++award_list_in_out->count;
        added = true;
    }
    return added;
}

void player_avatar_awards_update(void)
{
    if (player_avatar_award_globals.initialized)
    {
        if (online_avatar_award_grant_in_progress())
            return;

        s_online_avatar_award_list award_list;
        memset(&award_list, 0, sizeof(award_list));
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            if (player_avatar_award_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                s_player_avatar_award_controller_state * controller = &player_avatar_award_globals.controllers[controller_index];
                if (!controller->pending_awards.is_clear())
                {
                    for (long award_index = 0; award_index < k_online_avatar_award_count; ++award_index)
                    {
                        e_online_avatar_award award = static_cast<e_online_avatar_award>(award_index);
                        if (controller->pending_awards.test(award))
                        {
                            assert_tag_debug_untracked_jul_11_2011(136, !controller->granted_awards.test(award));
                            if (!player_avatar_awards_add_award_to_list(controller_index, award, &award_list))
                                break;
                        }
                    }
                }
            }
        }

        if (award_list.count > 0)
        {
            if (!online_avatar_award_grant(&award_list))
            {
                generate_event(_event_warning, "networking:players:avatar: failed to initiate avatar award grant [%d items]", award_list.count);
            }
            else
            {
                generate_event(_event_message, "networking:players:avatar: initiated avatar award grant [%d items]", award_list.count);
                for (long award_index = 0; award_index < award_list.count; ++award_index)
                {
                    s_online_avatar_award const * award = &award_list.awards[award_index];
                    assert_tag_debug_untracked_jul_11_2011(166, player_avatar_award_globals.controllers[award->controller].pending_awards.test(award->award));
                    player_avatar_award_globals.controllers[award->controller].pending_awards.set(award->award, false);
                    assert_tag_debug_untracked_jul_11_2011(170, !player_avatar_award_globals.controllers[award->controller].granted_awards.test(award->award));
                    player_avatar_award_globals.controllers[award->controller].granted_awards.set(award->award, true);
                }
            }
        }
    }
}

void player_avatar_awards_grant_by_name(long player_index, long avatar_award_name)
{
    assert_tag_debug_untracked_jul_11_2011(185, player_avatar_award_globals.initialized);

    e_controller_index controller_index = player_mapping_get_input_controller(player_index);
    if (controller_index == k_no_controller)
    {
        generate_event(_event_warning, "networking:players:avatar: player %d doesn't have a controller, can't grant avatar award %d", player_index, avatar_award_name);
    }
    else if (!player_avatar_award_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        generate_event(_event_error, "networking:players:avatar: controller %d not being tracked, can't grant avatar award", controller_index);
    }
    else
    {
        e_online_avatar_award award = avatar_award_get_by_name(avatar_award_name);
        if (award == k_online_avatar_award_none)
        {
            generate_event(_event_warning, "networking:players:avatar: controller %d, failed to resolve avatar award %d", controller_index, avatar_award_name);
        }
        else if (player_avatar_award_globals.controllers[controller_index].granted_awards.test(award))
        {
            generate_event(_event_message, "networking:players:avatar: controller %d already has award %d", controller_index, award);
        }
        else
        {
            generate_event(_event_message, "networking:players:avatar: controller %d flagged to award award %d", controller_index, award);
            player_avatar_award_globals.controllers[controller_index].pending_awards.set(award, true);
        }
    }
}

e_online_avatar_award avatar_award_get_by_name(long name)
{
    e_online_avatar_award award = k_online_avatar_award_none;
    s_single_avatar_award_definition const * definition = game_avatar_awards_find_award_by_name(name);
    if (definition)
        award = definition->award;
    return award;
}

s_single_avatar_award_definition * game_avatar_awards_find_award_by_name(long name)
{
    s_single_avatar_award_definition * result = NULL;
    s_avatar_awards const * avatar_awards = scenario_get_game_globals()->game_avatar_awards.index != NONE
        ? static_cast<s_avatar_awards const *>(tag_get('avat', scenario_get_game_globals()->game_avatar_awards.index))
        : NULL;
    if (avatar_awards)
    {
        for (long index = 0; index < avatar_awards->awards.count; ++index)
        {
            s_single_avatar_award_definition * definition = static_cast<s_single_avatar_award_definition *>(
                tag_block_get_element_with_size(&avatar_awards->awards, index, sizeof(s_single_avatar_award_definition)));
            if (definition->name == name)
            {
                result = definition;
                break;
            }
        }
    }
    return result;
}

bool c_player_avatar_award_controller_monitor::controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool monitor = false;
    monitor = flags.test(_controller_monitor_flag_1_bit) && !flags.test(_controller_monitor_guest_bit);
    return monitor;
}

void c_player_avatar_award_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:players:avatar: controller %d being tracked", controller_index);
    player_avatar_award_initialize_controller_state(controller_index);
}

void c_player_avatar_award_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:players:avatar: controller %d no longer being tracked", controller_index);
    player_avatar_award_initialize_controller_state(controller_index);
}

void player_avatar_award_initialize_controller_state(c_controller_index controller_index)
{
    memset(&player_avatar_award_globals.controllers[controller_index], 0, sizeof(s_player_avatar_award_controller_state));
}
