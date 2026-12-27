#pragma once
#ifndef __USER_INTERFACE_UTILITIES_H__
#define __USER_INTERFACE_UTILITIES_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_user_interface_timespan_format
{
    _user_interface_timespan_format_days_hours_minutes_seconds = 0,
    _user_interface_timespan_format_hours_minutes_seconds = 1,
    _user_interface_timespan_format_minutes_seconds = 2,
    _user_interface_timespan_format_seconds = 3,
};

/* ---------- definitions */

enum e_controller_index;
enum e_font_id;
enum e_player_character_type;
enum e_player_color_index;
enum e_player_model_choice;
struct game_player_options;
struct s_machine_identifier;
struct s_player_appearance;
union argb_color;

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

extern bool user_interface_xbox_guide_is_active(void);

extern bool user_interface_global_string_get(long string_id, c_static_wchar_string<1024> * out_string);

extern bool user_interface_global_string_get_and_parse_xml(e_controller_index controller_index, long screen_index, long id, wchar_t * parsed_text_buffer, long maximum_characters);
extern bool user_interface_precache_bitmaps_from_tag(long bitmap_tag_index);
extern bool user_interface_precache_common_characters(e_font_id font);
extern bool user_interface_precache_numeric_characters(e_font_id font);
extern bool user_interface_precache_lowercase_alphabet_characters(e_font_id font);
extern bool user_interface_precache_uppercase_alphabet_characters(e_font_id font);
extern bool user_interface_precache_keyboard_symbol_characters(e_font_id font);
extern long user_interface_get_player_appearance_biped(e_player_model_choice model_choice, long spartan_biped_name_id, long elite_biped_name_id);
extern void user_interface_update_main_menu_character_model(long biped_index, s_player_appearance const * player_appearance);
extern void user_interface_offer_opportunity_to_select_storage_device(e_controller_index controller_index, long parent_screen_name, long parent_screen_index);
extern void user_interface_build_local_machine_and_players(s_machine_identifier * local_machine_identifier, long * local_player_count, game_player_options * local_players);
extern long user_interface_get_player_model_string(e_player_character_type type);
extern bool user_interface_get_player_total_xp(long total_xp, c_static_wchar_string<1024> * text);
extern bool user_interface_error_display_allowed(void);
extern long user_interface_get_emblem_color_count(void);
extern void user_interface_get_emblem_color(e_player_color_index color_index, argb_color * color);
extern bool user_interface_get_bytes_size_string(long size_bytes, c_static_wchar_string<1024> * text);
extern bool user_interface_get_percentage_string(float ratio_value, c_static_wchar_string<1024> * text);
extern bool user_interface_get_date_string(__int64 date, c_static_wchar_string<1024> * text);
extern bool user_interface_get_real_number_string(float number, c_static_wchar_string<1024> * text);
extern bool user_interface_get_timespan_string(long length_in_seconds, e_user_interface_timespan_format format, bool show_unused_components, c_static_wchar_string<1024> * text);

extern bool parse_xml_ui_screen_party_privacy(void * this_ptr, wchar_t * buffer, long buffer_length);

enum e_user_interface_show_busy_state;

extern bool user_interface_should_show_console_scoreboard(e_user_interface_show_busy_state * out_state);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_UTILITIES_H__
