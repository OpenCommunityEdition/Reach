/* ---------- headers */

#include "omaha\networking\messages\network_messages_simulation_distributed.h"

#include "omaha\game\game_results.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_message_distributed_game_results::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
    s_network_message_distributed_game_results const * message = static_cast<s_network_message_distributed_game_results const *>(message_storage);

    assert_decomp(message_storage_size==sizeof(struct s_network_message_distributed_game_results), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation_distributed.cpp", 30);

    packet->write_raw_data("establishment-identifier", &message->m_unknown_00, sizeof(message->m_unknown_00) * 8);
    packet->write_raw_data("update-number", &message->m_unknown_04, sizeof(message->m_unknown_04) * 8);
    game_results_incremental_update_encode(packet, reinterpret_cast<s_game_results_incremental_update const *>(message->m_data_08));
}

bool c_network_message_distributed_game_results::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    s_network_message_distributed_game_results * message = static_cast<s_network_message_distributed_game_results *>(message_storage);
    bool message_success = true;

    assert_decomp(message_storage_size==sizeof(s_network_message_distributed_game_results), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation_distributed.cpp", 48);

    packet->read_raw_data("establishment-identifier", &message->m_unknown_00, sizeof(message->m_unknown_00) * 8);
    packet->read_raw_data("update-number", &message->m_unknown_04, sizeof(message->m_unknown_04) * 8);
    message_success = message_success && game_results_incremental_update_decode(packet, reinterpret_cast<s_game_results_incremental_update *>(message->m_data_08));

    return message_success;
}

bool c_network_message_distributed_game_results::compare(long message_storage_size, void * message_storage_a, void * message_storage_b)
{
    bool match = true;
    s_network_message_distributed_game_results * message_a = static_cast<s_network_message_distributed_game_results *>(message_storage_a);
    s_network_message_distributed_game_results * message_b = static_cast<s_network_message_distributed_game_results *>(message_storage_b);

    assert_decomp(message_storage_size==sizeof(s_network_message_distributed_game_results), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation_distributed.cpp", 66);

    match = match && game_results_incremental_update_clear_for_comparison(reinterpret_cast<s_game_results_incremental_update *>(message_a->m_data_08), reinterpret_cast<s_game_results_incremental_update *>(message_b->m_data_08));

    return match;
}

void c_network_message_distributed_game_results::dispose(long message_storage_size, void * message_storage)
{
}

void c_network_message_client_wiped_game_engine_state::encode(c_bitstream * packet, long message_storage_size, void const * message_storage)
{
}

bool c_network_message_client_wiped_game_engine_state::decode(c_bitstream * packet, long message_storage_size, void * message_storage)
{
    bool message_success = true;
    return message_success;
}

void network_message_types_register_simulation_distributed(c_network_message_type_collection * message_collection)
{
    assert_decomp(message_collection, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\messages\\network_messages_simulation_distributed.cpp", 105);

    message_collection->register_message_type(
        _network_message_type_distributed_game_results,
        "game-results",
        0,
        sizeof(s_network_message_distributed_game_results),
        sizeof(s_network_message_distributed_game_results),
        c_network_message_distributed_game_results::encode,
        c_network_message_distributed_game_results::decode,
        c_network_message_distributed_game_results::compare,
        c_network_message_distributed_game_results::dispose);

    message_collection->register_message_type(
        _network_message_type_client_wiped_game_engine_state,
        "update-queue-element",
        2,
        0,
        0,
        c_network_message_client_wiped_game_engine_state::encode,
        c_network_message_client_wiped_game_engine_state::decode,
        NULL,
        NULL);
}

/* ---------- private code */
