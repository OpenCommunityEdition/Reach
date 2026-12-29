/* ---------- headers */

#include "omaha\interface\components\active_roster_list_data_component.h"
#include "omaha\networking\network_time.h"

extern unsigned long system_milliseconds(void);

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "blamlib\player_grades.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_configuration_component_base.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_property_flag_read_only = 2,
    k_cui_property_flag_read_write = 3,
    k_halo_reach_title_id = 0x4D53085B,
    k_max_displayed_squad_players = 16,
    k_max_live_party_members = 32,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool online_is_connected_to_live(void);
extern bool online_user_is_friend(e_controller_index controller_index, unsigned __int64 xuid);
extern bool network_party_get_membership(s_online_party * out_party);
extern bool network_life_cycle_in_matchmaking(void);
extern bool user_interface_networking_build_is_compatible(long a, long b, long c);
extern bool user_interface_remote_squad_is_joinable(s_network_session_status_data const * status_data);
extern bool user_interface_remote_squad_contains_local_peer(s_network_session_status_data const * status_data);
extern bool user_interface_available_squad_is_local_box(long available_squad_index);
extern e_network_session_class user_interface_squad_get_session_class(void);
extern long user_interface_squad_get_maximum_player_count(void);
extern long user_interface_squad_get_player_count(void);
extern bool user_interface_interactive_session_get_leader_player_index(s_user_interface_session_player_index * out_player_index);
extern s_user_interface_session_player_index * user_interface_interactive_get_first_valid_player(s_user_interface_session_player_index * player_index);
extern s_user_interface_session_player_index * user_interface_interactive_get_next_valid_player(s_user_interface_session_player_index * player_index);
extern bool user_interface_interactive_session_is_local_player(s_user_interface_session_player_index const * player_index);
extern e_controller_index user_interface_interactive_session_get_controller_index(s_user_interface_session_player_index const * player_index);
extern s_player_identifier const * user_interface_interactive_session_get_player_identifier(s_user_interface_session_player_index const * player_index);
extern s_player_configuration const * user_interface_interactive_session_get_player_data(s_user_interface_session_player_index const * player_index);
extern bool user_interface_interactive_session_is_squad(void);
extern bool user_interface_squad_can_new_user_join(e_output_user_index output_user_index);
extern bool game_engine_variant_has_teams(c_game_variant const * variant);
extern bool game_engine_variant_try_and_get_team_available(c_game_variant const * variant, e_multiplayer_team team);
extern void qsort_elements(void * base, long count, unsigned int element_size, bool (*compare)(void const *, void const *, void const *), void const * context);
extern long csstrnicmp(char const * a, char const * b, unsigned int max_length);
extern int ustrnicmp(wchar_t const * a, wchar_t const * b, long max_length);
extern int ustrncmp(wchar_t const * a, wchar_t const * b, long max_length);
extern unsigned int ustrnlen(wchar_t const * string, long max_length);
extern void utf8_string_to_wchar_string(utf8 const * source, wchar_t * destination, long max_length, long * out_length);
extern bool player_identifier_compare(s_player_identifier const * a, s_player_identifier const * b);

static long compare_network_active_roster_player_live_presence(
    s_network_active_roster_player_live_presence const * a,
    s_network_active_roster_player_live_presence const * b);
static bool compare_network_active_roster_players_sort(void const * a, void const * b, void const * context);
static bool xuid_is_friend(unsigned __int64 xuid);
static bool session_id_valid(s_transport_secure_identifier const * session_id);
static s_network_session_status_data_player const * get_network_squad_status_data_player_information(
    s_network_session_status_data const * status_data,
    unsigned __int64 xuid);
static void xuid_set_sort(unsigned __int64 * begin, unsigned __int64 * end);
static bool xuid_set_contains(unsigned __int64 const * begin, unsigned __int64 const * end, unsigned __int64 xuid);
static bool xuid_compare_sort(void const * a, void const * b, void const * context);
static long xuid_compare_search(void const * a, void const * b, void const * context);
static void player_identifier_set_sort(s_player_identifier * begin, s_player_identifier * end);
static bool player_identifier_set_contains(s_player_identifier const * begin, s_player_identifier const * end, s_player_identifier const * identifier);
static bool player_identifier_compare_sort(void const * a, void const * b, void const * context);
static long player_identifier_compare_search(void const * a, void const * b, void const * context);
static bool build_live_party_xuid_set(c_cui_static_vector<unsigned __int64, 32> * out_party_xuid_set);
static bool outgoing_join_in_progress(void);

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_item_type_enum_entries[] =
{
    { -1, 0xFFFFFFFF },
    { 0, 0xFFFFFFFF },
    { 1, 0xFFFFFFFF },
    { 2, 0xFFFFFFFF },
    { 3, 0xFFFFFFFF },
};
c_cui_long_property_enum_table g_item_type_enum_table(g_item_type_enum_entries, NUMBEROF(g_item_type_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_section_header_type_enum_entries[] =
{
    { -1, 0xFFFFFFFF },
    { 0, 0xFFFFFFFF },
    { 1, 0xFFFFFFFF },
};
c_cui_long_property_enum_table g_section_header_type_enum_table(g_section_header_type_enum_entries, NUMBEROF(g_section_header_type_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_header_type_enum_entries[] =
{
    { -1, 0xFFFFFFFF },
    { 0, 0xFFFFFFFF },
    { 1, 0xFFFFFFFF },
    { 2, 0xFFFFFFFF },
    { 3, 0xFFFFFFFF },
};
c_cui_long_property_enum_table g_header_type_enum_table(g_header_type_enum_entries, NUMBEROF(g_header_type_enum_entries));

static c_cui_string_id_property_enum_table::s_entry const g_header_presence_text_id_enum_entries[] =
{
    { 0x00080092 },
    { 0x00080093 },
    { 0x00080094 },
    { 0x00080095 },
    { 0x00080096 },
};
c_cui_string_id_property_enum_table g_header_presence_text_id_enum_table(g_header_presence_text_id_enum_entries, NUMBEROF(g_header_presence_text_id_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_player_configuration_status_enum_entries[] =
{
    { 0, 0xFFFFFFFF },
    { 1, 0xFFFFFFFF },
    { 2, 0xFFFFFFFF },
};
c_cui_long_property_enum_table g_player_configuration_status_enum_table(g_player_configuration_status_enum_entries, NUMBEROF(g_player_configuration_status_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_player_status_bitmap_frame_enum_entries[] =
{
    { -1, 0xFFFFFFFF },
    { 0, 0xFFFFFFFF },
    { 1, 0xFFFFFFFF },
    { 2, 0xFFFFFFFF },
    { 3, 0xFFFFFFFF },
    { 4, 0xFFFFFFFF },
    { 5, 0xFFFFFFFF },
    { 6, 0xFFFFFFFF },
    { 7, 0xFFFFFFFF },
    { 8, 0xFFFFFFFF },
    { 9, 0xFFFFFFFF },
    { 10, 0xFFFFFFFF },
    { 11, 0xFFFFFFFF },
    { 12, 0xFFFFFFFF },
};
c_cui_long_property_enum_table g_player_status_bitmap_frame_enum_table(g_player_status_bitmap_frame_enum_entries, NUMBEROF(g_player_status_bitmap_frame_enum_entries));

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_ar_controller_enum;
typedef c_enum<c_active_roster_list_data_component::c_item::e_type, char, c_active_roster_list_data_component::c_item::_type_header, c_active_roster_list_data_component::c_item::k_type_count> t_ar_item_type_enum;
typedef c_enum<c_active_roster_list_data_component::c_section_header::e_type, char, c_active_roster_list_data_component::c_section_header::_type_squad, c_active_roster_list_data_component::c_section_header::k_type_count> t_ar_section_header_type_enum;
typedef c_enum<c_active_roster_list_data_component::c_header::e_type, char, c_active_roster_list_data_component::c_header::_type_local_squad, c_active_roster_list_data_component::c_header::k_type_count> t_ar_header_type_enum;
typedef c_enum<e_network_game_privacy, char, _network_game_privacy_open, k_network_game_privacy_count> t_ar_privacy_enum;
typedef c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> t_ar_gui_game_mode_enum;
typedef c_enum<e_session_game_mode, unsigned char, 0, 5> t_ar_session_game_mode_enum;
typedef c_enum<c_active_roster_list_data_component::c_player::e_player_configuration_status, char, c_active_roster_list_data_component::c_player::_player_configuration_status_none, c_active_roster_list_data_component::c_player::k_player_configuration_status_count> t_ar_player_config_status_enum;
typedef c_enum<e_user_interface_voice_state, char, _user_interface_voice_state_none, k_user_interface_voice_state_count> t_ar_voice_state_enum;
typedef c_enum<c_active_roster_list_data_component::e_player_status_bitmap_frame, char, c_active_roster_list_data_component::_player_status_bitmap_frame_none, c_active_roster_list_data_component::k_player_status_bitmap_frame_count> t_ar_player_status_bitmap_frame_enum;
typedef c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> t_ar_model_choice_enum;
typedef c_enum<e_player_grade, char, k_player_grade_none, 21> t_ar_player_grade_enum;
typedef c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> t_ar_player_sub_grade_enum;

static s_cui_object_property_table_entry g_active_roster_list_data_property_entries[] =
{
    {
        { 0x000E017E, _cui_property_type_long, k_cui_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_list_data_component, t_ar_controller_enum, &c_active_roster_list_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_active_roster_list_data_component, t_ar_controller_enum, &c_active_roster_list_data_component::set_controller_index>,
    },
    {
        { 0x000E05B6, _cui_property_type_bool, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_show_teams>,
        cui_set_scalar_property_by_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::set_show_teams>,
    },
    {
        { 0x000E0629, _cui_property_type_long, k_cui_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_team_switch_duration>,
        cui_set_scalar_property_by_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::set_team_switch_duration>,
    },
    {
        { 0x000E03A4, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_join_target_item_index>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E03A1, _cui_property_type_long, k_cui_property_flag_read_only, &g_item_type_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_item_type_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_item_type>,
        NULL,
    },
    {
        { 0x000E058C, _cui_property_type_long, k_cui_property_flag_read_only, &g_section_header_type_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_section_header_type_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_section_header_type>,
        NULL,
    },
    {
        { 0x000E02C4, _cui_property_type_long, k_cui_property_flag_read_only, &g_header_type_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_header_type_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_type>,
        NULL,
    },
    {
        { 0x000E02AA, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_header_network_compatible>,
        NULL,
    },
    {
        { 0x000E02A5, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_header_joinable>,
        NULL,
    },
    {
        { 0x000E02B0, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_player_counts_valid>,
        NULL,
    },
    {
        { 0x000E02B9, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_header_squad_status_valid>,
        NULL,
    },
    {
        { 0x000E02C3, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, unsigned long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_title_id>,
        NULL,
    },
    {
        { 0x000E02B2, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, wchar_t const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_presence_text>,
        NULL,
    },
    {
        { 0x000E02B3, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_header_presence_text_id_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, c_cui_string_id, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_presence_text_id>,
        NULL,
    },
    {
        { 0x000E02AF, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_player_count>,
        NULL,
    },
    {
        { 0x000E02A9, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_max_player_count>,
        NULL,
    },
    {
        { 0x000E02AB, _cui_property_type_long, k_cui_property_flag_read_only, &g_network_game_privacy_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_privacy_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_network_game_privacy>,
        NULL,
    },
    {
        { 0x000E02A2, _cui_property_type_long, k_cui_property_flag_read_only, &g_gui_game_mode_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_gui_game_mode_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_gui_game_mode>,
        NULL,
    },
    {
        { 0x000E02A6, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_map_id>,
        NULL,
    },
    {
        { 0x000E02A7, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, wchar_t const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_map_name>,
        NULL,
    },
    {
        { 0x000E02A3, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_has_teams>,
        NULL,
    },
    {
        { 0x000E02B6, _cui_property_type_long, k_cui_property_flag_read_only, &g_session_game_mode_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_session_game_mode_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_session_game_mode>,
        NULL,
    },
    {
        { 0x000E02BA, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_header_system_link_available_squad_index>,
        NULL,
    },
    {
        { 0x000E04F4, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_system_link_available_squad_index>,
        NULL,
    },
    {
        { 0x000E04D0, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_network_active_roster_absolute_index>,
        NULL,
    },
    {
        { 0x000E04FB, _cui_property_type_long, k_cui_property_flag_read_only, &g_header_type_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_header_type_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_type>,
        NULL,
    },
    {
        { 0x000E0503, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_xbox_live>,
        NULL,
    },
    {
        { 0x000E04EA, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_slot>,
        NULL,
    },
    {
        { 0x000E04B5, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_appearance_valid>,
        NULL,
    },
    {
        { 0x000E0485, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_appearance_valid>,
        NULL,
    },
    {
        { 0x000E049F, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_configuration_valid>,
        NULL,
    },
    {
        { 0x000E049E, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_configuration_status_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_player_config_status_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_configuration_status>,
        NULL,
    },
    {
        { 0x000E0502, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_warning>,
        NULL,
    },
    {
        { 0x000E04A9, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_error>,
        NULL,
    },
    {
        { 0x000E04B9, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_join_target>,
        NULL,
    },
    {
        { 0x000E04BA, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_joinable>,
        NULL,
    },
    {
        { 0x000E04A1, _cui_property_type_long, k_cui_property_flag_read_only, &g_controller_index_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_controller_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_controller_index>,
        NULL,
    },
    {
        { 0x000E0501, _cui_property_type_long, k_cui_property_flag_read_only, &g_user_interface_voice_state_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_voice_state_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_voice_state>,
        NULL,
    },
    {
        { 0x000E04EF, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_status_bitmap_frame_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_player_status_bitmap_frame_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_status_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, wchar_t const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_name>,
        NULL,
    },
    {
        { 0x000E04F3, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_switching_teams>,
        NULL,
    },
    {
        { 0x000E04F7, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, wchar_t const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_team_name>,
        NULL,
    },
    {
        { 0x000E0493, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E0494, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04F6, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04F8, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E0495, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_bitmap_tint_color>,
        NULL,
    },
    {
        { 0x000E04FA, _cui_property_type_argb_color, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, argb_color, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_text_tint_color>,
        NULL,
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, s_player_identifier, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_identifier>,
        NULL,
    },
    {
        { 0x000E04E4, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, wchar_t const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_service_tag>,
        NULL,
    },
    {
        { 0x000E04A8, _cui_property_type_emblem_info, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, s_emblem_info, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_emblem_info>,
        NULL,
    },
    {
        { 0x000E04BE, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_model_choice_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_model_choice_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_model_choice>,
        NULL,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, s_player_configuration const *, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { 0x000E04B1, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_grade_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_player_grade_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_grade>,
        NULL,
    },
    {
        { 0x000E04F2, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_sub_grade_enum_table },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, t_ar_player_sub_grade_enum, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_sub_grade>,
        NULL,
    },
    {
        { 0x000E04DD, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_registered_bungienet_user>,
        NULL,
    },
    {
        { 0x000E0496, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_bungie_pro_member>,
        NULL,
    },
    {
        { 0x000E0497, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_bungie_staff>,
        NULL,
    },
    {
        { 0x000E048F, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_background_bitmap_frame>,
        NULL,
    },
    {
        { 0x000E0498, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_bungienet_user_community0>,
        NULL,
    },
    {
        { 0x000E0499, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_bungienet_user_community1>,
        NULL,
    },
    {
        { 0x000E049A, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_bungienet_user_community2>,
        NULL,
    },
    {
        { 0x000E048E, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_arena_unavailable>,
        NULL,
    },
    {
        { 0x000E048B, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_arena_statistics_available>,
        NULL,
    },
    {
        { 0x000E048D, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_arena_tier_available>,
        NULL,
    },
    {
        { 0x000E0489, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_arena_day_rating_progress_available>,
        NULL,
    },
    {
        { 0x000E0487, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::is_player_arena_day_rating_available>,
        NULL,
    },
    {
        { 0x000E048C, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_arena_tier>,
        NULL,
    },
    {
        { 0x000E0488, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_arena_day_rating_progress>,
        NULL,
    },
    {
        { 0x000E048A, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_arena_day_rating_progress_max>,
        NULL,
    },
    {
        { 0x000E0486, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, long, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_arena_day_rating>,
        NULL,
    },
    {
        { 0x000E04DB, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_recent_grade_advancement>,
        NULL,
    },
    {
        { 0x000E04DC, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_active_roster_list_data_component, &c_active_roster_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_active_roster_list_data_component, bool, &c_active_roster_list_data_component::get_item_count, &c_active_roster_list_data_component::get_player_recent_sub_grade_advancement>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_active_roster_list_data_component>::g_instance(
    g_active_roster_list_data_property_entries,
    NUMBEROF(g_active_roster_list_data_property_entries));

/* ---------- public code */

// Keep clean helper definitions for cui_color_preset wrappers
bool cui_color_preset_get_player_bitmap_tint(long color_index, argb_color * out_color)
{
    s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
    return cui_color_preset_get_player_bitmap_tint(globals, color_index, out_color);
}

bool cui_color_preset_get_player_text_tint(long color_index, argb_color * out_color)
{
    s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
    return cui_color_preset_get_player_text_tint(globals, color_index, out_color);
}

bool cui_color_preset_get_team_bitmap_tint(c_game_variant const * variant, long team_index, argb_color * out_color)
{
    s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
    return cui_color_preset_get_team_bitmap_tint(variant, globals, team_index, out_color);
}

bool cui_color_preset_get_team_text_tint(c_game_variant const * variant, long team_index, argb_color * out_color)
{
    s_user_interface_shared_globals const * globals = user_interface_shared_tag_globals_try_and_get();
    return cui_color_preset_get_team_text_tint(variant, globals, team_index, out_color);
}

long get_bungienet_user_background_bitmap_frame(
    c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> bungienet_user_flags)
{
    long frame = (static_cast<long>(bungienet_user_flags.get_unsafe()) >> 12) & 0xF;
    if (frame == 3 && !bungienet_user_flags.test(_bungienet_user_staff_bit))
    {
        frame = NONE;
    }
    return frame;
}

s_squad_player_sort_data::s_squad_player_sort_data(bool show_teams_value) :
    leader_team(_multiplayer_team_none),
    show_teams(show_teams_value)
{
    memset(&leader_identifier, 0, sizeof(leader_identifier));
}

c_active_roster_list_data_component::c_section_header::c_section_header(e_type type) :
    m_type(type)
{
}

c_active_roster_list_data_component::c_session_details::c_session_details(void) :
    m_player_count(NONE),
    m_max_player_count(NONE),
    m_activity(k_gui_game_mode_none),
    m_privacy(_network_game_privacy_closed),
    m_map_id(static_cast<e_map_id>(NONE)),
    m_has_teams(false),
    m_session_game_mode(_session_game_mode_none)
{
}

c_active_roster_list_data_component::c_session_details::c_session_details(long player_count, long max_player_count, e_gui_game_mode activity) :
    m_player_count(player_count),
    m_max_player_count(max_player_count),
    m_activity(activity),
    m_privacy(_network_game_privacy_closed),
    m_map_id(static_cast<e_map_id>(NONE)),
    m_has_teams(false),
    m_session_game_mode(_session_game_mode_pregame)
{
}

c_active_roster_list_data_component::c_session_details::c_session_details(s_network_session_status_data const & status_data) :
    m_player_count(*reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(&status_data) + 102) +
                   *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(&status_data) + 100)),
    m_max_player_count(*reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(&status_data) + 94)),
    m_activity(*reinterpret_cast<c_enum_no_init<e_gui_game_mode, char, -1, 7> const *>(reinterpret_cast<unsigned char const *>(&status_data) + 31)),
    m_privacy(status_data.game_details.privacy_mode.get_game_privacy()),
    m_map_id(status_data.game_details.game_data.map_id),
    m_has_teams(status_data.game_details.game_data.has_teams),
    m_session_game_mode(*reinterpret_cast<c_enum_no_init<e_session_game_mode, unsigned char, 0, 5> const *>(reinterpret_cast<unsigned char const *>(&status_data) + 33))
{
    update_map_name();
}

void c_active_roster_list_data_component::c_session_details::update_from_network_squad_status_data(s_network_session_status_data const * network_squad_satus_data)
{
    assert_decomp(network_squad_satus_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1387);
    m_player_count = *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(network_squad_satus_data) + 102) +
                     *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(network_squad_satus_data) + 100);
    m_max_player_count = *reinterpret_cast<short const *>(reinterpret_cast<unsigned char const *>(network_squad_satus_data) + 94);
    m_activity = *reinterpret_cast<c_enum_no_init<e_gui_game_mode, char, -1, 7> const *>(reinterpret_cast<unsigned char const *>(network_squad_satus_data) + 31);
    m_privacy = network_squad_satus_data->game_details.privacy_mode.get_game_privacy();
    m_map_id = network_squad_satus_data->game_details.game_data.map_id;
    m_has_teams = network_squad_satus_data->game_details.game_data.has_teams;
    m_session_game_mode = *reinterpret_cast<c_enum_no_init<e_session_game_mode, unsigned char, 0, 5> const *>(reinterpret_cast<unsigned char const *>(network_squad_satus_data) + 33);
    update_map_name();
}

void c_active_roster_list_data_component::c_session_details::update_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data)
{
    assert_decomp(lsp_presence_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1406);
    m_player_count = lsp_presence_data->public_player_count + lsp_presence_data->private_player_count;
    if (m_player_count == 0)
    {
        m_player_count = NONE;
    }
    m_max_player_count = (lsp_presence_data->max_player_count == 0) ? NONE : static_cast<long>(lsp_presence_data->max_player_count);
    m_activity = (lsp_presence_data->activity >= 0 && lsp_presence_data->activity < k_gui_game_mode_count) ? lsp_presence_data->activity : k_gui_game_mode_none;
    m_privacy = lsp_presence_data->privacy_mode.get_game_privacy();
    m_map_id = lsp_presence_data->map_id;
    m_has_teams = lsp_presence_data->has_teams;
    m_session_game_mode = lsp_presence_data->session_game_mode;
    update_map_name();
}

void c_active_roster_list_data_component::c_session_details::update_slot_counts_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data)
{
    assert_decomp(lsp_presence_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1436);
    m_player_count += lsp_presence_data->private_player_count;
    if (m_player_count == 0)
    {
        m_player_count = NONE;
    }
}

void c_active_roster_list_data_component::c_session_details::update_map_name(void)
{
    if (m_map_id != static_cast<e_map_id>(NONE))
    {
        s_level_datum level_datum;
        if (levels_try_and_get_campaign_map(m_map_id, &level_datum) ||
            levels_try_and_get_multiplayer_map(m_map_id, &level_datum) ||
            levels_try_and_get_firefight_map(m_map_id, &level_datum))
        {
            m_map_name.set(level_datum.name);
        }
    }
}

c_active_roster_list_data_component::c_live_presence::c_live_presence(void)
{
    m_data.title_id = 0;
    memset(&m_data.session_id, 0, sizeof(m_data.session_id));
    memset(m_data.presence, 0, sizeof(m_data.presence));
}

c_active_roster_list_data_component::c_live_presence::c_live_presence(unsigned long title_id)
{
    m_data.title_id = title_id;
    memset(&m_data.session_id, 0, sizeof(m_data.session_id));
    memset(m_data.presence, 0, sizeof(m_data.presence));
}

c_active_roster_list_data_component::c_live_presence::c_live_presence(s_network_active_roster_player_live_presence const & live_presence)
{
    m_data = live_presence;
}

c_active_roster_list_data_component::c_header::c_header(e_type type, long player_count, long max_player_count, e_gui_game_mode activity) :
    m_type(type),
    m_flags((1 << _flag_in_game_bit) | (1 << _flag_session_details_valid_bit)),
    m_live_presence(k_halo_reach_title_id),
    m_session_details(player_count, max_player_count, activity),
    m_first_player(NULL),
    m_displayed_player_count(0)
{
    m_system_link_available_squad_index = NONE;
}

c_active_roster_list_data_component::c_header::c_header(e_type type, s_network_active_roster_player const & network_active_roster_player, bool is_join_target) :
    m_type(type),
    m_flags(),
    m_live_presence(network_active_roster_player.live_presence),
    m_session_details(),
    m_first_player(NULL),
    m_displayed_player_count(0)
{
    assert_decomp(network_active_roster_player.flags.test(_network_active_roster_player_live_presence_valid_bit), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1504);
    bool joinable = network_active_roster_player.flags.test(_network_active_roster_player_joinable_bit);
    m_flags.set(_flag_in_game_bit,
        reinterpret_cast<c_flags_no_init<e_network_active_roster_player_live_state_flags, unsigned long, k_network_active_roster_player_live_state_flags_count> const *>(
            reinterpret_cast<unsigned char const *>(&network_active_roster_player) + 192)->test(_network_active_roster_player_live_state_online_bit));
    m_flags.set(_flag_joinable_bit, joinable);
    m_system_link_available_squad_index = network_active_roster_player.absolute_player_index;
}

c_active_roster_list_data_component::c_header::c_header(s_network_session_status_data const & network_squad_status_data, long system_link_available_squad_index) :
    m_type(_type_system_link_squad),
    m_flags((1 << _flag_in_game_bit) | (1 << _flag_session_details_valid_bit)),
    m_live_presence(k_halo_reach_title_id),
    m_session_details(network_squad_status_data),
    m_first_player(NULL),
    m_displayed_player_count(0)
{
    m_flags.set(_flag_network_compatible_bit, user_interface_networking_build_is_compatible(
        reinterpret_cast<long const *>(&network_squad_status_data)[1],
        reinterpret_cast<long const *>(&network_squad_status_data)[2],
        reinterpret_cast<long const *>(&network_squad_status_data)[3]));
    m_flags.set(_flag_joinable_bit, user_interface_remote_squad_is_joinable(&network_squad_status_data));
    m_system_link_available_squad_index = system_link_available_squad_index;
}

void c_active_roster_list_data_component::c_header::update_from_network_squad_status_data(s_network_session_status_data const * network_squad_status_data)
{
    assert_decomp(network_squad_status_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1538);
    m_flags.set(_flag_network_compatible_bit, user_interface_networking_build_is_compatible(
        reinterpret_cast<long const *>(network_squad_status_data)[1],
        reinterpret_cast<long const *>(network_squad_status_data)[2],
        reinterpret_cast<long const *>(network_squad_status_data)[3]));
    m_flags.set(_flag_session_details_valid_bit, true);
    m_session_details.update_from_network_squad_status_data(network_squad_status_data);
}

void c_active_roster_list_data_component::c_header::update_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data)
{
    assert_decomp(lsp_presence_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1552);
    m_flags.set(_flag_session_details_valid_bit, true);
    m_session_details.update_from_lsp_presence_data(lsp_presence_data);
}

void c_active_roster_list_data_component::c_header::update_slot_counts_from_lsp_presence_data(s_lsp_presence_player_query_player_response_data const * lsp_presence_data)
{
    assert_decomp(lsp_presence_data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1562);
    m_session_details.update_slot_counts_from_lsp_presence_data(lsp_presence_data);
}

c_active_roster_list_data_component::c_player::c_player(c_header * header, e_controller_index controller_index) :
    m_header(header),
    m_flags(1 << _flag_slot_bit),
    m_controller_index(controller_index),
    m_voice_state(_user_interface_voice_state_none),
    m_player_configuration_status(static_cast<e_player_configuration_status>(NONE))
{
    assert_decomp(m_header, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1579);
    m_network_active_roster_absolute_player_index = NONE;
}

c_active_roster_list_data_component::c_player::c_player(c_header * header, s_network_session_status_data_player const & player_data) :
    m_header(header),
    m_flags((1 << _flag_identifier_valid_bit) | (1 << _flag_appearance_valid_bit) | (1 << _flag_configuration_valid_bit) | 3),
    m_controller_index(k_no_controller),
    m_voice_state(_user_interface_voice_state_none),
    m_player_configuration_status(_player_configuration_status_full),
    m_identifier(player_data.player_identifier),
    m_configuration(*reinterpret_cast<s_player_configuration const *>(reinterpret_cast<unsigned char const *>(&player_data) + 16))
{
    assert_decomp(m_header, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1601);
    m_flags.set(_flag_joinable_system_link_bit, header->is_joinable());
    m_network_active_roster_absolute_player_index = NONE;
}

c_active_roster_list_data_component::c_player::c_player(
    c_header * header,
    e_user_interface_voice_state voice_state,
    s_network_active_roster_player const & network_active_roster_player,
    s_network_session_status_data_player const * squad_status_player) :
    m_header(header),
    m_flags(),
    m_controller_index(k_no_controller),
    m_voice_state(voice_state),
    m_player_configuration_status(static_cast<e_player_configuration_status>(NONE))
{
    assert_decomp(m_header, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1619);
    memset(&m_identifier, 0, sizeof(m_identifier));
    memset(&m_configuration, 0, sizeof(m_configuration));
    if (network_active_roster_player.flags.test(_network_active_roster_player_live_presence_valid_bit))
    {
        m_flags.set_unsafe(
            reinterpret_cast<c_flags_no_init<e_network_active_roster_player_live_state_flags, unsigned long, k_network_active_roster_player_live_state_flags_count> const *>(
                reinterpret_cast<unsigned char const *>(&network_active_roster_player) + 192)->get_unsafe());
    }
    m_flags.set(_flag_join_target_bit, network_active_roster_player.flags.test(_network_active_roster_player_join_target_bit));
    m_flags.set(_flag_joinable_bit, network_active_roster_player.flags.test(_network_active_roster_player_joinable_bit));
    if (squad_status_player != NULL)
    {
        m_flags.set(_flag_identifier_valid_bit, true);
        m_flags.set(_flag_appearance_valid_bit, true);
        m_flags.set(_flag_configuration_valid_bit, true);
        m_player_configuration_status = _player_configuration_status_full;
        m_identifier = squad_status_player->player_identifier;
        m_configuration = *reinterpret_cast<s_player_configuration const *>(reinterpret_cast<unsigned char const *>(squad_status_player) + 16);
    }
    else
    {
        if (network_active_roster_player.flags.test(_network_active_roster_player_lsp_presence_valid_bit))
        {
            s_lsp_presence_player_query_player_response_data const * lsp_presence_data =
                reinterpret_cast<s_lsp_presence_player_query_player_response_data const *>(
                    reinterpret_cast<unsigned char const *>(&network_active_roster_player) + 260);
            m_flags.set(_flag_appearance_valid_bit, true);
            m_player_configuration_status = network_active_roster_player.flags.test(_network_active_roster_player_squad_status_queried_bit) ?
                _player_configuration_status_querying :
                _player_configuration_status_none;
            utf8_string_to_wchar_string(
                reinterpret_cast<utf8 const *>(network_active_roster_player.gamertag.get_string()),
                m_configuration.host.name,
                16,
                NULL);
            m_configuration.client.player_xuid = lsp_presence_data->xuid;
            m_configuration.client.bungienet_user_flags = *reinterpret_cast<c_flags_no_init<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const *>(&lsp_presence_data->bungienet_user_flags);
            m_configuration.client.player_grade = *reinterpret_cast<c_enum<e_player_grade, char, -1, 21> const *>(&lsp_presence_data->player_grade);
            m_configuration.client.player_sub_grade = *reinterpret_cast<c_enum<e_player_sub_grade, char, -1, 5> const *>(&lsp_presence_data->player_sub_grade);
            m_configuration.client.appearance = *reinterpret_cast<s_player_appearance const *>(lsp_presence_data->appearance_data.get_elements());
            m_configuration.client.flags.set(_is_silver_or_gold_live_bit, true);
            m_configuration.client.flags.set(_is_online_enabled_bit, true);
        }
        else
        {
            m_player_configuration_status = network_active_roster_player.flags.test(_network_active_roster_player_squad_status_queried_bit) ?
                _player_configuration_status_querying :
                _player_configuration_status_none;
            utf8_string_to_wchar_string(
                reinterpret_cast<utf8 const *>(network_active_roster_player.gamertag.get_string()),
                m_configuration.host.name,
                16,
                NULL);
            m_configuration.client.player_xuid = network_active_roster_player.xuid;
            m_configuration.client.flags.set(_is_silver_or_gold_live_bit, true);
            m_configuration.client.flags.set(_is_online_enabled_bit, true);
        }
    }
    m_network_active_roster_absolute_player_index = network_active_roster_player.absolute_player_index;
}

c_active_roster_list_data_component::c_player::c_player(
    c_header * header,
    e_controller_index controller_index,
    e_user_interface_voice_state voice_state,
    s_player_identifier const * identifier,
    s_player_configuration const * configuration,
    e_multiplayer_team desired_team) :
    m_header(header),
    m_flags(3),
    m_controller_index(controller_index),
    m_voice_state(voice_state),
    m_player_configuration_status(static_cast<e_player_configuration_status>(NONE))
{
    assert_decomp(m_header, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1702);
    memset(&m_identifier, 0, sizeof(m_identifier));
    memset(&m_configuration, 0, sizeof(m_configuration));
    if (identifier != NULL)
    {
        m_flags.set(_flag_identifier_valid_bit, true);
        m_identifier = *identifier;
    }
    if (configuration != NULL)
    {
        m_flags.set(_flag_appearance_valid_bit, true);
        m_flags.set(_flag_configuration_valid_bit, true);
        m_player_configuration_status = _player_configuration_status_full;
        m_configuration = *configuration;
    }
    else
    {
        m_player_configuration_status = _player_configuration_status_none;
    }
    m_network_active_roster_absolute_player_index = static_cast<long>(desired_team);
}

long c_active_roster_list_data_component::c_player::get_background_bitmap_frame(void) const
{
    long frame = NONE;
    if (is_appearance_valid())
    {
        frame = get_bungienet_user_background_bitmap_frame(
            reinterpret_cast<c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const &>(
                m_configuration.client.bungienet_user_flags));
    }
    return frame;
}

void c_active_roster_list_data_component::c_player::get_base_bitmap_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1745);
    bool found = false;
    if (is_appearance_valid())
    {
        found = cui_color_preset_get_player_bitmap_tint(m_configuration.client.appearance.change_color_index[0], out_color);
    }
    if (!found)
    {
        *out_color = *global_real_argb_white;
    }
}

void c_active_roster_list_data_component::c_player::get_base_text_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1764);
    bool found = false;
    if (is_appearance_valid())
    {
        found = cui_color_preset_get_player_text_tint(m_configuration.client.appearance.change_color_index[0], out_color);
    }
    if (!found)
    {
        *out_color = *global_real_argb_white;
    }
}

void c_active_roster_list_data_component::c_player::get_team_bitmap_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1783);
    e_multiplayer_team desired_team = get_desired_team();
    if (desired_team == _multiplayer_team_none ||
        !cui_color_preset_get_team_bitmap_tint(user_interface_squad_get_game_variant(), get_desired_team(), out_color))
    {
        *out_color = *global_real_argb_white;
    }
}

void c_active_roster_list_data_component::c_player::get_team_text_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1797);
    e_multiplayer_team desired_team = get_desired_team();
    if (desired_team == _multiplayer_team_none ||
        !cui_color_preset_get_team_text_tint(user_interface_squad_get_game_variant(), get_desired_team(), out_color))
    {
        *out_color = *global_real_argb_white;
    }
}

e_multiplayer_team c_active_roster_list_data_component::c_player::get_team(void) const
{
    e_multiplayer_team result;
    if (is_configuration_valid() && is_team_valid())
    {
        result = m_configuration.host.team_index;
    }
    else
    {
        result = _multiplayer_team_none;
    }
    return result;
}

e_multiplayer_team c_active_roster_list_data_component::c_player::get_desired_team(void) const
{
    e_multiplayer_team team = get_team();
    if (m_header->get_type() == c_header::_type_local_squad && !is_join_target())
    {
        team = static_cast<e_multiplayer_team>(m_network_active_roster_absolute_player_index);
    }
    return team;
}

void c_active_roster_list_data_component::c_player::get_bitmap_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1811);
    if (is_team_valid() && m_header->get_type() == c_header::_type_local_squad)
    {
        get_team_bitmap_tint_color(out_color);
    }
    else
    {
        get_base_bitmap_tint_color(out_color);
    }
}

void c_active_roster_list_data_component::c_player::get_text_tint_color(argb_color * out_color) const
{
    assert_decomp(out_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1827);
    if (is_team_valid())
    {
        get_team_text_tint_color(out_color);
    }
    else
    {
        get_base_text_tint_color(out_color);
    }
}

bool c_active_roster_list_data_component::c_player::is_joinable(void) const
{
    bool is_allowed;
    c_header const * group_header = get_header();
    if (group_header->get_type() == c_header::_type_system_link_squad)
    {
        is_allowed = m_flags.test(_flag_joinable_system_link_bit);
    }
    else
    {
        is_allowed = m_flags.test(_flag_joinable_bit);
    }
    return is_allowed;
}

long c_active_roster_list_data_component::c_player::get_network_active_roster_absolute_player_index(void) const
{
    c_header::e_type section_type = get_header()->get_type();
    long ret = NONE;
    if (section_type == c_header::_type_live_friends || section_type == c_header::_type_live_party || is_join_target())
    {
        ret = m_network_active_roster_absolute_player_index;
    }
    return ret;
}

c_active_roster_list_data_component::c_item::c_item(void) :
    m_type(_type_separator),
    m_header(NULL)
{
}

c_active_roster_list_data_component::c_item::c_item(c_header const * header) :
    m_type(_type_header),
    m_header(header)
{
}

c_active_roster_list_data_component::c_item::c_item(c_player const * player) :
    m_type(_type_player),
    m_player(player)
{
}

c_active_roster_list_data_component::c_item::c_item(c_section_header const * section_header) :
    m_type(_type_section_header),
    m_section_header(section_header)
{
}

c_active_roster_list_data_component::c_active_roster_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_active_roster_list_data_component>::get(),
        c_cui_class_property_table<c_active_roster_list_data_component>::get_instance()),
    m_last_ui_game_mode(k_gui_game_mode_none),
    m_last_session_class(_network_session_class_system_link),
    m_controller_index(static_cast<e_controller_index>(0xFF)),
    m_show_teams(false),
    m_team_switch_requestor(k_default_team_switch_duration),
    m_section_headers(),
    m_headers(),
    m_players(),
    m_items(),
    m_join_target_item_index(NONE),
    m_live_party_xuids(),
    m_team_names(),
    m_squad_xuids(),
    m_squad_player_identifiers()
{
}

c_active_roster_list_data_component::c_active_roster_list_data_component(c_active_roster_list_data_component const & other) :
    c_cui_object_component(other),
    m_last_ui_game_mode(other.m_last_ui_game_mode),
    m_last_session_class(other.m_last_session_class),
    m_controller_index(other.m_controller_index),
    m_show_teams(other.m_show_teams),
    m_team_switch_requestor(other.m_team_switch_requestor),
    m_section_headers(other.m_section_headers),
    m_headers(other.m_headers),
    m_players(other.m_players),
    m_items(other.m_items),
    m_join_target_item_index(other.m_join_target_item_index),
    m_live_party_xuids(other.m_live_party_xuids),
    m_team_names(other.m_team_names),
    m_squad_xuids(other.m_squad_xuids),
    m_squad_player_identifiers(other.m_squad_player_identifiers)
{
}

c_active_roster_list_data_component::~c_active_roster_list_data_component(void)
{
    if (m_last_session_class == _network_session_class_2)
    {
        shutdown_network_search();
    }
}

e_multiplayer_team c_active_roster_list_data_component::get_controller_desired_team(e_controller_index controller_index) const
{
    assert_decomp(VALID_CONTROLLER(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1867);
    e_multiplayer_team result = _multiplayer_team_none;
    if (m_team_switch_requestor.is_request_valid(controller_index))
    {
        result = m_team_switch_requestor.get_requested_team(controller_index);
    }
    else
    {
        for (c_player const * player = m_players.begin(); player != m_players.end(); ++player)
        {
            if (player->get_header()->get_type() == c_header::_type_local_squad &&
                player->get_controller_index() == controller_index)
            {
                result = player->get_team();
                break;
            }
        }
    }
    return result;
}

long c_active_roster_list_data_component::get_item_count(void) const
{
    return static_cast<long>(m_items.size());
}

c_active_roster_list_data_component::c_item const * c_active_roster_list_data_component::get_item(long item_index) const
{
    return (item_index >= 0 && item_index < get_item_count()) ? &m_items[static_cast<unsigned int>(item_index)] : NULL;
}

c_active_roster_list_data_component::c_section_header const * c_active_roster_list_data_component::get_section_header(long item_index) const
{
    return (item_index >= 0 && item_index < get_item_count()) ? m_items[static_cast<unsigned int>(item_index)].get_section_header() : NULL;
}

c_active_roster_list_data_component::c_header const * c_active_roster_list_data_component::get_header(long item_index) const
{
    return (item_index >= 0 && item_index < get_item_count()) ? m_items[static_cast<unsigned int>(item_index)].get_header() : NULL;
}

c_active_roster_list_data_component::c_player const * c_active_roster_list_data_component::get_player(long item_index) const
{
    return (item_index >= 0 && item_index < get_item_count()) ? m_items[static_cast<unsigned int>(item_index)].get_player() : NULL;
}

void c_active_roster_list_data_component::set_item_detail_level(long item_index, e_active_roster_player_detail_level detail_level)
{
    c_item const * item = get_item(item_index);
    c_header const * header = NULL;
    c_player const * player = NULL;
    if (item->get_type() == c_item::_type_player)
    {
        player = item->get_player();
        assert_decomp(player != NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1904);
        header = player->get_header();
    }
    else if (item->get_type() == c_item::_type_header)
    {
        header = item->get_header();
        assert_decomp(header != NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1910);
        player = header->get_first_player();
    }
    if (header != NULL && player != NULL)
    {
        c_header::e_type type = header->get_type();
        if (type == c_header::_type_live_friends || type == c_header::_type_live_party)
        {
            network_active_roster_set_player_detail_level(player->get_network_active_roster_absolute_player_index(), detail_level);
        }
    }
}

bool c_active_roster_list_data_component::get_header_presence_text_id(long item_index, c_cui_string_id * out_presence_text_id) const
{
    assert_decomp(out_presence_text_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1931);
    c_header const * header = get_header(item_index);
    bool result = false;
    if (header != NULL)
    {
        c_header::e_type type = header->get_type();
        if (type == c_header::_type_local_squad)
        {
            *out_presence_text_id = 0x00080092;
        }
        else if (header->get_session_details_valid())
        {
            *out_presence_text_id = 0x00080093;
        }
        else if (ustrnlen(header->get_presence(), 64) != 0)
        {
            *out_presence_text_id = 0x00080094;
        }
        else
        {
            *out_presence_text_id = 0x00080096;
        }
        result = true;
    }
    return result;
}

bool c_active_roster_list_data_component::get_player_status_bitmap_frame(
    long item_index,
    c_enum<e_player_status_bitmap_frame, char, _player_status_bitmap_frame_none, k_player_status_bitmap_frame_count> * out_bitmap_frame) const
{
    assert_decomp(out_bitmap_frame, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 1967);
    c_player const * player = get_player(item_index);
    bool result = false;
    if (player != NULL)
    {
        e_user_interface_voice_state voice_state = player->get_voice_state();
        e_controller_index controller_index = player->get_controller_index();
        if (voice_state == _user_interface_voice_state_speaking)
        {
            *out_bitmap_frame = _player_status_bitmap_frame_voice_speaking;
        }
        else if (voice_state == _user_interface_voice_state_away_in_private_chat)
        {
            *out_bitmap_frame = _player_status_bitmap_frame_voice_away_in_private_chat;
        }
        else if (controller_index != k_no_controller)
        {
            *out_bitmap_frame = static_cast<e_player_status_bitmap_frame>(controller_index);
        }
        else if (voice_state == _user_interface_voice_state_quiet)
        {
            *out_bitmap_frame = _player_status_bitmap_frame_voice_quiet;
        }
        else if (voice_state == _user_interface_voice_state_muted)
        {
            *out_bitmap_frame = _player_status_bitmap_frame_voice_muted;
        }
        else if (player->get_has_rejected_invite())
        {
            *out_bitmap_frame = _player_status_bitmap_frame_invite_rejected;
        }
        else if (player->get_has_sent_invite())
        {
            *out_bitmap_frame = _player_status_bitmap_frame_invite_sent;
        }
        else if (player->is_joinable())
        {
            *out_bitmap_frame = _player_status_bitmap_frame_joinable;
        }
        else if (player->is_online_away())
        {
            *out_bitmap_frame = _player_status_bitmap_frame_online_away;
        }
        else if (player->is_online_busy())
        {
            *out_bitmap_frame = _player_status_bitmap_frame_online_busy;
        }
        else
        {
            *out_bitmap_frame = _player_status_bitmap_frame_none;
        }
        result = true;
    }
    return result;
}

bool c_active_roster_list_data_component::is_player_switching_teams(long item_index, bool * out_player_switching_teams) const
{
    assert_decomp(out_player_switching_teams, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 2031);
    c_player const * player = get_player(item_index);
    bool result = false;
    if (player != NULL)
    {
        e_controller_index controller_index = player->get_controller_index();
        *out_player_switching_teams =
            player->get_header()->get_type() == c_header::_type_local_squad &&
            VALID_CONTROLLER(controller_index) &&
            m_team_switch_requestor.is_controller_switching_teams(controller_index);
        result = true;
    }
    return result;
}

wchar_t const * c_active_roster_list_data_component::get_player_team_name(long item_index) const
{
    c_player const * player = get_player(item_index);
    wchar_t const * out_name = NULL;
    if (player != NULL)
    {
        m_team_names.get(player->get_desired_team(), &out_name);
    }
    return out_name;
}

void c_active_roster_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        m_team_switch_requestor.update();
        m_team_names.update(user_interface_squad_get_game_variant());
        clear_items();
        update_items(update_context);
    }
}

void c_active_roster_list_data_component::clear_items(void)
{
    m_section_headers.clear();
    m_headers.clear();
    m_players.clear();
    m_items.clear();
}

void c_active_roster_list_data_component::initialize_network_search(void)
{
    user_interface_available_squads_initialize(k_any_controller, 0);
}

void c_active_roster_list_data_component::shutdown_network_search(void)
{
    user_interface_available_squads_dispose();
}

void c_active_roster_list_data_component::update_network_active_roster_mode(e_controller_index controller_index, e_network_active_roster_mode mode)
{
    if (network_life_cycle_in_matchmaking())
    {
        network_active_roster_set_mode(k_no_controller, _network_active_roster_mode_none);
        return;
    }

    bool controller_valid = false;
    bool connected_to_live = online_is_connected_to_live();
    bool mode_valid = (mode != _network_active_roster_mode_none);
    if (connected_to_live && VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_live() && !controller->is_guest())
        {
            controller_valid = true;
        }
    }

    if (!controller_valid)
    {
        controller_index = k_no_controller;
        if (connected_to_live)
        {
            for (e_controller_index candidate = first_controller(); candidate != k_no_controller; candidate = next_controller(candidate))
            {
                c_controller_interface * controller = controller_get(candidate);
                if (controller->is_signed_in_to_live() && !controller->is_guest())
                {
                    controller_index = candidate;
                    break;
                }
            }
        }
    }

    if (!mode_valid)
    {
        mode = _network_active_roster_mode_friends;
    }

    if (!controller_valid || !mode_valid)
    {
        network_active_roster_set_mode(controller_index, mode);
    }
}

void c_active_roster_list_data_component::update_items(c_cui_update_context * update_context)
{
    if (user_interface_squad_exists())
    {
        m_last_ui_game_mode = user_interface_squad_get_ui_game_mode();
    }

    e_network_session_class net_class = user_interface_squad_get_session_class();
    if (net_class != m_last_session_class && net_class != _network_session_class_offline)
    {
        if (m_last_session_class == _network_session_class_2)
        {
            shutdown_network_search();
        }
        else if (m_last_session_class == _network_session_class_xbox_live)
        {
            network_active_roster_set_mode(k_no_controller, _network_active_roster_mode_none);
        }
        if (net_class == _network_session_class_2)
        {
            initialize_network_search();
        }
        m_last_session_class = net_class;
    }

    e_network_active_roster_mode mode = _network_active_roster_mode_none;
    m_live_party_xuids.clear();
    if (net_class == _network_session_class_xbox_live)
    {
        e_controller_index controller_index = k_no_controller;
        network_active_roster_get_mode(&controller_index, &mode);
        update_network_active_roster_mode(controller_index, mode);
        long player_count = 0;
        network_active_roster_get_player_count(&player_count);
        if (player_count > 0)
        {
            build_live_party_xuid_set(&m_live_party_xuids);
        }
    }

    add_squad_items(update_context);
    c_player * other_players_begin = m_players.end();
    if (net_class == _network_session_class_2)
    {
        add_system_link_items(update_context);
    }
    else if (net_class == _network_session_class_xbox_live)
    {
        add_network_active_roster_items(update_context, mode);
    }

    c_player * other_players_end = m_players.end();
    unsigned int total_players = other_players_end - other_players_begin;
    if (total_players > 1)
    {
        qsort_elements(other_players_begin, total_players, sizeof(c_player), compare_players_sort, NULL);
    }
    finalize_items(update_context);
}

bool c_active_roster_list_data_component::compare_squad_players_sort(void const * player_a_ptr, void const * player_b_ptr, void const * context)
{
    c_player const * left_player = static_cast<c_player const *>(player_a_ptr);
    c_player const * record_b = static_cast<c_player const *>(player_b_ptr);
    s_squad_player_sort_data const * criteria = static_cast<s_squad_player_sort_data const *>(context);

    long value = static_cast<long>(record_b->is_join_target()) - static_cast<long>(left_player->is_join_target());
    if (value == 0)
    {
        if (criteria->show_teams)
        {
            e_multiplayer_team first_team = left_player->get_team();
            e_multiplayer_team second_team = record_b->get_team();
            bool on_leader_team_a = (first_team == criteria->leader_team);
            bool b_is_leader_team = (second_team == criteria->leader_team);
            value = static_cast<long>(b_is_leader_team) - static_cast<long>(on_leader_team_a);
            if (value == 0 && !on_leader_team_a)
            {
                value = static_cast<long>(first_team) - static_cast<long>(second_team);
            }
        }
        if (value == 0)
        {
            bool first_is_leader = player_identifier_compare(left_player->get_identifier(), &criteria->leader_identifier);
            bool b_is_leader = player_identifier_compare(record_b->get_identifier(), &criteria->leader_identifier);
            value = static_cast<long>(b_is_leader) - static_cast<long>(first_is_leader);
            if (value == 0 && !first_is_leader)
            {
                e_controller_index ctrl_a = left_player->get_controller_index();
                e_controller_index ctrl_b = record_b->get_controller_index();
                bool left_player_is_local = (ctrl_a != k_no_controller);
                bool right_player_is_local = (ctrl_b != k_no_controller);
                value = static_cast<long>(right_player_is_local) - static_cast<long>(left_player_is_local);
                if (value == 0)
                {
                    if (left_player_is_local)
                    {
                        value = static_cast<long>(ctrl_a) - static_cast<long>(ctrl_b);
                    }
                    else
                    {
                        value = ustrnicmp(left_player->get_name(), record_b->get_name(), 16);
                    }
                }
            }
        }
    }
    return value > 0;
}

void c_active_roster_list_data_component::insert_squad_join_target_item(c_cui_update_context * update_context, c_header * header)
{
    long player_count = 0;
    network_active_roster_get_player_count(&player_count);
    for (long index = 0; index < player_count; ++index)
    {
        s_network_active_roster_player roster_player;
        if (network_active_roster_get_player(index, &roster_player) &&
            roster_player.flags.test(_network_active_roster_player_join_target_bit) &&
            !xuid_set_contains(m_squad_xuids.begin(), m_squad_xuids.end(), roster_player.xuid))
        {
            s_network_session_status_data_player const * status_player = NULL;
            if (roster_player.flags.test(_network_active_roster_player_squad_status_valid_bit))
            {
                s_network_session_status_data const * status_data = network_active_roster_get_player_squad_status(roster_player.absolute_player_index);
                if (status_data != NULL)
                {
                    status_player = get_network_squad_status_data_player_information(status_data, roster_player.xuid);
                }
            }
            e_user_interface_voice_state voice_state = _user_interface_voice_state_none;
            if (xuid_set_contains(m_live_party_xuids.begin(), m_live_party_xuids.end(), roster_player.xuid))
            {
                voice_state = _user_interface_voice_state_away_in_private_chat;
            }
            else
            {
                voice_state = _user_interface_voice_state_muted;
            }
            m_players.insert(m_players.begin(), c_player(header, voice_state, roster_player, status_player));
            break;
        }
    }
}

void c_active_roster_list_data_component::add_squad_items(c_cui_update_context * update_context)
{
    c_header * header = m_headers.push_back();
    new (header) c_header(
        c_header::_type_local_squad,
        user_interface_squad_get_player_count(),
        user_interface_squad_get_maximum_player_count(),
        m_last_ui_game_mode);

    unsigned long warning_mask = 0;
    unsigned long error_mask = 0;
    e_session_game_start_status game_start_status = user_interface_squad_get_game_start_status(NULL, &warning_mask, NULL, &error_mask);

    s_user_interface_session_player_index leader_player_index;
    s_user_interface_session_player_index player_index_storage;
    s_user_interface_session_player_index * entry_index = NULL;
    c_player const * leader_entry = NULL;
    user_interface_interactive_session_get_leader_player_index(&leader_player_index);
    entry_index = user_interface_interactive_get_first_valid_player(&player_index_storage);

    m_squad_xuids.clear();
    m_squad_player_identifiers.clear();
    c_game_variant const * game_variant = user_interface_squad_get_game_variant();

    while (entry_index != NULL)
    {
        e_user_interface_voice_state voice_state = user_interface_voice_get_player_state(m_controller_index, entry_index);
        e_controller_index roster_controller = user_interface_interactive_session_is_local_player(entry_index) ?
            user_interface_interactive_session_get_controller_index(entry_index) :
            k_no_controller;
        s_player_identifier const * identifier = user_interface_interactive_session_get_player_identifier(entry_index);
        s_player_configuration const * configuration = user_interface_interactive_session_get_player_data(entry_index);

        e_multiplayer_team team = _multiplayer_team_none;
        s_player_configuration effective_config;
        memset(&effective_config, 0, sizeof(effective_config));
        if (configuration != NULL)
        {
            team = configuration->host.team_index;
            if (roster_controller != k_no_controller)
            {
                m_team_switch_requestor.update_request(roster_controller, update_context->get_milliseconds(), team);
                if (m_team_switch_requestor.is_request_valid(roster_controller))
                {
                    team = m_team_switch_requestor.get_requested_team(roster_controller);
                }
            }
            memcpy(&effective_config, configuration, sizeof(effective_config));
            if (game_variant != NULL && team != _multiplayer_team_none)
            {
                bool team_supported = true;
                if (game_engine_variant_has_teams(game_variant) &&
                    !game_engine_variant_try_and_get_team_available(game_variant, team))
                {
                    team_supported = false;
                }
                if (team_supported)
                {
                    game_engine_variant_team_get_model_for_initial_designator(
                        game_variant,
                        team,
                        effective_config.client.appearance.player_model_choice,
                        &effective_config.client.appearance.player_model_choice);
                }
                else
                {
                    generate_event(
                        _event_warning,
                        "cui:add_squad_items: Player %d desired team is not supported by current team game variant, so we can't query for model overrides. This should be transient.",
                        entry_index->absolute_player_index);
                }
            }
        }

        c_player * new_player_entry = m_players.push_back();
        new (new_player_entry) c_player(
            header,
            roster_controller,
            voice_state,
            identifier,
            (configuration != NULL) ? &effective_config : NULL,
            team);
        if (header->get_first_player() == NULL)
        {
            header->set_first_player(new_player_entry);
        }
        new_player_entry->set_team_valid(team != _multiplayer_team_none && m_show_teams);
        if (game_start_status == 7 && (error_mask & (1u << entry_index->absolute_player_index)) != 0)
        {
            new_player_entry->set_has_error(true);
        }
        if ((warning_mask & (1u << entry_index->absolute_player_index)) != 0)
        {
            new_player_entry->set_has_warning(true);
        }
        if (entry_index->absolute_player_index == leader_player_index.absolute_player_index)
        {
            leader_entry = new_player_entry;
        }
        m_squad_xuids.push_back(configuration->client.player_xuid);
        m_squad_player_identifiers.push_back(*identifier);
        entry_index = user_interface_interactive_get_next_valid_player(&player_index_storage);
    }

    if (outgoing_join_in_progress())
    {
        insert_squad_join_target_item(update_context, header);
    }

    if (m_players.size() > 1)
    {
        s_squad_player_sort_data sort_data(m_show_teams);
        if (leader_entry != NULL)
        {
            sort_data.leader_identifier = *leader_entry->get_identifier();
            sort_data.leader_team = leader_entry->get_team();
        }
        qsort_elements(m_players.begin(), m_players.size(), sizeof(c_player), compare_squad_players_sort, &sort_data);
        xuid_set_sort(m_squad_xuids.begin(), m_squad_xuids.end());
        player_identifier_set_sort(m_squad_player_identifiers.begin(), m_squad_player_identifiers.end());
    }

    if (user_interface_interactive_session_is_squad() && user_interface_squad_is_joinable() == 0)
    {
        for (e_controller_index roster_controller = first_controller(); roster_controller != k_no_controller; roster_controller = next_controller(roster_controller))
        {
            c_controller_interface * controller = controller_get(roster_controller);
            if (controller->is_attached() &&
                user_interface_squad_can_new_user_join(controller->get_output_user_index()) &&
                m_players.size() < k_max_displayed_squad_players)
            {
                c_player * slot_player = m_players.push_back();
                new (slot_player) c_player(header, roster_controller);
            }
        }
    }
}

bool c_active_roster_list_data_component::compare_players_sort(void const * player_a_ptr, void const * player_b_ptr, void const * context)
{
    c_player const * left_player = static_cast<c_player const *>(player_a_ptr);
    c_player const * record_b = static_cast<c_player const *>(player_b_ptr);
    c_header const * header_a = left_player->get_header();
    c_header const * right_header = record_b->get_header();
    long comparison = static_cast<long>(header_a->get_type()) - static_cast<long>(right_header->get_type());
    if (comparison == 0)
    {
        if (header_a->get_type() == c_header::_type_system_link_squad)
        {
            comparison = header_a->get_system_link_available_squad_index() - right_header->get_system_link_available_squad_index();
        }
        else if (header_a->get_type() == c_header::_type_live_friends || header_a->get_type() == c_header::_type_live_party)
        {
            comparison = compare_network_active_roster_player_live_presence(header_a->get_live_presence(), right_header->get_live_presence());
            if (comparison == 0 && !session_id_valid(&header_a->get_live_presence()->session_id))
            {
                comparison = ustrnicmp(left_player->get_name(), record_b->get_name(), 16);
            }
        }
        if (comparison == 0)
        {
            comparison = ustrnicmp(left_player->get_name(), record_b->get_name(), 16);
        }
    }
    return comparison > 0;
}

void c_active_roster_list_data_component::add_system_link_game_items(c_cui_update_context * update_context, long available_squad_index, s_network_session_status_data const * status_data)
{
    s_network_session_status_data_game_details const * game_details = &status_data->game_details;
    c_header * header = m_headers.push_back();
    new (header) c_header(*status_data, available_squad_index);
    for (long player_index = 0; player_index < game_details->player_count; ++player_index)
    {
        s_network_session_status_data_player const & status_player = game_details->players[player_index];
        if (!m_players.full())
        {
            bool not_in_squad = false;
            if (status_player.xuid != 0)
            {
                not_in_squad = !xuid_set_contains(m_squad_xuids.begin(), m_squad_xuids.end(), status_player.xuid);
            }
            else
            {
                not_in_squad = !player_identifier_set_contains(m_squad_player_identifiers.begin(), m_squad_player_identifiers.end(), &status_player.player_identifier);
            }
            if (not_in_squad)
            {
                c_player * player = m_players.push_back();
                new (player) c_player(header, status_player);
                player->set_team_valid(game_details->game_data.has_teams);
                header->increment_displayed_player_count();
            }
        }
    }
    if (header->get_displayed_player_count() == 0)
    {
        m_headers.pop_back();
    }
}

void c_active_roster_list_data_component::add_system_link_items(c_cui_update_context * update_context)
{
    for (long entry_index = user_interface_available_squads_iterate(NONE);
         entry_index != NONE;
         entry_index = user_interface_available_squads_iterate(entry_index))
    {
        if (!m_headers.full() && user_interface_available_squad_exists(entry_index))
        {
            bool local_peer_present;
            s_network_session_status_data const * session_data = user_interface_available_squad_get_status(entry_index);
            s_available_session * entry = user_interface_available_squad_get(entry_index);
            bool is_same_console = user_interface_available_squad_is_local_box(entry_index);
            local_peer_present = (session_data != NULL) && user_interface_remote_squad_contains_local_peer(session_data);
            if (entry != NULL && entry->connect_established && !is_same_console && !local_peer_present)
            {
                add_system_link_game_items(update_context, entry_index, session_data);
            }
        }
    }
}

void c_active_roster_list_data_component::add_network_active_roster_items(c_cui_update_context * update_context, e_network_active_roster_mode mode)
{
    long total_players = 0;
    s_static_array<s_network_active_roster_player, 101> roster_players;
    network_active_roster_get_player_count(&total_players);
    for (long index = 0; index < total_players; ++index)
    {
        network_active_roster_get_player(index, &roster_players[index]);
        if (roster_players[index].detail_level == 0)
        {
            network_active_roster_set_player_detail_level(index, _active_roster_player_detail_level_full);
        }
    }
    if (total_players > 1)
    {
        qsort_elements(roster_players.begin(), total_players, sizeof(s_network_active_roster_player), compare_network_active_roster_players_sort, NULL);
    }

    c_header::e_type header_type = (mode == _network_active_roster_mode_friends) ?
        c_header::_type_live_friends :
        c_header::_type_live_party;
    c_header * header = NULL;

    for (long index = 0; index < total_players; ++index)
    {
        s_network_active_roster_player & roster_player = roster_players[index];
        if (roster_player.flags.test(_network_active_roster_player_live_presence_valid_bit))
        {
            bool visible = reinterpret_cast<c_flags_no_init<e_network_active_roster_player_live_state_flags, unsigned long, k_network_active_roster_player_live_state_flags_count> const *>(
                reinterpret_cast<unsigned char const *>(&roster_player) + 192)->test(_network_active_roster_player_live_state_online_bit) &&
                !roster_player.flags.test(_network_active_roster_player_join_target_bit);
            bool passes_filter = false;
            visible &= !xuid_set_contains(m_squad_xuids.begin(), m_squad_xuids.end(), roster_player.xuid);
            if (mode == _network_active_roster_mode_friends)
            {
                passes_filter = !reinterpret_cast<c_flags_no_init<e_network_active_roster_player_live_state_flags, unsigned long, k_network_active_roster_player_live_state_flags_count> const *>(
                    reinterpret_cast<unsigned char const *>(&roster_player) + 192)->test(_network_active_roster_player_live_state_away_bit) &&
                    !reinterpret_cast<c_flags_no_init<e_network_active_roster_player_live_state_flags, unsigned long, k_network_active_roster_player_live_state_flags_count> const *>(
                        reinterpret_cast<unsigned char const *>(&roster_player) + 192)->test(_network_active_roster_player_live_state_busy_bit);
                bool same_title = (roster_player.live_presence.title_id == k_halo_reach_title_id);
                visible &= (passes_filter && same_title);
            }
            else
            {
                passes_filter = xuid_is_friend(roster_player.xuid);
            }
            if (visible)
            {
                e_user_interface_voice_state chat_state = _user_interface_voice_state_none;
                s_lsp_presence_player_query_player_response_data const * lsp_presence_data = NULL;
                s_network_session_status_data const * status_data = NULL;
                s_network_session_status_data_player const * remote_player = NULL;
                bool team_play = false;

                bool need_header =
                    header == NULL ||
                    compare_network_active_roster_player_live_presence(header->get_live_presence(), &roster_player.live_presence) != 0 ||
                    !session_id_valid(&roster_player.live_presence.session_id);

                if (roster_player.flags.test(_network_active_roster_player_lsp_presence_valid_bit))
                {
                    lsp_presence_data = reinterpret_cast<s_lsp_presence_player_query_player_response_data const *>(
                        reinterpret_cast<unsigned char const *>(&roster_player) + 260);
                }
                if (roster_player.flags.test(_network_active_roster_player_squad_status_valid_bit))
                {
                    status_data = network_active_roster_get_player_squad_status(roster_player.absolute_player_index);
                    if (status_data != NULL)
                    {
                        remote_player = get_network_squad_status_data_player_information(status_data, roster_player.xuid);
                        team_play = status_data->game_details.game_data.has_teams;
                    }
                }

                if (need_header)
                {
                    bool squad_status_fresh = false;
                    bool lsp_presence_fresh = false;
                    if (roster_player.flags.test(_network_active_roster_player_squad_status_valid_bit))
                    {
                        squad_status_fresh = true;
                        if (roster_player.flags.test(_network_active_roster_player_squad_status_queried_bit))
                        {
                            long failed_ms = network_time_since(*reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(&roster_player) + 536));
                            assert_decomp(failed_ms >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 2796);
                            if (failed_ms >= get_network_configuration().sub_1B08.m_u32_1B5C)
                            {
                                squad_status_fresh = false;
                            }
                        }
                    }
                    if (roster_player.flags.test(_network_active_roster_player_lsp_presence_valid_bit))
                    {
                        lsp_presence_fresh = true;
                        if (roster_player.flags.test(_network_active_roster_player_lsp_presence_queried_bit))
                        {
                            long failed_ms = network_time_since(*reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(&roster_player) + 540));
                            assert_decomp(failed_ms >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 2816);
                            if (failed_ms >= get_network_configuration().sub_1B08.m_u32_1B60)
                            {
                                lsp_presence_fresh = false;
                            }
                        }
                    }

                    header = m_headers.push_back();
                    new (header) c_header(header_type, roster_player, passes_filter);

                    if (squad_status_fresh && !lsp_presence_fresh)
                    {
                        header->update_from_network_squad_status_data(status_data);
                    }
                    else if (!squad_status_fresh && lsp_presence_fresh)
                    {
                        header->update_from_lsp_presence_data(lsp_presence_data);
                    }
                    else if (squad_status_fresh && lsp_presence_fresh)
                    {
                        if (*reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(&roster_player) + 532) >
                            *reinterpret_cast<unsigned long const *>(reinterpret_cast<unsigned char const *>(&roster_player) + 528))
                        {
                            header->update_from_network_squad_status_data(status_data);
                            header->update_slot_counts_from_lsp_presence_data(lsp_presence_data);
                        }
                        else
                        {
                            header->update_from_lsp_presence_data(lsp_presence_data);
                        }
                    }
                }

                if (mode == _network_active_roster_mode_xbox_live_party ||
                    (mode == _network_active_roster_mode_friends && xuid_set_contains(m_live_party_xuids.begin(), m_live_party_xuids.end(), roster_player.xuid)))
                {
                    chat_state = _user_interface_voice_state_away_in_private_chat;
                }

                c_player * player = m_players.push_back();
                new (player) c_player(header, chat_state, roster_player, remote_player);
                player->set_team_valid(team_play);
                header->increment_displayed_player_count();
            }
        }
    }
}

void c_active_roster_list_data_component::finalize_items(c_cui_update_context * update_context)
{
    c_header * current_header = NULL;
    m_join_target_item_index = NONE;
    for (c_player * player = m_players.begin(); player != m_players.end(); ++player)
    {
        c_header * player_header = player->get_header();
        if (player_header != current_header)
        {
            if (current_header != NULL)
            {
                m_items.push_back(c_item());
            }
            if (current_header == NULL)
            {
                c_section_header * section_header = m_section_headers.push_back();
                new (section_header) c_section_header(c_section_header::_type_squad);
                m_items.push_back(c_item(section_header));
            }
            else if (current_header->get_type() == c_header::_type_local_squad)
            {
                c_section_header * section_header = m_section_headers.push_back();
                new (section_header) c_section_header(c_section_header::_type_other);
                m_items.push_back(c_item(section_header));
            }
            player_header->set_first_player(player);
            m_items.push_back(c_item(player_header));
            current_header = player_header;
        }
        if (player->is_join_target())
        {
            m_join_target_item_index = static_cast<long>(m_items.size());
        }
        m_items.push_back(c_item(player));
    }
}

static bool xuid_is_friend(unsigned __int64 xuid)
{
    bool result = false;
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_signed_in_to_live() && online_user_is_friend(controller_index, xuid))
        {
            result = true;
            break;
        }
    }
    return result;
}

static bool session_id_valid(s_transport_secure_identifier const * session_id)
{
    s_transport_secure_identifier zero_id;
    memset(&zero_id, 0, sizeof(zero_id));
    return memcmp(session_id, &zero_id, sizeof(s_transport_secure_identifier)) != 0;
}

static long compare_network_active_roster_player_live_presence(
    s_network_active_roster_player_live_presence const * a,
    s_network_active_roster_player_live_presence const * b)
{
    long comparison;
    bool lhs_has_title = (a->title_id != 0);
    bool b_playing = (b->title_id != 0);
    comparison = static_cast<long>(b_playing) - static_cast<long>(lhs_has_title);
    if (comparison == 0 && lhs_has_title)
    {
        bool a_valid = session_id_valid(&a->session_id);
        bool second_valid = session_id_valid(&b->session_id);
        comparison = static_cast<long>(second_valid) - static_cast<long>(a_valid);
        if (comparison == 0)
        {
            if (a_valid)
            {
                comparison = memcmp(&a->session_id, &b->session_id, sizeof(s_transport_secure_identifier));
            }
            else
            {
                comparison = ustrncmp(a->presence, b->presence, 64);
            }
        }
    }
    return comparison;
}

static bool compare_network_active_roster_players_sort(void const * a_ptr, void const * b_ptr, void const * context)
{
    s_network_active_roster_player const * left_player = static_cast<s_network_active_roster_player const *>(a_ptr);
    s_network_active_roster_player const * record_b = static_cast<s_network_active_roster_player const *>(b_ptr);
    bool a_flag = left_player->flags.test(_network_active_roster_player_live_presence_valid_bit);
    bool rhs_local = record_b->flags.test(_network_active_roster_player_live_presence_valid_bit);
    long value = static_cast<long>(rhs_local) - static_cast<long>(a_flag);
    if (value == 0 && a_flag)
    {
        value = compare_network_active_roster_player_live_presence(&left_player->live_presence, &record_b->live_presence);
        if (value == 0 && !session_id_valid(&left_player->live_presence.session_id))
        {
            value = csstrnicmp(left_player->gamertag.get_string(), record_b->gamertag.get_string(), 16);
        }
    }
    return value > 0;
}

static s_network_session_status_data_player const * get_network_squad_status_data_player_information(
    s_network_session_status_data const * status_data,
    unsigned __int64 xuid)
{
    s_network_session_status_data_game_details const * game_details = &status_data->game_details;
    s_network_session_status_data_player const * target_player = NULL;
    for (long slot_index = 0; slot_index < game_details->player_count; ++slot_index)
    {
        s_network_session_status_data_player const & player = game_details->players[slot_index];
        if (player.xuid == xuid)
        {
            target_player = &player;
            break;
        }
    }
    return target_player;
}

static void xuid_set_sort(unsigned __int64 * begin, unsigned __int64 * end)
{
    assert_decomp(end >= begin, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 3089);
    unsigned int count = end - begin;
    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(unsigned __int64), xuid_compare_sort, NULL);
    }
}

static bool xuid_set_contains(unsigned __int64 const * begin, unsigned __int64 const * end, unsigned __int64 xuid)
{
    assert_decomp(end >= begin, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 3103);
    unsigned int count = end - begin;
    bool result = false;
    if (count != 0)
    {
        result = (binary_search_elements(&xuid, begin, count, sizeof(unsigned __int64), xuid_compare_search, NULL) != NONE);
    }
    return result;
}

static bool xuid_compare_sort(void const * a, void const * b, void const * context)
{
    return memcmp(a, b, sizeof(unsigned __int64)) > 0;
}

static long xuid_compare_search(void const * a, void const * b, void const * context)
{
    return memcmp(a, b, sizeof(unsigned __int64));
}

static void player_identifier_set_sort(s_player_identifier * begin, s_player_identifier * end)
{
    assert_decomp(end >= begin, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 3135);
    unsigned int count = end - begin;
    if (count > 1)
    {
        qsort_elements(begin, count, sizeof(s_player_identifier), player_identifier_compare_sort, NULL);
    }
}

static bool player_identifier_set_contains(s_player_identifier const * begin, s_player_identifier const * end, s_player_identifier const * identifier)
{
    assert_decomp(end >= begin, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 3149);
    unsigned int count = end - begin;
    bool result = false;
    if (count != 0)
    {
        result = (binary_search_elements(identifier, begin, count, sizeof(s_player_identifier), player_identifier_compare_search, NULL) != NONE);
    }
    return result;
}

static bool player_identifier_compare_sort(void const * a, void const * b, void const * context)
{
    return memcmp(a, b, sizeof(s_player_identifier)) > 0;
}

static long player_identifier_compare_search(void const * a, void const * b, void const * context)
{
    return memcmp(a, b, sizeof(s_player_identifier));
}

static bool build_live_party_xuid_set(c_cui_static_vector<unsigned __int64, 32> * out_party_xuid_set)
{
    assert_decomp(out_party_xuid_set->empty(), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\active_roster_list_data_component.cpp", 3181);
    bool result = false;
    s_online_party party;
    if (network_party_get_membership(&party))
    {
        for (long user_index = 0; user_index < party.user_count; ++user_index)
        {
            s_online_party_user const * user = &party.users[user_index];
            out_party_xuid_set->push_back(user->xuid);
        }
        xuid_set_sort(out_party_xuid_set->begin(), out_party_xuid_set->end());
        result = true;
    }
    return result;
}

static bool outgoing_join_in_progress(void)
{
    s_network_active_roster_outgoing_join_session_data join_data;
    e_network_active_roster_outgoing_join_update_type update_type;
    return network_active_roster_outgoing_join_in_progress(&join_data, &update_type);
}

// Explicit template instantiations for component creation/cloning if needed by description
template c_cui_component * cui_component_create<c_active_roster_list_data_component>(void);
template c_cui_component * cui_component_clone<c_active_roster_list_data_component>(c_cui_component const *);
