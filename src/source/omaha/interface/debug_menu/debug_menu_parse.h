#pragma once
#ifndef __DEBUG_MENU_PARSE_H__
#define __DEBUG_MENU_PARSE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

enum e_tokens
{
    _token_none,
    _token_min,
    _token_max,
    _token_inc,
    _token_menu,
    _token_zone_set_menu,
    _token_create_zone_set_menu,
    _token_error_geometry_settings_menu,
    _token_saved_film_marker_goto_menu,
    _token_scenario_loader,
    _token_object_dropper,
    _token_item,
    _token_caption,
    _token_name,
    _token_variable,
    _token_color,
    _token_type,
    _token_global,
    _token_command,
    _token_crlf,
    _token_lfcr,
    _token_cr,
    _token_lf,
    k_token_count
};

enum e_item_types
{
    _item_type_none,
    _item_type_global,
    _item_type_command
};

enum e_property_owners
{
    _property_owner_none,
    _property_owner_item,
    _property_owner_menu,
    _property_owner_zone_set_menu,
    _property_owner_create_zone_set_menu,
    _property_owner_error_geometry_settings_menu,
    _property_owner_saved_film_marker_goto_menu,
    _property_owner_scenario_loader,
    _property_owner_object_dropper
};

enum e_properties
{
    _property_none,
    _property_type,
    _property_color,
    _property_caption,
    _property_name,
    _property_variable,
    _property_min,
    _property_max,
    _property_inc
};

enum e_parse_state
{
    _parse_state_none,
    _parse_state_reading_tag,
    _parse_state_reading_open_tag,
    _parse_state_reading_close_tag,
    _parse_state_reading_property,
    _parse_state_reading_property_found_eqauls,
    _parse_state_reading_value,
    _parse_state_reading_string,
    _parse_state_reading_escape,
    _parse_state_reading_number
};

enum e_parse_action
{
    _parse_action_none,
    _parse_action_advance,
    _parse_action_recurse
};

/* ---------- definitions */

class c_debug_menu;
struct _iobuf;

struct s_parser_state
{
    enum { k_string_length = 2048 };

    void reset(void);

    short m_property;
    e_property_owners m_property_owner;
    char m_string_buffer[k_string_length];
    short m_string_buffer_index;
    char m_number_buffer[k_string_length];
    short m_number_buffer_index;

    bool m_has_name;
    char m_name[k_string_length];
    bool m_has_color;
    char m_color[k_string_length];
    bool m_has_variable;
    char m_variable[k_string_length];
    bool m_has_caption;
    char m_caption[k_string_length];

    bool m_has_min;
    float m_min;
    bool m_has_max;
    float m_max;
    bool m_has_inc;
    float m_inc;
    bool m_has_type;
    e_item_types m_type;
};

/* ---------- prototypes */

extern void debug_menu_parse(c_debug_menu * root_menu, char const * file_name);
extern char const * debug_menu_build_recursive(_iobuf * menu_file, long & character, c_debug_menu * menu, long * line_count, char * error_buffer, long error_buffer_size);
extern void debug_menu_look_ahead_read_token(_iobuf * menu_file, long character, char * token_buffer, long token_buffer_count);
extern void debug_menu_display_error(char const * message, bool critical);
extern void debug_menu_store_string_property(c_static_stack<e_parse_state, 10> * parse_stack);
extern void debug_menu_store_number_property(c_static_stack<e_parse_state, 10> * parse_stack);
extern e_item_types token_to_item_type(e_tokens token);
extern char const * debug_menu_build_item(c_debug_menu * menu, char * error_buffer, long error_buffer_size);
extern char const * debug_menu_build_item_hs_variable_global(c_debug_menu * menu, char * error_buffer, long error_buffer_size);
extern char const * debug_menu_build_item_command(c_debug_menu * menu, char * error_buffer, long error_buffer_size);
extern c_debug_menu * debug_menu_build_menu(e_property_owners owner, c_debug_menu * parent, char * error_buffer, long error_buffer_size);
extern bool string_in_string_case_insensitive(char const * source, char const * find);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_PARSE_H__

