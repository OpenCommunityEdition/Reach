#pragma once
#ifndef __REMOTE_COMMAND_H__
#define __REMOTE_COMMAND_H__

/* ---------- headers */

#include "omaha\camera\observer.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

enum
{
    REMOTE_COMMAND_CHUNK_SIZE = 8192,
    REMOTE_COMMAND_PORT = 1030,
    REMOTE_COMMAND_PACKET_VERSION = 1,
    MAXIMUM_REMOTE_COMMAND_PACKET_HEADER_SIZE = 32,
    MAXIMUM_DECODED_REMOTE_COMMAND_PACKET_SIZE = 1024,
    MAXIMUM_ENCODED_REMOTE_COMMAND_PACKET_SIZE = 1024,
    MAXIMUM_REMOTE_COMMAND_PAYLOAD_SIZE = 131072,
    REMOTE_COMMAND_HEADER_START = '>',
    REMOTE_COMMAND_HEADER_PAYLOAD = ':',
    REMOTE_COMMAND_HEADER_END = '/',
    REMOTE_COMMAND_HEADER_TAG_LENGTH = 3,
    k_max_remote_hs_expression_string_length = 1022,
};

enum e_remote_command
{
    _remote_command_map_reset = 0,
    _remote_command_map_synch,
    _remote_command_camera,
    _remote_command_add_object,
    _remote_command_modify_object,
    _remote_command_delete_object,
    _remote_command_sound_command,
    _remote_command_hs_expression,
    _remote_command_hs_expression_result,
    _remote_command_tag_placement,
    _remote_command_tag_quick_preview,
    _remote_command_tag_prepare_individual_field_preview,
    _remote_command_tag_individual_field_preview,
    _remote_command_tag_quick_preview_results,
    _remote_command_flag_placement,
    NUMBER_OF_REMOTE_COMMANDS,
};

enum e_remote_command_packet_class
{
    _packet_class_remote_command = 0,
    NUMBER_OF_REMOTE_COMMAND_PACKET_CLASSES,
};

enum e_remote_command_reception_state
{
    _remote_command_reception_state_searching_for_header = 0,
    _remote_command_reception_state_header,
    _remote_command_reception_state_packet,
    _remote_command_reception_state_payload,
    _remote_command_reception_state_file_payload,
    k_remote_command_reception_state_count,
};

enum e_remote_command_placement_type
{
    _remote_command_placement_type_light = 0,
    _remote_command_placement_type_object,
    k_remote_command_placement_type_count,
};

/* ---------- definitions */

struct s_tag_block;
struct transport_endpoint;

struct s_remote_command_globals
{
    transport_endpoint * send_endpoint;
    transport_endpoint * receive_endpoint;
    transport_endpoint * listen_endpoint;
    e_remote_command_reception_state reception_state;
    s_file_reference reception_file_reference;
    long reception_buffer_size;
    long reception_packet_total_size;
    long reception_packet_payload_size;
    short reception_packet_type;
    unsigned char pad_12E[0x130 - 0x12E];
    char reception_buffer[MAXIMUM_REMOTE_COMMAND_PAYLOAD_SIZE];
    char decoded_packet_buffer[MAXIMUM_DECODED_REMOTE_COMMAND_PACKET_SIZE];
    long last_camera_sync_milliseconds;
    s_observer_result last_camera_synch_state;
    long last_light_modify_index;
    long last_light_modify_time;
    s_scenario_light last_light_modify_state;
    long last_map_sync_time;
    long map_resync_count;
    bool connected_at_least_once;
    bool quick_preview_results_pending;
    bool waiting_for_quick_preview_results;
};

struct s_remote_synchronize_map
{
    long zone_set_index;
};

struct s_remote_add_object
{
    long placement_type;
    long new_object_count;
    long object_type;
};

struct s_remote_modify_object
{
    long placement_type;
    long current_object_count;
    long object_type;
    long scenario_datum_index;
    long definition_index;
    char tag_path[256];
    __int64 build_identifier;
};

struct s_remote_delete_object
{
    long placement_type;
    long pre_deletion_object_count;
    long object_type;
    long deleted_scenario_datum_index;
};

struct s_remote_sound_command
{
    long sound_command;
};

struct s_remote_hs_command_results
{
    long unknown;
    long result;
};

struct s_remote_tag_placement
{
    unsigned long group_tag;
    char tag_path[256];
};

struct s_remote_tag_quick_preview_header
{
    unsigned long byte_order_signature;
    unsigned long group_tag;
    char tag_path[256];
};

struct s_remote_tag_ifp_header
{
    unsigned long byte_order_signature;
    unsigned long group_tag;
    char tag_path[256];
    long field_count;
};

struct s_remote_tag_quick_preview_results
{
    long status;
};

struct s_remote_flag_placement
{
    real_point3d position;
    char name[32];
    char description[256];
};

struct s_remote_command_placement_handler
{
    long placement_type;
    char const * name;
    bool (*find_block)(long object_type, s_tag_block ** block, s_tag_block ** palette, long * element_size);
    bool (*apply_addition)(long object_type);
    bool (*apply_modification)(long object_type, long scenario_datum_index, void const * placement_data);
    bool (*apply_update)(long object_type, long scenario_datum_index);
    bool (*apply_deletion)(long object_type, long scenario_datum_index);
};

/* ---------- prototypes */

extern void remote_command_initialize(void);
extern void reset_data_packet_globals(void);
extern void remote_command_transport_shutdown(void * context);
extern void remote_command_dispose(void);
extern void remote_command_disconnect(void);
extern bool remote_command_connect(char const * client_name);
extern bool remote_command_connected(void);
extern bool remote_command_send(e_remote_command command_type, void const * command_structure, long payload_size, void const * payload);
extern bool remote_command_send_encoded(long encoded_command_size, void const * encoded_command_buffer, long payload_size, void const * payload, bool * out_connection_lost);
extern void remote_command_process(void);
extern bool remote_command_process_received_chunk(char const * buffer, long buffer_length);
extern bool remote_command_process_command(long command_type, void const * command_buffer, long payload_size, void const * payload);
extern bool remote_command_process_command_from_file(long command_type, void const * command_buffer, s_file_reference * payload_file);
extern bool remote_command_process_map_synch(s_remote_synchronize_map const * synch_map);
extern bool remote_command_process_tag_quick_preview(s_remote_tag_quick_preview_header const * header, long tag_data_size, void const * tag_data);
extern bool remote_command_process_prepare_ifp_tag(s_remote_tag_quick_preview_header const * header, long tag_data_size, void const * tag_data);
extern bool remote_command_process_individual_field_preview(s_remote_tag_ifp_header const * header, long field_data_size, void const * field_data);
extern bool remote_command_process_tag_quick_preview_from_file(s_remote_tag_quick_preview_header const * header, s_file_reference * tag_file);
extern bool remote_command_process_add_object(s_remote_add_object const * add_object);
extern bool remote_command_get_object_handler(char const * command_name, long placement_type, long object_type, s_remote_command_placement_handler const ** out_handler, s_tag_block ** out_datum_block, s_tag_block ** out_palette_block, long * out_element_size);
extern bool remote_command_process_modify_object(s_remote_modify_object const * modify_object, long object_placement_size, void const * object_placement);
extern bool remote_command_process_delete_object(s_remote_delete_object const * delete_object);
extern bool remote_scenario_update(void);
extern bool remote_camera_update(e_output_user_index user_index, s_observer_result const * result);
extern bool require_camera_transmission(s_observer_result const * result0, s_observer_result const * result1);
extern void remote_camera_force_update(void);
extern void remote_camera_suppress_update(void);
extern bool remote_sound_command(long sound_command, void * command_data, long command_length);
extern bool find_scenario_datum_block(long object_type, s_tag_block ** block, s_tag_block ** palette, long * element_size);
extern bool apply_object_addition(long object_type);
extern bool apply_object_modification(long object_type, long scenario_datum_index, void const * placement_data);
extern bool apply_object_update(long object_type, long scenario_datum_index);
extern bool apply_object_deletion(long object_type, long scenario_datum_index);
extern bool remote_add_object(long object_type, long new_object_count);
extern bool remote_modify_object(long object_type, long current_object_count, long scenario_datum_index, bool force_transmission);
extern bool remote_delete_object(long object_type, long pre_deletion_object_count, long deleted_scenario_datum_index);
extern bool find_light_block(long object_type, s_tag_block ** block, s_tag_block ** palette, long * element_size);
extern bool apply_light_addition(long object_type);
extern bool apply_light_modification(long object_type, long scenario_light_index, void const * placement_data);
extern bool apply_light_update(long object_type, long scenario_light_index);
extern bool apply_light_deletion(long object_type, long scenario_light_index);
extern bool remote_add_light(long original_light_count);
extern bool remote_modify_light(long current_light_count, long scenario_light_index, bool force_transmission);
extern bool require_object_transmission(s_scenario_object const * object0, s_scenario_object const * object1);
extern bool require_light_transmission(s_scenario_light_datum const * light0, s_scenario_light_datum const * light1);
extern bool remote_delete_light(long original_light_count, long scenario_light_index);
extern void remote_command_send_hs_result(long result, long result_type);
extern bool remote_hs_expression_send_with_result(char const * expression, void (*result_callback)(s_remote_hs_command_results const *, char const *, long));
extern bool remote_hs_expression_send(char const * expression);
extern bool remote_tag_placement(unsigned long group_tag, char const * tag_path);
extern bool remote_tag_quick_preview(char const * tag_path, unsigned long group_tag, void const * tag_data, long tag_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *));
extern bool remote_tag_prepare_individual_field_preview(char const * tag_path, unsigned long group_tag, void const * tag_data, long tag_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *));
extern bool remote_tag_individual_field_preview(char const * tag_path, unsigned long group_tag, long field_count, void const * field_data, long field_data_size, void (*result_callback)(s_remote_tag_quick_preview_results const *));
extern bool remote_command_process_tag_placement(s_remote_tag_placement const * tag_placement);
extern void remote_flag_new(char const * name, char const * description, real_point3d const * position);

/* ---------- globals */

extern char const * const REMOTE_COMMAND_HEADER_TAG;

/* ---------- public code */

#endif // __REMOTE_COMMAND_H__
