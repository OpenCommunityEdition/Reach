#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\game_interface\\simulation_game_statborg.cpp"

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_statborg.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_simulation.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\priority\simulation_priority.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_entity_encoding.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_simulation_game_statborg_entity_definition g_simulation_game_statborg_entity_definition;

/* ---------- public code */

t_simulation_entity_update_mask c_simulation_game_statborg_entity_definition::initial_update_mask(void)
{
    t_simulation_entity_update_mask result;
    result.set_range(0, 2, true);
    return result;
}

bool c_simulation_game_statborg_entity_definition::entity_replication_required_for_view_activation(
    s_simulation_entity const * entity)
{
    return true;
}

bool c_simulation_game_statborg_entity_definition::promote_game_entity_to_authority(
    long simulation_object_glue_index)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(90, simulation_object_glue_index != NONE);

    long statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(simulation_object_glue_index);
    if (statborg_index != NONE)
    {
        if (!gameworld_attachment_valid(simulation_object_glue_index))
        {
            generate_event(_event_warning, "networking:simulation:statborg: cannot promote statborg due to attachment problems object_glue 0x%8X", simulation_object_glue_index);
        }
        else
        {
            result = true;
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:game_statborg: failed to promote statborg with bad statborg index object_glue 0x%08X", simulation_object_glue_index);
    }

    return result;
}

bool c_simulation_game_statborg_entity_definition::entity_type_is_gameworld_object(void)
{
    return false;
}

bool c_simulation_game_statborg_entity_definition::gameworld_attachment_valid(
    long simulation_object_glue_index)
{
    bool attachment_valid = false;
    long current_simulation_object_glue_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(129, simulation_object_glue_index != NONE);

    long statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(simulation_object_glue_index);
    current_simulation_object_glue_index = game_engine_globals_get_statborg_simulation_object_glue_index(statborg_index);
    if (current_simulation_object_glue_index != NONE)
    {
        if (current_simulation_object_glue_index != simulation_object_glue_index)
        {
            generate_event(_event_warning, "networking:simulation:statborg: cannot promote statborg due to attachment problems object_glue 0x%08X 0x%08X", simulation_object_glue_index, current_simulation_object_glue_index);
        }
        else
        {
            attachment_valid = true;
        }
    }

    return attachment_valid;
}

bool c_simulation_game_statborg_entity_definition::entity_can_be_created(
    s_simulation_entity const * entity,
    s_simulation_view_telemetry_data const * telemetry_data)
{
    return true;
}

void c_simulation_game_statborg_entity_definition::write_creation_description_to_string(
    s_simulation_entity const * entity,
    s_simulation_view_telemetry_data const * telemetry_data,
    long buffer_length,
    char * buffer)
{
    float relevance = 0.0f;
    assert_tag_debug_untracked_jul_11_2011(166, buffer);
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, static_cast<size_t>(buffer_length), "statborg creation: relevance=%5.3f", relevance);
}

void c_simulation_game_statborg_entity_definition::write_update_description_to_string(
    s_simulation_entity const * entity,
    s_entity_evaluate_update_inputs const * inputs,
    long buffer_length,
    char * buffer)
{
    float relevance = 0.0f;
    long update_period = 0;
    assert_tag_debug_untracked_jul_11_2011(185, buffer);
    simulation_calculate_entity_update_priority(entity, inputs, &relevance, &update_period);
    csnzprintf(buffer, static_cast<size_t>(buffer_length), "statborg update: relevance=%5.3f:period=%d", relevance, update_period);
}

void c_simulation_game_statborg_entity_definition::build_creation_data(
    long simulation_object_glue_index,
    long creation_data_size,
    void * creation_data)
{
    assert_tag_debug_untracked_jul_11_2011(199, creation_data_size==sizeof(s_simulation_game_statborg_creation_data));
    s_simulation_game_statborg_creation_data * statborg_creation_data = static_cast<s_simulation_game_statborg_creation_data *>(creation_data);

    assert_tag_debug_untracked_jul_11_2011(202, simulation_object_glue_index != NONE);
    statborg_creation_data->statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(simulation_object_glue_index);
    if (statborg_creation_data->statborg_index == NONE)
    {
        generate_event(_event_warning, "networking:simulation:entities:game_statborg: failed to get statborg index for object_glue 0x%08X", simulation_object_glue_index);
    }
}

void c_simulation_game_statborg_entity_definition::entity_creation_encode(
    long creation_data_size,
    void const * creation_data,
    s_simulation_view_telemetry_data const * telemetry_data,
    c_bitstream * packet,
    bool encode_for_network)
{
    s_simulation_game_statborg_creation_data const * statborg_creation_data = static_cast<s_simulation_game_statborg_creation_data const *>(creation_data);
    assert_tag_debug_untracked_jul_11_2011(223, creation_data_size==sizeof(s_simulation_game_statborg_creation_data));
    assert_tag_debug_untracked_jul_11_2011(224, creation_data);
    assert_tag_debug_untracked_jul_11_2011(225, packet);

    packet->push_structure("statborg-create", NONE, 0);
    packet->write_integer("statborg-index", statborg_creation_data->statborg_index, k_statborg_index_bits);
    packet->pop_structure("statborg-create", NONE);
}

bool c_simulation_game_statborg_entity_definition::entity_creation_decode(
    long creation_data_size,
    void * creation_data,
    c_bitstream * packet,
    bool decode_for_network)
{
    s_simulation_game_statborg_creation_data * statborg_creation_data = static_cast<s_simulation_game_statborg_creation_data *>(creation_data);
    assert_tag_debug_untracked_jul_11_2011(245, creation_data_size==sizeof(s_simulation_game_statborg_creation_data));
    assert_tag_debug_untracked_jul_11_2011(246, creation_data);
    assert_tag_debug_untracked_jul_11_2011(247, packet);

    packet->push_structure("statborg-create", NONE, 0);
    statborg_creation_data->statborg_index = packet->read_integer("statborg-index", k_statborg_index_bits);
    packet->pop_structure("statborg-create", NONE);

    bool valid = (statborg_creation_data->statborg_index >= 0 && statborg_creation_data->statborg_index < k_statborg_indices_count);
    return valid;
}

void c_simulation_game_statborg_entity_definition::prepare_creation_data_for_gameworld(
    long creation_data_size,
    void * creation_data)
{
}

void c_simulation_game_statborg_entity_definition::prepare_state_data_for_gameworld(
    t_simulation_entity_update_mask update_mask,
    long state_data_size,
    void * state_data)
{
}

bool c_simulation_game_statborg_entity_definition::create_game_entity(
    long simulation_object_glue_index,
    long creation_data_size,
    void const * creation_data,
    t_simulation_entity_update_mask initial_update_mask,
    long initial_state_data_size,
    void const * initial_state_data)
{
    s_simulation_game_statborg_creation_data const * statborg_creation_data = static_cast<s_simulation_game_statborg_creation_data const *>(creation_data);
    long statborg_index = statborg_creation_data->statborg_index;

    assert_tag_debug_untracked_jul_11_2011(289, simulation_object_glue_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(290, simulation_object_glue_get_object_index(simulation_object_glue_index) == NONE);

    game_engine_globals_set_statborg_simulation_object_glue_index(statborg_index, simulation_object_glue_index);

    if (!initial_update_mask.is_clear())
    {
        update_game_entity(simulation_object_glue_index, initial_update_mask, initial_state_data_size, initial_state_data);
    }

    return true;
}

bool c_simulation_game_statborg_entity_definition::delete_game_entity(
    long simulation_object_glue_index)
{
    bool deleted = false;

    assert_tag_debug_untracked_jul_11_2011(308, simulation_object_glue_index != NONE);

    long statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(simulation_object_glue_index);
    if (statborg_index != NONE)
    {
        if (!gameworld_attachment_valid(simulation_object_glue_index))
        {
            generate_event(_event_warning, "networking:simulation:statborg: deleting global statborg which is not attached to globals (object_glue 0x%08X)", simulation_object_glue_index);
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:statborg: detaching global statborg object_glue 0x%08X", simulation_object_glue_index);
            game_engine_globals_set_statborg_simulation_object_glue_index(statborg_index, NONE);
            deleted = true;
        }
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:game-engine: statborg object_glue 0x%08X tried to delete but wasn't found", simulation_object_glue_index);
    }

    return deleted;
}

void c_simulation_game_statborg_entity_definition::rotate_entity_indices(
    s_simulation_entity const * entity)
{
}

bool c_simulation_game_statborg_entity_definition::build_baseline_state_data(
    long creation_data_size,
    void const * creation_data,
    long baseline_state_data_size,
    void * baseline_state_data)
{
    s_simulation_game_statborg_creation_data const * statborg_creation_data = static_cast<s_simulation_game_statborg_creation_data const *>(creation_data);
    bool baseline_valid = true;

    assert_tag_debug_untracked_jul_11_2011(355, baseline_state_data_size==state_data_size());
    assert_tag_debug_untracked_jul_11_2011(356, baseline_state_data);
    assert_tag_debug_untracked_jul_11_2011(357, statborg_creation_data->statborg_index>=0 && statborg_creation_data->statborg_index<k_statborg_indices_count);

    game_engine_globals_build_statborg_baseline(statborg_creation_data->statborg_index, baseline_state_data_size, baseline_state_data);

    return baseline_valid;
}

bool c_simulation_game_statborg_entity_definition::build_updated_state_data(
    s_simulation_entity const * entity,
    t_simulation_entity_update_mask * update_mask,
    long update_state_data_size,
    void * update_state_data)
{
    bool updated_state_data = false;

    assert_tag_debug_untracked_jul_11_2011(373, update_state_data_size==state_data_size());
    assert_tag_debug_untracked_jul_11_2011(374, update_state_data);
    assert_tag_debug_untracked_jul_11_2011(375, entity);
    assert_tag_debug_untracked_jul_11_2011(376, entity->entity_type==entity_type());

    long statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(entity->simulation_object_glue_index);
    if (statborg_index != NONE)
    {
        game_engine_globals_build_statborg_update(statborg_index, update_mask, update_state_data_size, update_state_data);
        updated_state_data = true;
    }
    else
    {
        generate_event(_event_error, "networking:simulation:game-engine: statborg not found for entity index [%d]", entity->entity_index);
    }

    return updated_state_data;
}

bool c_simulation_game_statborg_entity_definition::update_game_entity(
    long simulation_object_glue_index,
    t_simulation_entity_update_mask update_mask,
    long update_state_data_size,
    void const * update_state_data)
{
    bool updated = false;

    assert_tag_debug_untracked_jul_11_2011(404, !update_mask.is_clear());
    assert_tag_debug_untracked_jul_11_2011(405, update_state_data_size==state_data_size());
    assert_tag_debug_untracked_jul_11_2011(406, update_state_data);
    assert_tag_debug_untracked_jul_11_2011(407, simulation_object_glue_index != NONE);

    long statborg_index = game_engine_get_statborg_index_by_simulation_object_glue_index(simulation_object_glue_index);
    if (statborg_index != NONE)
    {
        if (!gameworld_attachment_valid(simulation_object_glue_index))
        {
            generate_event(_event_warning, "networking:simulation:statborg: not updating statborg due to attachment problems object_glue 0x%8X", simulation_object_glue_index);
        }
        else if (game_engine_globals_apply_statborg_update(statborg_index, update_mask, update_state_data_size, update_state_data))
        {
            updated = true;
        }
        else
        {
            generate_event(_event_error, "networking:simulation:statborg: unable to apply statborg state update");
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:game-engine: statborg not found for entity index [%d]", simulation_object_glue_index);
    }

    return updated;
}

bool c_simulation_game_statborg_entity_definition::entity_update_encode(
    s_entity_update_encode_data * encode_data)
{
    s_simulation_game_statborg_state_data const * statborg_state_data = static_cast<s_simulation_game_statborg_state_data const *>(encode_data->state_data);
    c_entity_update_encode_helper update;
    bool has_update = false;
    c_bitstream * packet = encode_data->bitstream;
    long const k_short_bits = 16;

    assert_tag_debug_untracked_jul_11_2011(450, encode_data->state_data);
    assert_tag_debug_untracked_jul_11_2011(451, packet);

    packet->push_structure("game-engine-statborg-state", NONE, 0);
    if (update.start_encoding_update_simplest(packet, encode_data->m_unknown_28, 0, 0, k_simulation_game_statborg_update_flag_count, encode_data->update_mask))
    {
        for (long flag_index = 0; flag_index < k_simulation_game_statborg_update_flag_count; flag_index++)
        {
            if (update.start_component(flag_index, "flag-update-exists"))
            {
                if (flag_index < k_simulation_game_statborg_stat_count)
                {
                    packet->write_signed_integer("stat", statborg_state_data->stats[flag_index], k_short_bits);
                }
                else if (flag_index == k_simulation_game_statborg_update_final_flag)
                {
                    packet->write_bool("final", statborg_state_data->final);
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(472, "unreachable");
                }
            }
            update.finish_component();
        }
        update.finish_encoding_update(encode_data->update_mask_written);
        has_update = true;
    }
    packet->pop_structure("game-engine-statborg-state", NONE);

    return has_update;
}

bool c_simulation_game_statborg_entity_definition::entity_update_decode(
    s_entity_update_decode_data * decode_data)
{
    s_simulation_game_statborg_state_data * statborg_state_data = static_cast<s_simulation_game_statborg_state_data *>(decode_data->state_data);
    t_simulation_entity_update_mask update_mask_read;
    c_bitstream * packet = decode_data->bitstream;
    bool success = true;
    long const k_short_bits = 16;

    assert_tag_debug_untracked_jul_11_2011(496, decode_data->update_mask);
    assert_tag_debug_untracked_jul_11_2011(497, decode_data->state_data_size==sizeof(struct s_simulation_game_statborg_state_data));
    assert_tag_debug_untracked_jul_11_2011(498, decode_data->state_data);

    packet->push_structure("game-engine-statborg-state", NONE, 0);
    for (long flag_index = 0; flag_index < k_simulation_game_statborg_update_flag_count; flag_index++)
    {
        if (packet->read_bool("flag-update-exists"))
        {
            update_mask_read.set(flag_index, true);
            if (flag_index < k_simulation_game_statborg_stat_count)
            {
                statborg_state_data->stats[flag_index] = static_cast<short>(packet->read_signed_integer("stat", k_short_bits));
            }
            else if (flag_index == k_simulation_game_statborg_update_final_flag)
            {
                statborg_state_data->final = packet->read_bool("final");
            }
            else
            {
                halt_tag_debug_untracked_jul_11_2011(518, "unreachable");
            }
        }
    }
    packet->pop_structure("game-engine-statborg-state", NONE);

    success = success && !update_mask_read.is_clear();
    *decode_data->update_mask = update_mask_read;

    return success;
}

bool c_simulation_game_statborg_entity_definition::entity_state_lossy_compare(
    void * state_data_a,
    void * state_data_b,
    long state_data_size)
{
    return true;
}

bool c_simulation_game_statborg_entity_definition::entity_creation_lossy_compare(
    void * creation_data_a,
    void * creation_data_b,
    long creation_data_size)
{
    assert_tag_debug_untracked_jul_11_2011(548, creation_data_size==0);
    return true;
}

/* ---------- private code */

long c_simulation_game_statborg_entity_definition::game_engine_get_statborg_index_by_simulation_object_glue_index(
    long simulation_object_glue_index)
{
    long result = NONE;

    assert_tag_debug_untracked_jul_11_2011(557, simulation_object_glue_index != NONE);

    for (long statborg_index = 0; statborg_index < k_statborg_indices_count; statborg_index++)
    {
        if (game_engine_globals_get_statborg_simulation_object_glue_index(statborg_index) == simulation_object_glue_index)
        {
            result = statborg_index;
            break;
        }
    }

    return result;
}
