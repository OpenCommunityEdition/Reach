/* ---------- headers */

#include "interfacelib\matchmaking_voter_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_matchmaking_voter_component_type_name = 0x001000BD,
    k_matchmaking_voter_component_type_category = 9,

    k_matchmaking_voter_component_property_current_option_index = 0x000E01AB,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_matchmaking_voter_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_matchmaking_voter_component_type_name,
    k_matchmaking_voter_component_type_category,
    cui_component_create<c_matchmaking_voter_component>,
    cui_component_clone<c_matchmaking_voter_component>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_matchmaking_voter_component_properties[] =
{
    {
        {
            k_matchmaking_voter_component_property_current_option_index,
            _cui_property_type_long,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_matchmaking_voter_component,
            long,
            &c_matchmaking_voter_component::get_current_option_index>,
        cui_set_scalar_property_by_value<
            c_matchmaking_voter_component,
            long,
            &c_matchmaking_voter_component::set_current_option_index>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_matchmaking_voter_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_matchmaking_voter_component_properties,
    1);

/* ---------- public code */

c_matchmaking_voter_component::c_matchmaking_voter_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_matchmaking_voter_component>::get(),
        c_cui_class_property_table<c_matchmaking_voter_component>::get_instance()),
    m_current_option_index(-1)
{
}

c_matchmaking_voter_component::c_matchmaking_voter_component(c_matchmaking_voter_component const & other) :
    c_event_handler_component(other),
    m_current_option_index(other.m_current_option_index)
{
}

long c_matchmaking_voter_component::get_current_option_index(void) const
{
    return m_current_option_index;
}

void c_matchmaking_voter_component::set_current_option_index(long option_index)
{
    m_current_option_index = option_index;
}

/* ---------- private code */

void c_matchmaking_voter_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        s_life_cycle_matchmaking_progress progress;
        user_interface_matchmaking_get_matchmaking_progress(&progress);
        if (m_current_option_index >= 0 && m_current_option_index < 4 && progress.progress_type == _life_cycle_matchmaking_progress_configuring_match)
        {
            if (progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting &&
                progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_flag_1))
            {
                unsigned char old_vote = 0;
                long peer_index = progress.configuring_match.local_peer_index;
                s_user_interface_matchmaking_vote vote;
                if (progress.configuring_match.voting_results.peer_voted_flags.test(peer_index))
                {
                    old_vote = progress.configuring_match.voting_results.peer_voting_results[peer_index].vote_flags.get_unsafe();
                }
                vote.set_unsafe(old_vote);
                long vote_count = vote.count_set();
                long votes_per_peer = progress.configuring_match.number_of_votes_per_peer;
                bool votes_visible = progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_vote_counts_visible_bit);
                if (votes_per_peer == 1 && votes_visible)
                {
                    vote.clear();
                    vote.set(m_current_option_index, true);
                }
                else if ((!vote.test(m_current_option_index) && vote_count < votes_per_peer) ||
                         (vote.test(m_current_option_index) && votes_visible))
                {
                    vote.toggle(m_current_option_index);
                }
                if (user_interface_group_set_matchmaking_vote(progress.configuring_match.configuring_progress.voting_round, &vote))
                {
                    generate_event(
                        _event_message,
                        "cui:matchmaking voter: changed vote from %X to %X for round %d",
                        old_vote,
                        vote.get_unsafe(),
                        progress.configuring_match.configuring_progress.voting_round);
                }
                else
                {
                    generate_event(
                        _event_error,
                        "cui:matchmaking voter: could not cast vote for round %d, option %d",
                        progress.configuring_match.configuring_progress.voting_round,
                        m_current_option_index);
                }
            }
        }
    }
}
