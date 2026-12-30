#pragma once
#ifndef __TEST_FUNCTIONS_H__
#define __TEST_FUNCTIONS_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;
struct s_cui_property_value;
enum e_cui_property_type;
enum e_event_type;
enum e_controller_component;
class c_cui_component;
class c_cui_screen_widget;
template<long k_maximum_count> class c_static_wchar_string;

struct s_test_download_storage
{
    long request_cookie;
    s_file_reference file;
};

#pragma pack(push, 1)
struct s_screenshot_player_info_player
{
    s_screenshot_player_info_player(void)
    {
    }

    unsigned char m_data_00[8];
    s_player_configuration configuration;
    unsigned char m_player_metadata[288 - 8 - sizeof(s_player_configuration)];
};

struct s_screenshot_player_info
{
    s_screenshot_player_info(void)
    {
    }

    s_screenshot_player_info_player players[16];
};

struct s_blf_chunk_saved_screenshot_camera
{
    s_blf_chunk_saved_screenshot_camera(void)
    {
        header.setup('scnc', sizeof(*this), 4, 1);
    }

    s_blf_header header;
    unsigned char m_data_00C[368 - sizeof(s_blf_header)];
    s_screenshot_player_info player_info;
};

struct s_blf_chunk_saved_screenshot_data
{
    s_blf_chunk_saved_screenshot_data(void)
    {
        header.setup('scnd', sizeof(*this), 1, 2);
    }

    s_blf_header header;
    unsigned long data_size;
};

struct s_blf_saved_screenshot
{
    s_blf_saved_screenshot(void)
    {
    }

    s_blffile_saved_game_file saved_game_file;
    s_blf_chunk_saved_screenshot_camera camera;
    s_blf_chunk_saved_screenshot_data data;
};
#pragma pack(pop)

/* ---------- prototypes */

extern void test_functions_update(void);
extern void test_xcr_monkey_enable(bool enable);
extern void test_show_guide_status(void);
extern void test_show_users_xuids(void);
extern void test_show_are_users_friends(long controller_index, char const * xuid_string);
extern void test_invite_friend(long controller_index, char const * xuid_string);
extern void test_get_squad_session_id(void);
extern void test_download_storage_file(char const * url, char const * local_path);
extern void test_download_storage_file_update(void);
extern void test_game_results_save_to_file(char const * filename);
extern void test_game_results_load_from_file(char const * filename);
extern void test_game_results_make_random(void);
extern void test_fragment_utility_drive(long file_count, long repetition_count, long maximum_file_size);
extern void test_auto_cui_get_active_screens(long sequence_id);
extern void test_auto_cui_get_screen_components(long sequence_id, long window_index);
extern void test_auto_cui_get_screen_components_internal(long sequence_id, c_cui_component * component, int depth);
extern void test_auto_cui_get_component_properties(long sequence_id, long window_index, long component_name);
extern void test_auto_cui_send_button_press(long sequence_id, long window_index, long controller_index, char const * button_text);
extern void test_auto_cui_invoke_list_item_by_string_id(long sequence_id, long window_index, long list_name, long component_name, long property_name, long value);
extern void test_auto_cui_invoke_list_item_by_long(long sequence_id, long window_index, long list_name, long component_name, long property_name, long value);
extern void test_auto_cui_invoke_list_item_by_boolean(long sequence_id, long window_index, long list_name, long component_name, long property_name, bool value);
extern void test_auto_cui_invoke_list_item_by_text(long sequence_id, long window_index, long list_name, long component_name, long property_name, char const * value);
extern void test_auto_cui_invoke_list_item_internal(char const * command_name, long sequence_id, long window_index, long list_name, long component_name, long property_name, char const * type_name, s_cui_property_value * target_value);
extern void test_auto_invoke_list_item_by_index_internal(long sequence_id, char const * command_name, c_cui_screen_widget * cui_screen, long list_name, long item_index);
extern c_cui_component * test_auto_find_component_by_name(c_cui_component * component, long component_name);
extern unsigned __int64 get_xuid_from_string(char const * xuid_string);
extern void test_create_content_item_slayer(void);
extern void test_create_content_item_screenshot(void);
extern void test_create_content_blf_screenshot(char const * filename, char const * display_name);
extern void test_create_content_blf_film(char const * filename, char const * display_name);
extern void test_create_content_blf_film_clip(char const * filename, char const * display_name);
extern void test_create_content_blf_game_variant(char const * filename, char const * display_name);
extern void test_create_content_blf_map_variant(char const * filename, char const * display_name);
extern void test_player_appearance_encode_for_sneakernet(void);
extern void test_player_appearance_decode_from_sneakernet(char const * encoded_string);
extern bool parse_button_text(char const * button_text, e_event_type * out_event_type, e_controller_component * out_controller_component);
extern bool component_property_type_is_comparable(e_cui_property_type type_a, e_cui_property_type type_b);
extern bool component_property_type_is_string(e_cui_property_type type);
extern bool component_property_equals(s_cui_property_value * value_a, s_cui_property_value * value_b);
extern bool component_property_get_string(s_cui_property_value * value_a, c_static_wchar_string<256> * out_string);
extern char const * get_property_type_name(e_cui_property_type type);

/* ---------- globals */

/* ---------- public code */

#endif // __TEST_FUNCTIONS_H__

