#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_engine_sandbox.cpp"

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_engine_sandbox.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_entity_encoding.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_sandbox_engine_reserved_bits = 4,
    k_sandbox_engine_spent_budget_bits = 16,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_simulation_entity_type c_simulation_sandbox_engine_globals_definition::entity_type(void)
{
    return _simulation_entity_type_sandbox_engine;
}

char const * c_simulation_sandbox_engine_globals_definition::entity_type_name(void)
{
    return "sandbox-engine-globals";
}

long c_simulation_sandbox_engine_globals_definition::state_data_size(void)
{
    return sizeof(s_sandbox_engine_state_data);
}

long c_simulation_sandbox_engine_globals_definition::update_flag_count(void)
{
    return k_simulation_sandbox_engine_update_flag_count;
}

t_simulation_entity_update_mask c_simulation_sandbox_engine_globals_definition::initial_update_mask(void)
{
    t_simulation_entity_update_mask update_mask;
    update_mask.set_range(0, k_simulation_sandbox_engine_update_flag_count - 1, true);
    return update_mask;
}

void c_simulation_sandbox_engine_globals_definition::write_update_description_to_string(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, long buffer_size, char * buffer)
{
    char global_description[1024];
    float relevance = 0.0f;
    long update_period = 0;

    assert_tag_debug_untracked_jul_11_2011(80, buffer);
    global_update_write_description_to_string(inputs, sizeof(global_description), global_description);
    simulation_calculate_entity_update_priority(entity, inputs, &relevance, &update_period);
    csnzprintf(buffer, buffer_size, "sandbox update: %s relevance=%5.3f: period=%d", global_description, relevance, update_period);
}

void c_simulation_sandbox_engine_globals_definition::rotate_entity_indices(s_simulation_entity const * entity)
{
    c_simulation_custom_engine_globals_definition::rotate_entity_indices(entity);
    s_sandbox_engine_state_data * state_data = static_cast<s_sandbox_engine_state_data *>(entity->state_data);
    for (long player_index = 0; player_index < 16; player_index++)
    {
        state_data->edited_object_ids[player_index].rotate_entity_index();
    }
}

void c_simulation_sandbox_engine_globals_definition::prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data)
{
    c_simulation_custom_engine_globals_definition::prepare_state_data_for_gameworld(update_mask, state_data_size, state_data);
    s_sandbox_engine_state_data * sandbox_state_data = static_cast<s_sandbox_engine_state_data *>(state_data);
    for (long player_index = 0; player_index < 16; player_index++)
    {
        sandbox_state_data->edited_object_ids[player_index].prepare_state_data_for_gameworld();
    }
}

bool c_simulation_sandbox_engine_globals_definition::entity_update_encode(s_entity_update_encode_data * encode_data)
{
    s_sandbox_engine_state_data const * sandbox_state_data = static_cast<s_sandbox_engine_state_data const *>(encode_data->state_data);
    bool success = false;
    c_bitstream * packet = encode_data->bitstream;
    s_entity_update_encode_data custom_data = *encode_data;
    custom_data.state_data = &sandbox_state_data->custom_state;
    custom_data.state_data_size = sizeof(s_custom_engine_state_data);
    custom_data.update_mask = encode_data->update_mask.get_flagged_inside_range(0, k_simulation_custom_engine_update_flag_count - 1);
    custom_data.m_unknown_28 = encode_data->m_unknown_28 + k_sandbox_engine_reserved_bits;

    assert_tag_debug_untracked_jul_11_2011(137, encode_data->state_data_size==sizeof(struct s_sandbox_engine_state_data));
    assert_tag_debug_untracked_jul_11_2011(138, encode_data->state_data);

    packet->push_structure("sandbox-game-state", NONE, 0);
    if (c_simulation_custom_engine_globals_definition::entity_update_encode(&custom_data))
    {
        c_entity_update_encode_helper encode_helper;
        long first_component_index = k_simulation_custom_engine_update_flag_count;
        long component_count = k_simulation_sandbox_engine_update_flag_count - first_component_index;
        t_simulation_entity_update_mask remaining_update_mask(encode_data->update_mask.get_flagged_inside_range(first_component_index, first_component_index + component_count - 1));
        if (encode_helper.start_encoding_update_simplest(packet, encode_data->m_unknown_28, 0, first_component_index, component_count, remaining_update_mask))
        {
            if (encode_helper.start_component(_simulation_sandbox_update_player_roles_bit, "player-roles-exist"))
            {
                packet->write_flags("player-roles", sandbox_state_data->player_roles);
            }
            encode_helper.finish_component();

            if (encode_helper.start_component(_simulation_sandbox_update_edited_object_ids_bit, "edited-object-ids-exist"))
            {
                for (long player_index = 0; player_index < 16; player_index++)
                {
                    if (sandbox_state_data->edited_object_ids[player_index].update_possible(static_cast<s_simulation_view_telemetry_data const *>(encode_data->m_unknown_1C), encode_data->m_unknown_2C))
                    {
                        sandbox_state_data->edited_object_ids[player_index].encode(packet, _replication_entity_encoding_type_object, encode_data->m_unknown_2C);
                    }
                    else
                    {
                        encode_helper.cancel_component();
                        break;
                    }
                }
            }
            encode_helper.finish_component();

            if (encode_helper.start_component(_simulation_sandbox_update_budget_bit, "total-budget-exists"))
            {
                packet->write_integer("spent-budget", sandbox_state_data->spent_budget, k_sandbox_engine_spent_budget_bits);
            }
            encode_helper.finish_component();

            if (encode_helper.start_component(_simulation_sandbox_update_megalo_running_bit, "megalo-running-exists"))
            {
                packet->write_bool("megalo-running", sandbox_state_data->megalo_running);
            }
            encode_helper.finish_component();
            encode_helper.finish_encoding_update(encode_data->update_mask_written);
            success = true;
        }
    }
    packet->pop_structure("sandbox-game-state", NONE);
    return success;
}

bool c_simulation_sandbox_engine_globals_definition::entity_update_decode(s_entity_update_decode_data * decode_data)
{
    s_sandbox_engine_state_data * sandbox_state_data = static_cast<s_sandbox_engine_state_data *>(decode_data->state_data);
    t_simulation_entity_update_mask update_mask_read;
    c_bitstream * packet = decode_data->bitstream;
    bool success = true;
    s_entity_update_decode_data custom_data = *decode_data;
    custom_data.state_data = &sandbox_state_data->custom_state;
    custom_data.state_data_size = sizeof(s_custom_engine_state_data);

    assert_tag_debug_untracked_jul_11_2011(214, decode_data->update_mask);
    assert_tag_debug_untracked_jul_11_2011(215, decode_data->state_data_size==sizeof(struct s_sandbox_engine_state_data));
    assert_tag_debug_untracked_jul_11_2011(216, decode_data->state_data);

    packet->push_structure("sandbox-game-state", NONE, 0);
    bool custom_decoded = c_simulation_custom_engine_globals_definition::entity_update_decode(&custom_data);
    update_mask_read |= *custom_data.update_mask;
    if (success)
    {
        if (packet->read_bool("player-roles-exist"))
        {
            packet->read_flags("player-roles", &sandbox_state_data->player_roles);
            update_mask_read.set(_simulation_sandbox_update_player_roles_bit, true);
        }
        if (packet->read_bool("edited-object-ids-exist"))
        {
            for (long player_index = 0; player_index < 16; player_index++)
            {
                sandbox_state_data->edited_object_ids[player_index].decode(packet, _replication_entity_encoding_type_object, decode_data->m_unknown_14);
            }
            update_mask_read.set(_simulation_sandbox_update_edited_object_ids_bit, true);
        }
        if (packet->read_bool("total-budget-exists"))
        {
            sandbox_state_data->spent_budget = packet->read_integer("spent-budget", k_sandbox_engine_spent_budget_bits);
            update_mask_read.set(_simulation_sandbox_update_budget_bit, true);
        }
        if (packet->read_bool("megalo-running-exists"))
        {
            sandbox_state_data->megalo_running = packet->read_bool("megalo-running");
            update_mask_read.set(_simulation_sandbox_update_megalo_running_bit, true);
        }
    }
    packet->pop_structure("sandbox-game-state", NONE);
    success = success && !update_mask_read.is_clear();
    *decode_data->update_mask |= update_mask_read;
    return success;
}

bool c_simulation_sandbox_engine_globals_definition::entity_state_lossy_compare(void * state_a, void * state_b, long size)
{
    s_sandbox_engine_state_data * sandbox_state_data_a = static_cast<s_sandbox_engine_state_data *>(state_a);
    s_sandbox_engine_state_data * sandbox_state_data_b = static_cast<s_sandbox_engine_state_data *>(state_b);
    bool equal = c_simulation_custom_engine_globals_definition::entity_state_lossy_compare(&sandbox_state_data_a, &sandbox_state_data_b, sizeof(s_custom_engine_state_data));
    return equal;
}

/* ---------- private code */

long c_simulation_sandbox_engine_globals_definition::next_available_update_bit = 0;
