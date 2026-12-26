#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_actions_execution.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_actions_execution.h"

#include <math.h>

#include "blamlib\megalogamengine.h"
#include "blamlib\megalogamengine_boundary_state.h"
#include "blamlib\megalogamengine_map_objects.h"
#include "blamlib\megalogamengine_navpoint_state.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\cseries\cseries.h"
#include "omaha\devices\devices.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\game.h"
#include "omaha\game\game_currency.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_grief.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\game\megalogamengine\megalogamengine_actions.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\megalogamengine\megalogamengine_string_id_table.h"
#include "omaha\game\megalogamengine\megalogamengine_trigger.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_loadout_utilities.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_render.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\damage_info.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\scenario\scenario_interpolators.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"
#include "omaha\simulation\game_interface\simulation_game_engine_megalo_state_data.h"
#include "omaha\simulation\game_interface\simulation_game_engine_player.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_flags_no_init<long, unsigned long, 16> s_team_or_player_target::get_player_mask(void) const
{
    c_flags_no_init<long, unsigned long, 16> player_mask;

    player_mask.clear();
    if (type == _action_team_or_player_target_everyone)
    {
        player_mask.set_all();
    }
    else if (type == _action_team_or_player_target_player)
    {
        long player_index = player.get_player_index();

        if (player_index != NONE)
        {
            player_mask.set(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), true);
        }
    }
    else
    {
        e_multiplayer_team_designator team_designator = team.get_team_designator();
        c_player_in_game_iterator iterator;

        iterator.begin();
        while (iterator.next())
        {
            e_multiplayer_team_designator player_team_designator = game_engine_get_player_team_designator(iterator.get_index());

            player_mask.set(iterator.get_absolute_index(), team_designator == player_team_designator);
        }
    }

    return player_mask;
}

void s_action_set_score_parameters::execute(void) const
{
    if (game_engine_in_round())
    {
        c_game_statborg * statborg = game_engine_get_statborg();

        if (target.type == _action_team_or_player_target_player)
        {
            long player_index = target.player.get_player_index();

            if (player_index != NONE)
            {
                long old_score = statborg->get_player_stat(player_index, _statborg_entry_round_score);
                long new_score = compute_math_operation(old_score, value.evaluate(), operation);

                game_engine_adjust_player_score(player_index, new_score - old_score);
            }
        }
        else if (target.type == _action_team_or_player_target_team)
        {
            e_multiplayer_team_designator team_designator = target.team.get_team_designator();

            for (e_multiplayer_team team_index = _multiplayer_team_first; team_index <= _multiplayer_team_last; ++team_index)
            {
                e_multiplayer_team_designator test_team_designator = team_index_to_team_designator(team_index);

                if (team_designator == test_team_designator)
                {
                    long old_score = statborg->get_team_stat(team_index, _statborg_entry_round_score);
                    long new_score = compute_math_operation(old_score, value.evaluate(), operation);

                    statborg->adjust_team_stat(team_index, _statborg_entry_round_score, static_cast<short>(new_score - old_score), _game_results_statistic_in_round_score);
                }
            }
        }
    }
}

void s_action_create_object_parameters::execute(void) const
{
    long location_object_index = location.get_object_index();
    long object_definition_index = object_type.get_object_definition_index();

    if (location_object_index != NONE && object_definition_index != NONE)
    {
        s_object_placement_data placement_data;

        object_placement_data_new(&placement_data, object_definition_index, NONE, NULL);

        s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get('obje', object_definition_index));

        placement_data.variant_name = object_definition->default_variant_name;
        if (variant_name_index != NONE)
        {
            long variant_name = megalo_string_id_table_get_string_id(variant_name_index);

            if (variant_name != k_string_id_invalid && model_find_variant_by_name(object_definition->model_definition_index, variant_name) != NONE)
            {
                placement_data.variant_name = variant_name;
            }
            else
            {
                generate_event(_event_warning, "megalo: create_object: variant %s does not exist for object %s, using default", string_id_get_string_const(variant_name), tag_get_name(placement_data.definition_index));
            }
        }

        object_get_origin(location_object_index, &placement_data.position);
        object_get_orientation(location_object_index, &placement_data.forward, &placement_data.up);
        if (!flags.test(_create_object_absolute_orientation_bit))
        {
            placement_data.forward.k = 0.0f;
            placement_data.up = *global_up3d;
            normalize3d_with_default(&placement_data.forward, global_forward3d);
        }

        vector3d world_offset;

        offset.get_offset_relative_to_forward_and_up(&placement_data.forward, &placement_data.up, &world_offset);
        point_from_line3d(&placement_data.position, &world_offset, 1.0f, &placement_data.position);
        placement_data.multiplayer_properties.get()->team_designator = _multiplayer_team_designator_none;
        if (filter_index != NONE)
        {
            c_object_filter const * filter = &get_custom_game_engine_definition()->m_object_filters[filter_index];
            char const * label_string = filter->get_label_string();

            if (label_string)
            {
                long runtime_map_variant_label_index = game_engine_get_runtime_map_variant()->find_megalo_label_string(label_string);

                assert_tag_debug_untracked_jul_11_2011(211, runtime_map_variant_label_index!=NONE);
                placement_data.megalo_label_index = runtime_map_variant_label_index;
            }
            else
            {
                generate_event(_event_error, "megalo:create_object: tried to create object %s with a label from a filter that has no label.", tag_get_name(placement_data.definition_index));
            }
        }

        placement_data.flags.set(_object_placement_flag_play_creation_effect_bit, !flags.test(_create_object_suppress_effect_bit));
        placement_data.flags.set(_object_placement_flag_unknown11_bit, true);

        long object_index = object_new(&placement_data);

        if (object_index != NONE)
        {
            if (flags.test(_create_object_never_garbage_bit))
            {
                object_set_invalid_for_recycling(object_index, true);
            }
            simple_fix_havok_object_position(object_index, location_object_index, 0.0f, _havok_group_item);
            postprocess_megalo_object_creation(object_index);
            simulation_action_object_recapture_creation_data(object_index);
        }

        if (result.is_writeable())
        {
            result.set_value(object_index);
        }
    }
}

void postprocess_megalo_object_creation(long object_index)
{
    if (TEST_BIT(FLAG(_object_type_terminal) | FLAG(_object_type_machine) | FLAG(_object_type_control), object_get_type(object_index)))
    {
        s_scenario_device scenario_device;

        scenario_device.device.flags = 0;
        scenario_device.device.position_group_index = NONE;
        scenario_device.device.power_group_index = NONE;
        device_place(object_index, &scenario_device);
    }
}

void s_action_delete_object_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

        if (object->object.m_object_identifier.get_type() == _object_type_vehicle)
        {
            vehicle_eject_all_players(object_index);
        }
        g_megalo_objects_deleted_this_trigger++;
        object_delete(object_index);
    }
}

void s_action_navpoint_set_visible_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = get_navpoint_state_from_object_reference(&object);

    if (navpoint_state)
    {
        visibility_filter.apply_to(&navpoint_state->m_visibility_filter);
        simulation_update_navpoint_state_on_object_reference(&object);
    }
}

s_megalogamengine_navpoint_state * get_navpoint_state_from_object_reference(c_object_reference const * object_reference)
{
    s_megalogamengine_navpoint_state * navpoint_state = NULL;

    if (object_reference->is_player_reference())
    {
        long player_index = object_reference->get_player_index();

        if (player_index != NONE)
        {
            s_player_data * player = get_custom_game_engine_globals()->get_player_data(player_index);

            navpoint_state = &player->m_navpoint;
        }
    }
    else
    {
        long object_index = object_reference->get_object_index();
        s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

        if (megalo_object)
        {
            navpoint_state = &megalo_object->m_navpoint;
        }
    }

    return navpoint_state;
}

void simulation_update_navpoint_state_on_object_reference(c_object_reference const * object_reference)
{
    if (object_reference->is_player_reference())
    {
        long player_index = object_reference->get_player_index();

        if (player_index != NONE)
        {
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_navpoint_and_boundary_bit));
        }
    }
    else
    {
        long object_index = object_reference->get_object_index();

        if (object_index != NONE)
        {
            simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
        }
    }
}

void s_action_navpoint_set_icon_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = get_navpoint_state_from_object_reference(&object);

    if (navpoint_state)
    {
        e_chud_navpoint_icon_type icon_type = icon;

        if (icon == k_first_territory_navpoint_icon_type)
        {
            long territory = territory_index.evaluate() - 1;

            territory = PIN(territory, 0, 8);
            icon_type = static_cast<e_chud_navpoint_icon_type>(k_first_territory_navpoint_icon_type + territory);
        }
        navpoint_state->m_icon = icon_type;
        simulation_update_navpoint_state_on_object_reference(&object);
    }
}

void s_action_navpoint_set_priority_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = get_navpoint_state_from_object_reference(&object);

    if (navpoint_state)
    {
        navpoint_state->m_priority = priority;
        simulation_update_navpoint_state_on_object_reference(&object);
    }
}

void s_action_navpoint_set_timer_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = get_navpoint_state_from_object_reference(&object);

    if (navpoint_state)
    {
        navpoint_state->m_timer_index = timer_index;
        simulation_update_navpoint_state_on_object_reference(&object);
    }
}

void s_action_navpoint_set_visible_range_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = get_navpoint_state_from_object_reference(&object);

    if (navpoint_state)
    {
        long minimum_distance = PIN(minimum_range.evaluate(), NONE, 100);
        long maximum_distance = PIN(maximum_range.evaluate(), NONE, 100);

        navpoint_state->m_minimum_distance = static_cast<unsigned char>(minimum_distance);
        navpoint_state->m_maximum_distance = static_cast<unsigned char>(maximum_distance);
        simulation_update_navpoint_state_on_object_reference(&object);
    }
}

void s_action_set_parameters::execute(void) const
{
    switch (result.get_type())
    {
    case _variable_type_numeric:
    {
        assert_tag_debug_untracked_jul_11_2011(425, result.get_numeric()->is_writeable());

        long left_value = result.get_numeric()->evaluate();
        long right_value;

        switch (parameter.get_type())
        {
        case _variable_type_numeric:
            right_value = parameter.get_numeric()->evaluate();
            break;
        case _variable_type_timer:
            right_value = parameter.get_timer()->try_and_get_seconds_left_for_display();
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(440, "unreachable");
            break;
        }
        result.get_numeric()->set_value(compute_math_operation(left_value, right_value, operation));
        break;
    }
    case _variable_type_player:
        assert_tag_debug_untracked_jul_11_2011(449, result.get_player()->is_writeable());
        assert_tag_debug_untracked_jul_11_2011(450, parameter.get_type()==_variable_type_player);
        assert_tag_debug_untracked_jul_11_2011(451, operation==_math_operation_set);
        result.get_player()->set_value(parameter.get_player()->get_player_index());
        break;
    case _variable_type_team:
        assert_tag_debug_untracked_jul_11_2011(456, result.get_team()->is_writeable());
        assert_tag_debug_untracked_jul_11_2011(457, parameter.get_type()==_variable_type_team);
        assert_tag_debug_untracked_jul_11_2011(458, operation==_math_operation_set);
        result.get_team()->set_value(parameter.get_team()->get_team_designator());
        break;
    case _variable_type_object:
        assert_tag_debug_untracked_jul_11_2011(463, result.get_object()->is_writeable());
        assert_tag_debug_untracked_jul_11_2011(464, parameter.get_type()==_variable_type_object);
        assert_tag_debug_untracked_jul_11_2011(465, operation==_math_operation_set);
        result.get_object()->set_value(parameter.get_object()->get_object_index());
        break;
    case _variable_type_timer:
        assert_tag_debug_untracked_jul_11_2011(470, result.get_timer()->is_writeable());
        if (result.get_timer()->get_timer())
        {
            if (operation == _math_operation_set && parameter.get_type() == _variable_type_timer)
            {
                result.get_timer()->get_timer()->copy_from(parameter.get_timer()->get_const_timer());
            }
            else
            {
                long current_ticks = result.get_timer()->get_timer()->get_ticks_left();
                long operand_ticks;

                switch (parameter.get_type())
                {
                case _variable_type_numeric:
                    operand_ticks = parameter.get_numeric()->evaluate() * game_tick_rate();
                    break;
                case _variable_type_timer:
                    operand_ticks = parameter.get_timer()->get_const_timer()->get_ticks_left();
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(495, "unreachable");
                    break;
                }
                result.get_timer()->get_timer()->set_ticks_left(compute_math_operation(current_ticks, operand_ticks, operation));
            }
            result.get_timer()->mark_for_networking_update();
        }
        break;
    }
}

void s_action_set_boundary_parameters::execute(void) const
{
    s_multiplayer_object_boundary * boundary = NULL;
    s_multiplayer_object_boundary previous_boundary;
    bool is_player = false;

    if (object.is_player_reference())
    {
        long player_index = object.get_player_index();

        if (player_index != NONE)
        {
            s_player_data * player = get_custom_game_engine_globals()->get_player_data(player_index);

            previous_boundary = player->m_boundary;
            boundary = &player->m_boundary;
            is_player = true;
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_navpoint_and_boundary_bit));
        }
    }
    else
    {
        long object_index = object.get_object_index();

        if (object_index != NONE)
        {
            s_multiplayer_object_properties * multiplayer_properties = object_try_and_get_multiplayer(object_index);

            if (multiplayer_properties)
            {
                previous_boundary = multiplayer_properties->boundary;
                boundary = &multiplayer_properties->boundary;
            }
            else
            {
                generate_event(_event_warning, "megalogamengine:action_set_boundary: tried to set a boundary on an object without multiplayer properties - 0x%08X (%s)", object_index, object_describe(object_index));
            }
        }
    }

    if (boundary)
    {
        boundary->initialize();
        boundary->shape = shape;
        switch (shape)
        {
        case _multiplayer_object_boundary_shape_sphere:
            boundary->width_or_radius = pin_boundary_dimensions(static_cast<float>(width_or_radius.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            break;
        case _multiplayer_object_boundary_shape_cylinder:
            boundary->width_or_radius = pin_boundary_dimensions(static_cast<float>(width_or_radius.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            boundary->negative_height = pin_boundary_dimensions(static_cast<float>(negative_height.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            boundary->positive_height = pin_boundary_dimensions(static_cast<float>(positive_height.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            break;
        case _multiplayer_object_boundary_shape_box:
            boundary->width_or_radius = pin_boundary_dimensions(static_cast<float>(width_or_radius.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            boundary->box_length = pin_boundary_dimensions(static_cast<float>(box_length.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            boundary->negative_height = pin_boundary_dimensions(static_cast<float>(negative_height.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            boundary->positive_height = pin_boundary_dimensions(static_cast<float>(positive_height.evaluate()) * k_multiplayer_object_boundary_dimension_scale);
            break;
        }

        if (!is_player)
        {
            bool boundary_changed = memcmp(boundary, &previous_boundary, sizeof(s_multiplayer_object_boundary)) != 0;

            if (boundary_changed)
            {
                simulation_action_object_update_multiplayer_properties(object.get_object_index(), false);
            }
        }
    }
}

float pin_boundary_dimensions(float dimension)
{
    return real_pin(dimension, 0.0f, k_maximum_multiplayer_object_boundary_dimension);
}

void s_action_apply_player_traits_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        s_player_data * player_data = get_custom_game_engine_globals()->get_player_data(player_index);

        if (player_data->m_player_trait_indices.full())
        {
            generate_event(_event_warning, "megalogamengine:action_apply_player_traits: overflowed player traits stack for player %08X", player_index);
        }
        else
        {
            player_data->m_player_trait_indices.push_back(player_trait_index);
        }
    }
}

void s_action_set_pickup_filter_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

    if (megalo_object)
    {
        pickup_filter.apply_to(&megalo_object->m_pickup_filter);
        simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
    }
}

void s_action_set_respawn_filter_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

    if (megalo_object && can_set_respawn_filter_on_object(object_index))
    {
        respawn_filter.apply_to(&megalo_object->m_carrier_filter);
        simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
    }
}

bool can_set_respawn_filter_on_object(long object_index)
{
    s_multiplayer_object_properties const * multiplayer_properties = object_index != NONE ? object_try_and_get_multiplayer(object_index) : NULL;
    bool valid = object_index != NONE;

    if (multiplayer_properties && multiplayer_properties->type == _multiplayer_object_type_player_spawn_location)
    {
        valid = false;
    }

    return valid;
}

void s_action_set_fireteam_respawn_filter_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

    if (megalo_object && can_set_respawn_filter_on_object(object_index))
    {
        megalo_object->m_carrier_flags = fireteam_filter;
        simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
    }
}

void s_action_set_progress_bar_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

    if (megalo_object)
    {
        megalo_object->m_progress_bar.m_timer_index = timer_index;
        visibility_filter.apply_to(&megalo_object->m_progress_bar.m_visibility_filter);
        simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
    }
}

void s_action_hud_post_message_parameters::execute(void) const
{
    c_player_in_game_iterator player_iterator;
    c_static_stack<s_simulation_event_megalo_chud_message_data, 16> messages;
    c_flags_no_init<long, unsigned long, 16> player_mask = target.get_player_mask();

    if (!player_mask.is_clear())
    {
        assert_tag_debug_untracked_jul_11_2011(723, get_custom_game_engine_globals()->current_local_player==NONE);
        assert_tag_debug_untracked_jul_11_2011(724, get_custom_game_engine_globals()->current_target_player==NONE);
        assert_tag_debug_untracked_jul_11_2011(725, get_custom_game_engine_globals()->current_target_object==NONE);

        player_iterator.begin();
        while (player_iterator.next())
        {
            if (player_mask.test(player_iterator.get_absolute_index()))
            {
                messages.push();

                s_simulation_event_megalo_chud_message_data * message_data = messages.get_top();

                memset(message_data, 0, sizeof(*message_data));
                get_custom_game_engine_globals()->current_local_player = player_iterator.get_index();
                message_data->sound_index = sound_index == NONE ? NONE : sound_index;
                message_data->player_mask.set(player_iterator.get_absolute_index(), true);
                message.resolve_references(&message_data->message);

                for (long message_index = 0; message_index < messages.count() - 1; message_index++)
                {
                    if (messages[message_index].combine(message_data))
                    {
                        messages.pop();
                        break;
                    }
                }
            }
        }
        get_custom_game_engine_globals()->current_local_player = NONE;

        if (game_is_authoritative())
        {
            for (long message_index = 0; message_index < messages.count(); message_index++)
            {
                simulation_event_generate_for_client_player_mask(_simulation_event_type_megalo_chud_message, 0, NULL, messages[message_index].player_mask, sizeof(s_simulation_event_megalo_chud_message_data), &messages[message_index]);
                execute_megalo_chud_message(&messages[message_index]);
            }
        }
    }
}

void s_action_timer_set_rate_parameters::execute(void) const
{
    c_game_engine_timer * game_engine_timer = timer.get_timer();

    if (game_engine_timer)
    {
        game_engine_timer->set_rate(rate);
        timer.mark_for_networking_update();
    }
}

void s_action_print_variable_parameters::execute(void) const
{
    c_static_string<128> string;

    message.print_to_buffer(&string);
    output_message(string);
}

void s_action_get_player_holding_object_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    long player_index = NONE;

    if (object_index != NONE)
    {
        if (TEST_BIT(_object_type_mask_weapon | _object_type_mask_equipment, object_get_type(object_index)))
        {
            object_datum const * item = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_weapon | _object_type_mask_equipment));
            long unit_index = item->item.inventory_unit_index;

            if (unit_index != NONE)
            {
                player_index = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit))->unit.m_unknown_1CC;
            }
        }
    }
    result.set_value(player_index);
}

void s_action_for_each_parameters::execute(void) const
{
    long starting_player_index = get_custom_game_engine_globals()->current_player;
    long starting_object_index = get_custom_game_engine_globals()->current_object;
    long starting_team_designator = get_custom_game_engine_globals()->current_team;
    c_trigger const * trigger = &get_custom_game_engine_variant()->get_game_engine()->m_triggers[trigger_index];

    assert_tag_debug_untracked_jul_11_2011(842, trigger->is_inner_loop());
    trigger->update(get_custom_game_engine_variant()->get_game_engine());

    if (starting_object_index != NONE && object_is_being_deleted(starting_object_index))
    {
        starting_object_index = NONE;
    }
    get_custom_game_engine_globals()->current_player = starting_player_index;
    get_custom_game_engine_globals()->current_object = starting_object_index;
    get_custom_game_engine_globals()->current_team = starting_team_designator;
}

void s_action_end_round_parameters::execute(void) const
{
    game_engine_end_round_with_winner(NONE, false, _game_engine_end_condition_none);
}

void s_action_boundary_set_visible_parameters::execute(void) const
{
    s_megalo_object_boundary_state * boundary_state = get_boundary_state_from_object_reference(&object);

    if (boundary_state)
    {
        visibility_filter.apply_to(&boundary_state->m_visibility_filter);
        simulation_update_boundary_state_on_object_reference(&object);
    }
}

s_megalo_object_boundary_state * get_boundary_state_from_object_reference(c_object_reference const * object_reference)
{
    s_megalo_object_boundary_state * boundary_state = NULL;

    if (object_reference->is_player_reference())
    {
        long player_index = object_reference->get_player_index();

        if (player_index != NONE)
        {
            s_player_data * player = get_custom_game_engine_globals()->get_player_data(player_index);

            boundary_state = &player->m_boundary_state;
        }
    }
    else
    {
        long object_index = object_reference->get_object_index();
        s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

        if (megalo_object)
        {
            boundary_state = &megalo_object->m_boundary;
        }
    }

    return boundary_state;
}

void simulation_update_boundary_state_on_object_reference(c_object_reference const * object_reference)
{
    if (object_reference->is_player_reference())
    {
        long player_index = object_reference->get_player_index();

        simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_navpoint_and_boundary_bit));
    }
    else
    {
        long object_index = object_reference->get_object_index();

        simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
    }
}

void s_action_object_destroy_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        e_damage_reporting_type damage_reporting_type = _damage_reporting_type_script;
        object_datum const * destroyed_object = static_cast<object_datum const *>(object_get(object_index));
        s_object_definition const * destroyed_object_definition = static_cast<s_object_definition const *>(tag_get('obje', destroyed_object->object.definition_index));

        if (destroyed_object_definition->model_definition_index != NONE)
        {
            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, destroyed_object_definition->model_definition_index));

            if (model_definition->damage_reporting_type != _damage_reporting_type_unknown)
            {
                damage_reporting_type = model_definition->damage_reporting_type;
            }
        }

        s_damage_reporting_info damage_info;

        damage_reporting_info_build(&damage_info, damage_reporting_type, _damage_reporting_modifier_none);
        object_kill_instantly(object_index, true, no_statistics, false, NULL, damage_info);
    }
}

void s_action_object_set_invincibility_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_get(object_index));

        if (invincible.evaluate() == 0)
        {
            object->object.damage_flags.set(_object_cannot_take_damage_bit, false);
        }
        else
        {
            object->object.damage_flags.set(_object_cannot_take_damage_bit, true);
        }
    }
}

void s_action_random_parameters::execute(void) const
{
    long maximum = range.evaluate();

    if (maximum > 0)
    {
        result.set_value(_random_range(get_random_seed_address(), "megalo-random-number", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 995, 0, static_cast<short>(maximum)));
    }
}

void s_action_break_into_debugger_parameters::execute(void) const
{
    __debugbreak();
}

void s_action_object_get_orientation_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        vector3d forward;
        vector3d up;
        vector3d left;

        object_get_orientation_interpolated(object_index, &forward, &up);
        cross_product3d(&up, &forward, &left);

        vector3d const * vertical_axes[] = { global_up3d, global_down3d, global_down3d, global_up3d, global_up3d, global_down3d };
        vector3d const * local_axes[] = { &up, &left, &forward, &forward, &left, &up };
        long closest_orientation = 0;
        float best_dot = k_real_min;

        for (long axis_index = 0; axis_index < NUMBEROF(local_axes); axis_index++)
        {
            float dot_product = dot_product3d(local_axes[axis_index], vertical_axes[axis_index]);

            if (dot_product > best_dot)
            {
                best_dot = dot_product;
                closest_orientation = axis_index + 1;
            }
        }
        result.set_value(closest_orientation);
    }
}

void s_action_object_get_velocity_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        vector3d linear_velocity;

        object_get_localized_velocities(object_index, &linear_velocity, NULL, NULL, NULL);

        float speed = magnitude3d(&linear_velocity) * 10.0f;

        if (speed <= 0.1f)
        {
            result.set_value(0);
        }
        else
        {
            result.set_value(static_cast<long>(MAX(speed + 0.5f, 1.0f)));
        }
    }
}

void s_action_player_death_get_killing_player_parameters::execute(void) const
{
    long player_index = dead_player.get_player_index();
    s_player_death_info const * death_info = get_custom_game_engine_globals()->get_player_death_info(player_index);

    if (death_info)
    {
        result.set_value(death_info->m_killer_player_index);
    }
}

void s_action_player_death_get_damage_type_parameters::execute(void) const
{
    long player_index = dead_player.get_player_index();
    s_player_death_info const * death_info = get_custom_game_engine_globals()->get_player_death_info(player_index);

    if (death_info)
    {
        result.set_value(death_info->m_damage_reporting_type);
    }
}

void s_action_player_death_get_special_type_parameters::execute(void) const
{
    long player_index = dead_player.get_player_index();
    s_player_death_info const * death_info = get_custom_game_engine_globals()->get_player_death_info(player_index);

    if (death_info)
    {
        result.set_value(death_info->m_special_death_type);
    }
}

void s_action_debugging_enable_tracing_parameters::execute(void) const
{
    g_debug_megalo_tracing = tracing_enabled;
}

void s_action_object_attach_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    long parent_object_index = parent_object.get_object_index();
    static float const k_maximum_attach_distance = 1.0f;
    static float const k_maximum_attach_distance_squared = SQR(k_maximum_attach_distance);

    if (object_index != NONE && parent_object_index != NONE && object_index != parent_object_index)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));

        if (TEST_BIT(_object_type_mask_weapon, object_get_type(object_index)))
        {
            object_datum const * weapon = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_type_mask_weapon));

            if (weapon->item.in_unit_inventory)
            {
                unit_force_drop_weapon(weapon->item.inventory_unit_index, object_index, true, false);
            }
        }

        if (object->object.parent_object_index == NONE)
        {
            real_point3d world_position;
            vector3d forward;
            vector3d up;
            vector3d attachment_offset;

            object_get_origin(parent_object_index, &world_position);
            object_get_orientation(parent_object_index, &forward, &up);
            if (!absolute_orientation)
            {
                forward.k = 0.0f;
                normalize3d_with_default(&forward, global_forward3d);
                up = *global_up3d;
            }
            offset.get_offset_relative_to_forward_and_up(&forward, &up, &attachment_offset);
            point_from_line3d(&world_position, &attachment_offset, 1.0f, &world_position);

            long closest_node = NONE;
            float closest_distance_squared = k_real_max;
            long node_count;
            real_matrix4x3 const * node_matrices = object_get_node_matrices(parent_object_index, &node_count);

            for (long node_index = 0; node_index < node_count; node_index++)
            {
                float distance_squared = distance_squared3d(&node_matrices[node_index].position, &world_position);

                if (closest_node == NONE || distance_squared < closest_distance_squared)
                {
                    closest_node = node_index;
                    closest_distance_squared = distance_squared;
                }
            }

            if (closest_node != NONE)
            {
                object_set_position(object_index, &world_position, NULL, NULL, NULL);
                object_attach_to_node_immediate(parent_object_index, object_index, static_cast<short>(closest_node));
            }
        }
    }
}

void s_action_object_detach_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_detach(object_index);
    }
}

void s_action_player_get_place_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long place = game_engine_get_player_place(player_index) + 1;

    result.set_value(place);
}

void s_action_team_get_place_parameters::execute(void) const
{
    e_multiplayer_team_designator team_designator = team.get_team_designator();
    e_multiplayer_team team_index = game_engine_team_designator_to_team_index(team_designator);
    long place = game_engine_get_team_place(team_index) + 1;

    result.set_value(place);
}

void s_action_player_get_killing_spree_count_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long kill_count = 0;

    if (player_index != NONE)
    {
        kill_count = incident_get_player_kills_in_a_row(player_index);
    }
    result.set_value(kill_count);
}

void s_action_player_adjust_money_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        long balance = game_currency_get_player_balance(player_index);
        long adjustment = compute_math_operation(balance, value.evaluate(), operation) - balance;

        game_currency_issue_player_adjustment_direct(player_index, adjustment, _game_currency_award_policy_0);
    }
}

void s_action_player_enable_purchases_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        s_player_data * player_data = get_custom_game_engine_globals()->get_player_data(player_index);
        c_flags<e_player_purchase_mode, unsigned char, k_player_purchase_mode_count> enabled_modes;

        enabled_modes.clear();
        if (enabled.evaluate() != 0)
        {
            enabled_modes.set_all();
        }
        player_data->m_purchase_modes = (player_data->m_purchase_modes & ~modes) | (modes & enabled_modes);
        simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_misc_bit));
    }
}

void s_action_player_get_vehicle_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long vehicle_object_index = NONE;

    if (player_index != NONE)
    {
        long unit_index = DATUM_GET(player_data, player_datum, player_index)->unit_index;

        if (unit_index != NONE)
        {
            object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));

            if (unit->object.parent_object_index != NONE && unit->unit.m_unknown_32E != NONE)
            {
                vehicle_object_index = object_get_ultimate_parent(unit_index);
                if (!TEST_BIT(_object_type_mask_vehicle, object_get_type(vehicle_object_index)))
                {
                    vehicle_object_index = NONE;
                }
            }
        }
    }
    result.set_value(vehicle_object_index);
}

void s_action_player_set_vehicle_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long vehicle_index = vehicle.get_object_index();

    if (player_index != NONE && vehicle_index != NONE && TEST_BIT(_object_type_mask_vehicle, object_get_type(vehicle_index)))
    {
        player_force_enter_vehicle(player_index, vehicle_index);
    }
}

void s_action_player_set_unit_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long unit_index = unit.get_object_index();

    if (player_index != NONE && unit_index != NONE && TEST_BIT(_object_type_mask_biped, object_get_type(unit_index)))
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, player_index);

        if (player->unit_index == NONE || TEST_BIT(_object_type_mask_biped, object_get_type(player->unit_index)))
        {
            object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));

            if (unit->unit.m_unknown_1CC == NONE)
            {
                player_set_unit_index(player_index, unit_index);
                player_increment_control_context(player_index);
            }
        }
    }
}

void s_action_timer_reset_parameters::execute(void) const
{
    c_game_engine_timer * game_engine_timer = timer.get_timer();

    if (game_engine_timer)
    {
        game_engine_timer->initialize(timer.get_max_value_ticks());
        game_engine_timer->set_rate(_game_engine_timer_rate_stopped);
        timer.mark_for_networking_update();
    }
}

void s_action_weapon_set_pickup_priority_parameters::execute(void) const
{
    long weapon_index = weapon.get_object_index();

    if (weapon_index != NONE && TEST_BIT(_object_type_mask_weapon, object_get_type(weapon_index)))
    {
        bool create_if_missing = priority == _weapon_pickup_priority_2;
        s_megalo_object_datum * megalo_object = megalo_object_datum_get(weapon_index, create_if_missing);

        if (megalo_object)
        {
            megalo_object->m_pickup_priority = priority;
            simulation_action_object_update(weapon_index, _simulation_object_update_megalo_state_bit);
        }
    }
}

void s_action_object_bounce_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        vector3d linear_acceleration;
        real_point3d center_of_mass;
        vector3d angular_acceleration;

        _random_vector_in_cone3d(get_random_seed_address(), "megalo-action-object-bounce-linear", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1435, global_up3d, 10.0f * k_degrees_to_radians, 30.0f * k_degrees_to_radians, &linear_acceleration);
        object_get_center_of_mass(object_index, &center_of_mass);
        _random_direction3d(get_random_seed_address(), "megalo-action-object-bounce-angular-direction", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1438, &angular_acceleration);
        scale_vector3d(&angular_acceleration, _real_random_range(get_random_seed_address(), "megalo-action-object-bounce-angular-magnitude", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1440, 1.0f, 4.0f), &angular_acceleration);
        object_scale_acceleration(object_index, &linear_acceleration, &angular_acceleration);
        object_apply_acceleration(object_index, 0, &center_of_mass, &linear_acceleration, &angular_acceleration);
    }
}

void s_action_hud_widget_set_text_parameters::execute(void) const
{
    c_megalogamengine_widget * widget = get_custom_game_engine_globals()->m_widgets.get(widget_index);

    widget->m_label = text;
    simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_first_widget_bit + widget_index));
}

void s_action_hud_widget_set_value_parameters::execute(void) const
{
    c_megalogamengine_widget * widget = get_custom_game_engine_globals()->m_widgets.get(widget_index);

    widget->m_value = text;
    simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_first_widget_bit + widget_index));
}

void s_action_hud_widget_set_meter_parameters::execute(void) const
{
    c_megalogamengine_widget * widget = get_custom_game_engine_globals()->m_widgets.get(widget_index);

    widget->m_meter_input = input;
    simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_first_widget_bit + widget_index));
}

void s_action_hud_widget_set_icon_parameters::execute(void) const
{
    c_megalogamengine_widget * widget = get_custom_game_engine_globals()->m_widgets.get(widget_index);

    widget->m_icon_index = icon_index;
    simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_first_widget_bit + widget_index));
}

void s_action_hud_widget_set_visibility_parameters::execute(void) const
{
    c_megalogamengine_widget * widget = get_custom_game_engine_globals()->m_widgets.get(widget_index);
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        widget->m_player_visibility.set(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), visible);
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_megalo_first_widget_bit + widget_index));
    }
}

void s_action_play_sound_parameters::execute(void) const
{
    s_simulation_event_megalo_chud_message_data message_data;

    message_data.sound_index = sound_index;
    message_data.player_mask = target.get_player_mask();
    message_data.message.initialize();
    message_data.immediate = immediate;

    if (game_is_authoritative())
    {
        simulation_event_generate_for_client_player_mask(_simulation_event_type_megalo_chud_message, 0, NULL, message_data.player_mask, sizeof(message_data), &message_data);
        execute_megalo_chud_message(&message_data);
    }
}

void s_action_object_set_scale_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        float object_scale = real_max(static_cast<float>(scale.evaluate()) / 100.0f, 0.0f);

        object_set_scale(object_index, object_scale, 0.0f);
        simulation_action_object_update(object_index, _simulation_object_update_scale_bit);
    }
}

void s_action_navpoint_set_text_parameters::execute(void) const
{
    s_megalogamengine_navpoint_state * navpoint_state = NULL;

    if (object.is_player_reference())
    {
        long player_index = object.get_player_index();

        if (player_index != NONE)
        {
            navpoint_state = &get_custom_game_engine_globals()->get_player_data(player_index)->m_navpoint;
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_misc_bit));
        }
    }
    else
    {
        long object_index = object.get_object_index();

        if (object_index != NONE)
        {
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);

            if (megalo_object)
            {
                navpoint_state = &megalo_object->m_navpoint;
                simulation_action_object_update(object_index, _simulation_object_update_megalo_state_bit);
            }
        }
    }

    if (navpoint_state)
    {
        navpoint_state->m_text = text;
    }
}

void s_action_object_get_shield_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        result.set_value(static_cast<long>(PIN(object_get_shield_vitality(object_index), 0.0f, 4.0f) * 100.0f));
    }
}

void s_action_object_get_health_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        float minimum_vitality = static_cast<object_datum const *>(object_get(object_index))->object.damage_flags.test(_object_dead_bit) ? 0.0f : 0.01f;

        result.set_value(static_cast<long>(PIN(object_get_body_vitality(object_index), minimum_vitality, 1.0f) * 100.0f));
    }
}

void s_action_player_set_objective_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        s_player_objective_data * objective_data = &get_custom_game_engine_globals()->get_player_data(player_index)->m_objective;

        if (objective_data->m_title != objective)
        {
            objective_data->m_title = objective;
            objective_data->m_last_changed_time = game_time_get();
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_objective_bit));
        }
    }
}

void s_action_player_set_objective_allegiance_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        s_player_objective_data * objective_data = &get_custom_game_engine_globals()->get_player_data(player_index)->m_objective;

        if (objective_data->m_description != allegiance)
        {
            objective_data->m_description = allegiance;
            objective_data->m_last_changed_time = game_time_get();
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_objective_bit));
        }
    }
}

void s_action_player_set_objective_allegiance_icon_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        s_player_objective_data * objective_data = &get_custom_game_engine_globals()->get_player_data(player_index)->m_objective;

        if (objective_data->m_allegiance_icon_index != icon_index)
        {
            objective_data->m_allegiance_icon_index = icon_index;
            objective_data->m_last_changed_time = game_time_get();
            simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_objective_bit));
        }
    }
}

void s_action_team_set_coop_spawning_parameters::execute(void) const
{
    e_multiplayer_team_designator team_designator = team.get_team_designator();

    if (team_designator != _multiplayer_team_designator_none)
    {
        c_player_in_game_iterator iterator;

        iterator.begin();
        while (iterator.next())
        {
            if (team_index_to_team_designator(iterator.get_datum()->team.get_multiplayer_team()) == team_designator)
            {
                get_custom_game_engine_globals()->get_player_data(iterator.get_index())->m_respawn.m_coop_spawning_enabled = enabled;
                simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(iterator.get_index()), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_misc_bit));
            }
        }
        simulation_update_megalo_team_respawn_data(team_designator);
    }
}

void s_action_team_set_primary_respawn_object_parameters::execute(void) const
{
    c_player_in_game_iterator player_iterator;
    e_multiplayer_team_designator team_designator = team.get_team_designator();
    long object_index = respawn_object.get_object_index();
    bool valid = false;
    s_megalo_object_datum const * megalo_object = megalo_object_datum_get(object_index, false);

    if (megalo_object)
    {
        valid = megalo_object->m_carrier_filter.team_matches_filter(team_designator, get_object_team_designator(object_index));
    }
    else
    {
        valid = object_index == NONE;
    }

    if (valid)
    {
        player_iterator.begin();
        while (player_iterator.next())
        {
            if (team_index_to_team_designator(player_iterator.get_datum()->team.get_multiplayer_team()) == team_designator)
            {
                bool player_can_use_object = object_index == NONE || megalo_object->m_carrier_flags.test(static_cast<unsigned char>(player_get_fireteam_index(player_iterator.get_index())));

                if (player_can_use_object)
                {
                    player_set_primary_respawn_object_index(player_iterator.get_index(), object_index);
                }
            }
        }
    }
}

void s_action_player_set_primary_respawn_object_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        long object_index = respawn_object.get_object_index();

        if (object_index != NONE)
        {
            s_megalo_object_datum const * megalo_object = megalo_object_datum_get(object_index, false);
            long fireteam_index = player_get_fireteam_index(player_index);

            if (megalo_object && megalo_object->m_carrier_filter.player_matches_filter(player_index, get_object_team_designator(object_index)) && (fireteam_index == NONE || megalo_object->m_carrier_flags.test(static_cast<unsigned char>(fireteam_index))))
            {
                player_set_primary_respawn_object_index(player_index, object_index);
            }
        }
        else
        {
            player_set_primary_respawn_object_index(player_index, object_index);
        }
    }
}

void s_action_player_get_fireteam_index_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long fireteam_index = 0;

    if (player_index != NONE)
    {
        fireteam_index = player_get_fireteam_index(player_index);
    }
    result.set_value(fireteam_index);
}

void s_action_player_set_fireteam_index_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long new_fireteam_index = fireteam_index.evaluate();

    if (player_index != NONE && VALID_INDEX(new_fireteam_index, k_maximum_player_fireteams))
    {
        player_set_fireteam_index(player_index, new_fireteam_index);
    }
}

void s_action_object_adjust_shield_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        float adjustment = static_cast<float>(value.evaluate()) / 100.0f;

        if (!object->object.damage_flags.test(_object_dead_bit))
        {
            bool shield_already_depleted = object->object.damage_flags.test(_object_shield_depleted_bit);
            float old_vitality = object_get_shield_vitality(object_index);
            float new_vitality = old_vitality;

            switch (operation)
            {
            case _math_operation_add:
                new_vitality += adjustment;
                break;
            case _math_operation_divide:
                if (adjustment > k_real_epsilon)
                {
                    new_vitality /= adjustment;
                }
                break;
            case _math_operation_multiply:
                new_vitality *= adjustment;
                break;
            case _math_operation_subtract:
                new_vitality -= adjustment;
                break;
            case _math_operation_set:
                new_vitality = adjustment;
                break;
            }

            new_vitality = PIN(new_vitality, 0.0f, 4.0f);
            if (new_vitality < old_vitality)
            {
                short stun_duration = object_get_shield_stun_duration(object_index);

                object_shield_stun(object_index, MAX(object_get_shield_stun_ticks(object_index), stun_duration));
            }
            object_set_shield_vitality(object_index, new_vitality);
            if (new_vitality == 0.0f)
            {
                object_deplete_shield(object_index, true, NULL);
            }
            else if (shield_already_depleted)
            {
                object_deplete_shield(object_index, false, NULL);
            }
        }
    }
}

void s_action_object_adjust_health_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        float adjustment = static_cast<float>(value.evaluate()) / 100.0f;

        if (!object->object.damage_flags.test(_object_dead_bit))
        {
            float new_vitality = object_get_body_vitality(object_index);

            switch (operation)
            {
            case _math_operation_add:
                new_vitality += adjustment;
                break;
            case _math_operation_divide:
                if (adjustment > k_real_epsilon)
                {
                    new_vitality /= adjustment;
                }
                break;
            case _math_operation_multiply:
                new_vitality *= adjustment;
                break;
            case _math_operation_subtract:
                new_vitality -= adjustment;
                break;
            case _math_operation_set:
                new_vitality = adjustment;
                break;
            }

            new_vitality = PIN(new_vitality, 0.0f, 1.0f);
            object_set_body_vitality(object_index, new_vitality);
            if (new_vitality == 0.0f)
            {
                s_damage_reporting_info damage_info;

                damage_reporting_info_build(&damage_info, _damage_reporting_type_script, _damage_reporting_modifier_none);
                object_kill_instantly(object_index, true, false, false, NULL, damage_info);
            }
        }
    }
}

void s_action_object_get_distance_parameters::execute(void) const
{
    long start_object_index = from_object.get_object_index();
    long target_object_index = to_object.get_object_index();
    float distance = -1.0f;

    if (start_object_index != NONE && target_object_index != NONE)
    {
        real_point3d start_position;
        real_point3d target_position;

        object_get_center_of_mass(start_object_index, &start_position);
        object_get_center_of_mass(target_object_index, &target_position);
        distance = 10.0f * distance3d(&start_position, &target_position);
    }
    result.set_value(static_cast<long>(distance + 0.5f));
}

void s_action_object_adjust_maximum_shield_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_get(object_index));
        float adjustment_value = static_cast<float>(value.evaluate());
        float current_vitality = object_get_shield_vitality(object_index);
        float shield = current_vitality * object->object.maximum_shield_vitality;

        if (!object->object.damage_flags.test(_object_dead_bit))
        {
            switch (operation)
            {
            case _math_operation_add:
                object->object.maximum_shield_vitality += adjustment_value;
                break;
            case _math_operation_divide:
                if (adjustment_value > k_real_epsilon)
                {
                    object->object.maximum_shield_vitality /= adjustment_value;
                }
                break;
            case _math_operation_multiply:
                object->object.maximum_shield_vitality *= adjustment_value;
                break;
            case _math_operation_subtract:
                object->object.maximum_shield_vitality -= adjustment_value;
                break;
            case _math_operation_set:
                object->object.maximum_shield_vitality = adjustment_value;
                break;
            }

            object->object.maximum_shield_vitality = MAX(object->object.maximum_shield_vitality, 0.0f);
            object->object.maximum_shield_vitality = ceil(object->object.maximum_shield_vitality);
            if (object->object.maximum_shield_vitality == 0.0f)
            {
                current_vitality = 0.0f;
            }
            else
            {
                current_vitality = shield / object->object.maximum_shield_vitality;
            }
            object_set_shield_vitality(object_index, current_vitality);
            simulation_action_object_update(object_index, _simulation_object_update_maximum_vitality_bit);
        }
    }
}

void s_action_object_adjust_maximum_health_parameters::execute(void) const
{
    long object_index = object.get_object_index();

    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_get(object_index));
        float adjustment = static_cast<float>(value.evaluate());
        float old_vitality = object_get_body_vitality(object_index);

        if (!object->object.damage_flags.test(_object_dead_bit))
        {
            switch (operation)
            {
            case _math_operation_add:
                object->object.maximum_body_vitality += adjustment;
                break;
            case _math_operation_divide:
                if (adjustment > k_real_epsilon)
                {
                    object->object.maximum_body_vitality /= adjustment;
                }
                break;
            case _math_operation_multiply:
                object->object.maximum_body_vitality *= adjustment;
                break;
            case _math_operation_subtract:
                object->object.maximum_body_vitality -= adjustment;
                break;
            case _math_operation_set:
                object->object.maximum_body_vitality = adjustment;
                break;
            }

            object->object.maximum_body_vitality = MAX(object->object.maximum_body_vitality, 0.0f);
            object->object.maximum_body_vitality = ceil(object->object.maximum_body_vitality);
            if (object->object.maximum_body_vitality == 0.0f)
            {
                s_damage_reporting_info damage_info;

                damage_reporting_info_build(&damage_info, _damage_reporting_type_script, _damage_reporting_modifier_none);
                object_deplete_body_silent(object_index, global_damage_owner_unknown, damage_info);
            }
            else
            {
                object_set_body_vitality(object_index, old_vitality / object->object.maximum_body_vitality);
            }
            simulation_action_object_update(object_index, _simulation_object_update_maximum_vitality_bit);
        }
    }
}

void s_action_player_set_requisition_palette_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        e_requisition_palette_type palette_type = palette;

        if (!VALID_INDEX(palette_type, k_requisition_palette_type_count))
        {
            generate_event(_event_error, "megalo: requisition: attempt to player_set_requisition_palette with invalid index (%i)", palette_type);
            palette_type = _requisition_palette_type_0;
        }
        get_custom_game_engine_globals()->get_player_data(player_index)->m_requisition_palette = palette_type;
    }
}

void s_action_device_set_power_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float device_power = static_cast<float>(PIN(static_cast<float>(power.evaluate()) / 100.0, 0.0, 1.0));

        device_set_power(device_index, device_power);
    }
    else
    {
        generate_event(_event_error, "megalo: device_set_power: ignoring invalid device name.");
    }
}

void s_action_device_get_power_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float power = device_get_power(device_index);

        result.set_value(static_cast<long>(PIN(power * 100.0, 0.0, 100.0)));
    }
    else
    {
        result.set_value(0);
        generate_event(_event_error, "megalo: device_get_power: ignoring invalid device name and setting result to 0.");
    }
}

void s_action_device_set_position_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float device_position = static_cast<float>(PIN(static_cast<float>(position.evaluate()) / 100.0, 0.0, 1.0));

        device_set_desired_position(device_index, device_position);
    }
    else
    {
        generate_event(_event_error, "megalo: device_set_position: ignoring invalid device name.");
    }
}

void s_action_device_get_position_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float position = device_get_position(device_index);

        result.set_value(static_cast<long>(PIN(position * 100.0, 0.0, 100.0)));
    }
    else
    {
        result.set_value(0);
        generate_event(_event_error, "megalo: device_get_position: ignoring invalid device name and setting result to 0.");
    }
}

void s_action_adjust_grenades_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long unit_index = player_index != NONE ? DATUM_GET(player_data, player_datum, player_index)->unit_index : NONE;

    if (unit_index != NONE)
    {
        object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        long old_grenade_count = unit->unit.grenade_counts[grenade_type];
        long new_grenade_count = PIN(compute_math_operation(old_grenade_count, value.evaluate(), operation), 0, 4);

        if (old_grenade_count != new_grenade_count)
        {
            unit->unit.grenade_counts[grenade_type] = static_cast<char>(new_grenade_count);
            unit_networking_handle_grenade_count_change(unit_index);
        }
    }
    else
    {
        generate_event(_event_warning, "megalo: adjust_grenades: attempted to adjust grenades of a unit-less player.");
    }
}

void s_action_submit_incident_parameters::execute(void) const
{
    submit_incident_execute(incident_id, cause, effect, 0);
}

void submit_incident_execute(long incident_id, s_team_or_player_target cause, s_team_or_player_target effect, long custom_value)
{
    s_incident_metadata metadata;

    incident_metadata_initialize(&metadata);

    if (cause.type == _action_team_or_player_target_player)
    {
        long player_index = cause.player.get_player_index();

        if (player_index != NONE)
        {
            incident_metadata_set_cause_data_from_player(player_index, &metadata);
        }
    }
    else
    {
        incident_metadata_set_cause_data_from_team(game_engine_team_designator_to_team_index(cause.team.get_team_designator()), &metadata);
    }

    if (effect.type == _action_team_or_player_target_player)
    {
        long player_index = effect.player.get_player_index();

        if (player_index != NONE)
        {
            incident_metadata_set_effect_data_from_player(player_index, &metadata);
        }
    }
    else
    {
        incident_metadata_set_effect_data_from_team(game_engine_team_designator_to_team_index(effect.team.get_team_designator()), &metadata);
    }

    if (custom_value >= SHRT_MIN && custom_value <= SHRT_MAX)
    {
        metadata.custom_value = static_cast<unsigned short>(custom_value);
    }
    else
    {
        generate_event(_event_error, "megalo: action_submit_incident has a custom value %d that is out of the range %d to %d, setting custom value to 0.", custom_value, SHRT_MIN, SHRT_MAX);
        metadata.custom_value = 0;
    }

    c_incident_iterator iterator;

    iterator.begin();
    for (long incident_index = 0; iterator.next() && incident_index < incident_id; incident_index++)
    {
        // walk to the requested incident
    }

    long incident_name = iterator.get_incident_definition()->name;

    submit_incident_content_defined(incident_name, metadata);
}

void s_action_submit_incident_with_custom_value_parameters::execute(void) const
{
    submit_incident_execute(incident_id, cause, effect, custom_value.evaluate());
}

void s_action_set_loadout_palette_parameters::execute(void) const
{
    if (target.type == _action_team_or_player_target_player)
    {
        long player_index = target.player.get_player_index();

        if (player_index != NONE)
        {
            player_set_loadout_palette_type(player_index, palette);
        }
    }
    else
    {
        team_designator_set_loadout_palette_type(target.team.get_team_designator(), palette);
    }
}

void s_action_device_set_position_track_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        long animation_name = megalo_string_id_table_get_string_id(animation_name_index);

        device_set_position_track(device_index, animation_name, static_cast<float>(position.evaluate()));
    }
    else
    {
        generate_event(_event_error, "megalo: device_set_position_track: ignoring invalid device name.");
    }
}

void s_action_device_animate_position_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float device_position = static_cast<float>(PIN(static_cast<float>(position.evaluate()) / 100.0, 0.0, 1.0));

        device_animate_position(device_index, device_position, static_cast<float>(duration.evaluate()), static_cast<float>(acceleration_time.evaluate()), static_cast<float>(deceleration_time.evaluate()), false);
    }
    else
    {
        generate_event(_event_error, "megalo: device_animate_position: ignoring invalid device name.");
    }
}

void s_action_device_set_position_immediate_parameters::execute(void) const
{
    long device_index = get_device_index_from_object_reference(&device);

    if (device_index != NONE)
    {
        float device_position = static_cast<float>(PIN(static_cast<float>(position.evaluate()) / 100.0, 0.0, 1.0));

        device_set_actual_position(device_index, device_position);
    }
    else
    {
        generate_event(_event_error, "megalo: device_set_actual_position: ignoring invalid device name.");
    }
}

void s_action_saved_film_insert_marker_parameters::execute(void) const
{
    c_static_wchar_string<128> wide_marker_name;
    c_static_string<256> marker_name;

    label.print_to_buffer(&wide_marker_name);
    marker_name.set_wchar(wide_marker_name);
    saved_film_manager_insert_marker(game_seconds_integer_to_ticks(offset_seconds.evaluate()), &marker_name);
}

void s_action_respawn_zone_enable_parameters::execute(void) const
{
    long object_index = respawn_zone.get_object_index();
    s_multiplayer_object_properties * multiplayer_properties = object_try_and_get_multiplayer(object_index);

    if (multiplayer_properties)
    {
        bool enable = enabled.evaluate() != 0;

        multiplayer_properties->flags.set(_multiplayer_object_respawn_zone_disabled_bit, !enable);
        simulation_action_object_update_multiplayer_properties(object_index, false);
    }
}

void s_action_player_get_weapon_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long unit_index = player_index != NONE ? DATUM_GET(player_data, player_datum, player_index)->unit_index : NONE;
    long weapon_index = NONE;

    if (unit_index != NONE)
    {
        if (primary)
        {
            weapon_index = unit_inventory_get_weapon(unit_index, static_cast<object_datum const *>(object_get_and_verify_type_const(unit_index, _object_type_mask_unit))->unit.current_weapon_index);
        }
        else
        {
            weapon_index = unit_get_current_backpack_weapon(unit_index);
        }
    }
    result.set_value(weapon_index);
}

void s_action_player_get_equipment_parameters::execute(void) const
{
    long player_index = player.get_player_index();
    long unit_index = player_index != NONE ? DATUM_GET(player_data, player_datum, player_index)->unit_index : NONE;
    long equipment_index = NONE;

    if (unit_index != NONE)
    {
        equipment_index = unit_get_current_equipment(unit_index);
    }
    result.set_value(equipment_index);
}

void s_action_object_set_never_garbage_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    bool object_is_player = object.is_player_reference();
    bool is_never_garbage = never_garbage.evaluate() != 0;

    if (object_is_player)
    {
        generate_event(_event_error, "megalo: tried to call object_set_never_garbage(%s) on a player.  This seems wrong, so doing nothing.", is_never_garbage ? "true" : "false");
    }
    else if (object_index != NONE)
    {
        object_set_invalid_for_recycling(object_index, is_never_garbage);
    }
}

void s_action_player_get_target_object_parameters::execute(void) const
{
    long unit_index = unit_index_from_player_index(player.get_player_index());
    long target_object_index = NONE;

    if (unit_index != NONE)
    {
        object_datum const * unit = static_cast<object_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));
        s_aim_assist_targeting_result const * targeting_result = unit->unit.aim_assist_targeting_result.get_const();

        if (targeting_result->target.is_valid() && targeting_result->target.is_object() && targeting_result->flags.test(_aim_assist_targeting_result_bit_2))
        {
            long object_index = targeting_result->target.get_object_index();

            if (object_try_and_get_and_verify_type(object_index, NONE))
            {
                target_object_index = object_index;
            }
        }
    }
    result.set_value(target_object_index);
}

void s_action_create_tunnel_parameters::execute(void) const
{
    long beginning_object_index = start_object.get_object_index();
    long end_object_index = end_object.get_object_index();
    long object_definition_index = object_type.get_object_definition_index();

    if (beginning_object_index != NONE && end_object_index != NONE && object_definition_index != NONE)
    {
        s_object_placement_data placement_data;
        real_point3d start_position;
        real_point3d end_position;
        float distance;

        object_placement_data_new(&placement_data, object_definition_index, NONE, NULL);
        object_get_origin(beginning_object_index, &start_position);
        object_get_origin(end_object_index, &end_position);
        vector_from_points3d(&start_position, &end_position, &placement_data.up);
        point_from_line3d(&start_position, &placement_data.up, 0.5f, &placement_data.position);

        distance = normalize3d_with_default(&placement_data.up, global_forward3d);

        generate_up_vector3d(&placement_data.up, &placement_data.forward);

        s_multiplayer_object_boundary * boundary = &placement_data.multiplayer_properties.get()->boundary;

        boundary->shape = _multiplayer_object_boundary_shape_cylinder;
        boundary->width_or_radius = static_cast<float>(radius.evaluate()) / 10.0f;
        boundary->positive_height = distance * 0.5f;
        boundary->negative_height = distance * 0.5f;
        placement_data.multiplayer_properties.get()->team_designator = _multiplayer_team_designator_none;
        placement_data.flags.set(_object_placement_flag_unknown11_bit, true);

        long object_index = object_new(&placement_data);

        if (object_index != NONE)
        {
            postprocess_megalo_object_creation(object_index);
            simulation_action_object_recapture_creation_data(object_index);
        }

        if (result.is_writeable())
        {
            result.set_value(object_index);
        }
    }
}

void s_action_debug_force_player_view_count_parameters::execute(void) const
{
    long player_view_count = view_count.evaluate();

    if (player_view_count >= 0 && player_view_count <= k_number_of_output_users)
    {
        debug_force_player_view_count = player_view_count;
    }
}

void s_action_player_pick_up_weapon_parameters::execute(void) const
{
    long unit_index = unit_index_from_player_index(player.get_player_index());

    if (unit_index != NONE)
    {
        long weapon_index = weapon.get_object_index();

        if (weapon_index != NONE && object_get_type(weapon_index) == _object_type_weapon)
        {
            unit_add_weapon_to_inventory(unit_index, weapon_index, _unit_add_weapon_silently);
        }
    }
}

void s_action_player_set_coop_spawning_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        get_custom_game_engine_globals()->get_player_data(player_index)->m_respawn.m_coop_spawning_enabled = enabled;
        simulation_action_game_engine_player_update(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_megalo_misc_bit));
    }
}

void s_action_object_set_orientation_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    long source_object_index = source_object.get_object_index();

    if (object_index != NONE && source_object_index != NONE && static_cast<object_datum const *>(object_get(object_index))->object.parent_object_index == NONE)
    {
        vector3d forward;
        vector3d up;

        object_get_orientation(source_object_index, &forward, &up);
        if (absolute_orientation)
        {
            object_set_position(object_index, NULL, &forward, &up, NULL);
        }
        else
        {
            vector3d object_forward;
            vector3d object_up;

            object_get_orientation(object_index, &object_forward, &object_up);
            if (!(realcmp(forward.i, object_up.i) && realcmp(forward.j, object_up.j) && realcmp(forward.k, object_up.k)))
            {
                vector3d object_left;
                vector3d forward_projection;
                vector3d left_projection;

                cross_product3d(&object_up, &object_forward, &object_left);

                float forward_dot = dot_product3d(&object_forward, &forward);
                float left_dot = dot_product3d(&object_left, &forward);

                scale_vector3d(&object_forward, forward_dot, &forward_projection);
                scale_vector3d(&object_left, left_dot, &left_projection);
                add_vectors3d(&forward_projection, &left_projection, &forward);
                if (normalize3d(&forward) != 0.0f)
                {
                    assert_tag_debug_untracked_jul_11_2011(2594, valid_real_vector3d_axes2(&forward, &object_up));
                    object_set_position(object_index, NULL, &forward, &object_up, NULL);
                }
            }
        }
    }
}

void s_action_object_face_object_parameters::execute(void) const
{
    long object_index = object.get_object_index();
    long target_index = target_object.get_object_index();

    if (object_index != NONE && target_index != NONE && static_cast<object_datum const *>(object_get(object_index))->object.parent_object_index == NONE)
    {
        vector3d object_forward;
        vector3d object_up;
        real_point3d object_position;
        real_point3d target_position;
        vector3d target_vector;
        vector3d target_forward;
        vector3d target_up;
        vector3d world_offset;

        object_get_orientation_interpolated(object_index, &object_forward, &object_up);
        object_get_origin_interpolated(object_index, &object_position);
        object_get_origin_interpolated(target_index, &target_position);
        vector_from_points3d(&object_position, &target_position, &target_vector);
        object_get_orientation_interpolated(target_index, &target_forward, &target_up);
        offset.get_offset_relative_to_forward_and_up(&target_forward, &target_up, &world_offset);
        add_vectors3d(&target_vector, &world_offset, &target_vector);
        if (normalize3d(&target_vector) != 0.0f)
        {
            if (!(realcmp(target_vector.i, object_up.i) && realcmp(target_vector.j, object_up.j) && realcmp(target_vector.k, object_up.k)))
            {
                vector3d left;

                cross_product3d(&object_up, &target_vector, &left);
                cross_product3d(&left, &object_up, &target_vector);
                normalize3d(&target_vector);
                object_set_position(object_index, NULL, &target_vector, &object_up, NULL);
            }
        }
    }
}

e_weapon_addition_method convert_weapon_addition_mode(e_biped_give_weapon_mode mode)
{
    e_weapon_addition_method method = _unit_add_weapon_normally;

    switch (mode)
    {
    case _biped_give_weapon_mode_primary:
        method = _unit_add_weapon_as_primary_weapon;
        break;
    case _biped_give_weapon_mode_secondary:
        method = _unit_add_weapon_normally;
        break;
    case _biped_give_weapon_mode_force:
        method = _unit_add_weapon_silently;
        break;
    }

    return method;
}

void s_action_biped_give_weapon_parameters::execute(void) const
{
    long unit_index = biped.get_object_index();
    long object_definition_index = weapon_type.get_object_definition_index();

    if (unit_index != NONE && object_definition_index != NONE && TEST_BIT(_object_type_mask_biped, object_get_type(unit_index)))
    {
        s_object_placement_data placement_data;
        long primary_weapon_index = unit_inventory_get_weapon(unit_index, static_cast<object_datum const *>(object_get_and_verify_type_const(unit_index, _object_type_mask_unit))->unit.current_weapon_index);
        long backpack_weapon_index = unit_get_current_backpack_weapon(unit_index);

        object_placement_data_new(&placement_data, object_definition_index, unit_index, NULL);
        placement_data.variant_name = _string_id_empty_string;
        if ((primary_weapon_index != NONE && static_cast<object_datum const *>(object_get_and_verify_type(primary_weapon_index, _object_type_mask_weapon))->object.definition_index == object_definition_index) ||
            (backpack_weapon_index != NONE && static_cast<object_datum const *>(object_get_and_verify_type(backpack_weapon_index, _object_type_mask_weapon))->object.definition_index == object_definition_index))
        {
            generate_event(_event_status, "megalo: biped_give_weapon: biped was already holding one of this weapon");
        }
        else
        {
            long weapon_index = object_new(&placement_data);

            if (weapon_index != NONE)
            {
                if (!unit_add_weapon_to_inventory(unit_index, weapon_index, convert_weapon_addition_mode(mode)))
                {
                    generate_event(_event_error, "megalo: biped_give_weapon: attempt to add weapon failed!");
                    object_delete(weapon_index);
                }
            }
        }
    }
}

void s_action_biped_drop_weapon_parameters::execute(void) const
{
    long unit_index = biped.get_object_index();

    if (unit_index != NONE && object_get_type(unit_index) == _object_type_biped)
    {
        long weapon_index = NONE;

        if (primary)
        {
            weapon_index = unit_inventory_get_weapon(unit_index, static_cast<object_datum const *>(object_get_and_verify_type_const(unit_index, _object_type_mask_unit))->unit.current_weapon_index);
        }
        else
        {
            weapon_index = unit_get_current_backpack_weapon(unit_index);
        }

        if (weapon_index != NONE)
        {
            e_unit_drop_type drop_type = _unit_drop_type_default;

            if (delete_on_drop)
            {
                drop_type = _unit_drop_type_delete;
            }
            unit_drop_weapon(unit_index, weapon_index, drop_type);
        }
    }
}

void s_action_set_scenario_interpolator_state_parameters::execute(void) const
{
    long index = interpolator_index.evaluate() - 1;
    long interpolator_name = NONE;

    if (!VALID_INDEX(index, k_maximum_scenario_interpolators))
    {
        generate_event(_event_error, "megalo: set_scenario_interpolator_state: attempted to set the state of interpolator %i, outside the valid range of 1-%i.", index + 1, k_maximum_scenario_interpolators);
    }
    else
    {
        interpolator_name = _string_id_scenario_interpolator1 + index;

        bool should_activate = active.evaluate() != 0;
        bool is_active = scenario_interpolator_is_active(interpolator_name);

        if (should_activate == is_active)
        {
            // already in the requested state
        }
        else if (should_activate)
        {
            hs_interpolator_start(interpolator_name);
        }
        else
        {
            hs_interpolator_stop(interpolator_name);
        }
    }
}

void s_action_get_random_object_parameters::execute(void) const
{
    long available_object_count = 0;
    long skip_object_index = excluded_object.get_object_index();
    long random_object_index = NONE;
    long object_index = get_custom_game_engine_globals()->get_first_filtered_object_index(filter_index);

    while (object_index != NONE)
    {
        object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
        s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));

        if (object_index != skip_object_index)
        {
            available_object_count++;
        }
        object_index = multiplayer_properties->next_filtered_object_indices[filter_index];
    }

    if (available_object_count > 0)
    {
        long remaining_count = _random_range(get_random_seed_address(), "megalo-random-object", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2799, 0, static_cast<short>(available_object_count)) + 1;

        object_index = get_custom_game_engine_globals()->get_first_filtered_object_index(filter_index);
        while (object_index != NONE)
        {
            object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
            s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));

            if (object_index != skip_object_index)
            {
                remaining_count--;
                if (remaining_count == 0)
                {
                    break;
                }
            }
            object_index = multiplayer_properties->next_filtered_object_indices[filter_index];
        }
        random_object_index = object_index;
    }
    result.set_value(random_object_index);
}

void s_action_game_grief_record_custom_penalty_parameters::execute(void) const
{
    long player_index = player.get_player_index();

    if (player_index != NONE)
    {
        game_grief_record_custom_penalty(player_index, static_cast<float>(penalty.evaluate()) / 100.0f);
    }
}

void s_action_boundary_set_player_color_parameters::execute(void) const
{
    s_megalo_object_boundary_state * boundary_state = get_boundary_state_from_object_reference(&object);

    if (boundary_state)
    {
        boundary_state->m_color_player_variable_index = player_index;
        simulation_update_boundary_state_on_object_reference(&object);
    }
}

/* ---------- private code */
