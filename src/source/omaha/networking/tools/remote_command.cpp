#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\remote_command.cpp"

/* ---------- headers */

#include "omaha\networking\tools\remote_command.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "networkinglib\quick_preview.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\cheats.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\remote\hs_remote.h"
#include "omaha\input\controllers.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\data_packet_groups.h"
#include "omaha\memory\data_packets.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\transport\transport_endpoint_winsock.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\object_placement.h"
#include "omaha\objects\object_types.h"
#include "omaha\profiler\profiler.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\sound\sound_remote.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_camera_transmission_epsilon = 0.01f;
static float const k_target_point_transmission_epsilon = 0.0001f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * const REMOTE_COMMAND_HEADER_TAG = "RCN";

/* ---------- private variables */

static data_packet_field remote_command_packet_map_reset_fields[] =
{
    { __pack_end },
};

static data_packet_definition remote_command_packet_map_reset =
{
    "remote_command_packet_map_reset",
    0,
    0,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_map_reset_fields,
};

static data_packet_field remote_command_packet_map_synch_fields[] =
{
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_map_synch =
{
    "remote_command_packet_map_synch",
    0,
    4,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_map_synch_fields,
};

static data_packet_field remote_command_packet_camera_fields[] =
{
    { __pack_long, 3 },
    { __pack_char, 2 },
    { __pack_pad, 2 },
    { __pack_long, 3 },
    { __pack_long, 3 },
    { __pack_long, 3 },
    { __pack_long, 3 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 2 },
    { __pack_long, 1 },
    { __pack_char, 1 },
    { __pack_pad, 3 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_camera =
{
    "remote_command_packet_camera",
    0,
    116,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_camera_fields,
};

static data_packet_field remote_command_packet_add_object_fields[] =
{
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_add_object =
{
    "remote_command_packet_add_object",
    0,
    12,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_add_object_fields,
};

static data_packet_field remote_command_packet_modify_object_fields[] =
{
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_pad, 4 },
    { __pack_int64, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_modify_object =
{
    "remote_command_packet_modify_object",
    0,
    288,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_modify_object_fields,
};

static data_packet_field remote_command_packet_delete_object_fields[] =
{
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_delete_object =
{
    "remote_command_packet_delete_object",
    0,
    16,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_delete_object_fields,
};

static data_packet_field remote_command_packet_sound_command_fields[] =
{
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_sound_command =
{
    "remote_command_packet_sound_command",
    0,
    4,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_sound_command_fields,
};

static data_packet_field remote_command_packet_hs_expression_fields[] =
{
    { __pack_string, 1023 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_hs_expression =
{
    "remote_command_packet_hs_expression",
    0,
    1023,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_hs_expression_fields,
};

static data_packet_field remote_command_packet_hs_expression_result_fields[] =
{
    { __pack_long, 1 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_hs_expression_result =
{
    "remote_command_packet_hs_expression_result",
    0,
    8,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_hs_expression_result_fields,
};

static data_packet_field remote_command_packet_tag_placement_fields[] =
{
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_tag_placement =
{
    "remote_command_packet_tag_placement",
    0,
    260,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_tag_placement_fields,
};

static data_packet_field remote_command_packet_tag_quick_preview_fields[] =
{
    { __pack_char, 4 },
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_tag_quick_preview =
{
    "remote_command_packet_tag_quick_preview",
    0,
    264,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_tag_quick_preview_fields,
};

static data_packet_field remote_command_packet_tag_ifp_fields[] =
{
    { __pack_char, 4 },
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_tag_ifp =
{
    "remote_command_packet_tag_ifp",
    0,
    268,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_tag_ifp_fields,
};

static data_packet_field remote_command_packet_tag_quick_preview_results_fields[] =
{
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_tag_quick_preview_results =
{
    "remote_command_packet_tag_quick_preview_results",
    0,
    4,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_tag_quick_preview_results_fields,
};

static data_packet_field remote_command_packet_flag_placement_fields[] =
{
    { __pack_long, 3 },
    { __pack_string, 32 },
    { __pack_string, 256 },
    { __pack_end },
};

static data_packet_definition remote_command_packet_flag_placement =
{
    "remote_command_packet_flag_placement",
    0,
    300,
    REMOTE_COMMAND_PACKET_VERSION,
    remote_command_packet_flag_placement_fields,
};

static data_packet_group_packet remote_command_packets_group_packets[NUMBER_OF_REMOTE_COMMANDS] =
{
    { _packet_class_remote_command, &remote_command_packet_map_reset },
    { _packet_class_remote_command, &remote_command_packet_map_synch },
    { _packet_class_remote_command, &remote_command_packet_camera },
    { _packet_class_remote_command, &remote_command_packet_add_object },
    { _packet_class_remote_command, &remote_command_packet_modify_object },
    { _packet_class_remote_command, &remote_command_packet_delete_object },
    { _packet_class_remote_command, &remote_command_packet_sound_command },
    { _packet_class_remote_command, &remote_command_packet_hs_expression },
    { _packet_class_remote_command, &remote_command_packet_hs_expression_result },
    { _packet_class_remote_command, &remote_command_packet_tag_placement },
    { _packet_class_remote_command, &remote_command_packet_tag_quick_preview },
    { _packet_class_remote_command, &remote_command_packet_tag_quick_preview },
    { _packet_class_remote_command, &remote_command_packet_tag_ifp },
    { _packet_class_remote_command, &remote_command_packet_tag_quick_preview_results },
    { _packet_class_remote_command, &remote_command_packet_flag_placement },
};

static data_packet_group_definition remote_command_packets_group =
{
    "remote_command_packets_group",
    NUMBER_OF_REMOTE_COMMANDS,
    NUMBER_OF_REMOTE_COMMAND_PACKET_CLASSES,
    MAXIMUM_DECODED_REMOTE_COMMAND_PACKET_SIZE,
    MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE,
    remote_command_packets_group_packets,
};

static s_remote_command_globals remote_command_globals;

static s_remote_command_placement_handler const remote_command_placement_handlers[k_remote_command_placement_type_count] =
{
    {
        _remote_command_placement_type_light,
        "light",
        find_light_block,
        apply_light_addition,
        apply_light_modification,
        apply_light_update,
        apply_light_deletion,
    },
    {
        _remote_command_placement_type_object,
        "object",
        find_scenario_datum_block,
        apply_object_addition,
        apply_object_modification,
        apply_object_update,
        apply_object_deletion,
    },
};

/* ---------- public code */

void remote_command_initialize(void)
{
    remote_command_globals.last_light_modify_index = NONE;
    data_packet_group_initialize(&remote_command_packets_group);
    reset_data_packet_globals();
    remote_command_globals.map_resync_count = 0;
    remote_command_globals.last_map_sync_time = 0;
    c_quick_preview::initialize();
    remote_command_globals.quick_preview_results_pending = false;
    remote_command_globals.waiting_for_quick_preview_results = false;

    if (remote_command_globals.listen_endpoint == NULL)
    {
        remote_command_globals.listen_endpoint = transport_endpoint_create(_transport_type_tcp, "remote_command_listen");
        if (remote_command_globals.listen_endpoint != NULL)
        {
            transport_address server_address = { 0 };

            transport_register_transition_functions(NULL, remote_command_transport_shutdown, NULL, NULL);
            transport_get_listen_address(&server_address, REMOTE_COMMAND_PORT);
            if (transport_endpoint_bind(remote_command_globals.listen_endpoint, &server_address) &&
                transport_endpoint_listen(remote_command_globals.listen_endpoint))
            {
                // ready to accept connections
            }
            else
            {
                generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't listen for incoming commands");
                transport_endpoint_delete(remote_command_globals.listen_endpoint);
                remote_command_globals.listen_endpoint = NULL;
            }
        }
        else
        {
            generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't create_transport_endpoint() for incoming commands");
        }
    }
}

void reset_data_packet_globals(void)
{
    memset(remote_command_globals.reception_buffer, 0, sizeof(remote_command_globals.reception_buffer));
    remote_command_globals.reception_buffer_size = 0;
    remote_command_globals.reception_packet_total_size = 0;
    remote_command_globals.reception_packet_payload_size = 0;
    remote_command_globals.reception_packet_type = 0;
    remote_command_globals.reception_state = _remote_command_reception_state_searching_for_header;
}

void remote_command_transport_shutdown(void * context)
{
    remote_command_dispose();
}

void remote_command_dispose(void)
{
    remote_command_disconnect();
    if (remote_command_globals.listen_endpoint != NULL)
    {
        transport_endpoint_delete(remote_command_globals.listen_endpoint);
        remote_command_globals.listen_endpoint = NULL;
    }
}

void remote_command_disconnect(void)
{
    if (remote_command_globals.receive_endpoint != NULL)
    {
        if (remote_command_globals.send_endpoint == remote_command_globals.receive_endpoint)
        {
            remote_command_globals.send_endpoint = NULL;
        }
        transport_endpoint_delete(remote_command_globals.receive_endpoint);
        remote_command_globals.receive_endpoint = NULL;
    }
    if (remote_command_globals.send_endpoint != NULL)
    {
        transport_endpoint_delete(remote_command_globals.send_endpoint);
        remote_command_globals.send_endpoint = NULL;
    }
}

bool remote_command_connect(char const * client_name)
{
    bool success = false;
    return success;
}

bool remote_command_connected(void)
{
    bool connected = false;
    if (remote_command_globals.send_endpoint != NULL)
    {
        connected = transport_endpoint_connected(remote_command_globals.send_endpoint);
    }
    return connected;
}

bool remote_command_send(e_remote_command command_type, void const * command_structure, long payload_size, void const * payload)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(890, VALID_INDEX(command_type, NUMBER_OF_REMOTE_COMMANDS));

    if (remote_command_connected())
    {
        char encoded_packet[MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE];
        short encoded_packet_size = MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE;
        if (data_packet_group_encode_packet(&remote_command_packets_group, const_cast<void *>(command_structure), encoded_packet, &encoded_packet_size, static_cast<short>(command_type), REMOTE_COMMAND_PACKET_VERSION))
        {
            bool connection_lost = false;
            success = remote_command_send_encoded(encoded_packet_size, encoded_packet, payload_size, payload, &connection_lost);
            if (connection_lost)
            {
                generate_event(_event_warning, "networking:tools:remote_command: disconnected sending %d", command_type);
            }
        }
        else
        {
            generate_event(_event_error, "networking:tools:remote_command: remote command couldn't encode packet type %d (%s)", command_type, data_packet_groups_get_error());
        }
    }
    return success;
}

bool remote_command_send_encoded(long encoded_command_size, void const * encoded_command_buffer, long payload_size, void const * payload, bool * out_connection_lost)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(948, (encoded_command_size > 0) && (encoded_command_size <= MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE));
    assert_tag_debug_untracked_jul_11_2011(949, encoded_command_buffer);
    assert_tag_debug_untracked_jul_11_2011(951, ((payload_size == 0) && (payload == NULL)) || ((payload_size > 0) && (payload_size <= MAXIMUM_REMOTE_COMMAND_PAYLOAD_SIZE) && (payload != NULL)));

    if (remote_command_connected())
    {
        char * packet = new char[MAXIMUM_REMOTE_COMMAND_PACKET_HEADER_SIZE + MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE + MAXIMUM_REMOTE_COMMAND_PAYLOAD_SIZE];
        assert_tag_debug_untracked_jul_11_2011(957, packet);

        long total_size = encoded_command_size + payload_size;
        long packet_size = 0;
        packet_size += sprintf_s(packet, MAXIMUM_REMOTE_COMMAND_PACKET_HEADER_SIZE, "%c%s%d:%d%c", REMOTE_COMMAND_HEADER_START, REMOTE_COMMAND_HEADER_TAG, total_size, payload_size, REMOTE_COMMAND_HEADER_END);
        memcpy(packet + packet_size, encoded_command_buffer, encoded_command_size);
        packet_size += encoded_command_size;
        if (payload_size > 0)
        {
            memcpy(packet + packet_size, payload, payload_size);
            packet_size += payload_size;
        }

        assert_tag_debug_untracked_jul_11_2011(975, remote_command_globals.send_endpoint!=NULL);
        long bytes_written = transport_endpoint_write(remote_command_globals.send_endpoint, packet, packet_size);
        success = bytes_written > 0;
        if (!success)
        {
            generate_event(_event_message, "networking:tools:remote_command: lost connection to remote xbox in send_encoded");
            remote_command_disconnect();
            if (out_connection_lost != NULL)
            {
                *out_connection_lost = true;
            }
        }
        delete[] packet;
    }
    return success;
}

void remote_command_process(void)
{
    static long profile_index = profiler_add_new_definition("remote_command_process", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1003);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    if (remote_command_globals.listen_endpoint != NULL && transport_endpoint_readable(remote_command_globals.listen_endpoint))
    {
        transport_endpoint * endpoint = transport_endpoint_accept(remote_command_globals.listen_endpoint, "remote_command_receive");
        if (endpoint != NULL)
        {
            if (remote_command_globals.receive_endpoint != NULL)
            {
                generate_event(_event_message, "networking:tools:remote_command: remote connection attempt causing us to drop existing connection to a host");
                remote_command_disconnect();
            }
            reset_data_packet_globals();
            assert_tag_debug_untracked_jul_11_2011(1026, remote_command_globals.receive_endpoint==NULL);
            remote_command_globals.receive_endpoint = endpoint;
            if (transport_endpoint_writeable(remote_command_globals.receive_endpoint))
            {
                remote_command_globals.send_endpoint = remote_command_globals.receive_endpoint;
            }
            generate_event(_event_message, "networking:tools:remote_command: received a connection from a remote host!");
        }
    }

    if (remote_command_globals.quick_preview_results_pending)
    {
        s_remote_tag_quick_preview_results results;

        remote_command_globals.quick_preview_results_pending = false;
        results.status = c_quick_preview::get_status();
        remote_command_send(_remote_command_tag_quick_preview_results, &results, 0, NULL);
    }

    if (remote_command_globals.send_endpoint != NULL)
    {
        if (transport_endpoint_connected(remote_command_globals.send_endpoint))
        {
            // the remote host is still there
        }
        else
        {
            generate_event(_event_message, "networking:tools:remote_command: lost connection to remote xbox");
            remote_command_disconnect();
        }
    }

    if (remote_command_globals.receive_endpoint != NULL)
    {
        while (remote_command_globals.receive_endpoint != NULL &&
            transport_endpoint_connected(remote_command_globals.receive_endpoint) &&
            transport_endpoint_readable(remote_command_globals.receive_endpoint))
        {
            char buffer[REMOTE_COMMAND_CHUNK_SIZE];
            long buffer_length = transport_endpoint_read(remote_command_globals.receive_endpoint, buffer, sizeof(buffer));
            if (buffer_length > 0)
            {
                if (!remote_command_process_received_chunk(buffer, buffer_length))
                {
                    generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't process received command");
                    remote_command_disconnect();
                    break;
                }
            }
            else
            {
                generate_event(_event_message, "networking:tools:remote_command: lost connection to remote host");
                remote_command_disconnect();
                break;
            }
        }
    }

    if (game_in_progress())
    {
        for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
        {
            if (player_mapping_output_user_is_active(user_index))
            {
                s_observer_result const * camera = observer_try_and_get_camera(user_index);
                if (camera != NULL)
                {
                    remote_camera_update(user_index, camera);
                }
            }
        }
    }
}

bool remote_command_process_received_chunk(char const * buffer, long buffer_length)
{
    char input_character;
    long add_length;
    long remaining_size;
    assert_tag_debug_untracked_jul_11_2011(1161, buffer);
    assert_tag_debug_untracked_jul_11_2011(1162, buffer_length > 0);

    long buffer_index = 0;
    while (buffer_index < buffer_length)
    {
        switch (remote_command_globals.reception_state)
        {
        case _remote_command_reception_state_searching_for_header:
            input_character = buffer[buffer_index];
            buffer_index++;
            if (input_character == REMOTE_COMMAND_HEADER_START)
            {
                remote_command_globals.reception_state = _remote_command_reception_state_header;
                remote_command_globals.reception_buffer_size = 0;
            }
            break;

        case _remote_command_reception_state_header:
            input_character = buffer[buffer_index];
            buffer_index++;
            remote_command_globals.reception_buffer[remote_command_globals.reception_buffer_size] = input_character;
            remote_command_globals.reception_buffer_size++;
            if (remote_command_globals.reception_buffer_size >= MAXIMUM_REMOTE_COMMAND_PACKET_HEADER_SIZE)
            {
                reset_data_packet_globals();
            }
            else if (input_character == REMOTE_COMMAND_HEADER_END)
            {
                assert_tag_debug_untracked_jul_11_2011(1188, VALID_INDEX(remote_command_globals.reception_buffer_size, MAXIMUM_REMOTE_COMMAND_PACKET_HEADER_SIZE));
                if (strncmp(remote_command_globals.reception_buffer, REMOTE_COMMAND_HEADER_TAG, REMOTE_COMMAND_HEADER_TAG_LENGTH) == 0)
                {
                    char const * separator = strchr(remote_command_globals.reception_buffer, REMOTE_COMMAND_HEADER_PAYLOAD);
                    remote_command_globals.reception_packet_total_size = atoi(remote_command_globals.reception_buffer + REMOTE_COMMAND_HEADER_TAG_LENGTH);
                    if (separator != NULL)
                    {
                        remote_command_globals.reception_packet_payload_size = atoi(separator + 1);
                    }
                    long encoded_size = remote_command_globals.reception_packet_total_size - remote_command_globals.reception_packet_payload_size;
                    if (encoded_size > 0 && encoded_size <= MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE)
                    {
                        remote_command_globals.reception_buffer_size = 0;
                        remote_command_globals.reception_state = _remote_command_reception_state_packet;
                    }
                    else
                    {
                        reset_data_packet_globals();
                        generate_event(_event_error, "networking:tools:remote_command: remote command client could not parse packet header.");
                    }
                }
                else
                {
                    reset_data_packet_globals();
                }
            }
            break;

        case _remote_command_reception_state_packet:
            {
                long original_encoded_size = remote_command_globals.reception_packet_total_size - remote_command_globals.reception_packet_payload_size;
                remaining_size = original_encoded_size - remote_command_globals.reception_buffer_size;
                add_length = CEILING(remaining_size, buffer_length - buffer_index);
                memcpy(&remote_command_globals.reception_buffer[remote_command_globals.reception_buffer_size], &buffer[buffer_index], add_length);
                buffer_index += add_length;
                remote_command_globals.reception_buffer_size += add_length;
                remaining_size = original_encoded_size - remote_command_globals.reception_buffer_size;
                if (remaining_size == 0)
                {
                    short encoded_packet_size = static_cast<short>(original_encoded_size);
                    short packet_version;
                    if (data_packet_group_decode_packet(&remote_command_packets_group, remote_command_globals.decoded_packet_buffer, remote_command_globals.reception_buffer, &encoded_packet_size, &remote_command_globals.reception_packet_type, &packet_version, _packet_class_remote_command))
                    {
                        if (packet_version == REMOTE_COMMAND_PACKET_VERSION)
                        {
                            remote_command_globals.reception_buffer_size = 0;
                            if (remote_command_globals.reception_packet_payload_size <= MAXIMUM_REMOTE_COMMAND_PAYLOAD_SIZE)
                            {
                                remote_command_globals.reception_state = _remote_command_reception_state_payload;
                            }
                            else
                            {
                                s_remote_tag_quick_preview_header const * header = reinterpret_cast<s_remote_tag_quick_preview_header const *>(remote_command_globals.decoded_packet_buffer);
                                c_quick_preview::quick_preview_create_file_reference(header->tag_path, header->group_tag, header->byte_order_signature == 'baws', &remote_command_globals.reception_file_reference);
                                if (file_create(&remote_command_globals.reception_file_reference))
                                {
                                    unsigned long error_code;
                                    if (file_open(&remote_command_globals.reception_file_reference, 2, &error_code))
                                    {
                                        remote_command_globals.reception_state = _remote_command_reception_state_file_payload;
                                    }
                                    else
                                    {
                                        reset_data_packet_globals();
                                        generate_event(_event_error, "networking:tools:remote_command: remote command client could not open tag stream file");
                                    }
                                }
                                else
                                {
                                    reset_data_packet_globals();
                                    generate_event(_event_error, "networking:tools:remote_command: remote command client could not open tag stream file");
                                }
                            }
                        }
                        else
                        {
                            reset_data_packet_globals();
                            generate_event(_event_error, "networking:tools:remote_command: remote command client received packet of wrong version (%d != REMOTE_COMMAND_PACKET_VERSION %d)", packet_version, REMOTE_COMMAND_PACKET_VERSION);
                        }
                    }
                    else
                    {
                        reset_data_packet_globals();
                        char const * error = data_packet_groups_get_error();
                        generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't decode packet; reason '%s'", (error == NULL) ? "unknown" : error);
                    }
                }
            }
            if (remote_command_globals.reception_state != _remote_command_reception_state_payload)
            {
                break;
            }
            // fall through: a packet without a payload is processed immediately

        case _remote_command_reception_state_payload:
            remaining_size = remote_command_globals.reception_packet_payload_size - remote_command_globals.reception_buffer_size;
            add_length = CEILING(remaining_size, buffer_length - buffer_index);
            memcpy(&remote_command_globals.reception_buffer[remote_command_globals.reception_buffer_size], &buffer[buffer_index], add_length);
            buffer_index += add_length;
            remote_command_globals.reception_buffer_size += add_length;
            assert_tag_debug_untracked_jul_11_2011(1330, remote_command_globals.reception_buffer_size <= remote_command_globals.reception_packet_payload_size);
            if (remote_command_globals.reception_buffer_size == remote_command_globals.reception_packet_payload_size)
            {
                if (!remote_command_process_command(remote_command_globals.reception_packet_type, remote_command_globals.decoded_packet_buffer, remote_command_globals.reception_packet_payload_size, remote_command_globals.reception_buffer))
                {
                    generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't process command type %d (range [0, %d)", remote_command_globals.reception_packet_type, NUMBER_OF_REMOTE_COMMANDS);
                }
                reset_data_packet_globals();
            }
            break;

        case _remote_command_reception_state_file_payload:
            remaining_size = remote_command_globals.reception_packet_payload_size - remote_command_globals.reception_buffer_size;
            add_length = CEILING(remaining_size, buffer_length - buffer_index);
            file_write(&remote_command_globals.reception_file_reference, add_length, &buffer[buffer_index]);
            buffer_index += add_length;
            remote_command_globals.reception_buffer_size += add_length;
            assert_tag_debug_untracked_jul_11_2011(1356, remote_command_globals.reception_buffer_size <= remote_command_globals.reception_packet_payload_size);
            if (remote_command_globals.reception_buffer_size == remote_command_globals.reception_packet_payload_size)
            {
                file_close(&remote_command_globals.reception_file_reference);
                if (!remote_command_process_command_from_file(remote_command_globals.reception_packet_type, remote_command_globals.decoded_packet_buffer, &remote_command_globals.reception_file_reference))
                {
                    generate_event(_event_error, "networking:tools:remote_command: remote command client couldn't process tag quick preview from file.", remote_command_globals.reception_packet_type, NUMBER_OF_REMOTE_COMMANDS);
                }
                reset_data_packet_globals();
            }
            break;
        }
    }
    return true;
}

bool remote_command_process_command(long command_type, void const * command_buffer, long payload_size, void const * payload)
{
    bool success = false;

    switch (command_type)
    {
    case _remote_command_hs_expression:
        success = hs_process_remote_command(static_cast<char const *>(command_buffer));
        break;
    }

    if (game_in_progress())
    {
        switch (command_type)
        {
        case _remote_command_map_reset:
            main_reset_map_debug();
            success = true;
            break;

        case _remote_command_map_synch:
            remote_command_process_map_synch(static_cast<s_remote_synchronize_map const *>(command_buffer));
            success = true;
            break;

        case _remote_command_camera:
            director_synchronize_with_remote_camera(static_cast<s_observer_result const *>(command_buffer));
            remote_command_globals.last_camera_sync_milliseconds = static_cast<long>(system_milliseconds() + game_ticks_to_seconds(1.0f));
            success = true;
            break;

        case _remote_command_add_object:
            success = remote_command_process_add_object(static_cast<s_remote_add_object const *>(command_buffer));
            break;

        case _remote_command_modify_object:
            success = remote_command_process_modify_object(static_cast<s_remote_modify_object const *>(command_buffer), payload_size, payload);
            break;

        case _remote_command_delete_object:
            success = remote_command_process_delete_object(static_cast<s_remote_delete_object const *>(command_buffer));
            break;

        case _remote_command_tag_placement:
            success = remote_command_process_tag_placement(static_cast<s_remote_tag_placement const *>(command_buffer));
            break;

        case _remote_command_tag_quick_preview:
            success = remote_command_process_tag_quick_preview(static_cast<s_remote_tag_quick_preview_header const *>(command_buffer), payload_size, payload);
            break;

        case _remote_command_tag_prepare_individual_field_preview:
            success = remote_command_process_prepare_ifp_tag(static_cast<s_remote_tag_quick_preview_header const *>(command_buffer), payload_size, payload);
            break;

        case _remote_command_tag_individual_field_preview:
            success = remote_command_process_individual_field_preview(static_cast<s_remote_tag_ifp_header const *>(command_buffer), payload_size, payload);
            break;

        case _remote_command_sound_command:
            success = process_remote_sound_command(static_cast<s_remote_sound_command const *>(command_buffer)->sound_command, payload, payload_size);
            break;
        }
    }
    return success;
}

bool remote_command_process_command_from_file(long command_type, void const * command_buffer, s_file_reference * payload_file)
{
    bool success = false;
    if (game_in_progress() && command_type == _remote_command_tag_quick_preview)
    {
        success = remote_command_process_tag_quick_preview_from_file(static_cast<s_remote_tag_quick_preview_header const *>(command_buffer), payload_file);
    }
    return success;
}

bool remote_command_process_map_synch(s_remote_synchronize_map const * synch_map)
{
    remote_command_globals.map_resync_count++;
    return true;
}

bool remote_command_process_tag_quick_preview(s_remote_tag_quick_preview_header const * header, long tag_data_size, void const * tag_data)
{
    c_quick_preview::quick_preview_create_file_reference(header->tag_path, header->group_tag, header->byte_order_signature == 'baws', &remote_command_globals.reception_file_reference);
    if (file_create(&remote_command_globals.reception_file_reference))
    {
        unsigned long error_code;
        if (file_open(&remote_command_globals.reception_file_reference, 2, &error_code))
        {
            file_write(&remote_command_globals.reception_file_reference, tag_data_size, tag_data);
            file_close(&remote_command_globals.reception_file_reference);
        }
    }
    else
    {
        generate_event(_event_error, "networking:tools:remote_command: remote command client could not open tag stream file");
    }
    c_quick_preview::quick_preview_tag(header->tag_path, header->group_tag, header->byte_order_signature == 'baws', tag_data, tag_data_size);
    remote_command_globals.quick_preview_results_pending = true;
    return true;
}

bool remote_command_process_prepare_ifp_tag(s_remote_tag_quick_preview_header const * header, long tag_data_size, void const * tag_data)
{
    c_quick_preview::quick_preview_prepare_ifp_tag(header->tag_path, header->group_tag, header->byte_order_signature == 'baws', tag_data, tag_data_size);
    remote_command_globals.quick_preview_results_pending = true;
    return true;
}

bool remote_command_process_individual_field_preview(s_remote_tag_ifp_header const * header, long field_data_size, void const * field_data)
{
    c_quick_preview::quick_preview_individual_fields(header->tag_path, header->group_tag, header->field_count, header->byte_order_signature == 'baws', field_data, field_data_size);
    remote_command_globals.quick_preview_results_pending = true;
    return true;
}

bool remote_command_process_tag_quick_preview_from_file(s_remote_tag_quick_preview_header const * header, s_file_reference * tag_file)
{
    c_quick_preview::quick_preview_tag_from_file(header->tag_path, header->group_tag, header->byte_order_signature == 'baws', &remote_command_globals.reception_file_reference);
    remote_command_globals.quick_preview_results_pending = true;
    return true;
}

bool remote_command_process_add_object(s_remote_add_object const * add_object)
{
    s_remote_command_placement_handler const * handler;
    s_tag_block * object_block;
    s_tag_block * palette_tag_block;
    long element_size = NONE;
    bool success = true;

    success = remote_command_get_object_handler("add-object", add_object->placement_type, add_object->object_type, &handler, &object_block, &palette_tag_block, &element_size);
    if (success && object_block->count != add_object->new_object_count)
    {
        generate_event(_event_warning, "networking:tools:remote_command: cannot remotely add %s object - editor scenario does not match xbox", handler->name);
        success = false;
    }
    if (success)
    {
        success = handler->apply_addition(add_object->object_type);
    }
    return success;
}

bool remote_command_get_object_handler(
    char const * command_name,
    long placement_type,
    long object_type,
    s_remote_command_placement_handler const ** out_handler,
    s_tag_block ** out_datum_block,
    s_tag_block ** out_palette_block,
    long * out_element_size)
{
    s_remote_command_placement_handler const * handler = NULL;
    s_tag_block * object_block = NULL;
    s_tag_block * palette_tag_block = NULL;
    long element_size = NONE;
    bool success = false;

    if (!VALID_INDEX(placement_type, k_remote_command_placement_type_count))
    {
        generate_event(_event_error, "networking:tools:remote_command: remote command client %s: unknown placement type %d (range [0, %d)", command_name, placement_type, k_remote_command_placement_type_count);
    }
    else
    {
        handler = &remote_command_placement_handlers[placement_type];
        assert_tag_debug_untracked_jul_11_2011(1606, handler->placement_type == placement_type);
        handler->find_block(object_type, &object_block, &palette_tag_block, &element_size);
        assert_tag_debug_untracked_jul_11_2011(1614, palette_tag_block->definition->get_element_size() == sizeof(struct scenario_object_palette_entry));
        success = true;
    }

    *out_handler = handler;
    *out_datum_block = object_block;
    *out_palette_block = palette_tag_block;
    *out_element_size = element_size;
    return success;
}

bool remote_command_process_modify_object(s_remote_modify_object const * modify_object, long object_placement_size, void const * object_placement)
{
    s_remote_command_placement_handler const * handler;
    s_tag_block * object_block;
    s_tag_block * palette_tag_block;
    long element_size = NONE;
    bool success = true;

    success = remote_command_get_object_handler("modify-object", modify_object->placement_type, modify_object->object_type, &handler, &object_block, &palette_tag_block, &element_size);
    if (success && modify_object->build_identifier != version_get_build_identifier())
    {
        generate_event(_event_error, "networking:tools:remote_command: build versions do not match.  get latest and try again.");
        success = false;
    }
    if (success && object_block->count != modify_object->current_object_count)
    {
        generate_event(_event_warning, "networking:tools:remote_command: cannot remotely modify %s object - editor scenario does not match xbox", handler->name);
        success = false;
    }
    if (success && !VALID_INDEX(modify_object->scenario_datum_index, object_block->count))
    {
        generate_event(_event_error, "networking:tools:remote_command: object index %d outside scenario range [0, %d))", modify_object->scenario_datum_index, object_block->count);
        success = false;
    }
    if (success)
    {
        success = handler->apply_modification(modify_object->object_type, modify_object->scenario_datum_index, object_placement);
    }
    if (success)
    {
        assert_tag_debug_untracked_jul_11_2011(1706, object_placement_size==element_size);
        success = handler->apply_update(modify_object->object_type, modify_object->scenario_datum_index);
    }
    return success;
}

bool remote_command_process_delete_object(s_remote_delete_object const * delete_object)
{
    s_remote_command_placement_handler const * handler;
    s_tag_block * object_block;
    s_tag_block * palette_tag_block;
    long element_size;
    bool success = true;

    success = remote_command_get_object_handler("delete-object", delete_object->placement_type, delete_object->object_type, &handler, &object_block, &palette_tag_block, &element_size);
    if (success && object_block->count != delete_object->pre_deletion_object_count)
    {
        generate_event(_event_warning, "networking:tools:remote_command: cannot remotely delete %s object - editor scenario does not match xbox", handler->name);
        success = false;
    }
    if (success && !VALID_INDEX(delete_object->deleted_scenario_datum_index, object_block->count))
    {
        generate_event(_event_error, "networking:tools:remote_command: object index %d outside scenario range [0, %d)", delete_object->deleted_scenario_datum_index, object_block->count);
        success = false;
    }
    if (success)
    {
        success = handler->apply_deletion(delete_object->object_type, delete_object->deleted_scenario_datum_index);
    }
    return success;
}

bool remote_scenario_update(void)
{
    s_remote_synchronize_map synch_map;

    synch_map.zone_set_index = scenario_zone_set_index_get();
    remote_command_send(_remote_command_map_synch, &synch_map, 0, NULL);
    return true;
}

bool remote_camera_update(e_output_user_index user_index, s_observer_result const * result)
{
    bool success = false;

    if (game_in_editor() && user_index == player_mapping_first_active_output_user())
    {
        unsigned long current_time = system_milliseconds();
        if (current_time < remote_command_globals.last_camera_sync_milliseconds + game_ticks_to_seconds(4.0f))
        {
            remote_command_globals.last_camera_synch_state = *result;
        }
        else if (!require_camera_transmission(result, &remote_command_globals.last_camera_synch_state))
        {
            // the camera has not moved since it was last synchronized
        }
        else if (!observer_command_has_finished(user_index))
        {
            success = remote_command_send(_remote_command_camera, result, 0, NULL);
            remote_command_globals.last_camera_sync_milliseconds = current_time;
            remote_command_globals.last_camera_synch_state = *result;
        }
    }
    return success;
}

bool require_camera_transmission(s_observer_result const * result0, s_observer_result const * result1)
{
    bool equal = true;

    equal = equal &&
        _realcmp(result0->position.x, result1->position.x, k_camera_transmission_epsilon) &&
        _realcmp(result0->position.y, result1->position.y, k_camera_transmission_epsilon) &&
        _realcmp(result0->position.z, result1->position.z, k_camera_transmission_epsilon);
    equal = equal &&
        _realcmp(result0->translational_velocity.i, result1->translational_velocity.i, k_camera_transmission_epsilon) &&
        _realcmp(result0->translational_velocity.j, result1->translational_velocity.j, k_camera_transmission_epsilon) &&
        _realcmp(result0->translational_velocity.k, result1->translational_velocity.k, k_camera_transmission_epsilon);
    equal = equal &&
        _realcmp(result0->forward.i, result1->forward.i, k_camera_transmission_epsilon) &&
        _realcmp(result0->forward.j, result1->forward.j, k_camera_transmission_epsilon) &&
        _realcmp(result0->forward.k, result1->forward.k, k_camera_transmission_epsilon);
    equal = equal &&
        _realcmp(result0->up.i, result1->up.i, k_camera_transmission_epsilon) &&
        _realcmp(result0->up.j, result1->up.j, k_camera_transmission_epsilon) &&
        _realcmp(result0->up.k, result1->up.k, k_camera_transmission_epsilon);
    equal = equal && _realcmp(result0->horizontal_field_of_view, result1->horizontal_field_of_view, k_camera_transmission_epsilon);
    return !equal;
}

void remote_camera_force_update(void)
{
    e_output_user_index user_index = player_mapping_first_active_output_user();
    if (user_index != k_output_user_none)
    {
        s_observer_result const * camera = observer_try_and_get_camera(user_index);
        if (camera != NULL)
        {
            remote_command_send(_remote_command_camera, camera, 0, NULL);
        }
    }
}

void remote_camera_suppress_update(void)
{
    remote_command_globals.last_camera_sync_milliseconds = static_cast<long>(system_milliseconds() + game_ticks_to_seconds(4.0f));
}

bool remote_sound_command(long sound_command, void * command_data, long command_length)
{
    s_remote_sound_command command;

    command.sound_command = sound_command;
    return remote_command_send(_remote_command_sound_command, &command, command_length, command_data);
}

bool find_scenario_datum_block(long object_type, s_tag_block ** block, s_tag_block ** palette, long * element_size)
{
    scenario * scenario = global_scenario_get();

    assert_tag_debug_untracked_jul_11_2011(1894, palette);
    assert_tag_debug_untracked_jul_11_2011(1895, block);
    assert_tag_debug_untracked_jul_11_2011(1896, element_size);

    *block = scenario_get_object_type_scenario_datums(scenario, static_cast<e_object_type>(object_type), element_size);
    *palette = scenario_get_object_type_scenario_palette(scenario, static_cast<e_object_type>(object_type));
    return true;
}

bool apply_object_addition(long object_type)
{
    scenario * scenario = global_scenario_get();
    s_tag_block * datum_block = scenario_get_object_type_scenario_datums(scenario, static_cast<e_object_type>(object_type), NULL);

    tag_block_add_element(datum_block);
    return true;
}

bool apply_object_modification(long object_type, long scenario_datum_index, void const * placement_data)
{
    assert_tag_debug_untracked_jul_11_2011(1919, placement_data);

    scenario * scenario = global_scenario_get();
    long scenario_datum_size = NONE;
    s_tag_block * datum_block = scenario_get_object_type_scenario_datums(scenario, static_cast<e_object_type>(object_type), &scenario_datum_size);
    s_scenario_object * object = static_cast<s_scenario_object *>(tag_block_get_element_with_size(datum_block, scenario_datum_index, scenario_datum_size));
    short saved_name_index = object->name_index;
    s_tag_block saved_node_orientations = object->object.node_orientations;

    memcpy(object, placement_data, scenario_datum_size);
    byte_swap_data(datum_block->definition->get_byte_swap_definition(), object, 1);
    object->name_index = saved_name_index;
    object->object.node_orientations = saved_node_orientations;
    return true;
}

bool apply_object_update(long object_type, long scenario_datum_index)
{
    object_placement_synchronize_in_game(static_cast<e_object_type>(object_type), scenario_datum_index);
    return true;
}

bool apply_object_deletion(long object_type, long scenario_datum_index)
{
    scenario * scenario = global_scenario_get();
    s_tag_block * datum_block = scenario_get_object_type_scenario_datums(scenario, static_cast<e_object_type>(object_type), NULL);
    s_scenario_object * object = static_cast<s_scenario_object *>(tag_block_get_element(datum_block, scenario_datum_index));

    assert_tag_debug_untracked_jul_11_2011(1963, VALID_INDEX(scenario_datum_index, datum_block->count));
    object->palette_index = NONE;
    object_placement_synchronize_in_game(static_cast<e_object_type>(object_type), scenario_datum_index);
    tag_block_delete_element(datum_block, scenario_datum_index);
    return true;
}

bool remote_add_object(long object_type, long new_object_count)
{
    s_remote_add_object command;

    command.placement_type = _remote_command_placement_type_object;
    command.new_object_count = new_object_count;
    command.object_type = object_type;
    return remote_command_send(_remote_command_add_object, &command, 0, NULL);
}

bool remote_modify_object(long object_type, long current_object_count, long scenario_datum_index, bool force_transmission)
{
    bool success = false;

    if (remote_command_connected())
    {
        scenario * scenario = global_scenario_get();
        long scenario_datum_size = NONE;
        s_tag_block * datum_block = scenario_get_object_type_scenario_datums(scenario, static_cast<e_object_type>(object_type), &scenario_datum_size);
        s_tag_block * palette_block = scenario_get_object_type_scenario_palette(scenario, static_cast<e_object_type>(object_type));
        s_scenario_object * object = static_cast<s_scenario_object *>(tag_block_get_element(datum_block, scenario_datum_index));
        long current_time = system_milliseconds();
        bool skip_send = false;

        assert_tag_debug_untracked_jul_11_2011(2007, current_object_count==datum_block->count);
        long update_interval = static_cast<long>(game_ticks_to_seconds(2.0f));
        if (!force_transmission && update_interval != 0 && current_time % update_interval != 0)
        {
            skip_send = true;
        }
        if (!skip_send)
        {
            scenario_object_palette_entry * palette_entry;
            s_remote_modify_object command;

            if (object->palette_index == NONE)
            {
                palette_entry = NULL;
            }
            else
            {
                palette_entry = static_cast<scenario_object_palette_entry *>(tag_block_get_element(palette_block, object->palette_index));
            }

            command.placement_type = _remote_command_placement_type_object;
            command.current_object_count = datum_block->count;
            command.object_type = object_type;
            command.scenario_datum_index = scenario_datum_index;
            command.definition_index = object->palette_index;
            csstrnzcpy(command.tag_path, (palette_entry == NULL) ? "" : palette_entry->definition.name, sizeof(command.tag_path));
            command.build_identifier = version_get_build_identifier();
            success = remote_command_send(_remote_command_modify_object, &command, scenario_datum_size, object);
        }
    }
    return success;
}

bool remote_delete_object(long object_type, long pre_deletion_object_count, long deleted_scenario_datum_index)
{
    s_remote_delete_object command;

    assert_tag_debug_untracked_jul_11_2011(2057, VALID_INDEX(deleted_scenario_datum_index, pre_deletion_object_count));
    command.placement_type = _remote_command_placement_type_object;
    command.pre_deletion_object_count = pre_deletion_object_count;
    command.object_type = object_type;
    command.deleted_scenario_datum_index = deleted_scenario_datum_index;
    return remote_command_send(_remote_command_delete_object, &command, 0, NULL);
}

bool find_light_block(long object_type, s_tag_block ** block, s_tag_block ** palette, long * element_size)
{
    scenario * scenario = global_scenario_get();

    assert_tag_debug_untracked_jul_11_2011(2077, palette);
    assert_tag_debug_untracked_jul_11_2011(2078, block);
    assert_tag_debug_untracked_jul_11_2011(2079, element_size);

    *palette = &scenario->light_palette;
    *block = &scenario->lights;
    *element_size = sizeof(s_scenario_light);
    return true;
}

bool apply_light_addition(long object_type)
{
    scenario * scenario = global_scenario_get();

    tag_block_add_element(&scenario->lights);
    return true;
}

bool apply_light_modification(long object_type, long scenario_light_index, void const * placement_data)
{
    scenario * scenario = global_scenario_get();
    s_scenario_light * light = static_cast<s_scenario_light *>(tag_block_get_element_with_size(&scenario->lights, scenario_light_index, sizeof(s_scenario_light)));

    assert_tag_debug_untracked_jul_11_2011(2107, placement_data);
    memcpy(light, placement_data, sizeof(s_scenario_light));
    byte_swap_data(scenario_light_block.get_byte_swap_definition(), light, 1);
    return true;
}

bool apply_light_update(long object_type, long scenario_light_index)
{
    return light_update_from_scenario(scenario_light_index);
}

bool apply_light_deletion(long object_type, long scenario_light_index)
{
    scenario * scenario = global_scenario_get();

    assert_tag_debug_untracked_jul_11_2011(2133, (scenario_light_index >= 0) && (scenario_light_index < scenario->lights.count));
    light_deleted_from_scenario(scenario_light_index);
    tag_block_delete_element(&scenario->lights, scenario_light_index);
    return true;
}

bool remote_add_light(long original_light_count)
{
    s_remote_add_object command;

    command.placement_type = _remote_command_placement_type_light;
    command.new_object_count = original_light_count;
    command.object_type = NONE;
    return remote_command_send(_remote_command_add_object, &command, 0, NULL);
}

bool remote_modify_light(long current_light_count, long scenario_light_index, bool force_transmission)
{
    scenario * scenario = global_scenario_get();
    long current_time = system_milliseconds();
    bool skip_send = false;
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(2171, current_light_count == scenario->lights.count);
    s_scenario_light * light = static_cast<s_scenario_light *>(tag_block_get_element_with_size(&scenario->lights, scenario_light_index, sizeof(s_scenario_light)));
    if (!force_transmission && scenario_light_index == remote_command_globals.last_light_modify_index)
    {
        if (!require_object_transmission(reinterpret_cast<s_scenario_object const *>(light), reinterpret_cast<s_scenario_object const *>(&remote_command_globals.last_light_modify_state.object)) &&
            !require_light_transmission(&light->light, &remote_command_globals.last_light_modify_state.light))
        {
            skip_send = true;
        }
        else if (scenario_light_index == remote_command_globals.last_light_modify_index &&
            current_time < remote_command_globals.last_light_modify_time + game_ticks_to_seconds(2.0f))
        {
            skip_send = true;
        }
    }
    if (!skip_send)
    {
        scenario_object_palette_entry * palette_entry;
        s_remote_modify_object command;

        if (light->palette_index == NONE)
        {
            palette_entry = NULL;
        }
        else
        {
            palette_entry = static_cast<scenario_object_palette_entry *>(tag_block_get_element_with_size(&scenario->light_palette, light->palette_index, sizeof(scenario_object_palette_entry)));
        }

        command.placement_type = _remote_command_placement_type_light;
        command.current_object_count = scenario->lights.count;
        command.object_type = NONE;
        command.scenario_datum_index = scenario_light_index;
        command.definition_index = light->palette_index;
        csstrnzcpy(command.tag_path, (palette_entry == NULL) ? "" : palette_entry->definition.name, sizeof(command.tag_path));
        success = remote_command_send(_remote_command_modify_object, &command, sizeof(s_scenario_light), light);
        remote_command_globals.last_light_modify_time = current_time;
        remote_command_globals.last_light_modify_index = scenario_light_index;
        remote_command_globals.last_light_modify_state = *light;
    }
    return success;
}

bool require_object_transmission(s_scenario_object const * object0, s_scenario_object const * object1)
{
    bool equal = true;

    equal = equal && object0->palette_index == object1->palette_index;
    equal = equal && object0->name_index == object1->name_index;
    equal = equal && object0->object.placement_flags == object1->object.placement_flags;
    equal = equal && object0->object.scale == object1->object.scale;
    equal = equal && object0->object.manual_bsp_flags == object1->object.manual_bsp_flags;
    equal = equal &&
        _realcmp(object0->object.position.x, object1->object.position.x, k_camera_transmission_epsilon) &&
        _realcmp(object0->object.position.y, object1->object.position.y, k_camera_transmission_epsilon) &&
        _realcmp(object0->object.position.z, object1->object.position.z, k_camera_transmission_epsilon);
    equal = equal &&
        _realcmp(object0->object.rotation.yaw, object1->object.rotation.yaw, 0.5f * k_degrees_to_radians) &&
        _realcmp(object0->object.rotation.pitch, object1->object.rotation.pitch, 0.5f * k_degrees_to_radians) &&
        _realcmp(object0->object.rotation.roll, object1->object.rotation.roll, 0.5f * k_degrees_to_radians);
    return !equal;
}

bool require_light_transmission(s_scenario_light_datum const * light0, s_scenario_light_datum const * light1)
{
    bool equal = true;

    equal = equal && light0->type == light1->type;
    equal = equal && light0->flags == light1->flags;
    equal = equal && _realcmp(light0->width, light1->width, k_camera_transmission_epsilon);
    equal = equal && _realcmp(light0->height_scale, light1->height_scale, k_camera_transmission_epsilon);
    equal = equal && _realcmp(light0->field_of_view, light1->field_of_view, k_camera_transmission_epsilon);
    equal = equal && _realcmp(light0->falloff_distance, light1->falloff_distance, k_camera_transmission_epsilon);
    equal = equal && _realcmp(light0->cutoff_distance, light1->cutoff_distance, k_camera_transmission_epsilon);
    equal = equal && distance_squared3d(&light0->target_point, &light1->target_point) < k_target_point_transmission_epsilon;
    return !equal;
}

bool remote_delete_light(long original_light_count, long scenario_light_index)
{
    s_remote_delete_object command;

    assert_tag_debug_untracked_jul_11_2011(2232, (scenario_light_index >= 0) && (scenario_light_index < original_light_count));
    command.placement_type = _remote_command_placement_type_light;
    command.pre_deletion_object_count = original_light_count;
    command.object_type = NONE;
    command.deleted_scenario_datum_index = scenario_light_index;
    return remote_command_send(_remote_command_delete_object, &command, 0, NULL);
}

void remote_command_send_hs_result(long result, long result_type)
{
    s_remote_hs_command_results results;

    results.result = result;
    if (result_type == _hs_type_string_id)
    {
        char result_string[k_max_remote_hs_expression_string_length + 2];
        string_id_get_string(result, result_string, k_max_remote_hs_expression_string_length);
        long result_length = strlen(result_string);
        result_string[result_length + 1] = 0;
        remote_command_send(_remote_command_hs_expression_result, &results, result_length + 1, result_string);
    }
    else if (result_type == _hs_type_string)
    {
        char const * result_string = reinterpret_cast<char const *>(result);
        long result_length = strlen(result_string);
        remote_command_send(_remote_command_hs_expression_result, &results, result_length + 1, result_string);
    }
    else
    {
        remote_command_send(_remote_command_hs_expression_result, &results, 0, NULL);
    }
}

bool remote_hs_expression_send_with_result(char const * expression, void (*result_callback)(s_remote_hs_command_results const *, char const *, long))
{
    bool success = false;
    return success;
}

bool remote_hs_expression_send(char const * expression)
{
    bool success = false;
    if (strlen(expression) <= k_max_remote_hs_expression_string_length)
    {
        success = remote_command_send(_remote_command_hs_expression, expression, 0, NULL);
    }
    return success;
}

bool remote_tag_placement(unsigned long group_tag, char const * tag_path)
{
    s_remote_tag_placement command;

    assert_tag_debug_untracked_jul_11_2011(2318, group_tag!=NONE);
    assert_tag_debug_untracked_jul_11_2011(2319, tag_path);
    command.group_tag = group_tag;
    csstrnzcpy(command.tag_path, tag_path, sizeof(command.tag_path));
    return remote_command_send(_remote_command_tag_placement, &command, 0, NULL);
}

bool remote_tag_quick_preview(char const * tag_path, unsigned long group_tag, void const * tag_data, long tag_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *))
{
    bool success = false;
    return success;
}

bool remote_tag_prepare_individual_field_preview(char const * tag_path, unsigned long group_tag, void const * tag_data, long tag_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *))
{
    bool success = false;
    return success;
}

bool remote_tag_individual_field_preview(char const * tag_path, unsigned long group_tag, long field_count, void const * field_data, long field_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *))
{
    bool success = false;
    return success;
}

bool remote_command_process_tag_placement(s_remote_tag_placement const * tag_placement)
{
    cheat_drop_tag(tag_placement->group_tag, tag_placement->tag_path, NULL, NULL, 0);
    return true;
}

void remote_flag_new(char const * name, char const * description, real_point3d const * position)
{
    s_remote_flag_placement command;

    assert_tag_debug_untracked_jul_11_2011(2600, name);
    assert_tag_debug_untracked_jul_11_2011(2601, description);
    assert_tag_debug_untracked_jul_11_2011(2602, position);
    command.position = *position;
    csstrnzcpy(command.name, name, sizeof(command.name));
    csstrnzcpy(command.description, description, sizeof(command.description));
    remote_command_send(_remote_command_flag_placement, &command, 0, NULL);
}

/* ---------- private code */
