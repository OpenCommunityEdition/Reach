#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_conditions_evaluation.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_conditions_evaluation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\megalogamengine\megalogamengine_conditions.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\equipment.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_kill_trigger_volumes.h"
#include "omaha\scenario\scenario_soft_ceilings.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool s_condition_if_parameters::evaluate(void) const
{
    bool result = false;
    switch (param_a.get_type())
    {
    case _variable_type_number:
    {
        long value_a = param_a.get_numeric()->evaluate();
        long value_b;
        if (param_b.get_type() == _variable_type_number)
        {
            value_b = param_b.get_numeric()->evaluate();
        }
        else if (param_b.get_type() == _variable_type_timer)
        {
#line 63
            assert_tag_debug_untracked_jul_11_2011(63, comparison!=_numeric_comparison_equal_to);
            value_b = param_b.get_timer()->try_and_get_seconds_left_for_display();
        }
        else
        {
            value_b = 0;
#line 69
            halt_tag_debug_untracked_jul_11_2011(69, "unreachable");
        }
        result = perform_numeric_comparison(value_a, value_b, comparison);
        break;
    }
    case _variable_type_timer:
    {
#line 78
        assert_tag_debug_untracked_jul_11_2011(78, comparison!=_numeric_comparison_equal_to);
        long value_a = param_a.get_timer()->try_and_get_seconds_left_for_display();
        long value_b;
        if (param_b.get_type() == _variable_type_timer)
        {
            value_b = param_b.get_timer()->try_and_get_seconds_left_for_display();
        }
        else if (param_b.get_type() == _variable_type_number)
        {
            value_b = param_b.get_numeric()->evaluate();
        }
        else
        {
            value_b = 0;
#line 94
            halt_tag_debug_untracked_jul_11_2011(94, "unreachable");
        }
        result = perform_numeric_comparison(value_a, value_b, comparison);
        break;
    }
    case _variable_type_object:
#line 102
        assert_tag_debug_untracked_jul_11_2011(102, param_b.get_type()==_variable_type_object);
        if (comparison == _numeric_comparison_equal_to)
        {
            result = param_a.get_object()->get_object_index() == param_b.get_object()->get_object_index();
        }
        else if (comparison == _numeric_comparison_not_equal_to)
        {
            result = param_a.get_object()->get_object_index() != param_b.get_object()->get_object_index();
        }
        else
        {
#line 114
            halt_tag_debug_untracked_jul_11_2011(114, "unreachable");
        }
        break;
    case _variable_type_player:
#line 120
        assert_tag_debug_untracked_jul_11_2011(120, param_b.get_type()==_variable_type_player);
        if (comparison == _numeric_comparison_equal_to)
        {
            result = param_a.get_player()->get_player_index() == param_b.get_player()->get_player_index();
        }
        else if (comparison == _numeric_comparison_not_equal_to)
        {
            result = param_a.get_player()->get_player_index() != param_b.get_player()->get_player_index();
        }
        else
        {
#line 132
            halt_tag_debug_untracked_jul_11_2011(132, "unreachable");
        }
        break;
    case _variable_type_team:
#line 138
        assert_tag_debug_untracked_jul_11_2011(138, param_b.get_type()==_variable_type_team);
        if (comparison == _numeric_comparison_equal_to)
        {
            result = param_a.get_team()->get_team_designator() == param_b.get_team()->get_team_designator();
        }
        else if (comparison == _numeric_comparison_not_equal_to)
        {
            result = param_a.get_team()->get_team_designator() != param_b.get_team()->get_team_designator();
        }
        else
        {
#line 150
            halt_tag_debug_untracked_jul_11_2011(150, "unreachable");
        }
        break;
    }
    return result;
}

bool perform_numeric_comparison(long value_a, long value_b, e_numeric_comparison comparison)
{
    bool result = false;
    switch (comparison)
    {
    case _numeric_comparison_less_than:
        result = value_a < value_b;
        break;
    case _numeric_comparison_greater_than:
        result = value_a > value_b;
        break;
    case _numeric_comparison_equal_to:
        result = value_a == value_b;
        break;
    case _numeric_comparison_less_than_or_equal_to:
        result = value_a <= value_b;
        break;
    case _numeric_comparison_greater_than_or_equal_to:
        result = value_a >= value_b;
        break;
    case _numeric_comparison_not_equal_to:
        result = value_a != value_b;
        break;
    default:
#line 39
        halt_tag_debug_untracked_jul_11_2011(39, "unreachable");
    }
    return result;
}

bool s_condition_object_in_area_parameters::evaluate(void) const
{
    bool result = false;
    if (area.is_player_reference())
    {
        long player_index = area.get_player_index();
        long unit_index = unit_index_from_player_index(player_index);
        if (player_index != NONE && unit_index != NONE)
        {
            s_player_data const * player_data = get_custom_game_engine_globals()->get_player_data(player_index);
            s_multiplayer_object_properties player_properties;
            s_multiplayer_object_boundary_geometry_data geometry;
            player_properties.boundary = player_data->m_boundary;
            multiplayer_object_calculate_boundary_geometry_from_properties(unit_index, &player_properties, &geometry, false);
            result = object_in_multiplayer_boundary(&object, &geometry);
        }
    }
    else
    {
        long object_index = area.get_object_index();
        if (object_index != NONE)
        {
            s_multiplayer_object_boundary_geometry_data geometry;
            multiplayer_object_calculate_boundary_geometry(object_index, &geometry, false);
            result = object_in_multiplayer_boundary(&object, &geometry);
        }
    }
    return result;
}

bool object_in_multiplayer_boundary(c_object_reference const * object, s_multiplayer_object_boundary_geometry_data const * geometry)
{
    bool result = false;
    long object_index = object->get_object_index();
    if (object_index != NONE)
    {
        if (object->is_player_reference())
        {
            result = player_in_multiplayer_object_boundary(object->get_player_index(), geometry);
        }
        else
        {
            real_point3d center_of_mass;
            object_get_center_of_mass(object_index, &center_of_mass);
            result = point_in_multiplayer_object_boundary(&center_of_mass, geometry);
        }
    }
    return result;
}

bool s_condition_player_died_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    s_player_death_info const * death_info = get_custom_game_engine_globals()->get_player_death_info(player_index);
    return death_info != NULL && killer_type.test(death_info->m_killer_type);
}

bool s_condition_team_disposition_parameters::evaluate(void) const
{
    e_multiplayer_team_designator team_designator_a = team.get_team_designator();
    e_multiplayer_team_designator team_designator_b = other_team.get_team_designator();
    e_disposition actual_disposition = get_disposition_between_team_designators(team_designator_a, team_designator_b);
    return actual_disposition == disposition;
}

bool s_condition_timer_expired_parameters::evaluate(void) const
{
    bool result = false;
    if (timer.get_max_value_ticks() >= 0)
    {
        c_game_engine_timer const * game_engine_timer = timer.get_timer();
        if (game_engine_timer != NULL)
        {
            result = game_engine_timer->is_expired();
        }
    }
    return result;
}

bool s_condition_object_is_type_parameters::evaluate(void) const
{
    bool result = false;
    long object_index = object.get_object_index();
    if (object_index != NONE)
    {
        object_datum const * object_data = static_cast<object_datum const *>(object_get(object_index));
        result = object_data->object.definition_index == object_type.get_object_definition_index();
    }
    return result;
}

bool s_condition_team_is_active_parameters::evaluate(void) const
{
    e_multiplayer_team_designator team_designator = team.get_team_designator();
    bool is_active = false;
    if (get_custom_game_engine_variant()->fire_teams_enabled())
    {
        is_active = team_designator == _multiplayer_team_designator_0 || team_designator == _multiplayer_team_designator_1;
    }
    else
    {
        e_multiplayer_team team_index = game_engine_team_designator_to_team_index(team_designator);
        is_active = game_engine_is_team_active(team_index);
    }
    return is_active;
}

bool s_condition_object_out_of_bounds_parameters::evaluate(void) const
{
    bool result = false;
    long object_index = object.get_object_index();
    if (object_index != NONE)
    {
        object_index = object_get_ultimate_parent(object_index);

        s_scenario_kill_volume_test_result test_result = { false };
        scenario_kill_trigger_volume_test_object(object_index, object.is_player_reference(), &test_result);

        bool any_soft_safe_volumes = false;
        bool any_hard_safe_volumes = false;
        bool inside_safe_volumes = false;
        c_multiplayer_object_iterator<object_datum> iterator;
        iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_safe_or_kill_volume_bit));
        while (iterator.next())
        {
            s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(
                object_header_block_get(iterator.get_index(), &iterator.get_datum()->object.multiplayer));
            s_multiplayer_object_boundary_geometry_data boundary_geometry;
            multiplayer_object_calculate_boundary_geometry(iterator.get_index(), &boundary_geometry, false);
            real_point3d center_of_mass;
            object_get_center_of_mass(object_index, &center_of_mass);
            bool in_boundary = point_in_multiplayer_object_boundary(&center_of_mass, &boundary_geometry);

            if (iterator.get_datum()->object.map_variant_index == NONE || !game_engine_is_sandbox())
            {
                if (multiplayer_properties->type == _multiplayer_object_type_safe_volume)
                {
                    if (multiplayer_properties->flags.test(_multiplayer_object_data_soft_volume_bit))
                    {
                        any_soft_safe_volumes = true;
                    }
                    else
                    {
                        any_hard_safe_volumes = true;
                    }
                    if (in_boundary)
                    {
                        inside_safe_volumes = true;
                    }
                }
                else if (in_boundary)
                {
                    if (multiplayer_properties->flags.test(_multiplayer_object_data_soft_volume_bit))
                    {
                        test_result.inside_soft_kill_volume = true;
                    }
                    else
                    {
                        test_result.inside_hard_kill_volume = true;
                    }
                }
            }
        }

        if (!inside_safe_volumes)
        {
            test_result.outside_hard_safe_volumes = any_hard_safe_volumes;
            test_result.outside_soft_safe_volumes = any_soft_safe_volumes;
        }

        result = test_result.inside_hard_kill_volume ||
            test_result.inside_soft_kill_volume ||
            test_result.outside_hard_safe_volumes ||
            test_result.outside_soft_safe_volumes ||
            scenario_soft_ceilings_object_is_on_kill_surface(object_index);
    }
    return result;
}

bool s_condition_player_is_fire_team_leader_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    bool is_leader = false;
    if (player_index != NONE)
    {
        is_leader = false;
    }
    return is_leader;
}

bool s_condition_player_assisted_with_kill_parameters::evaluate(void) const
{
    s_player_death_info const * player_death_info = get_custom_game_engine_globals()->get_player_death_info(dead_player.get_player_index());
    bool result = false;
    if (player_death_info != NULL)
    {
        long player_index = player.get_player_index();
        if (player_index != NONE)
        {
            result = player_death_info->m_assisting_players.test(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
        }
    }
    return result;
}

bool s_condition_object_matches_filter_parameters::evaluate(void) const
{
    bool result = false;
    long object_index = object.get_object_index();
    if (object_index != NONE && filter_index != NONE)
    {
        result = get_custom_game_engine_definition()->m_object_filters[filter_index].object_matches_filter(object_index);
    }
    return result;
}

bool s_condition_player_is_active_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    bool is_active = false;
    if (player_index != NONE)
    {
        is_active = player_is_active_and_in_game(player_index);
    }
    return is_active;
}

bool s_condition_equipment_is_active_parameters::evaluate(void) const
{
    long object_index = equipment.get_object_index();
    bool result = false;
    if (object_index != NONE && TEST_BIT(_object_type_mask_equipment, object_get_type(object_index)))
    {
        result = equipment_is_active(object_index);
    }
    return result;
}

bool s_condition_player_is_spartan_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    bool result = false;
    if (player_index != NONE && player_get_character_type(player_index) == _player_character_type_spartan)
    {
        result = true;
    }
    return result;
}

bool s_condition_player_is_elite_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    bool result = false;
    if (player_index != NONE && player_get_character_type(player_index) == _player_character_type_elite)
    {
        result = true;
    }
    return result;
}

bool s_condition_player_is_editor_parameters::evaluate(void) const
{
    long player_index = player.get_player_index();
    bool result = false;
    if (player_index != NONE && game_engine_is_player_in_edit_mode(player_index, NULL, NULL))
    {
        result = true;
    }
    return result;
}

bool s_condition_game_is_forge_parameters::evaluate(void) const
{
    return game_engine_is_sandbox();
}

/* ---------- private code */
