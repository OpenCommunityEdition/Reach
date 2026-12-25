
/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_handler_matchmaking_find_and_assemble_team.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\life_cycle\life_cycle_matchmaking_quality.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\life_cycle\\life_cycle_handler_matchmaking_find_and_assemble_team.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::initialize(c_life_cycle_state_manager * manager)
{
    t_network_session_parameter_mask squad_parameters = k_base_squad_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask posse_parameters = k_base_posse_matchmaking_session_parameter_mask;
    t_network_session_parameter_mask group_parameters = k_base_group_matchmaking_session_parameter_mask;
    c_flags<e_life_cycle_state_handler_flags, unsigned char, k_life_cycle_state_handler_flags_count> parent_flags;

    parent_flags.set(_life_cycle_state_handler_requires_squad_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_posse_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_requires_group_session_bit, true);
    parent_flags.set(_life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit, true);
    c_life_cycle_state_handler::initialize(
        manager,
        _life_cycle_state_matchmaking_find_and_assemble_team,
        &parent_flags,
        squad_parameters,
        posse_parameters,
        group_parameters);
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::dispose(void)
{
    c_life_cycle_state_handler::dispose();
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::get_progress(s_life_cycle_matchmaking_progress * progress)
{
    c_life_cycle_helpers::get_matchmaking_progress_for_search(get_manager()->get_posse_session(), progress);
}

bool c_life_cycle_state_handler_matchmaking_find_and_assemble_team::get_search_party_properties(s_matchmaking_search_party_properties * search_party_properties)
{
    bool success = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    success = c_life_cycle_helpers::get_search_party_properties(group_session, &m_component_search, search_party_properties);
    return success;
}

bool c_life_cycle_state_handler_matchmaking_find_and_assemble_team::get_gather_party_properties(s_matchmaking_gather_party_properties * gather_party_properties)
{
    bool success = false;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    success = c_life_cycle_helpers::get_gather_party_properties(group_session, &m_component_search, &m_component_gather, gather_party_properties);
    return success;
}

bool c_life_cycle_state_handler_matchmaking_find_and_assemble_team::is_gathering(void) const
{
    bool gathering = c_life_cycle_helpers::is_gathering(&m_component_gather);
    return gathering;
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update(void)
{
    c_life_cycle_state_manager * manager = get_manager();

    {
        c_network_session * posse_session = manager->get_posse_session();
        if (posse_session->is_host())
        {
            if (!continue_updating_posse())
            {
                generate_event(_event_warning, "networking:logic:life_cycle:find_and_assemble_team: we can no longer contine to update posse, returning ");
                c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, _life_cycle_disbanding_reason_cant_update_posse);
            }
            else
            {
                update_posse();
            }
        }
    }

    {
        c_network_session * group_session = manager->get_group_session();
        if (group_session->is_host())
        {
            if (!continue_updating_group())
            {
                generate_event(_event_warning, "networking:logic:life_cycle:find_and_assemble_team: we can no longer contine to update group, disbanding");
                c_life_cycle_helpers::disband_session(group_session, _life_cycle_disbanding_reason_cant_update_group);
            }
            else
            {
                update_group();
            }
        }
        else
        {
            set_status_string("waiting");
            m_component_gather.stop_gather(group_session);
            m_component_search.stop_search();
        }
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_for_state_transition(long state_token)
{
    c_life_cycle_state_manager * manager = get_manager();
    e_life_cycle_state_transition_type transition_type = _life_cycle_state_transition_unhandled;

    {
        c_network_session * group_session = manager->get_group_session();
        e_life_cycle_state group_session_state = c_life_cycle_helpers::session_get_life_cycle_state(group_session);

        switch (group_session_state)
        {
        case _life_cycle_state_matchmaking_find_and_assemble_team:
            switch (c_life_cycle_helpers::session_get_life_cycle_mode(group_session))
            {
            case _life_cycle_mode_active:
                transition_type = _life_cycle_state_transition_unchanged;
                break;
            case _life_cycle_mode_disbanding:
                {
                    e_life_cycle_disbanding_reason disbanding_reason = c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(group_session);
                    if (disbanding_reason == _life_cycle_disbanding_reason_searching_too_long_pre_game)
                    {
                        c_network_session * squad_session = manager->get_squad_session();
                        if (squad_session->is_host())
                        {
                            c_life_cycle_helpers::return_session_to_pre_game(squad_session, disbanding_reason);
                        }
                    }
                    else
                    {
                        c_network_session * posse_session = manager->get_posse_session();
                        if (posse_session->is_host())
                        {
                            c_life_cycle_helpers::return_session_to_matchmaking_recycle(posse_session, disbanding_reason);
                        }
                    }
                    transition_type = _life_cycle_state_transition_unchanged;
                }
                break;
            }
            break;
        case _life_cycle_state_matchmaking_assemble_team:
        case _life_cycle_state_matchmaking_assemble_match:
        case _life_cycle_state_matchmaking_arbitration:
            manager->request_state_change(group_session_state, c_life_cycle_helpers::session_get_life_cycle_state_token(group_session), 0, NULL);
            transition_type = _life_cycle_state_transition_change_requested;
            break;
        }
    }

    if (transition_type == _life_cycle_state_transition_unchanged)
    {
        transition_type = c_life_cycle_helpers::update_sleeping_posse_for_state_transition(get_manager());
    }
    if (transition_type == _life_cycle_state_transition_unchanged)
    {
        transition_type = c_life_cycle_helpers::update_sleeping_squad_for_state_transition(get_manager());
    }
    return transition_type;
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data)
{
    assert_tag_debug_untracked_jul_11_2011(250, entry_data_size==0);
    assert_tag_debug_untracked_jul_11_2011(251, entry_data == NULL);
    c_life_cycle_state_handler::enter(from, 0, NULL);
    m_role = _life_cycle_matchmaking_role_unknown;
    m_flags.clear();
    m_role_start_time = 0;
    m_qos_listener_data.initialize();
    m_component_gather.stop_gather(get_manager()->get_group_session());
    m_component_search.stop_search();
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::exit(c_life_cycle_state_handler * to)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    c_life_cycle_state_handler::exit(to);
    if (posse_session->is_host() && to->get_state() != _life_cycle_state_matchmaking_assemble_team)
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();

        matchmaking_quality->set_aborted(c_life_cycle_helpers::session_get_life_cycle_disbanding_reason(manager->get_group_session()));
        matchmaking_quality->submit_to_webstats();
    }
    m_component_search.stop_search();

    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session * group_session = manager->get_group_session();
        if (to->get_state() != _life_cycle_state_matchmaking_assemble_team || !group_session->is_host())
        {
            m_component_gather.stop_gather(get_manager()->get_group_session());
        }
    }
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::handle_missing_required_session_parameter(e_life_cycle_session_type session_type)
{
    generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: became host without required session parameters [session type %d], aborting matchmaking", session_type);
    if (session_type == _life_cycle_session_type_squad)
    {
        c_life_cycle_helpers::session_host_abort_matchmaking(get_manager()->get_squad_session());
    }
    else if (session_type == _life_cycle_session_type_posse)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_posse_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
    else if (session_type == _life_cycle_session_type_group)
    {
        c_life_cycle_helpers::disband_session(get_manager()->get_group_session(), _life_cycle_disbanding_reason_missing_session_parameters);
    }
}

/* ---------- private code */

bool c_life_cycle_state_handler_matchmaking_find_and_assemble_team::continue_updating_posse(void)
{
    bool can_continue = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    if (can_continue && !c_life_cycle_helpers::session_state_valid_for_current_hopper(posse_session))
    {
        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: can't continue updating posse, invalid session state");
        can_continue = false;
    }

    if (can_continue)
    {
        c_network_session_membership const * posse_membership = posse_session->get_session_membership();
        if (posse_membership->all_peers_established() && !c_life_cycle_helpers::session_composition_valid_for_current_hopper(posse_session, _life_cycle_session_type_posse))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: can't continue updating posse, invalid matchmaking composition");
            can_continue = false;
        }
    }
    return can_continue;
}

bool c_life_cycle_state_handler_matchmaking_find_and_assemble_team::continue_updating_group(void)
{
    bool can_continue = true;
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    if (can_continue && !c_life_cycle_helpers::session_state_valid_for_current_hopper(group_session))
    {
        generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: can't continue updating group, invalid session state");
        can_continue = false;
    }

    if (can_continue)
    {
        c_network_session_membership const * group_membership = group_session->get_session_membership();
        if (group_membership->all_peers_established() && !c_life_cycle_helpers::session_composition_valid_for_current_hopper(group_session, _life_cycle_session_type_group))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: can't continue updating group, invalid matchmaking composition");
            can_continue = false;
        }
    }

    if (can_continue)
    {
        c_network_session * target_session = manager->get_target_session();
        if (!c_life_cycle_helpers::target_session_state_valid_for_search_component(target_session, &m_component_search))
        {
            generate_event(_event_warning, "networking:logic:life_cycle:matchmaking_find_and_assemble_team: can't continue updating group, target and search component are mismatched!");
            can_continue = false;
        }
    }
    return can_continue;
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_posse(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * posse_session = manager->get_posse_session();

    assert_tag_debug_untracked_jul_11_2011(422, posse_session->is_host());
    update_progress();
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_group(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();

    assert_tag_debug_untracked_jul_11_2011(435, group_session->is_host());
    update_role();
    update_searching();
    update_gathering();
    update_leaving();
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_role(void)
{
    bool choosing_initial_role = m_role_start_time == 0;
    c_life_cycle_state_manager * manager = get_manager();

    c_life_cycle_helpers::update_role_for_find_and_assemble(
        manager->get_group_session(),
        &m_role,
        &m_role_start_time,
        &m_component_search,
        &m_component_gather,
        get_manager()->get_matchmaking_quality(),
        build_gather_start_flags());

    if (choosing_initial_role && manager->get_posse_session()->is_host())
    {
        c_matchmaking_quality * matchmaking_quality = manager->get_matchmaking_quality();
        switch (m_role)
        {
        case _life_cycle_matchmaking_role_searching:
            matchmaking_quality->set_role_searching();
            break;
        case _life_cycle_matchmaking_role_gathering:
            matchmaking_quality->set_role_gathering();
            break;
        }
    }

    {
        c_static_string<32> status_string;
        if (m_component_search.searching())
        {
            status_string.append_print("searching");
        }
        if (m_component_gather.gathering())
        {
            if (m_component_search.searching())
            {
                status_string.append_print("+");
            }
            status_string.append_print("gathering");
        }
        set_status_string(status_string.get_string());
    }
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_progress(void)
{
    c_network_session * posse_session = get_manager()->get_posse_session();
    c_network_session * group_session = get_manager()->get_group_session();

    c_life_cycle_helpers::update_matchmaking_search_criteria(posse_session, _life_cycle_session_type_posse, NULL, k_life_cycle_session_type_none, false);
    c_life_cycle_helpers::update_search_progress(posse_session, &m_component_search, group_session, &m_qos_listener_data);
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_gathering(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    m_component_gather.update(group_session);

    c_network_session_membership const * group_session_membership = group_session->get_session_membership();
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
    s_network_session_matchmaking_composition group_session_composition;
    e_network_session_matchmaking_composition_build_result result = network_session_build_matchmaking_composition(build_flags, group_session, _life_cycle_session_type_group, &group_session_composition);

    if ((result == _network_session_matchmaking_composition_build_result_success && group_session_composition.parties[_life_cycle_session_type_posse].party_count > 1) ||
        (group_session_membership->all_peers_established() && c_life_cycle_helpers::session_has_full_team_for_team_matchmaking(group_session)))
    {
        network_join_leave_group_session_and_swap_if_necessary(_join_destination_target);
        assert_tag_debug_untracked_jul_11_2011(552, network_join_is_leaving_or_will_leave_group());

        c_network_session_parameters * parameters = group_session->get_session_parameters();
        parameters->m_parameters.life_cycle.set_state(_life_cycle_state_matchmaking_assemble_team);
        generate_event(_event_message, "networking:logic:life_cycle:find_and_assemble_team: we have been joined, moving to assemble");
    }
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_searching(void)
{
    c_life_cycle_state_manager * manager = get_manager();
    c_network_session * group_session = manager->get_group_session();
    c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> update_flags;

    update_flags.set(_life_cycle_component_search_update_expect_local_machine_in_search_results_bit, m_component_gather.gathering());
    m_component_search.update(update_flags, group_session, _life_cycle_session_type_group);
}

void c_life_cycle_state_handler_matchmaking_find_and_assemble_team::update_leaving(void)
{
    if (m_component_search.searching())
    {
        c_life_cycle_state_manager * manager = get_manager();
        c_network_session * group_session = manager->get_group_session();
        c_network_session_membership const * group_session_membership = group_session->get_session_membership();

        if (m_component_search.searching_in_desperation() &&
            !group_session->is_peer_joining_this_session() &&
            group_session_membership->all_peers_established() &&
            network_join_number_of_joins_in_queue() == 0)
        {
            long elapsed_seconds = network_time_since(m_component_search.get_desperation_start_time()) / 1000;
            if (elapsed_seconds >= get_network_configuration().sub_0470_group.sub_04E4.m_u32_04F0)
            {
                e_life_cycle_disbanding_reason disbanding_reason = _life_cycle_disbanding_reason_none;
                generate_event(_event_message, "networking:logic:life_cycle:find_and_assemble_team: been searching for too long [%d sec], disbanding group", elapsed_seconds);

                c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags = network_life_cycle_get_matchmaking_composition_build_flags();
                s_network_session_matchmaking_composition group_session_composition;
                e_network_session_matchmaking_composition_build_result result = network_session_build_matchmaking_composition(build_flags, group_session, _life_cycle_session_type_group, &group_session_composition);
                assert_tag_debug_untracked_jul_11_2011(617, result == _network_session_matchmaking_composition_build_result_success);

                if (group_session_composition.parties[_life_cycle_session_type_squad].party_count == 1)
                {
                    disbanding_reason = _life_cycle_disbanding_reason_searching_too_long_pre_game;
                }
                else
                {
                    disbanding_reason = _life_cycle_disbanding_reason_searching_too_long;
                }
                c_life_cycle_helpers::disband_session(group_session, disbanding_reason);
            }
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> c_life_cycle_state_handler_matchmaking_find_and_assemble_team::build_gather_start_flags(void)
{
    c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> start_flags;
    start_flags.clear();
    start_flags.set(_life_cycle_component_gather_start_team_matchmaking_bit, true);
    return start_flags;
}

c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> c_life_cycle_state_handler_matchmaking_find_and_assemble_team::get_matchmaking_composition_build_flags(void)
{
    c_flags_no_init<e_network_session_matchmaking_composition_build_flags, unsigned char, k_network_session_matchmaking_composition_build_flags_count> build_flags;
    build_flags.clear();
    build_flags.set(_network_session_matchmaking_composition_build_team_matchmaking_bit, true);
    return build_flags;
}

/* ---------- reverse engineering */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
