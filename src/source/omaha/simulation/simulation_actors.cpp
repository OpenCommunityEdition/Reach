#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_actors.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_actors.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\replication\replication_control_view.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_interface.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_actor::initialize(c_simulation_world * world, long simulation_actor_index, long unit_index)
{
    assert_tag_debug_untracked_jul_11_2011(35, world);
    assert_tag_debug_untracked_jul_11_2011(36, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
    assert_tag_debug_untracked_jul_11_2011(37, unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(38, !exists());

    m_simulation_actor_index = simulation_actor_index;
    m_unit_index = unit_index;
    m_world = world;

    if (game_is_authoritative())
    {
        unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        assert_tag_debug_untracked_jul_11_2011(48, unit->unit.actor_index!=NONE);
    }

    m_current_control_time = NONE;
    unit_control_clear(&m_current_control);
}

void c_simulation_actor::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(62, exists());

    m_simulation_actor_index = NONE;
    m_unit_index = NONE;
    m_world = NULL;
}

void c_simulation_actor::handle_authority_control(unit_control_data const * control)
{
    assert_tag_debug_untracked_jul_11_2011(75, exists());
    assert_tag_debug_untracked_jul_11_2011(76, control);
    assert_tag_debug_untracked_jul_11_2011(77, m_world);
    assert_tag_debug_untracked_jul_11_2011(78, m_world->is_authority());

    unit_control_verify(control);
    m_current_control = *control;
    m_current_control_time = game_time_get();
}

bool c_simulation_actor::generate_control(long * control_unit_index, unit_control_data * control)
{
    bool control_valid = false;

    assert_tag_debug_untracked_jul_11_2011(96, control_unit_index);
    assert_tag_debug_untracked_jul_11_2011(97, control);
    assert_tag_debug_untracked_jul_11_2011(98, exists());
    assert_tag_debug_untracked_jul_11_2011(99, m_world);

    c_simulation_view * view = m_world->get_authority_view();
    if (view != NULL)
    {
        c_replication_control_view * control_view = view->get_control_view();
        if (control_view != NULL)
        {
            s_player_motion actor_motion;
            long control_index = get_control_index();
            if (control_view->retrieve_motion(control_index, &actor_motion))
            {
                unit_control_data actor_control;
                simulation_game_reconstruct_simulated_control(&actor_motion, &actor_control);
                unit_control_verify(&actor_control);
                m_current_control = actor_control;
                m_current_control_time = game_time_get();
            }
        }
    }

    if (m_current_control_time != NONE &&
        game_ticks_to_seconds(static_cast<float>(game_time_get() - m_current_control_time)) < get_network_configuration().simulation.sub_0718.simulation_player_action_timeout_seconds)
    {
        unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(m_unit_index, _object_type_mask_unit));
        assert_tag_debug_untracked_jul_11_2011(141, unit->unit.simulation_actor_index==m_simulation_actor_index);
        unit_control_verify(&m_current_control);
        *control_unit_index = m_unit_index;
        *control = m_current_control;
        control_valid = true;
    }

    return control_valid;
}

bool c_simulation_actor::build_motion_data(unit_control_data const * control, s_player_motion * motion) const
{
    assert_tag_debug_untracked_jul_11_2011(159, control);
    assert_tag_debug_untracked_jul_11_2011(160, motion);
    unit_control_verify(control);
    assert_tag_debug_untracked_jul_11_2011(163, exists());
    assert_tag_debug_untracked_jul_11_2011(164, m_world);
    assert_tag_debug_untracked_jul_11_2011(165, m_world->is_authority());
    assert_tag_debug_untracked_jul_11_2011(166, m_unit_index!=NONE);

    simulation_game_build_motion_data_from_control(control, m_unit_index, motion);
    assert_tag_debug_untracked_jul_11_2011(170, player_motion_valid(motion));

    return true;
}

/* ---------- private code */
